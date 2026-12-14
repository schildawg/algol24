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

Blocking (1);
Blocking (0);
Leave (Slot);

WriteLn ('reached');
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
        *"not available in this build"*)
            ok "algc says so by name rather than answering wrongly" ;;
        *) no "algc either reaches them or says so" "$answered" ;;
    esac
fi

echo

[ "$failed" -eq 0 ]
