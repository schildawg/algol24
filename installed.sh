#!/bin/sh
#
# The INSTALLED LAYOUT, which no other harness reaches.
#
# Every other gate runs from the repository root with a program's modules beside
# it, so none of them asks the question a package manager asks: can a program in
# some other directory reach a unit that was installed somewhere else?  Two
# portability defects hid in that gap and neither was reachable from any of the
# 265 corpus cases:
#
#   - FolderOf cut a path at '/' alone, so a Windows binary -- whose own path
#     arrives with backslashes -- found no install prefix at all.
#
#   - FileExists OPENS the path, and fopen on a DIRECTORY succeeds on macOS and
#     Linux and fails on Windows, so a tested lib directory was found on two
#     platforms and not the third.
#
# ⚠️ IT WOULD HAVE CAUGHT NEITHER OF THOSE ON A UNIX, and that was checked
# rather than assumed: with the directory test put back, this script still
# passes every check on macOS -- because fopen on a directory SUCCEEDS here,
# which is precisely why the defect reached Windows undetected.  So:
#
#   - run on Windows, where fopen on a directory fails, it has teeth for the
#     second defect, and the windows workflow runs it for that reason;
#
#   - the first defect is guarded platform-independently by a Parser unit test
#     that hands FolderOf a literal backslash, since no Unix path has one.
#
# What it does guard everywhere is the layout itself: that an installed unit is
# reachable by name at all, from both places a processor looks, under all three
# processors, and that a nearer unit still wins.  None of which any other gate
# asks.
#
# ⚠️ It builds a PREFIX rather than installing anything.  The processors answer
# from their own binary's path [MOD-002], so a copy of the binary in a scratch
# directory is a complete install as far as they are concerned -- and the test
# never touches the machine it runs on.
set -eu

ROOT=$(cd "$(dirname "$0")" && pwd)

[ -x "$ROOT/bootstrap/algc" ] || { echo "installed.sh: no bootstrap/algc -- run ./bootstrap/build.sh" >&2; exit 2; }

WORK=$(mktemp -d "${TMPDIR:-/tmp}/algol24-installed.XXXXXX")
trap 'rm -rf "$WORK"' EXIT

PASS=0
FAIL=0

check () {
    _what=$1; _want=$2; _got=$3

    if [ "$_got" = "$_want" ]; then
        PASS=$((PASS + 1))
    else
        FAIL=$((FAIL + 1))
        echo "  FAIL  $_what"
        echo "        wanted: $_want"
        echo "        got:    $_got"
    fi
}

# The unit an install provides, which the program will reach by its bare name.
unit_into () {
    mkdir -p "$1"
    cat > "$1/Greeting.a24" <<'UNIT'
/// A unit that exists only where it was installed.
unit Greeting;

/// Answers where it was found from, to prove which copy answered.
function Where () : String;
begin
    Exit 'installed';
end
UNIT
}

# ⚠️ TWO LAYOUTS, because the processors look in two places and only one of
# them was ever exercised by hand.  `lib` beside the binary is what the
# Homebrew formula makes; `bin/../share/algol24/lib` is the layout a package
# manager makes, and nothing had tried it at all.
for LAYOUT in beside share; do
    P="$WORK/$LAYOUT"
    mkdir -p "$P/bin"

    cp "$ROOT/bootstrap/algc" "$P/bin/"
    [ -x "$ROOT/vm/algvm" ] && cp "$ROOT/vm/algvm" "$P/bin/"

    case $LAYOUT in
        beside)
            unit_into "$P/bin/lib"
            # The runtime goes beside the binary too, which is where
            # RuntimeFolder looks first -- and RuntimeFolder had the same
            # separator defect, so --compile exercises it.
            cp "$ROOT/bootstrap/algol.c" "$ROOT/bootstrap/algol.h" "$P/bin/"
            ;;
        share)
            unit_into "$P/share/algol24/lib"
            mkdir -p "$P/share/algol24"
            cp "$ROOT/bootstrap/algol.c" "$ROOT/bootstrap/algol.h" "$P/share/algol24/"
            ;;
    esac

    # A directory with none of the library's files in it, which is the whole
    # point: the module is reached by its name and not by its path.
    mkdir -p "$P/work"
    printf "uses Greeting;\n\nWriteLn (Where ());\n" > "$P/work/prog.a24"

    cd "$P/work"

    check "$LAYOUT: interpreted" "installed" "$("$P/bin/algc" prog.a24 2>&1 | tail -1)"

    if [ -x "$P/bin/algvm" ]; then
        check "$LAYOUT: the machine" "installed" "$("$P/bin/algvm" prog.a24 2>&1 | tail -1)"
    fi

    # The COMPILED back end resolves modules at parse time like the others, and
    # emitting also asks RuntimeFolder for the runtime to copy in -- so this one
    # case covers both questions the binary's own path answers.
    mkdir -p "$P/work/out"

    if "$P/bin/algc" --compile --out="$P/work/out" prog.a24 >/dev/null 2>&1 &&
       "${CC:-cc}" -std=c11 -O2 -o "$P/work/prog" "$P/work/out"/*.c >/dev/null 2>&1; then
        check "$LAYOUT: compiled" "installed" "$("$P/work/prog" 2>&1 | tail -1)"
    else
        FAIL=$((FAIL + 1))
        echo "  FAIL  $LAYOUT: compiled -- did not emit or did not build"
    fi

    cd "$ROOT"
done

# ⚠️ NEARER WINS, and it is the half that keeps an install from changing what a
# program already means.  A unit beside the program must beat an installed one
# of the same name.
P="$WORK/beside"
cat > "$P/work/Greeting.a24" <<'UNIT'
/// A unit beside the program, which must win.
unit Greeting;

/// Answers where it was found from.
function Where () : String;
begin
    Exit 'beside the program';
end
UNIT

cd "$P/work"
check "nearer wins: interpreted" "beside the program" "$("$P/bin/algc" prog.a24 2>&1 | tail -1)"

if [ -x "$P/bin/algvm" ]; then
    check "nearer wins: the machine" "beside the program" "$("$P/bin/algvm" prog.a24 2>&1 | tail -1)"
fi

cd "$ROOT"

# And a module in NEITHER place names every place it looked, which is the
# diagnostic that found the second defect: an empty candidate list silently
# dropped a clause, so the message said which question had gone unanswered.
cd "$P/work"
printf "uses Nowhere;\n" > miss.a24
MISS=$("$P/bin/algc" miss.a24 2>&1 | head -1)
cd "$ROOT"

case $MISS in
    *"no Nowhere.a24 in"*"lib'"*) PASS=$((PASS + 1)) ;;
    *) FAIL=$((FAIL + 1))
       echo "  FAIL  a missing module names the installed folder"
       echo "        got: $MISS" ;;
esac

# ---------------------------------------------------------- a unit's shim --
#
# ⚠️ A UNIT THAT CALLS INTO C NEEDS ITS SHARED OBJECT FOUND TOO [FUN-017], and
# this is the only harness that can ask.  A module path that resolves the
# source and then fails at the first foreign call is the half-measure
# finished/PROPOSAL-LIBRARY-PATH.md predicted, and every other gate assumes it away by
# running from the repository root with everything beside it.  Measured before
# the search existed: a bare `dlopen` from the program's own directory does not
# find a library installed in the prefix, on any of the three platforms.
#
# ⚠️ IT BUILDS ITS OWN --ffi algc AND NEVER USES bootstrap/algc, because one of
# those fails 0174, 0210 and 0225 under the main corpus -- the trap vm/conform.sh
# avoids the same way.
#
# ⚠️ SKIPPED RATHER THAN FAILED where libffi or a shared library cannot be
# built here.  The bootstrap needs a C compiler and nothing else, so a gate
# that demanded libffi would make that untrue -- and this script runs in the
# windows workflow, where neither the link flags nor the suffix are the Unix
# ones.
case $(uname -s 2>/dev/null || echo unknown) in
    Darwin) SHIM=libprobeffi.dylib; GONE_SHIM=libnowhereffi.dylib
            HERE_SHIM=libhereffi.dylib
            SHIM_FLAGS="-dynamiclib" ;;
    Linux)  SHIM=libprobeffi.so;    GONE_SHIM=libnowhereffi.so
            HERE_SHIM=libhereffi.so
            SHIM_FLAGS="-shared -fPIC" ;;
    *)      SHIM=libprobeffi.dll;   GONE_SHIM=libnowhereffi.dll
            HERE_SHIM=libhereffi.dll
            SHIM_FLAGS="-shared" ;;
esac

P="$WORK/shim"
mkdir -p "$P/bin" "$P/share/algol24/lib" "$P/work"

cat > "$WORK/probe.c" <<'C'
/* The whole of the C a unit needs, so that what is under test is where the
   shared object was found and nothing else. */
int alg_probe_twice(int n) { return n * 2; }
C

# The same symbol answering a DIFFERENT number, for the shadowing checks below:
# which copy ran is then readable from the output rather than inferred.
cat > "$WORK/thrice.c" <<'C'
int alg_probe_twice(int n) { return n * 3; }
C

if "${CC:-cc}" -std=c11 -O2 -DALG_FFI -o "$P/bin/algc" "$ROOT"/bootstrap/*.c -lffi -lm \
        > "$WORK/shim.log" 2>&1 &&
   "${CC:-cc}" $SHIM_FLAGS -o "$P/share/algol24/lib/$SHIM" "$WORK/probe.c" \
        >> "$WORK/shim.log" 2>&1; then

    cat > "$P/share/algol24/lib/Probe.a24" <<UNIT
/// A unit whose work is done in C, installed with its shim beside it.
unit Probe;

/// Doubles a number, in C.
function Twice (N : Integer) : Integer;
    external 'alg_probe_twice' in '$SHIM';
UNIT

    printf "uses Probe;\n\nWriteLn (Twice (21));\n" > "$P/work/prog.a24"

    # The library name holds no separator, so it is SEARCHED: the unit is
    # found by its name and the shim beside it, from a directory holding
    # neither.
    cd "$P/work"
    check "a shim is found where its unit is" "42" \
          "$("$P/bin/algc" prog.a24 2>&1 | tail -1)"

    # ⚠️ AND IN THE WORKING DIRECTORY, which a unit is found in [MOD-002] and a
    # shim was not until 0.4.1.  This is the shape a library is DEVELOPED in --
    # units and shims in one directory, the compiler installed elsewhere -- so
    # it was the first thing the library's own suite did and the first thing
    # that failed, on Linux alone.  macOS and Windows hid it by searching the
    # current directory in their own loaders, which is why only the platform
    # that does not could show it.
    cd "$ROOT"
    # shellcheck disable=SC2086
    "${CC:-cc}" $SHIM_FLAGS -o "$P/work/$HERE_SHIM" "$WORK/probe.c" \
        >> "$WORK/shim.log" 2>&1

    printf "function Here (N : Integer) : Integer;\n    external 'alg_probe_twice' in '%s';\n\nWriteLn (Here (21));\n" \
        "$HERE_SHIM" > "$P/work/here.a24"

    cd "$P/work"
    check "a shim is found in the working directory" "42" \
          "$("$P/bin/algc" here.a24 2>&1 | tail -1)"

    # And a shim that is nowhere names the places it looked, which is the
    # whole of that diagnostic's job: the commonest cause is a library
    # installed somewhere the processor does not look, and a message naming
    # only the library cannot tell that from one never installed.
    printf "function Gone (N : Integer) : Integer;\n    external 'alg_probe_twice' in '%s';\n\nWriteLn (Gone (1));\n" \
        "$GONE_SHIM" > "$P/work/miss.a24"

    GONE=$("$P/bin/algc" miss.a24 2>&1 | head -1)
    cd "$ROOT"

    case $GONE in
        *"Cannot open foreign library '$GONE_SHIM'"*"the system looks."*)
            PASS=$((PASS + 1)) ;;
        *) FAIL=$((FAIL + 1))
           echo "  FAIL  a missing shim names the places it looked"
           echo "        got: $GONE" ;;
    esac

    # ------------------------------- a shim SHADOWED by one in the working --
    #
    # ⚠️ [ERR-010]'s SEVENTH WARNING, AND THIS IS THE ONLY HARNESS THAT CAN
    # HOLD IT.  spec/spec.sh compares what two fixtures raise, and no fixture
    # can reach this one: every conformance and specification run is a build
    # without libffi [INI-008], where no library is opened at all.  So the rule
    # marks that line exempt from the comparison and names this script instead.
    #
    # The pairing [FUN-017] names: a unit taken from the working directory with
    # a shim taken from an install.  algol24-library reported what it costs to
    # leave unsaid -- its suite built eight shims and tested the installed
    # ones, so a Round rebuilt to answer a wrong number passed all 78 tests
    # covering it, under both processors and in silence.
    #
    # ⚠️ THE LOCAL SHIM ANSWERS A DIFFERENT NUMBER ON PURPOSE, so this says
    # which copy ran as well as whether anything was said.  A check asserting
    # only the warning would pass against a resolution that had quietly
    # changed.
    # shellcheck disable=SC2086
    if "${CC:-cc}" $SHIM_FLAGS -o "$P/work/$SHIM" "$WORK/thrice.c" \
            >> "$WORK/shim.log" 2>&1; then

        cd "$P/work"
        SHADOW=$("$P/bin/algc" prog.a24 2>&1)
        cd "$ROOT"

        check "a shadowed shim still answers from the install" "42" \
              "$(printf '%s\n' "$SHADOW" | tail -1)"

        check "and says so, naming the shape and no path" \
              "[WARN] '$SHIM' was resolved '../share/algol24/lib' beside the binary, and a file of that name is in the working directory." \
              "$(printf '%s\n' "$SHADOW" | grep '^\[WARN\]' | head -1)"

        # ⚠️ AND IT IS HEARD UNDER --test, WHICH IS THE WHOLE POINT.  The
        # runtime's ordinary error line returns early while a test runs, so
        # that a test body's output does not interleave with the report --
        # and a test suite is exactly what this warning exists to save.  Sent
        # down that path it would be silent in the one mode that matters and
        # would read as a feature that does not work.
        printf "uses Probe;\n\ntest 'the shim answers';\nbegin\n    AssertEqual (42, Twice (21));\nend\n\nbegin end\n" \
            > "$P/work/tested.a24"

        # ⚠️ `|| true` BECAUSE grep -c EXITS 1 ON ZERO, and this script is
        # `set -eu`: without it the run DIES at the first count of none, which
        # is precisely the state a broken diagnostic leaves -- so the check
        # below never ran and reported nothing, and the red probe read as the
        # check passing.  A count is data here, not a test.
        cd "$P/work"
        TESTED=$("$P/bin/algc" --test tested.a24 2>&1 | grep -c '^\[WARN\]' || true)
        cd "$ROOT"

        check "a shadowed shim is reported under --test too" "1" "$TESTED"

        # ⚠️ AND NOT WHERE THE TWO PATHS ARE ONE FILE, which is the half that
        # keeps it a scalpel.  A project developing shims can put a copy of
        # the processor in its own directory so the search finds them first --
        # the answer offered to algol24-library -- and then `beside the
        # binary` and `the working directory` name the same place.  Decided on
        # existence alone this fired on every run of exactly that arrangement.
        cp "$P/bin/algc" "$P/work/algc"

        cd "$P/work"
        OWNED=$(./algc prog.a24 2>&1)
        cd "$ROOT"

        check "the local shim answers when the binary sits beside it" "63" \
              "$(printf '%s\n' "$OWNED" | tail -1)"

        check "and nothing is said, the two paths being one file" "0" \
              "$(printf '%s\n' "$OWNED" | grep -c '^\[WARN\]' || true)"

        rm -f "$P/work/algc" "$P/work/$SHIM" "$P/work/tested.a24"
    else
        FAIL=$((FAIL + 1))
        echo "  FAIL  could not build the shadowing shim"
    fi

    # ------------------------------------------- a shim INSIDE the program --
    #
    # ⚠️ NO LIBRARY NAME MEANS THE RUNNING PROGRAM [FUN-014], AND THAT IS A
    # PROPERTY OF THE LINK.  A shim compiled into the program is reached by a
    # by-name lookup only if the executable EXPORTS its own symbols, which an
    # ELF binary does not do unless it was linked to: `-rdynamic`.  Without it
    # the program builds and then answers `No foreign symbol` at its first
    # call, on Linux alone -- Mach-O needs nothing and PE wants
    # --export-all-symbols, so macOS and Windows hide it.
    #
    # ⚠️ NOTHING ELSE HERE BUILDS THIS SHAPE, which is why it was found
    # downstream rather than by a gate.  Every other check loads a shim from a
    # FILE; a program that links its own C and resolves it from itself is what
    # a self-contained application is, and algol24-library's example app is
    # one.  It answered `No foreign symbol 'alg_random_seed'` there, with a
    # comment in its build script asserting ELF needed no flag.
    #
    # ⚠️ IT ALSO EXERCISES THE libm HALF of that rule, since the emitted
    # program links -lm and calls a bare `external 'atan'` -- the two things a
    # build has to arrange for [FUN-014] to mean what it says, in one check.
    EXPORT_FLAG=''
    case $(uname -s 2>/dev/null || echo unknown) in
        Darwin) ;;
        Linux)  EXPORT_FLAG='-rdynamic' ;;
        *)      EXPORT_FLAG='-Wl,--export-all-symbols' ;;
    esac

    mkdir -p "$P/self"
    printf "function Twice (N : Integer) : Integer;\n    external 'alg_probe_twice';\n\nfunction ATan (X : Double) : Double;\n    external 'atan';\n\nWriteLn (Twice (21), ' ', ATan (0.0));\n" \
        > "$P/self/prog.a24"

    # shellcheck disable=SC2086
    if "$P/bin/algc" --compile --out="$P/self" "$P/self/prog.a24" \
            >> "$WORK/shim.log" 2>&1 &&
       "${CC:-cc}" -std=c11 -O2 -DALG_FFI $EXPORT_FLAG -o "$P/self/prog" \
            "$P/self"/*.c "$WORK/probe.c" -lffi -lm \
            >> "$WORK/shim.log" 2>&1; then

        check "a shim linked into the program is reached by name" "42 0.0" \
              "$("$P/self/prog" 2>&1 | tail -1)"
    else
        FAIL=$((FAIL + 1))
        echo "  FAIL  a program with its shim linked in would not build"
        tail -3 "$WORK/shim.log" | sed 's/^/        /'
    fi
else
    cd "$ROOT"
    echo "  note: no --ffi algc or no shared library here, so [FUN-017] goes unasked"
fi

echo
echo "the installed layout:  $PASS passed, $FAIL failed."

[ "$FAIL" -eq 0 ] || exit 1

echo
echo "OK: a program reaches an installed unit by name, from a directory holding"
echo "    none of its files, and a nearer unit of that name still wins."
