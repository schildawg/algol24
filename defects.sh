#!/bin/sh
#
# THE DEFECT SWEEP, which is a harness only until it is green.
#
# Defects reported by two projects using the language -- shroom-slots
# (R-1..R-15, R-19..R-21) and algol24.com (D-1..D-3) -- each reduced to the
# smallest program that shows it, and each run under whichever processors
# disagree.  See finished/PLAN-0.2.4.md, where the same numbering carries the
# root cause for each of the first fifteen.
#
# ⚠️ NOT EVERY REPORT IS A DEFECT, and the third status is what says so.  R-20
# describes [TST-003] working as written, which is a HAZARD in the taxonomy the
# reporting projects use: nothing to repair, and still worth a check, so that
# the rule cannot drift without this going red.
#
# Plus what working through them has FOUND, which carries no R- or D- number
# because nobody reported it: BI-1, a built-in held as a value, and CE-1 and
# CE-2, two programs broken by a Char not equalling a one-character String.  A
# sweep that only ever checked what was reported would have shipped all three.
#
# Unlike every other gate here, this one is EXPECTED TO FAIL when written and
# its finish line is the release: a defect that stops reproducing is fixed, and
# the last line says how many are left.
#
# ⚠️ IT REPORTS WHAT IT SAW, not what a report claimed.  Three incoming claims
# did not survive being run -- R-2's second case is already fixed, R-11's
# "second half" is not a divergence, and R-13 is localised to one unit rather
# than to units being loaded -- so each check prints the observation and the
# script never takes a defect's status from the file that reported it.
#
# ⚠️ A defect that divides the processors is checked by COMPARING THEM, not
# against recorded text.  Seven of these are divergences, and the whole point of
# a divergence is that no single expected output exists: the check is that the
# three answers agree, which is also what keeps the check honest if the right
# answer is later decided differently than this script guesses.
set -eu

ROOT=$(cd "$(dirname "$0")" && pwd)
ALGC="$ROOT/bootstrap/algc"
ALGVM="$ROOT/vm/algvm"

[ -x "$ALGC" ]  || { echo "defects.sh: no bootstrap/algc -- run ./bootstrap/build.sh" >&2; exit 2; }
[ -x "$ALGVM" ] || { echo "defects.sh: no vm/algvm -- run ./vm/build.sh" >&2; exit 2; }

WORK=$(mktemp -d "${TMPDIR:-/tmp}/algol24-defects.XXXXXX")
trap 'rm -rf "$WORK"' EXIT

OPEN=0
FIXED=0

# Reports one defect.  $1 the tag, $2 one line saying what it is, $3 'open' or
# 'fixed', $4 what was seen.
report () {
    if [ "$3" = specified ]; then
        # ⚠️ NEITHER FIXED NOR REPRODUCING, and the third word is not a
        # softening.  A report may describe behaviour the specification
        # states, which is a HAZARD in the taxonomy the reporting projects
        # use: there is nothing to repair, and the check still belongs here
        # so that the rule cannot drift without this going red.
        FIXED=$((FIXED + 1))
        printf '  %-6s SPECIFIED   %s\n' "$1" "$2"
    elif [ "$3" = fixed ]; then
        FIXED=$((FIXED + 1))
        printf '  %-6s FIXED       %s\n' "$1" "$2"
    else
        OPEN=$((OPEN + 1))
        printf '  %-6s REPRODUCES  %s\n' "$1" "$2"
        printf '              %s\n' "$4"
    fi
}

# Compiles a program and runs it, answering its output.  Answers the cc errors
# instead when the emitted C does not build, since that IS the symptom for four
# of these.
# Drops a [WARN] line, and the color around it, from a capture that is about to
# be COMPARED between processors.
#
# ⚠️ `conform.sh`'s `render` already carries the reason and this harness did not:
# a warning is a diagnostic ABOUT a program rather than output OF it, and the
# front end being shared is exactly why the three processors raise one at
# different moments -- interpreted when the program runs, compiled when it is
# EMITTED, which `compiled` captures into a log of its own and never returns.
# So a warning present in two captures and absent from the third is AGREEMENT,
# and comparing it reports a divergence where there is none.  [ERR-010]'s
# seventh warning is the one that found this: R-9's own fixture returns
# `Exit this.W * 2` from a method declared Integer, which is an untyped
# expression to the checker, so two of the three captures grew a line.
#
# The checks that are ABOUT a warning read `emit.log` directly and are
# deliberately untouched by this.
#
# ⚠️ Color is STRIPPED here where `conform.sh` transliterates it, and the reason
# the two differ is what they compare.  That harness measures live output
# against a RECORDED fixture, where stripping is not injective and a wrong color
# would compare equal to a right one.  This one compares three live processors
# whose diagnostics all come from the same `Console`, so there is no second
# opinion about color for a comparison to catch.
spoken () {
    sed -e "s/$(printf '\033')\[[0-9;]*m//g" | { grep -av '^\[WARN\]' || true; }
}

compiled () {
    dir=$1; prog=$2
    rm -rf "$dir/out"; mkdir -p "$dir/out"
    if ! "$ALGC" --compile --out="$dir/out" "$prog" > "$dir/emit.log" 2>&1; then
        sed -n '1p' "$dir/emit.log"; return 0
    fi
    if ! cc -std=c11 -O0 -o "$dir/run" "$dir/out"/*.c > "$dir/cc.log" 2>&1; then
        grep -m1 'error:' "$dir/cc.log" | sed 's/.*error: //'; return 0
    fi
    "$dir/run" 2>&1 || true
}

echo
echo "The defect sweep -- fifteen reports, reduced, plus what they led to"
echo

# ---------------------------------------------------------------- group 1
# R-6, R-7, R-9, R-11: CEmitter resolves a bare name against a program-wide
# table, so an imported declaration beats the file's own and a unit's own
# member is reported missing.  All four are the compiled back end alone.
echo "1. CEmitter resolves a bare name against a program-wide table"

D=$WORK/r6; mkdir -p "$D"
printf 'unit phases;\ntype Phase = (Idle, Spinning, Done);\n' > "$D/phases.a24"
cat > "$D/r6.a24" <<'EOF'
uses phases;
var Spinning := false;
Spinning := true;
WriteLn (Spinning);
EOF
I=$("$ALGC" "$D/r6.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$D/r6.a24" 2>&1 | spoken || true)
C=$(compiled "$D" "$D/r6.a24" | spoken)
if [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report R-6 "a program var named after an imported enum member" fixed ''
else
    report R-6 "a program var named after an imported enum member" open \
        "interpreted '$I', machine '$V', compiled '$C' -- the assignment is discarded in silence"
fi

D=$WORK/r7; mkdir -p "$D"
printf "unit purse;\nfunction Money (N : Integer) : String;\nbegin\n    Exit Str (N);\nend\n" > "$D/purse.a24"
printf 'uses purse;\nvar Money := 5;\nWriteLn (Money);\n' > "$D/r7.a24"
I=$("$ALGC" "$D/r7.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$D/r7.a24" 2>&1 | spoken || true)
C=$(compiled "$D" "$D/r7.a24" | spoken)
if [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report R-7 "a program var named after an imported function" fixed ''
else
    report R-7 "a program var named after an imported function" open \
        "interpreted '$I', machine '$V', compiled '$C'"
fi

D=$WORK/r9; mkdir -p "$D"
cat > "$D/boxlib.a24" <<'EOF'
unit boxlib;
class Box;
var
    W : Integer;
begin
    constructor Init (W : Integer);
    begin
        this.W := W;
    end
    function Size () : Integer;
    begin
        Exit this.W * 2;
    end
    function Report () : Integer;
    begin
        Exit Size ();
    end
end
EOF
printf 'unit namer;\nfunction Size (N : Integer) : Integer;\nbegin\n    Exit N;\nend\n' > "$D/namer.a24"
printf 'uses boxlib;\nuses namer;\nvar B := Box (10);\nWriteLn (B.Report ());\n' > "$D/r9.a24"
I=$("$ALGC" "$D/r9.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$D/r9.a24" 2>&1 | spoken || true)
C=$(compiled "$D" "$D/r9.a24" | spoken)
if [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report R-9 "a unit's own method, broken by a name in another unit" fixed ''
else
    report R-9 "a unit's own method, broken by a name in another unit" open \
        "interpreted '$I', machine '$V', compiled '$C' -- the stub lands in boxlib.c, which nothing edited"
fi

D=$WORK/r11; mkdir -p "$D"
printf "unit shelf;\nprocedure Depth (Word : String, N : Integer);\nbegin\n    WriteLn (Word + Str (N));\nend\n" > "$D/shelf.a24"
cat > "$D/mid.a24" <<'EOF'
unit mid;
uses shelf;
const Depth := 260;
function Run (Ticks : Integer) : Integer;
begin
    var Grow := 1000;
    if Ticks < Depth then Grow := Ticks * 1000 div Depth;
    Exit Grow;
end
EOF
printf "uses shelf;\nuses mid;\nWriteLn (Run (100));\n" > "$D/r11.a24"
I=$("$ALGC" "$D/r11.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$D/r11.a24" 2>&1 | spoken || true)
C=$(compiled "$D" "$D/r11.a24" | spoken)
if [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report R-11 "a unit's own const named after an imported subprogram" fixed ''
else
    report R-11 "a unit's own const named after an imported subprogram" open \
        "interpreted '$I', machine '$V', compiled '$C'"
fi

# ⚠️ The strongest check of the four, and it is not any of their outputs: a
# program-wide grep of the emitted C for the error stub.  shroom-slots added
# exactly this after R-9 cost it an afternoon and found three latent aborts on
# the first run.
STUBS=0
for d in "$WORK"/r6 "$WORK"/r7 "$WORK"/r9 "$WORK"/r11; do
    [ -d "$d/out" ] || continue
    N=$(grep -ho 'alg_error("Undefined[^"]*"' "$d"/out/*.c 2>/dev/null | wc -l | tr -d ' ')
    STUBS=$((STUBS + N))
done
printf '         %s error stub(s) in the emitted C across the four\n' "$STUBS"
echo

# ---------------------------------------------------------------- group 2
echo "2. A built-in beats a field of 'this'"
D=$WORK/r1; mkdir -p "$D"
cat > "$D/r1.a24" <<'EOF'
class Thing;
var
    Pos    : Integer;
    Cursor : Integer;
begin
    constructor Init ();
    begin
        this.Pos    := 42;
        this.Cursor := 42;
    end
    function BareField () : Integer;   begin Exit Pos;    end
    function ControlCase () : Integer; begin Exit Cursor; end
end

var T := Thing ();
WriteLn (Str (T.BareField ()) + ' ' + Str (T.ControlCase ()));
EOF
I=$("$ALGC" "$D/r1.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$D/r1.a24" 2>&1 | spoken || true)
C=$(compiled "$D" "$D/r1.a24" | spoken)
if [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report R-1 "a class field named after a built-in, read bare inside the class" fixed ''
else
    report R-1 "a class field named after a built-in, read bare inside the class" open \
        "interpreted '$I', machine '$V', compiled '$C' -- the interpreter is the odd one out"
fi
echo

# ---------------------------------------------------------------- group 3
echo "3. One SourceCode holds every file"
D=$WORK/r3; mkdir -p "$D"
printf 'unit badunit;\nfunction Twice (N : Integer) : Integer;\nbegin\n    Exit N * 2\nend\n' > "$D/badunit.a24"
printf 'uses badunit;\nWriteLn (Twice (5));\n' > "$D/r3.a24"
OUT=$("$ALGC" "$D/r3.a24" 2>&1 || true)
# The fault is on line 4 of badunit.a24.  A correct report names that file.
if printf '%s' "$OUT" | grep -q 'badunit.a24'; then
    report R-3 "a syntax error names one file and quotes another" fixed ''
else
    # Strip the colour codes and the work directory, so the line says which
    # file was named and which file's text was quoted and nothing else.
    QUOTED=$(printf '%s' "$OUT" | sed 's/\x1b\[[0-9;]*m//g' \
                                | grep -m1 '^\[ERROR\] *[0-9]* |' \
                                | sed 's/^\[ERROR\] *//')
    report R-3 "a syntax error names one file and quotes another" open \
        "the fault is badunit.a24:4; the report names r3.a24 and quotes '$QUOTED'"
fi
echo

# ---------------------------------------------------------------- group 4
echo "4. The compiler knows and waits"
D=$WORK/r8; mkdir -p "$D"
printf 'unit helperu;\nfunction Helper () : Integer;\nbegin\n    Exit 7;\nend\n' > "$D/helperu.a24"
printf "WriteLn ('before');\nWriteLn (Helper ());\n" > "$D/r8.a24"
# ⚠️ The criterion is a WARNING, not a refusal, and that is the decided shape
# rather than a compromise.  A free name on a path that never runs is never
# resolved [DCL-007], so the program is legal and refusing it would forbid what
# the language permits -- see finished/PLAN-0.2.4.md item 4.  What was wrong was only
# that nothing said so while compiling.
rm -rf "$D/out"; mkdir -p "$D/out"
"$ALGC" --compile --out="$D/out" "$D/r8.a24" > "$D/emit.log" 2>&1 || true
if grep -q 'WARN.*Undefined variable' "$D/emit.log"; then
    report R-8 "a name nothing declares compiles without a word" fixed ''
else
    report R-8 "a name nothing declares compiles without a word" open \
        "--compile said nothing and carried the error into the emitted C"
fi

D=$WORK/r10; mkdir -p "$D"
cat > "$D/r10.a24" <<'EOF'
function Three (A : Integer, B : Integer, C : Integer) : Integer;
begin
    Exit A + B + C;
end

WriteLn (Three (1, 2));
EOF
rm -rf "$D/out"; mkdir -p "$D/out"
"$ALGC" --compile --out="$D/out" "$D/r10.a24" > "$D/emit.log" 2>&1 || true
if grep -q 'WARN.*no declaration of it takes' "$D/emit.log"; then
    report R-10 "a call matching no declared arity compiles and links" fixed ''
else
    report R-10 "a call matching no declared arity compiles and links" open \
        "one visible declaration taking 3, called with 2, and --compile said nothing"
fi

# ⚠️ The guard on R-10's fix, and it matters more than the fix: selection is at
# RUN time [EXP-013], so these four calls must keep compiling.  A check narrow
# enough to be sound cannot see any of them.
cat > "$WORK/r10-sound.a24" <<'EOF'
function Total (Tag : String, Values : List of Integer) : Integer;
begin
    var Sum := 0;
    for var V in Values do Sum := Sum + V;
    Exit Sum;
end

function Pick (A : Integer) : Integer;          begin Exit A;     end
function Pick (A : Integer, B : Integer) : Integer; begin Exit A + B; end

var F := Pick;
WriteLn (Total ('a', 1, 2, 3));
WriteLn (Pick (1));
WriteLn (Pick (1, 2));
WriteLn (F (9));
WriteLn (Length ('abc'));
EOF
rm -rf "$WORK/r10s"; mkdir -p "$WORK/r10s"
"$ALGC" --compile --out="$WORK/r10s" "$WORK/r10-sound.a24" > "$WORK/r10s.log" 2>&1 || true
if grep -q 'WARN' "$WORK/r10s.log"; then
    printf '         !! a gathering, overloaded, held or built-in call WARNED -- too wide\n'
    grep 'WARN' "$WORK/r10s.log" | sed 's/^/            /'
else
    printf '         the unrefusable call shapes compile, and none of them warns\n'
fi
echo

# ---------------------------------------------------------------- group 5
echo "5. A diagnostic that carries no location"
printf 'begin WriteLn (1); end; WriteLn (2);\n' > "$WORK/r2.a24"
OUT=$("$ALGC" "$WORK/r2.a24" 2>&1 || true)
if printf '%s' "$OUT" | grep -q 'ERROR'; then
    report R-2 "'Expect expression!' carries no file, line or caret" fixed ''
else
    report R-2 "'Expect expression!' carries no file, line or caret" open \
        "the whole report is: $(printf '%s' "$OUT" | tr '\n' ' ')"
fi

printf 'WriteLn (1);\n' > "$WORK/r4.a24"
OUT=$("$ALGC" --compile --out="$WORK/nodir" "$WORK/r4.a24" 2>&1 || true)
if printf '%s' "$OUT" | grep -qi 'director'; then
    report R-4 "a missing --out directory is reported as an unopenable file" fixed ''
else
    report R-4 "a missing --out directory is reported as an unopenable file" open \
        "$(printf '%s' "$OUT" | tr '\n' ' ')"
fi
echo

# ---------------------------------------------------------------- group 6
echo "6. A unit name is compared case-sensitively"
D=$WORK/d1; mkdir -p "$D/a" "$D/b"
printf "unit Alpha;\nfunction FromUpper () : String;\nbegin\n    Exit 'upper';\nend\n" > "$D/a/Alpha.a24"
printf "unit alpha;\nfunction FromLower () : String;\nbegin\n    Exit 'lower';\nend\n" > "$D/b/alpha.a24"
cat > "$D/d1.a24" <<'EOF'
uses 'a/Alpha';
uses 'b/alpha';
WriteLn (FromUpper ());
WriteLn (FromLower ());
EOF
# ⚠️ The FIRST LINE of each, not the whole output.  All three must say the same
# thing, and what they say is the 'Uncaught:' sentence -- the [ERROR] excerpt
# below it is the same text again, and the compiled half is captured from the
# EMIT rather than from a run, which renders it differently.  Comparing whole
# outputs reported a divergence where the three agree completely.
said () { printf '%s' "$1" | sed 's/\x1b\[[0-9;]*m//g' | sed -n '1p'; }

I=$(cd "$D" && "$ALGC" d1.a24 2>&1 || true)
V=$(cd "$D" && "$ALGVM" d1.a24 2>&1 || true)
C=$(cd "$D" && compiled "$D" d1.a24)
if [ "$(said "$I")" = "$(said "$V")" ] && [ "$(said "$I")" = "$(said "$C")" ]; then
    report D-1 "two units whose names differ only in case" fixed ''
else
    report D-1 "two units whose names differ only in case" open \
        "interpreted '$(said "$I")', machine '$(said "$V")', compiled '$(said "$C")'"
fi
echo

# ---------------------------------------------------------------- group 7
echo "7. The runtime pair carries no version"
if grep -q 'ALG_RUNTIME_VERSION' "$ROOT/bootstrap/algol.h" 2>/dev/null \
   && grep -q '_Static_assert.*ALG_RUNTIME_VERSION' "$ROOT/bootstrap/algol.c" 2>/dev/null; then
    report R-15 "algol.c and algol.h are a pair with nothing checking the halves match" fixed ''
else
    report R-15 "algol.c and algol.h are a pair with nothing checking the halves match" open \
        "neither half records a release, so a mismatched pair reads as a corrupt runtime"
fi
echo

# ---------------------------------------------------------------- group 8
echo "8. vm/REFERENCE.md states a total its own body contradicts"
DECLARED=$(grep -c '^const OP_' "$ROOT/vm/OpCode.a24")
REAL=$((DECLARED - 1))
ENTRIES=$(grep -c '^## OP_' "$ROOT/vm/REFERENCE.md")

# ⚠️ FIXED means the file states NO count, not that it states the right one.
# A number in prose is a claim nothing checks, and the right fix was to delete
# the figure and let ./vm/reference.sh print it -- this repository's own OP_LONG
# rationale carried a stale nineteen-for-twenty-four in three files at once.
# So this looks for any surviving '**N opcodes**' at all.
STALE=$(grep -oE '\*\*[0-9]+ opcodes\*\*' "$ROOT/vm/REFERENCE.md" | head -1)

if [ -z "$STALE" ] && [ "$REAL" -eq "$ENTRIES" ]; then
    report D-2 "the reference's stated opcode total" fixed ''
elif [ -n "$STALE" ]; then
    report D-2 "the reference's stated opcode total" open \
        "OpCode.a24 has $REAL instructions and the reference carries $ENTRIES entries, under a heading saying $STALE"
else
    report D-2 "the reference's stated opcode total" open \
        "no count is stated, but OpCode.a24 has $REAL instructions and the reference carries $ENTRIES entries"
fi
echo

# ---------------------------------------------------------------- the two that are not repairs
echo "9. R-5 -- a runtime error carries no location"
cat > "$WORK/r5.a24" <<'EOF'
procedure Deep (X);   begin WriteLn (X - 1); end
procedure Middle (X); begin Deep (X);        end
WriteLn ('before');
Middle ('text');
EOF
OUT=$("$ALGC" "$WORK/r5.a24" 2>&1 || true)
if printf '%s' "$OUT" | grep -q 'r5.a24'; then
    report R-5 "a runtime error names no file, line or call stack" fixed ''
else
    ORDER=$(printf '%s' "$OUT" | head -1)
    report R-5 "a runtime error names no file, line or call stack" open \
        "the whole report is '$ORDER', and the program's own output arrives after it"
fi
echo

echo "9b. P-14 -- a located diagnostic names the wrong file on the machine"
# ⚠️ NEITHER CORPUS CAN HOLD THIS, which is why it lives here.  conform.sh and
# vm/conform.sh both DROP the `at file:line` line, deliberately: the three
# processors are meant to differ about carrying a location at all [ERR-003], so
# comparing it there would read agreement as divergence.  So the only gate for
# WHICH file a location names is a three-way comparison, and this is it.
#
# The machine kept one file per chunk, set by the first statement emitted into
# it -- true of a subprogram's body and false of the SCRIPT chunk, which holds
# every unit's top-level statements.  Every statement of the root file then
# reported whichever unit was hoisted first: the line right, the file somebody
# else's.
D=$WORK/p14; mkdir -p "$D"
printf 'unit helperp;\nfunction Twice (N : Integer) : Integer;\nbegin\n    Exit N * 2;\nend\n' > "$D/helperp.a24"
printf 'uses helperp;\n\nWriteLn (Twice (4));\n\nvar X := 1;\nWriteLn (X div 0);\n' > "$D/p14.a24"
_p14_algc=$(cd "$D" && "$ALGC"  p14.a24 2>&1 | grep '  *at ' || true)
_p14_vm=$(cd "$D"   && "$ALGVM" p14.a24 2>&1 | grep '  *at ' || true)
if printf '%s' "$_p14_algc" | grep -q 'p14.a24:6' \
   && printf '%s' "$_p14_vm" | grep -q 'p14.a24:6'; then
    report P-14 "a located diagnostic names an imported unit's file, not the root's" fixed ''
else
    report P-14 "a located diagnostic names an imported unit's file, not the root's" open \
        "the fault is p14.a24:6; interpreted '$(printf '%s' "$_p14_algc" | tr -s ' \n' ' ')', machine '$(printf '%s' "$_p14_vm" | tr -s ' \n' ' ')'"
fi
echo

echo "10. R-13 -- the interpreter's memory"
# The report's own shape -- a long interpreted run -- needs shroom-slots, so
# what is checked here is the CAUSE: the interpreter declined to collect.
cat > "$WORK/r13.a24" <<'EOF'
for var I := 0; I < 20000; I := I + 1 do
begin
    var Junk := [I, I + 1, I + 2];
end
WriteLn (Collect () > 0);
EOF
I=$("$ALGC" "$WORK/r13.a24" 2>&1 | spoken || true)
if [ "$I" = "true" ]; then
    report R-13 "the interpreter declines to collect" fixed ''
else
    report R-13 "the interpreter declines to collect" open \
        "Collect () released nothing interpreted: '$I'.  The compiled back end has had a precise collector since v0.2.0; this processor refused one."
fi
echo
echo "11. A built-in held as a value"
# Found by probing item 2's edges rather than reported, so it carries no R- or
# D- number: FUN-011 makes a subprogram's name without parentheses a value and
# RT-001's built-ins are names like any other.  Both other processors do it.
cat > "$WORK/b11.a24" <<'EOF'
var F := Length;
WriteLn (F ('abc'));
WriteLn (Str (Length = Length));
EOF
I=$("$ALGC" "$WORK/b11.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$WORK/b11.a24" 2>&1 | spoken || true)
D=$WORK/b11; mkdir -p "$D"
C=$(compiled "$D" "$WORK/b11.a24" | spoken)
if [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report BI-1 "a built-in held as a value" fixed ''
else
    report BI-1 "a built-in held as a value" open \
        "interpreted '$(printf '%s' "$I" | tr '\n' '/')', machine '$(printf '%s' "$V" | tr '\n' '/')', compiled '$(printf '%s' "$C" | tr '\n' '/')'"
fi

# ⚠️ Interning is the half a naive fix would miss: these compare by IDENTITY
# [VAL-011], so one value per name is required and a fresh one per read answers
# false.  The second line of the program above is what asks.
echo


echo "12. The text heap recycles an address and a cache kept the old answer"
# D-3, reported by algol24.com against v0.2.6: one line in 27,875 came back two
# characters short, deterministically, from the tree walker only.
#
# ⚠️ IT TAKES A MULTI-BYTE CHARACTER TO SHOW AT ALL.  In all-ASCII text the
# character count IS the byte count, so a stale entry answers the same number
# and nothing is wrong.  41 bytes holding 39 characters, then 41 bytes holding
# 41, is the pair that was hit -- and `Copy` rather than concatenation is what
# puts both in one size band, since a concatenation reserves slack.
#
# collector/0007 is where the invariant lives; this is the regression record.
cat > "$WORK/b12.a24" <<'EOF'
function Wide41 () : String;
var
    Out : String;
begin
    Out := '';
    for var I : Integer := 0; I < 38; I := I + 1 do Out := Out + 'a';
    Exit Out + #8212;
end

function Ascii41 () : String;
var
    Out : String;
begin
    Out := '';
    for var I : Integer := 0; I < 41; I := I + 1 do Out := Out + 'a';
    Exit Out;
end

var WideSrc := Wide41 ();
var FlatSrc := Ascii41 ();
var Bad := 0;

for var Round : Integer := 0; Round < 30; Round := Round + 1 do
begin
    var Held := [];
    for var I : Integer := 0; I < 300; I := I + 1 do
    begin
        var W := Copy (WideSrc, 0, 39);
        if Length (W as String) <> 39 then Bad := Bad + 1;
        Held.Add (W);
    end
    Held := [];
    Collect ();

    var Kept := [];
    for var I : Integer := 0; I < 300; I := I + 1 do
    begin
        var A := Copy (FlatSrc, 0, 41);
        if Length (A as String) <> 41 then Bad := Bad + 1;
        Kept.Add (A);
    end
    Kept := [];
    Collect ();
end

WriteLn ('miscounted: ' + Str (Bad));
EOF
I=$("$ALGC" "$WORK/b12.a24" 2>&1 | spoken || true)
V=$("$ALGVM" "$WORK/b12.a24" 2>&1 | spoken || true)
D=$WORK/b12; mkdir -p "$D"
C=$(compiled "$D" "$WORK/b12.a24" | spoken)

# The ANSWER, not just agreement: all three share the runtime, so a stale cache
# is stale identically everywhere and comparing them catches nothing.
if [ "$I" = 'miscounted: 0' ] && [ "$I" = "$V" ] && [ "$I" = "$C" ]; then
    report D-3 "a recycled text block kept the old string's character count" fixed ''
else
    report D-3 "a recycled text block kept the old string's character count" open \
        "interpreted '$I', machine '$V', compiled '$C'"
fi
echo


echo "13. A Char does not equal a one-character String"
# Found by the Char-equality sweep rather than reported, so these carry no R- or
# D- number.  Both are programs written as though a Char equalled a
# one-character String, by people who knew the language well enough to write
# the rest of it -- which is what carried the reversal of [VAL-010] in v0.3.0.
#
# ⚠️ ALL THREE PROCESSORS AGREED, SO COMPARING THEM CANNOT CATCH THIS.
# Equality is one function in the shared runtime, so a rule that is wrong is
# wrong identically everywhere -- no divergence to find, and both corpora
# green.  Each of these therefore checks the ANSWER, which is the opposite of
# the seven divergences above.  Written the other way, CE-2 stayed green
# against the very runtime it was meant to fail on.
want_answer () {
    _tag=$1; _what=$2; _src=$3; _want=$4

    _i=$("$ALGC" "$_src" 2>&1 || true)
    _v=$("$ALGVM" "$_src" 2>&1 || true)
    _d=$WORK/$(printf '%s' "$_tag" | tr 'A-Z-' 'a-z_'); mkdir -p "$_d"
    _c=$(compiled "$_d" "$_src")

    if [ "$_i" != "$_want" ]; then
        report "$_tag" "$_what" open \
            "wanted '$(printf '%s' "$_want" | tr '\n' '/')', interpreted '$(printf '%s' "$_i" | tr '\n' '/')'"
        return
    fi

    # And the three must still agree, which is the half the other checks are.
    if [ "$_i" != "$_v" ] || [ "$_i" != "$_c" ]; then
        report "$_tag" "$_what" open \
            "right interpreted, but machine '$(printf '%s' "$_v" | tr '\n' '/')' and compiled '$(printf '%s' "$_c" | tr '\n' '/')'"
        return
    fi

    report "$_tag" "$_what" fixed ''
}

# art-viewer/viewer.a24:750 -- the cast makes the left side a String and 'P' is
# a Char, so the comparison was always true and every entry passed the filter.
cat > "$WORK/ce1.a24" <<'EOF'
var One2 := Map ();
One2.Put (Str ('mode'), Str ('P'));

WriteLn ((One2.Get (Str ('mode')) as String) <> 'P');
EOF
want_answer CE-1 "a mode filter that cannot filter, in art-viewer" "$WORK/ce1.a24" 'false'

# shroom-slots/ui.a24:329 -- Doc is parsed JSON, so its keys are Strings; 'x'
# is one character and therefore a Char, so Contains could never match.
#
# ⚠️ 'zoom' IS WHY IT SURVIVED, and it is in the program for that reason: the
# same function reads three keys and the long one works, so the feature
# appeared to function -- the window remembered its zoom and forgot where it
# was.  A rule that breaks the short keys and not the long ones in one function
# is not a rule a programmer can hold in their head.
cat > "$WORK/ce2.a24" <<'EOF'
var Doc := Map ();
Doc.Put (Str ('x'), 100);
Doc.Put (Str ('y'), 200);
Doc.Put (Str ('zoom'), 2);

WriteLn (Doc.Contains ('zoom'));
WriteLn (Doc.Contains ('x'));
WriteLn (Doc.Contains ('y'));
EOF
want_answer CE-2 "a window position never read back, in shroom-slots" "$WORK/ce2.a24" 'true
true
true'
echo

# --------------------------------------------------------------- group 14
# R-19, R-20, R-21: what running `--test` over every unit found, which is the
# one check shroom-slots had not been making when a release landed.
echo "14. What a test run does, and what it says when it fails"

# ⚠️ THE MACHINE COMPILING ITS OWN TEST BLOCKS IS THE CHECK, and nothing here
# was making it.  `./test.sh vm/Vm.a24` runs the machine's tests under algc,
# and `vm/conform.sh` runs the corpus, which has no test block in it -- so
# `algvm --test` was exercised by no gate at all.  R-19 was a segfault in
# VmEmitter's own survey with no diagnostic, and a collection literal whose
# last element is a call is what it was: see collector/0008.  Checked over the
# machine's own sources, which are the largest test blocks in the repository.
R19=''
for _unit in vm/Vm.a24 vm/run.a24 compiler/Main.a24; do
    ( cd "$ROOT" && "$ALGVM" --stop --test "$_unit" ) > "$WORK/r19.log" 2>&1 \
        || R19="$R19 $_unit(exit $?)"
done
if [ -z "$R19" ]; then
    report R-19 "algvm --test crashes compiling test blocks algc tests clean" fixed ''
else
    report R-19 "algvm --test crashes compiling test blocks algc tests clean" open \
        "compiling the test blocks of$R19 -- and it prints nothing"
fi

# R-20 is [TST-003] and not a defect: a test run executes the test blocks
# INSTEAD of the program, so the top-level declarations are evaluated and the
# statements between them are not.  The ask -- run none of the top level --
# cannot be granted, because a test body reaches the declarations around it
# and conformance/0103 requires exactly that.  What is checked is that all
# three processors still agree about it, since the trap is that a declaration
# may then be evaluated in a state no run of the program can produce.
printf 'var N := 1 div 0;\n' > "$WORK/r20decl.a24"
printf 'var N := 0;\nWriteLn (1 div N);\n' > "$WORK/r20stmt.a24"

_decl_i=$("$ALGC"  --test "$WORK/r20decl.a24" 2>&1 | head -1 || true)
_decl_v=$("$ALGVM" --test "$WORK/r20decl.a24" 2>&1 | head -1 || true)
_stmt_i=$("$ALGC"  --test "$WORK/r20stmt.a24" 2>&1 | tail -1 || true)
_stmt_v=$("$ALGVM" --test "$WORK/r20stmt.a24" 2>&1 | tail -1 || true)

if printf '%s' "$_decl_i" | grep -q 'Division by zero' \
   && printf '%s' "$_decl_v" | grep -q 'Division by zero' \
   && printf '%s' "$_stmt_i" | grep -q 'All 0 tests passed' \
   && printf '%s' "$_stmt_v" | grep -q 'All 0 tests passed'; then
    report R-20 "--test evaluates the declarations and skips the statements" specified ''
else
    report R-20 "--test evaluates the declarations and skips the statements" open \
        "declaration interpreted '$_decl_i', machine '$_decl_v'; statement interpreted '$_stmt_i', machine '$_stmt_v'"
fi

# R-21 -- the same question group 9 asks of a plain run, asked of `--test`.
# It is the mode where the location matters most: the failing statement is a
# DECLARATION the program itself would never have reached in that state, so
# there is nothing in the program's behaviour to read it off.  Compiled
# Algol-24 is excluded, carrying no location at all by decision [ERR-003].
_t21_plain=$("$ALGC"  "$WORK/r20decl.a24"        2>&1 || true)
_t21_algc=$("$ALGC"  --test "$WORK/r20decl.a24"  2>&1 || true)
_t21_vm=$("$ALGVM"   --test "$WORK/r20decl.a24"  2>&1 || true)

if printf '%s' "$_t21_plain" | grep -q 'r20decl.a24:1' \
   && printf '%s' "$_t21_algc" | grep -q 'r20decl.a24:1' \
   && printf '%s' "$_t21_vm"   | grep -q 'r20decl.a24:1'; then
    report R-21 "algc --test drops a location both processors otherwise give" fixed ''
else
    report R-21 "algc --test drops a location both processors otherwise give" open \
        "plain '$(printf '%s' "$_t21_plain" | tr '\n' '/')', --test '$(printf '%s' "$_t21_algc" | tr '\n' '/')', machine '$(printf '%s' "$_t21_vm" | tr '\n' '/')'"
fi
echo


echo "15. H-4 -- how deep a coroutine may recurse, and what an overflow says"
# ⚠️ NO CORPUS CASE CAN HOLD EITHER HALF.  How deep a program may recurse is
# not a conformance question -- nothing in the language promises a figure, and
# the three processors differ by an order of magnitude -- and the diagnostic
# cannot be a case either, because a rule promising it would be false on
# Windows, where a stack overflow arrives as a structured exception rather than
# a signal.  So both are three-way comparisons, and this is them.
#
# The first half is [RT-037]'s promise that an execution of its own gets as
# much stack as the main one.  A coroutine reserved a megabyte against the
# eight the operating system gives the main thread, so a walk that ran 738
# frames deep interpreted managed 90 inside a coroutine: code that worked ran
# out of stack on being MOVED inside a Coroutine, which is the move level 1
# asks a program to make.  400 is chosen because it clears every processor's
# main stack and cleared no processor's coroutine before the fix.
D=$WORK/h4; mkdir -p "$D"
cat > "$D/depth.a24" <<'EOF'
procedure Down (N : Integer);
begin
    if N > 0 then Down (N - 1);
end

procedure Body ();
begin
    Down (400);
    WriteLn ('coroutine reached 400');
    Yield ();
end

Down (400);
WriteLn ('main reached 400');

var C := Coroutine (Body);
C.Resume ();
EOF
_h4_algc=$("$ALGC"  "$D/depth.a24" 2>&1 || true)
_h4_vm=$("$ALGVM"   "$D/depth.a24" 2>&1 || true)
_h4_cc=$(compiled "$D" "$D/depth.a24" 2>&1 || true)

if printf '%s' "$_h4_algc" | grep -q 'coroutine reached 400' \
   && printf '%s' "$_h4_vm" | grep -q 'coroutine reached 400' \
   && printf '%s' "$_h4_cc" | grep -q 'coroutine reached 400'; then
    report H-4 "a coroutine's stack is an eighth of the main execution's" fixed ''
else
    report H-4 "a coroutine's stack is an eighth of the main execution's" open \
        "400 frames inside a coroutine: interpreted '$(printf '%s' "$_h4_algc" | tr '\n' '/')', machine '$(printf '%s' "$_h4_vm" | tr '\n' '/')', compiled '$(printf '%s' "$_h4_cc" | tr '\n' '/')'"
fi

# The second half is the OUTPUT, which is the part a reader loses most by.
# stdout is fully buffered the moment it is redirected -- as it is here, and in
# every harness -- so a program that recursed away printed nothing a pipe could
# see, not even lines completed long before.  At a terminal it looks fine,
# which is why this hid.  Both halves are asserted: the line survives, and the
# sentence is the one the machine has always given, so all three agree.
cat > "$D/away.a24" <<'EOF'
procedure Down (N : Integer);
begin
    Down (N + 1);
end

WriteLn ('printed before the overflow');
Down (0);
EOF
_h4o_algc=$("$ALGC" "$D/away.a24" 2>&1 || true)
_h4o_vm=$("$ALGVM"  "$D/away.a24" 2>&1 || true)
_h4o_cc=$(compiled "$D" "$D/away.a24" 2>&1 || true)

_h4_kept=yes
for _one in "$_h4o_algc" "$_h4o_vm" "$_h4o_cc"; do
    printf '%s' "$_one" | grep -q 'printed before the overflow' || _h4_kept=no
    printf '%s' "$_one" | grep -q 'The call stack overflowed\.' || _h4_kept=no
done

if [ "$_h4_kept" = yes ]; then
    report H-4b "a stack overflow takes the program's own output with it" fixed ''
else
    report H-4b "a stack overflow takes the program's own output with it" open \
        "interpreted '$(printf '%s' "$_h4o_algc" | tr '\n' '/')', machine '$(printf '%s' "$_h4o_vm" | tr '\n' '/')', compiled '$(printf '%s' "$_h4o_cc" | tr '\n' '/')'"
fi
echo


echo "16. L-10 -- an arm, and a class in a body, in a frame that boxes"
# ⚠️ NO CONFORMANCE CASE CAN HOLD THE SECOND HALF, which is why both are here
# rather than in the corpus.  The C back end emits an `alg_error` stub for a
# class declared in a body (DEF-41), so a case covering one would be a compiler
# GAP -- which conform.sh counts as a failure, rightly.  The two processors
# that implement it are compared to each other instead.
#
# The first half is `Unwind` restoring the chunk, the frame, the base and the
# stack depth into a handler and NOT the captured cells, so an arm read the
# RAISING frame's -- the empty list, wherever that frame captured nothing --
# and OP_GET_CELL answered `Index N out of range 0..-1`.  Four things at once:
# a nested subprogram that captures, a `try` inside it, a raise from a DEEPER
# frame, and an arm that reads a capture.  conformance/0263 is the case, and
# this entry keeps the LIBRARY's shape, which is a cleanup rather than an arm.
D=$WORK/l10; mkdir -p "$D"
cat > "$D/arm.a24" <<'EOF'
procedure Deep ();
begin
    raise 'boom';
end

procedure Outer ();
begin
    var Held  := 'captured';
    var Steps := '';

    procedure Body ();
    begin
        try
            try
                Deep ();
            finally
                Steps := Steps + 'cleanup read ' + Held;
            end
        except
            on e : String do WriteLn (Steps);
        end
    end

    Body ();
end

Outer ();
EOF
_l10_algc=$("$ALGC"  "$D/arm.a24" 2>&1 || true)
_l10_vm=$("$ALGVM"   "$D/arm.a24" 2>&1 || true)

if [ "$_l10_algc" = "$_l10_vm" ] \
   && printf '%s' "$_l10_vm" | grep -q 'cleanup read captured'; then
    report L-10 "a cleanup reads the RAISING frame's captures on the machine" fixed ''
else
    report L-10 "a cleanup reads the RAISING frame's captures on the machine" open \
        "interpreted '$(printf '%s' "$_l10_algc" | tr '\n' '/')', machine '$(printf '%s' "$_l10_vm" | tr '\n' '/')'"
fi

# The second half: a class declared in a body is one of the frame's locals, so
# a frame that boxes must box it -- the machine did not, and every read of the
# name went through a box that was never made, answering
# `Undefined property 'Held'` at a program with no such name.  Compiled is
# excluded here and only here, by DEF-41.
cat > "$D/class.a24" <<'EOF'
procedure Outer ();
begin
    var Held := 'captured';

    procedure Nested ();
    begin
        WriteLn ('nested sees: ' + Held);
    end

    class Thing;
    var N : Any;
    begin
        constructor Init (N : Any);
        begin
            this.N := N;
        end
    end

    Nested ();

    var T := Thing (5);

    WriteLn ('field: ' + Str (T.N));
end

Outer ();
EOF
_l10c_algc=$("$ALGC"  "$D/class.a24" 2>&1 || true)
_l10c_vm=$("$ALGVM"   "$D/class.a24" 2>&1 || true)

if [ "$_l10c_algc" = "$_l10c_vm" ] \
   && printf '%s' "$_l10c_vm" | grep -q 'field: 5'; then
    report L-10b "a class in a boxing frame is not boxed on the machine" fixed ''
else
    report L-10b "a class in a boxing frame is not boxed on the machine" open \
        "interpreted '$(printf '%s' "$_l10c_algc" | tr '\n' '/')', machine '$(printf '%s' "$_l10c_vm" | tr '\n' '/')'"
fi
echo

# VM-1: the machine made Lists at every call that nothing ever wrote to, nine
# in ten of the objects `prism`'s mesher made.  Output cannot show it, so this
# counts collections over calls that keep nothing.
cat > "$D/calls.a24" <<'EOF'
class Counter;
var
    N : Integer := 0;
begin
    procedure Up (By : Integer);
    begin
        this.N := (this.N as Integer) + By;
    end
end

function Plus (A : Integer, B : Integer) : Integer;
begin
    Exit A + B;
end

var C := Counter ();

for var I := 0; I < 300000; I := I + 1 do C.Up (Plus (I, 1));

WriteLn (C.N);
EOF
_vm1=$(ALG_MEM_REPORT=1 "$ALGVM" "$D/calls.a24" 2>&1 || true)

if printf '%s' "$_vm1" | grep -q '^45000150000$' \
   && printf '%s' "$_vm1" | grep -q '^\[gc\] 0 collection'; then
    report VM-1 "the machine makes objects to call a subprogram" fixed ''
else
    report VM-1 "the machine makes objects to call a subprogram" open \
        "$(printf '%s' "$_vm1" | grep '^\[gc\]' || echo 'no report')"
fi
echo

# ---------------------------------------------------------------- P-109
# prism's P-109, measured by algol24-library: reading a text line by line with
# Pos and Copy cost the lines times the text, so 350,000 lines took minutes.
# Pos measured the prefix before its match through the text cache, which put
# the prefix where the whole text's entry was; Copy walked back to character 0;
# and a small text could evict a large one.  The answers were always right, so
# the check is the time: a bound a quadratic cost cannot meet.
echo "P-109. Reading a text line by line costs the text, not its square"

D=$WORK/p109; mkdir -p "$D"
cat > "$D/lines.a24" <<'EOF'
var B := Buffer ();
for var I := 0; I < 300000; I := I + 1 do B.Append ('vertex ' + Str (I) + ' 0.5 é 1.25' + #10);
var T := B.Text;
var From := 0; var Count := 0; var Chars := 0;
while true do
begin
    var Ends := Pos (T, #10, From);
    if Ends < 0 then break;
    Chars := Chars + Length (Copy (T, From, Ends - From));
    Count := Count + 1; From := Ends + 1;
end
WriteLn (Count, ' ', Chars);
EOF
mkdir -p "$D/out"
"$ALGC" --compile --out="$D/out" "$D/lines.a24" > "$D/emit.log" 2>&1
cc -std=c11 -O2 -o "$D/run" "$D/out"/*.c > "$D/cc.log" 2>&1
_p109=$(perl -e 'alarm 10; exec @ARGV' "$D/run" 2>&1 || echo 'did not finish in 10 seconds')

if [ "$_p109" = '300000 7088890' ]; then
    report P-109 "Pos and Copy cost what they scan" fixed ''
else
    report P-109 "Pos and Copy cost what they scan" open "$_p109"
fi
echo

# ---------------------------------------------------------------- P-128
# prism's P-128 is [CLS-019] and [MOD-017] working as written, and not a
# defect: inside a method a bare name is a visible file-scope variable before
# it is a field, wherever in the file the variable is declared, and a bare
# call reaches a visible top-level subprogram before a member.  So a field
# written in a constructor wrote a later global of its name, and a method's
# call of its own `Trim` reached an imported one.  0.8.12's hidden-field
# warning and the bare-call warning are what a program gets told; what is
# checked is that all three processors still answer by the rules, and that
# both warnings are still raised.
echo "P-128. A field or a member loses to a visible name of the file's"

D=$WORK/p128; mkdir -p "$D"
cat > "$D/field.a24" <<'EOF'
class A;
public:
var Poses : Integer;
begin
    constructor Init (); begin Poses := 1; end
end

var Poses := 0;
var Made := A ();
WriteLn (Made.Poses, ' ', Poses);
EOF
printf 'unit strs;\nfunction Trim (N : Integer) : Integer;\nbegin\n    Exit N * 10;\nend\n' > "$D/strs.a24"
cat > "$D/member.a24" <<'EOF'
uses strs;

class W;
public:
var Done : Integer := 0;
begin
    procedure Trim (N : Integer); begin Done := N; end
    function Update () : Integer; begin Exit Trim (5); end
end

var X := W ();
WriteLn (X.Update (), ' ', X.Done);
EOF

_said=''
for _p in field member; do
    _i=$(cd "$D" && "$ALGC" "$_p.a24" 2>&1 | spoken)
    _v=$(cd "$D" && "$ALGVM" "$_p.a24" 2>&1 | spoken)
    _c=$(cd "$D" && compiled "$D/c-$_p" "$_p.a24" | spoken)
    _said="$_said $_p: '$_i' '$_v' '$_c';"
done
_warned=$(cd "$D" && { "$ALGC" field.a24; "$ALGC" member.a24; } 2>&1 \
          | grep -c "is a field of A, so the visible variable\|is a member of W, so the visible subprogram" || true)

if [ "$_said" = " field: 'nil 1' 'nil 1' 'nil 1'; member: '50 0' '50 0' '50 0';" ] \
   && [ "$_warned" = 2 ]; then
    report P-128 "a field or a member loses to a visible variable or subprogram" specified ''
else
    report P-128 "a field or a member loses to a visible variable or subprogram" open \
        "$_said and $_warned of the two warnings"
fi
echo

echo "----------------------------------------------------------------"
printf '%s reproducing, %s fixed, of %s checked\n' "$OPEN" "$FIXED" "$((OPEN + FIXED))"
echo
if [ "$OPEN" -gt 0 ]; then
    echo "Not green yet.  finished/PLAN-0.2.4.md carries the root cause for each."
    exit 1
fi
echo "Green: every reported defect is fixed."
