#!/bin/sh
# The first step of PROPOSAL-THREADS.md's level 3, which that document calls an
# EXPERIMENT rather than a build.
#
#     ./bootstrap/build.sh && spike/carriers/measure.sh
#
# Four questions, and one it refuses.
#
#   1. What does giving each carrier its own per-execution record COST a
#      program that uses one carrier?  `AlgExecution` already exists -- the
#      coroutines of v0.7.0 built it, fourteen fields and one swap -- so the
#      only question is how a carrier REACHES it.  Generated code touches
#      `alg_root_top` directly at every block boundary, so making the fields
#      thread-local puts a TLS access there, which is what the proposal priced.
#
#   2. Does allocation-free guest compute SCALE across carriers at all?
#
#   3. What does an ownership check cost -- Go's answer to a collection two
#      carriers touch, detected and fatal, naming the collection?
#
#   4. What does stopping the world at the safe points that already exist cost?
#
# It does NOT measure the speedup carriers would deliver.  Question 2's
# workload is allocation-free on purpose, so the free lists, the registry
# triple, the four content-keyed caches and the arena are never touched -- all
# still one copy for the process, and all named in PLAN-THREADS.md's audit
# column as work this does not do.
#
# A TOY RUNG DOES NOT TRANSFER, and this repository has measured that twice:
# finished/PROPOSAL-VM.md quoted 42% off a tight arithmetic loop and 1.45x off a
# three-instruction one, and both were wrong about real programs by more than a
# factor of two.  Every figure here is from the real runtime and the real
# emitter, which is the most a spike can do about it.
#
# WORK=/some/dir keeps the sources and binaries.  RUNS=N sets the sample size;
# the median is reported.
set -e

CC="${CC:-cc}"
CFLAGS="${CFLAGS:--std=c11 -O2}"
ALGC="${ALGC:-bootstrap/algc}"
RUNS="${RUNS:-5}"
HERE=$(cd "$(dirname "$0")" && pwd)
ROOT=$(cd "$HERE/../.." && pwd)

if [ -n "$WORK" ]; then mkdir -p "$WORK"; else WORK=$(mktemp -d); fi

[ -x "$ROOT/$ALGC" ] || { echo "no $ALGC -- run ./bootstrap/build.sh first" >&2; exit 1; }

median () { sort -n | awk '{ a[NR] = $1 } END { print a[int((NR + 1) / 2)] }'; }

percent () { awk -v a="$1" -v b="$2" 'BEGIN { printf "%+.1f%%", (b - a) * 100 / a }'; }

# The fields alg_execution_swap exchanges, which is the record a carrier must
# own.  Read from the swap rather than listed here, so a field added there and
# forgotten cannot quietly stay shared.
swapped_fields () {
    awk '
        /^void alg_execution_swap/ { inside = 1; next }
        inside && /^}/             { exit }
        inside && /^    with->/    { name = $1; sub(/^with->/, "", name); print name }
    ' "$WORK/plain/algol.c"
}

c_name () {
    case "$1" in
        root_stack|root_top|root_room|holds|hold_top|hold_room) echo "alg_$1" ;;
        *) echo "$1" ;;
    esac
}

# Rewrites one DECLARATION per name to thread-local, in the body and in the
# header.  The name may be followed by [ = ; or ) -- the last because
# text_scratch is a pointer to an array -- and the header's extern lines need
# it too, or the definition and the declaration disagree.
thread_local_in () {
    for field in $(swapped_fields); do
        name=$(c_name "$field")

        for file in "$1/algol.c" "$1/algol.h"; do
            [ -f "$file" ] || continue
            awk -v n="$name" '
                !done && !/\(void\)/ && !/^ *[*\/]/ && /;$/ &&
                $0 ~ ("^(static |extern )?[A-Za-z_][^;]*[^A-Za-z0-9_]" n " *(\\[|=|;|\\))") {
                    if ($0 !~ /_Thread_local/) {
                        if      (sub(/^static /, "static _Thread_local ")) { }
                        else if (sub(/^extern /, "extern _Thread_local ")) { }
                        else    { $0 = "_Thread_local " $0 }
                        done = 1
                    }
                }
                { print }
            ' "$file" > "$file.next"
            mv "$file.next" "$file"
        done
    done

    grep -c "_Thread_local" "$1/algol.c"
}

# An owner on every object, set where it is allocated.  Both arms of obj_alloc
# are patched: a recycled body gets a new owner, which is right, since the
# carrier that takes it off the free list is the one that owns it now.
own_objects () {
    awk -f "$HERE/own.awk" \
        "$1/algol.h" > "$1/algol.h.next"
    mv "$1/algol.h.next" "$1/algol.h"

    awk '
        /^#include "algol.h"$/ && !d {
            print
            print "extern _Thread_local int32_t carrier_id;"
            print "extern int32_t carrier_count;"
            print "extern void carrier_check(int32_t owner, const char *what);"
            print "extern int32_t carrier_stop_wanted;"
            print "extern void carrier_park(void);"
            d = 1
            next
        }
        /obj->dead   = false;$/ { print; sub(/dead   = false;/, "owner  = carrier_id;"); print; next }
        { print }
    ' "$1/algol.c" > "$1/algol.c.next"
    mv "$1/algol.c.next" "$1/algol.c"
}

# The check, in the two hottest collection accessors.  GATED skips it while
# only one carrier exists, which is the difference between carriers costing a
# program that never makes one and not.
check_races () {
    awk -v gated="$2" '
        /^Value alg_subscript_get\(Value target, Value index\) \{$/ ||
        /^void alg_subscript_set\(Value target, Value index, Value held\) \{$/ {
            print
            if (gated == "gated")
                print "    if (carrier_count > 1 && target.type == VAL_OBJ) carrier_check(((Obj *)target.obj)->owner, \"collection\");"
            else
                print "    if (target.type == VAL_OBJ) carrier_check(((Obj *)target.obj)->owner, \"collection\");"
            next
        }
        { print }
    ' "$1/algol.c" > "$1/algol.c.next"
    mv "$1/algol.c.next" "$1/algol.c"
}

# A stop check at the safe point.  PLAIN adds a load and a branch to every loop
# iteration.  FOLDED adds nothing there and instead forces the counter the safe
# point already tests, so the stop is noticed inside alg_tick_over, where a
# collection was going to happen anyway.
check_stops () {
    if [ "$2" = plain ]; then
        awk '
            /if \(alg_tick_every > 0 && \+\+alg_tick >= alg_tick_every\) alg_tick_over\(\);/ {
                print "    if (carrier_stop_wanted) carrier_park();"
            }
            { print }
        ' "$1/algol.h" > "$1/algol.h.next"
        mv "$1/algol.h.next" "$1/algol.h"
    fi

    # Both schemes park inside alg_tick_over, which is where the folded one is
    # noticed and where the plain one still has to be for a carrier between
    # loops.  `tick.awk` is the patch, and it RETURNS after parking rather than
    # falling through to the collection -- see the comment it writes, which
    # records the fault that taught it.
    awk -f "$HERE/tick.awk" "$1/algol.c" > "$1/algol.c.next"
    mv "$1/algol.c.next" "$1/algol.c"
}

# One emitted program plus the carrier driver, built against that directory's
# own runtime.  f_fib is static in the emitted file, so the driver is APPENDED
# to it: a carrier must enter guest code through the emitted function rather
# than a copy written here.
build_carriers () {
    sed 's/^int main(int argc, char \*\*argv) {/static int algol_main(int argc, char **argv) {/' \
        "$1/fib.c" > "$1/body.c"
    cat "$HERE/driver.c" >> "$1/body.c"
    ( cd "$1" && $CC $CFLAGS -o carriers body.c algol.c -lpthread )
}

# Median seconds from the driver's own clock.
took () {
    i=0
    while [ "$i" -lt "$RUNS" ]; do
        "$1" "$2" | awk '{ print $2 }'
        i=$((i + 1))
    done | median
}

# Median seconds from the workload's OWN clock, which it prints after its
# answer.  `date` here has one-second resolution and these effects are a few
# percent, so an external timer cannot see them.
ran () {
    i=0
    while [ "$i" -lt "$RUNS" ]; do
        "$1" | awk '{ print $2 }'
        i=$((i + 1))
    done | median
}

echo "work: $WORK"
mkdir -p "$WORK/plain"
( cd "$ROOT" && "$ALGC" --compile --out="$WORK/plain" "$HERE/fib.a24" ) >/dev/null
cp -R "$WORK/plain" "$WORK/tls"

echo
echo "THE RECORD A CARRIER MUST OWN, read from alg_execution_swap:"
swapped_fields | awk '{ printf "  %s\n", $0 }'
printf "made thread-local: "
made=$(thread_local_in "$WORK/tls")
echo "$made of $(swapped_fields | wc -l | tr -d ' ') fields"

build_carriers "$WORK/plain"
build_carriers "$WORK/tls"

echo
echo "0. THE SAME ANSWER EITHER WAY, without which a measurement is worthless"
pa=$("$WORK/plain/carriers" 1 | awk '{ print $3 }')
ta=$("$WORK/tls/carriers" 8 | awk '{ print $3 }')
echo "  one carrier, plain runtime    $pa"
echo "  eight carriers, thread-local  $ta"
if [ "$ta" -eq $((pa * 8)) ]; then
    echo "  agree -- eight carriers computed eight times the one-carrier answer"
else
    echo "  FAIL: the carriers disagree with the plain run" >&2
    exit 1
fi

echo
echo "1. WHAT THE RECORD COSTS ONE CARRIER"
plain=$(took "$WORK/plain/carriers" 1)
tls=$(took "$WORK/tls/carriers" 1)
echo "  a plain global, as today      $plain s"
echo "  every field _Thread_local     $tls s   $(percent "$plain" "$tls")"

echo
echo "2. WHETHER ALLOCATION-FREE COMPUTE SCALES (a ceiling, not a forecast)"
one=$(took "$WORK/tls/carriers" 1)
for n in 1 2 4 8; do
    t=$(took "$WORK/tls/carriers" "$n")
    echo "  $n carrier(s)   $t s   $(awk -v a="$one" -v b="$t" -v n="$n" 'BEGIN { printf "%dx the work in %.2fx the time -- %.2fx", n, b / a, n * a / b }')"
done

# INTERLEAVED AND ROTATED.  Reading two runs in sequence charges any drift
# to whichever ran second, which is how a few percent gets read as a dozen.
# Rotating as well, because a fixed order was measured to penalize whatever
# ran FIRST in a round of several different binaries: the baseline read
# 0.70 s there and 0.596 s alone, which made every added check look like it
# made the program faster.  A cost that comes out negative is the harness
# talking, not the mechanism.
interleave () {     # interleave <round-count> <binary>...
    rounds="$1"; shift
    count=$#
    n=0
    for who in "$@"; do n=$((n + 1)); : > "$WORK/samples.$n"; done

    i=0
    while [ "$i" -lt "$rounds" ]; do
        # Start this round at a different binary, so position 1 moves.
        start=$((i % count))
        j=0
        while [ "$j" -lt "$count" ]; do
            n=$(( (start + j) % count + 1 ))
            eval "who=\${$n}"
            "$who" | awk '{ print $2 }' >> "$WORK/samples.$n"
            j=$((j + 1))
        done
        i=$((i + 1))
    done

    n=0
    for who in "$@"; do n=$((n + 1)); median < "$WORK/samples.$n"; done
}

echo
echo "3. WHAT AN OWNERSHIP CHECK COSTS -- Go's answer to a shared collection"
mkdir -p "$WORK/coll-plain"
( cd "$ROOT" && "$ALGC" --compile --out="$WORK/coll-plain" "$HERE/collections.a24" ) >/dev/null
for v in own gated stop folded; do
    rm -rf "$WORK/coll-$v"
    cp -R "$WORK/coll-plain" "$WORK/coll-$v"
    own_objects "$WORK/coll-$v"
done
check_races "$WORK/coll-own"   plain
check_races "$WORK/coll-gated" gated
check_stops "$WORK/coll-stop"   plain
check_stops "$WORK/coll-folded" folded

( cd "$WORK/coll-plain" && $CC $CFLAGS -o run ./*.c )
for v in own gated stop folded; do
    ( cd "$WORK/coll-$v" && $CC $CFLAGS -o run ./*.c "$HERE/world.c" -lpthread )
done

set -- "$WORK/coll-plain/run" "$WORK/coll-own/run" "$WORK/coll-gated/run" \
       "$WORK/coll-stop/run" "$WORK/coll-folded/run"
interleave "$RUNS" "$@" > "$WORK/medians"

base=$(sed -n 1p "$WORK/medians")
own=$(sed -n 2p "$WORK/medians")
gated=$(sed -n 3p "$WORK/medians")
stopped=$(sed -n 4p "$WORK/medians")
folded=$(sed -n 5p "$WORK/medians")

echo "  no check                      $base s"
echo "  owner checked every access    $own s   $(percent "$base" "$own")"
echo "  skipped while one carrier     $gated s   $(percent "$base" "$gated")"

echo
echo "4. WHAT STOPPING THE WORLD COSTS AT THE SAFE POINTS THAT ALREADY EXIST"
echo "  no check                      $base s"
echo "  a flag tested at every tick   $stopped s   $(percent "$base" "$stopped")"
echo "  folded into the tick itself   $folded s   $(percent "$base" "$folded")"
echo
echo "  The folded scheme adds nothing to the fast path BY CONSTRUCTION: a stop"
echo "  is asked for by forcing the counter the safe point already tests, so it"
echo "  is noticed inside alg_tick_over, where a collection was going to happen."

echo
echo "  the same answer from every build: $(
    ok=yes
    want=$("$WORK/coll-plain/run" | awk '{ print $1 }')
    for v in own gated stop folded; do
        [ "$("$WORK/coll-$v/run" | awk '{ print $1 }')" = "$want" ] || ok="NO ($v)"
    done
    echo "$ok, $want"
)"

echo
echo "cores available: $( (sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null) || echo '?')"

# ---- 5. Allocation, which is the audit column made executable -------------

# An allocating workload patched four ways over.  Each variant stands on the
# conclusions of the sections above -- `tick.awk` is applied to every one of
# them, because a build without it has carriers collecting at their own safe
# points, and measuring allocation on such a build re-finds the fault from
# section 4 instead.  That was done once, by me, before this comment existed.
build_alloc () {   # build_alloc <dir> <lock|nolock>
    rm -rf "$WORK/$1"
    mkdir -p "$WORK/$1"
    ( cd "$ROOT" && "$ALGC" --compile --out="$WORK/$1" "$HERE/allocate.a24" ) >/dev/null

    own_objects "$WORK/$1"
    awk -f "$HERE/tick.awk" "$WORK/$1/algol.c" > "$WORK/$1/t" && mv "$WORK/$1/t" "$WORK/$1/algol.c"

    if [ "$2" = lock ]; then
        awk -f "$HERE/heap.awk" "$WORK/$1/algol.c" > "$WORK/$1/h" && mv "$WORK/$1/h" "$WORK/$1/algol.c"
    fi

    awk '
        /^#include "algol.h"$/ && !d {
            print
            print "extern void heap_enter(void);"
            print "extern void heap_leave(void);"
            d = 1
            next
        }
        { print }
    ' "$WORK/$1/algol.c" > "$WORK/$1/e" && mv "$WORK/$1/e" "$WORK/$1/algol.c"

    thread_local_in "$WORK/$1" >/dev/null

    sed 's/^int main(int argc, char \*\*argv) {/static int algol_main(int argc, char **argv) {/' \
        "$WORK/$1/allocate.c" > "$WORK/$1/body.c"
    cat "$HERE/alloc.c" >> "$WORK/$1/body.c"
    ( cd "$WORK/$1" && $CC $CFLAGS -o run body.c algol.c "$HERE/world.c" -lpthread )
}

echo
echo "5. WHAT MAKING ALLOCATION SAFE COSTS -- the audit column, executable"
build_alloc alloc-nolock nolock
build_alloc alloc-lock   lock

echo "  carriers that allocate, with nothing protecting the heap:"
for n in 1 2 4; do
    out=$("$WORK/alloc-nolock/run" "$n" 2>&1 | tr '\n' ' ')
    printf "    %d carrier(s): %s\n" "$n" "$out"
done
echo "    (a fault above 1 is the FINDING, not a harness failure: the arena, the"
echo "     registry and the free lists are one copy for the process)"

echo
echo "  the same workload with one recursive lock on the heap:"
one=''
for n in 1 2 4 8; do
    out=$("$WORK/alloc-lock/run" "$n" 2>&1)
    t=$(printf '%s' "$out" | awk '{ print $2 }')
    [ -z "$one" ] && one="$t"
    printf "    %d carrier(s): %s   %s\n" "$n" "$out" \
        "$(awk -v a="$one" -v b="$t" -v n="$n" 'BEGIN { if (b > 0) printf "%.2fx the throughput of one", n * a / b }')"
done

base=$("$WORK/alloc-nolock/run" 1 | awk '{ print $2 }')
lock=$("$WORK/alloc-lock/run" 1 | awk '{ print $2 }')
echo
printf "  the tax on a program that never makes a carrier: %s\n" "$(percent "$base" "$lock")"
echo "  (an upper bound: the mutex is RECURSIVE, because obj_alloc calls obj_spare"
echo "   and arena_alloc, and this workload allocates on every iteration)"
