#!/bin/sh
#
# spec.sh -- checks that ALGOL-24.md's rules cite things that exist.
#
#   ./spec/spec.sh              # all checks
#   ./spec/spec.sh --coverage   # also list rules citing no test
#   ./spec/spec.sh --gaps       # which chapters still await a case, and which rules
#
# A specification is the largest unchecked copy a repository can own, and this
# one names files, symbols and tests that live elsewhere and move. Nothing here
# judges whether a rule is TRUE -- only that its evidence is real. A rule
# citing a test that has been renamed is a lie the prose cannot detect.
#
# ⚠️ Rule identifiers are permanent. This checks they are unique and
# well-formed; it deliberately does NOT check they are contiguous, because a
# retired rule leaves a gap on purpose and renumbering to close it is the exact
# rot the scheme exists to prevent.

set -eu

cd "$(dirname "$0")/.."

SPEC="spec/ALGOL-24.md"

# ⚠️ The record and the defects left the specification and took their checks
# with them.  ALGOL-24.md describes the language; HISTORY.md holds the closed
# divergences, the resolved notes and the planned generations; DEFECTS.md holds
# the live disagreements.  Each check reads the file its subject now lives in,
# because a check that stops running is worse than one that fails.
HISTORY="spec/HISTORY.md"
DEFECTS="spec/DEFECTS.md"
COVERAGE=0
GAPS_REPORT=0

while [ $# -gt 0 ]; do
    case "$1" in
        --coverage) COVERAGE=1 ;;
        --gaps)     GAPS_REPORT=1 ;;
        -h|--help)
            sed -n '2,/^set -eu/p' "$0" | sed 's/^#\{1,2\} \{0,1\}//; s/^#$//; /^set -eu$/d'
            exit 0 ;;
        *) echo "spec.sh: unknown argument '$1'" >&2; exit 2 ;;
    esac
    shift
done

[ -f "$SPEC" ] || { echo "spec.sh: no $SPEC" >&2; exit 2; }

WORK=$(mktemp -d "${TMPDIR:-/tmp}/algol24-spec.XXXXXX")
trap 'rm -rf "$WORK"' EXIT

FAILED=0
problem() { echo "  $1"; FAILED=1; }

# ---------------------------------------------------------------- the rules --
#
# A rule opens with **[NNN-000]** at the start of a line.  Its trailer is the
# indented block that follows: a key, then a file and an optional symbol, or a
# test name.

# ⚠️ Number 000 is RESERVED in every namespace for the format illustration in
# §1.3 and is never a real rule.  Its citations are still checked -- the example
# has to keep working -- but counting it would overstate the specification by
# one and leave a permanent hole in the coverage report.
grep -nE '^\*\*\[[A-Z]+-[0-9]+\]\*\*' "$SPEC" \
  | sed -E 's/^([0-9]+):\*\*\[([A-Z]+-[0-9]+)\]\*\*.*/\1 \2/' \
  | grep -v -- '-000$' > "$WORK/rules"

RULE_COUNT=$(wc -l < "$WORK/rules" | tr -d ' ')

echo "ALGOL-24.md — $RULE_COUNT rules"
echo

# --------------------------------------------------------- identifier shape --

echo "Identifiers"

awk '{print $2}' "$WORK/rules" > "$WORK/ids"
grep -oE '^\*\*\[[A-Z]+-[0-9]+\]' "$SPEC" | sed 's/^\*\*\[//; s/\]$//' \
  | sort -u > "$WORK/ids_sorted"

# ⚠️ Malformed IDs are caught by the grep above never matching them, which
# would silently DROP the rule rather than report it.  So count the loose
# bracketed forms too and complain about the difference.
LOOSE=$(grep -E '^\*\*\[[^]]*\]\*\*' "$SPEC" | grep -vc -- '-000\]' || true)
if [ "$LOOSE" -ne "$RULE_COUNT" ]; then
    problem "$((LOOSE - RULE_COUNT)) rule heading(s) have a malformed identifier"
fi

DUPES=$(sort "$WORK/ids" | uniq -d)
if [ -n "$DUPES" ]; then
    for d in $DUPES; do problem "duplicate identifier: $d"; done
else
    echo "  unique, well-formed"
fi

# ------------------------------------------------------------- the trailers --
#
# Collected by walking the file: a rule heading opens a rule, and the indented
# key/value lines beneath it belong to it until a non-indented, non-blank line.

awk '
    /^\*\*\[[A-Z]+-[0-9]+\]\*\*/ {
        match($0, /\[[A-Z]+-[0-9]+\]/)
        rule = substr($0, RSTART + 1, RLENGTH - 2)
        next
    }
    /^[ \t]+(interpreter|compiler|library|unit|conformance|refusal|defect)[ \t]/ {
        if (rule == "") next
        line = $0
        sub(/^[ \t]+/, "", line)
        key = $1
        sub(/^[a-z]+[ \t]+/, "", line)
        print rule "\t" key "\t" line
        next
    }
    # A case printed under a rule IS the citation for that rule.  It is read
    # before the heading rule below, which would otherwise clear the rule this
    # case belongs to -- '#####' begins with '#'.
    /^##### (conformance|refusals)\// {
        if (rule == "") next
        split($2, bits, "/")
        print rule "\t" (bits[1] == "conformance" ? "conformance" : "refusal") "\t" bits[2]
        next
    }
    # ⚠️ Closed by a HEADING, not by any unindented line.  A rule statement
    # wraps, and its continuation starts at column zero -- closing on that
    # dropped the trailer of every rule whose text ran past one line, which was
    # all but one of them.  The failure was silent: the citations simply were
    # not checked.
    /^#/ { rule = "" }
' "$SPEC" > "$WORK/cites"

echo
echo "Citations"

# ------------------------------------------------------- files and symbols --

MISSING_FILE=0
MISSING_SYM=0

while IFS="$(printf '\t')" read -r rule key value; do
    case "$key" in
        interpreter|compiler|library) ;;
        *) continue ;;
    esac

    file=$(echo "$value" | awk '{print $1}')
    symbol=$(echo "$value" | cut -s -d' ' -f2- | sed 's/^ *//')

    if [ ! -f "$file" ]; then
        problem "$rule cites a file that does not exist: $file"
        MISSING_FILE=$((MISSING_FILE + 1))
        continue
    fi

    # ⚠️ A fixed string, not a pattern: a symbol containing regex punctuation
    # would otherwise match by accident or fail to match at all.
    #
    # ⚠️ And a WHOLE WORD, not a substring.  [EXP-015] and [EXP-016] cited
    # 'VisitSubscript' for years; the member is 'VisitSubscriptExpr', and a
    # substring match found it every time.  A citation that names a member which
    # has never existed is exactly what this check is for, and it was passing.
    if [ -n "$symbol" ] && ! grep -qwF "$symbol" "$file"; then
        problem "$rule cites '$symbol', which is not in $file"
        MISSING_SYM=$((MISSING_SYM + 1))
    fi
done < "$WORK/cites"

# ⚠️ The specification no longer names its implementation.  It used to carry an
# "interpreter compiler/X.a24 Member" line per rule; the code carries the link
# now, as a "# Satisfies" section on the declaration that implements the rule.
# This checks that direction: every rule the code claims must exist.
awk '
    /^[ \t]*\/\/\/[ \t]*# Satisfies[ \t]*$/ { insat = 1; next }
    /^[ \t]*\/\/\/[ \t]*#/ { insat = 0; next }
    !/^[ \t]*\/\/\// { insat = 0; next }
    insat {
        while (match($0, /\[[A-Z]+-[0-9]+\]/)) {
            print substr($0, RSTART + 1, RLENGTH - 2)
            $0 = substr($0, RSTART + RLENGTH)
        }
    }' compiler/*.a24 | sort -u > "$WORK/claimed"

CLAIM_BAD=""
while read -r _r; do
    [ -n "$_r" ] || continue
    grep -q "^\*\*\[$_r\]\*\*" "$SPEC" || CLAIM_BAD="$CLAIM_BAD $_r"
done < "$WORK/claimed"

[ -n "$CLAIM_BAD" ] && problem "compiler/*.a24 claims rule(s) that do not exist:$CLAIM_BAD"
[ -z "$CLAIM_BAD" ] \
    && echo "  $(wc -l < "$WORK/claimed" | tr -d ' ') rule(s) claimed by a # Satisfies section in the code"

# ------------------------------------------------------------------- tests --
#
# ⚠️ The names come from the RUNNER, not from grepping for 'test' in the
# sources.  A test block that exists but is unreachable from the suite would
# pass a grep and never run, which is the case worth catching.

if [ -x bootstrap/algc ]; then
    # ⚠️ The dot leader is trimmed with an anchored, non-greedy step.  A single
    # sed with '\(.*\) *\.* \[' looks right and is not: '.*' is greedy, so the
    # captured name swallows the leader and every citation fails to match a
    # name that is really there.
    bootstrap/algc --test compiler/Main.a24 2>/dev/null \
      | sed 's/'"$(printf '\033')"'\[[0-9;]*m//g' \
      | awk '/^\[INFO\] Test: /{
                n = $0
                sub(/^\[INFO\] Test: /, "", n)
                sub(/ \.+ \[.*$/, "", n)
                print n
            }' \
      | sort -u > "$WORK/testnames"
else
    : > "$WORK/testnames"
    problem "no bootstrap/algc, so test citations cannot be checked -- run ./bootstrap/build.sh"
fi

MISSING_TEST=0
CITED_TESTS=0

while IFS="$(printf '\t')" read -r rule key value; do
    [ "$key" = "unit" ] || continue
    CITED_TESTS=$((CITED_TESTS + 1))

    if [ -s "$WORK/testnames" ] && ! grep -qxF "$value" "$WORK/testnames"; then
        problem "$rule cites a unit test the suite does not run: '$value'"
        MISSING_TEST=$((MISSING_TEST + 1))
    fi
done < "$WORK/cites"

[ "$MISSING_TEST" -eq 0 ] && [ -s "$WORK/testnames" ] \
    && echo "  $CITED_TESTS unit citation(s) name tests the suite runs"

# ------------------------------------------------------------- conformance --
#
# ⚠️ A conformance citation names a program in conformance/, which is a
# different kind of evidence from a unit test and must not be checked against
# the same list.  A unit test proves the rule transcribes the interpreter; only
# a conformance program can be run against another implementation at all.

MISSING_CONF=0
TBD=0

# ⚠️ A rule is covered three ways, not one.  A valid program in conformance/, an
# invalid one in refusals/, or -- where the specification has decided something
# the implementation does not yet do -- a reproduction in defects/.  Counting
# only the first would report a rule as uncovered when it is precisely tracked.
while IFS="$(printf '\t')" read -r rule key value; do
    case "$key" in
        conformance) _dir=conformance ;;
        refusal)     _dir=refusals ;;
        defect)      _dir=defects ;;
        *) continue ;;
    esac

    if [ "$key" != conformance ]; then
        if [ ! -f "$_dir/$value" ]; then
            problem "$rule cites a $key case that does not exist: $value"
            MISSING_CONF=$((MISSING_CONF + 1))
        fi
        continue
    fi

    if [ "$value" = "TBD" ]; then
        # ⚠️ The reserved -000 illustration is excluded here for the same
        # reason it is excluded from the rule count: counting its TBD made the
        # conformance tally exceed the number of rules and report a negative
        # coverage.
        case "$rule" in *-000) ;; *) TBD=$((TBD + 1)) ;; esac
        continue
    fi

    if [ ! -f "conformance/$value" ]; then
        problem "$rule cites a conformance program that does not exist: $value"
        MISSING_CONF=$((MISSING_CONF + 1))
    fi
done < "$WORK/cites"

# ⚠️ The reserved -000 illustration is excluded here as it is from the rule
# count, or 'accounted for' reports 261 of 260 -- a total larger than the thing
# it is a total of, which is the shape of a number nobody checks.
for k in unit conformance refusal defect library; do
    awk -F'\t' -v k="$k" '$2==k{print $1}' "$WORK/cites" \
      | grep -v -- '-000$' | sort -u > "$WORK/has_$k"
done
cat "$WORK/has_conformance" "$WORK/has_refusal" "$WORK/has_defect" \
    "$WORK/has_library" 2>/dev/null \
  | sort -u > "$WORK/has_any"

[ "$MISSING_CONF" -eq 0 ] && echo "  $TBD rule(s) await a conformance program (TBD)"

# ⚠️ A TOMBSTONE is a rule whose subject has left the language -- moved into a
# unit written in Algol-24.  It keeps its number so that what cites it still
# resolves, and cites the unit instead of a conformance program: library code is
# pinned by unit tests, never by the corpus, so demanding a case would be asking
# for the one kind of evidence it must not have.
MOVED=$(awk -F"\t" '$2=="library"{print $1}' "$WORK/cites" | sort -u | wc -l | tr -d " ")
echo "  $MOVED rule(s) moved to a library unit, each citing it"

# ⚠️ Every rule must carry BOTH keys.  A rule with neither is not "not yet
# covered" -- it is unaccounted for, and the difference is the whole point of
# writing TBD down rather than leaving the line out.
sort -u "$WORK/ids" > "$WORK/allids"
# ⚠️ Every rule must be accounted for by ONE of the three, and 'conformance TBD'
# counts: an admitted gap is accounted for, an absent line is not. The point is
# that no rule can be silently unclaimed.
comm -23 "$WORK/allids" "$WORK/has_any" > "$WORK/no_conf"
if [ -s "$WORK/no_conf" ]; then
    while read -r r; do
        problem "$r is unaccounted for — needs a conformance, refusal or defect line"
    done < "$WORK/no_conf"
fi

# ------------------------------------------------------- citations in cases --
#
# Every check above reads from a rule OUTWARD: does the thing this rule names
# exist?  A case comment points the other way -- it names a rule from inside a
# printed program -- and nothing followed that direction until a comment was
# found citing LEX-033, a rule that has never existed.
#
# ⚠️ The other checks deliberately SKIP case blocks, so that case code is not
# read as grammar.  That is why this gap could open, and why the scan here is
# the mirror image: it reads case blocks and nothing else.
#
# ⚠️ Only the algol24 fence is scanned, never the console one.  A program may
# legitimately PRINT something shaped like a rule identifier, and a diagnostic
# it provoked is output, not a citation.
#
# ⚠️ A case may cite a DEFECT as well as a rule, to disclaim a half the
# implementation does not yet meet.  Those are checked against DEFECTS.md
# ALONE, never against the closed record in HISTORY.md, because a caveat naming
# a defect that has since been FIXED is worse than one naming nothing: it tells
# the reader a working behavior cannot be relied on, and it reads as current.
# Five such caveats had outlived their defects when this check was written.
#
# The identifier shape is deliberately narrow.  Two- and three-letter
# namespaces both exist (RT-021 beside LEX-015), but demanding two digits is
# what keeps ordinary prose out -- 'UTF-8' is not a citation.
#
# ⚠️ SPELLED OUT RATHER THAN WITH {2,3}, because the two awks disagree about a
# pattern holding two interval expressions.  It read /[A-Z]{2,3}-[0-9]{2,3}/,
# which BWK awk handles and Debian's mawk does not: given a line with an
# uppercase run before the citation -- 'however many BYTES it takes [LEX-023]'
# -- mawk answered 'X-023', one letter instead of three.  That made this check
# report eighteen citations as dangling on Linux while passing on macOS, which
# is the worst way for a harness to be wrong.  The spelled-out form was
# compared against both.
grep -ohE 'DEF-[0-9]+' "$DEFECTS" 2>/dev/null | sort -u \
  > "$WORK/known_ids"
cat "$WORK/ids_sorted" >> "$WORK/known_ids"
sort -u -o "$WORK/known_ids" "$WORK/known_ids"

awk '
    /^## Annex/ { stop = 1 }
    stop { next }
    /^##### (conformance|refusals)\// { want = 1; next }
    want && /^```algol24/ { want = 0; incode = 1; next }
    incode && /^```/ { incode = 0; next }
    incode {
        s = $0
        while (match(s, /[A-Z][A-Z][A-Z]?-[0-9][0-9][0-9]?/)) {
            print NR "\t" substr(s, RSTART, RLENGTH)
            s = substr(s, RSTART + RLENGTH)
        }
    }
' "$SPEC" | sort -u -k2,2 > "$WORK/case_cites"

DANGLING=0
while IFS="$(printf '\t')" read -r line id; do
    grep -qxF "$id" "$WORK/known_ids" || {
        problem "$SPEC:$line cites [$id] from inside a case, and no such rule or live defect exists"
        DANGLING=$((DANGLING + 1))
    }
done < "$WORK/case_cites"

[ "$DANGLING" -eq 0 ] && \
    echo "  $(wc -l < "$WORK/case_cites" | tr -d ' ') rule(s) cited from inside a case, all defined"

# ⚠️ The two markers a rule uses to admit it is ahead of the implementation each
# owe the reader somewhere to go, and a marker with nowhere to go is worse than
# none -- it announces a gap and then strands whoever followed it.
#
#   NOT YET IMPLEMENTED  wrong outright   -> must CITE a defect in its trailer
#   PARTLY IMPLEMENTED   wrong in part    -> must NAME a defect in its text
#   PLANNED              not wrong at all -> must name Annex H
#
# PARTLY IMPLEMENTED is the looser of the first two on purpose: the half that
# works is pinned by a conformance program, so that is what the trailer holds,
# and the failing half is named in prose.
#
# Getting these backwards is the specific mistake worth catching: writing PLANNED
# over a defect quietly excuses it, and writing NOT YET IMPLEMENTED over planned
# work invents a defect that does not exist.

awk '/^\*\*\[[A-Z]+-[0-9]+\]\*\*/ {
         if (id != "") { print id "\t" nyi "\t" partly "\t" planned "\t" names }
         match($0, /\[[A-Z]+-[0-9]+\]/)
         id = substr($0, RSTART + 1, RLENGTH - 2)
         nyi = 0; partly = 0; planned = 0; names = 0
     }
     /NOT YET IMPLEMENTED/         { nyi = 1 }
     /PARTLY IMPLEMENTED/          { partly = 1 }
     /PLANNED — a later generation/ { planned = 1 }
     /DEF-[0-9]/                   { names = 1 }
     END { if (id != "") print id "\t" nyi "\t" partly "\t" planned "\t" names }' \
    "$SPEC" > "$WORK/markers"

awk -F'\t' '$2 == 1 {print $1}'             "$WORK/markers" | sort -u > "$WORK/nyi"
awk -F'\t' '$3 == 1 && $5 == 0 {print $1}'  "$WORK/markers" | sort -u > "$WORK/partly_bare"
awk -F'\t' '$3 == 1 {print $1}'             "$WORK/markers" | sort -u > "$WORK/partly"
awk -F'\t' '$4 == 1 {print $1}'             "$WORK/markers" | sort -u > "$WORK/planned"

NYI_UNTRACKED=$(comm -23 "$WORK/nyi" "$WORK/has_defect" | tr '\n' ' ')
[ -n "$NYI_UNTRACKED" ] \
    && problem "marked NOT YET IMPLEMENTED but citing no defect: $NYI_UNTRACKED"

PARTLY_BARE=$(tr '\n' ' ' < "$WORK/partly_bare")
[ -n "$PARTLY_BARE" ] \
    && problem "marked PARTLY IMPLEMENTED but naming no defect: $PARTLY_BARE"

BOTH=$(comm -12 "$WORK/nyi" "$WORK/planned" | tr '\n' ' ')
[ -n "$BOTH" ] \
    && problem "marked both NOT YET IMPLEMENTED and PLANNED, which cannot both be true: $BOTH"

if [ -s "$WORK/planned" ] && ! grep -q '^## Annex H' "$HISTORY"; then
    problem "rule(s) marked PLANNED but the specification has no Annex H"
fi

[ -z "$NYI_UNTRACKED" ] && [ -z "$BOTH" ] && [ -z "$PARTLY_BARE" ] && {
    echo "  $(wc -l < "$WORK/nyi" | tr -d ' ') rule(s) ahead of the implementation, each citing a defect"
    echo "  $(wc -l < "$WORK/partly" | tr -d ' ') rule(s) partly implemented, each naming one"
    echo "  $(wc -l < "$WORK/planned" | tr -d ' ') rule(s) planned for a later generation"
}

# ⚠️ Annex entries must be numbered in the order they appear.  This is checked
# because it has been got wrong four times: Annex E was stranded between two
# chapters, F and G were inserted ahead of it, and H-3 and C-6 each landed above
# entries that should precede them.  An out-of-order annex reads as though an
# entry is missing, and the mistake is invisible in a diff of an inserted block.

awk '/^## Annex ([A-Z]) /{ annex = $3 }
     /^\*\*[A-Z]-[0-9]+ /{
         match($0, /[A-Z]-[0-9]+/)
         tag = substr($0, RSTART, RLENGTH)
         split(tag, part, "-")
         if (part[1] != last_letter) { last_letter = part[1]; last_n = 0 }
         if (part[2] + 0 <= last_n) print tag " follows " part[1] "-" last_n
         last_n = part[2] + 0
     }' "$SPEC" > "$WORK/annex_order"

if [ -s "$WORK/annex_order" ]; then
    while read -r line; do
        problem "annex entries are out of order: $line"
    done < "$WORK/annex_order"
else
    echo "  annex entries are numbered in order"
fi

# ⚠️ Both directions.  Every case the specification cites must exist -- checked
# above -- and every case that exists must be cited by some rule.  Without the
# second, a case can sit in the corpus running green while no rule points at it,
# so a reader following a rule never finds its reproduction and nobody notices
# the citation was never written.  Six files were in that state when this check
# was added.

find conformance refusals defects -maxdepth 1 -name '*.a24' 2>/dev/null \
  | sed 's|.*/||' | sort -u > "$WORK/cases_on_disk"

{ awk -F'\t' '$2=="conformance"||$2=="refusal"||$2=="defect" {print $3}' "$WORK/cites"
  # ⚠️ A case printed under its rule IS its citation.  The trailer survives only
  # where a second rule points at a case whose body lives elsewhere.
  sed -n 's|^##### conformance/||p; s|^##### refusals/||p' "$SPEC"
  sed -n 's|^    defect  *||p' "$DEFECTS"
} | grep -v '^TBD$' | sort -u > "$WORK/cases_cited"

# ⚠️ Every Annex F ENTRY must have a reproduction, which is a third direction and
# was missing.  The two checks above ask whether a cited file exists and whether
# an existing file is cited -- neither notices an entry in Annex F whose case has
# been deleted, because a fixed defect's entry stops citing anything at all.  Two
# entries were in that state when this check was added: DEF-19 and DEF-30, both
# describing faults that had been fixed, both reading as open.

{ grep -oE '^\*\*DEF-[0-9]+[a-z]*' "$DEFECTS" || true; } | sed 's/^\*\*//' | sort -u > "$WORK/annex_defects"

find defects -maxdepth 1 -name 'DEF-*.a24' 2>/dev/null \
  | sed 's|.*/||; s/^\(DEF-[0-9]*[a-z]*\)-.*/\1/' | sort -u > "$WORK/defect_cases"

# ⚠️ Annex C's divergences are checked in TWO places, and the split is the point.
# Here: a 'gap' citation names a case that exists, and every live entry has one.
# In conform.sh: that case still actually diverges -- which only a script that
# has just compiled every case can know.  A divergence needs no recorded file of
# its own, unlike a defect: the conformance expectation IS the correct answer
# and the compiled run is the fault.

{ grep -E '^    gap  ' "$HISTORY" || true; } | awk '{print $2}' | sort -u > "$WORK/gap_cited"

MISSING_GAP=""
while read -r _case; do
    [ -n "$_case" ] || continue
    [ -f "conformance/$_case" ] || [ -f "refusals/$_case" ] \
        || MISSING_GAP="$MISSING_GAP $_case"
done < "$WORK/gap_cited"

if [ -n "$MISSING_GAP" ]; then
    problem "Annex C cites case(s) that do not exist:$MISSING_GAP"
fi

# Live entries -- those not marked Withdrawn -- and how many carry a citation.
# ⚠️ Reported rather than failed: the mapping from Annex C to the cases that
# demonstrate it is the work of Generation 2, and this counts it down.
ENTRIES=$(grep -cE '^\*\*C-[0-9]+ —' "$HISTORY" || true)
WITHDRAWN=$(grep -cE '^\*\*\*Withdrawn\.\*\*\*' "$HISTORY" || true)
LIVE=$((ENTRIES - WITHDRAWN))
CITEDC=$(wc -l < "$WORK/gap_cited" | tr -d ' ')

echo "  Annex C: $CITEDC gap citation(s) across $LIVE live divergence(s)"

# ⚠️ AN ENTRY MAY DECLARE THAT IT HAS NO REPRODUCTION TO CARRY, and the marker
# sits beside its reason in the entry itself -- `vm/reference.sh`'s own
# `not-an-opcode` exemption, applied here.  DEF-42 is the first: the only known
# reproduction is a PERTURBATION of a file in another repository, which this one
# cannot check in and must not copy, every project using the language having its
# own maintainer.
#
# ⚠️ IT IS NAMED IN THE REPORT RATHER THAN HIDDEN, and a stale one FAILS: an
# exemption for an entry that does have a reproduction would quietly shrink what
# this check covers, which is the same trap `vm/reference.sh` records for a name
# declared unmeasurable that is measured after all.  Both directions were seen
# red before being trusted.
{ grep -oE '^<!-- spec\.sh: no-reproduction DEF-[0-9]+[a-z]*' "$DEFECTS" || true; } \
  | sed 's/.*no-reproduction //' | sort -u > "$WORK/defect_exempt"

WRONGLY=$(comm -12 "$WORK/defect_exempt" "$WORK/defect_cases" | tr '\n' ' ')
if [ -n "$WRONGLY" ]; then
    problem "Annex F entr(ies) claim no reproduction and have one: $WRONGLY"
fi

comm -23 "$WORK/annex_defects" "$WORK/defect_cases" \
  | comm -23 - "$WORK/defect_exempt" > "$WORK/annex_stale"

STALE=$(tr '\n' ' ' < "$WORK/annex_stale")
if [ -n "$STALE" ]; then
    problem "Annex F entr(ies) with no reproduction, so a fixed defect still reads as open: $STALE"
else
    EXEMPT=$(tr '\n' ' ' < "$WORK/defect_exempt")
    echo "  every Annex F entry has a reproduction ($(wc -l < "$WORK/annex_defects" | tr -d ' ') defects)"
    [ -n "$EXEMPT" ] && echo "  except, by their own admission: $EXEMPT"
fi

# ⚠️ Annex H's pins were checked by nothing, and rotted exactly as predicted.
# A planned change is pinned by a case recording the CURRENT rule, so the case
# is meant to be rewritten in the generation that lands the change -- which is
# the moment the citation goes stale.  H-1 and H-2 landed in Generation 3 and
# went on citing the two refusals that were deleted with them, for a whole
# generation, in the annex whose own preamble describes that very sequence.
#
# ⚠️ A landed entry is skipped rather than dropped.  It has no live pin by
# definition, and its prose is worth keeping: it says what the language used to
# do, which the rule it changed no longer records anywhere.

awk '/^## Annex H/{inH=1} inH' "$HISTORY" \
  | awk '/^\*\*H-[0-9]/{landed=0} /^\*\*\*Landed/{landed=1} !landed' \
  | grep -oE '(conformance|refusals)/[A-Za-z0-9.-]+\.a24' | sort -u > "$WORK/h_pins"

MISSING_PIN=""
while read -r _case; do
    [ -n "$_case" ] || continue
    [ -f "$_case" ] || MISSING_PIN="$MISSING_PIN $_case"
done < "$WORK/h_pins"

if [ -n "$MISSING_PIN" ]; then
    problem "Annex H pins case(s) that do not exist:$MISSING_PIN"
else
    echo "  every live Annex H pin exists ($(wc -l < "$WORK/h_pins" | tr -d ' ') pins)"
fi

UNCITED=$(comm -23 "$WORK/cases_on_disk" "$WORK/cases_cited" | tr '\n' ' ')
if [ -n "$UNCITED" ]; then
    problem "case file(s) no rule cites: $UNCITED"
else
    echo "  every case file is cited ($(wc -l < "$WORK/cases_on_disk" | tr -d ' ') files)"
fi

# ⚠️ A cross-reference like [VAR-017] must name a rule that exists.  Nothing
# checked this until the specification was finished and about to be read
# carefully, and a dangling reference is the most frustrating thing a reader can
# meet: it looks deliberate, and following it costs a search that ends nowhere.
#
# ⚠️ Defect and annex identifiers -- DEF-12, C-4, D-15, H-9 -- are deliberately
# NOT bracketed, so that the brackets mean one thing.  One had slipped through.

grep -oE '\[[A-Z]+-[0-9]+\]' "$SPEC" | tr -d '[]' | sort -u > "$WORK/xrefs"

DANGLING=$(comm -23 "$WORK/xrefs" "$WORK/ids_sorted" | tr '\n' ' ')
if [ -n "$DANGLING" ]; then
    problem "cross-reference(s) to a rule that does not exist: $DANGLING"
else
    echo "  $(wc -l < "$WORK/xrefs" | tr -d ' ') distinct rule cross-reference(s) resolve"
fi

# ------------------------------------------------------------------ tables --
#
# ⚠️ A list transcribed into prose is the most rot-prone thing a specification
# can hold, and this repository has already lost one: the VS Code grammar's
# keyword list was a hand copy that nothing checked.  Any enumeration the
# specification states must be derived from the source and compared, not
# trusted.  This is the first of that family; operators and built-ins will want
# the same treatment.

echo
echo "Tables"

sed -n '/var  Keywords := \[/,/TOKEN_WHILE\];/p' compiler/Scanner.a24 \
  | grep -oE "'[a-z]+':" | tr -d "':" | sort -u > "$WORK/kw_source"

# ⚠️ [LEX-010] carries TWO fenced blocks: the keywords of the language, and --
# under the NOT YET IMPLEMENTED note -- the ones the scanner registers in error.
# The scanner must match their UNION, or the specification has lost track of a
# word in one direction or the other. Checking only the first block would report
# every specified removal as a discrepancy, which is exactly the noise that gets
# a checker switched off.

awk '     # ⚠️ A printed case is documentation, not structure.  Its program and its
     # shell output are fenced, so a scan counting fences or reading grammar
     # must step over the whole block.
     /^##### (conformance|refusals)\// { skipcase = 1; next }
     skipcase && /^```console/ { inconsole = 1; next }
     skipcase && inconsole && /^```$/ { skipcase = 0; inconsole = 0; next }
     skipcase { next }
     /\*\*\[LEX-010\]\*\*/{f=1; next}
     f && /^\*\*\[LEX-011\]\*\*/{exit}
     f && /^```$/ { c++; next }
     f && c % 2 == 1 { print }' "$SPEC" \
  | tr -s ' \n' '\n' | grep -vE '^$' | sort -u > "$WORK/kw_spec"

awk '     # ⚠️ A printed case is documentation, not structure.  Its program and its
     # shell output are fenced, so a scan counting fences or reading grammar
     # must step over the whole block.
     /^##### (conformance|refusals)\// { skipcase = 1; next }
     skipcase && /^```console/ { inconsole = 1; next }
     skipcase && inconsole && /^```$/ { skipcase = 0; inconsole = 0; next }
     skipcase { next }
     /\*\*\[LEX-010\]\*\*/{f=1; next}
     f && /^```$/ { c++; if (c == 2) exit; next }
     f && c == 1  { print }' "$SPEC" \
  | tr -s ' \n' '\n' | grep -vE '^$' | sort -u > "$WORK/kw_norm"

if [ ! -s "$WORK/kw_source" ] || [ ! -s "$WORK/kw_spec" ]; then
    problem "the keyword table could not be read from one side or the other"
else
    KW_MISSING=$(comm -23 "$WORK/kw_source" "$WORK/kw_spec" | tr '\n' ' ')
    KW_EXTRA=$(comm -13 "$WORK/kw_source" "$WORK/kw_spec" | tr '\n' ' ')

    [ -n "$KW_MISSING" ] && problem "LEX-010 omits keyword(s) the scanner has: $KW_MISSING"
    [ -n "$KW_EXTRA" ]   && problem "LEX-010 lists word(s) the scanner does not: $KW_EXTRA"
    [ -z "$KW_MISSING" ] && [ -z "$KW_EXTRA" ] \
        && echo "  LEX-010 keywords match Scanner.a24 ($(wc -l < "$WORK/kw_norm" | tr -d ' ') in the language, $(( $(wc -l < "$WORK/kw_spec" | tr -d ' ') - $(wc -l < "$WORK/kw_norm" | tr -d ' ') )) registered in error)"

    # ⚠️ The list was checked and the number introducing it was not, which is
    # the gap Annex B fell into.  A count in prose is a claim like any other.
    KW_SAID=$(sed -n 's/^\*\*\[LEX-010\]\*\*  The following \([0-9]*\) words are keywords.*/\1/p' "$SPEC")
    KW_HAVE=$(wc -l < "$WORK/kw_norm" | tr -d ' ')
    if [ "$KW_SAID" = "$KW_HAVE" ]; then
        echo "  LEX-010 says $KW_SAID words, and lists $KW_HAVE"
    else
        problem "LEX-010 says $KW_SAID words over a list of $KW_HAVE"
    fi
fi

# ⚠️ The editor's grammar is a SECOND transcription of the keyword list, and
# nothing else guards it.  CLAUDE.md warns to mirror a new keyword by hand into
# vscode/syntaxes/, which is exactly the kind of instruction that gets followed
# until it is not -- 'div' had to be remembered on the day it was added.
#
# ⚠️ PRESENCE, not correctness.  A keyword mirrored into the wrong rule would
# still color wrongly and pass here.  Matching TextMate's structure would mean
# parsing several patterns that each legitimately list a different subset, and a
# brittle check that cries wolf is worse than a narrow one that does not: this
# catches the failure that actually happens, which is a keyword never mirrored
# at all.
#
# ⚠️ BUT A MENTION IN AN EXCLUSION LIST IS NOT A COLOR, and reading this check
# as though it were hid three keywords for as long as it has existed.  The
# annotation rule carries a negative lookahead naming every keyword, so that a
# case arm is not mistaken for a declared type -- which means `external`,
# `operator` and `property` appeared in the grammar, were colored by nothing,
# and passed.  That one pattern is the only one in the file with a LOOKBEHIND,
# so dropping its line is a narrow and nameable way to leave it out.
#
# ⚠️ AND A MENTION IN PROSE IS NOT A COLOR EITHER, which is the same mistake
# one level down and was made WHILE fixing the first one: the grammar's rules
# carry "comment" fields explaining themselves, so a sentence naming `external`
# kept the check green after the rule coloring it had been deleted.  Both the
# exclusion list and the prose are dropped, leaving the patterns.
#
# What remains unchecked is still which rule a keyword landed in -- see above.

GRAMMAR="vscode/syntaxes/algol24.tmLanguage.json"

if [ ! -f "$GRAMMAR" ]; then
    problem "the editor grammar is missing: $GRAMMAR"
elif [ ! -s "$WORK/kw_source" ]; then
    problem "the keyword list could not be read from Scanner.a24"
else
    grep -v '(?<=' "$GRAMMAR" | grep -v '"comment":' > "$WORK/gr_colored"

    GRAMMAR_MISSING=""
    while read -r word; do
        grep -qE "[^A-Za-z0-9_]${word}[^A-Za-z0-9_]" "$WORK/gr_colored" \
            || GRAMMAR_MISSING="$GRAMMAR_MISSING $word"
    done < "$WORK/kw_source"

    if [ -n "$GRAMMAR_MISSING" ]; then
        problem "the editor grammar colors no rule for keyword(s):$GRAMMAR_MISSING"
    else
        echo "  every keyword is colored by the editor grammar ($(wc -l < "$WORK/kw_source" | tr -d ' ') checked)"
    fi
fi


# ⚠️ [COL-003]'s member matrix is five kinds by twenty names, transcribed by
# hand, and it is the single most rot-prone thing in the document.  [RT-021]'s
# is the same shape for the two resources.  spec/members.a24 asks the
# interpreter which members each kind actually answers for, and both tables are
# compared against the answer -- the same treatment the keyword table and Annex
# B get, for the same reason.
#
# ⚠️ ONE SOURCE, TWO TABLES, and the kinds in each table's own header row are
# what separate them.  Checking a table against every pair the probe prints
# would make each table look as though it omitted the other's, so the source is
# narrowed to the kinds the table actually claims to cover.

check_matrix() {
    RULE=$1; STOP=$2

    awk -v rule="\\\\*\\\\*\\\\[$RULE\\\\]\\\\*\\\\*" -v stop="^\\\\*\\\\*\\\\[$STOP\\\\]\\\\*\\\\*" '
         $0 ~ rule {f=1}
         f && $0 ~ stop {exit}
         f && /^\| /{print}' "$SPEC" > "$WORK/mem_table"

    awk -F'|' 'NR==1 {
                   for (i = 3; i <= NF - 1; i++) { gsub(/ /, "", $i); kind[i] = $i }
                   for (i = 3; i <= NF - 1; i++) print "KIND " kind[i] > "/dev/stderr"
                   next
               }
               NR == 2 { next }
               {
                   n = split($2, names, " ")
                   for (i = 3; i <= NF - 1; i++) {
                       cell = $i; gsub(/ /, "", cell)
                       if (cell == "●")
                           for (j = 1; j <= n; j++) {
                               nm = names[j]; gsub(/`/, "", nm)
                               if (nm != "") print kind[i] " " nm
                           }
                   }
               }' "$WORK/mem_table" 2> "$WORK/mem_kinds" | sort -u > "$WORK/mem_spec"

    # Only the kinds this table names.  A pair for any other kind belongs to the
    # other table and is not this one's to account for.
    sed 's/^KIND //' "$WORK/mem_kinds" | sort -u > "$WORK/mem_kinds_only"
    awk 'NR == FNR { want[$1] = 1; next } want[$1]' \
        "$WORK/mem_kinds_only" "$WORK/mem_all" | sort -u > "$WORK/mem_source"

    if [ ! -s "$WORK/mem_source" ] || [ ! -s "$WORK/mem_spec" ]; then
        problem "the $RULE member matrix could not be read from one side or the other"
        return
    fi

    MEM_MISSING=$(comm -23 "$WORK/mem_source" "$WORK/mem_spec" | tr '\n' ',' | sed 's/,$//')
    MEM_EXTRA=$(comm -13 "$WORK/mem_source" "$WORK/mem_spec" | tr '\n' ',' | sed 's/,$//')
    [ -n "$MEM_MISSING" ] && problem "$RULE omits member(s) the interpreter answers for: $MEM_MISSING"
    [ -n "$MEM_EXTRA" ]   && problem "$RULE claims member(s) the interpreter does not answer for: $MEM_EXTRA"
    [ -z "$MEM_MISSING" ] && [ -z "$MEM_EXTRA" ] \
        && echo "  $RULE matches the interpreter ($(wc -l < "$WORK/mem_source" | tr -d ' ') kind/member pairs)"
}

if [ -x bootstrap/algc ]; then
    bootstrap/algc spec/members.a24 2>/dev/null | sort -u > "$WORK/mem_all"

    check_matrix COL-003 COL-004
    check_matrix RT-021  RT-022
fi

# ⚠️ [ERR-010]'s warning is quoted in the document, and a message quoted and
# checked by nobody is exactly what the three checks above exist to prevent.
# spec/warning.a24 provokes them and EVERY line it raises is compared with the
# ones the rule shows -- file, line number and wording together, in order.  The
# scan stops at the next rule, so only what ERR-010 itself quotes counts; a
# warning raised and not quoted fails the run, which is what keeps the rule's
# count of them honest.
#
# ⚠️ The corpus CANNOT do this.  conform.sh drops [WARN] from both sides by
# design, because the front end is shared and the two processors raise the
# warning at different moments; so a conformance case can exercise the warning
# but can never see it.  This check is the only thing holding the wording.

# ⚠️ TWO FIXTURES, because one of the warnings is raised while EMITTING C.
# An interpreted run never reaches the C back end, so spec/warning.a24 cannot
# provoke it however it is written -- spec/warning-emitted.a24 is compiled for
# exactly that one, and its line is quoted after the others.  Appending the two
# runs in that order is what lets a single comparison hold all of them.
# ⚠️ BOTH RUNS CAPTURE THE ERROR STREAM, because a warning is written there.
# This discarded it, which was right while Console.Warn used WriteLn and became
# a check that could never see its subject the moment the warning moved to
# where a diagnostic belongs -- it would have reported ERR-010 quoting a
# warning nothing raises, naming the rule rather than the stream.
if [ -x bootstrap/algc ]; then
    bootstrap/algc spec/warning.a24 2>&1 \
      | sed "s/$(printf '\033')\\[[0-9;]*m//g" \
      | grep '^\[WARN\]' > "$WORK/warn_actual" || true

    mkdir -p "$WORK/emitted"
    bootstrap/algc --compile --out="$WORK/emitted" spec/warning-emitted.a24 2>&1 \
      | sed "s/$(printf '\033')\\[[0-9;]*m//g" \
      | grep '^\[WARN\]' >> "$WORK/warn_actual" || true

    # A third, raised while names are resolved and so ahead of the rest.
    bootstrap/algc spec/warning-field.a24 2>&1 \
      | sed "s/$(printf '\033')\\[[0-9;]*m//g" \
      | grep '^\[WARN\]' >> "$WORK/warn_actual" || true

    # A fourth, for the '.?' chain, quoted last and so run last.
    bootstrap/algc spec/warning-chain.a24 2>&1 \
      | sed "s/$(printf '\033')\\[[0-9;]*m//g" \
      | grep '^\[WARN\]' >> "$WORK/warn_actual" || true

    awk '/\*\*\[ERR-010\]\*\*/{f=1; next}
         f && /^\*\*\[[A-Z]+-[0-9]+\]\*\*/{exit}
         f && /^\[WARN\] /{print}' "$SPEC" > "$WORK/warn_spec"

    # ⚠️ AND NOTHING ON STANDARD OUTPUT, which is the half the comparison above
    # cannot see: it greps a merged capture, so a warning written to the wrong
    # stream still matches.  A warning is NON-BLOCKING, so the program runs and
    # prints -- sharing its stream interleaved a diagnostic with the program's
    # own output and broke anything comparing that output byte for byte.
    # `algol24-library` reported it as L-4 and could only defend against it by
    # auditing names.  The conformance corpus cannot hold this either, because
    # render() drops [WARN] from both sides by design.
    bootstrap/algc spec/warning.a24 2>/dev/null \
      | sed "s/$(printf '\033')\\[[0-9;]*m//g" \
      | grep '^\[WARN\]' > "$WORK/warn_stdout" || true

    if [ -s "$WORK/warn_stdout" ]; then
        problem "ERR-010's warning is written to standard output, where it
      mixes with the program's own:
      $(head -1 "$WORK/warn_stdout")"
    else
        echo "  ERR-010's warnings keep off standard output"
    fi

    if [ ! -s "$WORK/warn_actual" ]; then
        problem "ERR-010 quotes a warning that spec/warning.a24 does not raise"
    elif [ ! -s "$WORK/warn_spec" ]; then
        problem "ERR-010 states no warning line to check"
    elif ! cmp -s "$WORK/warn_actual" "$WORK/warn_spec"; then
        problem "ERR-010's warning differs from the one raised:
      stated: $(cat "$WORK/warn_spec")
      raised: $(cat "$WORK/warn_actual")"
    else
        echo "  ERR-010 matches the $(wc -l < "$WORK/warn_actual" | tr -d ' ') warning(s) algc raises"
    fi

    # And this repository's own sources raise none, which CLAUDE.md promises.
    for own in compiler/Main.a24 vm/run.a24; do
        mkdir -p "$WORK/own"
        raised=$(bootstrap/algc --compile --out="$WORK/own" "$own" 2>&1 | grep 'WARN' | head -3 || true)

        if [ -n "$raised" ]; then problem "$own raises a warning:
      $raised"
        else echo "  $own raises no warning"
        fi
    done
fi

# ⚠️ Annex A repeats every production the chapters state.  A repetition that
# nothing checks is the same bet this repository has already lost twice, so
# both directions are compared: a production stated in a chapter and missing
# from the annex, and one in the annex that no chapter defines.

awk '     # ⚠️ A printed case is documentation, not structure.  Its program and its
     # shell output are fenced, so a scan counting fences or reading grammar
     # must step over the whole block.
     /^##### (conformance|refusals)\// { skipcase = 1; next }
     skipcase && /^```console/ { inconsole = 1; next }
     skipcase && inconsole && /^```$/ { skipcase = 0; inconsole = 0; next }
     skipcase { next }
     /^## 3\. Source code/{on=1} /^## Annex/{on=0}
     on && /^```/ {f = !f; next}
     on && f && /^[A-Za-z_][A-Za-z_0-9]*[ \t]*=/ {
         sub(/[ \t]*=.*/, ""); print
     }' "$SPEC" | sort -u > "$WORK/prod_chapters"

awk '/^## Annex A/{on=1} /^## Annex B/{on=0}
     on && /^```/ {f = !f; next}
     on && f && /^[A-Za-z_][A-Za-z_0-9]*[ \t]*=/ {
         sub(/[ \t]*=.*/, ""); print
     }' "$SPEC" | sort -u > "$WORK/prod_annex"

PROD_MISSING=$(comm -23 "$WORK/prod_chapters" "$WORK/prod_annex" | tr '\n' ' ')
PROD_EXTRA=$(comm -13 "$WORK/prod_chapters" "$WORK/prod_annex" | tr '\n' ' ')
[ -n "$PROD_MISSING" ] && problem "Annex A omits production(s) a chapter states: $PROD_MISSING"
[ -n "$PROD_EXTRA" ]   && problem "Annex A states production(s) no chapter defines: $PROD_EXTRA"
[ -z "$PROD_MISSING" ] && [ -z "$PROD_EXTRA" ] \
    && echo "  Annex A matches the chapters ($(wc -l < "$WORK/prod_chapters" | tr -d ' ') productions)"

# ⚠️ Annex B is derived from the names the interpreter registers, not from the
# chapter that describes them, so a built-in added to the language without a
# specification entry is caught here rather than going unnoticed.

grep -oE "Builtins\.Define \('[A-Za-z]+'" compiler/Interpreter.a24 \
  | sed "s/.*'\(.*\)'/\1/" | sort -u > "$WORK/bi_source"

awk '/^## Annex B/{on=1} /^## Annex G/{on=0}
     on && /^\| `/ { gsub(/^\| `|`.*$/, ""); print }' "$SPEC" | sort -u > "$WORK/bi_annex"

BI_MISSING=$(comm -23 "$WORK/bi_source" "$WORK/bi_annex" | tr '\n' ' ')
BI_EXTRA=$(comm -13 "$WORK/bi_source" "$WORK/bi_annex" | tr '\n' ' ')
[ -n "$BI_MISSING" ] && problem "Annex B omits built-in(s) the interpreter registers: $BI_MISSING"
[ -n "$BI_EXTRA" ]   && problem "Annex B lists name(s) the interpreter does not register: $BI_EXTRA"
[ -z "$BI_MISSING" ] && [ -z "$BI_EXTRA" ] \
    && echo "  Annex B matches Interpreter.a24 ($(wc -l < "$WORK/bi_source" | tr -d ' ') built-ins)"

# ⚠️ THE GRAMMAR'S BUILT-IN AND TYPE LISTS ROT THE SAME WAY, and had: `Max` and
# `Mod` were colored as built-ins for releases after [RT-010] and [RT-011]
# removed them, `IsEmpty` was listed as a built-in where it is a collection's
# property, and `Window` and `Raised` were colored as built-in TYPES while
# appearing nowhere in this specification at all.  Nineteen real built-ins had
# no color.
#
# Three questions, because the two lists are not interchangeable: seven names
# both construct a value and name its type [TYP-001], so they live in the type
# rule and the function rule legitimately omits them.
#
#   1. every name Annex B lists is colored somewhere;
#   2. every name the FUNCTION rule claims is a built-in the interpreter
#      registers;
#   3. every name the TYPE rule claims is a type name.

grammar_list() {
    sed -n "/\"$1\": {/,/}/p" "$GRAMMAR" \
      | sed -n 's/.*"match": "(?i:\\\\b(\(.*\))\\\\b)".*/\1/p' \
      | tr '|' '\n' | sed '/^$/d' | sort -u
}

if [ -f "$GRAMMAR" ] && [ -s "$WORK/bi_source" ]; then
    grammar_list builtin-function > "$WORK/gr_fn"
    grammar_list builtin-type     > "$WORK/gr_type"

    # 'Any' is a declaration only and 'Real' a second spelling of Double
    # [TYP-014], so neither is a runtime type and both belong in the type rule.
    #
    # 'Coroutine' is both a built-in NAME and a built-in TYPE, which is why it
    # appears here as well as among the functions: `Coroutine (Body)` makes one
    # [RT-037] and `var C : Coroutine` declares one, the way `Buffer` and
    # `TextFile` are each both.
    printf '%s\n' Any Array Boolean Buffer Char Coroutine Double Integer List Map \
                  Pointer Real Set Stack String TextFile | sort -u > "$WORK/type_source"

    sort -u "$WORK/gr_fn" "$WORK/gr_type" > "$WORK/gr_names"

    GR_UNCOLORED=$(comm -23 "$WORK/bi_source" "$WORK/gr_names" | tr '\n' ' ')
    GR_NOT_BUILTIN=$(comm -13 "$WORK/bi_source" "$WORK/gr_fn" | tr '\n' ' ')
    GR_NOT_TYPE=$(comm -13 "$WORK/type_source" "$WORK/gr_type" | tr '\n' ' ')

    [ -n "$GR_UNCOLORED" ] \
        && problem "the editor grammar colors no rule for built-in(s): $GR_UNCOLORED"
    [ -n "$GR_NOT_BUILTIN" ] \
        && problem "the editor grammar colors name(s) as built-ins that are not: $GR_NOT_BUILTIN"
    [ -n "$GR_NOT_TYPE" ] \
        && problem "the editor grammar colors name(s) as built-in types that are not: $GR_NOT_TYPE"

    [ -z "$GR_UNCOLORED" ] && [ -z "$GR_NOT_BUILTIN" ] && [ -z "$GR_NOT_TYPE" ] \
        && echo "  the editor grammar colors every built-in and no name that is not one"
fi

# ⚠️ A BUILT-IN MISSING FROM THE MACHINE'S ARITY TABLE IS A DIVERGENCE AND
# NOTHING REFUSES IT.  A wrong count then answers `No built-in fields takes 0
# arguments.` where both other processors say `Expected 1 arguments but got
# 0.` -- so the fault is a quietly different sentence rather than a gap, and it
# arrived six names at a time twice.  The variadic ones name their own counts
# above the table and are declared exempt beside it, so adding one without
# either an arity or an exemption is what goes red here.

tr 'A-Z' 'a-z' < "$WORK/bi_source" | sort -u > "$WORK/bi_folded"

sed -n "s/^.*spec\.sh: variadic *= *//p" vm/Vm.a24 \
  | tr ' ' '\n' | sed '/^$/d' | sort -u > "$WORK/bi_variadic"

sed -n "/^var BUILTIN_ARITY/,/];/p" vm/Vm.a24 \
  | grep -oE "'[a-z]+' *:" | sed "s/'\([a-z]*\)'.*/\1/" | sort -u > "$WORK/bi_arity"

sort -u "$WORK/bi_arity" "$WORK/bi_variadic" > "$WORK/bi_covered"

AR_MISSING=$(comm -23 "$WORK/bi_folded" "$WORK/bi_covered" | tr '\n' ' ')
AR_EXTRA=$(comm -13 "$WORK/bi_folded" "$WORK/bi_covered" | tr '\n' ' ')
[ -n "$AR_MISSING" ] && problem "vm/Vm.a24 gives no arity and no variadic exemption for: $AR_MISSING"
[ -n "$AR_EXTRA" ]   && problem "vm/Vm.a24 names an arity or exemption for a name the interpreter does not register: $AR_EXTRA"
[ -z "$AR_MISSING" ] && [ -z "$AR_EXTRA" ] \
    && echo "  BUILTIN_ARITY covers the built-ins ($(wc -l < "$WORK/bi_arity" | tr -d ' ') with an arity, $(wc -l < "$WORK/bi_variadic" | tr -d ' ') variadic)"

# ⚠️ THE TABLE WAS CHECKED AND THE SENTENCE ABOVE IT WAS NOT, which is how
# Annex B came to say "thirty-four built-in names" over a table of thirty-three.
# Removing 'Mod' from the table was caught by the comm above; the prose was
# nobody's job.  A spelled-out count is still a claim, so it is checked here.
#
# ⚠️ RT-001's fenced list is the OTHER copy of this set, and it holds the thirty
# names available outside a test run -- the three TST-012 assertions are
# [RT-002]'s.  Nothing compared it to the interpreter before, so it could have
# drifted in either direction without a harness noticing.
words_to_number() {
    awk -v w="$1" 'BEGIN {
        split("twenty 20 thirty 30 forty 40 fifty 50 sixty 60 " \
              "seventy 70 eighty 80 ninety 90", t, " ")
        split("one 1 two 2 three 3 four 4 five 5 six 6 " \
              "seven 7 eight 8 nine 9", u, " ")
        for (i = 1; i in t; i += 2) tens[t[i]]  = t[i + 1]
        for (i = 1; i in u; i += 2) units[u[i]] = u[i + 1]

        n = split(tolower(w), part, "-")
        if (!(part[1] in tens)) { print "?"; exit }
        total = tens[part[1]]
        if (n > 1) { if (!(part[2] in units)) { print "?"; exit }
                     total += units[part[2]] }
        print total
    }'
}

BI_TOTAL=$(wc -l < "$WORK/bi_source" | tr -d ' ')

# The always-available set is every registration that is not a TST-012
# assertion, which is exactly what RT-001 undertakes to list.
grep -vxE 'AssertTrue|AssertEqual|Fail' "$WORK/bi_source" > "$WORK/bi_always"
BI_ALWAYS=$(wc -l < "$WORK/bi_always" | tr -d ' ')

awk '/^\*\*\[RT-001\]\*\*/ {on = 1}
     on && /^```/ {f = !f; if (!f && seen) exit; if (f) seen = 1; next}
     on && f {for (i = 1; i <= NF; i++) print $i}' "$SPEC" \
  | sort -u > "$WORK/bi_rt001"

RT_MISSING=$(comm -23 "$WORK/bi_always" "$WORK/bi_rt001" | tr '\n' ' ')
RT_EXTRA=$(comm -13 "$WORK/bi_always" "$WORK/bi_rt001" | tr '\n' ' ')
[ -n "$RT_MISSING" ] && problem "RT-001 omits built-in(s) available outside a test run: $RT_MISSING"
[ -n "$RT_EXTRA" ]   && problem "RT-001 lists name(s) that are not always available: $RT_EXTRA"
[ -z "$RT_MISSING" ] && [ -z "$RT_EXTRA" ] \
    && echo "  RT-001 lists the always-available built-ins ($BI_ALWAYS of $BI_TOTAL)"

# The three spelled-out counts, each against the number it claims to be.
ANNEXB_SAID=$(words_to_number "$(sed -n 's/^The \([a-z-]*\) built-in names,.*/\1/p' "$SPEC")")
RT001_TOTAL=$(words_to_number "$(sed -n 's/^\*\*\[RT-001\]\*\*  \([A-Za-z-]*\) names are built in\..*/\1/p' "$SPEC")")
RT001_ALWAYS=$(words_to_number "$(sed -n 's/^\*\*\[RT-001\]\*\*.*built in\. \([A-Za-z-]*\) are always$/\1/p' "$SPEC")")

COUNTS_OK=1
[ "$ANNEXB_SAID"  = "$BI_TOTAL" ] \
    || { problem "Annex B says $ANNEXB_SAID built-in names over a table of $BI_TOTAL"; COUNTS_OK=0; }
[ "$RT001_TOTAL"  = "$BI_TOTAL" ] \
    || { problem "RT-001 says $RT001_TOTAL names are built in; the interpreter registers $BI_TOTAL"; COUNTS_OK=0; }
[ "$RT001_ALWAYS" = "$BI_ALWAYS" ] \
    || { problem "RT-001 says $RT001_ALWAYS are always available; the list holds $BI_ALWAYS"; COUNTS_OK=0; }
[ "$COUNTS_OK" -eq 1 ] \
    && echo "  the spelled-out built-in counts match ($BI_TOTAL, $BI_ALWAYS always)"

# ---------------------------------------------------------------- coverage --

if [ "$COVERAGE" -eq 1 ]; then
    echo
    echo "Coverage"

    comm -23 "$WORK/allids" "$WORK/has_unit" > "$WORK/no_unit"

    # ⚠️ Each of these counts the rules citing that KIND, and they overlap: a
    # rule may cite a conformance program for the half that works and a defect
    # for the half that does not, so they do not sum to the total.
    #
    # ⚠️ 'covered by conformance' was once computed as (total - TBD), which
    # measures how many rules are ACCOUNTED FOR rather than how many cite a
    # conformance program. While TBD was non-zero the number looked plausible;
    # when TBD reached zero it read '260 of 260' and claimed full conformance
    # coverage for a document where 64 rules cite only a refusal or a defect.
    echo "  pinned by a unit test:   $(wc -l < "$WORK/has_unit" | tr -d ' ') of $RULE_COUNT"
    echo "  cite a conformance program: $(( $(wc -l < "$WORK/has_conformance" | tr -d ' ') - TBD )) of $RULE_COUNT"
    echo "  cite a refusal:          $(wc -l < "$WORK/has_refusal" | tr -d ' ') of $RULE_COUNT"
    echo "  cite a defect:           $(wc -l < "$WORK/has_defect" | tr -d ' ') of $RULE_COUNT"
    echo "  accounted for:           $(wc -l < "$WORK/has_any" | tr -d ' ') of $RULE_COUNT (the gate; overlaps above)"

    if [ -s "$WORK/no_unit" ]; then
        echo "  no unit test pins these:"
        sed 's/^/    /' "$WORK/no_unit"
    fi
fi

# ⚠️ Which chapters still have rules with no case of their own.  'conformance
# TBD' is an honest admission rather than an error, so it does not fail the run
# -- but a per-chapter count is what says how much of the conformance pass is
# left, and a bare total does not.
#
# Every rule ends with exactly one of three, decided by ONE question -- is the
# interpreter right?  It refuses: a case in refusals/.  It is right: a case in
# conformance/.  It is wrong: a case in defects/.  What the compiler does never
# enters into it; see Annex C.

if [ "$GAPS_REPORT" -eq 1 ]; then
    echo
    echo "Rules still awaiting a case, by chapter"
    awk '/^## /{ chap = $0; sub(/^## /, "", chap) }
         /^\*\*\[[A-Z]+-[0-9]+\]\*\*/ {
             match($0, /\[[A-Z]+-[0-9]+\]/)
             id = substr($0, RSTART + 1, RLENGTH - 2)
             if (id ~ /-000$/) next
             cur = id; total[chap]++; order[++n] = chap
         }
         /^[ \t]+conformance[ \t]+TBD[ \t]*$/ {
             if (cur != "") { tbd[chap]++; ids[chap] = ids[chap] " " cur }
         }
         END {
             for (i = 1; i <= n; i++) {
                 c = order[i]
                 if (seen[c]) continue
                 seen[c] = 1
                 if (tbd[c] > 0)
                     printf "  %3d of %3d  %s\n     %s\n", tbd[c], total[c], c, ids[c]
             }
             for (i = 1; i <= n; i++) { c = order[i]; if (!done[c]) { done[c]=1; g += tbd[c]; r += total[c] } }
             printf "  %d of %d rules await a case.\n", g, r
         }' "$SPEC"
fi

# ---------------------------------------------------------------- the release
#
# ONE VERSION IN THREE PLACES, and nothing else compares them.
#
# compiler/Release.a24 holds the release every binary reports.  The runtime pair
# -- bootstrap/algol.h and bootstrap/algol.c -- carries the same number as an
# integer, so a header and a body from different releases fail at the
# _Static_assert instead of twenty lines deep in symptoms.
#
# ⚠️ Both halves of the runtime are HAND-WRITTEN and copied verbatim by
# --compile, so nothing derives either number from Release.a24.  This is what
# keeps them in step: bumping the release without bumping the runtime turns this
# red, which is the only reason three places can be trusted to agree.

echo
echo "The release"

REL=$(sed -n "s/^const VERSION := '\([^']*\)';.*/\1/p" compiler/Release.a24)
HDR=$(sed -n 's/^#define ALG_RUNTIME_VERSION \([0-9]*\).*/\1/p' bootstrap/algol.h)
BDY=$(sed -n 's/^_Static_assert (ALG_RUNTIME_VERSION == \([0-9]*\).*/\1/p' bootstrap/algol.c)

if [ -z "$REL" ]; then
    echo "  FAIL: compiler/Release.a24 has no VERSION"
    FAILED=1
elif [ -z "$HDR" ]; then
    echo "  FAIL: bootstrap/algol.h has no ALG_RUNTIME_VERSION"
    FAILED=1
elif [ -z "$BDY" ]; then
    echo "  FAIL: bootstrap/algol.c does not assert ALG_RUNTIME_VERSION"
    FAILED=1
else
    # ⚠️ A STAGED BUILD CARRIES A `-dev.N` SUFFIX AND A NUMBER NO RELEASE HOLDS.
    # The tap carries milestones; everything between two of them is a staged
    # build handed straight to a consumer, and the runtime pair still has to
    # move or a mismatched pair is twenty `call to undeclared function` errors
    # instead of one line.  A release is `major * 10000 + minor * 100 + patch`
    # and so is under five digits until major 10; a staged build is that
    # number times 1000 plus its own count, so `0.8.5-dev.1` is 805001 and
    # reads as "900, dev 1".  `packaging/README.md` has the scheme.
    DEV=$(echo "$REL" | sed -n 's/^.*-dev\.\([0-9][0-9]*\)$/\1/p')
    BASE=${REL%%-dev.*}

    WANT=$(echo "$BASE" | awk -F. '{ printf "%d", $1 * 10000 + $2 * 100 + $3 }')

    if [ -n "$DEV" ]; then
        WANT=$((WANT * 1000 + DEV))
        KIND="staged build"
    elif [ "$BASE" != "$REL" ]; then
        echo "  FAIL: Release.a24 is $REL -- a suffix other than '-dev.N'"
        FAILED=1
        KIND=""
    else
        KIND="release"
    fi

    if [ -z "$KIND" ]; then
        :
    elif [ "$HDR" != "$WANT" ]; then
        echo "  FAIL: Release.a24 is $REL (= $WANT) and algol.h says $HDR"
        FAILED=1
    elif [ "$BDY" != "$WANT" ]; then
        echo "  FAIL: algol.h says $HDR and algol.c asserts $BDY"
        FAILED=1
    else
        echo "  the $KIND is $REL, and the runtime pair both say $WANT"
    fi
fi

# The LIBRARY pin, which lives in three places and drifted the first time it
# moved.  Both formulae carry it as a tag in a url; windows.yml carries it as a
# `ref:` under the checkout that fetches the library, and that workflow's own
# comment says it is "pinned to the same version the Homebrew formula carries,
# so the three platforms ship one pairing".  Nothing held it to that, and at
# v0.7.1 the formulae moved to 0.4.0 while the Windows package was built with
# 0.3.1 -- so the zip shipped without the unit the pairing exists for.
#
# ⚠️ IT ESCAPED A GREP FOR THE LIBRARY'S NAME, which is why this is a check
# rather than a habit: in YAML the version is on the line BELOW the repository,
# so searching for `algol24-library` beside a version number finds the two
# formulae and not the workflow.
PIN_A=$(sed -n 's|.*algol24-library/archive/refs/tags/v\([0-9.]*\)\.tar\.gz.*|\1|p' packaging/algol24.rb)
PIN_B=$(sed -n 's|.*algol24-library/archive/refs/tags/v\([0-9.]*\)\.tar\.gz.*|\1|p' packaging/algol24-vm.rb)
PIN_W=$(awk '/repository: schildawg\/algol24-library/ { found = 1; next }
             found && /ref:/ { sub(/^[^v]*v/, ""); print; exit }' \
            .github/workflows/windows.yml)

if [ -z "$PIN_A" ] || [ -z "$PIN_B" ] || [ -z "$PIN_W" ]; then
    echo "  FAIL: the library pin is missing from a formula or from windows.yml"
    FAILED=$((FAILED + 1))
elif [ "$PIN_A" != "$PIN_B" ] || [ "$PIN_A" != "$PIN_W" ]; then
    echo "  FAIL: the library pin differs -- algol24.rb $PIN_A, algol24-vm.rb $PIN_B, windows.yml $PIN_W"
    FAILED=$((FAILED + 1))
else
    echo "  the library pin is $PIN_A in both formulae and in windows.yml"
fi

echo
if [ "$FAILED" -ne 0 ]; then
    echo "FAIL: the specification cites things that do not exist."
    exit 1
fi

echo "OK: every citation resolves."
