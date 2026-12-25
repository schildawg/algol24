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
#    Each platform spells a thread-local access its own way: Mach-O, ELF on
#    AArch64, ELF on x86-64, and the dynamic model.
tls='TLVPPAGE\|__tls_get_addr\|tpidr_el0\|%fs:.*tpoff\|_tlv_bootstrap\|@TLVP'
on=$($CC $CFLAGS -DALG_CARRIERS -S -o - "$WORK/on/algol.c" 2>/dev/null | grep -c "$tls" || true)
off=$($CC $CFLAGS -S -o - "$WORK/off/algol.c" 2>/dev/null | grep -c "$tls" || true)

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

# ⚠️ IN A SUBSHELL, because `bounded` is a FUNCTION: in a POSIX shell an
#    assignment written before a function call stays set after it, and
#    exported.  Written bare, this set every later check collecting every 5,000
#    iterations, which nothing chose: counted, it gave checks 7 and 13 tens of
#    thousands of collections their own comments say they do not need, and
#    gave 14 and 15 theirs, which now ask for it.  Check 23 found it, by
#    collecting in one stop where it had to mark in slices.
( ALG_COLLECT_EVERY=5000 bounded "$WORK/on/many" ) && state=0 || state=$?

case "$state" in
    0) ok "four carriers allocating and collecting" ;;
    2) no "four carriers allocating and collecting" "HUNG -- attach lldb and read thread backtrace all" ;;
    *) no "four carriers allocating and collecting" "$(tail -1 "$WORK/out")" ;;
esac


#    And carriers that END while another is collecting must not leave it waiting.
#
# ⚠️ THE CHECK ABOVE MET THIS ONE RUN IN SEVENTEEN, so it went green for
#    releases with the fault in it.  A carrier ending is what matters and there
#    were four of them a run; here there are two thousand, started together.
cat > "$WORK/on/ending.c" <<'EOF'
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include "algol.h"
static volatile int here = 0;
static void *carrier(void *arg) {
    int me = alg_carrier_enter();
    /* Together, and ending at different moments. */
    __atomic_add_fetch(&here, 1, __ATOMIC_SEQ_CST);
    alg_carrier_blocking(1);
    while (__atomic_load_n(&here, __ATOMIC_SEQ_CST) < 4) sched_yield();
    alg_carrier_blocking(0);
    for (long i = 0; i < 200 + 100 * (long)arg; i++) {
        (void)alg_list();
        alg_safe_point();
        if (i % 50 == 49) (void)alg_collected();
    }
    alg_carrier_leave(me);
    return NULL;
}
int main(int argc, char **argv) {
    pthread_t t[4];
    alg_set_arguments(argc, argv);
    (void)alg_carrier_enter();
    for (int round = 0; round < 500; round++) {
        here = 0;
        for (int i = 0; i < 4; i++) pthread_create(&t[i], NULL, carrier, (void *)(long)i);
        alg_carrier_blocking(1);
        for (int i = 0; i < 4; i++) pthread_join(t[i], NULL);
        alg_carrier_blocking(0);
    }
    printf("2000 ended\n");
    return 0;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o ending ending.c algol.c -lpthread 2>/dev/null )

bounded "$WORK/on/ending" && state=0 || state=$?

case "$state" in
    0) ok "a carrier that ends does not leave a collection waiting" ;;
    2) no "a carrier that ends does not leave a collection waiting" "HUNG" ;;
    *) no "a carrier that ends does not leave a collection waiting" "$(tail -1 "$WORK/out")" ;;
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
           && ( cd "$WORK/stalled" && { $CC $CFLAGS -DALG_CARRIERS -DALG_FFI \
                  -o prog ./*.c -lpthread -lffi -lm -rdynamic 2>/dev/null \
                || $CC $CFLAGS -DALG_CARRIERS -DALG_FFI \
                  -o prog ./*.c -lpthread -lffi -lm 2>/dev/null; } )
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
           && ( cd "$WORK/leaving" && { $CC $CFLAGS -DALG_CARRIERS -DALG_FFI \
                  -o prog ./*.c -lpthread -lffi -lm -rdynamic 2>/dev/null \
                || $CC $CFLAGS -DALG_CARRIERS -DALG_FFI \
                  -o prog ./*.c -lpthread -lffi -lm 2>/dev/null; } )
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

# 10. The roster GIVES A SLOT BACK, so matched pairs of enter and leave do not
#     exhaust it.
#
# ⚠️ THE NUMBER IS THE CHECK AND THE EXIT STATUS IS NOT. A roster that leaks
#    answers a slot that CLIMBS and then refuses; one that reuses answers the
#    same small number every round. Both run to completion, so comparing the
#    slot is the only thing that tells them apart -- `algol24-library` found
#    L-14 exactly this way, by printing the slot rather than by anything going
#    wrong.
cat > "$WORK/on/rounds.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include "algol.h"
#define PER_ROUND 10
#define ROUNDS    12
static int32_t slots[PER_ROUND];
static void *worker(void *arg) {
    long me = (long)arg;
    int32_t slot = alg_carrier_enter();
    slots[me] = slot;
    if (slot >= 0) {
        volatile Value mine = alg_list();
        int32_t saved = alg_root_top;
        alg_root(&mine, 1);
        mine = alg_list_keep(mine, alg_int((int)me));
        alg_safe_point();
        alg_root_top = saved;
        alg_carrier_leave(slot);
    }
    return NULL;
}
static int round_of(int many) {
    pthread_t t[PER_ROUND];
    int highest = -1;
    for (long i = 0; i < many; i++) { slots[i] = -99; pthread_create(&t[i], NULL, worker, (void *)i); }
    alg_carrier_blocking(1);
    for (int i = 0; i < many; i++) pthread_join(t[i], NULL);
    alg_carrier_blocking(0);
    for (int i = 0; i < many; i++) if (slots[i] > highest) highest = slots[i];
    return highest;
}
int main(int argc, char **argv) {
    int worst = -1;
    alg_set_arguments(argc, argv);
    (void)alg_carrier_enter();
    for (int r = 0; r < ROUNDS; r++) {
        int highest = round_of(PER_ROUND);
        if (highest < 0) { printf("refused at round %d\n", r + 1); return 1; }
        if (highest > worst) worst = highest;
    }
    /* 120 registrations, ten at a time: a roster that counts occupancy never
       reaches the cap, where one that counts registrations refuses at 64. */
    printf("highest slot %d over %d registrations\n", worst, ROUNDS * PER_ROUND);
    return worst >= PER_ROUND + 4 ? 1 : 0;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o rounds rounds.c algol.c -lpthread 2>/dev/null )

bounded "$WORK/on/rounds" && state=0 || state=$?

case "$state" in
    0) ok "the roster gives a slot back ($(tail -1 "$WORK/out"))" ;;
    2) no "the roster gives a slot back" "HUNG" ;;
    *) no "the roster gives a slot back" "$(tail -1 "$WORK/out")" ;;
esac


# 11. Carriers that COME AND GO while another collects answer correctly.
#
# ⚠️ THIS IS THE CHECK THE SLOT LEAK WAS HIDING, which is why it arrives beside
#    the one above. With a slot never given back, a program churning carriers
#    got 64 registrations and then `alg_carrier_enter` answered -1 for ever --
#    so this probe raced for a fraction of a second, did nothing for the rest of
#    the run and exited 0. A check that cannot fail reads exactly like a passing
#    one, and the count it prints is what says which it was.
cat > "$WORK/on/churn.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include "algol.h"
static volatile int running = 1;
static volatile int made = 0;
static volatile int wrong = 0;
static void *churning(void *ignored) {
    (void)ignored;
    while (running) {
        int32_t slot = alg_carrier_enter();
        if (slot >= 0) {
            int32_t saved = alg_root_top;
            volatile Value mine = alg_list();
            alg_root(&mine, 1);
            for (int i = 0; i < 60; i++) mine = alg_list_keep(mine, alg_int(i));
            alg_safe_point();
            if (alg_subscript_get(mine, alg_int(59)).integer != 59) { wrong = 1; running = 0; }
            made++;
            alg_root_top = saved;
            alg_carrier_leave(slot);
        }
    }
    return NULL;
}
int main(int argc, char **argv) {
    pthread_t t[4];
    alg_set_arguments(argc, argv);
    (void)alg_carrier_enter();
    for (int i = 0; i < 4; i++) pthread_create(&t[i], NULL, churning, NULL);
    /* ⚠️ UNTIL ENOUGH CARRIERS HAVE COME AND GONE, and 2000 collections at
       least.  2000 alone took 50 ms on Linux, where a carrier waiting for a
       stop to end is slow to wake and the next stop has begun: 40 to 780
       registrations from one binary.  The bound is what a starved roster
       reaches, and the count below still says so. */
    for (int i = 0; (i < 2000 || made < 200) && i < 400000 && running; i++) {
        for (int j = 0; j < 50; j++) { Value r = alg_list(); r = alg_list_keep(r, alg_int(j)); (void)r; }
        alg_collect();
    }
    running = 0;
    alg_carrier_blocking(1);
    for (int i = 0; i < 4; i++) pthread_join(t[i], NULL);
    alg_carrier_blocking(0);
    /* Under 200 means the roster stopped handing out slots and this tested
       almost nothing, which is a failure of the CHECK and reported as one. */
    printf("%d carriers came and went, %s\n", made, wrong ? "WRONG" : "all correct");
    if (wrong) return 1;
    return made < 200 ? 2 : 0;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o churn churn.c algol.c -lpthread 2>/dev/null )

bounded "$WORK/on/churn" && state=0 || state=$?

case "$state" in
    0) ok "carriers come and go while another collects ($(tail -1 "$WORK/out"))" ;;
    1) no "carriers come and go while another collects" "$(tail -1 "$WORK/out")" ;;
    2) no "carriers come and go while another collects" \
          "either HUNG, or too few registrations to have tested anything: $(tail -1 "$WORK/out")" ;;
    *) no "carriers come and go while another collects" "$(tail -1 "$WORK/out")" ;;
esac

# 12. ENTER AND LEAVE ARE A PAIR, so the obvious shape does not evict a thread
#     that was already registered -- main most of all.
#
# ⚠️ A GUARD ON THE ARGUMENT WOULD NOT CATCH THIS, which is why the check asks
#    about main's slot rather than about the call. The evicting call passes the
#    caller's OWN slot, `enter` having answered it idempotently, so
#    `which != carrier_slot` is false and a test for leaving someone else's
#    slot stays green while main goes off the roster. `algol24-library` shipped
#    exactly this pair, and every program of theirs that reached a carrier ran
#    with main's roots unmarked.
cat > "$WORK/on/paired.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include "algol.h"
static int32_t fresh_slot = -99;
static void *fresh(void *ignored) {
    (void)ignored;
    fresh_slot = alg_carrier_enter();
    if (fresh_slot >= 0) alg_carrier_leave(fresh_slot);
    return NULL;
}
int main(int argc, char **argv) {
    pthread_t f;
    alg_set_arguments(argc, argv);
    if (alg_carrier_slot() != 0) { printf("main is not carrier 0\n"); return 1; }
    /* The shape a shim writes: enter, use, leave -- ten times, on main. */
    for (int i = 0; i < 10; i++) {
        int32_t mine = alg_carrier_enter();
        if (mine != 0) { printf("enter answered %d, not main's own 0\n", (int)mine); return 1; }
        alg_carrier_leave(mine);
        if (alg_carrier_slot() != 0) {
            printf("main evicted itself on paired call %d\n", i + 1);
            return 1;
        }
    }
    /* And main still holds 0, so a new carrier must NOT be given it. */
    pthread_create(&f, NULL, fresh, NULL);
    alg_carrier_blocking(1);
    pthread_join(f, NULL);
    alg_carrier_blocking(0);
    if (fresh_slot == 0) { printf("a fresh carrier was given main's slot 0\n"); return 1; }
    printf("main kept slot 0 across 10 paired calls; a fresh carrier got %d\n", (int)fresh_slot);
    return 0;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o paired paired.c algol.c -lpthread 2>/dev/null )

bounded "$WORK/on/paired" && state=0 || state=$?

case "$state" in
    0) ok "entering and leaving are a pair ($(tail -1 "$WORK/out"))" ;;
    2) no "entering and leaving are a pair" "HUNG" ;;
    *) no "entering and leaving are a pair" "$(tail -1 "$WORK/out")" ;;
esac

# 13. A SHORT-CIRCUIT OPERAND IS PER CARRIER, so two of them evaluating one
#     `and` do not answer each other's operand.
#
# ⚠️ IT IS A WRONG ANSWER AND NOTHING ELSE, which is why this drives the real
#    emitted expression rather than grepping for the declaration. `and` and `or`
#    yield an operand [EXP-010] and the back end materialises it into a numbered
#    slot; as a plain file-scope static, two carriers wrote one cell and the one
#    that short-circuited read the other's operand. `100 < 10 and 1 < 10`
#    answered TRUE about a hundred times in eighty million, silently, with no
#    diagnostic. algol24-library's L-15, found by ThreadSanitizer naming the
#    static while all 58 of their tests passed in the same run -- so no number
#    of green runs finds it, and the check has to be the arithmetic itself.
cat > "$WORK/short.a24" <<'A24'
function Both (A : Integer, B : Integer) : Boolean;
begin
    Exit A < 10 and B < 10;
end

WriteLn (Both (1, 2));
A24

mkdir -p "$WORK/on/short"

if [ -x "$ROOT/bootstrap/algc" ] \
   && "$ROOT/bootstrap/algc" --compile --out="$WORK/on/short" "$WORK/short.a24" >/dev/null 2>&1
then
    # The driver is appended to the GENERATED file, so it calls the real
    # emitted expression over the real slot.  One carrier short-circuits
    # (left false) and one does not; only the short-circuiting side can read
    # a slot the other wrote.
    cat >> "$WORK/on/short/short.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include <time.h>
static volatile int running = 1;
static long wrong = 0, rounds = 0;
static void *shorting(void *ignored) {
    (void)ignored;
    int32_t me = alg_carrier_enter();
    if (me < 0) return NULL;
    while (running) {
        if (alg_truthy(f_both(NULL, (Value[]){alg_int(100), alg_int(1)}, 2))) wrong++;
        alg_safe_point();
    }
    alg_carrier_leave(me);
    return NULL;
}
static void *lasting(void *ignored) {
    (void)ignored;
    int32_t me = alg_carrier_enter();
    if (me < 0) return NULL;
    while (running) {
        if (!alg_truthy(f_both(NULL, (Value[]){alg_int(1), alg_int(1)}, 2))) wrong++;
        rounds++;
        alg_safe_point();
    }
    alg_carrier_leave(me);
    return NULL;
}
int probe_main(void) {
    pthread_t a, b;
    struct timespec w = { 2, 0 };
    pthread_create(&a, NULL, shorting, NULL);
    pthread_create(&b, NULL, lasting, NULL);
    alg_carrier_blocking(1);
    nanosleep(&w, NULL);
    running = 0;
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    alg_carrier_blocking(0);
    printf("%ld rounds, %ld wrong\n", rounds, wrong);
    return wrong ? 1 : 0;
}
EOF
    # Run the probe AFTER the generated init, rather than instead of it.
    #
    # ⚠️ The prototype goes in too -- probe_main is defined at the END of the
    #    file and C99 has no implicit declarations -- and the probe must NOT
    #    itself call init_short, because a sed on that call replaces it in
    #    EVERY function that makes it.  Doing so made probe_main call itself,
    #    and an infinite recursion reads as a HUNG probe rather than as a
    #    broken one.  Both cost a red run here.
    sed -i.bak -e 's/^int main(int argc/int probe_main(void);\
int main(int argc/' -e 's/^    init_short();$/    init_short();\
    return probe_main();/' \
        "$WORK/on/short/short.c"

    if ( cd "$WORK/on/short" && $CC $CFLAGS -DALG_CARRIERS -o short *.c -lpthread 2>/dev/null )
    then
        bounded "$WORK/on/short/short" && state=0 || state=$?

        case "$state" in
            0) ok "a short-circuit operand is per carrier ($(tail -1 "$WORK/out"))" ;;
            2) no "a short-circuit operand is per carrier" "HUNG" ;;
            *) no "a short-circuit operand is per carrier" "$(tail -1 "$WORK/out")" ;;
        esac
    else
        no "a short-circuit operand is per carrier" "the probe did not build"
    fi
else
    no "a short-circuit operand is per carrier" "could not compile the program"
fi

# 14. The HANDOFF TABLE is parked into and run out of by several carriers at
#     once, and every handle answers.
#
# ⚠️ THIS CHECK WOULD NOT HAVE FOUND THE RACE IT WAS WRITTEN FOR, and saying so
#    is the point. `alg_carrier_call` read `handoff_live`/`handoff_work` and
#    cleared a slot with no lock where `alg_handoff` took one -- a torn read of
#    a bool on this hardware misbehaves rarely enough that no behavioural check
#    sees it. ThreadSanitizer found it, in algol24-library's build, and that
#    remains the instrument: `TSAN_OPTIONS=halt_on_error=0` over a probe like
#    this one reported six races before the lock and none after.
#
#    What this guards is the behaviour a BROKEN table shows: a slot handed to
#    two carriers, or one never given back. Seen red by making the release a
#    no-op, which exhausts the table and refuses.
cat > "$WORK/handoff.a24" <<'A24'
procedure Work ();
begin
end

WriteLn ('ready');
A24

mkdir -p "$WORK/on/handoff"

if [ -x "$ROOT/bootstrap/algc" ] \
   && "$ROOT/bootstrap/algc" --compile --out="$WORK/on/handoff" "$WORK/handoff.a24" >/dev/null 2>&1
then
    cat >> "$WORK/on/handoff/handoff.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include <stdatomic.h>
#include <time.h>
#define QUEUE 8
static atomic_long pending[QUEUE];
static atomic_int going = 1;
static atomic_long ran = 0, refused = 0;
static void *parker(void *ignored) {
    (void)ignored;
    int32_t me = alg_carrier_enter();
    if (me < 0) return NULL;
    while (atomic_load(&going)) {
        for (int i = 0; i < QUEUE; i++) {
            long empty = 0;
            if (atomic_load(&pending[i]) != 0) continue;
            Value h = alg_handoff(fn_work);
            /* CAS, or two parkers claim one ring slot and the loser is a
               LEAKED handle -- a table slot comes back only when its work is
               CALLED, so a lost handle exhausts it. */
            if (!atomic_compare_exchange_strong(&pending[i], &empty, (long)h.integer))
                alg_handoff_discard(h.integer);
        }
        alg_safe_point();
    }
    alg_carrier_leave(me);
    return NULL;
}
static void *runner(void *ignored) {
    (void)ignored;
    int32_t me = alg_carrier_enter();
    if (me < 0) return NULL;
    while (atomic_load(&going)) {
        for (int i = 0; i < QUEUE; i++) {
            long h = atomic_exchange(&pending[i], 0);
            if (h == 0) continue;
            if (alg_carrier_call((int64_t)h) == 0) atomic_fetch_add(&ran, 1);
            else atomic_fetch_add(&refused, 1);
        }
        alg_safe_point();
    }
    alg_carrier_leave(me);
    return NULL;
}
int probe_main(void) {
    pthread_t p[2], r[3];
    struct timespec w = { 2, 0 };
    for (int i = 0; i < 2; i++) pthread_create(&p[i], NULL, parker, NULL);
    for (int i = 0; i < 3; i++) pthread_create(&r[i], NULL, runner, NULL);
    alg_carrier_blocking(1);
    nanosleep(&w, NULL);
    atomic_store(&going, 0);
    for (int i = 0; i < 2; i++) pthread_join(p[i], NULL);
    for (int i = 0; i < 3; i++) pthread_join(r[i], NULL);
    alg_carrier_blocking(0);
    printf("%ld handoffs ran, %ld refused\n", atomic_load(&ran), atomic_load(&refused));
    return (atomic_load(&refused) > 0 || atomic_load(&ran) < 1000) ? 1 : 0;
}
EOF
    sed -i.bak -e 's/^int main(int argc/int probe_main(void);\
int main(int argc/' -e 's/^    init_handoff();$/    init_handoff();\
    return probe_main();/' "$WORK/on/handoff/handoff.c"

    if ( cd "$WORK/on/handoff" && $CC $CFLAGS -DALG_CARRIERS -o handoff *.c -lpthread 2>/dev/null )
    then
        # Collecting as it goes, because parked work is a root and the
        # marking walk reads the table.
        ( ALG_COLLECT_EVERY=5000 bounded "$WORK/on/handoff/handoff" ) && state=0 || state=$?

        case "$state" in
            0) ok "several carriers park and run handed work ($(tail -1 "$WORK/out"))" ;;
            2) no "several carriers park and run handed work" "HUNG" ;;
            *) no "several carriers park and run handed work" "$(tail -1 "$WORK/out")" ;;
        esac
    else
        no "several carriers park and run handed work" "the probe did not build"
    fi
else
    no "several carriers park and run handed work" "could not compile the program"
fi

echo

# 15. What the machine keeps ONE of per carrier, and what it keeps one of in all.
#
# ⚠️ SEVEN FAULTS IN ONE PROGRAM, and 0.8.5 fails five of its lines on the
#    machine and another compiled.  A register, a raise in flight and the
#    out-of-room flag were one per PROCESS where each carrier needs its own;
#    how a close is answered was one per CARRIER where the process has one.
#    `prism` reported the first two, from reading vm/Vm.a24 for a module
#    variable that was not `carrier var` -- which is the sweep to repeat.
#
# ⚠️ RUN THREE TIMES, because the raised values are a race.
#
# ⚠️ AND COLLECTING EVERY 5,000 ITERATIONS, which it was seen red under: one
#    of the seven is the machine's collection tick, and growth alone collects
#    five times in a run where this collects nearly four hundred.
if [ -f "$ROOT/spike/carriers/machine.a24" ] && [ -f "$WORK/libpoolshim.so" ]; then
    # $1 is whether a job runs out of room: the machine reports that and goes
    # on, where compiled code has spent its C stack.
    widened () {
        awk -v room="$1" 'BEGIN { print "function Crowded () : Integer; begin var T := 0;"
                                  for (i = 0; i < 300; i++) printf "T := T + %d;\n", i
                                  print "Exit T; end"
                                  printf "var RunsOutToo := %s;\n", room }'
        sed "s|'libpoolshim.so'|'$WORK/libpoolshim.so'|g" "$ROOT/spike/carriers/machine.a24"
    }
    widened True > "$WORK/machine.a24"
    widened False > "$WORK/compiled.a24"

    # Every line must end in ok, and all seven must be there.
    all_ok () { [ "$(grep -c ' ok$' "$1")" = 7 ] && [ "$(grep -vc ' ok$' "$1")" = 0 ]; }

    printf '#!/bin/sh\nexec "%s" "%s"\n' "$ROOT/vm/algvm" "$WORK/machine.a24" > "$WORK/onvm"
    chmod +x "$WORK/onvm"

    why=""
    for go in 1 2 3; do
        ( ALG_COLLECT_EVERY=5000 bounded "$WORK/onvm" ) || true
        all_ok "$WORK/out" || { why="$(grep -v ' ok$' "$WORK/out" | head -1) (run $go)"; break; }
    done
    [ -z "$why" ] && ok "the machine's state is each carrier's own" \
                  || no "the machine's state is each carrier's own" "$why"

    rm -rf "$WORK/compiled" && mkdir -p "$WORK/compiled"
    if "$ROOT/bootstrap/algc" --compile --out="$WORK/compiled" "$WORK/compiled.a24" \
           > "$WORK/compiled.log" 2>&1 \
       && { $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/compiled/prog" \
              "$WORK"/compiled/*.c -lffi -lm -lpthread -rdynamic >> "$WORK/compiled.log" 2>&1 \
         || $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/compiled/prog" \
              "$WORK"/compiled/*.c -lffi -lm -lpthread >> "$WORK/compiled.log" 2>&1; }
    then
        ( ALG_COLLECT_EVERY=5000 bounded "$WORK/compiled/prog" ) || true
        all_ok "$WORK/out" && ok "and the same program compiled" \
            || no "and the same program compiled" "$(grep -v ' ok$' "$WORK/out" | head -1)"
    else
        no "and the same program compiled" "it did not build"
    fi
else
    no "the machine's state is each carrier's own" "the probe is missing"
fi

echo

# 16. A `carrier var` is a root in a build WITHOUT carriers.
#
# ⚠️ THE RELEASED BINARIES CANNOT SHOW THIS: they define ALG_CARRIERS, and the
#    fault was in the other half of that #if, which is what a program compiled
#    by hand gets.  Its table was dropped there on the strength of a comment
#    saying the variables were already roots.
cat > "$WORK/rooted.a24" <<'A24'
carrier var Held := [1, 2, 3];

// The size class Held is in, so that a body released by mistake is handed out
// again: a case that churned another would pass with the fault in place.
procedure Churn ();
begin
    for var I : Integer := 0; I < 300000; I := I + 1 do
    begin
        var X := [I, I, I];
    end
end

Churn ();
WriteLn (Held);
A24
rm -rf "$WORK/rooted" && mkdir -p "$WORK/rooted"
if "$ROOT/bootstrap/algc" --compile --out="$WORK/rooted" "$WORK/rooted.a24" > /dev/null 2>&1 \
   && $CC $CFLAGS -o "$WORK/rooted/prog" "$WORK"/rooted/*.c -lm 2>/dev/null
then
    held=$(ALG_COLLECT_EVERY=50 "$WORK/rooted/prog" 2>&1 | head -1)
    [ "$held" = "[1, 2, 3]" ] && ok "a carrier var is a root without carriers too" \
        || no "a carrier var is a root without carriers too" "$held"
else
    no "a carrier var is a root without carriers too" "it did not build"
fi

echo

# 17. A carrier that runs out of stack says so, as main does.
#
# ⚠️ AN ALTERNATE SIGNAL STACK BELONGS TO ONE THREAD and only main was given
#    one, so a carrier's overflow ended the process by signal: no diagnostic,
#    and everything still buffered on stdout lost with it. `algol24-library`
#    met it as a compiled `Offload` exiting 132 with no output at all.
if [ -f "$WORK/libpoolshim.so" ]; then
    cat > "$WORK/deep.a24" <<A24
function AddJob (H : Integer) : Integer; external 'add_job' in '$WORK/libpoolshim.so';
function RunAll (T : Integer) : Integer; external 'run_all' in '$WORK/libpoolshim.so';
function Down (N : Integer) : Integer;
begin
    Exit Down (N + 1) + 1;
end
procedure Work ();
begin
    WriteLn (Down (0));
end
WriteLn ('before');
AddJob (Handoff (Work));
RunAll (1);
WriteLn ('after');
A24
    rm -rf "$WORK/deep" && mkdir -p "$WORK/deep"
    if "$ROOT/bootstrap/algc" --compile --out="$WORK/deep" "$WORK/deep.a24" > /dev/null 2>&1 \
       && { $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/deep/prog" "$WORK"/deep/*.c \
              -lffi -lm -lpthread -rdynamic 2>/dev/null \
         || $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/deep/prog" "$WORK"/deep/*.c \
              -lffi -lm -lpthread 2>/dev/null; }
    then
        bounded "$WORK/deep/prog" && state=0 || state=$?
        said=$(tr '\n' '|' < "$WORK/out")

        if [ "$state" = 70 ] && [ "$said" = "before|Uncaught: The call stack overflowed.|" ]
        then ok "a carrier that runs out of stack says so"
        else no "a carrier that runs out of stack says so" "exit $state, '$said'"
        fi
    else
        no "a carrier that runs out of stack says so" "it did not build"
    fi
fi

echo

# 18. A carrier that has left is not read again.
#
# ⚠️ ONLY A SANITIZER SEES THIS.  A `carrier var` lives in its thread's own
#    storage, the collector keeps a table of those addresses, and the storage is
#    freed when the thread ends.  Reading it back usually finds the old bytes,
#    so a plain run passes: `prism` found it under AddressSanitizer on 0.8.6,
#    where this repository's own machine had passed thirty runs of thirty.
if [ -f "$WORK/libpoolshim.so" ]; then
    cat > "$WORK/left.a24" <<'A24'
function AddJob (H : Integer) : Integer; external 'add_job' in 'libpoolshim.so';
function RunAll (T : Integer) : Integer; external 'run_all' in 'libpoolshim.so';
carrier var Mine := Nil;
procedure Work (); begin Mine := [1, 2, 3]; end
AddJob (Handoff (Work));
RunAll (1);
for var I := 0; I < 5; I := I + 1 do Collect ();
WriteLn ('collected');
A24
    sed "s|'libpoolshim.so'|'$WORK/libpoolshim.so'|g" "$WORK/left.a24" > "$WORK/left2.a24"
    printf 'int main(void){return 0;}\n' > "$WORK/asan.c"
    rm -rf "$WORK/left" && mkdir -p "$WORK/left"

    # Leaks are not the question: the arena is never freed, by design.
    ASAN_OPTIONS=detect_leaks=0; export ASAN_OPTIONS

    if ! { $CC -fsanitize=address -o "$WORK/asan" "$WORK/asan.c" && "$WORK/asan"; } > /dev/null 2>&1
    then
        echo "  a carrier that has left is not read again              NOT RUN -- no AddressSanitizer here"
    elif "$ROOT/bootstrap/algc" --compile --out="$WORK/left" "$WORK/left2.a24" > "$WORK/left.log" 2>&1 \
       && { $CC -std=c11 -O1 -g -fsanitize=address -DALG_FFI -DALG_CARRIERS -rdynamic \
              -o "$WORK/left/prog" "$WORK"/left/*.c -lffi -lm -lpthread >> "$WORK/left.log" 2>&1 \
         || $CC -std=c11 -O1 -g -fsanitize=address -DALG_FFI -DALG_CARRIERS \
              -o "$WORK/left/prog" "$WORK"/left/*.c -lffi -lm -lpthread >> "$WORK/left.log" 2>&1; }
    then
        if bounded "$WORK/left/prog" && grep -q '^collected$' "$WORK/out"; then
            ok "a carrier that has left is not read again"
        else
            no "a carrier that has left is not read again" "a collection read freed memory"
        fi
    else
        no "a carrier that has left is not read again" "it did not build"
    fi

    # And a coroutine's stack at the address of one that is over.  Each is left
    # with frames nobody returned from, whose marks were read as an overrun.
    cat > "$WORK/stacks.a24" <<'A24'
procedure Deep (N : Integer);
begin
    if N > 0 then Deep (N - 1); else Yield (N);
end

procedure Body ();
begin
    Deep (20);
end

for var R := 0; R < 50; R := R + 1 do
begin
    var C := Coroutine (Body);

    C.Resume ();

    if R mod 2 = 0 then C.Resume (); else C.Close ();

    C := Nil;
    Collect ();
end

WriteLn ('collected');
A24
    name="a coroutine's stack is reused under AddressSanitizer"
    mkdir -p "$WORK/stacks"

    if ! { $CC -fsanitize=address -o "$WORK/asan" "$WORK/asan.c" && "$WORK/asan"; } > /dev/null 2>&1
    then
        echo "  $name   NOT RUN -- no AddressSanitizer here"
    elif "$ROOT/bootstrap/algc" --compile --out="$WORK/stacks" "$WORK/stacks.a24" > "$WORK/stacks.log" 2>&1 \
       && $CC -std=c11 -O1 -g -fsanitize=address \
              -o "$WORK/stacks/prog" "$WORK"/stacks/*.c -lm >> "$WORK/stacks.log" 2>&1
    then
        if bounded "$WORK/stacks/prog" && grep -q '^collected$' "$WORK/out"; then
            ok "$name"
        else
            no "$name" "a new stack was reported as overrun"
        fi
    else
        no "$name" "it did not build"
    fi

    unset ASAN_OPTIONS
else
    no "a carrier that has left is not read again" "the shim is missing"
fi

echo

# Builds a probe that parks work for one carrier at a time: its name, and an
# awk program for the runtime it is built with, which may do nothing.
jobs_build () {
    rm -rf "$WORK/$1" && mkdir -p "$WORK/$1"
    sed "s|'libjobshim.so'|'$WORK/libjobshim.so'|g" \
        "$ROOT/spike/carriers/$1.a24" > "$WORK/$1.a24"

    "$ROOT/bootstrap/algc" --compile --out="$WORK/$1" "$WORK/$1.a24" > /dev/null 2>&1 || return 1

    awk "$2" "$ROOT/bootstrap/algol.c" > "$WORK/$1/algol.c"

    $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/$1/prog" "$WORK/$1"/*.c \
        -lffi -lm -lpthread -rdynamic 2>/dev/null \
      || $CC $CFLAGS -DALG_FFI -DALG_CARRIERS -o "$WORK/$1/prog" "$WORK/$1"/*.c \
        -lffi -lm -lpthread 2>/dev/null
}

$CC $CFLAGS -dynamiclib -undefined dynamic_lookup \
    -o "$WORK/libjobshim.so" "$ROOT/spike/carriers/job-shim.c" 2>/dev/null \
  || $CC $CFLAGS -shared -fPIC \
    -o "$WORK/libjobshim.so" "$ROOT/spike/carriers/job-shim.c" 2>/dev/null

# 19. A carrier asked the length of a text another carrier made answers for the
#     text that is there now.
#
# ⚠️ THE CACHE OF LENGTHS IS ONE PER CARRIER AND WAS FORGOTTEN BY ONE.  It is
#    keyed by address, the owner's collection used the address again, and only
#    the owner's cache was told: wrong lengths on every run, on every release
#    that had carriers.  Nothing is raised and nothing races.
name="a text's length is the text's, whoever collected"
if jobs_build lengths '{ print }'; then
    bounded "$WORK/lengths/prog" && state=0 || state=$?
    said=$(tail -1 "$WORK/out")
    case "$state $said" in
        "0 lengths wrong   : 0") ok "$name" ;;
        *) no "$name" "exit $state, $said" ;;
    esac
else
    no "$name" "it did not build"
fi

echo

# 20. What a carrier allocated comes back when it ends.
#
# ⚠️ NOT SEEN IN ANY OUTPUT, so the memory the runtime reports is compared at two
#    scales, as `collector.sh` does.  Everything a carrier allocated was named by
#    its own thread-locals and stayed behind: a megabyte each, 1001 MB for a
#    thousand of them.
name="ended carriers leave no memory behind"
if jobs_build ended '{ print }'; then
    # Less what counts collections, there being ten times as many.
    few=$(ALG_MEM_REPORT=1 "$WORK/ended/prog" 30 2>&1 | sed 's/, [0-9]* sweep.*//; /^.gc. /d')
    many=$(ALG_MEM_REPORT=1 "$WORK/ended/prog" 300 2>&1 | sed 's/, [0-9]* sweep.*//; /^.gc. /d')

    if printf '%s' "$few" | grep -q 'arena:' && [ "$few" = "$many" ]
    then ok "$name"
    else no "$name" "$(printf '%s' "$few" | grep arena:) for 30, $(printf '%s' "$many" | grep arena:) for 300"
    fi
else
    no "$name" "it did not build"
fi

echo

# 21. Marking and sweeping shared between threads, through many short rounds.
#
#     A heap this small is marked alone, so the probe's runtime has the floor
#     taken out and blocks of four, which puts forty thousand rounds and most of
#     the handing over into a few seconds.  ⚠️ THE EDIT IS CHECKED, since a
#     pattern that stopped matching would leave a probe that shares nothing.
name="collections shared between threads keep what is held"
if jobs_build rounds '/^#define MARK_ALONE/ { $3 = 0 } /^#define MARK_BLOCK / { $3 = 4 } { print }' \
   && grep -q '^#define MARK_ALONE 0$' "$WORK/rounds/algol.c" \
   && grep -q '^#define MARK_BLOCK 4$' "$WORK/rounds/algol.c"
then
    ALG_MARKERS=4; export ALG_MARKERS
    bounded "$WORK/rounds/prog" && state=0 || state=$?
    unset ALG_MARKERS

    case "$state $(tail -1 "$WORK/out")" in
        "0 0 wrong") ok "$name" ;;
        *) no "$name" "exit $state, $(tail -1 "$WORK/out")" ;;
    esac
else
    no "$name" "it did not build"
fi

echo

# 22. A program can read what its collections cost, on the machine and compiled.
#
#     Here and not in the corpus because an `external` needs libffi, which the
#     corpus's `algc` has not got [INI-008].
cp "$ROOT/spike/carriers/figures.a24" "$WORK/figures-vm.a24"
name="a program reads what collections cost, on the machine"
said=$("$ROOT/vm/algvm" "$WORK/figures-vm.a24" 2>&1 | tr '\n' ' ')
if [ "$said" = "counted timed live held returned " ]; then ok "$name"; else no "$name" "$said"; fi

name="and the same program, compiled"
if jobs_build figures '{ print }'; then
    said=$("$WORK/figures/prog" 2>&1 | tr '\n' ' ')
    if [ "$said" = "counted timed live held returned " ]; then ok "$name"; else no "$name" "$said"; fi
else
    no "$name" "it did not build"
fi

echo

# 23. Values moved between lists by four carriers while a collection marks in
#     slices are kept.
#
#     Marked in slices, a collection may have looked inside one list and not
#     yet the other; a box moved from the second into the first then lives only
#     where marking has been, and only the store that took it says so.  The
#     slices are as short as they go and ALG_INCREMENTAL_CHECK=1 walks what is
#     reachable before each sweep.  ⚠️ SEEN RED WITH THE SUBSCRIPT STORE'S
#     BARRIER TAKEN OUT, and green against an earlier probe that moved boxes
#     within ONE list -- where the barrier is never needed, since wherever a
#     box goes is marked along with the list.  ⚠️ AND IT MUST BE SEEN TO SLICE:
#     a collection that finishes in one stop needs no barrier either, so as
#     few stops as collections is a failure of the check, and said as one.
#
#     ⚠️ AND IT FIRST FAILED THAT WAY, because check 2's interval leaked into
#     every later check, and an interval collects in one stop.  See check 2.
cat > "$WORK/on/moved.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include "algol.h"
/* Each carrier keeps two lists of boxes and swaps boxes between them while
   the others allocate, so slices mark while lists are rewritten under them. */
#define BOXES 2000
static volatile int wrong = 0;
static void *carrier(void *arg) {
    long me = (long)arg;
    int32_t slot = alg_carrier_enter();
    int32_t saved = alg_root_top;
    /* Two lists of boxes, and a box swapped between them: one may be marked
       through while the other is not, which is what a store has to tell. */
    volatile Value held[2];
    held[0] = alg_list(); held[1] = alg_list();
    alg_root(held, 2);
    for (int side = 0; side < 2; side++)
        for (int i = 0; i < BOXES; i++)
            held[side] = alg_list_keep(held[side], alg_list_keep(alg_list(), alg_int(i)));
    unsigned seed = (unsigned)me * 7919u + 1;
    for (long round = 0; round < 400000; round++) {
        seed = seed * 1103515245u + 12345u;
        int a = (int)(seed % BOXES), b = (int)((seed / BOXES) % BOXES);
        volatile Value taken = alg_subscript_get(held[0], alg_int(a));
        alg_root(&taken, 1);
        alg_subscript_set(held[0], alg_int(a), alg_subscript_get(held[1], alg_int(b)));
        alg_subscript_set(held[1], alg_int(b), taken);
        alg_root_top--;
        (void)alg_list_keep(alg_list(), alg_int(round));
        if (round % 64 == 0) alg_safe_point();
    }
    long sum = 0;
    for (int side = 0; side < 2; side++)
        for (int i = 0; i < BOXES; i++) {
            Value box = alg_subscript_get(held[side], alg_int(i));
            sum += alg_subscript_get(box, alg_int(0)).integer;
        }
    /* Every box is only ever moved, so the sum of what they hold is fixed. */
    if (sum != (long)BOXES * (BOXES - 1)) wrong = 1;
    /* A box is never lost or made up, only moved and copied by value. */
    if (sum < 0) wrong = 1;
    alg_root_top = saved;
    alg_carrier_leave(slot);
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
    printf("%s, %lld collection(s) in %lld stop(s)\n", wrong ? "WRONG" : "all correct",
           (long long)alg_collections(), (long long)alg_collection_stops());
    return wrong;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o moved moved.c algol.c -lpthread 2>/dev/null )

name="values moved between lists while marking in slices are kept"
ALG_COLLECT_FLOOR=262144 ALG_SLICE_US=1 ALG_SLICE_GAP_US=0 ALG_INCREMENTAL_CHECK=1
export ALG_COLLECT_FLOOR ALG_SLICE_US ALG_SLICE_GAP_US ALG_INCREMENTAL_CHECK
bounded "$WORK/on/moved" && state=0 || state=$?
unset ALG_COLLECT_FLOOR ALG_SLICE_US ALG_SLICE_GAP_US ALG_INCREMENTAL_CHECK

said=$(tail -1 "$WORK/out")
sliced=$(echo "$said" | awk '/collection\(s\) in/ { exit !($6 > $3) } { exit 1 }' && echo yes || echo no)

case "$state $sliced $said" in
    "0 yes all correct"*) ok "$name (${said#all correct, })" ;;
    "0 no all correct"*)  no "$name" "it never marked in slices, so it tested nothing: $said" ;;
    *) no "$name" "exit $state, $said" ;;
esac

echo

# 24. A name folded on a carrier stays what it was, collected in one stop or
#     in slices.
#
#     A fold cache is a carrier's own and hands its answers out as Values, so
#     text held through the cache alone at a collection's start may be held
#     anywhere after it, and its slot taken by another name before the owner
#     sweeps.  Only the collecting carrier's cache was marked, which was
#     enough while only the collector's text was swept; 4684765 sweeps every
#     carrier's, and `prism`'s game read member names out of freed text on
#     its works carriers.  ⚠️ SEEN RED AGAINST THAT COMMIT BOTH WAYS -- 495
#     collections in one stop, 573 in slices -- by comparing what each carrier
#     kept, since the checker walks the cache of the carrier that checks.
cat > "$WORK/on/folds.c" <<'EOF'
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "algol.h"
/* Each carrier folds names from a range wider than the fold cache, and keeps
   the answers in a list, so an answer may be held through the cache alone,
   handed out again by a hit, and its slot taken by another name. */
#define KEPT  2000
#define NAMES 20000
static volatile int wrong = 0;
static void *carrier(void *arg) {
    long me = (long)arg;
    int32_t slot = alg_carrier_enter();
    int32_t saved = alg_root_top;
    static __thread int named[KEPT];
    volatile Value held[1];
    held[0] = alg_list();
    alg_root(held, 1);
    for (int i = 0; i < KEPT; i++) { held[0] = alg_list_keep(held[0], alg_string("x")); named[i] = -1; }
    unsigned seed = (unsigned)me * 7919u + 1;
    char text[32];
    for (long round = 0; round < 300000; round++) {
        seed = seed * 1103515245u + 12345u;
        int at = (int)(seed % KEPT), n = (int)((seed / KEPT) % NAMES);
        if (round % 2) n = n % 512;            /* a few names often, so hits */
        snprintf(text, sizeof text, "Name%dOf%ld", n, me);
        alg_subscript_set(held[0], alg_int(at), alg_to_lower(alg_string(text)));
        named[at] = n;
        (void)alg_list_keep(alg_list(), alg_int(round));
        if (round % 64 == 0) alg_safe_point();
    }
    for (int i = 0; i < KEPT; i++) {
        if (named[i] < 0) continue;
        snprintf(text, sizeof text, "name%dof%ld", named[i], me);
        Value got = alg_subscript_get(held[0], alg_int(i));
        if (got.length != (int32_t)strlen(text) || memcmp(got.string, text, strlen(text)) != 0) wrong = 1;
    }
    alg_root_top = saved;
    alg_carrier_leave(slot);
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
    printf("%s, %lld collection(s) in %lld stop(s)\n", wrong ? "WRONG" : "all correct",
           (long long)alg_collections(), (long long)alg_collection_stops());
    return wrong;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o folds folds.c algol.c -lpthread 2>/dev/null )

for how in whole sliced; do
    name="names folded on four carriers are kept, collected $how"
    if [ "$how" = whole ]; then
        ( ALG_INCREMENTAL=0 ALG_COLLECT_FLOOR=262144 bounded "$WORK/on/folds" ) && state=0 || state=$?
    else
        ( ALG_SLICE_US=1 ALG_SLICE_GAP_US=0 ALG_INCREMENTAL_CHECK=1 ALG_COLLECT_FLOOR=262144 \
              bounded "$WORK/on/folds" ) && state=0 || state=$?
    fi

    said=$(tail -1 "$WORK/out")

    case "$state $said" in
        "0 all correct"*) ok "$name (${said#all correct, })" ;;
        *) no "$name" "exit $state, $said" ;;
    esac
done

# 25. THE PROFILE'S ENTRY POINTS ANSWER WHAT A UNIT IS WRITTEN AGAINST, and
# its report holds a line for each stop.  `algol24-library` finds these five
# by name at run time, so nothing at a link would notice one renamed or
# answering otherwise: 1 where it did something and 2 where it failed.
cat > "$WORK/on/profiled.c" <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include "algol.h"
static int wrong = 0;
static void expect(const char *what, int32_t got, int32_t want) {
    if (got != want) { printf("%s answered %d, not %d\n", what, (int)got, (int)want); wrong++; }
}
static void churn(void) {
    volatile Value held[1];
    int32_t saved = alg_root_top;
    held[0] = alg_list();
    alg_root(held, 1);
    for (int i = 0; i < 20000; i++) {
        Value made = alg_list_keep(alg_list(), alg_int(i));
        if (i % 50 == 0) held[0] = alg_list_keep(held[0], made);
    }
    alg_collect();
    alg_root_top = saved;
}
int main(int argc, char **argv) {
    alg_set_arguments(argc, argv);
    /* The whole run, with nothing asked of the entry points. */
    if (getenv("PROFILED_WHOLE") != NULL) { churn(); churn(); printf("all correct\n"); return 0; }
    expect("mark before a start", alg_profile_mark("before"), 1);
    expect("start", alg_profile_start(), 1);
    expect("start again", alg_profile_start(), 1);
    churn();
    expect("mark", alg_profile_mark("landed\nhere"), 1);
    churn();
    expect("write nowhere", alg_profile_write("/no/such/folder/at/all.prof"), 2);
    expect("write nothing", alg_profile_write(""), 2);
    expect("stop", alg_profile_stop(), 1);
    churn();                                    /* not counted */
    expect("write", alg_profile_write(getenv("PROFILED_FIRST")), 1);
    expect("reset", alg_profile_reset(), 1);
    expect("write after a reset", alg_profile_write(getenv("PROFILED_RESET")), 1);
    if (wrong == 0) printf("all correct\n");
    return wrong != 0;
}
EOF

( cd "$WORK/on" && $CC $CFLAGS -DALG_CARRIERS -o profiled profiled.c algol.c -lpthread 2>/dev/null )

name="the profile's entry points answer, and its report has a line for each stop"
( PROFILED_FIRST="$WORK/first.prof" PROFILED_RESET="$WORK/reset.prof" \
      bounded "$WORK/on/profiled" ) && state=0 || state=$?
said=$(tail -1 "$WORK/out")
stops=$(grep -c '^stop  at=.* kind=whole took=.* roots=.* mark=.* sweep=.* text=' "$WORK/first.prof" 2>/dev/null) || true
marks=$(grep -c '^mark  at=.* label=landed here$' "$WORK/first.prof" 2>/dev/null) || true
after=$(grep -c '^stop \|^mark ' "$WORK/reset.prof" 2>/dev/null) || true

case "$state $said $stops $marks $after" in
    "0 all correct 2 1 0") ok "$name" ;;
    *) no "$name" "exit $state, $said; $stops stop(s) for 2, $marks mark(s) for 1, $after line(s) after a reset" ;;
esac

# ... and ALG_PROFILE needs none of them: the whole run, written at exit.
name="ALG_PROFILE profiles a whole run and writes at exit"
( ALG_PROFILE="$WORK/whole.prof" PROFILED_WHOLE=1 bounded "$WORK/on/profiled" ) || true
head=$(head -1 "$WORK/whole.prof" 2>/dev/null) || true
stops=$(grep -c '^stop ' "$WORK/whole.prof" 2>/dev/null) || true

case "$head $stops" in
    "# Algol-24 profile "[1-9]*) ok "$name" ;;
    *) no "$name" "'$head', $stops stop(s)" ;;
esac

# 26. A PROFILE NAMES THE PROGRAM'S OWN FUNCTIONS ON THE MACHINE, which no
# native profiler can: it sees the machine's handlers.  The busiest function,
# its class, its line and its folded stack are all asked for, and the shares
# must add up -- a sampler that counted nothing would write a report too.
cat > "$WORK/sampled.a24" <<'EOF'
class Mesher;
var Made : Integer := 0;
begin
    function Carve (N : Integer) : Integer;
    begin
        var T := 0;
        for var I := 0; I < N; I := I + 1 do T := T + I mod 7;
        Exit T;
    end

    function Make (N : Integer) : Integer;
    begin
        Made := Made + 1;
        Exit Carve (N);
    end
end

function Idle (N : Integer) : Integer;
begin
    var T := 0;
    for var I := 0; I < N; I := I + 1 do T := T + 1;
    Exit T;
end

var M := Mesher ();
var Sum := 0;
for var Round := 0; Round < 20; Round := Round + 1 do Sum := Sum + M.Make (60000);
WriteLn (Sum + Idle (100000));
EOF

printf '#!/bin/sh\nexec "%s" "%s"\n' "$ROOT/vm/algvm" "$WORK/sampled.a24" > "$WORK/sampledvm"
chmod +x "$WORK/sampledvm"

name="a profile names the machine's own functions, lines and stacks"
( ALG_PROFILE="$WORK/sampled.prof" bounded "$WORK/sampledvm" ) && state=0 || state=$?
first=$(awk '/^## Functions/ { f = 1; next } f && !/^#/ { print $NF; exit }' "$WORK/sampled.prof" 2>/dev/null) || true
line=$(awk '/^## Lines/ { f = 1; next } f && !/^#/ { print $3, $4; exit }' "$WORK/sampled.prof" 2>/dev/null \
       | sed 's|.*/||') || true
stack=$(grep -c '^carrier 0;<script>;Mesher.Make;Mesher.Carve [0-9]' "$WORK/sampled.prof" 2>/dev/null) || true
share=$(awk '/^## Functions/ { f = 1; next } /^## Lines/ { f = 0 }
             f && $NF == "Mesher.Carve" { sub("%", "", $2); print ($2 > 60) }' "$WORK/sampled.prof" 2>/dev/null) || true

case "$state $first $line $stack $share" in
    "0 Mesher.Carve sampled.a24:7 1 1") ok "$name" ;;
    *) no "$name" "exit $state; busiest '$first' at '$line', $stack stack(s), over 60%: '$share'" ;;
esac

# 27. AND WHO MAKES THE GARBAGE, by kind.  The maker here makes a List and a
# piece of text each pass, IN STEP, which is what a fixed interval cannot
# count: every Nth thing was the text, and the report held 800,000 pieces of
# text and not one List.  Both must be there and near half each.
cat > "$WORK/made.a24" <<'EOF'
function Garbage (N : Integer) : Integer;
begin
    var Kept := List ();
    for var I := 0; I < N; I := I + 1 do
    begin
        var Row := [I, Str (I)];
        if I mod 50 = 0 then Kept.Add (Row);
    end
    Exit Kept.Length;
end

WriteLn (Garbage (200000));
EOF

printf '#!/bin/sh\nexec "%s" "%s"\n' "$ROOT/vm/algvm" "$WORK/made.a24" > "$WORK/madevm"
chmod +x "$WORK/madevm"

name="a profile counts what a function makes, by kind"
( ALG_PROFILE="$WORK/made.prof" ALG_PROFILE_ALLOC=512 bounded "$WORK/madevm" ) && state=0 || state=$?
kinds=$(awk '/^## Allocation/ { f = 1; next } /^## Folded/ { f = 0 }
             f && $4 == "Garbage" && ($3 == "List" || $3 == "text") {
                 sub("%", "", $2); if ($2 > 30 && $2 < 70 && $1 > 120000 && $1 < 280000) n++ }
             END { print n + 0 }' "$WORK/made.prof" 2>/dev/null) || true
folded=$(grep -c '^carrier 0;<script>;Garbage;List [0-9]' "$WORK/made.prof" 2>/dev/null) || true
( ALG_PROFILE="$WORK/none.prof" ALG_PROFILE_ALLOC=0 bounded "$WORK/madevm" ) || true
none=$(grep -c '^## Allocation' "$WORK/none.prof" 2>/dev/null) || true

case "$state $kinds $folded $none" in
    "0 2 1 0") ok "$name" ;;
    *) no "$name" "exit $state; $kinds kind(s) near half for 2, $folded folded, $none section(s) with none asked" ;;
esac

# ... and each carrier's stack apart, with what a carrier spent where no safe
# point reaches under a frame that says where.  The program is check 15's:
# main hands jobs to a pool and waits for it in a foreign call.
if [ -x "$WORK/onvm" ]; then
    name="a profile keeps the carriers apart, and names time spent away"
    ( ALG_PROFILE="$WORK/pool.prof" bounded "$WORK/onvm" ) || true
    many=$(awk '/^## Carriers/ { f = 1; next } /^## Functions/ { f = 0 } f && /carrier [0-9]/ { n++ } END { print n + 0 }' \
           "$WORK/pool.prof" 2>/dev/null) || true
    away=$(grep -c '^carrier [0-9]*;.*;\[\(foreign: [a-z_]*\|blocked\)\] [0-9]' "$WORK/pool.prof" 2>/dev/null) || true

    if [ "${many:-0}" -ge 2 ] && [ "${away:-0}" -ge 1 ]; then
        ok "$name ($many carriers)"
    else
        no "$name" "$many carrier(s), $away stack(s) ending away"
    fi
fi

echo

[ "$failed" -eq 0 ]
