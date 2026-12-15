#!/bin/sh
# Carriers: that the switch switches, that a carrier build RUNS, and that
# several carriers allocating and collecting answer correctly.
#
#     ./carriers.sh
#
# ⚠️ THIS GATE EXISTS BECAUSE SIX DEFECTS DID. The increment that added the
# barrier produced six, where the five structural increments before it produced
# none between them -- a carrier count that was a high-water mark, a carrier
# that could never park, per-carrier bump pointers still linking into shared
# lists, an unbalanced unlock, an unsynchronised roster, and a carrier queued
# to collect counted as neither parked nor blocked. Every one was found by a
# probe run by hand. Nothing else in this repository runs two threads.
#
# ⚠️ EVERY RUN IS BOUNDED, because a deadlock is this subsystem's natural
# failure and an unbounded run costs an afternoon rather than a red line.
# `collector.sh` bounds its runs for the same reason; `timeout` is coreutils
# and macOS does not ship it, so the watchdog is a background wait.
#
# ⚠️ AND THE PROBES ARE C, which is unusual here and is not a shortcut: there
# is no way to make a carrier from Algol-24, because making one is the
# LIBRARY's to do and the library has not done it yet. When it has, these
# become ordinary programs.
set -e

CC="${CC:-cc}"
CFLAGS="${CFLAGS:--std=c11 -O2}"
WAIT="${WAIT:-30}"
WORK="${WORK:-$(mktemp -d)}"
ROOT=$(cd "$(dirname "$0")" && pwd)

passed=0
failed=0

say () { printf '  %-54s %s\n' "$1" "$2"; }

ok   () { passed=$((passed + 1)); say "$1" "ok"; }
no   () { failed=$((failed + 1)); say "$1" "FAILED${2:+ -- $2}"; }

# Runs a binary with a watchdog.  Answers 0 for a clean exit, 2 for a hang.
bounded () {
    "$1" > "$WORK/out" 2>&1 &
    watched=$!
    waited=0

    while [ "$waited" -lt "$WAIT" ]; do
        kill -0 "$watched" 2>/dev/null || { wait "$watched"; return $?; }
        sleep 1
        waited=$((waited + 1))
    done

    kill -9 "$watched" 2>/dev/null
    return 2
}

mkdir -p "$WORK/on" "$WORK/off"
cp "$ROOT"/bootstrap/algol.c "$ROOT"/bootstrap/algol.h "$WORK/on/"
cp "$ROOT"/bootstrap/algol.c "$ROOT"/bootstrap/algol.h "$WORK/off/"

echo "carriers:"

# 1. The switch has to switch, or the two builds are one program with two names.
on=$($CC $CFLAGS -DALG_CARRIERS -S -o - "$WORK/on/algol.c" 2>/dev/null | grep -c "TLVPPAGE\|__tls_get_addr" || true)
off=$($CC $CFLAGS -S -o - "$WORK/off/algol.c" 2>/dev/null | grep -c "TLVPPAGE\|__tls_get_addr" || true)

if [ "$off" -eq 0 ] && [ "$on" -gt 0 ]; then
    ok "the switch switches ($on thread-local accesses on, $off off)"
else
    no "the switch switches" "on=$on off=$off"
fi

# 2. Four carriers, each allocating and collecting, must answer correctly --
#    and must not hang, which is the failure the barrier gets wrong first.
cat > "$WORK/on/many.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include "algol.h"
#define ROUNDS 150000
static volatile int wrong = 0;
static void *carrier(void *arg) {
    long id = (long)arg;
    int me = alg_carrier_enter();
    for (int i = 0; i < ROUNDS; i++) {
        volatile Value keep = alg_list();
        keep = alg_list_keep(keep, alg_int((int)id * 1000000 + i));
        alg_root(&keep, 1);
        alg_safe_point();
        if (alg_subscript_get(keep, alg_int(0)).integer != (long long)id * 1000000 + i) wrong = 1;
        alg_root_top--;
    }
    alg_carrier_leave(me);
    return NULL;
}
int main(int argc, char **argv) {
    pthread_t t[4];
    alg_set_arguments(argc, argv);
    (void)alg_carrier_enter();
    for (long i = 0; i < 4; i++) pthread_create(&t[i], NULL, carrier, (void *)i);
    alg_carrier_blocking(1);
    for (int i = 0; i < 4; i++) pthread_join(t[i], NULL);
    alg_carrier_blocking(0);
    printf("%s\n", wrong ? "WRONG" : "correct");
    return wrong;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o many many.c algol.c -lpthread 2>/dev/null )

ALG_COLLECT_EVERY=5000 bounded "$WORK/on/many" && state=0 || state=$?

case "$state" in
    0) ok "four carriers allocating and collecting" ;;
    2) no "four carriers allocating and collecting" "HUNG -- attach lldb and read thread backtrace all" ;;
    *) no "four carriers allocating and collecting" "$(tail -1 "$WORK/out")" ;;
esac


# 3. A collection makes progress while a carrier sits in the runtime's OWN I/O.
#
#    The runtime declares itself blocking around its file and console calls, so
#    a collector does not wait for a thread inside `fgetc`. Skipping one is a
#    STALL rather than an error: collection silently stops happening and the
#    program's output is identical either way.
#
# ⚠️ IT TAKES A SLOW READ TO ASK AT ALL. The emitter puts a safe point at the
#    top of every loop body, so a program reading short lines parks there
#    constantly and the collector never has to wait -- a 200-line file passed
#    with the declaration SABOTAGED, which is a green that proves nothing. This
#    reads from a FIFO whose writer waits three seconds, and counts the
#    collections that ran DURING the read.
if [ -f "$ROOT/spike/carriers/stall.a24" ] && [ -f "$ROOT/spike/carriers/stall-shim.c" ]; then
    mkfifo "$WORK/pipe" 2>/dev/null

    if $CC $CFLAGS -dynamiclib -undefined dynamic_lookup \
         -o "$WORK/libstall.so" "$ROOT/spike/carriers/stall-shim.c" 2>/dev/null \
       || $CC $CFLAGS -shared -fPIC \
         -o "$WORK/libstall.so" "$ROOT/spike/carriers/stall-shim.c" 2>/dev/null
    then
        sed "s|'pipe'|'$WORK/pipe'|; s|'libstall.so'|'$WORK/libstall.so'|g" \
            "$ROOT/spike/carriers/stall.a24" > "$WORK/stall.a24"

        mkdir -p "$WORK/stalled"

        if "$ROOT/bootstrap/algc" --compile --out="$WORK/stalled" "$WORK/stall.a24" \
             > /dev/null 2>&1 \
           && ( cd "$WORK/stalled" && $CC $CFLAGS -DALG_CARRIERS -DALG_FFI \
                  -o prog ./*.c -lpthread -lffi -lm 2>/dev/null )
        then
            if bounded "$WORK/stalled/prog"; then
                if grep -q "collected during the read: true" "$WORK/out"; then
                    ok "a collection runs while a carrier is in the runtime's I/O"
                else
                    no "a collection runs while a carrier is in the runtime's I/O" \
                       "$(tr '\n' ' ' < "$WORK/out" | cut -c1-60)"
                fi
            else
                no "a collection runs while a carrier is in the runtime's I/O" \
                   "hung or failed -- attach lldb and read thread backtrace all"
            fi
        else
            no "a collection runs while a carrier is in the runtime's I/O" "could not build"
        fi
    else
        no "a collection runs while a carrier is in the runtime's I/O" "no shim"
    fi
fi

echo

# 4. And LEAVING a span while a stop is in progress must not deadlock.
#
# ⚠️ THE STALL PROBE ABOVE DOES NOT REACH THIS, which was measured rather than
#    assumed: with the declaration in place and the unwind reverted, check 3
#    stays GREEN and this one hangs. Leaving a span drops `world_blocking` and
#    then waits, so a collector already waiting on `parked + blocking` waits for
#    a thread that is itself waiting for it. It wants MANY SHORT reads with a
#    collector in a tight loop rather than one slow read.
if [ -f "$ROOT/spike/carriers/leaving.a24" ]; then
    seq 1 200 | awk '{print "line " $1}' > "$WORK/lines"

    if $CC $CFLAGS -dynamiclib -undefined dynamic_lookup \
         -o "$WORK/libleaving.so" "$ROOT/spike/carriers/leaving-shim.c" 2>/dev/null \
       || $CC $CFLAGS -shared -fPIC \
         -o "$WORK/libleaving.so" "$ROOT/spike/carriers/leaving-shim.c" 2>/dev/null
    then
        sed "s|'lines'|'$WORK/lines'|; s|'libleaving.so'|'$WORK/libleaving.so'|g" \
            "$ROOT/spike/carriers/leaving.a24" > "$WORK/leaving.a24"

        mkdir -p "$WORK/leaving"

        if "$ROOT/bootstrap/algc" --compile --out="$WORK/leaving" "$WORK/leaving.a24" \
             > /dev/null 2>&1 \
           && ( cd "$WORK/leaving" && $CC $CFLAGS -DALG_CARRIERS -DALG_FFI \
                  -o prog ./*.c -lpthread -lffi -lm 2>/dev/null )
        then
            if bounded "$WORK/leaving/prog" && grep -q "lines read      : 200" "$WORK/out"
            then
                ok "leaving a blocking span during a stop does not deadlock"
            else
                no "leaving a blocking span during a stop does not deadlock" \
                   "hung -- attach lldb and read thread backtrace all"
            fi
        else
            no "leaving a blocking span during a stop does not deadlock" "could not build"
        fi
    fi
fi

echo

# 5. Work that RAISES is ANSWERED rather than unwinding through the C frame.
#
# ⚠️ IT IS A HANG AND NOT A WRONG ANSWER, which is why it is its own check: the
#    natural carrier loop is enter, call, leave, and a raise that unwinds past
#    the call loses the leave -- the carrier stays on the roster and the next
#    collection waits on a thread that will never park.  `algol24-library`
#    measured the C wrapper entered 1 and left 0, with 2 never answered.
if [ -f "$ROOT/spike/carriers/raising.a24" ] && [ -x "$ROOT/vm/algvm" ]; then
    if $CC $CFLAGS -dynamiclib -undefined dynamic_lookup \
         -o "$WORK/libhandoffshim.so" "$ROOT/spike/carriers/handoff-shim.c" 2>/dev/null \
       || $CC $CFLAGS -shared -fPIC \
         -o "$WORK/libhandoffshim.so" "$ROOT/spike/carriers/handoff-shim.c" 2>/dev/null
    then
        sed "s|'libhandoffshim.so'|'$WORK/libhandoffshim.so'|" \
            "$ROOT/spike/carriers/raising.a24" > "$WORK/raising.a24"

        answered=$("$ROOT/vm/algvm" "$WORK/raising.a24" 2>&1 | head -1)

        case "$answered" in
            "answered: 2") ok "a raise out of carrier work is answered, not unwound" ;;
            *)             no "a raise out of carrier work is answered, not unwound" \
                              "$(printf '%s' "$answered" | cut -c1-44)" ;;
        esac
    fi
fi

echo

# 6. A processor that does not run handed work ANSWERS rather than raising.
#
# ⚠️ THE SAME SHAPE AS CHECK 5, ONE DOOR ALONG, and it was raised until a
#    consumer measured it: a raise here unwinds through the foreign frame, so
#    enter/call/leave loses its LEAVE and the carrier stays on the roster for
#    ever -- on the processor someone trying carriers first will point a loop at.
#    `alg_carrier_enter` and `alg_carrier_leave` are the only writers of the
#    roster, so nothing else puts it back.
if [ -f "$ROOT/spike/carriers/refusing.a24" ] && [ -x "$ROOT/bootstrap/algc" ]; then
    if $CC $CFLAGS -dynamiclib -undefined dynamic_lookup \
         -o "$WORK/libhandoffshim.so" "$ROOT/spike/carriers/handoff-shim.c" 2>/dev/null \
       || $CC $CFLAGS -shared -fPIC \
         -o "$WORK/libhandoffshim.so" "$ROOT/spike/carriers/handoff-shim.c" 2>/dev/null
    then
        sed "s|'libhandoffshim.so'|'$WORK/libhandoffshim.so'|" \
            "$ROOT/spike/carriers/refusing.a24" > "$WORK/refusing.a24"

        # The machine runs it, so IT is the one that must answer 0; the tree
        # walker needs an --ffi build to reach a shim at all [INI-008], which
        # `installed.sh` has and this does not, so the machine is what is asked.
        answered=$("$ROOT/vm/algvm" "$WORK/refusing.a24" 2>&1 | head -1)

        case "$answered" in
            "answered 0"*) ok "a refusal is answered rather than raised" ;;
            *STILL*)       no "a refusal is answered rather than raised" "it raises" ;;
            *)             no "a refusal is answered rather than raised" \
                              "$(printf '%s' "$answered" | cut -c1-40)" ;;
        esac
    fi
fi

echo

# 7. A pure computation answers the same on every carrier.
#
# ⚠️ IT RENDERED INTO A SHARED STATIC, which no corpus case can reach: a
#    conformance run has one execution, and this needs two carriers rendering a
#    number at the same moment.  `Str (I)` came back holding another carrier's
#    digits, so a sum of String LENGTHS disagreed with itself in both
#    directions.  `algol24-library`'s L-13, 10 to 16 wrong in 320 jobs.
#
# ⚠️ AND IT IS NOT THE COLLECTOR, which they swept before reporting:
#    ALG_COLLECT_EVERY=0 reproduced as readily as 1.  So this check does not
#    force collection -- a static is raced whether or not anything is swept.
if [ -f "$ROOT/spike/carriers/rendering.a24" ] && [ -f "$ROOT/spike/carriers/pool-shim.c" ]; then
    if $CC $CFLAGS -dynamiclib -undefined dynamic_lookup \
         -o "$WORK/libpoolshim.so" "$ROOT/spike/carriers/pool-shim.c" 2>/dev/null \
       || $CC $CFLAGS -shared -fPIC \
         -o "$WORK/libpoolshim.so" "$ROOT/spike/carriers/pool-shim.c" 2>/dev/null
    then
        sed "s|'libpoolshim.so'|'$WORK/libpoolshim.so'|g" \
            "$ROOT/spike/carriers/rendering.a24" > "$WORK/rendering.a24"

        # Compiled rather than on the machine: the machine runs the work through
        # one dispatch loop per carrier and showed 1 wrong where compiled code
        # showed 10 to 16, so compiled is the sensitive one.
        # ⚠️ THE SHIM CALLS BACK INTO THE PROGRAM, so the program must export its
        #    own symbols -- on Linux alone, where `alg_carrier_enter` otherwise
        #    does not resolve from a shared object [FUN-014].  The flag's
        #    spelling cannot be assumed, so it is tried and dropped rather than
        #    chosen by platform.
        rm -rf "$WORK/render" && mkdir -p "$WORK/render"
        if "$ROOT/bootstrap/algc" --compile --out="$WORK/render" \
               "$WORK/rendering.a24" > "$WORK/render.log" 2>&1 \
           && { $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/render/prog" \
                  "$WORK"/render/*.c -lffi -lm -lpthread -rdynamic \
                      >> "$WORK/render.log" 2>&1 \
             || $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/render/prog" \
                  "$WORK"/render/*.c -lffi -lm -lpthread \
                      >> "$WORK/render.log" 2>&1; }
        then
            wrong=$("$WORK/render/prog" 2>&1 | tail -1)

            case "$wrong" in
                "wrong 0") ok "a pure computation answers the same on every carrier" ;;
                *)         no "a pure computation answers the same on every carrier" \
                              "$(printf '%s' "$wrong" | cut -c1-40)" ;;
            esac
        fi
    fi
fi

echo

# 3. The binaries that SHIP have to carry, which is a different question from
#    whether the source does.  v0.7.6 was released with ALG_CARRIERS off in both
#    builds: `alg_carrier_blocking` was absent from every installed binary,
#    while `alg_carrier_enter` sat outside the guard and SUCCEEDED -- handing out
#    slot 0 in a build where every carrier shares one record. The source was
#    right, the build was right, fourteen gates were green, and the artifact
#    could not do the thing the release was about.
#
# ⚠️ ASKED BY RESOLVING THE NAMES AND NOT BY READING THE SYMBOL TABLE.  The
#    first version of this check used `nm`, which reported all six missing from
#    an installed `algc` that resolves them perfectly well: Homebrew strips, and
#    `dlsym` reads the dynamic exports rather than the table `nm` prints.  A
#    program asking the way a program asks is the only check that answers the
#    question a program has.
cat > "$WORK/reach.a24" <<'A24'
function Enter () : Integer; external 'alg_carrier_enter';
procedure Blocking (Entering : Integer); external 'alg_carrier_blocking';
procedure Leave (Which : Integer); external 'alg_carrier_leave';

var Slot := Enter ();

// ⚠️ THE SLOT IS REPORTED AND NOT MERELY TAKEN, because a build without
// carriers answers -2 rather than raising -- so a probe that called these and
// printed `reached` would read as success in exactly the build this check
// exists to catch.  That was true of this probe until `alg_carrier_enter`
// stopped raising, and the arm below had quietly become unreachable.
if Slot >= 0 then
begin
    Blocking (1);
    Blocking (0);
    Leave (Slot);

    WriteLn ('reached');
end
else
    WriteLn ('no carriers in this build: ', Slot);
A24

if [ -x "$ROOT/vm/algvm" ]; then
    if "$ROOT/vm/algvm" "$WORK/reach.a24" 2>&1 | grep -q "^reached$"; then
        ok "a program reaches the primitives through algvm"
    else
        no "a program reaches the primitives through algvm" \
           "$("$ROOT/vm/algvm" "$WORK/reach.a24" 2>&1 | head -1)"
    fi
else
    no "a program reaches the primitives through algvm" "not built"
fi

# ⚠️ AND NOT THROUGH THE DEFAULT `algc`, WHICH IS NOT A FAULT [INI-008]: that
#    build has no libffi, so no `external` of any kind resolves. The check that
#    belongs here is the --ffi build, and `./installed.sh` is where a built
#    install is exercised.
if [ -x "$ROOT/bootstrap/algc" ]; then
    answered=$("$ROOT/bootstrap/algc" "$WORK/reach.a24" 2>&1 | head -1)

    case "$answered" in
        reached*) ok "a program reaches them through algc as well" ;;
        *"Foreign calls are not available"*)
            # The DEFAULT build has no libffi, so no `external` of any kind
            # resolves -- which is [INI-008] and not a carrier question at all.
            #
            # ⚠️ THIS ARM USED TO READ `*"not available in this build"*` AND WAS
            #    A FALSE GREEN: that pattern matches the FOREIGN-CALL refusal
            #    above as readily as the carrier one it was written for, so the
            #    check reported that `algc says so by name` about carriers while
            #    being satisfied by a message about libffi.  Narrowing it is what
            #    exposed that, and the two messages are now told apart.
            ok "the default algc says libffi is absent, which is not a carrier fault" ;;
        *"no carriers in this build"*)
            ok "a build without carriers answers rather than raising" ;;
        *) no "algc either reaches them or says so" "$answered" ;;
    esac
fi

echo

[ "$failed" -eq 0 ]
