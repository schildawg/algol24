# The Algol-24 Programming Language Specification

> **Algol-24 v0.5.7.** Nineteen chapters and three annexes. Every rule is
> decided — what the language should do — and every rule is claimed by a case: a
> program in `conformance/`, a refusal in `refusals/`, or a reproduction in
> `defects/`. `spec/spec.sh` prints how many there are and checks that each
> citation resolves; a count written here would only be a second copy to keep in
> step.
>
> This document describes the language and nothing else. Where the
> implementation disagrees with it, `spec/DEFECTS.md` records the difference and
> carries a program that reproduces it. How the language arrived — the
> divergences that were closed, the questions that were settled, the changes once
> planned — is in `spec/HISTORY.md`.

---

## 1. Introduction

Algol-24 is a retro-modern, gradually typed language: classic Pascal syntax over
unbounded integers, full Unicode, gradual types, closures and a foreign function
interface. This document specifies its lexis, syntax, and semantics.

### 1.1 Authority

**This specification is the authority.** Where an implementation differs from
a rule, the implementation is in error, and the difference is recorded in
`spec/DEFECTS.md` with a program that reproduces it.

That was not always so. Every rule here began as a description of what the
tree-walking interpreter in `compiler/*.a24` does, verified by **running** it
rather than by reading it — and most rules still are exactly that. A rule is
only allowed to depart from the implementation by an explicit decision, and when
it does it carries a marker:

> **NOT YET IMPLEMENTED.** … See DEF-nn.

**A rule without such a marker describes behavior that was observed.** A rule
with one describes behavior that was decided. The distinction is what keeps the
document trustworthy, and it is why the markers are in the normative text rather
than in an annex.

**The specification does not hedge.** Where a behavior is kept despite
looking wrong, it is stated flatly. A specification that argues with itself
cannot be conformed to.

### 1.2 Conformance

An implementation conforms if, for every program, it produces the output and
the exit status this document requires. Diagnostics are part of that surface:
their wording is specified, because it is what a user sees and what one
implementation can be compared against another by.

Where a rule is marked **compile-only** or **interpret-only**, it constrains
that processor alone.

### 1.3 How to read a rule

Every normative statement carries an immutable identifier and its evidence:

**[SRC-000]**  An example rule, stating one thing that a single test can prove
or disprove.

    unit         Scan A Whole Program
    conformance  TBD

**Identifiers are permanent.** They are assigned once, never reused and
never renumbered; sections may be renamed and reordered freely. Numbering the
sections instead would mean that inserting one clause silently rots every
citation to everything after it.

The trailer is machine-readable and `spec/spec.sh` checks every line of it. The
four keys do different jobs, and two of them are easy to confuse:

| Key | Names | Answers |
| --- | --- | --- |
| `interpreter` | a file and symbol in `compiler/*.a24` | where the authority implements this |
| `compiler` | a file and symbol in `bootstrap/algol.c` | where the C back end implements it, when it has a say |
| `unit` | a test in the `compiler/` suite | evidence the rule *transcribes the authority accurately* |
| `conformance` | a program in `conformance/` | a check that *any implementation* obeys the rule |

**`unit` is not conformance evidence, and the distinction is not pedantic.**
A unit test reaches into algc's own classes — it constructs a `Scanner` and
asserts token types — so it tests the implementation, not the language. It is
still worth citing, because [1.1] makes the interpreter normative and a test
pinning the interpreter's behavior therefore pins the language's. But another
implementation has no `Scanner` class to test, so a unit test can never be run
against it. Only a conformance program can.

**Every rule is claimed by a case**, cited as `conformance`, `refusal` or
`defect`. Which of the three is decided by one question — is the interpreter
right? — and `conformance/README.md` explains it. Where no case existed the
value was the literal `TBD`, so the gap was stated rather than left to be
discovered; **that backlog is now empty**, and `spec.sh` still requires the line
so a new rule cannot be added without one.

A rule may cite more than one, and most cases pin more than one rule. A
partly implemented rule cites a conformance program for the half that works and
a defect for the half that does not, so the per-kind counts overlap and do not
sum to the total. `spec.sh --coverage` reports them separately.

`unit` is cited where a test happens to pin the rule and omitted where none
does. It is deliberately not mandatory: a unit test is a test of algc, and
there is no intention that every rule of the language should have one. The
coverage report names the rules that lack one.

Non-normative material — annexes, notes, and anything under a heading marked
*(non-normative)* — carries no identifiers and constrains nothing.

---

## 2. Notation

The syntax is given in Extended Backus-Naur Form, following the Go
specification's conventions:

```
Production  = production_name "=" [ Expression ] "." .
Expression  = Term { "|" Term } .
Term        = Factor { Factor } .
Factor      = production_name | token [ "…" token ] | Group | Option | Repetition .
Group       = "(" Expression ")" .
Option      = "[" Expression "]" .
Repetition  = "{" Expression "}" .
```

Lowercase production names denote lexical tokens; uppercase names denote
non-terminals. Tokens are enclosed in double quotes.

The form `a … b` means the set of characters from `a` through `b` inclusive.
The symbol `∅` marks an empty alternative.

A quoted token in this document is matched **case-insensitively if it is a
keyword** and exactly otherwise. See [SRC-010].

---

## 3. Source code representation

### 3.1 Characters

**[SRC-001]**  Source text is **UTF-8**. A character, not a byte, is the unit
of measurement and of subscripting.

A String carries its own **byte length** beside its pointer, so it may hold a
zero character. It is NUL-terminated as well, which keeps `as_text` cheap for
everything that builds a diagnostic; only the value-semantic operations —
concat, output, equality, hashing, `Copy`, `Pos`, `Length`, subscript — consult
the length.

    unit         Scan A Whole Program

##### conformance/0128-text-is-characters.a24

```algol24
var S := 'café';

WriteLn (Length (S));
WriteLn (S[3]);
WriteLn (Copy (S, 1, 3));
WriteLn (Pos (S, 'é'));
WriteLn (Ord (S[3]));

// A Char is a Unicode code point, and Char and Ord are inverses across the
// whole range [LEX-025].
WriteLn (Char (233));
WriteLn (Ord (Char (233)) = 233);
WriteLn (Length (Str (Char (233))));

// A one-character literal is a Char however many BYTES it takes [LEX-023].
WriteLn ('é' is Char);

// ANY Unicode character may appear in an identifier [SRC-005], and the
// scanner admits every byte above 127 without classifying it [SRC-002].
var café := 3;
WriteLn (café);

// Any script, and no category test -- there is nothing above U+007F that is
// excluded, so the language needs no Unicode tables.
var 日本 := 4;
var Ωμέγα := 5;
WriteLn (日本 + Ωμέγα);

// Including an emoji, which may also LEAD a name -- only a digit and the
// marks '?' and '!' may not [LEX-007].
var 🙂 := 'happy';
var 💩 := 'oops';
WriteLn (🙂 + ' ' + 💩);

// A Unicode DIGIT is an ordinary identifier character too.  Only ASCII 0-9 are
// digits to the number scanner, so this can never start a numeric literal.
var ٠x := 6;
WriteLn (٠x);

// Folding is ASCII-only [SRC-011], so these are two names, not one.
var Straße := 'ok';
WriteLn (Straße);
```

```console
$ algc conformance/0128-text-is-characters.a24
4
é
afé
3
233
é
true
1
true
3
9
happy oops
6
ok
```

##### conformance/0131-a-string-holds-a-zero-character.a24

```algol24
var S := 'a' + Str (Char (0)) + 'b';

WriteLn (Length (S));
WriteLn (Ord (S[1]));

// Equality compares the bytes it has, rather than stopping at the zero.
WriteLn (S = 'a' + Str (Char (0)) + 'b');
WriteLn (Copy (S, 1, 2) = Str (Char (0)) + 'b');

// And so does the hash, or a Map would not find a key it holds.
var M := [S : 'held'];
WriteLn (M.Contains ('a' + Str (Char (0)) + 'b'));

// Characters are still characters [SRC-004].
WriteLn (Length ('café'));
```

```console
$ algc conformance/0131-a-string-holds-a-zero-character.a24
3
0
true
true
true
4
```

**[SRC-002]**  Outside comments, string literals and character literals, every
character must be one the scanner recognizes — a letter [SRC-005], a digit, or
an operator or item of punctuation [LEX-012]. Any other is an error reading
`[line N] Error: Unexpected character: C`.

The scanner used to refuse every non-ASCII byte outright, so no Unicode
character could appear in a program at all outside a comment or a literal.

    unit         Scan Unrecognized Character Is Recorded

##### refusals/0001-unexpected-character.a24

```algol24
// '$' is not a character the scanner recognizes.
var A := 1;
$
```

```console
$ algc refusals/0001-unexpected-character.a24
Uncaught: [line 3] Error: Unexpected character: $
exit: 70
```

**[SRC-003]**  Inside a comment, a string literal or a character literal, any
byte is permitted and is carried through unchanged. A program may therefore
hold text in any encoding, and the language will neither interpret nor validate
it.

##### conformance/0001-source-is-utf8-text.a24

```algol24
// Any byte is permitted inside a comment or a literal: café, naïve, 日本語.
WriteLn ('café');
WriteLn ('日本語');
```

```console
$ algc conformance/0001-source-is-utf8-text.a24
café
日本語
```

**[SRC-004]**  `Length` of a String is its count of **characters**, and
subscripting a String yields the character at that position. `Length('café')` is
4, and `'café'[3]` is `é`.

The same holds for every operation that counts or indexes text — `Copy`, `Pos`,
and `Ord` [16.2].

**Counting characters came out faster than counting bytes**, which is not the
direction it looks. Subscripting text used to call `strlen` on the whole string
for every character, so the scanner walked its entire source once per character
read — quadratic, and nothing had noticed. Caching a string's character count
by pointer removed that: measured over three runs of `./test.sh`, 20.1 s against
21.2 s before.

    conformance  0128-text-is-characters.a24

**[SRC-002] and [SRC-003] together mean an identifier is ASCII while a
string is not.** The restriction is on the *program text the scanner reads*,
not on the data a program may carry.

### 3.2 Letters and digits

**[SRC-005]**  The following classes are used by the grammar:

```
letter          = "a" … "z" | "A" … "Z" | "_" | unicode_character .
decimal_digit   = "0" … "9" .
hex_digit       = decimal_digit | "a" … "f" | "A" … "F" .
binary_digit    = "0" | "1" .
identifier_mark = "?" | "!" .
```

`unicode_character` is **any** character above U+007F, whatever Unicode
classifies it as. `café`, `Straße`, `日本`, `🙂` and `💩` are all identifiers.

**There is no category test, and that is deliberate.** Nothing above U+007F
is excluded, so the language needs no Unicode tables at all — Annex G.3's
mangling escapes whatever C cannot spell as `U` followed by six hexadecimal
digits, and there is nothing left for a classification to decide.

This briefly read `unicode_letter` literally, and the implementation grew a
659-range table of categories Lu, Ll, Lt, Lm and Lo to match. That excluded `🙂`
and `💩`, which are identifiers here, and the table answered a question the
language does not ask. Both were removed.

A Unicode **digit** is therefore an ordinary identifier character. Only ASCII
`0`–`9` are digits to the *number* scanner, so `٠` cannot start a numeric
literal, but it may appear in a name.

`decimal_digit` and `identifier_mark` are still ASCII, and a digit or a mark
may not **lead** [LEX-007]. A character above U+007F may.

    unit         Scan Identifier With A Question Mark

##### conformance/0002-letters-and-digits.a24

```algol24
var Gate? := 1;
var _under := 2;
var a1b2 := 3;
WriteLn (Gate? + _under + a1b2);
```

```console
$ algc conformance/0002-letters-and-digits.a24
6
```
    conformance  0128-text-is-characters.a24

##### conformance/0139-unicode-identifiers.a24

```algol24
var café  := 1;
var Straße := 2;
var 日本   := 4;
var Ωμέγα := 8;
WriteLn (café + Straße + 日本 + Ωμέγα);

// An emoji may LEAD a name; only a digit and the marks may not [LEX-007].
var 🙂 := 'happy';
var 💩 := 'oops';
WriteLn (🙂 + ' ' + 💩);

// A Unicode DIGIT is an ordinary identifier character.  Only ASCII 0-9 are
// digits to the number scanner, so this can never start a numeric literal.
var ٠x := 16;
WriteLn (٠x);

// The marks, which are ASCII and trail only.
var Gate?  := 32;
var Gate!  := 64;
var Ready_Set := 128;
WriteLn (Gate? + Gate! + Ready_Set);

// TWO NAMES THAT MUST NOT COLLIDE, which is why these two.  A mangling that
// wrote '?' as '_q' and passed letters through untouched would emit ONE symbol
// for both, and cc would refuse the result.  Escaping is injective: they are
// 'readyQ' and 'readyVq'.
var Ready?  := 'from the mark';
var Ready_q := 'from the letters';
WriteLn (Ready? + ' / ' + Ready_q);

// And the collision the NEW scheme has to avoid in turn: an identifier
// spelled like an escape.  Lowercasing is what separates them -- 'u01f642'
// against 'U01F642' -- which is why case-insensitivity [SRC-011] and the escape
// space depend on each other.
var U01F642 := 'spelled out';
WriteLn (U01F642 + ' / ' + 🙂);

// Folding is ASCII-only [SRC-011], so these stay two names.
var STRASSE := 256;
WriteLn (Straße + STRASSE);
```

```console
$ algc conformance/0139-unicode-identifiers.a24
15
happy oops
16
224
from the mark / from the letters
spelled out / happy
258
```

**An identifier mark is not a letter.** `?` and `!` may appear *within* an
identifier but may not begin one [LEX-007], so `Gate?` and `Gate!` are each a
single word — one word to the scanner, and one word to double-click — while `?`
and `!` alone are not identifiers at all. `_` is a letter and may lead.

Neither mark is an operator. The language spells negation `not` and inequality
`<>`, so nothing else wants the characters.

### 3.3 Line termination

**[SRC-006]**  A line ends at `#10`. A `#13` immediately preceding it is part of
the terminator and is absorbed with it, so a file with CRLF endings and the same
file with LF endings report identical line numbers.

The two cases below are a **pair**, and neither proves the rule alone: they
are the same program with different line endings, and the rule is that they
report identically.

    unit         Scan Newline
    unit         Scan Comment Ends At Newline

##### conformance/0006-line-endings-lf.a24

```algol24
var A := 1;
var B := 2;
$
```

```console
$ algc conformance/0006-line-endings-lf.a24
Uncaught: [line 3] Error: Unexpected character: $
exit: 70
```

##### conformance/0006-line-endings-crlf.a24

```algol24
var A := 1;
var B := 2;
$
```

```console
$ algc conformance/0006-line-endings-crlf.a24
Uncaught: [line 3] Error: Unexpected character: $
exit: 70
```

**[SRC-007]**  Any **other** `#13` is not a terminator. In source it is
whitespace [SRC-008]; in data it is ordinary text that `ReadLn` returns
[RT-016].

A file whose only line endings are `#13` therefore holds **one line**, in
source and in data alike. Every diagnostic in such a source file reports
`line 1`.

A sharper consequence, from this rule meeting [LEX-001]: a comment runs to
`#10` or to end of file, so **a `//` comment in a file with no `#10` anywhere
swallows the rest of the file**. A CR-only source beginning with a comment is
therefore an empty program that runs and does nothing, rather than one that
fails to compile.

This follows from having a single rule rather than three, and it is the reason
for having one: `#10` terminates everywhere, `#13#10` counts once, and a stray
`#13` is never a terminator in either subsystem. Admitting a lone `#13` as a
third convention would buy compatibility with a format no live system produces,
at the cost of changing how `ReadLn` splits data — so a program reading text
with embedded `#13` bytes that are not line endings would start dividing it
differently.

##### conformance/0007-carriage-return-only.a24

```algol24

```

```console
$ algc conformance/0007-carriage-return-only.a24
```

##### conformance/0009-comment-swallows-a-cr-only-file.a24

```algol24

```

```console
$ algc conformance/0009-comment-swallows-a-cr-only-file.a24
```

> A file with CRLF endings and the same file with LF endings report identical
> line numbers. A lone `#13` between two statements separates them as any other
> whitespace would. Verified.

**[SRC-008]**  Whitespace is the space, `#9` and `#13`. It separates tokens and
is otherwise insignificant.

##### conformance/0003-line-termination.a24

```algol24
// #10 ends a line; space and #9 separate tokens and mean nothing else.
var	A	:=	1;
var   B   :=   2;
WriteLn (A + B);
```

```console
$ algc conformance/0003-line-termination.a24
3
```

**[SRC-009]**  The final line of a file need not be terminated.

##### conformance/0004-final-line-need-not-be-terminated.a24

```algol24
WriteLn ('first');
WriteLn ('last, with no terminator after it');
```

```console
$ algc conformance/0004-final-line-need-not-be-terminated.a24
first
last, with no terminator after it
```

### 3.4 Case

**[SRC-010]**  Keywords are matched case-insensitively. `begin`, `Begin` and
`BEGIN` are the same keyword.

    unit         Scan Keywords

##### conformance/0005-keywords-are-case-insensitive.a24

```algol24
BEGIN
    WriteLn ('upper');
END
Begin
    WriteLn ('mixed');
End
begin
    WriteLn ('lower');
end
```

```console
$ algc conformance/0005-keywords-are-case-insensitive.a24
upper
mixed
lower
```

**[SRC-011]**  Identifiers are matched **case-insensitively**, as keywords are.
`Xyz` and `xyz` are one name, and declaring both in one scope is a duplicate
[VAR-007].

Folding is **ASCII-only**. `Straße` and `STRASSE` are different names.

**This is a decision, not a gap.** Admitting Unicode *case folding* would be a
change to this rule in its own right, and it is not implied by [SRC-005]
admitting every character above U+007F as a letter — that rule needs no tables
precisely because it classifies nothing. Full folding maps `ß` to `ss`, which
would make those two one name — a different language from the one signed off
here.

Only the *lookup* is folded. A diagnostic quotes the lexeme **as written**, so
a program declaring `Xyz` and misspelling it `xyZ` is told about `xyZ`.

Folding happens where a name becomes a **key**, never to the lexeme itself,
through one named function so that every store folds the same way as every
lookup. `compiler/Token.a24`'s `FoldCase` scans for an uppercase letter before
building anything, because a name that is already folded must not allocate.

**Every diagnostic on the path had to be corrected.** Folding the key made
messages echo the key: a program writing `Shared` was told about `shared`, a
unit spelled `Deep` was reported as `deep`. A message names the occurrence the
program wrote.

**A BUILT-IN's name is an identifier too**, and folds like any other [RT-001].
The C back end compared the written spelling against the canonical one, so
`writeln`, `STR`, `length` and `Clock` each missed the table of built-ins
entirely, fell through to *Undefined variable* and became a stub that aborted
when the line ran — where both other processors answered. Eleven of eleven
spellings tried.

**It bit unevenly, which is why it lasted.** A built-in whose canonical
spelling is the one people write never missed, and `clock` is the only one spelt
lower-case — so writing the natural `Clock` was enough.
`algol24-library`'s `graph.a24` had exactly that, waiting for a caller to reach
it. This is the hazard the rule's own paragraph above describes, met in the one
table whose keys were never folded: *every store folds the same way as every
lookup*, and a table of literals is a store.

    conformance  0215-a-builtin-name-folds.a24

##### conformance/0215-a-builtin-name-folds.a24

```algol24
// SRC-011: identifiers are matched without regard to case, and a built-in's
// name is an identifier like any other [RT-001].
//
// Every call below is written in a casing other than the canonical one.  The C
// back end compared the written spelling against the canonical one, so each of
// these fell through to 'Undefined variable' and became a stub that aborted
// when the line ran -- where both other processors answered.
writeln ('from writeln');
WRITELN ('from WRITELN');

WriteLn (STR (1));
WriteLn (length ('abc'));
WriteLn (copy ('abcdef', 1, 2));
WriteLn (POS ('cd', 'abcdef'));
WriteLn (toupper ('x'));
WriteLn (ord ('x'));
WriteLn (CHAR (65));
WriteLn (succ (1));

// 'clock' is the one built-in spelt lower-case, so writing the natural 'Clock'
// was enough to meet this -- which is how algol24-library's graph.a24 carried
// a latent abort.
WriteLn (Clock () is Double);
```

```console
$ algc conformance/0215-a-builtin-name-folds.a24
from writeln
from WRITELN
1
3
bc
-1
X
120
A
2
true
```

##### conformance/0126-identifiers-are-case-insensitive.a24

```algol24
// A variable.
var Total := 0;
TOTAL := total + 5;
WriteLn (ToTaL);

// A field and a method, including the implicit 'this' path inside a method.
class Box;
var Value : Integer;
begin
    constructor Init (V : Integer); begin this.VALUE := V; end
    function Doubled (); begin Exit value * 2; end
end

var B := Box (21);
WriteLn (B.DOUBLED ());
WriteLn (b.value);

// A function.
function Greet (Who : String); begin Exit 'hi ' + Who; end
WriteLn (GREET ('you'));

// An enumeration and its members.  The member still PRINTS as it was
// declared -- only the lookup folds.
type Colour = (Red, Green);
WriteLn (COLOUR.red);
WriteLn (GREEN);

// A built-in member folds too, and this is the half that is easy to miss:
// were 'L.add' to answer 'Undefined property' in one processor and work in the
// other, a program written against either would fail against the other.
var L := [1];
L.add (2);
WriteLn (L.LENGTH);

var S := 'hi';
WriteLn (S.Length);
```

```console
$ algc conformance/0126-identifiers-are-case-insensitive.a24
5
42
21
hi you
Red
Green
2
2
```

##### refusals/0036-case-insensitive-duplicate.a24

```algol24
var Xyz := 1;
var xyz := 2;
```

```console
$ algc refusals/0036-case-insensitive-duplicate.a24
[ERROR] refusals/0036-case-insensitive-duplicate.a24: 'xyz' is already defined.
[ERROR] 2 | var xyz := 2;
[ERROR]   |     ^^^
Uncaught: 'xyz' is already defined.
exit: 70
```

**Folding is uniform**, as Pascal's is: a name is a name whether it is a
keyword, a variable, a field, a method or a type [VAL-006]. A program may not
declare `Count` and `count` as two variables, and may not declare a variable
named `Begin` [LEX-009].

**A module name is the one exception**, and it is not the language's to
make: a module names a file, and the filesystem decides how that name is
matched. See [MOD-002].

---

## 4. Lexical elements

### 4.1 Comments

**[LEX-001]**  A comment begins with `//` and runs to the end of the line, or to
the end of the file if no `#10` follows. It is discarded and forms no token.

    unit         Scan Comment
    unit         Scan Comment Ends At Newline

##### conformance/0011-comments.a24

```algol24
// A comment runs to the end of the line.
WriteLn ('one');   // and may follow code on the same line
/// LEX-002: three slashes are not a distinct form.  The scanner sees '//'
/// followed by a comment whose first character is '/'.
WriteLn ('two');
//WriteLn ('never');
WriteLn ('three');
```

```console
$ algc conformance/0011-comments.a24
one
two
three
```

**[LEX-002]**  `///` is not a distinct form. The scanner sees `//` followed by a
comment whose first character is `/`, and treats it as any other comment.

    conformance  0011-comments.a24

> The project writes documentation comments as `///` by convention, and tools
> may treat them specially. The language does not.

**[LEX-003]**  There are no block comments and no nesting. `{ … }` and
`(* … *)` are not comments. The braces are refused as unexpected characters
[SRC-002]; the parenthesis form scans as a `(` followed by a `*`, which is not
a prefix operator, and fails with `Expect expression!`.

##### refusals/0002-block-comment-braces.a24

```algol24
{ this is not a comment }
WriteLn ('never reached');
```

```console
$ algc refusals/0002-block-comment-braces.a24
Uncaught: [line 1] Error: Unexpected character: }
exit: 70
```

### 4.2 Tokens

**[LEX-004]**  A token is an identifier, a keyword, a literal, or an operator
or item of punctuation. Whitespace and comments separate tokens and are
otherwise discarded.

    unit         Scan Tokens

##### conformance/0017-tokens-and-separation.a24

```algol24
// Whitespace and comments SEPARATE tokens and are otherwise discarded, so the
// same expression written densely and written spaciously is one token stream.
var Dense := 1+2*3;
var Loose :=   1    // a comment between two tokens
    +
    2  *  3 ;

WriteLn (Dense);
WriteLn (Loose);
WriteLn (Dense = Loose);
```

```console
$ algc conformance/0017-tokens-and-separation.a24
7
7
true
```

**[LEX-005]**  Where a shorter and a longer token both match, the longer is
taken. `<` followed by `>` is one `<>`; `<` followed by anything else is a `<`
on its own.

    unit         Scan Less Is Not Greedy

##### conformance/0012-operators.a24

```algol24
// LEX-012: the operators and punctuation.
WriteLn (5 + 3);
WriteLn (5 - 3);
WriteLn (5 * 3);
WriteLn (15 / 3);

// LEX-013: '=' compares, ':=' assigns, '<>' is inequality.  There is no '=='.
var A := 5;
WriteLn (A = 5);
WriteLn (A <> 5);

// LEX-005: the longer token wins.  '<=' is one token, and '<' followed by
// something that is not '>', '=' or '<' is a '<' on its own.
WriteLn (3 <= 3);
WriteLn (3 <  4);
WriteLn (3 >= 3);
WriteLn (3 >  2);

// LEX-012: the bitwise symbols, which the longer-token rule also reaches --
// '<<' is one token where '<' '<' would be two [EXP-024].
WriteLn (6 & 3);
WriteLn (6 | 3);
WriteLn (6 ^ 3);
WriteLn (~6);
WriteLn (1 << 4);
WriteLn (256 >> 4);

// LEX-014: the word operators.  'div' and 'mod' are among them, because '/'
// is real division [EXP-004] and they are how the Integer pair is asked for.
WriteLn (15 div 4);
WriteLn (15 mod 4);
WriteLn (True and True);
WriteLn (True or False);
WriteLn (not False);
WriteLn (5 is Integer);
WriteLn ('a' in ['a', 'b']);
```

```console
$ algc conformance/0012-operators.a24
8
2
15
5.0
true
false
true
true
true
true
2
7
5
-7
16
16
3
3
true
true
true
true
true
```

> `<<><=<` scans as `<`, `<>`, `<=`, `<` — four tokens.

**[LEX-006]**  There is no automatic semicolon insertion. A line ending is
whitespace and never stands in for a `;`.

##### refusals/0004-no-semicolon-insertion.a24

```algol24
WriteLn (1)
WriteLn (2)
```

```console
$ algc refusals/0004-no-semicolon-insertion.a24
[ERROR] refusals/0004-no-semicolon-insertion.a24: Expect ';' after expression.
[ERROR] 1 | WriteLn (1)
[ERROR]   |           ^
Uncaught: Expect ';' after expression.
exit: 70
```

### 4.3 Identifiers

**[LEX-007]**  An identifier is a **letter** followed by any number of letters,
digits and identifier marks. `letter`, `decimal_digit` and `identifier_mark`
are as defined in [SRC-005].

```
identifier = letter { letter | decimal_digit | identifier_mark } .
```

`Gate?`, `Send!`, `_under` and `a1b2` are identifiers. `Ready?Set` is one
identifier too: a mark does not end a word.

    unit         Scan Identifier
    unit         Scan Identifier With A Question Mark

##### conformance/0010-identifier-forms.a24

```algol24
// A letter, then letters, digits and identifier marks in any mixture.  Both
// marks are ordinary identifier characters, so these are four names.
var Gate?  := 1;
var Send!  := 2;
var _under := 4;
var a1b2   := 8;

// A mark does not end a word: Ready?Set is ONE identifier, not three tokens.
var Ready?Set := 16;

WriteLn (Gate? + Send! + _under + a1b2 + Ready?Set);
```

```console
$ algc conformance/0010-identifier-forms.a24
31
```

##### conformance/0120-identifier-marks.a24

```algol24
var Gate?     := 1;
var Send!     := 2;
var _under    := 4;
var a1b2      := 8;
var Ready?Set := 16;

WriteLn (Gate? + Send! + _under + a1b2 + Ready?Set);

// A mark does not end a word, and either may appear more than once.
var Both?!    := 32;
WriteLn (Both?!);
```

```console
$ algc conformance/0120-identifier-marks.a24
31
32
```

**[LEX-008]**  An identifier mark may not **begin** an identifier. `?` and `!`
alone are not identifiers, and neither are `?abc` and `!abc`: the mark is
refused as an unexpected character [SRC-002], because nothing else in the
language claims it.

##### refusals/0032-a-mark-may-not-begin-an-identifier.a24

```algol24
var ? := 7;
```

```console
$ algc refusals/0032-a-mark-may-not-begin-an-identifier.a24
Uncaught: [line 1] Error: Unexpected character: ?
exit: 70
```

> The rule exists so that `Gate?` can be one word without `?` also becoming a
> name. A trailing mark reads as punctuation on a word; a leading one reads as
> an operator the language does not have.

**[LEX-009]**  An identifier may not be spelled the same as a keyword in any
case, because the keyword is recognized first. `var begin := 7;` and
`var BEGIN := 7;` are both refused with `Expect variable name.`

    unit         Scan Keywords

##### refusals/0003-keyword-is-not-a-name.a24

```algol24
var begin := 7;
```

```console
$ algc refusals/0003-keyword-is-not-a-name.a24
[ERROR] refusals/0003-keyword-is-not-a-name.a24: Expect variable name.
[ERROR] 1 | var begin := 7;
[ERROR]   | ^^^
Uncaught: Expect variable name.
exit: 70
```

### 4.4 Keywords

**[LEX-010]**  The following 45 words are keywords and are matched
case-insensitively per [SRC-010]:

```
and     as       begin   break     case    class    const   constructor
continue         div     do        else    end      except  exit
external         false   finally   for     function         goto
if      in       is      mod       nil     not      object  of
operator         or      private   procedure        property
public  raise    super   then      this    true     try     type
uses    var      while
```

    refusals     0203-finally-is-a-keyword.a24

##### refusals/0203-finally-is-a-keyword.a24

```algol24
// LEX-010: 'finally' is a keyword [STM-025] and so cannot name a variable.
// Nothing in the compiler, the machine, the library or either large consumer
// used the word before it became one.

var Finally := 1;

WriteLn (Str (Finally));
```

```console
$ algc refusals/0203-finally-is-a-keyword.a24
[ERROR] refusals/0203-finally-is-a-keyword.a24: Expect variable name.
[ERROR] 5 | var Finally := 1;
[ERROR]   | ^^^
Uncaught: Expect variable name.
exit: 70
```

No other word is a keyword. Every word not in this list is an identifier and
may be declared as a name.

`print` used to be registered in this list, introducing a statement [STM-022].
Neither was part of the language, and `var print := 7;` was refused with
`Expect variable name.`

    unit         Scan Keywords

##### conformance/0133-print-is-an-ordinary-name.a24

```algol24
var print := 7;
WriteLn (print);

print := print + 1;
WriteLn (print);

class Printer;
var print : Integer;
begin
end

var P := Printer ();
P.print := 3;
WriteLn (P.print);

function Emit (print : String);
begin
    Exit 'got ' + print;
end

WriteLn (Emit ('it'));
```

```console
$ algc conformance/0133-print-is-an-ordinary-name.a24
7
8
3
got it
```

**[LEX-011]**  `unit`, `test`, `on` and `extension` are **not** keywords. They
are ordinary identifiers that the grammar recognizes by position — `unit`
opening a file, `test` before a block's quoted name, `on` introducing a
handler, `extension` before `function` or `procedure` [FUN-015] — and each may
be used as a variable name.

    unit         Parse On Is Not A Keyword

##### conformance/0018-context-sensitive-words.a24

```algol24
// 'unit', 'test', 'on' and 'extension' are not keywords.  The grammar
// recognizes them by position, and each may be used as an ordinary name.
var unit := 1;
var test := 2;
var on   := 4;
var extension := 8;

WriteLn (unit + test + on + extension);
```

```console
$ algc conformance/0018-context-sensitive-words.a24
15
```

> `var test := 7;` is a valid declaration, and so are the `unit`, `on` and
> `extension` forms. Verified in all four.

### 4.5 Operators and punctuation

**[LEX-012]**  The following are operators and punctuation:

```
(    )    [    ]    ,    .    ;    :
+    -    *    /    =    :=
<    <=   >    >=   <>
&    |    ^    ~    <<   >>
..   .?
```

`.?` is a `.` with a `?` directly after it [EXP-025], and `..` is asked first.

    unit         Scan Operators
    conformance  0012-operators.a24

**[LEX-013]**  `=` is equality and `:=` is assignment. Inequality is `<>`.
There is no `==`, no `!=` and no `!` operator: negation is `not`, and `!` is an
identifier mark [SRC-005] rather than punctuation.

    unit         Scan Operators
    conformance  0012-operators.a24

> Because `!` never begins a token [LEX-008], `A!=B` is unambiguous: it is the
> identifier `A!` compared with `B`. There is no `!=` for it to be mistaken for.

**[LEX-014]**  `and`, `or`, `not`, `in`, `is`, `as`, `div` and `mod` are
operators spelled as keywords rather than punctuation, and are subject to
[SRC-010].

`div` and `mod` are words for the reason the logical operators are: they are
operations, not punctuation, and Pascal has always spelled them so. It is also
what leaves `/` free to mean one thing — real division [EXP-004] — instead of
two.

    unit         Scan Keywords
    conformance  0012-operators.a24

`{` and `}` are not tokens of the language at all — not as comment
delimiters, not as block delimiters, and not as set constructors. A block is
`begin` … `end`; a collection literal uses `[` and `]`.

### 4.6 Integer literals

**[LEX-015]**  An integer literal is a run of digits in one of three bases,
with an optional separator between digits.

```
integer_lit = decimal_lit | hex_lit | binary_lit .

decimal_lit = decimal_digit { [ "_" ] decimal_digit } .
hex_lit     = "0x" hex_digit { [ "_" ] hex_digit } .
binary_lit  = "0b" binary_digit { [ "_" ] binary_digit } .
```

The base prefix and the hexadecimal digits are matched **without regard to
case**, as every other name in the language is [SRC-011]: `0XFF`, `0xff` and
`0xFF` are one literal.

    unit         Scan Number
    unit         Scan Integer Is Not A Double

##### conformance/0013-integer-literals.a24

```algol24
// LEX-015: a run of decimal digits.
WriteLn (42);

// LEX-017: leading zeros are permitted and carry no meaning -- 007 is seven,
// not an octal.
WriteLn (007);

// LEX-019: there is no negative literal.  A leading '-' is the unary operator,
// which is why '2-1' is a subtraction rather than two adjacent expressions.
WriteLn (-5);
WriteLn (2-1);

// A literal has no upper bound, because an Integer has none [LEX-018].  These
// are ordinary runs of digits, not values near a limit.
WriteLn (2147483647);
WriteLn (1234567890);

// A leading '-' is the operator here too, so this is unary minus over one
// positive literal and a subtraction of another.
WriteLn (-2147483647 - 1);
```

```console
$ algc conformance/0013-integer-literals.a24
42
7
-5
1
2147483647
1234567890
-2147483648
```

**[LEX-016]**  There are three bases — decimal, hexadecimal `0x` and binary
`0b` — and a digit separator `_`. A separator **separates two digits** and
carries no other meaning: it may not lead, trail, or stand beside anything but a
digit.

| | |
| --- | --- |
| `1_000_000` | ✓ |
| `0xFF`, `0b1010` | ✓ |
| `1_0_0` | ✓ — silly, and not worth a rule to forbid |
| `_100` | an **identifier** [SRC-005], and cannot also be a literal |
| `100_` | refused: nothing to the right to separate |
| `1_.5`, `1._5`, `1e_5` | refused: the neighbor is not a digit |
| `0x_FF` | refused: the prefix is not a digit either |

**There is no octal.** It is a PDP-11 artefact, and `0755` silently meaning
493 is a classic defect; C# omits it for the same reason. Three bases where two
are used is a name the reader must know for nothing.

**A comma separator is impossible rather than merely awkward.**
`F (1,000,000)` is already a call with three arguments and `[1,000,000]` a list
of three elements — both valid, with a different meaning. No lookahead resolves
it, because both readings are complete. `_` is the only separator available to a
language with comma-separated arguments and collection literals.

**`0x` and `0b` rather than Turbo Pascal's `$FF`.** `$` is unclaimed, and
`$FF` would sit consistently beside `#10`, which the language already has for a
code point. But Turbo Pascal has no binary form at all, so `$FF` beside `0b1010`
would mix two traditions in one sentence. The choice is for coherence with the
binary form, not for modernity.

**A separator does not survive into the value**, so `1_000` and `1000` are
the same literal and print alike.

##### conformance/0006-integer-bases-and-separators.a24

```algol24
WriteLn (0xFF);
WriteLn (0b1010);
WriteLn (1_000_000);

// The prefix and the hexadecimal digits fold [SRC-011], as every other name
// in the language does.
WriteLn (0xff = 0XFF);
WriteLn (0B1010 = 0b1010);

// A separator may stand between any two digits, in any base.
WriteLn (0xFF_FF);
WriteLn (0b1010_1010);
WriteLn (1_0_0);

WriteLn (1_000 = 1000);
WriteLn (0x10 = 16);
WriteLn (0b1010 is Integer);

// '0x' is a prefix only when a digit of that base follows it.  A variable
// named 'x' after a zero is still two things.
var x := 5;
WriteLn (0 + x);
```

```console
$ algc conformance/0006-integer-bases-and-separators.a24
255
10
1000000
true
true
65535
170
100
true
true
true
5
```

##### refusals/0151-a-separator-must-separate-digits.a24

```algol24
WriteLn (100_);
```

```console
$ algc refusals/0151-a-separator-must-separate-digits.a24
[ERROR] refusals/0151-a-separator-must-separate-digits.a24: Expect ')' after arguments.
[ERROR] 1 | WriteLn (100_);
[ERROR]   |          ^^^
Uncaught: Expect ')' after arguments.
exit: 70
```

**[LEX-017]**  Leading zeros are permitted and carry no meaning. `007` is the
integer 7, not an octal.

    conformance  0013-integer-literals.a24

**[LEX-018]**  An Integer is **unbounded**. Arithmetic never overflows: a result
too large for the machine's width grows to hold it.

**This is the whole of the type.** "An `Integer` is an integer" is a sentence
a reader needs nothing else to understand, where "an `Integer` is a signed
32-bit value, and an operation whose result falls outside that range raises"
asks them to carry a boundary. Removing the boundary removes a category of
error rather than diagnosing it.

**Cheaper than it sounds, and the reason is worth stating.** The wide path
begins past 2⁶³ and almost nothing reaches it — `algc` cannot, since its own
scanner accumulates digits through this very arithmetic. What an ordinary
program pays is one predicted branch per operation, which is exactly what the
range check it replaced already cost.

**It used to wrap silently**, so `2147483647 + 1` was `-2147483648`; then it
raised [was LEX-018 as first written]; now it grows. Each step removed a way for
a program to be surprised, and the last one removes the surprise itself.

**One implementation, not two.** The interpreter's `+` *is* the runtime's —
`Exit Left + Right` in `VisitBinary` compiles to `alg_add` — so the two cannot
disagree, and this landed in `bootstrap/algol.c` alone.

**Signed overflow in C is undefined behavior, not a wrap**, which is a
different problem and was already avoided: the arithmetic goes through
`__builtin_*_overflow`. What changed is only what happens on the overflow they
report — the same branch that raised now promotes.

**The switch that turned the check off is gone.**
`-DALG_NO_OVERFLOW_CHECK` skipped a range check and left the defined wrap that
preceded it: a build that did not conform but did compute something. The same
branch now decides whether to promote, so skipping it would not be a faster
conforming build — it would be wrong answers. A check that may be turned off and
a promotion that may not are one line of C and a different bargain.

**Crossing into a machine width is a separate question**, and one place
answers it. A subscript, a `Buffer` offset, a code point and an exit status all
need a number C can hold, so each asks for one and gets a diagnostic naming the
value rather than a truncation.

##### conformance/0041-integers-grow.a24

```algol24
WriteLn (2147483647 + 1);
WriteLn (9223372036854775807 + 1);
WriteLn (9223372036854775807 * 9223372036854775807);

// It DEMOTES.  A result that fits is an ordinary Integer again, so one value
// never has two representations and '=' , hashing and Map keys agree.
var Huge := 9223372036854775807 * 9223372036854775807;

WriteLn (Huge div 9223372036854775807 = 9223372036854775807);
WriteLn ((9223372036854775807 + 1) - 1 = 9223372036854775807);
WriteLn (Huge div Huge);
WriteLn (Huge div Huge is Integer);

// Factorials are the ordinary reason to want this.
function Fact (N);
begin
    var R := 1;
    for var I := 1; I <= N; I := I + 1 do R := R * I;
    Exit R;
end

WriteLn (Fact (25));
WriteLn (Fact (30) div Fact (29));

// There is still no negative literal [LEX-019], so a large negative value is
// the unary operator applied to a large positive one -- which now works.
WriteLn (-9223372036854775808);
WriteLn (0 - Huge < 0);

// 'div' truncates toward zero, both signs [EXP-018], and 'mod' takes the sign
// of the dividend [EXP-021].  '/' is real division and would lose the exactness
// this case is about.
WriteLn (Huge div 1000000000000000000000);
WriteLn ((0 - Huge) div 1000000000000000000000);
WriteLn (Huge mod 1000000000000000000000);
WriteLn ((0 - Huge) mod 1000000000000000000000);

// It is an Integer, by every question the language can ask.
WriteLn (Huge is Integer);
WriteLn (Val (Str (Huge)) = Huge);
```

```console
$ algc conformance/0041-integers-grow.a24
2147483648
9223372036854775808
85070591730234615847396907784232501249
true
true
1
true
15511210043330985984000000
30
-9223372036854775808
true
85070591730234615
-85070591730234615
847396907784232501249
-847396907784232501249
true
true
```

##### conformance/0136-integer-range.a24

```algol24
WriteLn (2147483646 + 1);
WriteLn (-2147483647 - 1);
WriteLn (46340 * 46340);
WriteLn (2147483647 div 1);
WriteLn (-(-2147483647));

// This was once the ONLY way to write the most negative 32-bit Integer,
// because a literal could not exceed 2147483647 and there is no negative
// literal [LEX-019].  It is now an ordinary subtraction of two ordinary
// numbers, and '-2147483648' is writable directly.
WriteLn (-2147483647 - 1);
WriteLn (-2147483648);

// A Double is NOT unbounded, and that asymmetry is deliberate: it follows
// IEEE 754, so 1 / 0 is Infinity [EXP-006] rather than an error, and a mixed
// expression is Double arithmetic.  'div' by zero is the fault [EXP-018].
WriteLn (1.0 / 0 > 0);
WriteLn (2147483647 + 1.0);
```

```console
$ algc conformance/0136-integer-range.a24
2147483647
-2147483648
2147395600
2147483647
2147483647
-2147483648
-2147483648
true
2.147483648E9
```

**[LEX-019]**  There is no negative literal. A leading `-` is the unary
operator applied to a non-negative literal, which is why `2-1` is a
subtraction rather than two adjacent expressions.

    conformance  0013-integer-literals.a24

### 4.7 Double literals

**[LEX-020]**  A double literal requires at least one digit on **both** sides
of the point, or an exponent [LEX-022] in place of the point.

```
double_lit = decimal_lit "." decimal_lit [ exponent ] | decimal_lit exponent .
```

    unit         Scan Number Decimal

##### conformance/0014-double-literals.a24

```algol24
// A double literal needs at least one digit on BOTH sides of the point.
WriteLn (1.5);
WriteLn (1.0);
WriteLn (0.25);
```

```console
$ algc conformance/0014-double-literals.a24
1.5
1.0
0.25
```

**[LEX-021]**  `1.` is therefore not a double. It is the integer `1` followed
by the `.` operator, and a program containing it fails with `Expect property
name after '.'.` Likewise `.5` is not a literal at all.

    unit         Scan Integer Then Dot

##### refusals/0005-trailing-dot-is-not-a-double.a24

```algol24
WriteLn (1.);
```

```console
$ algc refusals/0005-trailing-dot-is-not-a-double.a24
[ERROR] refusals/0005-trailing-dot-is-not-a-double.a24: Expect property name after '.'.
[ERROR] 1 | WriteLn (1.);
[ERROR]   |           ^
Uncaught: Expect property name after '.'.
exit: 70
```

**[LEX-022]**  A literal may carry an exponent, and one that does is a Double
whether or not it has a point.

```
exponent = ( "e" | "E" ) [ "+" | "-" ] decimal_digit { [ "_" ] decimal_digit } .
```

`1e5` is `100000.0`, `1.5e-3` is `0.0015`, and `1E300` is a Double.

**The exponent decides the type**, which is why `1e5` is a Double rather than
an Integer of the same value. A form written to say "this is a magnitude" should
not answer with the type that cannot express most magnitudes.

**This closed a place where the language printed a form it could not read.**
`Str` renders a large Double in exponent notation — `1.0E300` — and that text
was not a literal. Nothing was unreachable, because `Val` parsed the exponent
form and `Val(Str(X))` round-tripped; but a value could not be written into a
program the way the program wrote it out.

**The sign belongs to the exponent, not to the literal.** [LEX-019] still
holds: there is no negative literal, and `-1e5` is the unary operator applied to
one. The `-` inside `1e-5` is part of the exponent and is not that operator.

##### conformance/0007-exponent-notation.a24

```algol24
WriteLn (1e5);
WriteLn (1e5 is Double);
WriteLn (1.5e-3);
WriteLn (2e+3);

// Either case, as every other name in the language folds [SRC-011].
WriteLn (1E5 = 1e5);

// The round trip through the source, which is the point of the rule.
var Big := 1.0E300;
WriteLn (Str (Big));
WriteLn (Val (Str (Big)) = Big);

// The sign belongs to the EXPONENT.  [LEX-019] still holds -- there is no
// negative literal -- so the '-' in front is the unary operator and the one
// inside is not.
WriteLn (-1e2);
WriteLn (1e-2);

// 'e' followed by anything but an exponent is still an identifier, so this
// is a number and a name, not a malformed literal.
var eight := 8;
WriteLn (1 + eight);
```

```console
$ algc conformance/0007-exponent-notation.a24
100000.0
true
0.0015
2000.0
true
1.0E300
true
-100.0
0.01
9
```

### 4.8 Character literals

**[LEX-023]**  A quoted literal denoting exactly one character is a Char rather
than a String. `'a'`, `'é'` and `''''` are all Chars; `''` is the empty String
and `'ab'` a String of two.

**The measurement is on the VALUE, not on the source span.** A doubled quote
`''''` is two characters of source and one character of value, and it is the
value that decides — because the doubling is *notation for a character*, and
notation must not change a type.

**This was the other way round, and was wrong.** Measuring the span made the
same character carry two types depending on how it was spelled:

```
''''  is Char  →  false            #39  is Char  →  true
''''  =  #39   →  false            a character not equal to itself
Ord ('''')     →  Ord failed: ''' has no ordinal.
```

**This was wrong twice over.** The implementation measured the span, and
measured it in *bytes* — so `''''` was a String and `'é'` a String of length 2.
One line decided both, which is why they were corrected together.

    unit         Scan One Character Is A Char
    conformance  0128-text-is-characters.a24

**[LEX-024]**  A Char may also be written `#` followed by decimal digits, giving
the character with that code point: `#65` is `A`, `#10` is a line feed and
`#233` is `é`. A `#` not followed by a digit is an error reading `[line N]
Error: Invalid character: C`.

```
char_lit = "'" ( source_character_other_than_quote | "''" ) "'"
         | "#" decimal_digit { decimal_digit } .
```

`char_lit` and `string_lit` are not distinguished by the grammar — both open
with a quote — and are not meant to be. [LEX-023] decides between them by
counting the characters the literal denotes.

    unit         Scan Char By Code Point
    unit         Scan Char Without Digits

##### conformance/0015-char-literals.a24

```algol24
// LEX-024: '#' followed by decimal digits is the character with that code
// point.
WriteLn (#65);
WriteLn (#65 is Char);
Write   ('a');
Write   (#10);

// LEX-026: a Char and a one-character String are equal, because text
// compares as text.  Both sides of the first are Chars; Copy yields a String
// of length one, and the Char 'a' is that same character written another way.
WriteLn ('a' = 'a');
WriteLn (Copy ('abc', 0, 1) = 'a');
WriteLn (Copy ('abc', 0, 2) = 'a');
```

```console
$ algc conformance/0015-char-literals.a24
A
true
a
true
true
false
```

**[LEX-025]**  A Char is a Unicode code point: 0 … 10FFFF, excluding the
surrogate range D800 … DFFF, which encodes no character. A `#` literal outside
that range is refused when the program is read, with the shape every other
scan error has — `[line N] Error: …` — because that is where it is detected.

A Char is held as its **UTF-8 encoding** — a String of one character and
possibly several bytes — and `alg_char_value` is the single place that encodes
it, so the two processors agree by construction rather than by both being
restricted to what a byte can hold.

##### refusals/0038-char-out-of-range.a24

```algol24
WriteLn (#1114112);
```

```console
$ algc refusals/0038-char-out-of-range.a24
Uncaught: [line 1] Error: Char is limited to 0..10FFFF, excluding D800..DFFF: #1114112
exit: 70
```

**[LEX-026]**  A Char and a String are **equal when they hold the same text**.
`'a' = 'a'` is true because both sides are Chars; `Copy('abc', 0, 1) = 'a'` is
**also** true, because `Copy` yields a String of the one character the Char
holds. `Copy('abc', 0, 2) = 'a'` is false, because `'ab'` and `'a'` are
different text — which is the only reason an equality here ever fails.

**The TYPES stay distinct**, and this rule is about equality alone. A
one-character literal is still a Char [LEX-023], `'a' is String` is still
**false** [TYP-003], and a Char still widens to a String and never the reverse
[VAR-004]. **Nothing converts here**: neither operand becomes the other's
type, and what changed is that `=` stopped being the one operation that
declined to read the two as the same text — see [VAL-010] for the reversal and
why.

    conformance  0015-char-literals.a24

### 4.9 String literals

**[LEX-027]**  A string literal is enclosed in single quotes. A quote within it
is written twice.

```
string_lit = "'" { source_character_other_than_quote | "''" } "'" .
```

    unit         Scan String
    unit         Scan Doubled Quote

##### conformance/0016-string-literals.a24

```algol24
// LEX-027: single quotes, and a quote within is written twice.
WriteLn ('it''s');

// LEX-029: '' is the empty String -- zero characters, and there is no empty
// Char.
WriteLn (Length (''));
WriteLn ('' is String);

// LEX-028: no backslash escapes.  This is four characters and the one at
// index 1 is the backslash itself.
WriteLn (Length ('a\nb'));
WriteLn ('a\nb'[1]);

// LEX-030: a literal may span lines, and the line feed is part of the value.
WriteLn (Length ('one
two'));
```

```console
$ algc conformance/0016-string-literals.a24
it's
0
true
4
\
7
```

**[LEX-028]**  There are no backslash escapes. `'a\nb'` is four characters, and
its element at index 1 is the backslash itself. A line feed is written `#10` and
concatenated.

    conformance  0016-string-literals.a24

**[LEX-029]**  `''` is the empty String — zero characters, and there is no
empty Char. `''''` is the **Char** holding a quote: one character of value,
however many of source [LEX-023].

`''''` and `#39` are therefore the same value, and equal. They are two
spellings of one character.

The scanner measures the literal's **value**, not its source span, and that
one line decides two things: `'é'` is a Char rather than a String of two bytes,
and a doubled quote counts once.

**There is then no literal for a one-character String**, and that is not a
loss. `var S : String := 'c';` is already a type mismatch for every character
but the quote [LEX-023], so `''''` being writable was an accident of the
measurement rather than a way of writing anything. Once a Char widens to a
String at an assignment context [VAR-004], `var S : String := 'a';` is how one
is written, and it works for every character alike.

    unit         Scan Empty String
    unit         Scan An Escaped Quote Is A Char
    conformance  0016-string-literals.a24

##### conformance/0130-a-doubled-quote-is-a-char.a24

```algol24
WriteLn ('''' is Char);
WriteLn (#39 is Char);
WriteLn ('''' = #39);
WriteLn (Ord (''''));

// '' is the empty String, and there is no empty Char [LEX-029].
WriteLn ('' is String);
WriteLn (Length (''));
```

```console
$ algc conformance/0130-a-doubled-quote-is-a-char.a24
true
true
true
39
true
0
```

**[LEX-030]**  A string literal may span lines. The line feed is part of its
value and advances the line count, so `'one` ⏎ `two'` is seven characters.

    conformance  0016-string-literals.a24

**[LEX-031]**  A string that reaches the end of the file unclosed is an error
reading `[line N] Error: Unterminated string.`, where N is the line the string
**opened** on.

A quote closes the string before it. A file with several stray quotes
therefore reports the last *unpaired* one, which is the string that actually
runs to the end.

    unit         Scan Unterminated String

##### conformance/0110-unterminated-string-line.a24

```algol24
var A := 1;
var B := 2;

WriteLn ('oops);

var C := 3;
var D := 4;
var E := 5;
var F := 6;
```

```console
$ algc conformance/0110-unterminated-string-line.a24
Uncaught: [line 4] Error: Unterminated string.
exit: 70
```

**[LEX-032]**  `#0` is not a Char. A code point of 0 is refused exactly as an
out-of-range one is [LEX-025], when the program is read.

**Only the LITERAL is refused.** [LEX-025] puts a Char at 0 … 10FFFF and the
built-in `Char(0)` stays legal — which it must, because the scanner's own
end-of-input sentinel is `Char(0)`, and a scanner that cannot name its sentinel
cannot scan.

`Str(Char(0))` no longer truncates: a String carries its own length
[SRC-001], so `Length('a' + Str(Char(0)) + 'b')` is 3.

##### refusals/0037-nul-char-literal.a24

```algol24
WriteLn (#0 is Char);
```

```console
$ algc refusals/0037-nul-char-literal.a24
Uncaught: [line 1] Error: '#0' is not a Char.
exit: 70
```
    conformance  0131-a-string-holds-a-zero-character.a24

> Refusing `#0` is the smaller of the two available fixes and matches the range
> check that already exists. The larger one — giving a String an explicit length
> so it can hold a zero character — is the better language, and [SRC-001] already
> obliges a String to carry a character count distinct from its byte length, so
> the two changes meet. This rule is written so that adopting the larger fix
> later relaxes a restriction rather than reversing a guarantee.

---

## 5. Constants and variables

### 5.1 Variable declarations

**[VAR-001]**  A variable is introduced by `var`, with an optional declared type
and an optional initializer.

```
VarDecl = "var" identifier [ ":" Type ] [ ":=" Expression ] ";" .
Type    = identifier [ "of" identifier ] .
```

    unit         Parse Var Statement
    unit         Parse Var Expect Semicolon

##### conformance/0019-declaration-forms.a24

```algol24
// VAR-001: a type and an initializer are each optional.
var A;
var B := 1;
var C : Integer;
var D : Integer := 2;

WriteLn (A);
WriteLn (B);
WriteLn (C);
WriteLn (D);

// VAR-008: a collection may carry an element type.
var L : List of Integer := [1, 2, 3];
WriteLn (L.Length);

// Only the List form is exercised here.  VAR-008 admits 'Map of', 'Set of'
// and 'Array of' on the same terms.
```

```console
$ algc conformance/0019-declaration-forms.a24
nil
1
nil
2
3
```

**[VAR-002]**  A variable declared without an initializer holds `nil`, whatever
its declared type. **There is no zero value**: an uninitialized `Integer` is
`nil`, not `0`.

##### conformance/0022-no-zero-value.a24

```algol24
// VAR-002: a variable declared without an initializer holds nil, whatever its
// declared type.  There is no zero value -- an uninitialized Integer is nil,
// not 0.
var N : Integer;
var S : String;
var B : Boolean;

WriteLn (N);
WriteLn (S);
WriteLn (B);
WriteLn (N = nil);

// VAR-005: nil satisfies every declared type, which is what makes the above
// consistent rather than a special case.
var Explicit : Integer := nil;
WriteLn (Explicit = nil);
```

```console
$ algc conformance/0022-no-zero-value.a24
nil
nil
nil
true
true
```

**[VAR-003]**  A declared type constrains the initializer and every later
assignment. A violation is the error `Type mismatch!`

##### refusals/0008-declared-type-constrains.a24

```algol24
WriteLn ('this line never runs');

var X : Integer := 1;
X := 'text';
```

```console
$ algc refusals/0008-declared-type-constrains.a24
[ERROR] refusals/0008-declared-type-constrains.a24: Expected Integer, found String.
[ERROR] 4 | X := 'text';
[ERROR]   | ^
Uncaught: Expected Integer, found String.
exit: 70
```

**[VAR-004]**  A value **widens** to reach a written type, and is converted at
the point it arrives. There are two widening pairs:

| From | To | Example |
| --- | --- | --- |
| Integer | Double | `var X : Double := 1;` gives `X` the Double `1.0` |
| Char | String | `var S : String := 'a';` gives `S` a String of length 1 |

The variable holds the wider type afterwards. A declaration never misdescribes
what it holds.

A plain assignment and a field reached this **last**, and `D := 1` used to
leave `D` holding an Integer — a declaration describing something the variable
did not hold.

##### conformance/0025-operators-widen.a24

```algol24
// Integer widens to Double.
WriteLn (1 + 1.5);

// Char widens to String, in either position.
WriteLn ('a' + 'bc');
WriteLn ('ab' + 'c');

// And two Chars concatenate to a String of two characters rather than staying
// Chars or summing their code points.
WriteLn ('a' + 'b');
WriteLn (Length ('a' + 'b'));
WriteLn (('a' + 'b') is String);
```

```console
$ algc conformance/0025-operators-widen.a24
2.5
abc
abc
ab
2
true
```

##### conformance/0140-widening-at-every-context.a24

```algol24
// A declaration and a const.
var A : Double := 1;
const C : Double := 2;
WriteLn (A);
WriteLn (C);

// A plain assignment, which is the context widening reached last.
var B : Double := 0.0;
B := 1;
WriteLn (B);

// A parameter and a declared return type.
function F (X : Double) : Double; begin Exit X; end
WriteLn (F (1));

// A field, through a constructor and through an initializer.
class K;
var Field : Double;
var Seeded : Double := 3;
begin
    constructor Init (); begin this.Field := 1; end
end

var Instance := K ();
WriteLn (Instance.Field);
WriteLn (Instance.Seeded);

// And from outside the class.
Instance.Field := 4;
WriteLn (Instance.Field);

// Char widens to String at the same six contexts.
var S : String := 'a';
S := 'b';
WriteLn (S + '!');
```

```console
$ algc conformance/0140-widening-at-every-context.a24
1.0
2.0
1.0
1.0
1.0
3.0
4.0
b!
```

**[VAR-017]**  Widening applies wherever a value meets a written type — the six
**assignment contexts**, and nowhere else:

```
var X : T := E ;          const X : T := E ;
X := E ;                  Obj.Field := E ;
Exit E ;   (against a declared return type)
F (E) ;    (against a declared parameter type)
```

**The interpreter does not know a variable's declared type at run time**, and
this is how the last two contexts are reached anyway. `Env` stores values, not
types, so a plain `X := 1` has nothing to consult — a declaration knows its own
type, and a parameter and a return type are on the function. The **TypeChecker
writes the declared type onto the assignment node**, having already computed it
to check the assignment, and the interpreter widens with it. A field is the same
arrangement on `SetExpr`.

A field written through `this` needs the receiver's type, and `this` is
**deliberately untyped** so that a class's own code escapes the private-member
check. The class name is taken for the widening lookup alone, after visibility
has had its untyped receiver — typing `this` outright breaks that rule, which
the checker's own tests catch.

**Comparison is not among them and does not widen.** A widening converts
*toward a target type*, and an `=` supplies none — it would have to invent one,
and "convert when the sides differ" is the rule that makes `=` unpredictable.

That `'a'` equals `Copy('abc', 0, 1)` is **not** a counter-example
[VAL-010]: text compares as text, which is a rule about the comparison rather
than a conversion of either side. Neither operand becomes the other's type,
`'a' is String` stays false [TYP-003], and an Integer and a String are still
unequal however they render [VAL-009].

    conformance  0140-widening-at-every-context.a24

**[VAR-018]**  Narrowing is refused in every one of those contexts.
`var X : Integer := 1.5;` is a mismatch: the value does not fit, and choosing
how to lose the fraction is not a decision a declaration should make silently.
`var C : Char := 'ab';` is refused for the same reason.

##### refusals/0014-no-implicit-narrowing.a24

```algol24
var X : Integer := 1.5;
```

```console
$ algc refusals/0014-no-implicit-narrowing.a24
[ERROR] refusals/0014-no-implicit-narrowing.a24: Expected Integer, found Double.
[ERROR] 1 | var X : Integer := 1.5;
[ERROR]   |     ^
Uncaught: Expected Integer, found Double.
exit: 70
```

**[VAR-019]**  A top-level variable may be written `carrier var X`, and then
**each carrier holds its own copy** of it. `carrier` is a context-sensitive
identifier recognized by the `var` that follows it [LEX-011], so `var carrier :=
8;` declares a variable of that name and both spellings may appear in one file.
It applies to a variable alone — not to a `const`, which never changes, and not
to any other declaration — and only at the top level: one inside a subprogram's
body is refused.

The copy belongs to the **carrier** and **not to a thread**, which is the whole
of what a program must know before reaching for it. Nothing a thread owns
belongs in one: a virtual thread moved to another carrier reads a different
copy, and the copy it left behind is the one the next thread on that carrier
finds. It exists for state belonging to an execution ENGINE — the bytecode
machine keeps its registers in them — rather than for anything belonging to the
work the engine runs.

A processor that cannot run two carriers treats it as an ordinary global, which
is why the same program answers alike under all three.

**An initializer runs on one carrier.** `carrier var Depth := 0;` sets the copy
belonging to whichever carrier evaluated the declaration — the one that loaded
the unit — and **every other carrier's copy is nil** until something assigns it.
That follows from the copies being separate, and it is the first thing to check
where a carrier answers nothing: a `carrier var Live := True;` read from another
carrier is nil, which is falsey, so a loop guarded by it runs no iterations and
reports success. A program that gives a carrier work of its own therefore gives
it the state to do it with, on that carrier, before the work begins.

##### conformance/0267-a-carrier-var-is-a-variable-like-any-other.a24

```algol24
// VAR-019: the copy belongs to the carrier, and everything else about the
// variable is unchanged -- it initializes, it assigns, it holds any type.  And
// 'carrier' stays an ordinary identifier, so a variable may be called that in
// the same file that declares a per-carrier one.
carrier var Mine  := ['a', 'b'];
carrier var Depth := 0;

var carrier := 8;

Depth := Depth + 1;

WriteLn (Mine, ' ', Depth, ' ', carrier);
```

```console
$ algc conformance/0267-a-carrier-var-is-a-variable-like-any-other.a24
[a, b] 1 8
```

##### refusals/0205-carrier-is-top-level-only.a24

```algol24
// VAR-019: a per-carrier variable is a statement about a module-level
// variable, so there is nothing for it to mean inside a body.
procedure P ();
begin
    carrier var X := 1;
end

P ();
```

```console
$ algc refusals/0205-carrier-is-top-level-only.a24
[ERROR] refusals/0205-carrier-is-top-level-only.a24: 'carrier' applies only to a top-level variable.
[ERROR] 5 |     carrier var X := 1;
[ERROR]   |     ^^^^^^^
Uncaught: 'carrier' applies only to a top-level variable.
exit: 70
```

**[VAR-005]**  `nil` satisfies every declared type, so `var X : Integer := nil;`
is accepted.

    conformance  0022-no-zero-value.a24

**[VAR-006]**  `Any` is the declared type meaning *not known*. A variable
declared `Any` accepts every value.

It does **not** flow the other way. A value whose type is `Any`, or whose type
could not be determined at all, does not satisfy a written type: neither
`var I : Integer := A;` nor a later `I := A;` is accepted where `A` is `Any`.
The conversion must be written, and `as` [VAL-007] is how to write it.

**A type is not a suggestion once it is written.** Where a program declares a
type, every value reaching that variable either has the type already or is
converted by an expression that says so and checks it. This is what lets a
declared type be relied upon — by a reader, and by the C back end, which can
only generate a machine representation for a variable whose type it may trust.

Writing no type remains entirely permissive. `var A := M.Get (1);` is
ordinary and unremarkable; the rule bites only where a type was written down.

**An assignment is now as strict as a declaration**, and getting there was an
inference problem rather than a rule problem. The asymmetry existed because
refusing an untyped value at an assignment refused *correct code*, and the wrong
trade would have been to punish a program for the checker's blind spot.

Three blind spots had to close first, and each was found by tightening the check
and seeing what the compiler's own sources tripped on:

| Blind spot | Fix |
| --- | --- |
| a variable declared without a type did not carry its deduced type into an expression | `Reduce` consults `Inferred`, which became **scoped** for the purpose |
| a bare name inside a method that is a **field** — an implicit `this.Field` — had no type, since a field is registered under `Class::Field` | look it up as a field, walking the inheritance chain, after the scoped lookup so a local still shadows |
| a `Buffer` held in a variable declared `Any` gave `.Text` no type | declare the variable `Buffer`; the emitter's own four buffers were `Any` |

⚠️ **THE SECOND OF THOSE CAME OUT IN THE WRONG ORDER, and "so a local still
shadows" is the half that was missing.** A deduced type is recorded where the
declaration is *checked* and a field under `Class::Field`, so the two live in
different tables — and the field's was asked first. A local declared without a
type inside a method, named after one of the class's own fields, was therefore
typed as the FIELD: assigning to it and reading its members took the local, as
every processor resolves it, while the one place that compares types refused the
program. `var Made := Thing (); … Exit Made;` in a class with a `Made : String`
is `Expected Thing, found String.` about a program that is correct. A parameter
of the name is the same question. `conformance/0247`.

⚠️ **AND A DEDUCED TYPE MUST CROSS A `uses`, which it did not.** A written type
is recorded by a pass that walks every unit; a deduced one is recorded while the
unit is checked, inside the scope opened for it, and went out of scope with it.
So `const Pi := 3.141592653589793;` in an imported unit made every expression it
appeared in untyped, and `var Lat : Double := Degrees * Pi / 180.0;` was refused
three files from the declaration — while the identical expression assigned to an
inferred local was accepted, which is why a program can carry this for a long
time without meeting it. It is handed over **per unit**, filtered by what the
unit keeps `private` [MOD-007] and recorded so that a re-import hands over what
the first import did; adopting it into the importing file's own scope is what
keeps it non-transitive [MOD-009]. `conformance/0246`.

⚠️ **AND IT MUST BE VISIBLE ABOVE ITS OWN DECLARATION, which is the fourth of
the family and was open until v0.7.2.** [DCL-007] resolves a free name in a
body when the body **runs** rather than where it is written, so a subprogram
may read a module-level `var` or `const` declared below it. A written type was
already visible there, the pass that records those walking every declaration
first; a deduced one was recorded where its declaration is *checked*, so a body
above it reduced the name to no type at all and this rule then refused the
assignment as *found an untyped expression*. It reached this compiler's own
sources: `ObjFunction.a24` declares `EXACT` below the `Select` that reads it,
so writing the natural `for var Pass : Integer := EXACT;` made `algc` refuse
the file it was built from, and the absence of a type was the only reason it
compiled.

The fix is a pass of its own, after the one that records written types and
before any body is checked — **after**, because an initializer may name a class
and a class is hoisted, so `var X := Thing ();` above `class Thing` has to find
the class's type already recorded. A declaration whose initializer names a
later **var** is not helped and needs no help: a module-level initializer runs
where it is written, so `const A := B;` above `const B := 7;` is
`Undefined variable 'B'` at run time whatever the checker makes of it.
`conformance/0266`.

##### conformance/0266-a-deduced-type-above-its-declaration.a24

```algol24
// [DCL-007]: a free name in a body is resolved when the body RUNS, so Report
// may read a constant declared below it -- and [VAR-006] needs that name's
// type to be known there.  A WRITTEN type always was; a DEDUCED one was not,
// so this program was refused as 'found an untyped expression'.
procedure Report ();
var
    Bound : Integer;

begin
    Bound := LIMIT;

    WriteLn ('bound ' + Str (Bound));
end

// Deduced, not written, and below the body that reads it.
const LIMIT := 7;

// A class is hoisted, so a declaration may be deduced from one below it too.
var Made := Thing ();

class Thing;
var
    N : Integer;

begin
    constructor Init ();
    begin
        this.N := 3;
    end
end

Report ();

WriteLn ('made ' + Str (Made.N));
```

```console
$ algc conformance/0266-a-deduced-type-above-its-declaration.a24
bound 7
made 3
```

##### conformance/0246-a-deduced-type-crosses-a-uses.a24

```algol24
// VAR-003: a type DEDUCED from an initializer crosses a 'uses'.  Deep declares
// `const Reach := 99;` with no written type, so an expression it appears in is
// an Integer expression -- and a written type may be fed from one.
//
// Mid is imported FIRST and itself imports Deep, so the 'uses' below is a
// RE-IMPORT -- an empty module node, the Parser having loaded the file once.
// The deduced types have to be handed over there too, or this file sees the
// name and not its type.
uses 'modules/Mid';
uses 'modules/Deep';

var Doubled : Integer := Reach * 2;
WriteLn (Doubled);

// In a class's field, which is an assignment context like any other [VAL-001].
class Holder;
public:
var Held : Integer := 0;
begin
    constructor Init (); begin end

    procedure Take (N : Integer);
    begin
        Held := N + Reach;
    end
end

var H := Holder ();
H.Take (1);
WriteLn (H.Held);

// The unit's own subprogram still answers, which is what says the import is
// the ordinary one and nothing here changed what a name means.
WriteLn (Reaches ());
WriteLn (MidReachesDeep ());
```

```console
$ algc conformance/0246-a-deduced-type-crosses-a-uses.a24
198
100
99
from Deep
```

##### conformance/0247-a-local-is-not-typed-as-a-field.a24

```algol24
// VAR-003: a local declared WITHOUT a type carries its deduced type, and it is
// a LOCAL -- so a field of the class named the same does not type it.  The
// field was consulted first, and only the one place that compares types showed
// it: assigning to the local and using it took the local, while handing it back
// was refused as `Expected Thing, found String.`

class Thing;
public:
var Size : Integer := 0;
begin
    constructor Init (); begin end
end

class Holder;
public:
var Made : String := 'the field';
begin
    constructor Init (); begin end

    function Make () : Thing;
    begin
        var Made := Thing ();
        Made.Size := 7;

        Exit Made;
    end

    // A PARAMETER of the name is the same question, and so is the field itself
    // where nothing shadows it.
    function Named (Made : Thing) : Integer;
    begin
        Exit Made.Size;
    end

    function Field () : String;
    begin
        Exit Made;
    end
end

var H := Holder ();
WriteLn (H.Make ().Size);
WriteLn (H.Named (H.Make ()));
WriteLn (H.Field ());
```

```console
$ algc conformance/0247-a-local-is-not-typed-as-a-field.a24
7
7
the field
```

**What was left could genuinely not be typed**, and each site was given the `as`
this rule prescribes — a member of an untyped parameter, a subscript of one.
That is the rule working as intended rather than a concession to it: the
conversion is written where the checker cannot see the type. How many such sites
there are is not written down, because it changes whenever the sources do and
nothing here would notice.

**Scoping `Inferred` was not optional.** While one helper read it a stale
entry could only lose checking; once an ordinary variable's type comes from it, a
leftover `String` from another function's `C` makes a correct program fail to
check — the one kind of wrong answer that is not harmless. `Generics` was made
scoped for exactly this reason and the pattern was copied.

##### conformance/0020-any-accepts-every-value.a24

```algol24
// A variable declared Any accepts every value, and accepts a different kind of
// value later.
var X : Any := 1;
WriteLn (X);

X := 'text';
WriteLn (X);

X := [1, 2];
WriteLn (X.Length);

// Writing no type at all is permissive in the same way.  The rule in VAR-006
// bites only where a type WAS written down.
var Y := 1;
Y := 'text';
WriteLn (Y);

// The other direction -- Any into a written type -- is refused by [VAR-006],
// at a declaration and at an assignment alike.
```

```console
$ algc conformance/0020-any-accepts-every-value.a24
1
text
2
text
```

##### conformance/0141-inference-carries-a-type.a24

```algol24
// A variable declared WITHOUT a type carries its deduced type into later
// expressions, rather than reducing to no type at all.
var Text := 'abcdef';
var C := Copy (Text, 1, 1);
var Result : String := '';
Result := Result + C;
WriteLn (Result);

// A bare name inside a method may be a FIELD -- an implicit 'this.Field' --
// and a field's type is registered under 'Class::Field'.  Looking for it bare
// found nothing, which was the checker's largest blind spot.
class Reader;
var Source : String;
var At : Integer;
begin
    constructor Init (S : String); begin this.Source := S; this.At := 0; end

    function Next () : Char;
    var
        Ch : Char;
    begin
        Ch := Source[At];
        At := At + 1;
        Exit Ch;
    end
end

var R := Reader ('hi');
WriteLn (R.Next ());
WriteLn (R.Next ());

// A field declared on a PARENT is reached bare from a subclass's methods.
class Base;
var Tag : String := 'from the parent';
begin
    constructor Init (); begin end
end

class Derived (Base);
begin
    constructor Init (); begin end
    function Read () : String;
    var
        T : String;
    begin
        T := Tag;
        Exit T;
    end
end

WriteLn (Derived ().Read ());

// Writing no type stays permissive: an untyped variable accepts anything.
var Anything := Untyped ();
Anything := 5;
WriteLn (Anything);

function Untyped (); begin Exit 'x'; end
```

```console
$ algc conformance/0141-inference-carries-a-type.a24
b
h
i
from the parent
5
```

##### refusals/0048-assignment-escapes-the-type.a24

```algol24
function Untyped (); begin Exit 'xy'; end

var S : String;
S := Untyped ();
```

```console
$ algc refusals/0048-assignment-escapes-the-type.a24
[ERROR] refusals/0048-assignment-escapes-the-type.a24: Expected String, found an untyped expression.
[ERROR] 4 | S := Untyped ();
[ERROR]   | ^
Uncaught: Expected String, found an untyped expression.
exit: 70
```

**[VAR-007]**  A name may not be declared twice in one scope. The second is
refused with `'X' is already defined.`

**Two subprograms of one name are not a duplicate** where their signatures
differ: they are overloads [FUN-013], selected between at the call. Two with the
*same* signature are a duplicate like any other name.

⚠️ **"IN ONE SCOPE" MEANS EVERY SCOPE, AND A LOCAL ONE ANSWERED DIFFERENT WORDS
FOR YEARS.** A duplicate at the top level gave the wording above; a duplicate in
a block, a subprogram body or a parameter list gave
`Already a variable with this name in this scope.`, naming neither the
identifier nor either declaration — so one fault read two ways, and the half
that named nothing was the one **inside a body**, where a reader has least
context. DEF-39, and `refusals/0009` is why it lasted: the rule's own case is a
duplicate at the top level, so nothing measured the path that broke it.
`refusals/0204` is the other scope.

**A class's fields are one scope too**, and so are its methods, wherever the
class is declared. Until v0.9.0 a field declared twice was one field, the second
declaration's type and initializer taking the first's place, so a program
failed far from the cause (`prism`'s P-57); and two methods of one signature
were refused only in a class declared at the top level. Neither of the class's
other names is a duplicate: a subclass may declare a field its parent has
[CLS-005], and a field may share a name with a method [CLS-007].

    unit         Resolve Duplicate Variable

##### refusals/0009-no-redeclaration.a24

```algol24
var X := 1;
var X := 2;
```

```console
$ algc refusals/0009-no-redeclaration.a24
[ERROR] refusals/0009-no-redeclaration.a24: 'X' is already defined.
[ERROR] 2 | var X := 2;
[ERROR]   |     ^
Uncaught: 'X' is already defined.
exit: 70
```

##### refusals/0204-a-local-duplicate.a24

```algol24
// VAR-007: a name may not be declared twice in ONE SCOPE, and a local scope is
// one of those -- which is the half refusals/0009 does not reach, that case
// being a duplicate at the top level.  The two took different paths and gave
// different messages until DEF-39.
procedure Holds ();
begin
    var Twin := 1;
    var Twin := 2;

    WriteLn (Twin);
end

Holds ();
```

```console
$ algc refusals/0204-a-local-duplicate.a24
[ERROR] refusals/0204-a-local-duplicate.a24: 'Twin' is already defined.
[ERROR] 8 |     var Twin := 2;
[ERROR]   |         ^^^^
Uncaught: 'Twin' is already defined.
exit: 70
```

##### refusals/0209-a-field-declared-twice.a24

```algol24
// VAR-007: a class's fields are one scope, so the second declaration of a
// name is refused.  It used to make one field of the two, the second's type
// taking the first's place, and the program failed far from the cause --
// prism's P-57.  A subclass may still declare a field its parent has
// [CLS-005], and a field may still share a name with a method [CLS-007].
class Pose;
var Blended : Boolean;
var Name    : String;
var Blended : List;
begin
end

WriteLn (Pose ().Blended);
```

```console
$ algc refusals/0209-a-field-declared-twice.a24
[ERROR] refusals/0209-a-field-declared-twice.a24: 'Blended' is already defined.
[ERROR] 9 | var Blended : List;
[ERROR]   |     ^^^^^^^
Uncaught: 'Blended' is already defined.
exit: 70
```

##### refusals/0210-a-method-twice-in-a-class-in-a-body.a24

```algol24
// FUN-013, VAR-007: two methods of one name and signature are refused in a
// class declared inside a body as at the top level.  Until v0.9.0 only a
// top-level class was checked, so this one answered the first and never
// mentioned the second.
procedure Make ();
begin
    class Inner;
    begin
        function Twice (); begin Exit 1; end
        function Twice (); begin Exit 2; end
    end

    WriteLn (Inner ().Twice ());
end

Make ();
```

```console
$ algc refusals/0210-a-method-twice-in-a-class-in-a-body.a24
[ERROR] refusals/0210-a-method-twice-in-a-class-in-a-body.a24: 'Twice' is already defined.
[ERROR] 10 |         function Twice (); begin Exit 2; end
[ERROR]    |                  ^^^^^
Uncaught: 'Twice' is already defined.
exit: 70
```

**[VAR-008]**  A collection may carry an element type, written `of`:
`var L : List of Integer := [];`. Every collection type accepts one — `List`,
`Map`, `Set` and `Array`.

For a `Map` the element type is the **value** type, since that is what a
subscript and a `Get` yield [VAR-016]. A Map's keys are not constrained.

**Wherever a type may be written**, which is every context [TYP-002] names —
a variable, a constant, a field, a **parameter** and a **return type**. The last
two did not parse: `Items : List of Integer` was `Expect ')' after parameters.`
and a return type stopped at the collection's name. Annex A's grammar has
described both since it was written, and only the parser disagreed.

    conformance  0019-declaration-forms.a24

##### conformance/0121-element-type-on-every-collection.a24

```algol24
var L : List of Integer  := [1, 2];
var M : Map of String    := [1 : 'one'];
var S : Set of Integer   := Set ();
var A : Array of Integer := Array (2);

WriteLn (L.Length);
WriteLn (M.Length);
WriteLn (S.Length);
WriteLn (A.Length);

// For a Map the element type is the VALUE type, because that is what a
// subscript and a Get yield.  A Map's keys are not constrained.
var V : String := M[1];
WriteLn (V);

// And it still flows to a read on a List.
var First : Integer := L[0];
WriteLn (First);
```

```console
$ algc conformance/0121-element-type-on-every-collection.a24
2
1
0
2
one
1
```

##### conformance/0157-element-types-on-parameters.a24

```algol24
function Total (Items : List of Integer) : Integer;
begin
    var Sum := 0;

    for var I in Items do Sum := Sum + I;

    Exit Sum;
end

WriteLn (Total ([1, 2, 3]));

// A return type carries one too, and it flows to reads from the call.
function Names () : List of String;
begin
    Exit ['alpha', 'beta'];
end

WriteLn (Names ().Get (1));
WriteLn (Names ().Get (1).Length);

// Every collection type accepts one [VAR-008].  For a Map it is the VALUE
// type, since that is what Get yields.
function Look (M : Map of Integer) : Integer;
begin
    Exit M.Get ('k');
end

WriteLn (Look (['k' : 5]));

function Count (S : Set of String) : Integer;
begin
    Exit S.Length;
end

WriteLn (Count (Set (['a', 'b'])));

// It is a source of types for READS and no constraint on writes [VAR-016],
// exactly as it is on a var -- so a parameter's element type is what makes the
// loop variable below an Integer rather than nothing.
function Widths (Items : List of String) : Integer;
begin
    var Total := 0;

    for var S in Items do Total := Total + S.Length;

    Exit Total;
end

WriteLn (Widths (['ab', 'cde']));
```

```console
$ algc conformance/0157-element-types-on-parameters.a24
6
beta
4
5
2
5
```

**[VAR-016]**  An element type is a **source of types for reads and a
constraint on writes.** Given `var L : List of Integer`:

| Expression | |
| --- | --- |
| `L[0]` | Integer |
| `X` in `for var X in L` | Integer |
| `L.Add ('text')` | refused: `Expected Integer, found String.` |

**Every route in is covered**, and there are five: `Add`, `Push`, `Put`,
subscript assignment, and the collection **literal** at a declaration.

**A check covering some of them would be worse than none**, which is why the
list is exhaustive rather than convenient. A fence with a gate in it invites the
declared type to be trusted, and a type that is trusted in four places and not
the fifth is more dangerous than one trusted nowhere.

**`Put` constrains its SECOND argument.** A `Map of T` declares the type of
what is stored, which is what `M[K]` reads back; the key is not constrained.

**Checked where the receiver's type is known, and nowhere else** — the same
bargain [CLS-017] makes for a property and [DCL-015] for `private:`. The element
type is available only for a plain **name**: there is nowhere to have written
the element type of an arbitrary expression, so an insertion through one is
unchecked. It costs nothing at run time.

**A bare `List` is unconstrained**, as it always was. The element type does
the constraining, so declaring none declares no constraint — which is why this
rule is about the *annotation* rather than about collections.

**It checks and does not convert.** `D.Add (2)` into a `List of Double` is
accepted because an Integer widens to a Double [VAR-004], and the element
stored is the Integer `2`. Widening happens where a value reaches a *written
type*, and an element is not one.

##### conformance/0021-element-types-flow-to-reads.a24

```algol24
var L : List of Integer := [10, 20];

// A subscript has the element type, and a loop variable takes it too.  Both
// are visible here only as the absence of a complaint: were the element type
// not flowing, neither line would type-check against Integer.
var First : Integer := L[0];
WriteLn (First);

for var X in L do
begin
    var Doubled : Integer := X * 2;
    WriteLn (Doubled);
end

// Insertion IS checked: an element that does not fit the declared type is
// refused at every route in, and a read carries the element type back out.
// [VAR-016] states the whole rule.
L.Add (30);
WriteLn (L.Length);
WriteLn (L[2]);

// A BARE 'List' is still unconstrained.  The element type is what does the
// constraining, so declaring none declares no constraint -- which is why this
// rule reads as being about the annotation rather than about collections.
var Loose : List := [1];
Loose.Add ('anything');
WriteLn (Loose);
```

```console
$ algc conformance/0021-element-types-flow-to-reads.a24
10
20
40
3
30
[1, anything]
```

##### conformance/0173-element-types-on-insertion.a24

```algol24
var L : List  of Integer := [1, 2];
var M : Map   of Integer := [:];
var S : Stack of Integer := Stack ();

// Correct insertions, by every route.
L.Add (3);
L[0] := 9;
M.Put ('key', 7);
S.Push (4);

WriteLn (L);
WriteLn (M);
WriteLn (S.Length);

// It CHECKS and does not CONVERT.  An Integer widens to a Double [VAR-004]
// so the insertion is accepted, and what is stored is the Integer -- widening
// happens where a value reaches a written type, and an element is not one.
var D : List of Double := [1.0];
D.Add (2);
WriteLn (D);

// 'Put' constrains its SECOND argument.  A 'Map of T' declares the type of
// what is stored, which is what 'M[K]' reads back; the key is not constrained.
M.Put ('any key at all', 1);
WriteLn (M.Length);

// nil inhabits every type [VAR-005].
L.Add (Nil);
WriteLn (L);

// A bare 'List' is unconstrained: the element type does the constraining, so
// declaring none declares no constraint.
var Loose : List := [1];
Loose.Add ('anything');
WriteLn (Loose);

// So is a receiver with no declared type -- there is nowhere to have written an
// element type, which is the same limit reading one has.
var Inferred := [1];
Inferred.Add ('anything');
WriteLn (Inferred);
```

```console
$ algc conformance/0173-element-types-on-insertion.a24
[9, 2, 3]
[key:7]
1
[1.0, 2]
2
[9, 2, 3, nil]
[1, anything]
[1, anything]
```

##### refusals/0173-element-type-on-add.a24

```algol24
var L : List  of Integer := [1, 2];
var M : Map   of Integer := [:];
var S : Stack of Integer := Stack ();

WriteLn ('never reached');

L.Add ('text');
```

```console
$ algc refusals/0173-element-type-on-add.a24
[ERROR] refusals/0173-element-type-on-add.a24: Expected Integer, found String.
[ERROR] 7 | L.Add ('text');
[ERROR]   |   ^^^
Uncaught: Expected Integer, found String.
exit: 70
```

##### refusals/0174-element-type-on-subscript.a24

```algol24
var L : List  of Integer := [1, 2];
var M : Map   of Integer := [:];
var S : Stack of Integer := Stack ();

WriteLn ('never reached');

L[0] := 'text';
```

```console
$ algc refusals/0174-element-type-on-subscript.a24
[ERROR] refusals/0174-element-type-on-subscript.a24: Expected Integer, found String.
[ERROR] 7 | L[0] := 'text';
[ERROR]   |  ^
Uncaught: Expected Integer, found String.
exit: 70
```

##### refusals/0175-element-type-on-put.a24

```algol24
var L : List  of Integer := [1, 2];
var M : Map   of Integer := [:];
var S : Stack of Integer := Stack ();

WriteLn ('never reached');

M.Put ('k', 'text');
```

```console
$ algc refusals/0175-element-type-on-put.a24
[ERROR] refusals/0175-element-type-on-put.a24: Expected Integer, found String.
[ERROR] 7 | M.Put ('k', 'text');
[ERROR]   |   ^^^
Uncaught: Expected Integer, found String.
exit: 70
```

##### refusals/0176-element-type-on-push.a24

```algol24
var L : List  of Integer := [1, 2];
var M : Map   of Integer := [:];
var S : Stack of Integer := Stack ();

WriteLn ('never reached');

S.Push ('text');
```

```console
$ algc refusals/0176-element-type-on-push.a24
[ERROR] refusals/0176-element-type-on-push.a24: Expected Integer, found String.
[ERROR] 7 | S.Push ('text');
[ERROR]   |   ^^^^
Uncaught: Expected Integer, found String.
exit: 70
```

##### refusals/0177-element-type-on-literal.a24

```algol24
var L : List  of Integer := [1, 2];
var M : Map   of Integer := [:];
var S : Stack of Integer := Stack ();

WriteLn ('never reached');

var Bad : List of Integer := ['text'];
```

```console
$ algc refusals/0177-element-type-on-literal.a24
[ERROR] refusals/0177-element-type-on-literal.a24: Expected Integer, found String.
[ERROR] 7 | var Bad : List of Integer := ['text'];
[ERROR]   |     ^^^
Uncaught: Expected Integer, found String.
exit: 70
```

    conformance  0021-element-types-flow-to-reads.a24

### 5.2 Sections

**[VAR-009]**  In the header of a function, procedure, class or object, `var`
may open a **section**: a run of declarations, each ending in `;`, closed by the
next section marker or by `begin`.

```
VarSection = "var" { identifier { "," identifier } [ ":" Type ] [ ":=" Expression ] ";" } .
```

    unit         Parse A Function Local Var Section

##### conformance/0023-sections.a24

```algol24
function F ();
var
    A, B : Integer;          // VAR-010: several names share one declaration
    Tail : String := 'ok';   // 'ok', not 'o' -- a one-character literal is a
const                        //    Char and would not satisfy String [LEX-023]
    K := 10;                 // VAR-015: const opens a section on the same terms

begin
    A := 1;
    B := 2;

    Exit Str (A + B + K) + Tail;
end

WriteLn (F ());
```

```console
$ algc conformance/0023-sections.a24
13ok
```

**[VAR-010]**  Within a section several names may share one declaration:
`A, B : Integer;` declares both.

    unit         Parse A Comma Group Stays A Group
    unit         Parse A Single Name Is Not A Group
    conformance  0023-sections.a24

**[VAR-011]**  A section is a feature of a **header**, not of a program body. At
the top level `var` declares exactly one name, and a run of declarations
beneath it is read as ordinary statements — `var A : Integer;` followed by
`B : String;` is refused.

**Labels changed how it is refused, and the diagnostic got worse.** `B :`
is now read as a **label** [STM-010] on the statement `String;`, so the line
parses and fails at run time with `Undefined variable 'String'.` rather than at
parse time with `Expect ';' after expression.` The rule is unchanged and the
program is still refused; what is lost is that it used to be caught without
being run, so a mistaken section on a path never taken is now silent. This is
the price of a label needing no keyword, and it is the only place in the
language where the two forms collide.

##### refusals/0010-no-section-at-top-level.a24

```algol24
var A : Integer;
    B : String;
```

```console
$ algc refusals/0010-no-section-at-top-level.a24
Uncaught: Undefined variable 'String'.
exit: 70
```

### 5.3 Constants

**[VAR-012]**  A constant is introduced by `const` and **must** be given a
value. Omitting the initializer is refused with `A constant must be given a
value.`

```
ConstDecl = "const" identifier [ ":" Type ] ":=" Expression ";" .
```

    unit         Parse A Constant Must Be Given A Value

##### refusals/0011-const-must-be-given-a-value.a24

```algol24
const C : Integer;
```

```console
$ algc refusals/0011-const-must-be-given-a-value.a24
[ERROR] refusals/0011-const-must-be-given-a-value.a24: A constant must be given a value.
[ERROR] 1 | const C : Integer;
[ERROR]   |       ^
Uncaught: A constant must be given a value.
exit: 70
```

**[VAR-013]**  A constant may not be assigned to. The attempt is refused with
`Can't assign to constant 'C'.`

##### refusals/0012-const-is-not-assignable.a24

```algol24
const C := 1;
C := 2;
```

```console
$ algc refusals/0012-const-is-not-assignable.a24
[ERROR] refusals/0012-const-is-not-assignable.a24: Can't assign to constant 'C'.
[ERROR] 2 | C := 2;
[ERROR]   | ^
Uncaught: Can't assign to constant 'C'.
exit: 70
```

**[VAR-014]**  A constant's initializer is an **ordinary expression evaluated
at run time**, not a constant expression. `const C := 1 + 2;` is legal, and so
is `const C := V;` where `V` is a variable — the constant takes whatever value
`V` held at that moment.

`const` therefore means *this binding may not be reassigned*, not *this value is
known before the program runs*.

##### conformance/0024-const-is-a-runtime-expression.a24

```algol24
// A constant's initializer is an ordinary expression evaluated when the
// declaration runs, not a constant expression.
const Computed := 1 + 2;
WriteLn (Computed);

// And it may read a variable, so a constant's value need not be known before
// the program runs.  'const' means the BINDING may not be reassigned -- not
// that the value is known in advance.
var V := 9;
const FromVariable := V;
WriteLn (FromVariable);

// Changing V afterwards does not change the constant: it took the value V held
// at that moment.
V := 100;
WriteLn (FromVariable);
```

```console
$ algc conformance/0024-const-is-a-runtime-expression.a24
3
9
9
```

**[VAR-015]**  `const` may open a section on the same terms as `var`, and the
two may appear together in one header.

    unit         Parse A Const Section
    unit         Parse Var And Const Sections Together
    conformance  0023-sections.a24

---

## 6. Types

### 6.1 The kinds of type

**[TYP-001]**  A value has exactly one of these runtime types:

| Kind | Types |
| --- | --- |
| Primitive | `Integer`, `Double`, `String`, `Char`, `Boolean` |
| Declared | a class type, an enumeration type |
| Collection | `List`, `Set`, `Stack`, `Array`, `Map` |
| Resource | `Buffer`, `TextFile` |
| Foreign | `Pointer` — only in a build with foreign calls [INI-008] |
| Unknown | `Any` — a declaration only, never a runtime type |

**`Pointer` is in the table but not in the corpus's list**, because a program
cannot make one without calling C [TYP-017] and a conformance case must run in
the default build. `0026` therefore names every row but that one.

##### conformance/0026-the-runtime-types.a24

```algol24
class Dog; begin end
type Color = (Red, Green);

// TYP-001: every runtime type answers 'is' to its own name.
WriteLn (1        is Integer);
WriteLn (1.5      is Double);
WriteLn ('ab'     is String);
WriteLn ('a'      is Char);
WriteLn (True     is Boolean);
WriteLn (Dog ()   is Dog);
WriteLn (Red      is Color);
WriteLn (List ()  is List);
WriteLn (Set ()   is Set);
WriteLn (Stack () is Stack);
WriteLn (Array(2) is Array);
WriteLn (Map ()   is Map);
WriteLn (Buffer() is Buffer);
WriteLn (TextFile() is TextFile);

// 'Any' is a declaration, never a runtime type.
WriteLn (1 is Any);

// TYP-003: a one-character value is a Char, and stays one.  Widening moves a
// Char into a String at an assignment context [VAR-017]; 'is' is not one, and
// asks what the value IS rather than what it could become.
WriteLn ('s' is String);
WriteLn ('s' is Char);

// TYP-002: the one compound form is a collection with an element type.
var L : List of Integer := [1];
WriteLn (L.Length);
```

```console
$ algc conformance/0026-the-runtime-types.a24
true
true
true
true
true
true
true
true
true
true
true
true
true
true
false
false
true
1
```

**[TYP-015]**  `Byte`, `Word` and `Short` are **subranges** of `Integer`, not
types of their own. Each names a low and a high bound:

| | |
| --- | --- |
| `Byte` | 0 .. 255 |
| `Word` | 0 .. 65535 |
| `Short` | −32768 .. 32767 |

A value is never *a Byte* — [TYP-001] still answers `Integer` — so a subrange
name appears only where a type is **written**, and the bounds are checked where
the value arrives: the six assignment contexts of [VAR-017], and nowhere else.

**One feature instead of several special cases.** With [LEX-018] making an
Integer unbounded, a width is no longer a representation to match — only a range
to name. `Byte` is `0 .. 255` and says so.

**`Short` is 16 bits, and Turbo Pascal's was not.** TP's `ShortInt` was 8
bits and its `Integer` 16; the modern reading is the one a reader can state
without looking it up, which is the test this language applies.

**There is no unsigned family.** Unsigned types exist to buy one more bit
inside a fixed width and to say "not negative". An unbounded Integer removes the
first reason, and `0 ..` states the second directly rather than encoding it in a
name. It also avoids C#'s corner where `long + ulong` has no type to answer
with.

**Selection ignores the bounds** [FUN-013]. Two subprograms differing only in
a parameter's range claim the **same signature** and are a duplicate — which is
the argument that rule already makes about return types: a call could never tell
them apart. Consulting the bounds would send `Take (200)` and `Take (300)` to
different subprograms, and would let *adding* an overload steal calls from one
that was already there.

**`X is Byte` is nonetheless a range test**, and that is not a contradiction.
The principle is that a program may **ask** about a value; the language may not
silently **dispatch** on one. `is` is the question written where the programmer
wrote it.

**The check lives where widening does, and that is safe for a reason.**
Widening converts and refuses nothing, and making it refuse on a *type*
mismatch would break a shape real programs use: a String reaching a field
declared `Expr`. A *range* check cannot fire on
that shape: it applies only when the declared name is a subrange and the value
is already an Integer.

##### conformance/0153-subranges.a24

```algol24
var B : Byte := 200;

WriteLn (B);
WriteLn (B is Byte);

// It is an Integer, and stays one.  Nothing is ever 'a Byte' -- a subrange
// constrains a value where a type is written, and TYP-001 is unchanged.
WriteLn (B is Integer);
WriteLn (B + 1 is Integer);

// 'is' on a subrange is a RANGE TEST, which is the program asking
// explicitly.  What the language may not do is dispatch on a value silently.
WriteLn (0 is Byte);
WriteLn (255 is Byte);
WriteLn (256 is Byte);
WriteLn (-1 is Byte);
WriteLn (32767 is Short);
WriteLn (-32768 is Short);
WriteLn (65535 is Word);

// Only an Integer is ever within one.
WriteLn (1.5 is Byte);
WriteLn ('a' is Byte);

// The bounds are checked at the assignment contexts [VAR-017].
try
    var Bad : Byte := 300;
except
    on e : String do WriteLn (e);
end

var C : Byte := 1;
C := 250;
WriteLn (C);

try
    C := 999;
except
    on e : String do WriteLn (e);
end

procedure Pixel (R : Byte, G : Byte);
begin
    WriteLn (Str (R) + ',' + Str (G));
end

Pixel (10, 20);

try
    Pixel (10, 300);
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0153-subranges.a24
200
true
true
true
true
true
false
false
true
true
true
false
false
300 is not in Byte.
250
999 is not in Byte.
10,20
300 is not in Byte.
```

**[TYP-016]**  A program declares a subrange of its own with `type`, giving a
low and a high bound.

```
SubrangeDecl = "type" identifier "=" bound ".." bound ";" .
bound = [ "-" ] integer_lit .
```

```
type Digit   = 0 .. 9;
type Celsius = -273 .. 1000;
```

It behaves exactly as a predefined one [TYP-015]: an Integer for every question
about type, its own name for the question about range.

**The bounds are literals, not expressions.** A subrange is hoisted like a
class and an enumeration, so its bounds must be known before anything runs — and
an expression would have to be *evaluated*, which needs the declaration to have
run already. The restriction can be relaxed later by admitting constants, and
nothing in the rule prevents it.

**The sign is read by the declaration**, because [LEX-019] still holds: there
is no negative literal, and `-273` is the unary operator applied to one. Where
an expression cannot be evaluated, the same rule is applied by hand.

**An empty subrange is refused where it is read.** `type Empty = 9 .. 0;` is
`A subrange must not be empty: 9 is above 0.` — it admits no value at all, so
every assignment through it would fail and the declaration is the only place
that can say why.

**`type` declares two different things**, and which is decided by the
character after the `=`: a `(` begins an enumeration [ENU-001], anything else a
subrange. Both bind a name that denotes a type and neither binds a value.

##### conformance/0154-declared-subranges.a24

```algol24
type Digit   = 0 .. 9;
type Celsius = -273 .. 1000;

var D : Digit := 7;

WriteLn (D);
WriteLn (D is Digit);

// It is an Integer, and stays one.  A subrange constrains a value where a
// type is written; nothing is ever 'a Digit' [TYP-001].
WriteLn (D is Integer);
WriteLn (D + 1 is Integer);

WriteLn (0 is Digit);
WriteLn (9 is Digit);
WriteLn (10 is Digit);
WriteLn (-1 is Digit);

// The sign is read by the DECLARATION, because there is no negative
// literal [LEX-019].
WriteLn (-273 is Celsius);
WriteLn (-274 is Celsius);
WriteLn (1000 is Celsius);

// The bounds are checked at the assignment contexts [VAR-017].
try
    var Bad : Digit := 10;
except
    on e : String do WriteLn (e);
end

procedure Show (N : Digit);
begin
    WriteLn ('digit ' + Str (N));
end

Show (3);

try
    Show (42);
except
    on e : String do WriteLn (e);
end

// A declared subrange and a predefined one are the same kind of thing.
var B : Byte := 200;
WriteLn (B is Byte);
WriteLn (B is Digit);
```

```console
$ algc conformance/0154-declared-subranges.a24
7
true
true
true
true
true
false
false
true
false
true
10 is not in Digit.
digit 3
42 is not in Digit.
true
false
```

**[TYP-014]**  `Real` is another spelling of `Double`. It is not a second type:
`X is Real` and `X is Double` answer alike, a parameter declared either accepts
the same arguments, and two subprograms differing only in which was written
claim the same signature [FUN-013].

**An alias, not a conversion.** C# settled this shape: `int` *is*
`System.Int32`, one type with two names and no box between them. Java's
`int`/`Integer` duality — two things with almost the same name behaving
differently — is the arrangement this avoids.

**The canonical spelling is `Double`**, and a diagnostic uses it: `X as Real`
on a String is `Cannot cast String to Double.` The alias telling a reader what it
is, is worth more than echoing what they wrote.

**Turbo Pascal's `Real` was a 6-byte software float** from before the 8087,
with no C type to map onto. A type whose only distinction is a 1985 storage
format is the opposite of self-explanatory, so the name survives and the
representation does not. Delphi reached the same conclusion.

**There is no `Single` TYPE, and `Single` is nonetheless a name.** A 32-bit
float earns its place in a language whose values are unboxed, by halving the
storage of an array; Algol-24's values are tagged and one size, so a second
precision inside the language would cost a reader "32-bit IEEE, less
precision" and buy nothing. What it buys at the **boundary with C** is
different, because binary32 is the format there and nothing else will do: a
GPU vertex, a GL uniform and an SDL 3 coordinate are four bytes each.

So `Single` is a name for that format in the two places it is the format —
`Buffer.PutSingle` and `GetSingle` [RT-022], and a foreign declaration's
parameter or return type [FUN-014] — and is **refused anywhere else**. A value
is never *a Single*: `TypeOf` answers `Double`, nothing is rounded because a
type was written, and `X is Single` is not a question the language answers.

**Refusing it is the point rather than a limitation.** Allowed on a variable
it would read as a precision and be none — the declaration would say binary32
and hold a Double — where refusing it says where the four bytes are written
instead. [VAR-018] gives the reason in its own words: choosing how to lose
precision is not a decision a declaration should make silently.

**Replaced where a written type becomes something to compare**, and nowhere
else, so no part of the implementation past the front end knows the alias
exists — the C runtime has no case for it at all. `is` is canonicalised at its
two use sites rather than at the parser, because it carries a token where the
others carry a string.

**`Int32` is the same shape for C's 32-bit signed integer, and a RETURN type is
why it has to exist.** An `Integer` is unbounded [LEX-018] and narrows to 64 bits
at the boundary, which is right for a C `long` or an `int64_t`. It is wrong for
an `int`: libffi is told the width, and a function returning 32 bits leaves the
upper half of the return register unset — so a negative answer read as 64 bits
is a huge positive. Every POSIX `-1` and every negative `SDL_Init` arrives that
way, which means `if F () < 0` can never fire (DEF-43).

So `Int32` is a name for that format in a foreign declaration's parameter or
return type [FUN-014] and is **refused anywhere else**, for `Single`'s reason
exactly: on a variable it would read as a width and be none, an `Integer` being
unbounded whatever is written. A value is never *an Int32* — `TypeOf` answers
`Integer`, nothing wraps because a type was written, and `X is Int32` is not a
question the language answers.

⚠️ **AND IT IS THE RETURN THAT WAS WRONG, not the argument.** A 64-bit value
passed where C declares an `int` is truncated by the callee exactly as C would
truncate it, so a parameter needs no width to be correct — which is why this
survived every foreign call made before it was found.

##### refusals/0206-int32-is-only-for-an-external.a24

```algol24
// 'Int32' names C's 32-bit signed integer at a foreign boundary and is not a
// type of the language.  Written on a variable it would read as a width and be
// none, an Integer being unbounded, so it is refused rather than ignored.
var Count : Int32 := 7;

WriteLn (Count);
```

```console
$ algc refusals/0206-int32-is-only-for-an-external.a24
[ERROR] refusals/0206-int32-is-only-for-an-external.a24: 'Int32' may be written only in an external declaration.
[ERROR] 4 | var Count : Int32 := 7;
[ERROR]   |             ^^^^^
Uncaught: 'Int32' may be written only in an external declaration.
exit: 70
```

##### conformance/0152-real-is-double.a24

```algol24
var X : Real := 1.5;

WriteLn (X);
WriteLn (X is Real);
WriteLn (X is Double);

// One type, so widening reaches it exactly as it reaches the other
// spelling [VAR-004].
var Y : Real := 1;
WriteLn (Y);
WriteLn (Y is Double);

// A parameter declared either way accepts the same arguments.
function Twice (R : Real); begin Exit R * 2; end

WriteLn (Twice (3));
WriteLn (Twice (2.5));

var Z : Any := 1.5;
WriteLn (Z as Real);

// The CANONICAL spelling is what a diagnostic names, which is the alias
// telling the reader what it is.
var Bad : Any := 'text';
try
    WriteLn (Bad as Real);
except
    on e : String do WriteLn (e);
end

// It folds like every other name [SRC-011].
WriteLn (1.5 is real);
WriteLn (1.5 is REAL);
```

```console
$ algc conformance/0152-real-is-double.a24
1.5
true
true
1.0
true
6.0
5.0
1.5
Cannot cast String to Double.
true
true
```

##### refusals/0201-single-is-only-for-an-external.a24

```algol24
// 'Single' names C's single precision at a foreign boundary and is not a type
// of the language.  Written on a variable it would read as a precision and be
// none, so it is refused rather than accepted and ignored.
var Scale : Single := 0.1;

WriteLn (Scale);
```

```console
$ algc refusals/0201-single-is-only-for-an-external.a24
[ERROR] refusals/0201-single-is-only-for-an-external.a24: 'Single' may be written only in an external declaration.
[ERROR] 4 | var Scale : Single := 0.1;
[ERROR]   |             ^^^^^^
Uncaught: 'Single' may be written only in an external declaration.
exit: 70
```

**[TYP-002]**  A type is written as an identifier. The only compound form is a
collection type with an element type, written `of` — `List of Integer`,
`Map of Token` [VAR-008].

```
Type = identifier [ "of" identifier ] .
```

**Being an identifier, a type name folds case** [SRC-011] — wherever one is
written. A declaration, a parameter, a return type, a parent in a class header
and the element type after `of` are all the same question, and `integer` is
`Integer` in every one of them. [VAL-006] says this of the name in `is` and
calls it SRC-011 applied to a type name rather than a special case; it is the
same rule in the other places a type is written down.

**A diagnostic answers in the canonical spelling** rather than echoing what was
written, which is [TYP-014]'s treatment of `Real` reaching case as well. So
`var X : integer := 'text'` is refused as `Expected Integer, found String.`,
naming the type the program asked for rather than the letters it typed.

**This reaches gathering too.** Whether a last parameter absorbs is decided by
its written type being a `List` with an element type [FUN-005], so
`list of Integer` gathers exactly as `List of Integer` does.

    conformance  0026-the-runtime-types.a24
    conformance  0202-declared-type-names-fold.a24

##### conformance/0202-declared-type-names-fold.a24

```algol24
// A type is written as an identifier, so its spelling folds like every other
// name.  0035 covers the name in 'is'; this covers the places a type is
// written down.
var Count : integer := 7;
var Word  : STRING  := 'ready';
var Ratio : dOuBlE  := 1.5;

WriteLn (Count);
WriteLn (Word);
WriteLn (Ratio);

// A collection type folds, with and without an element type.
var Items : list := [1, 2];
var Named : map of String := ['k' : 'v'];

WriteLn (Items.Length);
WriteLn (Named.Get ('k'));

// A parameter and a return type are the same question.
function Doubled (N : integer) : integer;
begin
    Exit N * 2;
end

WriteLn (Doubled (21));

// A class name folds, and so does a parent's wherever it is written.
class Animal;
begin
    constructor Init (); begin end
    function Speaks () : string; begin Exit 'generic'; end
end

class Dog (animal);
begin
    constructor Init (); begin end
    function Speaks () : STRING; begin Exit 'woof'; end
end

var Pet  : dog    := Dog ();
var Some : ANIMAL := Dog ();

WriteLn (Pet.Speaks ());
WriteLn (Some.Speaks ());

// Gathering is decided by the written type, so it folds as well [FUN-005].
procedure Total (Label : String, Items : list of Integer);
begin
    var Sum := 0;

    for var I in Items do Sum := Sum + I;

    WriteLn (Label + Str (Sum));
end

Total ('sum=', 1, 2, 3);
Total ('none=');
```

```console
$ algc conformance/0202-declared-type-names-fold.a24
7
ready
1.5
2
v
42
woof
woof
sum=6
none=0
```

Folding admits more programs and refuses nothing it refused before.

##### refusals/0198-a-folded-type-name-still-checks.a24

```algol24
// 'integer' means Integer, so a String initializer is the same mismatch it
// always was -- and the diagnostic names the canonical spelling.
var Wrong : integer := 'text';

WriteLn (Wrong);
```

```console
$ algc refusals/0198-a-folded-type-name-still-checks.a24
[ERROR] refusals/0198-a-folded-type-name-still-checks.a24: Expected Integer, found String.
[ERROR] 3 | var Wrong : integer := 'text';
[ERROR]   |     ^^^^^
Uncaught: Expected Integer, found String.
exit: 70
```

**[TYP-003]**  `Char` and `String` are distinct types, and a one-character
value is a `Char`. `'s' is String` is **false**.

**Widening does not change this.** A Char widens to a String on its way into
a written type [VAR-004], but `is` asks what a value *is*, not what it could
become, and a type test is not one of the six assignment contexts [VAR-017]. A
Char that has widened is a String and answers so; the Char it came from is not.

    conformance  0026-the-runtime-types.a24

### 6.2 Any

**[TYP-004]**  `Any` is the declared type meaning *the type is not known*. A
variable declared `Any` accepts every value; a value of type `Any` does not
satisfy a written type without a cast [VAR-006]. No value ever reports `Any` as
its runtime type, so `X is Any` is false for every `X` [VAL-005].

    conformance  0020-any-accepts-every-value.a24

##### refusals/0013-any-does-not-satisfy-a-written-type.a24

```algol24
var A : Any := 1;
var I : Integer := A;
```

```console
$ algc refusals/0013-any-does-not-satisfy-a-written-type.a24
[ERROR] refusals/0013-any-does-not-satisfy-a-written-type.a24: Expected Integer, found Any.
[ERROR] 2 | var I : Integer := A;
[ERROR]   |     ^
Uncaught: Expected Integer, found Any.
exit: 70
```

> The asymmetry is the point of [VAR-006]: `Any` is where a type is not known,
> and a written type is a claim that it is. Moving from the first to the second
> is a conversion, and `as` is how one is written.

### 6.3 nil

**[TYP-005]**  `nil` is of no type at all. `nil is T` is **false** for every `T`,
including the type `nil` was declared as.

##### conformance/0027-nil-has-no-type.a24

```algol24
// TYP-005: nil is of no type at all -- not even the one it was declared as,
// and not Any.
var X : Integer := nil;
WriteLn (X is Integer);
WriteLn (nil is Any);
WriteLn (X = nil);

// TYP-006: yet nil satisfies every declared type for assignment.  A value that
// is not there has no type to check.
var S : String := nil;
var D : Dog    := nil;
var L : List   := nil;
WriteLn (S);
WriteLn (D);
WriteLn (L);

class Dog; begin end
```

```console
$ algc conformance/0027-nil-has-no-type.a24
false
false
true
nil
nil
nil
```

**[TYP-006]**  `nil` nonetheless satisfies every declared type for the purpose
of assignment — see [VAR-005]. A value that is not there has no type to check,
and is accepted everywhere.

    conformance  0027-nil-has-no-type.a24

**[TYP-013]**  A type name must denote a declared type. A name that denotes
nothing is refused when the program is read, rather than being read as a type no
value has.

The name used never to be resolved: `1 is Nonexistent` was `false`, silently,
so a misspelled type answered false and the branch it guarded never ran — while
an undefined *variable* in the same position has always been
`Undefined variable 'X'`.

**`Any` stays legal**, though `X is Any` is always false [VAL-005]. It names
something; it just never matches.

Checked **folded**, because `is` folds at run time — `SatisfiesType` lowers
both sides, so `1 is dog` finds `class Dog` and refusing it here would refuse a
program that runs.

Writing that case down found a second fault: `InheritsFrom` compared class
names **exactly** while `SatisfiesType` folded its direct match, so
`Puppy() is Dog` was true and `Puppy() is dog` was false — one operator
disagreeing with itself about case, and the C runtime folding both. Fixed with
this rule.

##### refusals/0040-unknown-type-name.a24

```algol24
WriteLn (1 is Nonexistent);
```

```console
$ algc refusals/0040-unknown-type-name.a24
[ERROR] refusals/0040-unknown-type-name.a24: Unknown type 'Nonexistent'.
[ERROR] 1 | WriteLn (1 is Nonexistent);
[ERROR]   |               ^^^^^^^^^^^
Uncaught: Unknown type 'Nonexistent'.
exit: 70
```

##### conformance/0135-type-names-that-denote.a24

```algol24
class Dog; begin end
class Puppy (Dog); begin end
type Colour = (Red, Green);
object Reg; begin end

WriteLn (Puppy () is Dog);
WriteLn (1 is Integer);
WriteLn (1.5 is Double);
WriteLn ('ab' is String);
WriteLn ('a' is Char);
WriteLn (True is Boolean);
WriteLn (1 is Any);

WriteLn ([1] is List);
WriteLn (Set () is Set);
WriteLn (Stack () is Stack);
WriteLn (Array (1) is Array);
WriteLn ([1 : 2] is Map);
WriteLn (Buffer () is Buffer);
WriteLn (TextFile () is TextFile);

WriteLn (Red is Colour);
WriteLn (Reg is Reg);

// Matched WITHOUT REGARD TO CASE, because 'is' folds at run time [SRC-011].
// The check has to fold too, or it would refuse a program that runs.
WriteLn (Puppy () is dog);
```

```console
$ algc conformance/0135-type-names-that-denote.a24
true
true
true
true
true
true
false
true
true
true
true
true
true
true
true
true
true
```

> This is not a gradual-typing case. Gradual typing concerns a *value* whose
> type is not known, which is ordinary; a type *name* is written by the
> programmer and must denote something.

### 6.4 Collection types

**[TYP-007]**  The five collection types are distinguished by their kind, and
each answers `is` to its own name only. A `List` is not a `Set`.

##### conformance/0028-collection-types-are-distinct.a24

```algol24
var L := List ();
WriteLn (L is List);
WriteLn (L is Set);
WriteLn (L is Stack);
WriteLn (L is Array);
WriteLn (L is Map);

var S := Set ();
WriteLn (S is Set);
WriteLn (S is List);
```

```console
$ algc conformance/0028-collection-types-are-distinct.a24
true
false
false
false
false
true
false
```

**[TYP-008]**  `Array` is fixed in size. Its elements begin as `nil`, it is
indexed from zero, and an index outside its bounds is the runtime error
`Index N out of range 0..M.` It does not grow on assignment.

##### conformance/0029-array-is-fixed.a24

```algol24
var A := Array (3);

// Elements begin as nil, and it is indexed from zero.
WriteLn (A[0]);
WriteLn (A.Length);

A[2] := 'x';
WriteLn (A[2]);

// It does not grow on assignment, and an index outside its bounds raises.
A[5] := 'y';
WriteLn ('never reached');
```

```console
$ algc conformance/0029-array-is-fixed.a24
nil
3
x
Uncaught: Index 5 out of range 0..2.
exit: 70
```

**[TYP-009]**  A collection is **not** a class instance. It has no `ClassName`,
and asking for one is the error `Undefined property 'ClassName'.`

##### conformance/0030-collections-have-no-classname.a24

```algol24
class Dog; begin end
WriteLn (Dog ().ClassName);

WriteLn (List ().ClassName);
```

```console
$ algc conformance/0030-collections-have-no-classname.a24
Dog
Uncaught: Undefined property 'ClassName'.
exit: 70
```

### 6.5 What a class type cannot do

These rules are normative in their own right, and together they say which
built-in behavior a program cannot reproduce for a type of its own.

**[TYP-010]**  A class instance is subscriptable when its class declares `Get`
taking one argument: `B[0]` calls `B.Get (0)`. Assignment needs `Put` taking
two: `B[0] := X` calls `B.Put (0, X)`. Without them, `B[0]` is the runtime error
`Subscript target should be an ordinal.`

**The fifth structural protocol**, beside `Contains`, `ToString` [CLS-009],
`Elements` [TYP-011] and `Compare` [VAL-014]. It needs no member name of its
own: `Get` and `Put` are what the built-in collections already answer to
[COL-003], so a collection written in Algol-24 reuses the names rather than
being given a second set.

**A `property` is not one of them**, though it is often listed beside them.
A protocol is *structural* — a class either happens to declare the member or it
does not — while a property is announced with a keyword [CLS-017]. The
difference matters when counting: there are five protocols and one declared
member kind, not six of anything.

**The two forms are two members of different arity**, which is the one
question subscripting adds that no other operator has — and the language already
tells arities apart everywhere else, so nothing has to pair a getter with a
setter syntactically. A class declaring only `Get` is readable and not
assignable, which needs no separate way of saying so.

##### conformance/0171-a-class-that-subscripts.a24

```algol24
class Row;
var
private:
    Cells : List;

begin
    constructor Init (); begin this.Cells := [10, 20, 30]; end

    function  Get (I : Integer) : Any;    begin Exit Cells[I]; end
    procedure Put (I : Integer, V : Any); begin Cells[I] := V; end

    property  Length : Integer;           begin Exit Cells.Length; end
end

var R := Row ();

WriteLn (R[0], ' ', R[1], ' ', R[2]);
WriteLn (R.Length);

R[1] := 99;
WriteLn (R[1]);

// THE TWO FORMS ARE TWO MEMBERS of different arity, so a class declaring
// only 'Get' is readable and not assignable -- which needs no separate way of
// saying so.
class ReadOnly;
var
private:
    Cells : List;

begin
    constructor Init ();              begin this.Cells := [1, 2]; end
    function Get (I : Integer) : Any; begin Exit Cells[I]; end
end

var O := ReadOnly ();
WriteLn (O[0]);

try
    O[0] := 5;
except
    on e : String do WriteLn (e);
end

// A protocol is a NAME and a shape: 'Get' of two arguments is not this one.
class WrongShape;
begin
    constructor Init (); begin end
    function Get (I : Integer, J : Integer) : Any; begin Exit 0; end
end

try
    WriteLn (WrongShape ()[0]);
except
    on e : String do WriteLn (e);
end

// And this is what the whole protocol run was for: a Stack written in
// Algol-24 that reads like the built-in it would replace -- subscripted,
// iterated, ordered, and answering Length without parentheses.
class Stack;
var
private:
    Items : List;

begin
    constructor Init ();                  begin this.Items := []; end
    procedure Push (V : Any);             begin Items.Add (V); end

    function  Get (I : Integer) : Any;    begin Exit Items[I]; end
    function  Elements () : List;         begin Exit Items; end
    property  Length  : Integer;          begin Exit Items.Length; end
    property  IsEmpty : Boolean;          begin Exit Items.Length = 0; end
end

var S := Stack ();
S.Push (10);
S.Push (20);
S.Push (30);

WriteLn (S.Length, ' ', S.IsEmpty, ' ', S[1]);

for var X in S do Write (Str (X) + ' ');
WriteLn ();
```

```console
$ algc conformance/0171-a-class-that-subscripts.a24
10 20 30
3
99
1
Subscript target should be an ordinal.
Subscript target should be an ordinal.
3 false 20
10 20 30 
```

##### conformance/0031-instance-is-not-subscriptable.a24

```algol24
class Box;
var Items : List;
begin
    constructor Init (); begin this.Items := [10, 20]; end
    function At (I); begin Exit this.Items[I]; end
end

var B := Box ();
WriteLn (B.At (0));

WriteLn (B[0]);
```

```console
$ algc conformance/0031-instance-is-not-subscriptable.a24
10
Uncaught: Subscript target should be an ordinal.
exit: 70
```

**[TYP-011]**  A class instance is iterable when its class declares an
`Elements` method **taking no arguments**; `for var X in B do` then walks what
that method returns. An instance whose class declares no such method is the
runtime error `Can only iterate a collection or a String.`

```
class Bag;
var Items : List;
begin
    constructor Init (); begin this.Items := [10, 20, 30]; end
    function Elements (); begin Exit Items; end
end

for var X in Bag () do Write (X);      // 102030
```

**The protocol is STRUCTURAL, not declared.** There is nothing to inherit
from and nothing to announce: a class either has the method or it does not. `Str`
works the same way through `ToString` [CLS-009], `in` through a `Contains`
taking one argument, ordering through `Compare` [VAL-014] and subscripting
through `Get` and `Put` [TYP-010], and a lazy walk through `Next` and
`Current` [TYP-018] — six protocols, one convention.

**A protocol is a name AND a shape.** `Elements` taking an argument does not
implement this one, and such a class is simply not iterable. Neither processor
checked that: the interpreter asked for the first method of the name whatever
its shape, the runtime's `has_method` fell back to the same, and the two then
failed differently — `Index 0 out of range 0..-1.` against a selection
failure, neither of them the message above.

**The result is walked, not re-asked.** `Elements` may return another
instance that also declares `Elements`, and the chain resolves — which is what
stops a `List` whose `Elements` returns a `List` from recursing forever.

**It is snapshotted like any other walk** [STM-009]. The method answers a
whole collection, so the loop has its elements before the first pass runs. The
lazy protocol is a different feature under a different name, so that this
guarantee keeps its own: **`Elements` wins where a class declares both**
[TYP-018].

##### conformance/0032-instance-is-not-iterable.a24

```algol24
class Bag;
var Items : List;
begin
    constructor Init (); begin this.Items := [1, 2]; end
end

var B := Bag ();
WriteLn (B.Items.Length);

for var X in B do WriteLn (X);
```

```console
$ algc conformance/0032-instance-is-not-iterable.a24
2
Uncaught: Can only iterate a collection or a String.
exit: 70
```

##### conformance/0165-a-class-that-iterates.a24

```algol24
class Bag;
var Items : List;
begin
    constructor Init (); begin this.Items := [10, 20, 30]; end
    function Elements (); begin Exit Items; end
end

for var X in Bag () do Write (Str (X) + ' ');
WriteLn ();

// The result is WALKED, not re-asked, so Elements may hand back another
// instance that also declares Elements and the chain resolves.  That is what
// stops a List whose Elements returns a List from recursing forever.
class Inner;
begin
    constructor Init (); begin end
    function Elements (); begin Exit ['a', 'b']; end
end

class Outer;
begin
    constructor Init (); begin end
    function Elements (); begin Exit Inner (); end
end

for var Y in Outer () do Write (Str (Y) + ' ');
WriteLn ();

// A PROTOCOL IS A NAME AND A SHAPE.  'Elements' taking an argument does not
// implement this one, so the class is simply not iterable -- and says so with
// the ordinary message rather than with a complaint about signatures.
class WrongShape;
begin
    constructor Init (); begin end
    function Elements (N : Integer); begin Exit [1]; end
end

try
    for var Z in WrongShape () do WriteLn (Z);
except
    on e : String do WriteLn (e);
end

// The same rule on the other two protocols.  'Contains ()' does not implement
// membership, and answering it TRUE was a wrong answer rather than an error.
class BadContains;
begin
    constructor Init (); begin end
    function Contains (); begin Exit True; end
end

try
    WriteLn (1 in BadContains ());
except
    on e : String do WriteLn (e);
end

// And 'ToString (N)' does not implement stringification, so the default stands.
class BadToString;
begin
    constructor Init (); begin end
    function ToString (N : Integer); begin Exit 'never'; end
end

WriteLn (Str (BadToString ()));

// Snapshotted like any other walk [STM-009]: Elements answers a whole
// collection, so the loop has its elements before the first pass runs.
class Growing;
var Items : List;
begin
    constructor Init (); begin this.Items := [1, 2]; end
    function Elements (); begin Exit Items; end
end

var G := Growing ();
for var W in G do
begin
    Write (Str (W) + ' ');
    G.Items.Add (99);
end
WriteLn ();
```

```console
$ algc conformance/0165-a-class-that-iterates.a24
10 20 30 
a b 
Can only iterate a collection or a String.
Right operand of 'in' must be a collection or a String.
BadToString instance
1 2 
```

**[TYP-012]**  A class exposes a **field** without parentheses and a **method**
with them: a method named `Length` read as `B.Length` yields the function
itself, printing `<fn Length>`, where a collection's `Length` yields its count.

A class may also declare a **property**: a member read without parentheses,
whose read *is* the call [CLS-017].

**The three are distinguished by their declarations, not by the call site.**
A field is a name in a `var` section, a method is `function` or `procedure`, and
a property is `property`. Nothing at a use site says which — `B.Count` looks the
same whichever it is — which is why the runtime decides, and why the emitter is
told at the declaration rather than working it out at the call.

**A BUILT-IN member reads the same way.** `L.Sort` yields something callable
and prints `<fn Sort>`, because it is the same kind of thing as a bound method.
The spelling is the one the program wrote — a built-in member has no declaration
to take a canonical one from, where a method prints the name its declaration
used.

##### conformance/0033-no-computed-property.a24

```algol24
class Box;
var Items : List;
begin
    constructor Init (); begin this.Items := [1, 2, 3]; end
    function Length (); begin Exit this.Items.Length; end
end

var B := Box ();

// With parentheses, the method runs.
WriteLn (B.Length ());

// Without them, the method itself is the value.
WriteLn (B.Length);

// A collection's Length, by contrast, is a count and needs no parentheses --
// which is exactly the asymmetry a class cannot reproduce.
WriteLn (B.Items.Length);
```

```console
$ algc conformance/0033-no-computed-property.a24
3
<fn Length>
3
```

##### conformance/0149-a-built-in-member-as-a-value.a24

```algol24
var L := [3, 1, 2];

WriteLn (L.Sort);
WriteLn (L.SORT);
WriteLn (L.Add);

// The other two receivers whose members come from the runtime rather than
// from a class.
var B := Buffer (4);
WriteLn (B.Append);

var F := TextFile ();
WriteLn (F.WriteLn);

// And it is callable, which is the point of reading one.
var Sort := L.Sort;
Sort ();
WriteLn (L[0]);
```

```console
$ algc conformance/0149-a-built-in-member-as-a-value.a24
<fn Sort>
<fn SORT>
<fn Add>
<fn Append>
<fn WriteLn>
1
```

---

## 7. Properties of types and values

### 7.1 Assignability

**[VAL-001]**  A value is assignable to a declaration when its type is the
declared type, when the **declaration** is `Any`, when the value is `nil`, when
its class inherits from the declared class, or when it widens to the declared
type [VAR-004].

A value *of* type `Any` is not assignable to a written type; only the reverse
holds [VAR-006].

##### conformance/0034-assignability.a24

```algol24
class Animal; begin end
class Dog (Animal); begin end

// Same type.
var I : Integer := 1;
WriteLn (I);

// The DECLARATION is Any -- every value satisfies it.
var A : Any := Dog ();
WriteLn (A is Dog);

// nil satisfies every declared type.
var N : Dog := nil;
WriteLn (N = nil);

// A subclass stands where its parent is declared, upward only.
var P : Animal := Dog ();
WriteLn (P is Dog);
WriteLn (P is Animal);

// And a value that widens to the declared type [VAR-004].  The narrowing half
// of [VAL-002] is refused rather than truncated.
var W : Double := 1;
var T : String := 'a';
WriteLn (W);
WriteLn (T);
```

```console
$ algc conformance/0034-assignability.a24
1
true
true
true
true
1.0
a
```
    conformance  0140-widening-at-every-context.a24

**[VAL-002]**  Nothing else converts. The widenings are exactly the two of
[VAR-004] — Integer to Double and Char to String — and they apply only at the
assignment contexts of [VAR-017]. There is no narrowing, no conversion between a
number and a String, and no user-defined conversion.

    conformance  0034-assignability.a24
    refusal      0014-no-implicit-narrowing.a24

### 7.2 Type tests

**[VAL-003]**  `X is T` is true when the runtime type of `X` is `T`, or is a
class inheriting from `T`. Inheritance is followed upward only: a `Dog` is an
`Animal`, and an `Animal` is not a `Dog`.

##### conformance/0035-type-tests.a24

```algol24
class Animal; begin end
class Dog (Animal); begin end

// VAL-003: inheritance is followed UPWARD only.
WriteLn (Dog () is Dog);
WriteLn (Dog () is Animal);
WriteLn (Animal () is Dog);

// VAL-004: nil has no type to test -- not even the one it was declared as.
var N : Dog := nil;
WriteLn (N is Dog);
WriteLn (nil is Integer);

// VAL-005: Any is a declaration, never a runtime type -- but it is a legal
// name to write, unlike a name that denotes nothing [TYP-013].
WriteLn (1 is Any);
WriteLn (nil is Any);

// VAL-006: the type name folds case, as every name does [SRC-011].
WriteLn (1 is integer);
WriteLn (1 is INTEGER);
WriteLn (Dog () is dog);
```

```console
$ algc conformance/0035-type-tests.a24
true
true
false
false
false
false
false
true
true
true
```

**[VAL-004]**  `nil is T` is **false** for every `T`. A value that is not there
has no type to test.

    conformance  0035-type-tests.a24

**[VAL-005]**  `X is Any` is **false** for every `X`. `Any` is a declaration,
never a runtime type.

`Any` is nonetheless a legal type name in `is` [TYP-013]. It denotes
something; it just never matches.

    conformance  0035-type-tests.a24

**[VAL-006]**  The type name in `is` is matched case-insensitively, so
`1 is integer` is true. This is [SRC-011] applied to a type name and is not a
special case.

    conformance  0035-type-tests.a24

### 7.3 Casts

**[VAL-007]**  `X as T` is a **checked conversion**. It tells the checker that
the expression has type `T`, and verifies the claim when the program runs: if
`X` is not a `T`, the cast raises.

`nil` satisfies every type [VAR-005] and therefore passes every cast.

`as` is the one construct that moves a value from untyped into typed
[VAR-006], so it carries the whole weight of that boundary. A cast that could
not fail would make the boundary a formality, and every declared type downstream
of it a claim nothing had checked.

A cast that does not hold raises `Cannot cast String to Integer.`

The test is the one `is` uses [VAL-003] — the value's own type, or a class it
inherits from — and deliberately the same code, so `X as T` and `X is T` cannot
come to disagree about what `T` means.

##### conformance/0117-as-is-checked.a24

```algol24
var Good : Any := 1;
WriteLn (Good as Integer);
WriteLn ((Good as Integer) + 1);

// A class hierarchy: a cast to a base class succeeds, by the rule 'is' uses.
class Animal; begin end
class Dog (Animal); begin end
var D : Any := Dog ();
WriteLn (D as Animal is Dog);

// nil satisfies every type [VAR-005] and therefore passes every cast.
var Nothing : Any := nil;
WriteLn (Nothing as Integer);

// And a cast that does not hold raises.
var Bad : Any := 'text';
WriteLn (Bad as Integer);
```

```console
$ algc conformance/0117-as-is-checked.a24
1
2
true
nil
Uncaught: Cannot cast String to Integer.
exit: 70
```

### 7.4 Truthiness

**[VAL-008]**  A value is **falsey** if it is `nil`, `False`, the Integer `0`, or
an enumeration member whose ordinal is `0`. Every other value is **truthy**.

In particular these are all truthy: `0.0`, the empty String `''`, the empty
List `[]`, the empty Map `[:]`, and every `Char`.

Truthiness is **independent of a value's contents**. A collection is a thing,
and a thing is there; `if not S then` therefore does not test emptiness, and
`if S.Length = 0 then` is the only spelling that does.

    unit         Execute Logical Truthy
    unit         Evaluate Unary Bang Nil

##### conformance/0036-truthiness.a24

```algol24
type Flag = (Off, On);

procedure Show (Label, V);
begin
    if V then WriteLn (Label + ' truthy');
    else WriteLn (Label + ' falsey');
end

// Falsey: nil, False, the Integer 0, and an enum member of ordinal 0.
Show ('nil       ', nil);
Show ('False     ', False);
Show ('0         ', 0);
Show ('enum ord 0', Off);

// Everything else is truthy -- including every empty thing, because
// truthiness is independent of a value's contents.
Show ('True      ', True);
Show ('1         ', 1);
Show ('0.0       ', 0.0);
Show ('empty str ', '');
Show ('a Char    ', 'a');
Show ('empty list', []);
Show ('empty map ', [:]);
Show ('enum ord 1', On);

// So this is the only spelling that tests emptiness.
// Length(S), not S.Length: a String has no .Length property interpreted,
// though it has one compiled -- see C-9.
var S := '';
WriteLn (Length (S) = 0);
```

```console
$ algc conformance/0036-truthiness.a24
nil        falsey
False      falsey
0          falsey
enum ord 0 falsey
True       truthy
1          truthy
0.0        truthy
empty str  truthy
a Char     truthy
empty list truthy
empty map  truthy
enum ord 1 truthy
true
```

### 7.5 Equality

**[VAL-009]**  `=` and `<>` promote numerically. `1 = 1.0` is true, and so is
`0 = 0.0`.

    unit         Evaluate Binary Equal Equal

##### conformance/0037-equality.a24

```algol24
// VAL-009: '=' and '<>' promote numerically.
WriteLn (1 = 1.0);
WriteLn (0 = 0.0);
WriteLn (1 <> 1.0);

// VAL-010: a Char equals a one-character String, because text compares as
// text.  Both sides of the first are Chars; Copy yields a String of length
// one, which is the same character written another way.  Membership follows
// [VAL-013], so a Map keyed one way is reached by the other.
WriteLn ('a' = 'a');
WriteLn (Copy ('abc', 0, 1) = 'a');
WriteLn ('a' in [Copy ('abc', 0, 1)]);

// VAL-012: nil equals nil.
WriteLn (nil = nil);

// VAL-011: collections and instances compare by IDENTITY, not contents.
WriteLn ([1, 2] = [1, 2]);

var L := [1, 2];
var M := L;
WriteLn (L = M);

class Dog; begin end
WriteLn (Dog () = Dog ());
```

```console
$ algc conformance/0037-equality.a24
true
true
false
true
true
true
true
false
true
false
```

**[VAL-010]**  A `Char` is equal to a one-character `String` holding the same
character — see [LEX-026]. `'a'` and `Copy('abc', 0, 1)` are equal.

**Text compares as text**, which is [VAL-009]'s rule for numbers applied to the
other pair this language converts between. Equality fails here only when the
text differs: `'ab' = 'a'` is false because the two hold different characters,
not because one of them is a Char.

**Membership follows**, by [VAL-013]. A Map holding the key `Str('a')` is
reached by `'a'` and the other way about, and the hash folds the two tags
together so the pair lands in one bucket — the same mechanism that already
makes `1` and `1.0` one key.

⚠️ **THIS REVERSES WHAT THIS RULE USED TO SAY, and the old argument is worth
keeping because answering it is what settled the question.** It held that
`Char` against `String` "has no target at all", being a change of
representation rather than a widening, and that picking a direction would mean
`=` converting its operands differently depending on which side they arrived
on.

What answered it is that the language had **already picked the direction, twice**.
A Char widens to a String at every one of the six assignment contexts [VAR-004]
and never the reverse, and ordering compares the two as text [VAL-014]. So the
target existed and was in use, and `=` was the one place it was withheld.

⚠️ **AND THE TWO RULES TOGETHER DESCRIBED AN ORDERING NO VALUE CAN SATISFY.**
With `C` the Char `'a'` and `S` the String `Str('a')`, the implementation
answered `C <= S` **true**, `S <= C` **true**, `C < S` false, `S < C` false and
`C = S` **false**. Everywhere else in this language `a <= b` and `b <= a` imply
`a = b`; this was the one pair where it failed, and it failed because [VAL-014]
had settled ordering while [VAL-010] still refused equality.

**It was also producing defects in programs written against it.** Two, found
by sweeping the projects with the type checker rather than by reading: a filter
written `(Get ('mode') as String) <> 'P'` was always true and never filtered,
and a window position read back with `Doc.Contains ('x')` never matched a key
that arrived from JSON as text — while `Contains ('zoom')` in the same function
worked, four characters being long enough to be a String. A rule that breaks
the short keys and not the long ones is not one a programmer can hold in their
head. `finished/PROPOSAL-CHAR-EQUALITY.md` carries both and the sweep.

    conformance  0037-equality.a24

**[VAL-011]**  Class instances, collections and enumeration members compare by
**identity**, not by contents. `[1, 2] = [1, 2]` is **false**: they are two
collections. Two references to one collection are equal.

**There is still no way for a class to say otherwise, and it is now a
choice rather than an absence.** A program may define `+`, `-`, `*`, `/` and
`div` [EXP-020]; `=` is deliberately not on that list. Equality is coupled to
membership by [VAL-013] — *if `X = Y` then a collection holding `Y` contains
`X`* — and an object key hashes by its address, so defining `=` without a hash
protocol to move with it would break a stated rule silently. That pairing is
what Java's `equals`/`hashCode` discipline exists for, and it is the whole of
what a program-defined `=` would have to settle first.

**Ordering is different** [VAL-014]. A class
declaring `Compare` orders with `<` and its three companions, because ordering
touches no hash and no membership — which is exactly why it was settled while
equality was not.

    conformance  0037-equality.a24

**[VAL-012]**  `nil = nil` is true.

    unit         Evaluate Binary Bang Equal Nil
    conformance  0037-equality.a24

### 7.6 Membership

**[VAL-013]**  `in`, `Contains` and Map key lookup use the equality of
[VAL-009]. Membership and equality are one relation: if `X = Y` then a
collection holding `Y` contains `X`. `1 in [1.0]` is **true**, and a Map holding
the key `1` contains the key `1.0`.

**The hash is what pays for it**, not the comparison. A Map and a Set bucket
by a hash, so an Integer and a Double of one value must reach the same slot or
`Contains` answers false for a key the Map holds. Every `int32` converts to a
`double` exactly, so both hash *as* a double and no range test can get it wrong.

**`-0.0`, `0.0` and `0` are one key.** They were three while the comparison
was a `memcmp`, and the runtime said so in a comment this rule made stale.

**NaN is the one departure, and this rule permits it.** The rule is an
*implication*: a pair that is not equal is unconstrained by it, and `NaN = NaN`
is false. All NaNs are one **key**, because a Map that cannot find a key it
holds is broken in a way no rule asks for.

One implementation, not two: `ObjCollection` delegates to the host's own
`Contains`, so the interpreter's membership *is* the runtime's and the two
cannot disagree.

##### conformance/0127-membership-follows-equality.a24

```algol24
WriteLn (1 = 1.0);

WriteLn (1 in [1.0]);
WriteLn (1.0 in [1]);

var Keys := [1 : 'one'];
WriteLn (Keys.Contains (1.0));

var S := Set ([1]);
WriteLn (S.Contains (1.0));

// The hash is the real work, not the comparison.  A Map keyed 1 and then
// Put under 1.0 holds ONE key, because both reach the same slot.
var M := [1 : 'one'];
M.Put (1.0, 'again');
WriteLn (M.Length);
WriteLn (M.Get (1));

// -0.0 and 0.0 and 0 are one key.  They were three while the comparison was
// a memcmp, and the runtime said so in a comment that this rule made stale.
var Z := Set ();
Z.Add (0.0);
Z.Add (-0.0);
Z.Add (0);
WriteLn (Z.Length);

// Collections still compare by IDENTITY -- two Lists of the same contents are
// not equal, so membership does not find one by the other.
WriteLn ([1] in [[1]]);
```

```console
$ algc conformance/0127-membership-follows-equality.a24
true
true
true
true
true
1
again
1
false
```

### 7.7 Ordering

**[VAL-014]**  `<`, `<=`, `>` and `>=` apply to numbers and to **text**. Text
is ordered **lexicographically by code point**, and a prefix sorts before what
extends it: `'ab' < 'abc'`. Anything else is `Operands must be numbers.`

**A `Char` and a `String` compare as text.** `'a' < 'ab'` is true, and the
one-character String `Str ('a')` orders identically to the Char `'a'` — and is
**equal** to it [VAL-010], so the pair sits in one order with no exception to
it. This sentence used to end "the two are still never *equal*", which together
with the ordering made `a <= b` and `b <= a` both true for a pair that was not
equal; [VAL-010] records the reversal.

**NaN compares false against everything, itself included — and the INCLUSIVE
comparisons are no exception.** `NaN <= 1.0` is false, not true. This is the
one shape in the language where `a <= b` is **not** `not (a > b)`: every
ordered comparison with NaN is false, so negating a strict one answers the
opposite of the truth. `<>` is the exception that proves it, since equality
*is* defined for NaN — it is not equal to itself, so it is unequal to itself,
and `NaN <> NaN` is true.

Written down because a back end got it wrong by spelling `<=` as a negated
`>`, which is what `clox` does and which costs two opcodes to avoid. It passed
every conformance case and 264 corpus programs, and surfaced in a library
assertion: `AssertNear` guards itself with `not (Difference <= Tolerance)`,
exactly the shape the negation inverts, so a NaN difference **passed** a test
written to catch it.

**Code points, not bytes.** UTF-8 was designed so that byte order and
code-point order agree, so an implementation comparing bytes is right by
accident; this one is written in terms of code points so that it is right on
purpose, and so that it cannot disagree with `Ord`.

**Char ordering was by the FIRST BYTE and is now by the code point**, which
this rule never said either way. `'è'` and `'é'` are `C3 A8` and `C3 A9`, share
a lead byte, and compared **equal** — while `Ord` answered 232 and 233, so the
language disagreed with itself about which came first. Fixed with this rule.

A **class instance** orders when its class declares `Compare (Other) : Integer`,
answering negative, zero or positive. Without one, `A < B` on two instances is
`Operands must be numbers.`

##### conformance/0208-nan-is-not-ordered.a24

```algol24
// NaN compares false against everything, itself included -- and that is as
// true of the inclusive comparisons as of the strict ones [VAL-014].  It is
// the one shape where `a <= b` is NOT `not (a > b)`, which a bytecode back end
// spelling it that way answered backwards.

var NaN := 0.0 / 0.0;

WriteLn (NaN);

// Strict, and false in both directions.
WriteLn (NaN < 1.0,  ' ', NaN > 1.0);
WriteLn (1.0 < NaN,  ' ', 1.0 > NaN);

// INCLUSIVE, and false in both directions too -- not true, which negating a
// strict comparison would give.
WriteLn (NaN <= 1.0, ' ', NaN >= 1.0);
WriteLn (1.0 <= NaN, ' ', 1.0 >= NaN);

// Against itself: a value not equal to itself, and not ordered with itself.
WriteLn (NaN = NaN,  ' ', NaN <= NaN, ' ', NaN >= NaN);

// `<>` is the exception, and the reason is that EQUALITY is defined for NaN:
// it is not equal to itself, so it IS unequal to itself.
WriteLn (NaN <> NaN);

// Infinity is ordered, so it is not the same case.
var Inf := 1.0 / 0.0;

WriteLn (Inf, ' ', 0 - Inf);
WriteLn (1.0 <= Inf, ' ', Inf <= Inf, ' ', Inf >= Inf);
WriteLn (NaN <= Inf, ' ', NaN >= 0 - Inf);

// And the ordinary cases are untouched, which is what the negation got right.
WriteLn (1 <= 2, ' ', 2 <= 2, ' ', 3 <= 2);
WriteLn (1 >= 2, ' ', 2 >= 2, ' ', 3 >= 2);
WriteLn ('ab' <= 'abc', ' ', 'b' >= 'a');
```

```console
$ algc conformance/0208-nan-is-not-ordered.a24
NaN
false false
false false
false false
false false
false false false
true
Infinity -Infinity
true true true
false false
true true false
false true true
true true
```

**The fourth structural protocol**, beside `Contains`, `ToString` [CLS-009]
and `Elements` [TYP-011]; subscripting [TYP-010] is the fifth. A name and a
shape: `Compare` taking one argument. There is no declaration keyword and no
precedence question, because `<` already has a precedence [EXP-001].

**Ordering costs nothing that equality would.** It touches no hash and no
membership, so unlike [VAL-013]'s coupling of `=` with `in` there is no second
protocol that must move with it. That is why this is settled and equality is
not.

**`Sort` does NOT ask `Compare`** [COL-013], and the asymmetry is forced
rather than chosen. The interpreter delegates `Sort` to the host's, and the
values it passes are `ObjInstance` — the *compiler's* class, not the program's —
so the host would look for `Compare` there and never find it. Answering compiled
and refusing interpreted is the divergence the corpus exists to catch, so
neither does it. Sorting by `Compare` wants an interpreter inside
`ObjCollection` and is a piece of work of its own.

**`Sort` uses this ordering for TEXT** [COL-013], rather than a second one
that happens to agree. It compared with `strcmp`, which stops at an embedded
zero a String is entitled to hold and which orders bytes rather than
characters.

    unit         Evaluate Binary Greater Left Not Number

##### conformance/0166-text-is-ordered.a24

```algol24
// Numbers and Chars still order as they did.

WriteLn (1 < 2);
WriteLn (1.5 >= 1.5);
WriteLn ('a' < 'b');

// Strings now do.
WriteLn ('ab' < 'cd');
WriteLn ('cd' < 'ab');
WriteLn ('ab' <= 'ab');
WriteLn ('' < 'a');

// A prefix sorts before what extends it.
WriteLn ('ab' < 'abc');
WriteLn ('abc' > 'ab');

// A Char and a String compare as TEXT, and are EQUAL where the text is the
// same [VAL-010] -- so the pair sits in one order with no exception to it.
WriteLn ('a' < 'ab');
WriteLn ('ab' > 'a');
WriteLn (Str ('a') < 'b');

// By code point, so case is not folded: 'Z' is 90 and 'a' is 97.
WriteLn ('Z' < 'a');

// CODE POINTS, NOT BYTES.  'è' and 'é' are C3 A8 and C3 A9 in UTF-8: they
// share a lead byte, so comparing bytes would call them EQUAL while Ord
// answers 232 and 233 -- the language disagreeing with itself about order.
WriteLn (Ord ('è'), ' ', Ord ('é'));
WriteLn ('è' < 'é');
WriteLn ('é' <= 'è');

// Sort uses this same ordering [COL-013], not a second one that agrees.
var Names := ['pear', 'Apple', 'banana', 'apple'];
Names.Sort ();
WriteLn (Names);

var Accents := ['é', 'e', 'è', 'z'];
Accents.Sort ();
WriteLn (Accents);

// Mixing text with numbers is still refused.
try
    WriteLn ('ab' < 1);
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0166-text-is-ordered.a24
true
true
true
true
false
true
true
true
true
true
true
true
true
232 233
true
false
[Apple, apple, banana, pear]
[e, z, è, é]
Operands must be numbers.
```

##### conformance/0170-a-class-that-orders.a24

```algol24
class Money;
var Cents : Integer;
begin
    constructor Init (C : Integer); begin this.Cents := C; end

    function Compare (Other : Money) : Integer; begin Exit Cents - Other.Cents; end
    function ToString () : String;              begin Exit Str (Cents); end
end

var A := Money (100);
var B := Money (200);

WriteLn (A < B, ' ', A > B, ' ', A <= B, ' ', A >= B);
WriteLn (A < A, ' ', A <= A, ' ', A >= A);

// EQUALITY IS UNTOUCHED and stays identity [VAL-011].  Ordering needs no
// hash and no membership, which is exactly why it is settled where equality is
// not: '=' is coupled to 'in' by [VAL-013], and a second protocol would have to
// move with it.
WriteLn (Money (100) = Money (100));
WriteLn (A = A);
WriteLn (Money (100) in [A]);

// Sort does NOT ask Compare, and the asymmetry is forced rather than chosen:
// the interpreter delegates Sort to the host's, whose values are the compiler's
// own instances and not the program's.  Answering compiled while refusing
// interpreted is the divergence this corpus exists to catch.
var L := [Money (300), Money (100)];
try
    L.Sort ();
except
    on e : String do WriteLn (e);
end

// A class without Compare does not order.
class Plain;
begin
    constructor Init (); begin end
end

try WriteLn (Plain () < Plain ()); except on e : String do WriteLn (e); end

// A protocol is a name AND a shape: 'Compare' taking no argument is not it.
class WrongShape;
begin
    constructor Init (); begin end
    function Compare () : Integer; begin Exit 0; end
end

try WriteLn (WrongShape () < WrongShape ()); except on e : String do WriteLn (e); end

// Compare must answer a number.
class BadAnswer;
begin
    constructor Init (); begin end
    function Compare (Other : Any) : Any; begin Exit 'soon'; end
end

try WriteLn (BadAnswer () < BadAnswer ()); except on e : String do WriteLn (e); end
```

```console
$ algc conformance/0170-a-class-that-orders.a24
true false true false
false true true
false
true
false
Can only sort numbers against numbers, or text against text.
Operands must be numbers.
Operands must be numbers.
Compare must answer an Integer.
```

> Ordering text used to mean comparing it character by character, which is what
> `compiler/CEmitter.a24`'s `TextLess` did — a function the compiler wrote for
> itself because the language provided no operator. It is gone.

---

## 8. Declarations and scope

### 8.1 Blocks

**[DCL-001]**  A block is `begin` … `end` and introduces a scope. A name
declared inside it is not visible after it: reading one is `Undefined variable
'X'.`

##### conformance/0039-blocks-and-scope.a24

```algol24
var Outer := 1;

begin
    // DCL-002: a block sees every name of the scopes enclosing it.
    WriteLn (Outer);

    var Inner := 2;
    WriteLn (Inner);
end

// DCL-008: a loop variable belongs to the loop, in both forms.
for var I := 0; I < 2; I := I + 1 do WriteLn (I);
for var E in [7] do WriteLn (E);

// DCL-001: a name declared inside a block is not visible after it.  This is a
// RUNTIME error, which is why the lines above have already printed.
WriteLn (Inner);
```

```console
$ algc conformance/0039-blocks-and-scope.a24
1
2
0
1
7
Uncaught: Undefined variable 'Inner'.
exit: 70
```

**[DCL-002]**  A block sees every name of the scopes enclosing it.

    unit         Resolve One Hop
    unit         Resolve Two Hops
    conformance  0039-blocks-and-scope.a24

### 8.2 Shadowing

**[DCL-003]**  A declaration shadows an outer one of the same name for the rest
of its scope. The outer binding is untouched and reappears when the scope ends.

    unit         Resolve Same Level

**Shadowing hides the outer TYPE as well as the outer value.** A parameter, a
local, a `for … in` variable or a handler's name written without a type is
untyped, whatever an outer variable of the name was deduced to be. Each was
typed as the outer one where its own type was not known, so a unit's loop over
`O` was refused for a `var O := 'text';` in the file that used it.

##### conformance/0271-an-untyped-name-hides-an-outer-type.a24

```algol24
class Thing;
public:
    var N : Integer := 1;
begin
end

// A String, and none of the names below is this one.
var O := 'text';

function Looped (All : List) : Thing;
begin
    for var O in All do
        if O.N = 1 then Exit O;

    Exit Nil;
end

function Passed (O) : Thing;
begin
    Exit O;
end

function Held (Given) : Thing;
begin
    var O;

    O := Given;

    Exit O;
end

function Caught () : Thing;
begin
    try
        raise Thing ();
    except
        on O : Thing do Exit O;
    end

    Exit Nil;
end

WriteLn (Looped ([Thing ()]).N);
WriteLn (Passed (Thing ()).N);
WriteLn (Held (Thing ()).N);
WriteLn (Caught ().N);

// The outer one is untouched, and still a String.
var Kept : String := O;
WriteLn (Kept);
```

```console
$ algc conformance/0271-an-untyped-name-hides-an-outer-type.a24
1
1
1
1
text
```

##### conformance/0040-shadowing.a24

```algol24
procedure ShadowsAVar ();
var X : Integer := 1;
begin
    begin
        // DCL-003: the inner declaration shadows the outer for the rest of its
        // scope.  The outer binding is untouched.
        var X := 2;
        WriteLn (X);

        X := 3;
        WriteLn (X);
    end

    WriteLn (X);
end

procedure ShadowsAConst ();
const K := 10;
begin
    begin
        // DCL-004: a var may shadow a const.  The inner name is an ordinary
        // variable and may be assigned.
        var K := 20;
        K := 30;
        WriteLn (K);
    end

    // The outer constant is unaffected.
    WriteLn (K);
end

ShadowsAVar ();
ShadowsAConst ();
```

```console
$ algc conformance/0040-shadowing.a24
2
3
1
30
10
```

**[DCL-004]**  A `var` may shadow a `const`. The inner name is an ordinary
variable and may be assigned; the outer constant is unaffected.

    conformance  0040-shadowing.a24

### 8.3 Declaration and use

**[DCL-005]**  A local may not be read in its own initializer. `var X := X;`
inside a block is refused with `Can't read local variable in its own
initializer.`, even where an outer `X` exists.

    unit         Resolve Local Variable Is Own Initializer

##### refusals/0015-own-initializer.a24

```algol24
var X := 1;

begin
    var X := X;
    WriteLn (X);
end
```

```console
$ algc refusals/0015-own-initializer.a24
[ERROR] refusals/0015-own-initializer.a24: Can't read local variable in its own initializer.
[ERROR] 4 |     var X := X;
[ERROR]   |              ^
Uncaught: Can't read local variable in its own initializer.
exit: 70
```

**[DCL-006]**  A **function or class** declared at the top level of a file is
visible throughout that file, wherever it is written. A call may precede the
declaration, so a program may be organized from the top down.

**A class is declared in two phases**, which is what C gets from a header:
every top-level class name is bound to an empty class before anything runs, and
each is *filled in* — the same object, never replaced — when its declaration is
reached. A subclass written above its parent therefore ends up holding the
finished parent.

**Binding the name is not enough**, and it looks as though it were. With only
the name bound, `var D := Dog ();` above the declaration built from an *empty*
class: an object that answered `D is Dog` and had none of Dog's methods. A
silent wrong answer, and worse than the `Undefined variable` it replaced. The
class is built during the hoist, not merely named.

**A class inheriting from something that is not a top-level class *of this
file* is left where it stands**, and that is what keeps [CLS-014] reachable: at
hoist time a `var` has no value yet, so evaluating it would say `Undefined
variable` in place of `'X' is not a class.`

**A parent from a module is one of those**, which is where the limit of
hoisting shows: a module runs at its `uses` [INI-003], so a class inheriting
across a module boundary is built where its declaration stands and the import
has to come first. Written above the `uses`, it is `Undefined variable 'Shape'.`
— a fact about when the name is bound, not about inheritance.

Hoisting made an inheritance **cycle** reachable for the first time — a class
could not previously be declared above its parent at all — so [CLS-013]'s check
grew from a self-reference to a cycle.

##### conformance/0122-functions-are-hoisted.a24

```algol24
WriteLn (Greet ());
WriteLn (Total (2, 3));

function Greet ();          begin Exit 'called from above'; end
function Total (A, B);      begin Exit A + B; end

// A class written below is usable above it.
var D := Dog ();
WriteLn (D is Dog);
WriteLn (D.Speak ());

class Dog;
begin
    constructor Init (); begin end
    function Speak (); begin Exit 'woof'; end
end

// A class may INHERIT from one written below it, which is the case that
// makes hoisting more than binding a name: the parent is bound as an empty
// shell and FILLED IN where its declaration stands, so the child holds the
// finished class because it is the same object.
class Puppy (Hound);
begin
    constructor Init (); begin end
end

class Hound;
begin
    constructor Init (); begin end
    function Speak (); begin Exit 'bay'; end
end

WriteLn (Puppy () is Hound);
WriteLn (Puppy ().Speak ());

// A VARIABLE is not hoisted: its initializer runs in order, and a name read
// before that has no value to give, and is an error rather than nil.
var Ready := 'declared in order';
WriteLn (Ready);
```

```console
$ algc conformance/0122-functions-are-hoisted.a24
called from above
5
true
woof
true
bay
declared in order
```

##### conformance/0146-inherit-across-a-module.a24

```algol24
uses 'modules/Shape';

WriteLn ('root, after the import');

class Circle (Shape);
begin
    constructor Init (); begin end
end

WriteLn (Circle ().Name ());
WriteLn (Circle () is Shape);

// A class of this file may still be inherited from either side of its own
// declaration, which is what hoisting is for.
class Puppy (Hound);
begin
    constructor Init (); begin end
end

class Hound;
begin
    constructor Init (); begin end
    function Name (); begin Exit 'hound'; end
end

WriteLn (Puppy ().Name ());
```

```console
$ algc conformance/0146-inherit-across-a-module.a24
  Shape body
root, after the import
shape
true
hound
```

##### conformance/0147-inherit-before-the-import.a24

```algol24
WriteLn ('root, before the import');

class Circle (Shape);
begin
    constructor Init (); begin end
end

uses 'modules/Shape';

WriteLn (Circle ().Name ());
```

```console
$ algc conformance/0147-inherit-before-the-import.a24
root, before the import
Uncaught: Undefined variable 'Shape'.
exit: 70
```

##### refusals/0046-inherit-from-a-non-class.a24

```algol24
var X := 1;

class C (X);
begin
end
```

```console
$ algc refusals/0046-inherit-from-a-non-class.a24
Uncaught: 'X' is not a class.
exit: 70
```

**[DCL-016]**  A **variable or constant** is not visible before its declaration
has run. Its initializer is an expression evaluated in order [VAR-014], and a
name read before that has no value to give — so it is an error, not `nil`.

The split is deliberate. A function or class declaration is complete as soon
as it is read and has nothing to execute; a `var` has an initializer whose
effects belong at the point it is written. Hoisting the first is what lets a
file be read top-down; hoisting the second would silently substitute `nil` for a
value that does not exist yet.

##### conformance/0044-variables-are-not-hoisted.a24

```algol24
var Ready := 'declared';
WriteLn (Ready);

// A function IS visible above its declaration, and so is a class -- and a
// function called from up here reads the variables that exist WHEN IT RUNS,
// not the ones that existed where it was written.
WriteLn (Ahead ());
WriteLn (Thing ().ClassName);

function Ahead (); begin Exit Ready; end
class Thing; begin end

// Writing to a name does not bind it either: a variable is bound by its
// declaration, so this is the same error a read gets.
try
    Absent := 5;
except
    on e : String do WriteLn (e);
end

var Absent := 1;

// A variable is not visible before its declaration has run.  Its initializer
// is an expression evaluated in order, and a name read before that has no
// value to give -- so this is an error, not nil.
WriteLn (Later);

var Later := 7;
```

```console
$ algc conformance/0044-variables-are-not-hoisted.a24
declared
declared
Thing
Undefined variable 'Absent'.
Uncaught: Undefined variable 'Later'.
exit: 70
```

##### refusals/0033-a-variable-is-not-hoisted.a24

```algol24
WriteLn (Later);

var Later := 7;
```

```console
$ algc refusals/0033-a-variable-is-not-hoisted.a24
Uncaught: Undefined variable 'Later'.
exit: 70
```

**[DCL-007]**  A free name in a function body is resolved **when the body runs**,
not where it is written. Two functions may therefore call each other, provided
neither is called before both declarations have run.

##### conformance/0041-mutual-recursion.a24

```algol24
function IsEven (N);
begin
    if N = 0 then Exit True;
    Exit IsOdd (N - 1);
end

function IsOdd (N);
begin
    if N = 0 then Exit False;
    Exit IsEven (N - 1);
end

WriteLn (IsEven (4));
WriteLn (IsEven (7));
WriteLn (IsOdd (7));
```

```console
$ algc conformance/0041-mutual-recursion.a24
true
false
true
```

> This is why mutual recursion works even under the current implementation,
> where [DCL-006] does not: the *call* inside a body is resolved late, so only a
> call at the top level, above the declaration, meets the missing binding.

**A NESTED subprogram is resolved the same way**, which is worth its own case
because the two back ends had to be taught it. A top-level subprogram is
reachable from inside its own body by being a global, bound before any body
runs; a nested one is a local, and a local bound *after* its body is emitted
is in no capture list — so a nested subprogram could not call itself, and in
the C back end could not call a sibling either. `prism` reported the first of
those. The rule needs no qualification: a nested subprogram's name is
available to its own body and to its siblings' bodies, whichever order they
are written in.

##### conformance/0233-a-nested-subprogram-is-hoisted.a24

```algol24
// DCL-007: a free name in a body is resolved when the body RUNS, so a nested
// subprogram's own name is available to it -- and to its siblings, whichever
// order they are written in.  That is the hoisting a top-level subprogram
// gets for free by being a global [0044].
function Count (N : Integer) : Integer;
begin
    function Down (K : Integer) : Integer;
    begin
        if K = 0 then Exit 0;

        Exit 1 + Down (K - 1);
    end

    Exit Down (N);
end

// A sibling declared ABOVE, which has always worked, beside one declared
// BELOW -- the direction that needs the hoisting rather than mere ordering.
function Both (N : Integer) : Integer;
begin
    function Doubled (K : Integer) : Integer; begin Exit Later (K) * 2; end
    function Later   (K : Integer) : Integer; begin Exit K + 1; end

    Exit Doubled (N);
end

// Mutual recursion, which is the same rule asked of two names at once.
function EvenAt (N : Integer) : Boolean;
begin
    function Even? (K : Integer) : Boolean;
    begin
        if K = 0 then Exit True;

        Exit Odd? (K - 1);
    end

    function Odd? (K : Integer) : Boolean;
    begin
        if K = 0 then Exit False;

        Exit Even? (K - 1);
    end

    Exit Even? (N);
end

// And two deep, where the inner one's own name has to reach past a frame.
function Deeply (N : Integer) : Integer;
begin
    function Middle (K : Integer) : Integer;
    begin
        function Inner (J : Integer) : Integer;
        begin
            if J = 0 then Exit 0;

            Exit 1 + Inner (J - 1);
        end

        Exit Inner (K);
    end

    Exit Middle (N);
end

WriteLn (Count (3));
WriteLn (Both (3));
WriteLn (EvenAt (4));
WriteLn (EvenAt (5));
WriteLn (Deeply (6));
```

```console
$ algc conformance/0233-a-nested-subprogram-is-hoisted.a24
3
8
true
false
6
```

### 8.4 Loop variables

**[DCL-008]**  A variable declared in a `for` header belongs to the loop, in
both forms, and is not visible after it ends.

For the counted form this follows from [DCL-001] rather than being a rule of its
own: `for` **desugars into a block** holding the initializer and a `while`, so
the variable is scoped because it is inside a block.

The two forms part on **lifetime**, which is a different question from scope.
The counted variable is **one variable for the whole loop**: the program
declares it in the header and the header steps it, so each pass reads what the
one before it left. The `for … in` variable is **a fresh variable on each
pass**, as the locals its body declares already are, because nothing carries
over — it is handed the next element rather than stepped.

Only a subprogram declared in the body can tell the two apart, which is what
makes the distinction worth writing down. One made on a given pass of a
`for … in` keeps that pass's element, by [FUN-009]'s capture by reference over a
variable that pass alone has; one made inside a counted `for` shares the single
variable with every other pass, and so reads whatever the loop finally left in
it.

    unit         Parse For Statement
    conformance  0039-blocks-and-scope.a24

##### conformance/0253-a-walk-hands-over-a-fresh-variable.a24

```algol24
// The `for ... in` variable is the pass's own, so a subprogram made on one
// pass keeps that pass's element -- exactly as it keeps a local the body
// declared, which is the comparison the first line draws.
var Made := List ();

for var N in [1, 2, 3] do
begin
    var Held := N;

    procedure Shows ();
    begin
        Write (Str (Held) + Str (N) + ' ');
    end

    Made.Add (Shows);
end

for var Each in Made do Each ();
WriteLn ('');

// The counted variable is ONE variable for the whole loop, so every
// subprogram made in the body shares it and reads what the loop left.
var Counted := List ();

for var I : Integer := 0; I < 3; I := I + 1 do
begin
    procedure Tells ();
    begin
        Write (Str (I) + ' ');
    end

    Counted.Add (Tells);
end

for var Each in Counted do Each ();
WriteLn ('');
```

```console
$ algc conformance/0253-a-walk-hands-over-a-fresh-variable.a24
11 22 33 
3 3 3 
```

### 8.5 this and super

**[DCL-009]**  `this` outside a class is refused with `Can't use 'this' outside a
class.`

    unit         This Is Never Caught

##### refusals/0016-this-outside-a-class.a24

```algol24
// DCL-009: `this` means the receiver of the method it is written in, so it has
// no meaning at the top level of a program and the Resolver refuses it there.
WriteLn (this.Name);
```

```console
$ algc refusals/0016-this-outside-a-class.a24
[ERROR] refusals/0016-this-outside-a-class.a24: Can't use 'this' outside a class.
[ERROR] 3 | WriteLn (this.Name);
[ERROR]   |          ^^^^
Uncaught: Can't use 'this' outside a class.
exit: 70
```

**[DCL-010]**  `super` outside a class is refused with `Can't use 'super'
outside a class.`, and inside a class having no superclass with `Can't use
'super' in a class with no superclass.`

##### refusals/0017-super-outside-a-class.a24

```algol24
// DCL-010: `super` reaches the superclass of the class whose method it is
// written in, so outside a class there is nothing for it to reach.
super.Draw ();
```

```console
$ algc refusals/0017-super-outside-a-class.a24
[ERROR] refusals/0017-super-outside-a-class.a24: Can't use 'super' outside a class.
[ERROR] 3 | super.Draw ();
[ERROR]   | ^^^^^
Uncaught: Can't use 'super' outside a class.
exit: 70
```

##### refusals/0018-super-with-no-superclass.a24

```algol24
class Lonely;
begin
    procedure Attempt ();
    begin
        super.Something ();
    end
end

Lonely ().Attempt ();
```

```console
$ algc refusals/0018-super-with-no-superclass.a24
[ERROR] refusals/0018-super-with-no-superclass.a24: Can't use 'super' in a class with no superclass.
[ERROR] 5 |         super.Something ();
[ERROR]   |         ^^^^^
Uncaught: Can't use 'super' in a class with no superclass.
exit: 70
```

### 8.6 Visibility

**[DCL-011]**  `private:` and `public:` are section markers within a class or
object, each governing the members that follow it. A member declared under no
marker is public.

    unit         A Public Member Is Reachable From Outside
    unit         A Private Field Is Not Readable From Outside

##### conformance/0042-visibility.a24

```algol24
class Counter;
private:
var Count : Integer;
public:
var Name : String;

begin
    constructor Init (N);
    begin
        this.Count := 0;
        this.Name  := N;
    end

    // DCL-012: the body starts public however the header ended.  The header
    // above closed under 'public:', and this method is reachable regardless.
    procedure Bump (); begin this.Count := this.Count + 1; end

    function Value (); begin Exit this.Count; end

    // DCL-013: privacy belongs to the CLASS, not to the object -- a method may
    // reach the private members of another instance of its own class.
    function Total (Other : Counter);
    begin
        Exit this.Count + Other.Count;
    end
end

var A := Counter ('a');
var B := Counter ('b');

A.Bump ();
A.Bump ();
B.Bump ();

// DCL-011: a public member is reachable from outside.
WriteLn (A.Name);
WriteLn (A.Value ());

WriteLn (A.Total (B));
```

```console
$ algc conformance/0042-visibility.a24
a
2
3
```

##### refusals/0019-private-through-a-typed-receiver.a24

```algol24
class Counter;
private:
var Count : Integer;
public:
begin
    constructor Init (); begin this.Count := 0; end
end

var C : Counter := Counter ();
WriteLn (C.Count);
```

```console
$ algc refusals/0019-private-through-a-typed-receiver.a24
Uncaught: 'Count' is private to Counter.
exit: 70
```

**[DCL-012]**  The body starts public however the header ended. A `private:` in
the header does not carry across `begin`.

    unit         The Body Starts Public However The Header Ended
    conformance  0042-visibility.a24

**[DCL-013]**  Privacy belongs to the **class**, not to the object. A method may
reach the private members of another instance of its own class.

    unit         Another Instance Of The Same Class Reaches Its Privates
    conformance  0042-visibility.a24

**[DCL-014]**  A subclass does not reach what its parent hid. Reading a parent's
private member through a receiver declared as the parent is refused with
`'N' is private to P.`

    unit         A Subclass Does Not Reach What Its Parent Hid

##### refusals/0020-subclass-does-not-reach-what-a-parent-hid.a24

```algol24
class Parent;
private:
var Secret : Integer;
public:
begin
    constructor Init (); begin this.Secret := 1; end
end

class Child (Parent);
begin
    function Peek (P : Parent); begin Exit P.Secret; end
end

WriteLn (Child ().Peek (Parent ()));
```

```console
$ algc refusals/0020-subclass-does-not-reach-what-a-parent-hid.a24
Uncaught: 'Secret' is private to Parent.
exit: 70
```

**[DCL-015]**  **`private:` is advisory.** It is checked **statically, and
only where the receiver's type is known**. Reached through a receiver declared
`Any`, or through a bare name inside a method — which resolves through `this`,
and `this` has no type — a private member is readable and writable from
anywhere.

```
var C : Any := Counter ();
WriteLn (C.Count);        // the private field, read
C.Count := 99;            // and written
```

This is normative: `private:` states an intention and buys a diagnostic wherever
types are written down. It is **not** a boundary, and a program must not rely on
it as one. Both processors agree, so it is a property of the language rather
than of one implementation.

**The guarantee is therefore strongest exactly where it is least needed** —
in well-annotated code — and absent from the code most likely to be reaching
somewhere it should not. That is an honest description of a checker in a
gradually typed language, not an accident.

`as` becoming a checked conversion [VAL-007] does not close this. Member
access is not one of the assignment contexts [VAR-017], so nothing obliges a
receiver to be narrowed before it is read through.

    unit         A Private Member Is Caught Through A Declared Receiver

##### conformance/0043-visibility-is-advisory.a24

```algol24
class Counter;
private:
var Count : Integer;
public:
begin
    constructor Init (); begin this.Count := 5; end
end

// Through a receiver declared Any, the static check cannot see the type, and
// the private field is readable...
var C : Any := Counter ();
WriteLn (C.Count);

// ... and writable.
C.Count := 99;
WriteLn (C.Count);
```

```console
$ algc conformance/0043-visibility-is-advisory.a24
5
99
```

---

## 9. Expressions

### 9.1 Precedence and associativity

**[EXP-001]**  Operators bind in this order, tightest first:

| | Operators |
| --- | --- |
| 1 | `f(…)` call · `a[i]` subscript · `a.b` property |
| 2 | `-` unary · `~` · `not` · `as` |
| 3 | `*` · `/` · `div` · `mod` · `<<` · `>>` |
| 4 | `+` · `-` |
| 5 | `&` |
| 6 | `^` |
| 7 | `\|` |
| 8 | `<` · `<=` · `>` · `>=` · `in` · `is` |
| 9 | `=` · `<>` |
| 10 | `and` |
| 11 | `or` |
| 12 | `:=` |

**The bitwise three sit between arithmetic and comparison** [EXP-023], so
`Flags & Mask = 0` means `(Flags & Mask) = 0`. C binds `&` looser than `==`,
which is widely held to be a mistake and carries a warning in every modern C;
putting them here is what avoids inheriting it. `&` over `^` over `|` keeps the
part of C's ordering nobody disputes.

**The shifts sit with the multiplicatives, which is a departure** from C and
from Python, where they bind below `+` and `-`. The reason is that `1 << N - 1`
is a mask in practice: tight shifts give `(1 << N) - 1`, where the looser
reading gives `1 << (N - 1)` and is almost never what was meant. They share the
level rather than taking one of their own, so `8 >> 1 * 2` is `(8 >> 1) * 2`,
left to right as [EXP-002] has it.

    unit         Parse Term Plus
    unit         Parse Factor Star

##### conformance/0045-precedence.a24

```algol24
WriteLn (1 + 2 * 3);           // * over +
WriteLn ((1 + 2) * 3);         // parentheses override
WriteLn (-2 * 3);              // unary over *
WriteLn (1 + 1 = 2);           // + over =
WriteLn (1 < 2 = True);        // < over =
WriteLn (not True and False);  // not over and
WriteLn (True or False and False);   // and over or
WriteLn (False and True or True);    // and over or, the other way

// The bitwise three bind tighter than a comparison and looser than arithmetic,
// and '&' over '^' over '|' [EXP-023].
WriteLn (1 | 2 & 3);           // & over |
WriteLn (6 ^ 3 & 1);           // & over ^
WriteLn (7 & 3 = 3);           // & over =, which is the C mistake avoided
WriteLn (1 << 2 + 1);          // << over +, so a mask reads as one
WriteLn (~0 & 5);              // unary ~ over &

// 'div' and 'mod' are on the level '*' and '/' are on, which this table did
// not say until it was measured.  Tighter than '+', and sharing the level
// rather than taking one of their own.
WriteLn (1 + 8 div 2);
WriteLn (8 div 2 * 2);
WriteLn (1 + 7 mod 4);
WriteLn (2 * 7 mod 4);

// EXP-002: one level is left-associative.  Right-associative, these would be
// 11 and 18.
WriteLn (10 - 2 - 3);
WriteLn (12 / 2 / 3);
```

```console
$ algc conformance/0045-precedence.a24
7
9
-6
true
true
false
true
true
3
7
true
5
5
5
8
4
2
5
2.0
```

> `1 + 2 * 3` is 7, `-2 * 3` is -6, `not True and False` is false,
> `True or False and False` is true, and `False = False and False` is false.
> Each distinguishes its pair. Verified.
>
> `1 + 8 div 2` is 5 rather than 4, and `8 div 2 * 2` is 8 rather than 2 — so
> `div` binds tighter than `+` and shares a level with `*` rather than taking
> one above it. `mod` answers the same way on both counts.
>
> `1 | 2 & 3` is 3 rather than 1, `6 ^ 3 & 1` is 7 rather than 1, `7 & 3 = 3` is
> true rather than `7 & False`, `1 << 2 + 1` is 5 rather than 8, and `~0 & 5` is
> 5 rather than `~(0 & 5)` which would be -1. Each distinguishes its pair.

**[EXP-002]**  Binary operators of one level are left-associative:
`10 - 2 - 3` is 5 and `12 / 2 / 3` is 2.

    conformance  0045-precedence.a24

**[EXP-003]**  `as` binds **tightly**, at the level of unary `-` and `not`. It
applies to the operand beside it and to nothing further: `A and B as C` is
`A and (B as C)`, and `A as Integer > 3` is `(A as Integer) > 3`.

The binding stopped being cosmetic when `as` became a checked conversion
[VAL-007]. Under the old reading `False and 5 as Integer` was
`(False and 5) as Integer` — a Boolean cast to Integer, which raises. It is now
`False and (5 as Integer)`, which is `False`.

##### conformance/0118-as-binds-tightly.a24

```algol24
var A : Any := 5;

// Under the old precedence this did not parse at all: the cast consumed the
// expression and the comparison had nothing to attach to.
WriteLn (A as Integer > 3);
WriteLn (A as Integer + 1);

// The line that distinguishes the two readings now that a cast is checked.
// 'and' yields its LEFT operand when that is falsey, so the old reading was
// '(False and 5) as Integer' -- a Boolean cast to Integer, which raises.  The
// new one casts 5, which is already an Integer, and the conjunction is False.
WriteLn (False and 5 as Integer);

// And the ordinary case: the cast applies to B, not to the conjunction.
WriteLn (True and A as Integer);
```

```console
$ algc conformance/0118-as-binds-tightly.a24
true
6
false
5
```

### 9.2 Arithmetic

**[EXP-004]**  Integer arithmetic yields an Integer — **except `/`**, which is
real division and always answers a Double: `7 / 2` is 3.5, `-7 / 2` is -3.5,
and `4 / 2` is `2.0` rather than `2`.

**`/` means one thing.** It used to mean two — truncating division on two
Integers and real division as soon as a Double reached it — so `X / Y` could
not be read where `X` was declared `Any`, and an edit far from the division
could silently change which operation it was. A symbol whose meaning depends on
the run-time types of its operands is the one thing arithmetic cannot afford to
have.

**Truncation did not go anywhere; it got a name.** `div` [EXP-018] and `mod`
[EXP-021] are the Integer pair, they refuse a Double rather than converting
it, and they are the only operators that raise on a zero divisor. A program
that means integer division now says so.

    unit         Evaluate Binary Slash

##### conformance/0046-arithmetic.a24

```algol24
// EXP-004: Integer arithmetic yields an Integer -- EXCEPT '/', which is real
// division and answers a Double however it is reached.
WriteLn (7 * 2);
WriteLn (7 - 2);
WriteLn (7 / 2);
WriteLn (-7 / 2);

// It divides exactly, so a result with no fraction is a Double all the same.
WriteLn (4 / 2);
WriteLn (4 / 2 is Double);

// 'div' and 'mod' are how a program asks for the Integer pair [EXP-018],
// [EXP-021].
WriteLn (7 div 2);
WriteLn (7 mod 2);

// EXP-005: a Double on either side promotes the operation and the result.
WriteLn (7.0 / 2);
WriteLn (7 / 2.0);
WriteLn (1 + 2.0);
WriteLn (2.0 * 3);
WriteLn ((1 + 2.0) is Double);
```

```console
$ algc conformance/0046-arithmetic.a24
14
5
3.5
-3.5
2.0
true
3
1
3.5
3.5
3.0
6.0
true
```

**[EXP-005]**  A Double on either side promotes the operation and the result:
`7.0 / 2` and `7 / 2.0` are both 3.5, and `1 + 2.0` is `3.0`.

    unit         Evaluate Binary Plus Mixed
    conformance  0046-arithmetic.a24

**[EXP-006]**  **Division by zero is not an error for `/`.** It yields
`Infinity`, `-Infinity` or `NaN`, and the program continues. `div` and `mod`
raise `Division by zero.`

Which of the two happens is decided by the **operator**, not by the types that
reached it. `/` is real division [EXP-004], so IEEE 754 answers it and there is
nothing to fault; `div` and `mod` take Integers only, and there is no integer
infinity for them to return.

This used to depend on the operands instead — `1 / 0` raised where `1.0 / 0`
did not — so [EXP-005] promoting an Integer the moment it met a Double could
move a division from one category to the other from far away. The rule now
reads off the symbol, which is the thing the programmer wrote.

##### conformance/0047-division-by-zero.a24

```algol24
// '/' is real division [EXP-004], so a zero divisor is a value rather than a
// fault -- and it does not matter which types reached it.
WriteLn (1.0 / 0);
WriteLn (-1.0 / 0);
WriteLn (0.0 / 0);
WriteLn (1 / 0);
WriteLn (-1 / 0);
WriteLn (0 / 0);

// 'div' and 'mod' are the ones that raise, because they are the ones whose
// operands really are Integers.
try
    WriteLn (1 div 0);
except
    on e : String do WriteLn (e);
end

try
    WriteLn (1 mod 0);
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0047-division-by-zero.a24
Infinity
-Infinity
NaN
Infinity
-Infinity
NaN
Division by zero.
Division by zero.
```

**[EXP-007]**  Integer arithmetic never overflows: a result too large for the
machine's width grows to hold it [LEX-018].

**A Double does not**, and the asymmetry is deliberate. A Double follows IEEE
754, so `1.0 / 0` is `Infinity` [EXP-006] rather than an error and precision is
lost silently past 2⁵³. An Integer is exact and unbounded; a Double is
approximate and bounded, and a program choosing between them is choosing
between those.

**A mixed expression is Double arithmetic** [EXP-005], so
`2147483647 + 1.0` is `2.147483648E9` — the Integer promotes to a Double and the
exactness goes with it.

    conformance  0041-integers-grow.a24
    conformance  0136-integer-range.a24

**[EXP-018]**  `A div B` is integer division. It truncates toward zero —
`7 div 2` is 3 and `-7 div 2` is -3 — and **refuses** anything that is not an
Integer, with `div expects Integers.` A zero divisor is `Division by zero.`

**It is the only spelling of truncation.** `/` is real division whatever it
divides [EXP-004], so a program that wants a quotient without a fraction has to
say `div`, and a reader who sees `div` knows what was meant without knowing the
types.

**Refusing a Double rather than truncating it.** A programmer writing `div` has
said the operands are Integers; if they are not, that is a mistake worth
reporting rather than a conversion worth performing silently.

**It grows with what it divides**, since an Integer is unbounded [LEX-018].

It binds as `*` and `/` do — a different operation, not a different
precedence, so `A + B div C` groups the way `A + B / C` does.

##### conformance/0155-integer-division.a24

```algol24
WriteLn (7 div 2);
WriteLn (-7 div 2);
WriteLn (7 div 2 is Integer);

// It binds as '*' and '/' do, so this groups as 'A + (B div C)'.
WriteLn (1 + 8 div 2);

// It grows with the Integer it divides [LEX-018].
WriteLn (9223372036854775807 * 2 div 2);

// A Double is REFUSED rather than truncated.  A programmer writing 'div' has
// said the operands are Integers, so a Double is a mistake worth reporting.
try
    WriteLn (7.0 div 2);
except
    on e : String do WriteLn (e);
end

try
    WriteLn (7 div 0);
except
    on e : String do WriteLn (e);
end

// '/' is real division [EXP-004], which is what leaves 'div' the one spelling
// of truncation.
WriteLn (7 / 2);
WriteLn (7.0 / 2);
```

```console
$ algc conformance/0155-integer-division.a24
3
-3
true
5
9223372036854775807
div expects Integers.
Division by zero.
3.5
3.5
```

**[EXP-021]**  `A mod B` is the remainder of `A div B`, and **its sign follows
the dividend**: `-7 mod 3` is -1 and `7 mod -3` is 1. It refuses anything that
is not an Integer, with `mod expects Integers.`, and a zero divisor is
`Division by zero.`

**It is `div`'s partner and takes `div`'s terms**, deliberately. The two are
one operation read two ways — `A = (A div B) * B + (A mod B)` holds for every
pair of Integers — so a rule the quotient obeys and the remainder does not
would be a rule about spelling rather than about arithmetic.

**The sign follows the dividend because the truncation does.** `div` truncates
toward zero [EXP-018], which fixes the remainder's sign; a `mod` that answered
a non-negative result would be describing a *flooring* division this language
does not have.

**It was a function until it was an operator.** `Mod(A, B)` was a built-in
[RT-011], which left `div` spelled as an operator and its partner spelled as a
call — an asymmetry with no argument behind it, since Turbo Pascal had `mod` as
an operator all along. The built-in was removed rather than kept beside the
operator, because two spellings of one operation is the thing the asymmetry was
already costing.

    unit         Evaluate Binary Mod

##### conformance/0185-integer-remainder.a24

```algol24
WriteLn (7 mod 3);
WriteLn (6 mod 3);
WriteLn (7 mod 3 is Integer);

// THE SIGN FOLLOWS THE DIVIDEND, which is what truncating toward zero makes
// it [EXP-018].
WriteLn (-7 mod 3);
WriteLn (7 mod -3);
WriteLn (-7 mod -3);

// It binds as '*' and 'div' do, so this groups as 'A + (B mod C)'.
WriteLn (1 + 8 mod 3);

// It grows with the Integer it divides [LEX-018].
WriteLn (9223372036854775807 * 2 mod 1000);

// 'div' and 'mod' are one operation read two ways.
var A := 17;
var B := 5;
WriteLn (A = (A div B) * B + (A mod B));

// A Double is REFUSED rather than truncated, on 'div's terms.
try
    WriteLn (7.0 mod 2);
except
    on e : String do WriteLn (e);
end

try
    WriteLn (7 mod 0);
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0185-integer-remainder.a24
1
0
true
-1
1
-1
3
614
true
mod expects Integers.
Division by zero.
```

**[EXP-008]**  `+` concatenates when **either** operand is text, converting the
other. `'ab' + 1` is `ab1`, `1 + 'ab'` is `1ab`, and `'a' + 'b'` — two Chars — is
the String `ab`.

A **`Char` mixed with a number** is refused: `'a' + 1` is `A Char and a number
cannot be added; use Succ or Str.` So is `'a' - 1`, with `use Pred.`

**A Char is an ordinal, so the mixed form reads two ways** — step the
character, or join it to the text `1` — and rather than pick one silently the
language makes the program say which: `Succ ('a')` [RT-020] for the step,
`Str ('a') + 1` for the join.

**It used to concatenate, and that quietly widened the Char.** `Str` is how a
Char becomes a String, which is why `Line ('{')` must be declared `Any`
[LEX-026] — yet `'a' + 1` and `Str ('a') + 1` both gave `a1`, so in this one
place the widening happened without being asked for and `Str` was decorative.
[VAR-004] specifies widening **to reach a written type**, at a declaration; `+`
in an expression was never that rule being applied.

**A String mixed with a number still concatenates.** A String is not an
ordinal, so `'ab' + 1` has only one reading and nothing to disambiguate.

    unit         Evaluate Binary Plus String
    conformance  0025-operators-widen.a24

##### conformance/0167-character-arithmetic.a24

```algol24
// The distance between two Chars, as an Integer.

WriteLn ('z' - 'a');
WriteLn ('a' - 'z');
WriteLn ('a' - 'a');

// Code points, so this is the same 232 and 233 that Ord answers.
WriteLn ('é' - 'è');

// Stepping, on a Char and on an Integer.
WriteLn (Succ ('a'), ' ', Pred ('b'));
WriteLn (Succ (5), ' ', Pred (5));
WriteLn (Succ ('è'));

// A CHAR MIXED WITH A NUMBER IS REFUSED.  A Char is an ordinal, so 'a' + 1
// reads two ways -- step the character, or join it to the text '1' -- and
// rather than pick one silently the language makes the program say which.
try WriteLn ('a' + 1); except on e : String do WriteLn (e); end
try WriteLn (1 + 'a'); except on e : String do WriteLn (e); end
try WriteLn ('a' - 1); except on e : String do WriteLn (e); end

// Str is how a Char widens, and now it means something: these two differ.
WriteLn (Str ('a') + 1);
WriteLn (Succ ('a'));

// A STRING mixed with a number still concatenates.  A String is not an
// ordinal, so it has only one reading and nothing to disambiguate.
WriteLn ('ab' + 1);
WriteLn (1 + 'ab');

// And two Chars still concatenate, which is what Turbo Pascal does.
WriteLn ('a' + 'b');

// Anything that is not an ordinal has no Succ.
try WriteLn (Succ (True));  except on e : String do WriteLn (e); end
try WriteLn (Succ ('ab'));  except on e : String do WriteLn (e); end
```

```console
$ algc conformance/0167-character-arithmetic.a24
25
-25
0
1
b a
6 4
é
A Char and a number cannot be added; use Succ or Str.
A Char and a number cannot be added; use Succ or Str.
A Char and a number cannot be subtracted; use Pred.
a1
b
ab1
1ab
ab
Succ failed: 'true' has no ordinal.
Succ failed: 'ab' has no ordinal.
```

**[EXP-019]**  `-` on **two Chars** answers the Integer distance between their
code points: `'z' - 'a'` is 25.

**The only arithmetic a Char takes**, and it is the one that cannot be read
two ways: subtracting two ordinals is a distance and nothing else. Stepping is
`Succ` and `Pred` [RT-020], joining is `Str` and `+` [EXP-008].

**Turbo Pascal has neither**, and this is a deliberate departure from it. TP
answers a distance with `Ord (X) - Ord (Y)`, which stays available and says the
same thing at greater length.

    conformance  0167-character-arithmetic.a24

**[EXP-020]**  A class may define `+`, `-`, `*`, `/`, `div` and `mod` for its
own instances, and the bitwise `&`, `|`, `^`, `<<` and `>>`, and the unary `-`
and `~`. The member is named for the operator, and
takes one argument — or **none**, which is what makes it the unary form.

```
class Money;
var Cents : Integer;
begin
    constructor Init (C : Integer); begin this.Cents := C; end

    operator + (Other : Money) : Money; begin Exit Money (Cents + Other.Cents); end
    operator * (N : Integer)   : Money; begin Exit Money (Cents * N); end
    operator - ()              : Money; begin Exit Money (-Cents); end
end
```

**A closed list, and the thing that closes it is [EXP-001].** An operator a
class may define has to have a precedence and an associativity, so the list is
exactly the operators the table already places — twelve of them now. It said
six until the bitwise operators arrived [EXP-023], [EXP-024]: the argument was
never that six was the right number but that the table had nowhere to put a
seventh, and adding three levels to it is what let the list grow. `operator =`
is still refused, with
`An operator must be one of + - * / div mod & | ^ ~ << >>.`

**`~` is the second unary one**, so `operator ~ ()` takes no parameter exactly
as `operator - ()` takes none, and arity is what tells them from their binary
namesakes.

**The LEFT operand decides**, as a receiver does everywhere else in this
language: `Money * 3` is a Money and `3 * Money` is `Operands must be numbers.`
An operator is a member, and a member is reached through the value on its left.

**Unary and binary are told apart by ARITY**, as the two forms of subscript
are [TYP-010]. `operator - (Other)` is subtraction and `operator - ()` is
negation; the language tells arities apart everywhere, so neither form needs a
word of its own.

**This is the one place a keyword was chosen over a protocol**, after six
protocols in a row. `Compare` [VAL-014], `Get` and `Put` are not *translations*
of operators — `Compare` yields four of them, `Get` and `Put` are two halves of
one — while a `Plus` method would be a pure synonym for `+`, a name added
without a concept. Where the name says something the symbol does not, the
protocol wins; here it would not.

**`not` and `:=` are not on the list, and `~` being on it is the contrast.**
`not` tests truthiness, which [VAL-008] defines for every value, so a type
overloading it lies about a language-wide property rather than defining its own
behavior. `~` claims nothing language-wide — there is no truthiness for bit
patterns — so the objection that keeps `not` off does not reach it. `:=` is outside
the mechanism entirely: dispatch is on values [FUN-013], and the left of an
assignment is a location.

**`div` and `mod` are both here**, and that is newer than this rule. `Mod` was
once a built-in function [RT-011] while `div` was an operator, so a class could
define one and never the other. Making `mod` an operator [EXP-021] closed the
gap, and a class that defines `div` can now define its partner.

##### conformance/0172-a-class-that-computes.a24

```algol24
class Money;
var Cents : Integer;
begin
    constructor Init (C : Integer); begin this.Cents := C; end

    operator + (Other : Money) : Money;   begin Exit Money (Cents + Other.Cents); end
    operator - (Other : Money) : Money;   begin Exit Money (Cents - Other.Cents); end
    operator * (N : Integer)   : Money;   begin Exit Money (Cents * N); end
    operator div (N : Integer) : Money;   begin Exit Money (Cents div N); end
    operator mod (N : Integer) : Money;   begin Exit Money (Cents mod N); end

    // UNARY, told apart from subtraction by ARITY -- as the two forms of
    // subscript are.  The language tells arities apart everywhere, so neither
    // form needs a word of its own.
    operator - ()              : Money;   begin Exit Money (-Cents); end

    function ToString () : String;        begin Exit Str (Cents); end
end

var A := Money (100);
var B := Money (250);

WriteLn (A + B);
WriteLn (B - A);
WriteLn (A * 3);
WriteLn (B div 5);
WriteLn (B mod 7);
WriteLn (-A);

// It composes with the other protocols: an operator answering an instance is
// an instance like any other.
WriteLn ((A + B) - A);

// The bitwise five and the unary '~', which the list could not hold while
// [EXP-001] had nowhere to put their precedence [EXP-023], [EXP-024].
class Flags;
var Bits : Integer;
begin
    constructor Init (B : Integer); begin this.Bits := B; end

    operator &  (Other : Flags) : Flags; begin Exit Flags (Bits & Other.Bits); end
    operator |  (Other : Flags) : Flags; begin Exit Flags (Bits | Other.Bits); end
    operator ^  (Other : Flags) : Flags; begin Exit Flags (Bits ^ Other.Bits); end
    operator << (By : Integer)  : Flags; begin Exit Flags (Bits << By); end
    operator >> (By : Integer)  : Flags; begin Exit Flags (Bits >> By); end

    // Unary, and told from nothing: '~' has no binary form to be confused
    // with, unlike '-'.
    operator ~  ()              : Flags; begin Exit Flags (~Bits); end

    function ToString () : String;       begin Exit 'Flags(' + Str (Bits) + ')'; end
end

var Twelve := Flags (12);
var Ten    := Flags (10);

WriteLn (Twelve & Ten);
WriteLn (Twelve | Ten);
WriteLn (Twelve ^ Ten);
WriteLn (Twelve << 2);
WriteLn (Twelve >> 2);
WriteLn (~Twelve);

// THE LEFT OPERAND DECIDES, as a receiver does everywhere else in this
// language.  An operator is a member, and a member is reached through the value
// on its left.
try
    WriteLn (3 * A);
except
    on e : String do WriteLn (e);
end

// A class defining no operator is unchanged.
class Plain;
begin
    constructor Init (); begin end
end

try
    WriteLn (Plain () + Plain ());
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0172-a-class-that-computes.a24
350
150
300
50
5
-100
250
Flags(8)
Flags(14)
Flags(6)
Flags(48)
Flags(3)
Flags(-13)
Operands must be numbers.
Operands must be two numbers, or two strings.
```

##### refusals/0172-an-operator-not-on-the-list.a24

```algol24
class Pair;
var Left, Right : Integer;

begin
    constructor Init (L : Integer, R : Integer); begin this.Left := L; this.Right := R; end

    operator = (Other : Pair) : Boolean; begin Exit Left = Other.Left; end
end
```

```console
$ algc refusals/0172-an-operator-not-on-the-list.a24
[ERROR] refusals/0172-an-operator-not-on-the-list.a24: An operator must be one of + - * / div mod & | ^ ~ << >>.
[ERROR] 7 |     operator = (Other : Pair) : Boolean; begin Exit Left = Other.Left; end
[ERROR]   |              ^
Uncaught: An operator must be one of + - * / div mod & | ^ ~ << >>.
exit: 70
```

### 9.3 Bitwise operators

**[EXP-023]**  `&`, `|`, `^` and `~` combine the **bits** of Integers — and,
or, exclusive or, and complement. The binary three take two Integers and `~`
takes one.

| | |
| --- | --- |
| `6 & 3` | `2` |
| `6 \| 3` | `7` |
| `6 ^ 3` | `5` |
| `~6` | `-7` |

**Every Integer is two's complement extended infinitely to the left.** A
non-negative value has infinitely many leading zeros and a negative one
infinitely many leading ones, so every operation is **total and closed** and no
width is named anywhere:

| | | |
| --- | --- | --- |
| `~0` | `-1` | every bit set |
| `~(-1)` | `0` | |
| `-1 & 5` | `5` | `-1` is all ones, so it selects everything |
| `-2 \| 1` | `-1` | |
| `-1 ^ -1` | `0` | |

**This is the part only the language can get right**, and it is why these are
operators rather than a library's business. A routine obliged to pick a width
is correct for values that fit it and silently wrong for values that do not,
with nothing in its declaration able to say which — a thirty-two bit exclusive
or of two Integers is exactly right for a pixel and exactly wrong for a
factorial. An Integer here has no width to overflow [EXP-007], so there is
nothing to pick.

**A Double is refused, not reinterpreted.** `1.5 & 2` is `& expects
Integers.`, and a Boolean is refused on the same terms: `True & True` is not a
shorter `and`. What a Double's bits are is a separate question and not one
these operators answer.

**`and`, `or` and `not` are untouched** [EXP-010], and the reason they were not
reused is worth stating. They test truthiness, yield an *operand*, and
short-circuit; these combine bits and must evaluate both sides. One spelling
for both would make short-circuiting depend on a value's run-time type — the
same expression evaluating its right operand on one call and not on the next,
for reasons no diagnostic could sit on. Writing `and` where `&` was meant
raises a warning instead [ERR-010].

##### conformance/0200-bitwise-operators.a24

```algol24
// EXP-023: and, or, exclusive or, complement.
WriteLn (6 & 3);
WriteLn (6 | 3);
WriteLn (6 ^ 3);
WriteLn (~6);

// Two's complement extended infinitely to the left, so every operation is
// total and no width is named anywhere.
WriteLn (~0);
WriteLn (~(-1));
WriteLn (-1 & 5);
WriteLn (-2 | 1);
WriteLn (-1 ^ -1);
WriteLn (-8 & -3);
WriteLn (~(~42));

// An Integer is unbounded [EXP-007], and the bits of one that outgrew the
// machine's width are reached the same way.
var Wide : Integer := 1 << 70;

WriteLn (Wide);
WriteLn (Wide & 1);
WriteLn (Wide | 1);
WriteLn (Wide >> 70);
WriteLn (~Wide);
WriteLn ((Wide - 1) & 255);

// Packing and unpacking, which is what the operators are for.
var R : Integer := 255;
var G : Integer := 128;
var B : Integer := 64;
var Tint : Integer := (R << 16) | (G << 8) | B;

WriteLn (Tint);
WriteLn ((Tint >> 16) & 255);
WriteLn ((Tint >> 8) & 255);
WriteLn (Tint & 255);

// Clearing bits, which needs the complement.
WriteLn (Tint & ~255);

// A Double is refused rather than reinterpreted, and so is a Boolean.
try WriteLn (1.5 & 2);    except on E : String do WriteLn ('  a Double: ' + E); end
try WriteLn (True & True); except on E : String do WriteLn ('  a Boolean: ' + E); end
try WriteLn (~1.5);       except on E : String do WriteLn ('  complement: ' + E); end
```

```console
$ algc conformance/0200-bitwise-operators.a24
2
7
5
-7
-1
0
5
-1
0
-8
42
1180591620717411303424
0
1180591620717411303425
1
-1180591620717411303425
255
16744512
255
128
64
16744448
  a Double: & expects Integers.
  a Boolean: & expects Integers.
  complement: ~ expects an Integer.
```

**[EXP-024]**  `<<` and `>>` shift an Integer's bits left and right. The left
operand is the value, the right is the **count**, and the count must be a
non-negative Integer.

| | |
| --- | --- |
| `1 << 4` | `16` |
| `256 >> 4` | `16` |
| `1 << 70` | `1180591620717411303424` |
| `-7 >> 1` | `-4` |

**A left shift grows rather than wrapping**, which is not a special case for
these operators but [EXP-007] applied: a result too large for the machine's
width grows to hold it. `1 << 64` is not zero and `1 << 70` is an ordinary
Integer. Anyone arriving from C should read that twice.

**A right shift is ARITHMETIC, and is not division by a power of two.** `div`
truncates toward zero where a shift floors, so the two disagree on a negative
value whose shifted-out bits are not all zero:

| | |
| --- | --- |
| `-7 >> 1` | `-4`, the floor |
| `-7 div 2` | `-3`, truncated toward zero [EXP-021] |

They agree whenever the bits shifted out are zero, which is what makes the
difference easy to miss. Specifying `>>` as the two's-complement shift is what
makes it the inverse of `<<` for a value with room, and what makes it agree
with the infinite sign extension [EXP-023] describes: shifting `-1` right by
any count is `-1`.

**A negative count is refused**, with `A shift count cannot be negative.` A
count that arrived by subtraction and went negative is a bug a program wants to
hear about rather than a shift the other way.

**The count itself must fit a machine word**, with
`A shift count must fit a machine word.` for one that does not. That is not a
width creeping back into the model: a count of two to the sixty-third asks for
an exabyte of bits and can never be satisfied, so refusing it beats running out
of memory slowly. Every count a program can actually act on is accepted.

**Within that, shifting left by a large count makes a large Integer**, and
shifting right past the top of a value answers `0` for a non-negative one and
`-1` for a negative one, because that is what the leading bits are.

##### conformance/0201-shifts.a24

```algol24
// EXP-024: the value on the left, the count on the right.
WriteLn (1 << 4);
WriteLn (256 >> 4);
WriteLn (0 << 9);
WriteLn (5 << 0);

// A left shift grows rather than wrapping: [EXP-007], not a special case.
WriteLn (1 << 63);
WriteLn (1 << 64);
WriteLn (1 << 70);

// A right shift is ARITHMETIC and floors, where div truncates toward zero.
WriteLn (-7 >> 1);
WriteLn (-7 div 2);
WriteLn (-1 >> 1);
WriteLn (-1 >> 99);
WriteLn (7 >> 99);

// They agree whenever the bits shifted out are zero, which is what makes the
// difference easy to miss.
WriteLn (-8 >> 1);
WriteLn (-8 div 2);

// The inverse of a shift, for a value with room.
WriteLn ((12345 << 11) >> 11);

// A mask, which is why the shifts bind tighter than '+' [EXP-001].
WriteLn ((1 << 8) - 1);

try WriteLn (1 << (1 << 70));
                         except on E : String do WriteLn ('  a vast count: ' + E); end
try WriteLn (1 << -1);   except on E : String do WriteLn ('  left: ' + E); end
try WriteLn (1 >> -1);   except on E : String do WriteLn ('  right: ' + E); end
try WriteLn (1 << 1.5);  except on E : String do WriteLn ('  a Double count: ' + E); end
try WriteLn (1.5 >> 1);  except on E : String do WriteLn ('  a Double value: ' + E); end
```

```console
$ algc conformance/0201-shifts.a24
16
16
0
5
9223372036854775808
18446744073709551616
1180591620717411303424
-4
-3
-1
-1
0
-4
-4
12345
255
  a vast count: A shift count must fit a machine word.
  left: A shift count cannot be negative.
  right: A shift count cannot be negative.
  a Double count: << expects Integers.
  a Double value: >> expects Integers.
```

**THE MACHINE'S OWN WIDTH IS WHERE AN IMPLEMENTATION WILL DIFFER FROM THIS
MODEL, and the edges are pinned for that reason.** An Integer is unbounded, so
a shift is specified as arithmetic on a value of any size — and a shift of a
value that fits a machine word is the ordinary case, which any implementation
will want to answer with the hardware's own instruction. The two do not agree
everywhere: a left shift by a **small** count still overflows where the value is
large, and a right shift by a count **at or past** the width leaves only the
leading run. A value already past the width is shifted by the same rules.

##### conformance/0242-shifts-at-the-machines-width.a24

```algol24
// EXP-024: the edges of a machine word, where a shift stops being one.

// A left shift whose product does not fit: a small count is no guarantee.
WriteLn (4611686018427387904 << 1);
WriteLn (4611686018427387904 << 2);
WriteLn (-4611686018427387904 << 1);
WriteLn (9223372036854775807 << 1);
WriteLn (-9223372036854775808 << 1);
WriteLn (3 << 62);

// A right shift at the width and past it, for both signs.
WriteLn (-7 >> 62);
WriteLn (-7 >> 63);
WriteLn (-7 >> 64);
WriteLn (7 >> 62);
WriteLn (7 >> 63);
WriteLn (9223372036854775807 >> 62);
WriteLn (-9223372036854775808 >> 62);
WriteLn (-9223372036854775808 >> 63);
WriteLn (-9223372036854775808 >> 64);

// A value already past the width shifts by the same rules.
WriteLn ((1 << 70) >> 70);
WriteLn ((1 << 70) >> 69);
WriteLn ((0 - (1 << 70)) >> 70);
WriteLn ((0 - (1 << 70)) >> 71);
WriteLn ((1 << 70) << 1);
WriteLn ((1 << 70) >> 200);
WriteLn ((0 - (1 << 70)) >> 200);
```

```console
$ algc conformance/0242-shifts-at-the-machines-width.a24
9223372036854775808
18446744073709551616
-9223372036854775808
18446744073709551614
-18446744073709551616
13835058055282163712
-1
-1
-1
0
0
1
-2
-1
-1
1
2
-1
-1
2361183241434822606848
0
-1
```

### 9.4 Logical operators

**[EXP-009]**  `and` and `or` **short-circuit**. The right operand is evaluated
only when the left does not decide the result.

    unit         Execute Logical And
    unit         Execute Logical Or

##### conformance/0048-logical-operators.a24

```algol24
var Ran := 0;

function Boom ();
begin
    Ran := Ran + 1;
    Exit True;
end

// EXP-009: the right operand is evaluated only when the left does not decide.
Ran := 0;  var A := False and Boom ();  WriteLn (Ran);
Ran := 0;  var B := True  or  Boom ();  WriteLn (Ran);
Ran := 0;  var C := True  and Boom ();  WriteLn (Ran);
Ran := 0;  var D := False or  Boom ();  WriteLn (Ran);

// EXP-010: both test truthiness rather than requiring a Boolean, and yield an
// OPERAND rather than a Boolean.
WriteLn (0 or 'text');
WriteLn ('text' and 7);
WriteLn (nil or 'fallback');
```

```console
$ algc conformance/0048-logical-operators.a24
0
0
1
1
text
7
fallback
```

**[EXP-010]**  Both operators test truthiness [VAL-008] rather than requiring a
Boolean.

    unit         Execute Logical Truthy
    conformance  0048-logical-operators.a24

### 9.5 Calls

**[EXP-011]**  A call checks arity. A mismatch is `Expected N arguments but got
M.`

**Except where a count is not the callee's rule.** A subprogram whose last
parameter gathers trailing arguments [FUN-005] has a different count by design,
and reports `No matching signature for <name>.` instead — naming the count
would send the reader to look at the wrong thing, since what refused the call
was the element type [EXP-014]. `Write` and `WriteLn` take any number of values [RT-001]
and so can never fail this way at all.

    unit         Call Wrong Number Of Arguments

##### conformance/0049-call-failures.a24

```algol24
function One (A); begin Exit A; end

WriteLn (One (1));

// Too FEW is a failure too, and the more dangerous one: the missing argument
// has to be diagnosed rather than read from wherever the call left off.
try
    WriteLn (One ());
except
    on e : String do WriteLn (e);
end

class Box;
begin
    constructor Init (A); begin end
    function Only (A); begin Exit A; end
end

// A METHOD REPORTS THE COUNTS TOO, where the name has one signature.  It used
// to answer a selection failure here and a subprogram and a constructor did
// not, which made one fault read three ways [EXP-014].
try
    WriteLn (Box (1).Only (1, 2));
except
    on e : String do WriteLn (e);
end

try
    WriteLn (Box (1).Only ());
except
    on e : String do WriteLn (e);
end

// Construction reports the counts, like any other call with one signature.
try
    WriteLn (Box (1, 2));
except
    on e : String do WriteLn (e);
end

// And uncaught, which is how the failure ends a program.
WriteLn (One (1, 2));
```

```console
$ algc conformance/0049-call-failures.a24
1
Expected 1 arguments but got 0.
Expected 1 arguments but got 2.
Expected 1 arguments but got 0.
Expected 1 arguments but got 2.
Uncaught: Expected 1 arguments but got 2.
exit: 70
```

##### conformance/0145-a-builtin-with-the-wrong-arity.a24

```algol24
WriteLn (Length ('abc'));

try
    WriteLn (Length ('a', 'b'));
except
    on e : String do WriteLn (e);
end

try
    WriteLn (Ord ());
except
    on e : String do WriteLn (e);
end

// Two built-ins take nothing OR one value -- Set and Buffer [RT-001] -- so
// 'expected' is not always a single number.
//
// And Write and WriteLn take ANY number of values, so neither of these is a
// wrong call at all: no argument is the newline on its own, and several are
// run together with nothing between them.  This is the one place a built-in's
// count is never wrong.
WriteLn ();
WriteLn ('a', 'b');

// A name nothing declares is the other failure, for contrast.
try
    WriteLn (Nonexistent (1));
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0145-a-builtin-with-the-wrong-arity.a24
3
Expected 1 arguments but got 2.
Expected 1 arguments but got 0.

ab
Undefined variable 'Nonexistent'.
```

**[EXP-012]**  Calling something that is neither a function nor a class is
`Can only call functions and classes.`

    unit         Call Non Function
    conformance  0049-call-failures.a24

**[EXP-013]**  Where a name is overloaded, selection is made on the **whole
signature** — the number of arguments and the type of each — and is made **at
run time**, from the arguments actually passed.

**Run-time selection is required, not an implementation choice.** The type
system is gradual, so an argument's declared type may be `Any` or absent while
its value has a definite type: `var A : Any := 1;` passed to a name overloaded on
Integer and String selects the Integer. No static rule could reach that, and an
implementation must not resolve overloads at compile time on declared types
alone.

An argument may **name the parameter it fills** — `Log (Level: 'warn')`. The
arguments are then put in declaration order, so the order at the call site is
free.

**The names select the signature**, which is why the feature exists. Run-time
selection above stays the rule, and stays right; what a programmer who *does*
know which overload they mean has lacked is a way to say so. A name identifies
one signature, where values only describe something several signatures might
accept.

**Positional arguments come first and named ones after.** A positional
argument following a named one is refused, as is a parameter supplied twice, and
a name no parameter has. This is also what spares [FUN-005] a rule of its own:
gathering takes trailing *positional* arguments, and positional arguments end
exactly where naming begins — so naming the absorbing parameter turns gathering
off without anything having to say so.

**`:` rather than `=>`, because the language already has this colon.**
`[k : v]` is a Map literal [COL-001]: a name on the left, a value on the right,
read by parsing an expression and then looking for a colon. A named argument
means the same thing and parses the same way. The ambiguity that usually rules
`:` out is absent — a colon in expression position normally meets a conditional
expression's `? :`, and this language has none, because `?` is an identifier
mark [LEX-008] and `Gate?` is one word.

**A built-in has no named parameters.** Its parameters are not declared in
this language at all — they exist only as a count [RT-001] — so there is no name
to write, and `WriteLn (V: 'abc')` is *A built-in has no named parameters.*

##### conformance/0160-named-arguments.a24

```algol24
procedure Log (Level : String, Message : String);
begin
    WriteLn (Level + ': ' + Message);
end

Log ('warn', 'disk');
Log (Level: 'warn', Message: 'disk');

// The order at the call site is free; the order that matters is the
// declaration's.
Log (Message: 'disk', Level: 'warn');

// Positional first, named after.
Log ('warn', Message: 'disk');

// A name folds like every other name [SRC-011].
Log (level: 'warn', MESSAGE: 'disk');

// Two subprograms of one name, told apart by the names alone.
procedure Note (Level : String, Message : String); begin WriteLn ('two'); end
procedure Note (Code : Integer);                   begin WriteLn ('one'); end

Note (Code: 7);
Note (Level: 'warn', Message: 'x');

// Constructing an instance is a call to the constructor, so its parameters are
// named the same way [CLS-002].
class Dog;
begin
    constructor Init (Name : String, Age : Integer);
    begin
        WriteLn (Name + ' is ' + Str (Age));
    end

    procedure Fetch (What : String, Times : Integer);
    begin
        WriteLn (What + ' x' + Str (Times));
    end
end

var D := Dog (Age: 3, Name: 'Rex');

// And a method, whose class is not known until the receiver is.
D.Fetch (Times: 2, What: 'ball');

// A subprogram held in a variable keeps its parameter names.
var F := Log;

F (Message: 'held', Level: 'warn');

// Naming the absorbing parameter turns absorption OFF, and needs no rule to
// do it [FUN-005]: an arrangement fills every slot exactly once, so the
// arranged call has precisely the declared arity and the exact pass takes it
// before absorption is ever reached.
procedure Take (Label : String, Items : List of Integer);
begin
    WriteLn (Label + ' ' + Str (Items.Length));
end

Take ('a', 1, 2, 3);
Take ('a', Items: [1, 2, 3]);
Take (Items: [1], Label: 'a');

// A name no parameter has.
try
    Log (Levl: 'warn', Message: 'x');
except
    on e : String do WriteLn (e);
end

// A parameter supplied twice.
try
    Log (Level: 'a', Level: 'b');
except
    on e : String do WriteLn (e);
end

// A BUILT-IN has no named parameters.  Its parameters are not declared in
// this language at all -- they exist only as a count -- so there is no name to
// write [RT-001].
try
    WriteLn (V: 'abc');
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0160-named-arguments.a24
warn: disk
warn: disk
warn: disk
warn: disk
warn: disk
one
two
Rex is 3
ball x2
warn: held
a 3
a 3
a 1
No matching signature for Log.
No matching signature for Log.
A built-in has no named parameters.
```

##### refusals/0160-a-positional-argument-after-a-named-one.a24

```algol24
procedure Log (Level : String, Message : String);
begin
    WriteLn (Level + ': ' + Message);
end

Log (Level: 'warn', 'disk');
```

```console
$ algc refusals/0160-a-positional-argument-after-a-named-one.a24
Uncaught: A positional argument cannot follow a named one.
exit: 70
```

##### conformance/0050-overload-selection.a24

```algol24
class M;
begin
    function Take (I : Integer);          begin Exit 'integer';      end
    function Take (S : String);           begin Exit 'string';       end
    function Take (C : Char);             begin Exit 'char';         end
    function Take (A : Integer, B : Integer); begin Exit 'two integers'; end
end

var X := M ();

// EXP-013: selection is on the WHOLE signature -- count and each type.
WriteLn (X.Take (1));
WriteLn (X.Take ('ab'));
WriteLn (X.Take ('a'));
WriteLn (X.Take (1, 2));

// Selection is at RUN TIME, from the value actually passed.  A's declared
// type is Any; no static rule could reach the Integer overload from that.
var A : Any := 1;
WriteLn (X.Take (A));

var B : Any := 'ab';
WriteLn (X.Take (B));

// EXP-014: an exact match is preferred.  'a' is a Char and takes the Char
// overload rather than widening to the String one.
WriteLn (X.Take ('a'));
```

```console
$ algc conformance/0050-overload-selection.a24
integer
string
char
two integers
integer
string
char
```

**[EXP-014]**  An overload is chosen by preferring an **exact match** on every
argument; failing that, one reachable by widening [VAR-004], since a parameter
is an assignment context [VAR-017]. When neither fits, the call fails with
`No matching signature for <what was called>.` — a subprogram or a class by
its own name, a method as `Class.Member`.

**The failure NAMES what was called**, which it did not always: it said
`No matching signature for function.` and so named nothing at all, which is of
no use to generic code that reads the message. **And where the name is
unambiguous the counts are reported instead** — one candidate of fixed arity
called with the wrong number of arguments has the count as its whole fault, so
`Expected N arguments but got M.` [EXP-011] says more than the name would.
Several candidates make the count ambiguous, and so does a variadic one, whose
element type replaces the arity check [FUN-005].

So a `Char` argument selects a `Char` parameter where one is declared, and
widens to a `String` parameter where it is not.

**Selection makes three passes**, and the order is the rule: one admitting no
widening, then one admitting it, then one admitting **absorption** [FUN-005].
Adding widening to a single pass let *declaration order* decide instead —
`Take('a')` took a `String` overload declared above the `Char` one — which
`conformance/0050` caught at once.

**The third pass is why "a fixed-arity signature beats a variadic one" is
written nowhere.** It is the pass order: absorption never runs when either of
the first two found something, so `Log ('warn', [1, 2])` passes the list rather
than gathering it into a second one holding it.

Each pass runs over the **whole inheritance chain** before the next begins.
An exact match on a parent must beat a widened match on the child, or adding an
overload to a subclass would silently capture calls the parent was answering
exactly.

**Inheritance is not widening.** A `Dog` fits an `Animal` parameter in both
passes, because that is the argument being what the parameter asks for rather
than being converted into it.

    conformance  0050-overload-selection.a24

##### conformance/0137-parameters-match-on-signature.a24

```algol24
function G (N : Integer); begin Exit 'integer ' + Str (N); end
WriteLn (G (7));

// A parameter is an assignment context [VAR-017], so an argument WIDENS into
// it: an Integer where a Double is written, a Char where a String is.  The
// parameter holds the wider type, so this prints 1.0 rather than 1.
function D (X : Double); begin Exit X; end
WriteLn (D (1));

function S (T : String); begin Exit T + '!'; end
WriteLn (S ('a'));

// The same two widenings at a method, which is where they were already
// admitted at the declaration and refused at the call.
class N;
begin
    function Only (T : String); begin Exit 'string only'; end
end
WriteLn (N ().Only ('a'));

// An EXACT match is preferred over a widened one [EXP-014], whatever order
// the overloads are declared in.  Selection makes two passes for this: one
// admitting no widening, then one admitting it.
class M;
begin
    function Take (T : String); begin Exit 'string'; end
    function Take (C : Char);   begin Exit 'char';   end
end
WriteLn (M ().Take ('a'));
WriteLn (M ().Take ('ab'));

// Inheritance is not widening -- a subclass fits its parent's type in both
// passes, because that is the argument being what the parameter asks for.
class Animal; begin end
class Dog (Animal); begin end
function Feed (A : Animal); begin Exit 'fed'; end
WriteLn (Feed (Dog ()));
```

```console
$ algc conformance/0137-parameters-match-on-signature.a24
integer 7
1.0
a!
string only
char
string
fed
```

**[EXP-022]**  Where `x.f (…)` is written and `x` is not a unit qualifier
[MOD-010], the call is resolved in this order:

1. If the receiver has a **member** named `f`, that member is called, exactly
   as it is today.
2. Otherwise, if an **extension** named `f` is visible in the file being
   compiled [FUN-015], [MOD-015], the call means `f (x, …)`.
3. Otherwise it is the error it was before — `Undefined property 'f'.`

**Nothing already written can change meaning**, and step 1 is what secures
that: every `x.f (…)` that compiles today resolves to a member, so step 2 is
reached only where the program was an error.

**A member that hides a visible extension is warned about** [ERR-010]. Step 1 is
also the one way an extension can be taken away silently -- by the class
declaring a member of that name in some later version -- so every call site the
new member captures says so.

**A member wins by NAME, not by signature.** A receiver carrying an `f` of some
other arity still takes step 1, and the call then fails on its arity rather
than falling through to an extension. A miscounted argument list must report
what it is; quietly reaching a different subprogram instead is the one outcome
worth designing against.

**The receiver is evaluated once**, whichever step answers. `Next ().Trim ()`
calls `Next` once.

**Selection among several extensions of one name is unchanged** [EXP-013].
After the rewrite the call is an ordinary call, so the overload set selects on
the whole signature at run time with the receiver as the first argument.

**Without parentheses, `x.f` is a value rather than a call.** Where `f` is a
visible extension, `x.f` answers that subprogram bound to that receiver, which
is what reading a method off an instance already does [FUN-011]. A `property`
is the one member read without a call [TYP-012], and an extension is never a
property [FUN-015].

A subprogram **not** marked `extension` is never reachable by method syntax,
however well its first parameter would fit.

##### conformance/0190-extension-resolution.a24

```algol24
// EXP-022 step 1: a MEMBER wins.  Box declares its own Size, so the extension
// of that name is not reached through one.
extension function Size (L : List) : Integer;
begin
    Exit L.Length * 100;
end

class Box;
begin
    function Size () : Integer;
    begin
        Exit 7;
    end
end

WriteLn (Box ().Size ());

// Step 2: no member of that name, and the extension is visible here.
WriteLn ([1, 2].Size ());

// The receiver is evaluated ONCE, whichever step answers.
var Calls : Integer := 0;

function Counted () : List;
begin
    Calls := Calls + 1;

    Exit [1, 2, 3];
end

WriteLn (Counted ().Size ());
WriteLn (Calls);

// Selection among several extensions of a name is unchanged: the call is an
// ordinary call once rewritten, and the receiver is its first argument.
extension function Joined (L : List) : String;
begin
    Exit L.Joined ('-');
end

extension function Joined (L : List, By : String) : String;
var
    Text : String := '';

begin
    for var I : Integer := 0; I < L.Length; I := I + 1 do
    begin
        if I > 0 then Text := Text + By;

        Text := Text + Str (L[I]);
    end

    Exit Text;
end

WriteLn ([1, 2, 3].Joined ());
WriteLn ([1, 2, 3].Joined ('+'));

// Chaining reads outward-in, which is the whole reason for the feature.
extension function Trimmed (S : String) : String;
begin
    if Length (S) = 0 then Exit S;
    if S[0] <> ' '    then Exit S;

    Exit Copy (S, 1, Length (S)).Trimmed ();
end

extension function Shouted (S : String) : String;
begin
    Exit ToUpper (S) + '!';
end

WriteLn ('   quiet'.Trimmed ().Shouted ());

// Without parentheses it is a value, not a call [FUN-011].
var F := [4, 5].Size;
WriteLn (F ());
```

```console
$ algc conformance/0190-extension-resolution.a24
7
200
300
1
1-2-3
1+2+3
QUIET!
200
```

### 9.6 Subscripting

**[EXP-015]**  Subscripting a String yields the `Char` at that **character**
position, counted from zero [SRC-004]. An index outside the value is
`Index N out of range 0..M.`

##### conformance/0051-string-subscript.a24

```algol24
var S := 'abc';

WriteLn (S[0]);
WriteLn (S[2]);
WriteLn (S[0] is Char);

var T := 'café';

WriteLn (T[3]);
WriteLn (T[3] is Char);
WriteLn (Length (T));

// The bound is in characters too, so the last index is 3 and not 4.
try
    WriteLn (T[4]);
except
    on e : String do WriteLn (e);
end

WriteLn (S[9]);
```

```console
$ algc conformance/0051-string-subscript.a24
a
c
true
é
true
4
Index 4 out of range 0..3.
Uncaught: Index 9 out of range 0..2.
exit: 70
```

**[EXP-016]**  A class instance is subscripted through `Get` and `Put` — see
[TYP-010].

    conformance  0031-instance-is-not-subscriptable.a24
    conformance  0171-a-class-that-subscripts.a24

### 9.7 Assignment

**[EXP-017]**  Assignment is an **expression**, and its value is the value
assigned: `X := (Y := 1)` leaves both at 1.

    unit         Resolve Assignment

##### conformance/0052-assignment-is-an-expression.a24

```algol24
var X := 0;
var Y := 0;

X := (Y := 1);

WriteLn (X);
WriteLn (Y);

// So it may appear where a value is wanted.
var Z := 0;
WriteLn ((Z := 5) + 1);
WriteLn (Z);
```

```console
$ algc conformance/0052-assignment-is-an-expression.a24
1
1
6
5
```

### 9.8 A member access that stops at nil

**[EXP-025]**  `A.?B` reads the member `B` of `A` as `A.B` does, except where
`A` is **nil**. Then the rest of the chain is skipped, its arguments are not
evaluated, and the chain's value is nil.

```
Grass.?Free ();                          // does nothing where Grass is nil
if Was.?Contains (E.X, E.Y) then ...     // not taken where Was is nil
Here.On.Lot.?RefreshChunks (Meshes, Changed);
```

Plain `.` is unchanged and still raises on nil. That is the point of the
spelling: the program shows **where it expects nil**, and a nil anywhere else is
still reported.

**A chain** is a primary followed by any run of `.Name`, `.?Name`,
`(arguments)` and `[index]`. Where the receiver of a `.?` is nil, everything
after it in that chain is skipped. So `A.?B.C` says *A may be nil; where it is
not, B must not be* — each `.?` marks one nil the program expects, and a nil `B`
still raises. Parentheses end a chain: `(A.?B).C` raises where `A` is nil. An
argument is a chain of its own, so `F (A.?B)` still calls `F`, with nil.

**It tests for nil and for nothing else.** `False`, `0` and an enumeration
member of ordinal 0 are falsey [VAL-008] and are not nil, so `0.?ToString ()` is
`'0'`. The test is identity with nil and goes through no operator.

**The receiver is evaluated once**, where the guard it replaces — `if X <> nil
then X.M ()` — evaluates it twice.

**Its value is nil, not False.** In a condition the two behave alike.
`Exit Root.?Holds (K)` answers nil where `Exit (Root <> nil) and Root.Holds (K)`
answers False, and `nil = False` is false, so a caller comparing the answer sees
the difference.

**An extension is not called on a nil receiver.** An extension may take nil and
handle it [FUN-015], and `S.?Trim ()` does not give it the chance. That is what
`.?` means.

**It is refused as an assignment target.** `A.?B := V` would drop a write
without a word where `A` is nil, so it answers `A value cannot be assigned
through '.?'.` wherever a `.?` appears in the target's chain. **And it is
refused after a unit qualifier and after `super`**, neither of which is a value
that could be nil.

**It is `.?` and not `?.`** because `?` is an identifier character [LEX-007]:
`Gate?.Open` already means the member `Open` of the name `Gate?`. A name cannot
begin with `?`, so `.?` was an error in every program before it meant this. A
reader arriving from another language writes `Obj?.M ()` out of habit, and that
fails loudly as `Undefined variable 'Obj?'.` unless the program has that name.

**Where its value meets `not`, `=` or `<>` it is warned about** [ERR-010]. A
stopped chain is nil, and those three turn nil into an answer without a word:
`not Focused.?Visible` is true where nothing is focused. The ordered comparisons
raise on nil, so they are loud already.

**There is no subscript form.** `A.?[I]` is not written; nothing measured asked
for it.

    unit         Parse A Chain That Stops At Nil
    unit         A Chain That Stops Is No Assignment Target
    unit         Scan A Dot Query
    conformance  0276-a-chain-stops-at-nil.a24
    conformance  0277-a-chain-stops-before-an-extension.a24
    refusal      0211-assigning-through-a-chain-that-stops.a24
    refusal      0212-a-unit-is-never-nil.a24
    refusal      0213-super-is-never-nil.a24

##### conformance/0276-a-chain-stops-at-nil.a24

```algol24
// EXP-025: 'A.?B' is 'A.B' except where A is nil, and then the rest of the
// chain is skipped and the chain is nil.
class Gate;
var
    Open  : Boolean := True;
    Count : Integer := 0;
    Next  : Any     := Nil;

begin
    function Swing (By : Integer) : Integer;
    begin
        Count := Count + By;
        Exit Count;
    end
end

var Asked := 0;

function Loud (N : Integer) : Integer;
begin
    Asked := Asked + 1;
    Exit N;
end

var Missing : Any := Nil;
var Here := Gate ();

// A member and a call, on a receiver that is there.
WriteLn (Here.?Open);
WriteLn (Here.?Swing (2));

// On nil the chain is nil, and its arguments are never evaluated.
WriteLn (Missing.?Open);
WriteLn (Missing.?Swing (Loud (5)));
WriteLn ('arguments evaluated: ', Asked);

// The REST of the chain is skipped, however long it is.
WriteLn (Missing.?Next.Next.Swing (Loud (1))[3]);
WriteLn ('arguments evaluated: ', Asked);

// As a statement it does nothing, and in a condition nil is falsey.
Missing.?Swing (100);
if Missing.?Open then WriteLn ('open'); else WriteLn ('not open');

// Each '.?' marks ONE nil the program expects.  Here.Next is nil and guarded.
WriteLn (Here.?Next.?Open);

// A nil that is not guarded still raises.
try
    WriteLn (Here.?Next.Open);
except
    on E : String do WriteLn (E);
end

// Parentheses end a chain, so the member read outside them meets the nil.
try
    WriteLn ((Missing.?Next).Open);
except
    on E : String do WriteLn (E);
end

// Nil and nothing else: False and 0 are falsey and they are not nil.
WriteLn (0.?ToString ());
WriteLn ('abc'.?Length);

// The receiver is evaluated once.
function Find () : Any;
begin
    Asked := Asked + 1;
    Exit Here;
end

Asked := 0;
WriteLn (Find ().?Swing (1));
WriteLn ('receiver evaluated: ', Asked);

// The value is nil and not False.
WriteLn (Missing.?Open = Nil);
```

```console
$ algc conformance/0276-a-chain-stops-at-nil.a24
true
2
nil
nil
arguments evaluated: 0
nil
arguments evaluated: 0
not open
nil
Only instances have properties.
Only instances have properties.
0
3
3
receiver evaluated: 1
true
```

##### conformance/0277-a-chain-stops-before-an-extension.a24

```algol24
// EXP-025, FUN-015: an extension may take nil in the prefix spelling and in
// the plain member spelling, and '.?' does not give it the chance.
extension function Described (Thing : Any) : String;
begin
    if Thing = Nil then Exit 'nothing at all';

    Exit 'something';
end

var Missing : Any := Nil;

WriteLn (Described (Missing));
WriteLn (Missing.Described ());
WriteLn (Missing.?Described ());
WriteLn (5.?Described ());

// A chain in an argument is a chain of its own: the outer call still runs.
WriteLn (Described (Missing.?Described ()));
```

```console
$ algc conformance/0277-a-chain-stops-before-an-extension.a24
nothing at all
nothing at all
nil
something
nothing at all
```

##### refusals/0211-assigning-through-a-chain-that-stops.a24

```algol24
// EXP-025: a write through '.?' would be dropped without a word where the
// receiver is nil, so it is refused where it is written.
class Gate;
var
    Open : Boolean := True;

begin
end

var Here := Gate ();

Here.?Open := False;
```

```console
$ algc refusals/0211-assigning-through-a-chain-that-stops.a24
[ERROR] refusals/0211-assigning-through-a-chain-that-stops.a24: A value cannot be assigned through '.?'.
[ERROR] 12 | Here.?Open := False;
[ERROR]    |            ^^
Uncaught: A value cannot be assigned through '.?'.
exit: 70
```

##### refusals/0212-a-unit-is-never-nil.a24

```algol24
// EXP-025: a unit qualifier is not a value, so it cannot be nil.
WriteLn (System.?Length ('abc'));
```

```console
$ algc refusals/0212-a-unit-is-never-nil.a24
[ERROR] refusals/0212-a-unit-is-never-nil.a24: 'System' is a unit and never nil, so '.?' cannot follow it.
[ERROR] 2 | WriteLn (System.?Length ('abc'));
[ERROR]   |                ^^
Uncaught: 'System' is a unit and never nil, so '.?' cannot follow it.
exit: 70
```

##### refusals/0213-super-is-never-nil.a24

```algol24
// EXP-025: 'super' is not a value either.
class Base;
begin
    function Named () : String; begin Exit 'base'; end
end

class Derived (Base);
begin
    function Named () : String; begin Exit super.?Named (); end
end

WriteLn (Derived ().Named ());
```

```console
$ algc refusals/0213-super-is-never-nil.a24
[ERROR] refusals/0213-super-is-never-nil.a24: 'super' is never nil, so '.?' cannot follow it.
[ERROR] 9 |     function Named () : String; begin Exit super.?Named (); end
[ERROR]   |                                                 ^^
Uncaught: 'super' is never nil, so '.?' cannot follow it.
exit: 70
```

---

## 10. Statements

### 10.1 Blocks and expression statements

**[STM-001]**  A block is `begin` … `end` and may be empty.

    unit         Execute Block Statement

##### conformance/0053-blocks-and-conditionals.a24

```algol24
// STM-001: a block may be empty.
begin
end

// STM-003: the condition is tested for TRUTHINESS, not required to be Boolean.
if 1 then WriteLn ('integer 1 is truthy');
if 0 then WriteLn ('not reached'); else WriteLn ('integer 0 is falsey');
if 'text' then WriteLn ('a String is truthy');
if nil then WriteLn ('not reached'); else WriteLn ('nil is falsey');

// STM-004: an else binds to the NEAREST unmatched if.  Were it bound to the
// outer one, nothing would print here.
if True then
    if False then WriteLn ('not reached');
    else WriteLn ('inner-else');
```

```console
$ algc conformance/0053-blocks-and-conditionals.a24
integer 1 is truthy
integer 0 is falsey
a String is truthy
nil is falsey
inner-else
```

**[STM-002]**  A declaration may **not** stand as the body of a branch or a
loop. `if C then var X := 1;` is refused; the declaration must be inside a block.

It used to be accepted, and the declared name **escaped into the enclosing
scope** — so whether the name existed was decided by a runtime condition, and a
loop body never entered behaved the same way.

A declaration stays legal as a `try` body, which is a statement rather than a
branch: `try var X := 1; …` has to parse.

##### refusals/0034-declaration-as-an-unbraced-body.a24

```algol24
if True then var X := 1;
```

```console
$ algc refusals/0034-declaration-as-an-unbraced-body.a24
[ERROR] refusals/0034-declaration-as-an-unbraced-body.a24: A declaration cannot be a branch or loop body; use 'begin' ... 'end'.
[ERROR] 1 | if True then var X := 1;
[ERROR]   |              ^^^
Uncaught: A declaration cannot be a branch or loop body; use 'begin' ... 'end'.
exit: 70
```

### 10.2 Conditionals

**[STM-003]**  `if Cond then S` with an optional `else S`. The condition is
tested for truthiness [VAL-008], not required to be a Boolean. A missing `then`
is `Expect 'then' after if condition.`

    unit         Execute If Statement
    unit         Execute Else Statement
    unit         Parse If Expect Then
    conformance  0053-blocks-and-conditionals.a24

**[STM-004]**  An `else` binds to the **nearest** unmatched `if`.

    conformance  0053-blocks-and-conditionals.a24

### 10.3 Loops

**[STM-005]**  `while Cond do S`. A missing `do` is `Expect 'do' after
condition.`

    unit         Execute While Loop
    unit         Parse While Expect Do

##### conformance/0054-loops.a24

```algol24
// STM-005: while.
var N := 0;
while N < 3 do
begin
    Write (N);
    N := N + 1;
end
WriteLn ('');

// STM-006: the counted form.
for var I := 0; I < 3; I := I + 1 do Write (I);
WriteLn ('');

// STM-007: for..in over a collection, a String, and a Map.
for var E in [7, 8] do Write (E);
WriteLn ('');

for var C in 'abc' do Write (C);
WriteLn ('');

// Over a Map it yields each KEY, not each value.
for var K in [1 : 'one', 2 : 'two'] do Write (K);
WriteLn ('');

// STM-010: break leaves the innermost enclosing loop.
for var I := 0; I < 10; I := I + 1 do
begin
    if I = 3 then break;
    Write (I);
end
WriteLn ('');

// The INNERMOST one -- the outer loop keeps going.
for var I := 0; I < 3; I := I + 1 do
begin
    for var J := 0; J < 10; J := J + 1 do
    begin
        if J = 1 then break;
        Write (J);
    end
    Write ('|');
end
WriteLn ('');
```

```console
$ algc conformance/0054-loops.a24
012
012
78
abc
12
012
0|0|0|
```

**[STM-006]**  The counted form is `for Init ; Cond ; Step do S`, and it
**desugars into a block** holding the initializer and a `while` — which is why
its variable is scoped [DCL-008].

**The Step is held by the `while`, not appended to the body**, and `continue`
is the reason [STM-010]: with the step written at the end of the body, beginning
the next iteration jumped over it and the loop never ended.

    unit         Execute For Loop
    unit         Parse For Statement
    conformance  0054-loops.a24

##### conformance/0142-two-counted-loops-share-a-name.a24

```algol24
for var I := 0; I < 2; I := I + 1 do Write (I);
WriteLn ('');

for var I := 0; I < 3; I := I + 1 do Write (I);
WriteLn ('');

// And the name is gone once the loop is over [DCL-008].
var I := 'not the loop variable';
WriteLn (I);
```

```console
$ algc conformance/0142-two-counted-loops-share-a-name.a24
01
012
not the loop variable
```

**[STM-007]**  `for var X in C do S` walks a collection or a String. Over a
String it yields each `Char`; over a `Map` it yields each **key**.

    conformance  0054-loops.a24

**Each `Char`, not each byte.** A String is counted in characters everywhere
else — `Length` [RT-003], subscripting [EXP-015] — and iterating it agrees:
`'café'` yields four, the last of them `é`. Walking bytes instead would hand
the body the halves of a character, which is not a value the language has.

##### conformance/0184-iterating-text-yields-characters.a24

```algol24
var Word := 'café';

// Four characters, not five bytes -- the same count Length gives.
var Seen := 0;
for var C in Word do Seen := Seen + 1;

WriteLn (Seen, ' ', Length (Word), ' ', Seen = Length (Word));

// And each one is the whole character, so it comes back out as it went in.
var Again := '';
for var C in Word do Again := Again + Str (C);

WriteLn (Again, ' ', Again = Word);

// Every element is a Char [TYP-003], including the multi-byte one.
for var C in Word do Write (C is Char, ' ');
WriteLn ('');
```

```console
$ algc conformance/0184-iterating-text-yields-characters.a24
4 4 true
café true
true true true true 
```

**[STM-008]**  Iterating anything else is `Can only iterate a collection or a
String.` — see [TYP-011], which is where a class says it is iterable.

    conformance  0032-instance-is-not-iterable.a24

**[STM-009]**  The collection is **snapshotted** when the loop begins.
Adding to it inside the loop does not lengthen the walk.

##### conformance/0055-loop-snapshot.a24

```algol24
var L := [1, 2, 3];

for var E in L do
begin
    Write (E);
    L.Add (E + 10);
end
WriteLn ('');

// The additions did happen -- the walk simply did not see them.
WriteLn (L.Length);
```

```console
$ algc conformance/0055-loop-snapshot.a24
123
6
```

**[STM-010]**  `break` leaves the innermost enclosing loop, and `continue`
begins its next iteration. Outside a loop either is refused **where it is
written** — a parse-time check — with `Must be inside a loop to use 'break'.` or
`Must be inside a loop to use 'continue'.`

**A loop does not reach into a subprogram declared inside it.** A subprogram's
body is outside every loop of the code around its declaration, so a `break` or
`continue` there is refused as one outside any loop is, and a label naming one
of those loops is no enclosing loop's. A `break` cannot leave a loop by way of a
return, any more than a `goto` can reach a label in another subprogram
[STM-024]. Until v0.9.0 the parser counted the loops straight through the
declaration, and the three processors gave three answers: the tree walker left
the loop from inside the call, the machine faulted, and the compiled C did not
build.

A statement may be **labelled**, by writing a name and a colon before it, and
`break` or `continue` may then name which loop it means:

```
Outer:
for var I := 0; I < 3; I := I + 1 do
    for var J := 0; J < 3; J := J + 1 do
        if J = 1 then continue Outer;
```

A label naming no enclosing loop is refused where it is written, with
`No enclosing loop is labelled 'X'.` Labels are matched without regard to case,
like every other name [SRC-011].

**`Name:` needs no keyword**, because `:=` scans as a single token [LEX-005]
and so `X := 1` cannot be read as a label on `= 1`. It is the third place this
shape appears and it means the same thing each time — a name on the left, the
thing it names on the right — beside the Map literal [COL-001] and a named
argument [EXP-013].

**A labelled jump leaves every `try` opened inside the loop it names**, not
merely the innermost one, so more than one frame may have to be unwound at
once.

**A `for` still takes its step.** `continue` skips the rest of the body and
nothing else, so `for var I := 0; I < 5; I := I + 1 do` with a `continue` in it
runs `I := I + 1` on that pass exactly as on every other. This is what separates
`continue` from `break`, which skips the step as well, because leaving a loop
means leaving all of it.

**It is the reason a `for` is not merely a `while`.** A `for` desugars into a
while, and while the step was written at the end of the body a `continue` jumped
over it and the loop never ended — in both processors, since
`while (c) { body; step; }` skips the step in C for the same reason the
tree-walker does. The step is now held by the loop itself, so the interpreter
runs it after catching a `continue` and the C back end writes a real `for`.

    unit         Parse Break Inside A While
    unit         Parse Break Outside A Loop
    conformance  0054-loops.a24
    refusals     0207-a-subprogram-is-outside-the-loop.a24
    refusals     0208-a-label-outside-the-subprogram.a24

##### conformance/0161-continue.a24

```algol24
for var I := 0; I < 5; I := I + 1 do
begin
    if I = 2 then continue;
    Write (Str (I));
end
WriteLn ();

// while: the programmer steps, so continue is their problem
var J := 0;
while J < 5 do
begin
    J := J + 1;
    if J = 3 then continue;
    Write (Str (J));
end
WriteLn ();

// for ... in
for var C in ['a', 'b', 'c'] do
begin
    if C = 'b' then continue;
    Write (Str (C));
end
WriteLn ();

// break still leaves
for var K := 0; K < 5; K := K + 1 do
begin
    if K = 2 then break;
    Write (Str (K));
end
WriteLn ();

// Leaving a 'try' by continuing must pop the runtime's frame, exactly as
// breaking does.  A frame left behind points at a C frame that has returned,
// and the next raise jumps into dead stack -- so the raise after this loop is
// the part of the case that matters.
for var N := 0; N < 6; N := N + 1 do
begin
    try
        if N = 2 then continue;
        if N = 4 then break;
        Write (Str (N));
    except
        on e : String do WriteLn ('caught ' + e);
    end
end
WriteLn ();

try
    raise 'the frame stack is still sound';
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0161-continue.a24
0134
1245
ac
01
013
the frame stack is still sound
```

##### conformance/0162-labelled-break-and-continue.a24

```algol24
Outer:
for var I := 0; I < 3; I := I + 1 do
begin
    for var J := 0; J < 3; J := J + 1 do
    begin
        if J = 1 then continue Outer;
        if I = 2 then break Outer;
        Write (Str (I) + Str (J) + ' ');
    end

    // Never reached: continuing the outer loop skips the rest of ITS body.
    Write ('| ');
end
WriteLn ();

// Unlabelled still means the innermost loop.
for var I := 0; I < 2; I := I + 1 do
begin
    for var J := 0; J < 3; J := J + 1 do
    begin
        if J = 1 then break;
        Write (Str (I) + Str (J) + ' ');
    end
end
WriteLn ();

// A label on a 'for ... in', named without regard to case [SRC-011].
Rows:
for var R in ['a', 'b', 'c'] do
begin
    for var C in [1, 2] do
    begin
        if C = 2 then continue rows;
        Write (Str (R) + Str (C) + ' ');
    end
    Write ('never ');
end
WriteLn ();

// A labelled jump leaves every 'try' opened inside the loop it names, not
// merely the innermost one -- so the runtime's frame stack has to be unwound
// by more than one frame at a time.  The raise at the end is what proves it.
Deep:
for var I := 0; I < 3; I := I + 1 do
begin
    try
        for var J := 0; J < 3; J := J + 1 do
        begin
            try
                if I = 1 and J = 1 then break Deep;
                if J = 2 then continue Deep;
                Write (Str (I) + Str (J) + ' ');
            except
                on e : String do WriteLn ('inner ' + e);
            end
        end
    except
        on e : String do WriteLn ('outer ' + e);
    end
end
WriteLn ();

try
    raise 'the frame stack is still sound';
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0162-labelled-break-and-continue.a24
00 10 
00 10 
a1 b1 c1 
00 01 10 
the frame stack is still sound
```

##### refusals/0021-break-outside-a-loop.a24

```algol24
WriteLn ('never runs');

break;
```

```console
$ algc refusals/0021-break-outside-a-loop.a24
[ERROR] refusals/0021-break-outside-a-loop.a24: Must be inside a loop to use 'break'.
[ERROR] 3 | break;
[ERROR]   | ^^^^^
Uncaught: Must be inside a loop to use 'break'.
exit: 70
```

##### refusals/0161-continue-outside-a-loop.a24

```algol24
WriteLn ('reached');

continue;
```

```console
$ algc refusals/0161-continue-outside-a-loop.a24
[ERROR] refusals/0161-continue-outside-a-loop.a24: Must be inside a loop to use 'continue'.
[ERROR] 3 | continue;
[ERROR]   | ^^^^^^^^
Uncaught: Must be inside a loop to use 'continue'.
exit: 70
```

##### refusals/0162-a-label-no-enclosing-loop-has.a24

```algol24
Outer:
for var I := 0; I < 3; I := I + 1 do
begin
    break Inner;
end
```

```console
$ algc refusals/0162-a-label-no-enclosing-loop-has.a24
[ERROR] refusals/0162-a-label-no-enclosing-loop-has.a24: No enclosing loop is labelled 'Inner'.
[ERROR] 4 |     break Inner;
[ERROR]   |     ^^^^^
Uncaught: No enclosing loop is labelled 'Inner'.
exit: 70
```

##### refusals/0207-a-subprogram-is-outside-the-loop.a24

```algol24
// STM-010: a subprogram declared inside a loop is not inside it when it runs,
// so its break is one outside any loop.

for var I := 0; I < 3; I := I + 1 do
begin
    procedure Stop (); begin break; end

    Stop ();
end
```

```console
$ algc refusals/0207-a-subprogram-is-outside-the-loop.a24
[ERROR] refusals/0207-a-subprogram-is-outside-the-loop.a24: Must be inside a loop to use 'break'.
[ERROR] 6 |     procedure Stop (); begin break; end
[ERROR]   |                              ^^^^^
Uncaught: Must be inside a loop to use 'break'.
exit: 70
```

##### refusals/0208-a-label-outside-the-subprogram.a24

```algol24
// STM-010: a loop of its own is open inside the subprogram, and the label it
// names is still not one of them.

Outer:
for var I := 0; I < 3; I := I + 1 do
begin
    procedure Skip ();
    begin
        for var J := 0; J < 3; J := J + 1 do continue Outer;
    end

    Skip ();
end
```

```console
$ algc refusals/0208-a-label-outside-the-subprogram.a24
[ERROR] refusals/0208-a-label-outside-the-subprogram.a24: No enclosing loop is labelled 'Outer'.
[ERROR] 9 |         for var J := 0; J < 3; J := J + 1 do continue Outer;
[ERROR]   |                                              ^^^^^^^^
Uncaught: No enclosing loop is labelled 'Outer'.
exit: 70
```

### 10.4 Case

**[STM-011]**  A `case` names a value, then arms, then `end`. An arm may list
several values separated by commas, and a final `else` is optional.

```
CaseStmt = "case" Expression "of" { Arm } [ "else" Statement ] "end" .
Arm      = Expression { "," Expression } ":" Statement .
```

##### conformance/0056-case.a24

```algol24
procedure Classify (V);
begin
    case V of
        1      : WriteLn ('one');
        2, 3   : WriteLn ('two or three');
    else
        WriteLn ('other');
    end
end

Classify (1);
Classify (2);
Classify (3);
Classify (9);

// STM-012: arms compare with '=' [VAL-009], which promotes -- so a Double
// matches an Integer arm of the same value.
Classify (1.0);

// STM-013: no arm and no else means nothing happens, and execution continues.
procedure NoElse (V);
begin
    case V of
        1 : WriteLn ('matched one');
    end
    WriteLn ('continued');
end

NoElse (1);
NoElse (2);
```

```console
$ algc conformance/0056-case.a24
one
two or three
two or three
other
one
matched one
continued
continued
```

**[STM-012]**  `case` **desugars into an if/else-if chain**. There is no case
statement downstream of the parser, and two consequences follow from that rather
than from any rule of their own:

- Arms compare with `=` [VAL-009], so a `Double` matches an `Integer` arm of the
  same value — `1.0` matches the arm `1`.
- There is no fall-through. At most one arm runs.

    conformance  0056-case.a24

**[STM-013]**  When no arm matches and there is no `else`, nothing happens and
execution continues after the `end`.

    conformance  0056-case.a24

### 10.5 Exit

**[STM-014]**  `Exit` returns from the enclosing function or procedure, with a
value in a function and bare in a procedure. Statements after it do not run.

##### conformance/0057-exit.a24

```algol24
// With a value in a function.
function Answer ();
begin
    Exit 7;
    WriteLn ('not reached');
end

WriteLn (Answer ());

// Bare in a procedure.
procedure Early (Stop);
begin
    WriteLn ('before');
    if Stop then Exit;
    WriteLn ('after');
end

Early (True);
Early (False);
```

```console
$ algc conformance/0057-exit.a24
7
before
before
after
```

**[STM-015]**  `Exit` at the top level is refused with `Can't return from
top-level code.`

    unit         Invalid Return

##### refusals/0022-exit-at-top-level.a24

```algol24
// STM-015: `Exit` leaves the subprogram it is written in, and the top level is
// not one -- a program ends by reaching its end or by Halt.
WriteLn ('before');

Exit;
```

```console
$ algc refusals/0022-exit-at-top-level.a24
[ERROR] refusals/0022-exit-at-top-level.a24: Can't return from top-level code.
[ERROR] 5 | Exit;
[ERROR]   | ^^^^
Uncaught: Can't return from top-level code.
exit: 70
```

**Nothing is printed before the refusal**, which is [ERR-002] rather than an
accident of this program: a resolution error means no statement runs, so the
`WriteLn` above the `Exit` never reaches the output. A case that printed first
would be a case about the runtime instead.

### 10.6 Exceptions

**[STM-016]**  `raise E` carries **any value** — a String, an Integer, a class
instance, anything.

    unit         Parse Raise

##### conformance/0058-exceptions.a24

```algol24
class Base; begin end
class Derived (Base); begin end

// STM-016: raise carries any value.
try raise 42;      except on e : Integer do WriteLn ('Integer: ' + Str (e)); end
try raise 'text';  except on e : String  do WriteLn ('String: ' + e);        end

// STM-017: a handler for a base class catches a derived value.
try raise Derived (); except on e : Base do WriteLn ('base caught derived'); end

// STM-018: the MOST DERIVED handler runs, however the handlers are ordered.
try
    raise Derived ();
except
    on e : Base    do WriteLn ('wrong: base');
    on e : Derived do WriteLn ('derived, base written first');
end

try
    raise Derived ();
except
    on e : Derived do WriteLn ('derived, derived written first');
    on e : Base    do WriteLn ('wrong: base');
end

// STM-019: a handler without 'on' is the catch-all.
try raise 1.5; except WriteLn ('catch-all'); end

// STM-020: a runtime error raised by the language is catchable AS A STRING,
// carrying the diagnostic as its value.
try
    WriteLn (1 div 0);
except
    on e : String do WriteLn ('caught: ' + e);
end
```

```console
$ algc conformance/0058-exceptions.a24
Integer: 42
String: text
base caught derived
derived, base written first
derived, derived written first
catch-all
caught: Division by zero.
```

**[STM-017]**  A handler is written `on e : T do S` and matches on the runtime
type name of the raised value. A handler for a base class catches a derived
value. **The name belongs to its arm**: it is a fresh variable of that arm's
own, it shadows anything of that name outside, and it is not visible once the
arm has run — exactly as a variable declared in a `for` header belongs to the
loop [DCL-008].

**This follows from [STM-023] rather than being a choice.** Two handlers for
one **type** are refused and two for one **name** are not, so `on e : Alpha`
beside `on e : Beta` on one `try` is a legal program. A name bound in the
enclosing scope instead would make that program one name declared three times
in one scope, which [VAR-007] refuses in every scope. Both rules stand only if
each arm scopes its own, so the question the rule used to leave open had an
answer in the rules already.

The bare `except` form binds nothing, having written no variable.

⚠️ **The tree walker bound it in the ENCLOSING scope until v0.7.1**, where the
bytecode machine and the C back end both scoped it — so the one processor a
program is developed on was the one that leaked. The arm **assigned** rather
than declared, which is how it slipped past [VAR-007] at all: a variable of
that name was overwritten and one that did not exist was created, with the
value and its **type** both replaced. An `Integer` accumulator came back
holding `boom1` — `0` replaced by a String, after which `Count + 1`
concatenated — in a language where a written type is not a suggestion
[VAR-006]. Reported by `algol24-library` as L-9, found by naming a coroutine
`E` and catching with `on e`, which [SRC-011] makes one name.

    unit         Parse Try With A Typed Handler
    conformance  0058-exceptions.a24

##### conformance/0261-a-handler-variable-belongs-to-its-arm.a24

```algol24
// [STM-017]: the raised value binds in a scope of the ARM's own, so a variable
// of that name outside it is neither written nor created.  The arm's own read
// still answers, which is what makes the scope a scope rather than an omission.
class Alpha; begin end
class Beta;  begin end

var E     : String  := 'untouched';
var Count : Integer := 0;

procedure Hit ();
begin
    Count := Count + 1;
end

try
    raise 'boom';
except
    on E : String do WriteLn ('arm reads:   ' + E);
end
WriteLn ('E after:     ' + E);

// The shape that did damage: an Integer accumulator whose name an arm took.
try
    raise 'boom';
except
    on Count : String do Hit ();
end
WriteLn ('Count after: ' + Str (Count));

// Three arms, one NAME.  [STM-023] refuses two handlers for one TYPE and says
// nothing about the name, so this is a legal program -- and an enclosing-scope
// binding would make it one name declared three times in one scope.
try
    raise Beta ();
except
    on e : Alpha  do WriteLn ('alpha');
    on e : Beta   do WriteLn ('beta');
    on e : String do WriteLn ('string');
end
```

```console
$ algc conformance/0261-a-handler-variable-belongs-to-its-arm.a24
arm reads:   boom
E after:     untouched
Count after: 1
beta
```

##### conformance/0262-a-handler-variable-is-gone-after-its-arm.a24

```algol24
// [STM-017]: and the name is gone once the arm is over, which is the other
// half of belonging to it -- [DCL-008] says the same of a `for` variable.
try
    raise 'boom';
except
    on Leaked : String do WriteLn ('arm: ' + Leaked);
end

WriteLn (Leaked);
```

```console
$ algc conformance/0262-a-handler-variable-is-gone-after-its-arm.a24
arm: boom
Uncaught: Undefined variable 'Leaked'.
exit: 70
```

**[STM-018]**  The **most derived** matching handler runs, however the
handlers are ordered. Writing the base first does not shadow the derived one.

This is a deliberate departure from first-match, and [STM-023] is what makes
it total: two handlers for one type are refused, so "most derived" always names
exactly one handler and there is never a tie to break by position. The
commonest bug in a first-match language — a base handler written above a derived
one, quietly swallowing everything — cannot be written here.

    conformance  0058-exceptions.a24

**[STM-023]**  Two handlers for the same type on one `try` are refused with
`Duplicate handler for 'T'.`

##### refusals/0023-duplicate-handler.a24

```algol24
class Base; begin end

try
    raise Base ();
except
    on e : Base do WriteLn ('first');
    on e : Base do WriteLn ('second');
end
```

```console
$ algc refusals/0023-duplicate-handler.a24
[ERROR] refusals/0023-duplicate-handler.a24: Duplicate handler for 'Base'.
[ERROR] 7 |     on e : Base do WriteLn ('second');
[ERROR]   |            ^^^^
Uncaught: Duplicate handler for 'Base'.
exit: 70
```

**[STM-019]**  A handler written without `on` is the catch-all and matches any
raised value.

    unit         Parse Untyped Handler Is The Catch All
    unit         Parse Empty Except Is The Catch All
    conformance  0058-exceptions.a24

**[STM-020]**  A runtime error raised by the language is catchable **as a
String**, carrying the diagnostic as its value: dividing by zero inside a `try`
is caught by `on e : String` with `e` equal to `Division by zero.`

    conformance  0058-exceptions.a24

**[STM-021]**  A value raised and never caught ends the program, printing
`Uncaught: ` followed by the value, and exits with status **70**.

##### conformance/0059-uncaught-exits-70.a24

```algol24
WriteLn ('before');

raise 'boom';
```

```console
$ algc conformance/0059-uncaught-exits-70.a24
before
Uncaught: boom
exit: 70
```

The value is rendered as `Str` renders it, so a class's own `ToString` [CLS-009]
says how it reads. It is rendered **only there**: a raise that something catches
runs no `ToString`, the handler being given the value itself. And where that
`ToString` raises in its turn, what it raised is what is reported.

##### conformance/0269-a-raise-carries-the-value-and-not-its-text.a24

```algol24
// STM-021: rendering belongs to the report, so a caught raise runs no ToString.
class Quiet;
begin
    function ToString () : String;
    begin
        WriteLn ('  its ToString ran');

        Exit 'quiet';
    end
end

// Its rendering raises an object, which reaches the expression that asked for
// it [STM-026] as that object -- whose own ToString has not run either.
class Asks;
begin
    function ToString () : String;
    begin
        raise Quiet ();
    end
end

// And one whose rendering raises while IT is the value being raised.
class Never;
begin
    function ToString () : String;
    begin
        raise 'rendered';
    end
end

try
    WriteLn (Str (Asks ()));
except
    on e : Quiet  do WriteLn ('caught the Quiet');
    on e : String do WriteLn ('caught a String: ' + e);
end

// The same raise leaving a coroutine, which carries it across a switch.
procedure Body ();
begin
    raise Never ();
end

try
    Coroutine (Body).Resume ();
except
    on e : Never  do WriteLn ('caught the Never');
    on e : String do WriteLn ('caught a String: ' + e);
end
```

```console
$ algc conformance/0269-a-raise-carries-the-value-and-not-its-text.a24
caught the Quiet
caught the Never
```

##### conformance/0270-an-uncaught-value-whose-rendering-raises.a24

```algol24
// STM-021: the report is what the ToString raised, followed as far as it goes.
class Inner;
begin
    function ToString () : String;
    begin
        raise 3;
    end
end

class Outer;
begin
    function ToString () : String;
    begin
        raise Inner ();
    end
end

raise Outer ();
```

```console
$ algc conformance/0270-an-uncaught-value-whose-rendering-raises.a24
Uncaught: 3
exit: 70
```

### 10.7 print

**[STM-022]**  There is no print statement. `WriteLn` [RT-015] writes a value
and a newline, and it is an ordinary built-in rather than syntax.

The statement existed, and `print` was a keyword for it [LEX-010], so the
word could not be used as a name.

**It also bypassed the test runner's output suppression**, which `Write` and
`WriteLn` respect — so a compiled suite printed the sample program before its
first test while interpreted it printed nothing. That behavior went with the
statement, and nothing replaces it: output during a test run is suppressed for
every built-in alike.

    conformance  0133-print-is-an-ordinary-name.a24

##### refusals/0039-print-is-not-a-statement.a24

```algol24
print 123;
```

```console
$ algc refusals/0039-print-is-not-a-statement.a24
[ERROR] refusals/0039-print-is-not-a-statement.a24: Expect ';' after expression.
[ERROR] 1 | print 123;
[ERROR]   | ^^^^^
Uncaught: Expect ';' after expression.
exit: 70
```

> This rule is stated in chapter 10 rather than being deleted, because a rule
> ID is permanent: [STM-022] has been cited, and a reader who follows the
> citation should find out what became of the statement rather than nothing.

### 10.8 Goto

**[STM-024]**  `goto` jumps to a label. The label must be in the **same block or
an enclosing one**, within the same subprogram, and the jump may go **forward or
backward**. Anything else is refused with `No label 'X' is in scope.`

```
GotoStmt = "goto" identifier ";" .
```

**Direction is not the constraint; nesting is.** A backward jump costs
nothing that a forward one does not — the interpreter resumes a block at an
index, and an index may move either way, while C's `goto` has never cared. What
neither processor can do is jump **into** a nested block: the interpreter's jump
travels as an exception, which propagates outward and has no way inward, and C
would be skipping initializers. Pascal restricts it the same way and for the
same reason.

**It may not leave the subprogram.** C's cannot, and the interpreter's would
unwind past the call it should have stayed inside.

**The check is the Resolver's, not the parser's**, because a forward jump
names a label the parser has not reached yet. The Resolver has the whole block
in hand and so can answer for both directions at once — which is also where
`break` and `continue` differ: a loop they are inside has always been entered
already, so the parser can answer for those.

**A jump out of a `try` must leave its frame.** The runtime's frame stack is
explicit, and a frame left behind points at a C frame that has returned; the
next `raise` then longjmps into it. A `goto` out of two `try` blocks to a
top-level label popped nothing at first, and the compiled program ran a handler
the interpreter never reached — the two processors disagreeing about a program,
which is the one thing the C back end exists not to do.

##### conformance/0163-goto.a24

```algol24
// Forward, same block.
WriteLn ('a');
goto Skip;
WriteLn ('never');
Skip:
WriteLn ('b');

// Backward -- a loop written by hand.
var N := 0;
Again:
N := N + 1;
Write (Str (N));
if N < 4 then goto Again;
WriteLn ();

// Outward: out of a loop and out of an if, to a label in the enclosing block.
for var I := 0; I < 5; I := I + 1 do
begin
    if I = 2 then goto Done;
    Write (Str (I));
end
WriteLn ('never either');

Done:
WriteLn (' done');

// A jump out of a 'try' must LEAVE ITS FRAME.  The runtime's frame stack is
// explicit, and a frame left behind points at a C frame that has returned -- so
// the raise at the end is what proves the pops happened.  Without them a
// compiled program runs the inner handler and prints a line the interpreter
// never prints.
try
    try
        goto Out;
    except
        on e : String do WriteLn ('inner');
    end
except
    on e : String do WriteLn ('outer');
end

WriteLn ('never a third time');

Out:
WriteLn ('out');

try
    raise 'the frame stack is still sound';
except
    on e : String do WriteLn (e);
end

// A label is a name, so it folds [SRC-011].
goto FINISH;
WriteLn ('never a fourth time');
Finish:
WriteLn ('finish');
```

```console
$ algc conformance/0163-goto.a24
a
b
1234
01 done
out
the frame stack is still sound
finish
```

##### refusals/0163-goto-into-a-nested-block.a24

```algol24
goto Inside;

begin
    Inside:
    WriteLn ('unreachable');
end
```

```console
$ algc refusals/0163-goto-into-a-nested-block.a24
[ERROR] refusals/0163-goto-into-a-nested-block.a24: No label 'Inside' is in scope.
[ERROR] 1 | goto Inside;
[ERROR]   | ^^^^
Uncaught: No label 'Inside' is in scope.
exit: 70
```

##### refusals/0164-goto-out-of-a-subprogram.a24

```algol24
Home:
WriteLn ('at home');

procedure Wander ();
begin
    goto Home;
end

Wander ();
```

```console
$ algc refusals/0164-goto-out-of-a-subprogram.a24
[ERROR] refusals/0164-goto-out-of-a-subprogram.a24: No label 'Home' is in scope.
[ERROR] 6 |     goto Home;
[ERROR]   |     ^^^^
Uncaught: No label 'Home' is in scope.
exit: 70
```

**[STM-025]**  A `try` may end with a **`finally`**, whose statements run
**once, whenever control leaves the try**: by falling off the end of its body or
of the handler that ran; by an `Exit`, a `break`, a `continue` or a `goto` that
leaves it; and by a raise — after the handler that caught it, or, where none
did, **before the raise goes on**.

```
TryStmt = "try" Statements
          ( "except" Handlers [ "finally" Statements ] | "finally" Statements )
          "end" .
```

**A raise inside the `finally` takes the place of whatever was leaving**, as in
C# and Java. The statements run after the value of an `Exit` has been
evaluated, so a cleanup cannot change what is answered.

**`finally` closes the one statement rather than needing a second.** Delphi and
Free Pascal write `try … finally … end` and `try … except … end` as two
statements and make a program nest one inside the other to have both; this
`try` is already one statement with its handlers inside it [STM-017], so the
`finally` goes after them, where C# and Java put it.

⚠️ **A `finally` WITHOUT HANDLERS CATCHES NOTHING.** `try S finally F end` runs
`F` and lets the raise travel on; it is a cleanup and not a catch-all. The
distinction matters because a `try` written with no `on` arms and trailing
statements *is* a catch-all [STM-019], so the two forms sit one keyword apart.

**Leaving a `finally` by a jump is refused where it is written**, with
`Can't leave a 'finally' by 'Exit'.` and its siblings for `break`, `continue`
and `goto`. **Java permits a `return` there and discards the exception
silently** on its way out, which is the trap; C# refuses it and so does this.

**What is refused is a jump that LEAVES the cleanup.** A `break` or `continue`
of a loop written *inside* the `finally` is ordinary, a `goto` to a label
declared inside it is ordinary, and a subprogram declared inside it may `Exit`
as freely as any other — its jump leaves its own body. The check is the
Resolver's, as [STM-024]'s is.

**And a subprogram declared inside the `try` is not inside it when it runs**, so
its own `Exit` runs none of the try's cleanups: they run when the try is left,
and the call does not leave it. The machine ran them at every such `Exit` until
v0.9.0, `prism`'s P-53.

    conformance  0250-finally-runs-on-every-way-out.a24
    conformance  0251-a-raise-in-finally-replaces.a24
    conformance  0252-except-then-finally.a24
    conformance  0272-a-body-declared-in-a-try-is-not-in-it.a24
    refusals     0202-leaving-a-finally.a24
    refusals     0203-finally-is-a-keyword.a24

##### conformance/0250-finally-runs-on-every-way-out.a24

```algol24
// STM-025: the statements run once on every way out of the try.

function Guarded (Blow : Boolean) : String;
begin
    try
        if Blow then raise 'boom';
        Exit 'exited';
    finally
        WriteLn ('cleanup');
    end
    Exit 'fell through';
end

begin
    // An Exit through it.
    WriteLn (Guarded (false));

    // A raise through it, caught outside: the cleanup runs first.
    try
        WriteLn (Guarded (true));
    except
        on e : String do WriteLn ('caught ' + e);
    end

    // A break and a continue through it, and falling off the end.
    for var I := 0; I < 3; I := I + 1 do
    begin
        try
            if I = 1 then continue;
            if I = 2 then break;
            WriteLn ('body');
        finally
            WriteLn ('out ' + Str (I));
        end
    end
end
```

```console
$ algc conformance/0250-finally-runs-on-every-way-out.a24
cleanup
exited
cleanup
caught boom
body
out 0
out 1
out 2
```

##### conformance/0251-a-raise-in-finally-replaces.a24

```algol24
// STM-025: a raise in the finally takes the place of what was leaving, and a
// finally without handlers is a cleanup rather than a catch-all.

begin
    try
        try
            raise 'original';
        finally
            raise 'from the cleanup';
        end
    except
        on e : String do WriteLn ('caught ' + e);
    end

    // No handlers at all: the cleanup runs and the raise travels on.
    try
        try
            raise 'not swallowed';
        finally
            WriteLn ('cleanup');
        end
    except
        on e : String do WriteLn ('still caught ' + e);
    end
end
```

```console
$ algc conformance/0251-a-raise-in-finally-replaces.a24
caught from the cleanup
cleanup
still caught not swallowed
```

##### conformance/0252-except-then-finally.a24

```algol24
// STM-025: both in one try -- the handler runs, then the finally.  And a jump
// written inside the finally that does not LEAVE it is ordinary.

procedure Both (Blow : Boolean);
begin
    try
        if Blow then raise 'thrown';
        WriteLn ('quiet');
    except
        on e : String do WriteLn ('handled ' + e);
    finally
        for var I := 0; I < 3; I := I + 1 do
        begin
            if I = 1 then continue;
            if I = 2 then break;
            WriteLn ('  looping ' + Str (I));
        end

        function Inner () : Integer; begin Exit 7; end
        WriteLn ('  cleanup ' + Str (Inner ()));
    end
end

begin
    Both (false);
    Both (true);
end
```

```console
$ algc conformance/0252-except-then-finally.a24
quiet
  looping 0
  cleanup 7
handled thrown
  looping 0
  cleanup 7
```

##### refusals/0202-leaving-a-finally.a24

```algol24
// STM-025: an Exit out of a finally is refused where it is written.  break,
// continue and goto are refused in the same way and read the same, differing
// only in the word.

function Guarded () : Integer;
begin
    try
        WriteLn ('body');
    finally
        Exit 1;
    end

    Exit 0;
end

WriteLn (Str (Guarded ()));
```

```console
$ algc refusals/0202-leaving-a-finally.a24
[ERROR] refusals/0202-leaving-a-finally.a24: Can't leave a 'finally' by 'Exit'.
[ERROR] 10 |         Exit 1;
[ERROR]    |         ^^^^
Uncaught: Can't leave a 'finally' by 'Exit'.
exit: 70
```

##### conformance/0272-a-body-declared-in-a-try-is-not-in-it.a24

```algol24
// STM-025: a subprogram declared inside a try is not inside it when it runs,
// so its own Exit runs none of the try's cleanups.  The machine ran them at
// every call -- prism's P-53.

procedure Outer ();
begin
    var X : Integer := 5;

    try
        function Inner () : Integer; begin Exit X + 1; end
        class Kept; begin function Size () : Integer; begin Exit 3; end end

        WriteLn ('inner ', Inner ());
        WriteLn ('size ', Kept ().Size ());
    finally
        WriteLn ('outer cleanup');
    end
end

// Two trys around a subprogram, left by an Exit of their own: each cleanup
// runs once.
function Twice () : Integer;
begin
    try
        try
            function One () : Integer; begin Exit 1; end

            Exit One () + 1;
        finally
            WriteLn ('inner cleanup');
        end
    finally
        WriteLn ('second cleanup');
    end
end

Outer ();
WriteLn ('twice ', Twice ());

try
    function Top () : Integer; begin Exit 7; end

    WriteLn ('top ', Top ());
finally
    WriteLn ('top cleanup');
end
```

```console
$ algc conformance/0272-a-body-declared-in-a-try-is-not-in-it.a24
inner 6
size 3
outer cleanup
inner cleanup
second cleanup
twice 2
top 7
top cleanup
```

**[STM-026]**  A raise leaves the subprogram it happened in and reaches the
**nearest enclosing handler**, however many calls away that is. The handler runs
and the raise is over: what was interrupted does not resume.

A member a processor invoked **on the program's behalf** is no exception, and
that is the half worth writing down. An overloaded operator [EXP-020], a
`ToString` [CLS-009], a `Compare` [VAL-014], an `Elements` [TYP-011], a
`Get`/`Put` [COL-003] and a constructor reached through `New` [RT-034] are each
an ordinary call that happens to have been made from inside the language's own
machinery, so a raise in one travels exactly as a raise anywhere else does. The
`try` need not — and usually cannot — be inside the member: it is written around
the expression that provoked the call.

Nothing in this chapter said so until a processor disagreed, which is the
argument for the rule rather than for the case alone.

##### conformance/0254-a-protocol-raise-reaches-the-expression.a24

```algol24
// STM-026: an overloaded operator is an ordinary call, so a raise inside one
// reaches the handler written around the expression that provoked it -- and
// the protected statements do NOT resume afterwards.
class Money;
var
    Cents;

begin
    constructor Init (C : Integer);
    begin
        Cents := C;
    end

    operator + (Other : Money) : Money;
    begin
        if Other.Cents < 0 then raise 'a negative amount';

        Exit Money (Cents + Other.Cents);
    end

    function ToString () : String;
    begin
        Exit Str (Cents) + 'c';
    end
end

var Sum := Nil;

try
    Sum := Money (100) + Money (-5);

    WriteLn ('the protected statements resumed, which they must not');
except
    on e : String do WriteLn ('caught: ' + e);
end

WriteLn ('Sum is ' + Str (Sum));

// A SECOND such call after the handler, which is what tells a processor that
// merely survives the first from one that put itself back: nothing of the
// abandoned call may be waiting to be finished by this one.
WriteLn (Money (7) + Money (1));

WriteLn ('the last statement ran');
```

```console
$ algc conformance/0254-a-protocol-raise-reaches-the-expression.a24
caught: a negative amount
Sum is nil
8c
the last statement ran
```

---

## 11. Functions, procedures and closures

### 11.1 Declarations

**[FUN-001]**  A subprogram is declared `function` or `procedure`. Parameters
may be typed or untyped, and a return type is optional.

```
FunDecl  = ( "function" | "procedure" ) identifier "(" [ Params ] ")"
           [ ":" Type ] ";" [ Sections ] Block .
Params   = identifier [ ":" Type ] { "," identifier [ ":" Type ] } .
```

    unit         Parse Function
    unit         Parse Function No Open Parenthesis

##### conformance/0060-subprogram-declarations.a24

```algol24
// FUN-001: parameters may be typed or untyped, and a return type is optional.
function Bare (A);                     begin Exit A;     end
function Typed (A : Integer);          begin Exit A;     end
function Returns (A) : Integer;        begin Exit A;     end
function Both (A : Integer) : Integer; begin Exit A;     end
function None ();                      begin Exit 0;     end
procedure Proc (A);                    begin WriteLn (A); end

WriteLn (Bare (1));
WriteLn (Typed (2));
WriteLn (Returns (3));
WriteLn (Both (4));
WriteLn (None ());
Proc (5);

// FUN-002: a subprogram that returns without a value yields nil -- whether it
// falls off the end or exits bare.
function NoExit (); begin end
WriteLn (NoExit ());

procedure BareExit (); begin Exit; end
WriteLn (BareExit ());
```

```console
$ algc conformance/0060-subprogram-declarations.a24
1
2
3
4
0
5
nil
nil
```

**[FUN-002]**  A subprogram that returns without a value yields `nil`.

    conformance  0060-subprogram-declarations.a24

**[FUN-003]**  A **procedure** may not `Exit` a value. `Exit E;` inside one is
refused; `Exit;` and falling off the end are the ways a procedure returns, and
its result is always `nil` [FUN-002].

A **function** may `Exit` a value or not, and yields `nil` when it does not.

A function declared **inside** a procedure may still exit a value: the
restriction belongs to the body being parsed, not to everything within it.

The restriction is what makes the word mean something. Without it `procedure`
is a comment, and a reader cannot tell from a declaration whether a call has a
result worth using — which the C back end must also decide, and which every
caller must otherwise guard.

##### conformance/0111-procedure-cannot-exit-a-value.a24

```algol24
procedure Early (Stop);
begin
    WriteLn ('before');
    if Stop then Exit;
    WriteLn ('after');
end

Early (True);
Early (False);

// A function declared INSIDE a procedure may still exit a value -- the
// restriction is saved and restored around a body, not merely set.
procedure Outer ();
begin
    function Inner (); begin Exit 7; end
    WriteLn (Inner ());
end

Outer ();
```

```console
$ algc conformance/0111-procedure-cannot-exit-a-value.a24
before
before
after
7
```

##### refusals/0031-procedure-cannot-exit-a-value.a24

```algol24
procedure P ();
begin
    Exit 7;
end

WriteLn (P ());
```

```console
$ algc refusals/0031-procedure-cannot-exit-a-value.a24
[ERROR] refusals/0031-procedure-cannot-exit-a-value.a24: A procedure cannot exit a value.
[ERROR] 3 |     Exit 7;
[ERROR]   |     ^^^^
Uncaught: A procedure cannot exit a value.
exit: 70
```

**[FUN-004]**  A declaration may not have more than 255 parameters:
`Can't have more than 255 parameters.`

    unit         Parse Function More Than 255 Parameters

##### refusals/0024-too-many-parameters.a24

```algol24
function Wide (P0, P1, P2, P3, P4, P5, P6, P7, P8, P9, P10, P11, P12, P13, P14, P15, P16, P17, P18, P19, P20, P21, P22, P23, P24, P25, P26, P27, P28, P29, P30, P31, P32, P33, P34, P35, P36, P37, P38, P39, P40, P41, P42, P43, P44, P45, P46, P47, P48, P49, P50, P51, P52, P53, P54, P55, P56, P57, P58, P59, P60, P61, P62, P63, P64, P65, P66, P67, P68, P69, P70, P71, P72, P73, P74, P75, P76, P77, P78, P79, P80, P81, P82, P83, P84, P85, P86, P87, P88, P89, P90, P91, P92, P93, P94, P95, P96, P97, P98, P99, P100, P101, P102, P103, P104, P105, P106, P107, P108, P109, P110, P111, P112, P113, P114, P115, P116, P117, P118, P119, P120, P121, P122, P123, P124, P125, P126, P127, P128, P129, P130, P131, P132, P133, P134, P135, P136, P137, P138, P139, P140, P141, P142, P143, P144, P145, P146, P147, P148, P149, P150, P151, P152, P153, P154, P155, P156, P157, P158, P159, P160, P161, P162, P163, P164, P165, P166, P167, P168, P169, P170, P171, P172, P173, P174, P175, P176, P177, P178, P179, P180, P181, P182, P183, P184, P185, P186, P187, P188, P189, P190, P191, P192, P193, P194, P195, P196, P197, P198, P199, P200, P201, P202, P203, P204, P205, P206, P207, P208, P209, P210, P211, P212, P213, P214, P215, P216, P217, P218, P219, P220, P221, P222, P223, P224, P225, P226, P227, P228, P229, P230, P231, P232, P233, P234, P235, P236, P237, P238, P239, P240, P241, P242, P243, P244, P245, P246, P247, P248, P249, P250, P251, P252, P253, P254, P255);
begin
    Exit P0;
end
```

```console
$ algc refusals/0024-too-many-parameters.a24
Uncaught: Can't have more than 255 parameters.
exit: 70
```

### 11.2 Parameters and results

**[FUN-005]**  A call checks the number of arguments — see [EXP-011] — unless
the subprogram's **last parameter is a `List of T`**, which **gathers** the
trailing arguments into a list. `Log ('warn', 1, 2)` is `Log ('warn', [1, 2])`,
and `Log ('warn')` is `Log ('warn', [])`.

**An element type is what makes a parameter absorbing**, so a bare `List`
does not gather. There would be nothing to check the gathered arguments
against, and it leaves `List` as the spelling for a parameter that wants the
list itself and nothing else.

**The element type replaces the arity check and is stricter than it.**
`Log ('warn', 1, 2, 'red')` against `List of Integer` is still refused, because
the stray argument is not an Integer — and it is refused with *No matching
signature for function.* rather than a count, which would name the wrong thing.

**Gathering nothing yields the empty list.** That is structural and not a
default: absorbing none gives `[]` by the same rule that absorbing three gives
a list of three. It is what makes `WriteLn ()` an ordinary call [RT-001].

**No new syntax, and that is the design rather than an economy.** The
declaration already says `List of T` [VAR-008]; absorption is a *reading* of a
type that exists, not a marker added to it. It became possible only when
element types were admitted on parameters — before that a bare `List` carried
no element type.

    conformance  0049-call-failures.a24

##### conformance/0158-varargs-from-an-element-type.a24

```algol24
function Total (Label : String, Items : List of Integer) : Integer;
var
    Sum : Integer := 0;

begin
    for var I := 0; I < Items.Length; I := I + 1 do Sum := Sum + Items[I];

    Exit Sum;
end

WriteLn (Total ('a', 1, 2, 3));

// Gathering NOTHING yields the empty list. It is STRUCTURAL and not a
// default: absorbing none gives [] by the same rule that absorbing three gives
// a list of three.
WriteLn (Total ('a'));

// An exact match is preferred [EXP-014], so the list is passed rather than
// gathered into a second list holding it.
WriteLn (Total ('a', [1, 2, 3]));

// An ELEMENT TYPE is what makes a parameter absorbing, so a bare 'List' does
// not absorb -- there would be nothing to check the gathered arguments against,
// and it leaves 'List' as the spelling for a parameter that wants the list
// itself and nothing else.
procedure Bare (Items : List);
begin
    WriteLn (Items.Length);
end

Bare ([4, 5]);

try
    Bare (4, 5);
except
    on e : String do WriteLn (e);
end

// The element type REPLACES the arity check and is stricter than it: the
// stray argument is refused because it is not an Integer, not because there
// are too many.
try
    WriteLn (Total ('a', 1, 2, 'red'));
except
    on e : String do WriteLn (e);
end

// A fixed-arity signature beats an absorbing one. That is not a rule of its
// own -- it is the pass order [EXP-014], since absorption is the third pass and
// never runs when either of the first two found something.
procedure Pick (A : Integer, B : Integer);
begin
    WriteLn ('fixed');
end

procedure Pick (Ns : List of Integer);
begin
    WriteLn ('gathered ' + Str (Ns.Length));
end

Pick (1, 2);
Pick (1, 2, 3);
Pick ([9]);
Pick ();

// And a method absorbs on the same terms, selected up the whole class chain.
class Logger;
begin
    constructor Init (); begin end

    procedure Log (Level : String, Items : List of Integer);
    begin
        WriteLn (Level + ' ' + Str (Items.Length));
    end
end

var L := Logger ();

L.Log ('warn', 1, 2);
L.Log ('warn', [1, 2]);
L.Log ('warn');
```

```console
$ algc conformance/0158-varargs-from-an-element-type.a24
6
0
6
2
Expected 1 arguments but got 2.
No matching signature for Total.
fixed
gathered 3
gathered 1
gathered 0
warn 2
warn 2
warn 0
```

**[FUN-006]**  A subprogram's declared parameter types are enforced on every
call, whether it is a top-level subprogram or a method. A parameter is an
assignment context [VAR-017], so an argument must have the declared type, widen
to it [VAR-004], or be `nil` [VAR-005].

**One rule, one path.** Signature comparison used to run only when the callee
had an *owner* — that is, only for a method — so a top-level subprogram fell
through to an arity check and its annotation was a contract in one place and
decoration in the other. `Fits` is asked of every declared subprogram now.

A **native** is still matched on arity alone, and correctly: its parameters
are not declared in this language, so it has a signature only in the sense of a
count.

    conformance  0137-parameters-match-on-signature.a24

##### refusals/0042-top-level-parameter-type.a24

```algol24
function G (N : Integer); begin Exit N; end

WriteLn (G ('a string'));
```

```console
$ algc refusals/0042-top-level-parameter-type.a24
Uncaught: No matching signature for G.
exit: 70
```

**[FUN-007]**  A **method's** parameter types **are** enforced, because a method
goes through overload selection [EXP-013]. Passing a String where `Integer` is
declared is `No matching signature for M.Take.` — the method and its class
[EXP-014], since the count is right and the type is the fault.

##### refusals/0025-method-parameter-type-is-enforced.a24

```algol24
class M;
begin
    function Take (N : Integer); begin Exit N; end
end

WriteLn (M ().Take ('a string'));
```

```console
$ algc refusals/0025-method-parameter-type-is-enforced.a24
Uncaught: No matching signature for M.Take.
exit: 70
```

**[FUN-008]**  A declared **return** type **is** enforced. `Exit` of a value
that does not fit is `Type mismatch!`

##### refusals/0026-return-type-is-enforced.a24

```algol24
function F () : Integer;
begin
    Exit 'a string';
end

WriteLn (F ());
```

```console
$ algc refusals/0026-return-type-is-enforced.a24
[ERROR] refusals/0026-return-type-is-enforced.a24: Expected Integer, found String.
[ERROR] 3 |     Exit 'a string';
[ERROR]   |     ^^^^
Uncaught: Expected Integer, found String.
exit: 70
```

### 11.3 Closures

**[FUN-009]**  A nested subprogram captures the enclosing variables **by
reference**, and the capture outlives the call that created it. A function
returning a nested one hands back something that keeps reading and writing the
same variable.

⚠️ **A CAPTURE IS THE FURTHEST BINDING A NESTED SUBPROGRAM HAS, NOT THE
NEAREST, and reading it first is a silent wrong answer.** Its own parameters and
its own locals are its own, however the enclosing frame spells them: a nested
`Inner (Width : Integer)` declared in a body that also declares a `Width` reads
**4** and not the outer string. An implementation holding captures in cells
reaches for them by name, and the C back end asked the cells before its own
locals — so such a parameter read the enclosing variable, and an assignment to
such a local **wrote** it, leaving the enclosing frame changed by a subprogram
that never mentioned it. Nothing was reported either way, in either direction.
A name the nested subprogram does *not* declare is still the enclosing one, by
reference, which is what this rule is about.

    conformance  0244-a-nested-name-is-not-a-capture.a24

##### conformance/0244-a-nested-name-is-not-a-capture.a24

```algol24
// FUN-009: a capture is the FURTHEST binding a nested subprogram has, not the
// nearest.  Its own parameter and its own local of a captured name are its own,
// and reading or writing one must not reach the enclosing frame's.

procedure Outer ();
begin
    // Declared first, so the names below are captures by the time it runs.
    procedure Inner (Width : Integer);
    begin
        var Scale := 10;

        WriteLn ('inner reads:  ', Width, ' ', Scale);

        // THE WRITE IS WHERE IT DID DAMAGE: this wrote the enclosing Scale.
        Scale := Scale + 1;

        WriteLn ('inner writes: ', Scale);
    end

    var Width := 'the outer width';
    var Scale := 'the outer scale';

    Inner (4);

    WriteLn ('outer after:  ', Width, ' ', Scale);

    // The capture itself is untouched: a name the nested subprogram does NOT
    // declare is still the enclosing one, by reference [FUN-009].
    procedure Bump ();
    begin
        Scale := Str (Scale) + ' bumped';
    end

    Bump ();

    WriteLn ('captured:     ', Scale);
end

Outer ();
```

```console
$ algc conformance/0244-a-nested-name-is-not-a-capture.a24
inner reads:  4 10
inner writes: 11
outer after:  the outer width the outer scale
captured:     the outer scale bumped
```

**A HANDLER's variable is one of those enclosing variables** [STM-017], and a
nested subprogram may be declared inside a handler arm and capture it. Neither
is apparent from the shape of the code, and an implementation that holds
captured locals in cells has to put the raised value in one like any other
local — the bytecode machine did not, and a handler's own first read answered
`Undefined property 'Held'`, naming an internal field at a program that has no
such name. Any `try` in a frame declaring a nested subprogram, which no other
case reaches.

    conformance  0209-a-handler-variable-is-captured.a24

##### conformance/0209-a-handler-variable-is-captured.a24

```algol24
// A frame that declares a nested subprogram holds its locals in cells, so a
// nested one can capture them by reference [FUN-009].  A HANDLER's variable is
// such a local, and a nested subprogram may be declared inside a handler arm
// and capture it -- neither of which the shape of the code makes obvious.

procedure Caught ();
var Kept := 'kept';
begin
    // The nested subprogram is what makes every local of this frame a cell.
    function Peek () : String;
    begin
        Exit Kept;
    end

    try
        raise 'thrown';
    except
        on e : String do WriteLn ('caught ', e);
    end

    // The frame survives its own handler: the local still reads, and so does
    // the capture.
    WriteLn (Kept, ' ', Peek ());
end

Caught ();

// A caught RUNTIME error, which arrives the same way [STM-020].
procedure Arity ();
var N := 7;
begin
    function Twice (M : Integer) : Integer;
    begin
        Exit M * 2 + N;
    end

    try
        WriteLn (Twice (1, 2));
    except
        on e : String do WriteLn ('caught ', e);
    end

    WriteLn ('N is ', N);
end

Arity ();

// And a nested subprogram declared INSIDE a handler arm, capturing both the
// handler's own variable and a local of the frame around it.
procedure Inside ();
var Tag := 'tag';
begin
    try
        raise 'reason';
    except
        on e : String do
        begin
            function Describe () : String;
            begin
                Exit Tag + '/' + e;
            end

            WriteLn (Describe ());
        end
    end

    WriteLn ('Tag is ', Tag);
end

Inside ();
```

```console
$ algc conformance/0209-a-handler-variable-is-captured.a24
caught thrown
kept kept
caught Expected 1 arguments but got 2.
N is 7
tag/reason
Tag is tag
```

**And an arm reads the captures of its OWN frame, however far below it the
raise came from.** A raise unwinds into the frame that opened the `try`, which
need not be the frame that raised — so everything the arm needs in order to run
has to be restored from the region rather than left as the raising frame had
it. That is one step past the case above, and it takes four things at once: a
nested subprogram that captures, a `try` inside it, a raise from a **deeper**
frame, and an arm or a cleanup that reads a capture. `0209` has the first two
and raises in the capturing frame itself, which is why it passed throughout.

⚠️ **The bytecode machine answered `Index N out of range 0..-1.` until
v0.7.1** — it restored the chunk, the frame, the base and the stack depth into
the handler and not the captured cells, so an arm read the **raising** frame's
cells, which were the empty list wherever that frame captured nothing.
`algol24-library`'s L-10, met by a thread whose cleanup released a lock after
`Close` unwound it from inside `Sleep` — several frames below the body, which
is what made the two frames differ. Reachable with no coroutine in the
program, and so since long before coroutines existed.

    conformance  0263-an-arm-reads-its-own-frames-captures.a24

##### conformance/0263-an-arm-reads-its-own-frames-captures.a24

```algol24
// [FUN-009]: a raise unwinds into the frame that opened the `try`, which may
// not be the frame that raised -- and where the two differ, the arm still
// reads the captures of its OWN frame.  Four things at once are needed: a
// nested subprogram that captures, a `try` inside it, a raise from a DEEPER
// frame, and an arm or a cleanup that reads a capture.  conformance/0209 has
// the first two and raises in the capturing frame, which is the easy case.
procedure Deep ();
begin
    raise 'from a frame that captured nothing';
end

procedure Outer ();
begin
    var Held  := 'captured';
    var Steps := '';

    procedure Arm ();
    begin
        try
            Deep ();
        except
            on e : String do WriteLn ('arm reads:     ' + Held);
        end
    end

    procedure Cleanup ();
    begin
        try
            try
                Deep ();
            finally
                Steps := Steps + 'cleanup read ' + Held + '; ';
            end
        except
            on e : String do WriteLn ('cleanup ran:   ' + Steps);
        end
    end

    Arm ();
    Cleanup ();

    WriteLn ('outer after:   ' + Held + ' / ' + Steps);
end

Outer ();
```

```console
$ algc conformance/0263-an-arm-reads-its-own-frames-captures.a24
arm reads:     captured
cleanup ran:   cleanup read captured; 
outer after:   captured / cleanup read captured; 
```

**A CLASS declared in a body is one of that frame's locals as well**, and so is
a singleton: the class stays where it was made and that slot *is* the local,
exactly as a `var`'s value does. So in a frame that declares a nested
subprogram, every read of the class's name goes through a box — and
constructing the class is enough to ask whether it was put in one.

⚠️ **THREE PROCESSORS, TWO DEFECTS, AND NEITHER WAS REPORTED AS THIS.** The
bytecode machine did not box it, so a raw class in the slot answered
`Undefined property 'Held'` — an internal field named at a program that has no
such name. The C back end did not emit the construction at all: its survey of
which classes a file declares walked a unit's **top-level** statements, so a
class in a body had its handle emitted and its construction refused as
`Undefined variable 'Thing'`, which was DEF-41 and the sixth site of that
correction. Both are fixed in v0.7.2, and `algol24-library`'s L-10 is what
brought them to light — a `Thread` subclass declared inside a test block that
also declares nested subprograms.

    conformance  0264-a-class-in-a-body-is-a-local.a24

##### conformance/0264-a-class-in-a-body-is-a-local.a24

```algol24
// [FUN-009]: a frame that declares a nested subprogram boxes EVERY local, and
// a class declared in a body is one of them -- the class stays where it was
// made and that slot is the local, exactly as a `var`'s value does.  So every
// read of the name goes through the box, and constructing the class is enough
// to ask whether it was put in one.
procedure Outer ();
begin
    var Held := 'captured';

    procedure Nested ();
    begin
        WriteLn ('nested sees:   ' + Held);
    end

    class Thing;
    var N : Any;
    begin
        constructor Init (N : Any);
        begin
            this.N := N;
        end
    end

    class Child (Thing);
    begin
    end

    Nested ();

    var T := Thing (5);
    var C := Child (6);

    WriteLn ('own field:     ' + Str (T.N));
    WriteLn ('through a parent: ' + Str (C.N));
    WriteLn ('and the capture:  ' + Held);
end

Outer ();
```

```console
$ algc conformance/0264-a-class-in-a-body-is-a-local.a24
nested sees:   captured
own field:     5
through a parent: 6
and the capture:  captured
```

**A `for … in` loop variable is one of that frame's locals too**, and it is
worth its own case for the reason the handler's variable above was: the loop's
own machinery reads it without going through the name, so only the loop
**body** mentioning it asks whether it was captured correctly. `prism`
reported a program of this shape failing on the machine where the other two
processors ran it.

##### conformance/0231-a-for-in-variable-is-boxed.a24

```algol24
// FUN-009: a frame that declares a nested subprogram boxes its locals so the
// capture outlives the call -- and a `for ... in` loop variable is one of
// them.  Reading it from the loop BODY is what asks the question, because the
// loop's own machinery never reads it by name.
procedure OverAList ();
begin
    var Held := 7;

    for var Each in [1, 2] do WriteLn ('list ' + Str (Each));

    function Read () : Integer; begin Exit Held; end

    WriteLn (Read ());
end

// The same over a String, where the variable is a Char rather than an
// Integer -- a different kind in the slot, the same question about it.
procedure OverAString ();
begin
    var Held := 8;

    for var Each in 'ab' do WriteLn ('char ' + Str (Each));

    function Read () : Integer; begin Exit Held; end

    WriteLn (Read ());
end

// And the loop variable survives being ASSIGNED inside the body, which is
// what the per-iteration write has to go through the box to allow.
procedure Assigned ();
begin
    var Held := 9;

    for var Each in [1, 2] do
    begin
        Each := Each * 10;
        WriteLn ('tenfold ' + Str (Each));
    end

    function Read () : Integer; begin Exit Held; end

    WriteLn (Read ());
end

OverAList ();
OverAString ();
Assigned ();
```

```console
$ algc conformance/0231-a-for-in-variable-is-boxed.a24
list 1
list 2
7
char a
char b
8
tenfold 10
tenfold 20
9
```

**A BLOCK'S LOCAL AT A PROGRAM'S TOP LEVEL IS ONE OF THEM TOO, and that is
where both back ends stopped.** A program's own `begin … end`, a loop body and
an `if` arm each open a scope, and a subprogram declared in one captures that
scope's variables exactly as a subprogram nested in another does — a closure
made in a loop and called after it is the ordinary reason to write that. The
tree walker ran it from the start; the machine answered
`Undefined variable` and the C back end refused the read by name.

**A top-level `var` is NOT one of them, which is what makes the question
per-scope rather than per-program.** A declaration at the top level binds a
global, so there is nothing to capture; only a scope opened inside the top
level has locals at all. An implementation that decides this once for the whole
program therefore gets one of the two wrong.

**It was uneven in a way that pointed at the parse rather than the loop**: a
counted `for` is a block wrapping a loop, to scope its variable, so that one
form worked in the C back end while a plain `while` did not — the same
program, two shapes. `prism` reported the `for … in` form.

    conformance  0239-a-top-level-block-is-captured.a24

##### conformance/0239-a-top-level-block-is-captured.a24

```algol24
// FUN-009: a subprogram declared in a scope at the PROGRAM's top level
// captures that scope's variables, and the capture outlives the iteration
// that made it -- which is the whole reason to collect closures in a loop.
var Calls := [];

for var Word in ['first', 'second'] do
begin
    var Named := Word;

    procedure Say (); begin WriteLn (Named); end

    Calls.Add (Say);
end

// Called AFTER the loop, so each must have kept its own iteration's value
// [FUN-010] rather than the last.
while Calls.Length > 0 do
begin
    var Next := Calls[0];
    Calls.RemoveAt (0);
    Next ();
end

// A plain block at the top level is the same question with no loop in it.
begin
    var Held := 'from a plain block';
    procedure Show (); begin WriteLn (Held); end
    Show ();
end

// And such a block hoists its declarations, so two subprograms in it reach
// each other in both directions -- under a LABEL, which wraps what it labels
// and so is one more thing the walk has to look inside.
Outer: for var N in [4] do
begin
    function Even? (K : Integer) : Boolean;
    begin
        if K = 0 then Exit True;

        Exit Odd? (K - 1);
    end

    function Odd? (K : Integer) : Boolean;
    begin
        if K = 0 then Exit False;

        Exit Even? (K - 1);
    end

    WriteLn (Str (Even? (N)));
end
```

```console
$ algc conformance/0239-a-top-level-block-is-captured.a24
first
second
from a plain block
true
```

##### conformance/0061-closures.a24

```algol24
function MakeCounter ();
var Count : Integer := 0;
begin
    function Next ();
    begin
        // FUN-009: the enclosing variable is captured BY REFERENCE, and the
        // capture outlives the call that created it.
        Count := Count + 1;
        Exit Count;
    end

    Exit Next;
end

var A := MakeCounter ();
WriteLn (A ());
WriteLn (A ());
WriteLn (A ());

// FUN-010: each call to the enclosing subprogram creates a FRESH set of
// captured variables.  Two counters do not share a count.
var B := MakeCounter ();
WriteLn (B ());
WriteLn (A ());
```

```console
$ algc conformance/0061-closures.a24
1
2
3
1
4
```

**[FUN-010]**  Each call to the enclosing subprogram creates a **fresh** set of
captured variables. Two counters made the same way do not share a count.

    conformance  0061-closures.a24

### 11.4 Subprograms as values

**[FUN-011]**  A subprogram's name used without a call is a value. It may be
assigned to a variable, passed as an argument, stored in a collection, and
called from wherever it comes to rest.

**A BUILT-IN's name too** [RT-001]. `var F := Length; F ('abc')` **is** host
`Length` — the value reaches the same operation a direct call reaches, rather
than a second implementation that would have to agree with the first forever.
That is the guarantee each processor keeps its own way: the interpreter's
built-ins are one class with a case, the machine sends `OP_BUILTIN`'s name to
the host's own, and the C back end calls a thunk onto the same `alg_*`.

**One value serves every count the built-in takes.** `Str` answers one, two or
three arguments [RT-028], and the held value answers all three; a count none of
them takes complains exactly as a direct call would —
`Expected 1, 2 or 3 arguments but got 0.` and not a selection failure, since
what is wrong is the count and nothing about the types. `Write` and `WriteLn`
take any count and join what they are given.

**It is INTERNED, and that is required rather than an optimisation.** These
compare by identity [VAL-011], so `Length = Length` is true only if both reads
answer one value — and across units as well as within one, since a built-in is
one name in the one scope every file encloses [MOD-011].

**A declaration of the name still takes over the counts it declares** [RT-027]:
where a program declares `Length (A, B)`, holding the name answers the
declaration at two arguments and the built-in keeps one.

    unit         Interpret Local Function
    conformance  0216-a-builtin-held-as-a-value.a24

##### conformance/0216-a-builtin-held-as-a-value.a24

```algol24
// FUN-011: a subprogram's name without parentheses is a value, and a built-in's
// name is a name like any other [RT-001].  The C back end had no arm for this
// at all: the name fell through to 'Undefined variable', which is a WRONG
// ANSWER about a name that is perfectly well defined.
var L := Length;
WriteLn (L ('abcd'));

var C := Copy;
WriteLn (C ('abcdef', 1, 3));

// One value serves every count the built-in takes [RT-028].
var S := Str;
WriteLn (S (7));
WriteLn (S (2.5, 2));

// Write and WriteLn take any count and join what they are given.
var W := WriteLn;
W ('held');
W ('two', 'args');

// INTERNED: these compare by identity [VAL-011], so two reads of one built-in
// must answer one value, and two different built-ins must not.
WriteLn (Str (Length = Length));
WriteLn (Str (Length = Copy));

// The value reaches the same built-in a direct call reaches, so a wrong count
// complains exactly as the direct call would.
try
    WriteLn (S ());
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0216-a-builtin-held-as-a-value.a24
4
bcd
7
2.50
held
twoargs
true
false
Expected 1, 2 or 3 arguments but got 0.
```

##### conformance/0062-subprograms-as-values.a24

```algol24
function Double (N); begin Exit N * 2; end
function Triple (N); begin Exit N * 3; end

// Assigned to a variable and called from there.
var F := Double;
WriteLn (F (5));

// Passed as an argument.
function Apply (G, N); begin Exit G (N); end
WriteLn (Apply (Triple, 5));

// Stored in a collection and called from where it came to rest.
var Ops := [Double, Triple];
WriteLn (Ops[0] (7));
WriteLn (Ops[1] (7));

var ByName := ['double' : Double];
WriteLn (ByName.Get ('double') (9));
```

```console
$ algc conformance/0062-subprograms-as-values.a24
10
15
14
21
18
```

### 11.5 Nesting

**[FUN-013]**  A **top-level** subprogram overloads on the whole signature,
exactly as a method does [EXP-013]. Several may share a name where their
signatures differ, and the call selects between them at run time from the
arguments actually passed.

```
function Area (N : Integer);              begin Exit 'integer';      end
function Area (S : String);               begin Exit 'string';       end
function Area (A : Integer, B : Integer); begin Exit 'two integers'; end
```

**Two declarations claiming the SAME signature are still a duplicate**, and
the *parameter* types alone decide it. A return type does not distinguish an
overload — selection happens from the arguments, so two subprograms differing
only in what they return could never be told apart at a call. Neither do the
parameter names: `Take (A : Integer)` and `Take (B : Integer)` are one
signature, not two.

**A class body is held to the same rule**, which the first sentence above
already implies: a method overloads on the whole signature, so two methods of
one name and signature are a duplicate there too. Nothing could ever select the
second — the first would win every call while the second went on reading as live
code. Overriding an **inherited** method of the same signature is untouched;
that is a subclass saying which body it means, not two bodies competing in one.

**That is not contradicted by named arguments** [EXP-013], and the
distinction is worth keeping straight. Names cannot make two identical
signatures into an overload set; what they do is let a *call* say which of
several genuinely different signatures it means, which is a question about the
call site rather than about the declarations.

The environment binds one name to one value, which is what made the
restriction look structural. The value can be a **set** of subprograms, and the
call selects from it exactly as a method call selects from a class's methods —
the mechanism was already here.

Nothing in this specification ever restricted overloading to methods.
[EXP-013] and [EXP-014] describe selection without qualification; the
restriction lived in two of this document's own notes and in a comment in
`compiler/Resolver.a24`, none of which was a rule.

##### conformance/0138-top-level-overloading.a24

```algol24
function Take (I : Integer);              begin Exit 'integer'; end
function Take (S : String);               begin Exit 'string';  end
function Take (C : Char);                 begin Exit 'char';    end
function Take (A : Integer, B : Integer); begin Exit 'two';     end

WriteLn (Take (1));
WriteLn (Take ('ab'));
WriteLn (Take ('a'));
WriteLn (Take (1, 2));

// Selection is at RUN TIME, from the value actually passed.  A's declared
// type is Any; no static rule could reach the Integer overload from that.
var A : Any := 1;
WriteLn (Take (A));

var B : Any := 'ab';
WriteLn (Take (B));

// An exact match is preferred over a widened one [EXP-014], so the Char
// argument takes the Char overload rather than the String one.
WriteLn (Take ('a'));
```

```console
$ algc conformance/0138-top-level-overloading.a24
integer
string
char
two
integer
string
char
```

##### conformance/0198-overloads-through-an-import.a24

```algol24
// FUN-013: an overload set is selected from wherever the name is visible, an
// import included [MOD-005].  The declaring unit emits the set and one symbol
// per signature beside it, so a call from another unit has to name the set --
// see Annex C's C-40, where it named a symbol that was never emitted and the
// generated C did not compile.
uses 'modules/Overloads';

WriteLn (Same (1));
WriteLn (Same ('ab'));
WriteLn (Same (1, 2));

// Selection is at RUN TIME, from the value actually passed, through an import
// exactly as within a file.
var Held : Any := 'ab';
WriteLn (Same (Held));

// And as a value, called from where it came to rest [FUN-011].
var F := Same;
WriteLn (F (7));
```

```console
$ algc conformance/0198-overloads-through-an-import.a24
integer
string
two
string
integer
```

##### refusals/0043-same-signature-twice.a24

```algol24
function F (N : Integer); begin Exit 1; end
function F (M : Integer); begin Exit 2; end
```

```console
$ algc refusals/0043-same-signature-twice.a24
[ERROR] refusals/0043-same-signature-twice.a24: 'F' is already defined.
[ERROR] 2 | function F (M : Integer); begin Exit 2; end
[ERROR]   |          ^
Uncaught: 'F' is already defined.
exit: 70
```

##### refusals/0186-duplicate-method-signature.a24

```algol24
class C;
begin
    procedure Twin (A : Integer, B : Integer); begin end
    procedure Twin (X : Integer, Y : Integer); begin end
end
```

```console
$ algc refusals/0186-duplicate-method-signature.a24
[ERROR] refusals/0186-duplicate-method-signature.a24: 'Twin' is already defined.
[ERROR] 4 |     procedure Twin (X : Integer, Y : Integer); begin end
[ERROR]   |               ^^^^
Uncaught: 'Twin' is already defined.
exit: 70
```

**[FUN-012]**  Subprograms may be declared inside subprograms, to any depth.

##### conformance/0063-nesting.a24

```algol24
function Outer ();
begin
    function Middle ();
    begin
        function Inner ();
        begin
            Exit 3;
        end

        Exit Inner () + 20;
    end

    Exit Middle () + 100;
end

WriteLn (Outer ());
```

```console
$ algc conformance/0063-nesting.a24
123
```

##### conformance/0148-a-function-inside-a-method.a24

```algol24
class Box;
var
    N : Integer := 5;

begin
    function Twice ();
    begin
        function Helper ();
        begin
            Exit N * 2;
        end

        Exit Helper ();
    end

    function Bump (By : Integer);
    begin
        function Add (X);
        begin
            this.N := this.N + X;
            Exit this.N;
        end

        Exit Add (By);
    end
end

var B := Box ();

WriteLn (B.Twice ());
WriteLn (B.Bump (3));
WriteLn (B.N);
WriteLn (B.Twice ());
```

```console
$ algc conformance/0148-a-function-inside-a-method.a24
10
8
8
16
```

**EACH SUCH DECLARATION BELONGS TO THE BODY THAT MAKES IT, so two methods may
each declare one of the same name.** A nested subprogram is a local
declaration like a `var`, and nothing about a method makes it less of a body
than an ordinary subprogram — two classes whose constructors each declare a
`Heard` are declaring two different things, exactly as two procedures would
be. [TST-001] states the same for two test blocks, which is where a processor
first got this wrong; `prism` reported it again for methods.

**It reaches across units as well as within a file**, and further than it
looks: two units may each declare a class of one name [MOD-016], so the same
pair of nested declarations can meet at a LINK rather than inside one
translation unit. A nested subprogram cannot be named from outside the body
that declares it, which is what settles how it must be emitted.

    conformance  0240-two-methods-name-one-nested.a24

##### conformance/0240-two-methods-name-one-nested.a24

```algol24
uses 'modules/Walkers';
uses 'modules/Spinners';

// FUN-012: a method is a body, so each of these declares its OWN Heard --
// held in a field so that the call happens after the constructor returned,
// which is what makes the capture observable [FUN-009].
class Left;
public:
var Hook;
begin
    constructor Init ();
    begin
        function Heard () : String; begin Exit 'left'; end

        Hook := Heard;
    end
end

class Right;
public:
var Hook;
begin
    constructor Init ();
    begin
        function Heard () : String; begin Exit 'right'; end

        Hook := Heard;
    end
end

WriteLn (Left ().Hook ());
WriteLn (Right ().Hook ());

// And the same pair again in two units, each declaring a class of one name
// with a method declaring a nested subprogram of one name -- the shape that
// meets at a link rather than in a file.
WriteLn (MadeWalker ().Hook ());
WriteLn (MadeSpinner ().Hook ());
```

```console
$ algc conformance/0240-two-methods-name-one-nested.a24
left
right
walkers
spinners
```

**[FUN-014]**  A subprogram may name a **C function** instead of having a body.
It is written `external` and a symbol, optionally saying which library the
symbol is in:

```
function TextLength (S : String) : Integer;       external 'strlen';
function Power (X : Double, Y : Double) : Double; external 'pow' in 'libm';
procedure Release (P : Pointer);                  external 'free';
```

Without a library the symbol is looked for in the **running program**, which
covers libc and anything already linked. The declared types say how the
arguments are marshalled: an Integer or a Boolean passes as a machine word, a
Double as a double, a String as a NUL-terminated C string, and a `Pointer` as
itself [TYP-013].

**A parameter or result declared `Single` is a C `float`**, which is the one
place that word means anything [TYP-014]. An argument is rounded to binary32
on the way out, by the rule `Buffer.PutSingle` writes one with [RT-022] — a
parameter being an assignment context [VAR-017] — and a result is widened back
exactly, every binary32 being a Double. It exists because a C API that takes
floats cannot otherwise be declared at all: a `Double` there puts eight bytes
where the callee reads four, and a name the marshalling does not know passes
as a machine word. Nothing in the language changes, which is why `Single` is
not a type: the declaration is read, the four bytes are formed at the
boundary, and no value ever carries the precision.

⚠️ **`Single` IS NOT UNDERSTOOD IN AN ELEMENT TYPE**, because a foreign type is
read from the base name alone — `List of Single` would ask for a C float
nowhere, so it is refused along with every other position [TYP-014].

⚠️ **"ALREADY LINKED" IS A PROPERTY OF THE BUILD AND NOT OF THE LANGUAGE**, and
two things have to be true of it. The library must be **loaded** — a linker that
drops one nothing references leaves its symbols nowhere, which is why a
processor offering this has to reference the C library's math itself rather than
merely pass `-lm`. And a symbol compiled **into the program** must be
*exported*: an executable's own symbols do not enter the table a by-name lookup
searches unless it was linked to export them, so `-rdynamic` on ELF and
`--export-all-symbols` on PE, where Mach-O needs nothing. Neither is
discoverable from the program text, and a build that gets either wrong fails at
the call rather than at the link.

**That is a conformance limit worth naming**: this rule can be satisfied or not
by how a correct program is *built*, which is true of nothing else in this
specification. A processor can only answer for the binary it is, and
`./installed.sh` is where this implementation holds itself to both halves.

**THE LANGUAGE DEFINES THE CALL AND NOT THE CALLEE**, and this is the first
place that sentence has been needed. What a foreign function does, whether the
symbol exists, and whether the declared types match the C ones are all outside
this specification and cannot be checked by it. A declaration that misdescribes
a C signature is undefined behavior in the ordinary C sense — the conformance
corpus tests that a call is *made*, never what it reaches.

**Both processors go through one implementation.** The tree-walker cannot
call C, but it runs inside a C program, so the marshalling is in the runtime and
the interpreter reaches it through a built-in while a compiled program calls it
directly. Neither can drift from the other because there is nothing to drift.

**A foreign call is available only in a build that has one** [INI-008]. The
default build has no libffi and no `dlopen`, and reports `Foreign calls are not
available in this build: 'X' cannot be reached.` The **bootstrap** therefore
still needs a C compiler and nothing else, which is what that constraint has
always been about.

**`in` rather than a keyword of its own.** The word is already reserved
[LEX-010] and reads correctly — the symbol is *in* the library — so the feature
costs one new keyword instead of two.

**At most eight arguments.** More is `A foreign call takes at most eight
arguments.` The limit is the marshalling buffers' and is not a language
principle; it is stated so that a program meets a message rather than a crash.

**A NESTED subprogram is one too, and a nested `external` is still an
external** [FUN-012]. Both halves of that were wrong in one back end: a nested
subprogram's C symbol was its bare name, so two of one name in *different*
parents emitted the same function and the generated file did not compile; and a
nested `external` bound a global handle rather than a local, so the enclosing
body looked for a local of the name and the generated C answered
`Undefined variable 'X'.` at run time. Legal programs both, which the other two
processors ran.

    conformance  0210-a-nested-external.a24

##### conformance/0210-a-nested-external.a24

```algol24
// A NESTED subprogram is one its enclosing body declares, and both halves of
// that were wrong in the C back end.  Its C symbol was its bare name, so two of
// one name in DIFFERENT parents emitted the same function and the file did not
// compile; and a nested `external` bound a global handle, so the enclosing body
// looked for a local of the name and the generated C answered
// `Undefined variable` at run time [FUN-012, FUN-014].

procedure First ();
begin
    function Shared () : String;
    begin
        Exit 'first';
    end

    WriteLn (Shared ());
end

procedure Second ();
begin
    // The SAME name in a different parent, which is what collided.
    function Shared () : String;
    begin
        Exit 'second';
    end

    WriteLn (Shared ());
end

First ();
Second ();

// A nested EXTERNAL, called where it is declared.
procedure Measure ();
begin
    function TextLength (S : String) : Integer;
        external 'strlen';

    // Read as a value first, which is legal whether or not the build can
    // honour it [FUN-011].
    WriteLn (TextLength <> Nil);

    try
        WriteLn (TextLength ('hello'));
    except
        on e : String do WriteLn (e);
    end

    // An external checks its own argument count, having no frame to enter.
    try
        WriteLn (TextLength ('hello', 'extra'));
    except
        on e : String do WriteLn (e);
    end
end

Measure ();

// And a nested external of the SAME name in another parent, which needs both
// fixes at once: the symbol must differ and each must bind its own local.
procedure MeasureAgain ();
begin
    function TextLength (S : String) : Integer;
        external 'strlen';

    try
        WriteLn (TextLength ('four'));
    except
        on e : String do WriteLn (e);
    end
end

MeasureAgain ();
```

```console
$ algc conformance/0210-a-nested-external.a24
first
second
true
Foreign calls are not available in this build: 'strlen' cannot be reached.
Expected 1 arguments but got 2.
Foreign calls are not available in this build: 'strlen' cannot be reached.
```

##### conformance/0228-a-foreign-single.a24

```algol24
// 'Single' asks for a C float.  It is the one place the word means anything:
// a value is never a Single, and nothing rounds because a type was written.
//
// ldexpf (X, E) is X * 2^E, and libm's single-precision half of a pair whose
// other half takes doubles -- so the two together show which was asked for.
function Ldexpf (X : Single, E : Integer) : Single; external 'ldexpf';
function Ldexp  (X : Double, E : Integer) : Double; external 'ldexp';

// A build without foreign calls says so at the call, which is what a default
// configuration is [INI-008].  The declarations themselves are accepted, and
// that is what this case pins here: 'Single' selects where a Double is passed.
try WriteLn (Ldexpf (0.5, 3));
except on E : String do WriteLn (E); end

try WriteLn (Ldexp (0.5, 3));
except on E : String do WriteLn (E); end

// An argument is rounded on the way OUT and a result widened on the way back,
// so the single-precision call answers binary32's 0.1 where the double one
// answers the Double's.  Under a build with foreign calls these differ; here
// neither runs.
try WriteLn (Ldexpf (0.1, 0));
except on E : String do WriteLn (E); end

try WriteLn (Ldexp (0.1, 0));
except on E : String do WriteLn (E); end
```

```console
$ algc conformance/0228-a-foreign-single.a24
Foreign calls are not available in this build: 'ldexpf' cannot be reached.
Foreign calls are not available in this build: 'ldexp' cannot be reached.
Foreign calls are not available in this build: 'ldexpf' cannot be reached.
Foreign calls are not available in this build: 'ldexp' cannot be reached.
```

**An external is a candidate in an overload set like any other declaration**
[FUN-013], including a set whose other candidates have bodies. The set is one
set per name, so a processor that built a second one would discard every
candidate registered before it — which `prism`'s report surfaced indirectly: an
ordinary `Size (String)` beside an external `Size (Integer)` answered
`No matching signature for Size.` compiled and ran interpreted.

##### conformance/0230-an-overloaded-external-is-one-set.a24

```algol24
// FUN-014: an overloaded name is ONE set however its candidates are
// declared, and an external is a candidate like any other.  The C back end
// builds the set once per name; building it again would discard every
// candidate registered before.
function Len (S : String) : Integer;  external 'strlen';
function Len (N : Integer) : Integer; external 'abs';

// And a name overloaded ACROSS the two kinds, where the ordinary candidate is
// the one a second set would lose.
function Size (S : String) : Integer; begin Exit Length (S); end
function Size (N : Integer) : Integer; external 'abs';

WriteLn (Size ('abcd'));

try WriteLn (Len ('abc'));  except on E : String do WriteLn (E); end
try WriteLn (Len (0 - 5));  except on E : String do WriteLn (E); end
try WriteLn (Size (0 - 5)); except on E : String do WriteLn (E); end
```

```console
$ algc conformance/0230-an-overloaded-external-is-one-set.a24
4
Foreign calls are not available in this build: 'strlen' cannot be reached.
Foreign calls are not available in this build: 'abs' cannot be reached.
Foreign calls are not available in this build: 'abs' cannot be reached.
```

##### conformance/0174-a-foreign-call.a24

```algol24
function TextLength (S : String) : Integer;       external 'strlen';
function Power (X : Double, Y : Double) : Double; external 'pow' in 'libm';
function Allocate (Size : Integer) : Pointer;     external 'malloc';
procedure Release (P : Pointer);                  external 'free';

// A declaration is legal whether or not the build can honor it, and so is
// reading one as a value [FUN-011].
var F := TextLength;
WriteLn (F <> Nil);

// The call is where the configuration is felt [INI-008].
try
    WriteLn (TextLength ('hello'));
except
    on e : String do WriteLn (e);
end

try
    WriteLn (Power (2.0, 10.0));
except
    on e : String do WriteLn (e);
end

// 'Pointer' is a type whether or not a Pointer can be obtained.  It denotes
// a declared type [TYP-013], so it may be written on a declaration and tested
// with 'is' -- and nothing that is not a foreign handle is one.
var P : Pointer;
WriteLn (P = Nil);
WriteLn (1 is Pointer);
WriteLn ('text' is Pointer);

try
    Release (Allocate (64));
except
    on e : String do WriteLn (e);
end

// A Buffer answers Address, and THAT needs no foreign call to observe: a
// program builds a region of memory here, and only handing it to C requires a
// build that can [INI-008].
var B := Buffer ();
B.Append ('....');

WriteLn (B.Address is Pointer);
WriteLn (B.Address = B.Address);
WriteLn (B.Address);
WriteLn (B.Text);
```

```console
$ algc conformance/0174-a-foreign-call.a24
true
Foreign calls are not available in this build: 'strlen' cannot be reached.
Foreign calls are not available in this build: 'pow' cannot be reached.
true
false
false
Foreign calls are not available in this build: 'malloc' cannot be reached.
true
true
<pointer>
....
```

**[TYP-017]**  A `Pointer` is an **opaque foreign handle**. It comes from a
foreign call and goes back to one, and the language does nothing else with it:
it has no arithmetic, no ordering, and no conversion to a number.

Two Pointers are equal when they address the same thing. A `Pointer` renders as
`<pointer>`, or `<pointer nil>` for a null one.

A `Buffer` answers **`Address`**, the address of its bytes, so a program can
build a C struct and hand it to a foreign function:

```
var B := Buffer ();
B.Append ('....');

CopyBytes (B.Address, 'ABCD', 4);      // memcpy writes into the Buffer
WriteLn (B.Text);                      // ABCD
```

**A property rather than an implicit conversion at the call.** Passing a
`Buffer` where a `Pointer` is declared would take its address silently; this
language makes a program say when it means something else, which is the same
reason `Str` is how a `Char` widens [LEX-026].

**THE ADDRESS DOES NOT OUTLIVE THE BYTES.** `Resize` may move them and
`Free` ends them, so an address taken before either is stale afterwards. That is
the ordinary C hazard, arrived at honestly rather than hidden — and it is the
reason the address is taken at the point of use rather than stored.

**It renders WITHOUT its address, deliberately.** Printing the address would
make a program's output depend on where the allocator happened to put
something — non-determinism of exactly the kind the fixed-point check exists to
catch — and the value means nothing to the program holding it anyway.

**A type of its own rather than an Integer**, so that it cannot be
arithmetic'd or compared as a number. An Integer would carry the address
faithfully — an Integer is unbounded [LEX-018] — and that is the objection, not
a limitation.

    conformance  0174-a-foreign-call.a24

**[TYP-018]**  A value is walked **lazily** when it is a `Coroutine`, or an
instance whose class declares `Next` **taking no arguments** and a `Current`
read **without parentheses** — a field or a property. `for var X in B do S`
then runs `while B.Next () do begin X := B.Current; S end`, asking for each
element as it reaches it and snapshotting nothing. A coroutine answers the
protocol with `Resume` and `Current` [RT-037], so a generator needs no syntax
of its own.

```algol24
/// The even numbers from 0, for as long as they are asked for.
function Evens () : Coroutine;
begin
    procedure Body ();
    begin
        var N := 0;

        while true do begin Yield (N); N := N + 2; end
    end

    Exit Coroutine (Body);
end

for var E in Evens () do
begin
    if E > 10 then break;

    Write (Str (E) + ' ');        // 0 2 4 6 8 10
end
```

**`Elements` wins where a class declares both** [TYP-011], so [STM-009]'s
snapshot keeps its own meaning and nothing that walks today walks differently.
A class with only this protocol is `Can only iterate a collection or a
String.` without it, so this turns an error into a walk and changes no working
program.

**Both members, or it is not this protocol.** The walk binds `Current`, so a
class offering `Next` alone satisfies nothing — there is no element to bind.
Keying on `Next` by itself would be a silent wrong answer rather than a
refusal: a `Next` answering a String would make such a class iterable and hand
the loop a String where it wants a Boolean, every non-empty one being truthy
and the walk ending at the empty one. A `Next` **taking an argument**, and a
**field** of that name, are each a name without the shape and not this
protocol either — which is [TYP-011]'s own rule about `Elements`.

**A method named `Current` is not the member this wants.** It is read without
parentheses, and a method read that way is a **value** [FUN-011] — so a walk
keyed on one would bind a subprogram as every element. A field or a property,
and nothing else.

**`break` leaves a lazy walk** as it leaves any other, and the walked value
stays where it was: a coroutine left this way is suspended rather than
`Done`, and `Close` is how a program ends it [RT-039].

##### conformance/0259-a-lazy-walk.a24

```algol24
// TYP-018: a lazy walk, where a collection is snapshotted. A coroutine is
// walked by Resume and Current, and a class by a Next taking no arguments and
// a Current read without them.
/// The even numbers from 0, for as long as they are asked for.
function Evens () : Coroutine;
begin
    procedure Body ();
    begin
        var N := 0;

        while true do
        begin
            Yield (N);

            N := N + 2;
        end
    end

    Exit Coroutine (Body);
end

for var E in Evens () do
begin
    if E > 10 then break;

    Write (Str (E) + ' ');
end

WriteLn ('');

// A class walked lazily, by a Next taking no arguments and a Current read
// without them. A "break" leaves a lazy walk as it leaves any other, and the
// walked value stays where it was.
class Countdown;
var
    Current : Integer;
    Left    : Integer;

begin
    constructor Init (From : Integer);
    begin
        this.Left := From;
        this.Current := 0;
    end

    function Next () : Boolean;
    begin
        if Left = 0 then Exit False;

        this.Current := Left;
        this.Left := Left - 1;

        Exit True;
    end
end

for var N in Countdown (4) do Write (Str (N) + ' ');
WriteLn ('');

// Current as a PROPERTY rather than a field.
class Doubles;
var
    At : Integer;

begin
    constructor Init ();
    begin
        this.At := 0;
    end

    function Next () : Boolean;
    begin
        this.At := At + 1;

        Exit At <= 3;
    end

    property Current : Integer;
    begin
        Exit At * 2;
    end
end

for var N in Doubles () do Write (Str (N) + ' ');
WriteLn ('');

// Elements WINS where a class declares both.
class Both;
var
    Current : Integer;

begin
    constructor Init ();
    begin
        this.Current := 99;
    end

    function Next () : Boolean;
    begin
        Exit True;
    end

    function Elements () : List;
    begin
        Exit [7, 8];
    end
end

for var N in Both () do Write (Str (N) + ' ');
WriteLn ('');

// Next ALONE is not the protocol: file.a24's Directory is this shape, and
// taking it would hand the loop a String where it wants a Boolean.
class OnlyNext;
begin
    function Next () : String;
    begin
        Exit 'never asked';
    end
end

try
    for var N in OnlyNext () do WriteLn ('THE LOOP RAN');
except
    on e : String do WriteLn ('refused: ' + e);
end

// And a FIELD named Next is not the protocol either.
class FieldNext;
var
    Next    : Integer;
    Current : Integer;

begin
    constructor Init ();
    begin
        this.Next := 1;
        this.Current := 2;
    end
end

try
    for var N in FieldNext () do WriteLn ('THE LOOP RAN');
except
    on e : String do WriteLn ('refused: ' + e);
end
```

```console
$ algc conformance/0259-a-lazy-walk.a24
0 2 4 6 8 10 
4 3 2 1 
2 4 6 
7 8 
refused: Can only iterate a collection or a String.
refused: Can only iterate a collection or a String.
```

**[FUN-017]**  A library **name** in an `in` clause is searched for the way a
module name is [MOD-002]: beside the **running binary** first, then in an
**installed library** if there is one, then in the **working directory**, and
only then wherever the operating system itself looks.

⚠️ **The working directory is last of ours rather than second**, which is where
[MOD-002] puts it for a unit. A shim found there is the one case the two
searches order differently, and the reason is that this rule arrived a release
after the other: placing it second would change which file an existing program
opens, where placing it last can only turn a failure into a success. A unit
taken from the working directory may therefore pair with a shim taken from an
install — which needs a name duplicated in both places to happen at all.

**A name holding a path separator is that exact file**, and nothing is
searched. That is how a program says *this one and no looking* —
`external 'SDL_Init' in '/opt/homebrew/lib/libSDL2.dylib'` — and it is why the
failure for such a name names no place: none was tried.

**The system is last, and that is not a detail.** Our directories first means a
copy a program ships beside itself wins over one installed system-wide; the
system last means that naming a system library by its bare name — `libSDL2.so`
— still reaches it, which is what a program could always do.

**The same directories as the units', because a library is one install.** A
library's `.a24` files and the shared objects they call into are installed
together, so a search that found one and not the other would leave [MOD-002]
delivering nothing: `uses graph;` would resolve and the first foreign call
would fail. This is not a second search path so much as the same one asked a
different question.

**Where the installed library is, the implementation decides**, exactly as
[MOD-002] leaves it. A processor has no way to be told its own install prefix,
so it answers from its own binary's path.

**Failure names the places searched** — `Cannot open foreign library 'X': not
in …` — for the reason a missing module's does: the commonest cause is a
library installed somewhere the processor does not look, and a message naming
only the library cannot tell that from a library that was never installed.

**The corpus reaches the failure and not the search**, because every
conformance run is a build without libffi [INI-008], where no library is
opened at all. `conformance/0174` writes a bare library name, and
`vm/conform.sh` compares that case between two builds that *do* have libffi,
which is what holds the processors to one answer; `./installed.sh` is what
holds the search itself, being the only harness that builds an install layout
to ask from.

    conformance  0174-a-foreign-call.a24

### 11.6 Extensions

**[FUN-015]**  A top-level subprogram may be marked `extension`, which permits
it to be called with **method syntax on its first parameter**.

```
ExtDecl  = "extension" FunDecl .
```

`extension` means exactly one thing, and it is permission rather than a new
kind of declaration: the subprogram is an ordinary top-level subprogram in
every other respect. It is not a keyword either — it is an ordinary identifier
recognized by its position before `function` or `procedure` [LEX-011], so a
program may still name a variable after it.

The first parameter is the **receiver**, and it must have a **written type**.
An untyped receiver is refused: a gradual type says nothing about the value a
parameter will hold, so an extension declared on one would be a member of
everything at once, and no diagnostic could then name what the call was reached
through. A declaration taking no parameters at all is refused for the same
reason — there is nothing there to be the receiver.

The receiver's type may be any type that can be written. Nothing distinguishes
one from another, because nothing about the permission depends on what the
receiver is.

**Only at the top level.** `extension` is refused on a method, on a
constructor, and on a subprogram declared inside another. A method is already
reached by method syntax and has nothing to gain; a nested subprogram is not
visible anywhere a receiver could carry it. A `property` cannot be an extension
either — a property is the one member read without a call [TYP-012], and an
extension is always a call [EXP-022].

**A foreign declaration may be an extension** [FUN-014]. The permission is
about the call, and a declaration naming a C symbol instead of carrying a body
takes it on the same terms.

    unit         Parse An Extension Function
    unit         Parse An Extension Needs A Typed Receiver
    unit         Parse An Extension Needs A Receiver
    unit         Parse An Extension Only At The Top Level
    unit         Parse An Extension Is Refused In A Class Body

##### conformance/0188-extension-declarations.a24

```algol24
// FUN-015: 'extension' permits method syntax on the first parameter, and the
// subprogram is an ordinary top-level one in every other respect.
extension function Doubled (N : Integer) : Integer;
begin
    Exit N * 2;
end

extension procedure Shout (S : String);
begin
    WriteLn (S + '!');
end

var N : Integer := 21;
var Word : String := 'ready';

WriteLn (N.Doubled ());
Word.Shout ();

// The receiver's type may be any type that can be written.
type Color = (Red, Green, Blue);

class Box;
var
    Held : Integer := 4;
begin
end

extension function Second (L : List) : Any;
begin
    Exit L[1];
end

extension function Twice (C : Char) : String;
begin
    Exit Str (C) + Str (C);
end

extension function Named (K : Color) : String;
begin
    Exit 'colour ' + Str (K);
end

extension function Twofold (B : Box) : Integer;
begin
    Exit B.Held * 2;
end

var Items : List := [10, 20, 30];
var Mark : Char := 'x';

WriteLn (Items.Second ());
WriteLn (Mark.Twice ());
WriteLn (Green.Named ());
WriteLn (Box ().Twofold ());

// 'extension' is not a keyword, so it is still an ordinary name [LEX-011].
var extension : Integer := 9;
WriteLn (extension);
```

```console
$ algc conformance/0188-extension-declarations.a24
42
ready!
20
xx
colour Green
8
9
```

##### refusals/0193-extension-receiver-untyped.a24

```algol24
// FUN-015: the receiver must have a written type.  An untyped parameter says
// nothing about the value it will hold, so an extension declared on one would
// be a member of everything at once.
extension function Upper (S) : String;
begin
    Exit ToUpper (S);
end

WriteLn (Upper ('algol'));
```

```console
$ algc refusals/0193-extension-receiver-untyped.a24
[ERROR] refusals/0193-extension-receiver-untyped.a24: An extension's receiver must have a written type.
[ERROR] 4 | extension function Upper (S) : String;
[ERROR]   |                           ^
Uncaught: An extension's receiver must have a written type.
exit: 70
```

##### refusals/0194-extension-without-a-receiver.a24

```algol24
// FUN-015: there must be a first parameter to be the receiver.
extension function Nothing () : String;
begin
    Exit 'nothing';
end

WriteLn (Nothing ());
```

```console
$ algc refusals/0194-extension-without-a-receiver.a24
[ERROR] refusals/0194-extension-without-a-receiver.a24: An extension must declare a receiver.
[ERROR] 2 | extension function Nothing () : String;
[ERROR]   |                    ^^^^^^^
Uncaught: An extension must declare a receiver.
exit: 70
```

##### refusals/0195-extension-on-a-method.a24

```algol24
// FUN-015: a member is reached by method syntax already, so the permission has
// nothing to add to one.
class Box;
begin
    extension function Size () : Integer;
    begin
        Exit 7;
    end
end

WriteLn (Box ().Size ());
```

```console
$ algc refusals/0195-extension-on-a-method.a24
[ERROR] refusals/0195-extension-on-a-method.a24: 'extension' applies only to a top-level subprogram.
[ERROR] 5 |     extension function Size () : Integer;
[ERROR]   |     ^^^^^^^^^
Uncaught: 'extension' applies only to a top-level subprogram.
exit: 70
```

##### refusals/0196-extension-inside-a-subprogram.a24

```algol24
// FUN-015: top level only.  A nested subprogram is not visible anywhere a
// receiver could carry it.
function Outer () : Integer;
begin
    extension function Doubled (N : Integer) : Integer;
    begin
        Exit N * 2;
    end

    Exit 21.Doubled ();
end

WriteLn (Outer ());
```

```console
$ algc refusals/0196-extension-inside-a-subprogram.a24
[ERROR] refusals/0196-extension-inside-a-subprogram.a24: 'extension' applies only to a top-level subprogram.
[ERROR] 5 |     extension function Doubled (N : Integer) : Integer;
[ERROR]   |     ^^^^^^^^^
Uncaught: 'extension' applies only to a top-level subprogram.
exit: 70
```

##### refusals/0197-extension-property.a24

```algol24
// FUN-015: a property is the one member read without a call, and an extension
// is always a call -- so the two cannot be combined.  The word is refused in a
// class body whatever follows it.
class Box;
begin
    extension property Size : Integer;
    begin
        Exit 7;
    end
end

WriteLn (Box ().Size);
```

```console
$ algc refusals/0197-extension-property.a24
[ERROR] refusals/0197-extension-property.a24: 'extension' applies only to a top-level subprogram.
[ERROR] 6 |     extension property Size : Integer;
[ERROR]   |     ^^^^^^^^^
Uncaught: 'extension' applies only to a top-level subprogram.
exit: 70
```

**[FUN-016]**  **Both spellings, always.** `Trim (S)` and `S.Trim ()` are the
same call, and either may be written wherever the extension is visible
[MOD-015].

This follows from what the declaration says rather than being a concession to
it. The receiver is a parameter, written out in the signature, so a form that
refused to pass it positionally would contradict the line that declares it. A
language whose receiver is not a parameter can refuse the prefix form; this one
has no such thing to refuse.

Three consequences are worth having. **Units read alike**: a unit of free
functions does not change shape because one of them gained the permission.
**Migration is free**: a subprogram may gain or lose `extension` without
breaking a call site. **Nothing new is exposed**: prefix calling was always
available to every top-level subprogram, and the permission governs method
syntax, which is the only new part.

##### conformance/0189-extension-both-spellings.a24

```algol24
// FUN-016: the two spellings are one call.
extension function Shortened (S : String, To : Integer) : String;
begin
    if Length (S) <= To then Exit S;

    Exit Copy (S, 0, To) + '...';
end

var Long : String := 'specification';

WriteLn (Shortened (Long, 4));
WriteLn (Long.Shortened (4));
WriteLn (Shortened (Long, 4) = Long.Shortened (4));

// Migration is free: the prefix form never depended on the permission, so a
// subprogram that has not got it reads exactly the same way.
function Bracketed (S : String) : String;
begin
    Exit '[' + S + ']';
end

WriteLn (Bracketed (Long));
```

```console
$ algc conformance/0189-extension-both-spellings.a24
spec...
spec...
true
[specification]
```

---

## 12. Classes and objects

### 12.1 Declaration

**[CLS-001]**  A class is declared with an optional superclass, an optional
header of sections, and a body.

```
ClassDecl = "class" identifier [ "(" identifier ")" ] ";"
            [ Sections ] "begin" { Member } "end" .
```

    unit         Parse Class Declaration
    unit         Parse Class No Begin

##### conformance/0064-class-declaration-and-fields.a24

```algol24
class Base;
private:
var Hidden : Integer := 1;
public:
var Shown  : String  := 'shown';
var Items  : List    := [];
var Bare;

begin
    constructor Init (); begin end
    function Peek (); begin Exit this.Hidden; end
end

var A := Base ();
var B := Base ();

// CLS-002: fields come from the header, methods from the body, and visibility
// markers apply to both.
WriteLn (A.Shown);
WriteLn (A.Peek ());

// CLS-006: a field with no initializer begins as nil.
WriteLn (A.Bare);

// CLS-005: a field's initializer is evaluated ONCE PER INSTANCE.  Two
// instances hold two different Lists -- were the initializer shared, both
// would report 1.
A.Items.Add (1);
WriteLn (Str (A.Items.Length) + ' ' + Str (B.Items.Length));

// CLS-001: the superclass clause is optional, and so is the header.
class Minimal;
begin
    constructor Init (); begin end
end
WriteLn (Minimal () is Minimal);
```

```console
$ algc conformance/0064-class-declaration-and-fields.a24
shown
1
nil
1 0
true
```

**[CLS-002]**  Fields are declared in `var` sections of the header [VAR-009];
methods in the body. Visibility markers apply to both [DCL-011].

    conformance  0064-class-declaration-and-fields.a24

### 12.2 Construction

**[CLS-003]**  An instance is made by **calling the class**: `Point(3, 4)`.

##### conformance/0065-construction.a24

```algol24
class Point;
var X, Y : Integer;
begin
    constructor Init (X, Y);
    begin
        this.X := X;
        this.Y := Y;
    end
end

// CLS-003: an instance is made by CALLING THE CLASS.
var P := Point (3, 4);
WriteLn (Str (P.X) + ',' + Str (P.Y));

// CLS-004: a class with no constructor takes no arguments.
class Bare;
begin
    function Hello (); begin Exit 'hello'; end
end
WriteLn (Bare ().Hello ());

// And construction checks the constructor's arity.
WriteLn (Bare (1, 2));
```

```console
$ algc conformance/0065-construction.a24
3,4
hello
Uncaught: Expected 0 arguments but got 2.
exit: 70
```

**[CLS-004]**  A constructor is a member named `constructor Init`. Construction
goes through **selection** on the whole signature, as a call of any other
subprogram does [EXP-013, FUN-013] — so a declared parameter type is checked,
constructors may overload, and a wrong type at the right count answers
`No matching signature for <the class>.` where a wrong count reports the
counts [EXP-014] — a construction names the class, because `C (...)` is what
the program wrote and there is no `C.Init` at a call site. A
class with no constructor takes no arguments — `C(1, 2)` on such a class is
`Expected 0 arguments but got 2.`

⚠️ **AND THAT IS A PROPERTY OF A CLASS WITHOUT ONE, NOT A SIGNATURE A SUBCLASS
INHERITS.** A subclass declaring `Init (N : Integer)` over a parent that
declares no constructor is refused at no arguments, however little the parent
asks for. The bytecode machine offered it until v0.3.2, constructing an
instance with its fields unset where the other two processors refuse: the
emitter gives a constructor-less class a synthesized arity-0 `Init`, and
selection walked the chain and found it. Construction selects among a class's
**own** constructors, which the emitter always makes complete — a forwarder per
inherited signature is what a subclass declaring none receives [0205].

    conformance  0065-construction.a24
    conformance  0204-a-constructor-is-selected-too.a24

This rule read *checks its arity* until v0.1.6, and all three processors agreed
with the narrower sentence: the interpreter fell through to a lookup by arity
alone, the compiled back end passed `strict = false` to the one call that
selects, and the machine was deliberately made lenient to match the other two.
Nothing in the corpus asked. What a rule says about a constructor and a rule
says about every subprogram are the same claim here, since a constructor **is**
a member — the narrow sentence was not a different rule, it was an incomplete
one.

A **gradually** typed language makes this cost more than it looks. An unchecked
constructor parameter is the one place a written type is inert, so it is the one
place a wrong annotation survives: `compiler/Expr.a24` declared
`LiteralExpr.Value : Expr` where the field holds a literal's *value*, every
construction passed an Integer, a String or a Boolean through it, and no
processor was in a position to object. Checking it is what found that.

##### conformance/0204-a-constructor-is-selected-too.a24

```algol24
// A constructor is a member [CLS-004], and a method overloads on the whole
// signature [FUN-013] -- so construction goes through selection like any other
// call and a declared parameter type is CHECKED.  [CLS-004] used to say
// construction checks its arity, and all three processors agreed with the
// narrower sentence.

class Thing;
begin
end

class Holder;
var Held : Any := Nil;
begin
    constructor Init (V : Thing); begin this.Held := V; end
end

// The right type constructs.
WriteLn (Holder (Thing ()).Held.ClassName);

// The wrong type at the RIGHT count is a selection failure, not a count one.
try
    WriteLn (Holder (7));
except
    on e : String do WriteLn (e);
end

// A wrong COUNT still reports the counts [CLS-004, 0049].
try
    WriteLn (Holder ());
except
    on e : String do WriteLn (e);
end

// An UNTYPED parameter takes anything, which is what makes this gradual.
class Open;
var Held : Any := Nil;
begin
    constructor Init (V); begin this.Held := V; end
end

WriteLn (Open (7).Held);
WriteLn (Open ('text').Held);

// A declared type WIDENS as any other assignment context does [VAL-001],
// so an Integer argument reaches a Double parameter.
class Measured;
var Size : Double := 0.0;
begin
    constructor Init (Size : Double); begin this.Size := Size; end
end

WriteLn (Measured (3).Size);

// And constructors OVERLOAD, selection choosing from the arguments.
class Shape;
var What : String := '';
begin
    constructor Init (N : Integer); begin this.What := 'integer'; end
    constructor Init (S : String);  begin this.What := 'string';  end
end

WriteLn (Shape (1).What);
WriteLn (Shape ('x').What);

// A VARIADIC constructor gathers, on the same terms a method and a top-level
// subprogram do [FUN-005] -- which it did not, in two of the three processors.
class Tally;
var Count : Any := Nil;
begin
    constructor Init (Tag : String, Rest : list of Integer);
    begin
        this.Count := Rest.Length;
    end
end

WriteLn (Tally ('a', 1, 2, 3).Count);
WriteLn (Tally ('a').Count);

// A list passed WHOLE is passed rather than gathered into a second one.
WriteLn (Tally ('a', [1, 2, 3]).Count);

// And a variadic mismatch is a SELECTION failure, not a count: the element
// type replaces the arity check and is stricter than it [FUN-005, 0158].
try
    WriteLn (Tally ('a', 1, 'x'));
except
    on e : String do WriteLn (e);
end

try
    WriteLn (Tally ());
except
    on e : String do WriteLn (e);
end

// Uncaught, which is how the failure ends a program.
WriteLn (Holder ('not a Thing'));
```

```console
$ algc conformance/0204-a-constructor-is-selected-too.a24
Thing
No matching signature for Holder.
Expected 1 arguments but got 0.
7
text
3.0
integer
string
3
0
3
No matching signature for Tally.
No matching signature for Tally.
Uncaught: No matching signature for Holder.
exit: 70
```

**[CLS-005]**  A field's initializer is evaluated **once per instance**, at
construction. Two instances of a class whose field is `List := []` hold two
different Lists.

**Every field in the chain is seeded before any constructor body runs**, the
parent's before the child's — so a subclass's initializer wins where it
redeclares an inherited name, and a constructor body may call an overridden
method [CLS-011] or read a subclass's field and find it initialized. *Once* per
instance is the same claim seen from the other side: `super.Init` runs the
parent's **body**, not its initializers again.

    conformance  0064-class-declaration-and-fields.a24
    conformance  0205-an-inherited-constructor.a24

The order went unwritten while all three processors happened to keep it, and a
subclass declaring **no constructor of its own** is where that stopped being
free. Its parent's constructor is the one that runs, and that constructor knows
only its own chain — so the bytecode machine, which emitted the initializers
into each constructor, ran the parent's and never the child's: a field of the
subclass read `nil` where both other processors read its initializer. Stating
the order is what makes the fix describable rather than a repair nothing names.

##### conformance/0205-an-inherited-constructor.a24

```algol24
// A class declaring no constructor INHERITS its parent's, and construction
// then has to do two things in one order: seed every field in the chain,
// parent first [CLS-005], and only then run the inherited constructor's body.
// A subclass's own field initializers are the half that is easy to lose, since
// the inherited constructor knows only its own chain.

var Times := 0;

function Count (); begin Times := Times + 1; Exit Times; end

class Base;
var Tag   : Any := 'base';
    Once  : Any := Count ();
begin
    constructor Init (N : Integer);
    begin
        this.Tag := 'base/' + Str (N);

        // The CHILD's fields are already seeded here, which is what makes a
        // constructor body able to call an overridden method [CLS-011].
        WriteLn ('in Base.Init, Extra=', Str (this.Extra), ' Named=', this.Named ());
    end

    function Named (); begin Exit 'Base'; end
end

class Derived (Base);
var Extra : Any := 'derived';
begin
    function Named (); begin Exit 'Derived'; end
end

var D := Derived (7);

WriteLn ('Tag=',   D.Tag);
WriteLn ('Extra=', D.Extra);

// CLS-005: once per instance, however many classes the chain has.
WriteLn ('Once=', D.Once, ' calls=', Times);

// The INHERITED signature is what construction selects against, so a wrong
// type at the right count is a selection failure rather than a count.
try
    WriteLn (Derived ('seven'));
except
    on e : String do WriteLn (e);
end

// And a class with no constructor ANYWHERE in its chain still takes none.
class Bare;
begin
end

class AlsoBare (Bare);
begin
end

try
    WriteLn (AlsoBare (1));
except
    on e : String do WriteLn (e);
end

// Several inherited constructors stay an overload set, selecting on the
// arguments exactly as they would at the parent [FUN-013].
class Pair;
var Which : Any := Nil;
begin
    constructor Init (N : Integer); begin this.Which := 'integer'; end
    constructor Init (S : String);  begin this.Which := 'string';  end
end

class Twice (Pair);
begin
end

WriteLn (Twice (1).Which);
WriteLn (Twice ('x').Which);

// A SUBCLASS THAT DECLARES ITS OWN CONSTRUCTOR DOES NOT ALSO OFFER ITS
// PARENT'S IMPLICIT ONE.  Bare declares no constructor and so takes none
// [CLS-004] -- that is a property of a class WITHOUT one, not a declared
// signature for a subclass to inherit, so `Holder ()` is refused however
// little Bare asks for.
//
// ⚠️ Bare and not Base: Base declares `Init (N : Integer)`, which Holder's own
// constructor of that arity would JOIN as a second candidate -- making the
// count genuinely ambiguous and the answer a selection failure [EXP-014].
// This case is about the IMPLICIT constructor, so the parent must have none.
class Holder (Bare);
var Kept : Any := Nil;
begin
    constructor Init (N : Integer); begin this.Kept := N; end
end

WriteLn (Holder (3).Kept);

try
    WriteLn (Holder ());
except
    on e : String do WriteLn (e);
end

// super.Init runs the parent's BODY, and the fields it seeded are not seeded
// again -- one instance, one evaluation of each initializer [CLS-005].
class Child (Base);
var Extra : Any := 'child';
begin
    constructor Init (N : Integer);
    begin
        super.Init (N * 2);

        this.Extra := 'child/' + Str (N);
    end

    function Named (); begin Exit 'Child'; end
end

Times := 0;

var C := Child (5);

WriteLn ('Tag=', C.Tag, ' Extra=', C.Extra, ' calls=', Times);
```

```console
$ algc conformance/0205-an-inherited-constructor.a24
in Base.Init, Extra=derived Named=Derived
Tag=base/7
Extra=derived
Once=1 calls=1
No matching signature for Derived.
Expected 0 arguments but got 1.
integer
string
3
Expected 1 arguments but got 0.
in Base.Init, Extra=child Named=Child
Tag=base/10 Extra=child/5 calls=1
```

**[CLS-006]**  A field with no initializer begins as `nil` [VAR-002].

    conformance  0064-class-declaration-and-fields.a24

### 12.3 Members

**[CLS-007]**  A field is read without parentheses and a method is called with
them. A `property` is read without them too, and its read is the call
[CLS-017].

    unit         Call Setters And Getters

##### conformance/0066-members.a24

```algol24
class Thing;
var Field : String := 'field';
begin
    constructor Init (); begin end
    function Method (); begin Exit 'method'; end
end

var T := Thing ();

// CLS-007: a field is read without parentheses, a method called with them.
WriteLn (T.Field);
WriteLn (T.Method ());

// CLS-008: every instance answers ClassName.
WriteLn (T.ClassName);

// And it answers AHEAD of its fields: the name belongs to the language, so a
// field of that name cannot take it.
class Shadow;
var ClassName : String := 'field value';
begin
    constructor Init (); begin end
end
WriteLn (Shadow ().ClassName);

// CLS-009: with no ToString, an instance renders as its class name and
// ' instance'.
WriteLn (Str (Thing ()));

// With one, the class decides.
class Pretty;
begin
    constructor Init (); begin end
    function ToString (); begin Exit 'I am pretty'; end
end
WriteLn (Str (Pretty ()));
WriteLn (Pretty ());
```

```console
$ algc conformance/0066-members.a24
field
method
Thing
Shadow
Thing instance
I am pretty
I am pretty
```

**A FIELD HOLDING A SUBPROGRAM is called with parentheses too**, which is the
one shape where a field and a call meet. A subprogram's name used without a
call is a value [FUN-011], so a field may hold one, and calling the member is
reading it and calling what it answers — the only call path there is. So the
call finds the field wherever a method of that name does not answer, whether
the receiver is written, implicit [CLS-019], or another expression entirely.

**A METHOD of the name still wins, so this is a fallback and not a
preference.** A class may declare both, and `T.Act ()` is the method; the field
is reached by a call only where no method answers.

**A field holding something uncallable then names the fault and not the
name** — `Can only call functions and classes.` rather than a missing member,
because the member was found and is simply not callable.

    conformance  0235-a-field-holding-a-subprogram-is-called.a24
    conformance  0278-a-value-with-no-members.a24

##### conformance/0235-a-field-holding-a-subprogram-is-called.a24

```algol24
// CLS-007: a handler kept in a field and called is how a widget is written.
class Button;
public:
var OnClick;
begin
    constructor Init ();   begin OnClick := Nil; end

    // Bare, which is an implicit 'this' [CLS-019].
    procedure Click ();    begin if OnClick <> Nil then OnClick (); end

    // And written out.
    procedure Press ();    begin if this.OnClick <> Nil then this.OnClick (); end
end

procedure Hello (); begin WriteLn ('clicked'); end

var B := Button ();
B.OnClick := Hello;
B.Click ();
B.Press ();

// From outside the class as well, where the receiver is an ordinary variable.
B.OnClick ();

// A METHOD of the name wins, so the field is a fallback and not a preference.
class Twin;
public:
var Act;
begin
    constructor Init ();   begin Act := Nil; end
    procedure Act ();      begin WriteLn ('the method'); end
end

Twin ().Act ();

// The call passes its arguments and answers what the held subprogram answers.
function Shout (Word : String) : String; begin Exit ToUpper (Word); end

class Carrier;
public:
var Spoke;
begin
    constructor Init (); begin Spoke := Shout; end
end

WriteLn (Carrier ().Spoke ('loud'));
```

```console
$ algc conformance/0235-a-field-holding-a-subprogram-is-called.a24
clicked
clicked
clicked
the method
LOUD
```

##### conformance/0278-a-value-with-no-members.a24

```algol24
// CLS-007: a value of a kind that has no members at all is told so, where a
// name missing from a kind that has some is named.  The machine named the
// member for all of them until v0.9.0.
function Answer () : Integer;
begin
    Exit 1;
end

procedure Probe (What : String, V : Any);
begin
    try
        WriteLn (V.Flag);
    except
        on E : String do WriteLn (What, ' read: ', E);
    end

    try
        WriteLn (V.Go (1));
    except
        on E : String do WriteLn (What, ' call: ', E);
    end
end

Probe ('nil', Nil);
Probe ('a Boolean', True);
Probe ('a subprogram', Answer);
Probe ('a Char', 'c');
Probe ('an Integer', 5);
Probe ('a String', 'abc');
```

```console
$ algc conformance/0278-a-value-with-no-members.a24
nil read: Only instances have properties.
nil call: Only instances have properties.
a Boolean read: Only instances have properties.
a Boolean call: Only instances have properties.
a subprogram read: Only instances have properties.
a subprogram call: Only instances have properties.
a Char read: Only instances have properties.
a Char call: Only instances have properties.
an Integer read: Undefined property 'Flag'.
an Integer call: Undefined property 'Go'.
a String read: Undefined property 'Flag'.
a String call: Undefined property 'Go'.
```

**[CLS-008]**  Every instance answers `ClassName`, and does so **ahead of its
fields**: the name belongs to the language, so a field of that name cannot take
it.

    conformance  0066-members.a24

**[CLS-009]**  A class declaring `ToString()` — **taking no arguments** —
decides how its instances render through `Str` [RT-006] and wherever a value is
written [RT-015]. With none, an instance renders as its class name followed by
` instance` — `C instance`.

**The arity is part of the protocol**, as it is for `Elements` [TYP-011]. A
`ToString` taking an argument does not implement this one and the default
rendering stands, rather than the call being attempted and failing.

    conformance  0066-members.a24
    conformance  0165-a-class-that-iterates.a24

**[CLS-010]**  Reading or calling a member the class does not have is
`Undefined property 'X'.`

**Unqualified, which includes `super`** [CLS-012]: a name the parent chain does
not declare is a member the class does not have, and the message names it. Each
processor used to have a sentence of its own there — `Only instances have
properties.` interpreted, which was true of nothing, since the receiver *is* an
instance and the fault is the name; `Undefined method on the superclass.`
compiled, which named neither the member nor the class; and the bytecode
machine answered `<fn M>` for a read and a selection failure for a call, having
bound a member that does not exist. Three different sentences for one fault,
none of them this rule's.

    unit         Call Undefined Getter

##### conformance/0067-undefined-property.a24

```algol24
class Thing;
begin
    constructor Init (); begin end
end

WriteLn (Thing ().Nope);
```

```console
$ algc conformance/0067-undefined-property.a24
Uncaught: Undefined property 'Nope'.
exit: 70
```

### 12.4 Inheritance

**[CLS-011]**  `class D (B)` makes `D` inherit `B`'s fields and methods. A
method of the same name overrides the inherited one.

##### conformance/0068-inheritance.a24

```algol24
class A;
begin
    constructor Init (); begin end
    function Who ();     begin Exit 'A'; end
    function Shared ();  begin Exit 'from A'; end
end

class B (A);
begin
    // CLS-011: a method of the same name overrides the inherited one.
    function Who ();       begin Exit 'B'; end
    function CallSuper (); begin Exit super.Who (); end
end

class C (B);
begin
    function Who (); begin Exit 'C'; end
end

// CLS-011: inherited methods are reachable, and overrides win.
WriteLn (B ().Shared ());
WriteLn (A ().Who ());
WriteLn (B ().Who ());
WriteLn (C ().Who ());

// CLS-012: super binds to the class that DECLARED the calling method, not to
// the runtime class.  CallSuper is declared in B, so super is A -- and it is
// still A when the receiver is a C.
WriteLn (B ().CallSuper ());
WriteLn (C ().CallSuper ());
```

```console
$ algc conformance/0068-inheritance.a24
from A
A
B
C
A
A
```

**[CLS-012]**  `super.M()` calls the version above the class that declared the
calling method, not above the runtime class.

It binds to the class that **declared** the method, not to the runtime class
of `this`. A method in `B` calling `super.Who()` reaches `A`'s version even when
the receiver is a `C` below `B`.

**`super.M` read without calling it binds the parent's method to this
receiver**, exactly as `B.M` binds the receiver's own [CLS-011], and the search
starts in the same place. It is the only way a program can hold the
implementation an override replaced.

**Across a `uses`** it is the same rule and nothing more, which is worth a case
of its own because the parent is then a global of another unit. The bytecode
machine resolved that global by the *importing* file's key, matched nothing,
claimed a fresh and forever undefined slot, and the call recursed until the
call stack overflowed — while `class D (B)` itself worked, because inheritance
had always resolved the same name the way a bare name is resolved. The corpus
covers inheritance and covers modules, and had no case for their product.

    conformance  0068-inheritance.a24
    conformance  0206-inheritance-across-a-uses.a24
    conformance  0207-super-reaches-a-member-or-says-so.a24

**A parent declaring no constructor has no `Init` to reach**, which falls out of
[CLS-004] rather than needing a rule: a constructor is a *member*, so a class
without one has no such member and `super.Init ()` is [CLS-010]'s error. That a
class with no constructor **takes no arguments** says what *construction* does
with it, not that the name exists to be called.

##### conformance/0207-super-reaches-a-member-or-says-so.a24

```algol24
class Base;
var Field : Any := 'a field';
begin
    constructor Init (); begin end
    function Here () : String; begin Exit 'base'; end
end

class Derived (Base);
begin
    constructor Init (); begin super.Init (); end

    function Here () : String; begin Exit 'derived+' + super.Here (); end

    // CLS-012: super.M read without calling it binds the parent's method.
    function Held () : String; var F := super.Here; begin Exit F (); end

    // CLS-010: a name the parent chain does not declare is a member the class
    // does not have, whether it is called or merely read.
    function Calls () : String; begin Exit super.Missing (); end
    function Reads () : String; begin Exit super.Missing; end

    // super reaches METHODS.  A parent's FIELD is not one, and is reported the
    // same way as any other name the parent does not answer.
    function Field? () : String; begin Exit super.Field; end
end

var D := Derived ();

WriteLn (D.Here ());
WriteLn (D.Held ());

try
    WriteLn (D.Calls ());
except
    on e : String do WriteLn (e);
end

try
    WriteLn (D.Reads ());
except
    on e : String do WriteLn (e);
end

try
    WriteLn (D.Field? ());
except
    on e : String do WriteLn (e);
end

// A parent declaring NO constructor has no `Init` to reach, and said three
// different things in three processors before this case existed.
class Plain;
var Seeded : Any := 'seeded';
begin
end

class Asks (Plain);
begin
    constructor Init (); begin super.Init (); end
end

WriteLn (Asks ().Seeded);
```

```console
$ algc conformance/0207-super-reaches-a-member-or-says-so.a24
derived+base
base
Undefined property 'Missing'.
Undefined property 'Missing'.
Undefined property 'Field'.
Uncaught: Undefined property 'Init'.
exit: 70
```

##### conformance/0206-inheritance-across-a-uses.a24

```algol24
uses 'conformance/modules/Inherited';

// A class declaring no constructor inherits the one two classes above it, and
// its OWN field initializer still runs.
class Boxed (Framed);
var Fill : Any := 'none';
begin
    function Label () : String; begin Exit 'Boxed'; end
end

var B := Boxed ('deep');

WriteLn (B.Kind, ' ', B.Border, ' ', B.Fill, ' ', B.Label ());

// CLS-012: super.M () reaches the version above the class that declared the
// body -- across a `uses`, where the parent is a global of another unit.  The
// bytecode machine resolved that global by the importing file's own key, which
// matched nothing, so it claimed a fresh and forever undefined one and the
// call recursed until the call stack overflowed.
class Named (Framed);
begin
    constructor Init (N : String);
    begin
        super.Init (N + '!');

        this.Border := 'thick';
    end

    function Label () : String; begin Exit 'Named+' + super.Label (); end
end

var N := Named ('own');

WriteLn (N.Kind, ' ', N.Border, ' ', N.Label ());

// And the inherited signature is what construction selects against.
try
    WriteLn (Boxed (7));
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0206-inheritance-across-a-uses.a24
figure/deep thin none Boxed
figure/own! thick Named+Framed
No matching signature for Boxed.
```

##### conformance/0150-super-as-a-value.a24

```algol24
class Animal;
begin
    constructor Init (); begin end
    function Speak (); begin Exit 'animal'; end
    function Name  (); begin Exit 'Animal'; end
end

class Dog (Animal);
begin
    constructor Init (); begin end
    function Speak (); begin Exit 'woof'; end

    function Both ();
    begin
        var Parent := super.Speak;

        Exit Parent () + ' and ' + Speak ();
    end

    function Held ();
    begin
        var M := super.Name;

        Exit M;
    end
end

var D := Dog ();

WriteLn (D.Both ());

// It survives being returned, so the binding is on the value and not on the
// method that made it.
WriteLn (D.Held () ());

// And it prints as a bound method does [TYP-012].
WriteLn (D.Held ());
```

```console
$ algc conformance/0150-super-as-a-value.a24
animal and woof
Animal
<fn Name>
```

**[CLS-013]**  A class may not inherit from itself: `A class can't inherit from
itself.`

    unit         Inherit From Self

##### refusals/0027-inherit-from-self.a24

```algol24
// A class may not inherit from itself, directly or around a cycle.  The
// refusal names the class whose chain closed.
class Ouroboros (Ouroboros);
begin
end

WriteLn (Ouroboros ());
```

```console
$ algc refusals/0027-inherit-from-self.a24
[ERROR] refusals/0027-inherit-from-self.a24: A class can't inherit from itself.
[ERROR] 3 | class Ouroboros (Ouroboros);
[ERROR]   |       ^^^^^^^^^
Uncaught: A class can't inherit from itself.
exit: 70
```

**[CLS-014]**  A superclass must be a class, and is checked **where it is
declared** rather than where an instance is later built. Naming something that
is not a class is `'X' is not a class.`, beside the existing
`A class can't inherit from itself.` [CLS-013].

Naming a name that denotes nothing is `Undefined variable 'X'.`

The check fires at the declaration, so a program that never constructs the
class is still refused. It used to ask the superclass for `.ClassName` first,
which raised `Only instances have properties.` before the comparison meant to
reject it could run — a sentence naming neither the class, nor the superclass,
nor inheritance.

**A cycle counts as inheriting from itself.** `class A (B); class B (A);` ran
silently until classes were hoisted [DCL-006], leaving a superclass chain with
no end for method lookup to walk. It is refused with the same sentence the
direct case gives, because it is the same fault reached the long way round.

    unit         Inherit Not A Class

##### conformance/0112-inherit-from-a-non-class.a24

```algol24
var X := 1;

class C (X);
begin
end
```

```console
$ algc conformance/0112-inherit-from-a-non-class.a24
Uncaught: 'X' is not a class.
exit: 70
```

##### refusals/0047-inheritance-cycle.a24

```algol24
class A (B);
begin
end

class B (A);
begin
end
```

```console
$ algc refusals/0047-inheritance-cycle.a24
[ERROR] refusals/0047-inheritance-cycle.a24: A class can't inherit from itself.
[ERROR] 1 | class A (B);
[ERROR]   |       ^
Uncaught: A class can't inherit from itself.
exit: 70
```

### 12.5 Objects

**[CLS-015]**  `object N;` declares a class having exactly one instance, reached
by the name itself. The instance is built on first use, so an object may refer
to another declared later in the file.

    unit         An Object Takes Visibility Sections

##### conformance/0069-objects.a24

```algol24
object Config;
var Name : String := 'config';
begin
    function Ask (); begin Exit Later.Value (); end
end

// The instance is built on FIRST USE, so an object may refer to another
// declared below it.
object Later;
begin
    function Value (); begin Exit 'from Later'; end
end

WriteLn (Config.Name);
WriteLn (Config.Ask ());

// Exactly one instance: two references are the same object.
var A := Config;
var B := Config;
WriteLn (A = B);
```

```console
$ algc conformance/0069-objects.a24
config
from Later
true
```

**[CLS-016]**  An object is not callable. `Config()` is `Can only call functions
and classes.`

##### conformance/0070-object-is-not-callable.a24

```algol24
object Config;
begin
    function Value (); begin Exit 1; end
end

WriteLn (Config.Value ());

WriteLn (Config ());
```

```console
$ algc conformance/0070-object-is-not-callable.a24
1
Uncaught: Can only call functions and classes.
exit: 70
```

**[CLS-017]**  A `property` is a member of a class read **without parentheses**,
whose read is the call. It takes no parameters and may declare a return type.

```
class Stack;
var
private:
    Items : List;

begin
    constructor Init ();      begin this.Items := []; end
    procedure Push (V : Any); begin Items.Add (V); end

    property Count   : Integer; begin Exit Items.Length; end
    property IsEmpty : Boolean; begin Exit Items.Length = 0; end
end
```

Assigning to one is refused **where the receiver's type is known**, with
`'Count' is a property of Stack and cannot be assigned.` An inherited property
is still a property.

**It exists to give a read-only view of internal state**, which nothing else
in the language could express. A field is public — readable **and writable** — or
private, meaning invisible [DCL-011]; there is no third state, so a `Stack`
written in Algol-24 could not protect its own count while showing it, and was
strictly worse than the built-in it imitates, whose `Length` cannot be assigned.

**Nothing is checked at run time**, and that is deliberate. Assignment is
refused by the checker where the receiver's type is known and reported nowhere
when it is not — exactly as `private:` is silent there [DCL-015]. Enforcing
visibility at run time would put a check on every property *access*, which is not
worth buying a boundary the rest of the language does not have.

**A parameter list would have nowhere to arrive from**, which is why the
declaration has none. Leaving the parentheses off is what says the member is
read rather than called.

##### conformance/0168-a-read-only-property.a24

```algol24
class Stack;
var
private:
    Items : List;

begin
    constructor Init ();      begin this.Items := []; end
    procedure Push (V : Any); begin Items.Add (V); end

    property Count   : Integer; begin Exit Items.Length; end
    property IsEmpty : Boolean; begin Exit Items.Length = 0; end
end

var S := Stack ();
WriteLn (S.Count, ' ', S.IsEmpty);

S.Push (10);
S.Push (20);
WriteLn (S.Count, ' ', S.IsEmpty);

// A property reduces to its declared type, so this is an Integer context.
var N : Integer := S.Count;
WriteLn (N + 1);

// An inherited property is still a property.
class Deque (Stack);
begin
    constructor Init (); begin super.Init (); end
end

var D : Deque := Deque ();
WriteLn (D.Count);
D.Push (1);
WriteLn (D.Count);

// A method still reads as the method it is [TYP-012] -- only a property is
// called by being read.
class Plain;
begin
    constructor Init (); begin end
    function Size (); begin Exit 7; end
end

WriteLn (Plain ().Size);
WriteLn (Plain ().Size ());

// Through an UNTYPED receiver the checker has no class to ask, so the
// assignment is not refused there -- it reaches the instance, which is closed
// [CLS-018] and answers for itself.
try
    var A : Any := Stack ();
    A.Count := 99;
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0168-a-read-only-property.a24
0 true
2 false
3
0
1
<fn Size>
7
Undefined property 'Count'.
```

##### refusals/0168-assigning-to-a-property.a24

```algol24
class Stack;
var
private:
    Items : List;

begin
    constructor Init ();       begin this.Items := []; end
    property Count : Integer;  begin Exit Items.Length; end
end

var S : Stack := Stack ();

WriteLn (S.Count);

S.Count := 99;
```

```console
$ algc refusals/0168-assigning-to-a-property.a24
Uncaught: 'Count' is a property of Stack and cannot be assigned.
exit: 70
```

**[CLS-018]**  An instance is **closed**: assignment reaches only a field the
class declared. `B.Undeclared := 1` is `Undefined property 'Undeclared'.`

##### conformance/0169-an-instance-is-closed.a24

```algol24
class Box;
var Items : List;
begin
    constructor Init (); begin this.Items := []; end
end

var B : Any := Box ();

// A declared field is assignable.
B.Items := [1, 2];
WriteLn (B.Items.Length);

// One the class does not declare is not.
try
    B.Undeclared := 1;
except
    on e : String do WriteLn (e);
end

// And assigning over a METHOD is refused on the same terms -- a method is not a
// field either.
class WithMethod;
begin
    constructor Init (); begin end
    function Size (); begin Exit 7; end
end

try
    var W : Any := WithMethod ();
    W.Size := 1;
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0169-an-instance-is-closed.a24
2
Undefined property 'Undeclared'.
Undefined property 'Size'.
```

**[CLS-019]**  A **bare name inside a method** resolves in this order:

1. a **local** or a parameter
2. a **capture**, for a subprogram nested in the method
3. a **visible variable** — a file-scope `var` or `const` the file declares, or
   one an import exports [MOD-016]
4. a **field of the receiver**, as an implicit `this.Field`
5. a **built-in** [RT-001]

The two steps that matter are 3 and 5, because the field sits between them. A
**declared** variable beats a field of the same name; a **built-in** loses to
one. The asymmetry is the whole rule: a built-in is the only name in that list
nobody wrote down in this program, so it is the only one a field may take over.

**Step 4 is a FIELD and not a member.** A bare name read without parentheses is
a field read [CLS-007], so a *method* of the name is reached by `this.M` or by
calling it, never by the bare spelling. Where a class declares a method named
after a built-in, the bare name is therefore the built-in.

**A bare CALL is a different question** and is resolved by [MOD-017]: a visible
top-level subprogram first, then a member of the receiver, then a **built-in**.
The built-in is last for the reason it is last here, and it is the one place the
two orders agree: nobody wrote it down in this program, so it is the only name
either a field or a member may take over. So a class may declare a method named
`Length` and call it — which is the only spelling that reaches such a method at
all, since the bare read is a field read.

⚠️ **THAT LAST STEP WAS THREE ANSWERS IN THREE PROCESSORS, and at the built-in's
own argument count it was silent.** The tree walker answered the built-in, the
machine answered the method, and the C back end answered whichever the COUNT
suited — the built-in where it takes that many arguments and the method where it
does not. So `Str (5)` inside a class declaring `Str` printed `5` two ways and
`<5>` the third, with nothing to read the difference off.
`conformance/0245`.

**A UNIT NAME IS A VISIBLE NAME AND NO VISIBLE VARIABLE EITHER, so step 4
outranks it too — and the dotted spelling is where that is felt.** `Bells.Length`
inside a class with a field `Bells`, in a file that `uses bells`, is the field's
`Length`: the qualifier [MOD-010] loses to the field exactly as a subprogram, a
class and an enumeration's member do. A **local** of the name already won and a
file-scope `var` of the name already won, in all three processors; the field
alone did not, so a field named after a unit the file imports could be neither
read nor called, and no spelling could reach it. The qualifier is untouched
where the class declares no field of the name, which is what keeps the unit
reachable from the classes that are not hiding it.
`conformance/0243`.

##### conformance/0243-a-field-beats-a-unit-name.a24

```algol24
uses 'modules/Bells';

// CLS-019: a unit name is a visible NAME and no visible VARIABLE, so a FIELD of
// the receiver outranks it -- the one kind of visible name that step 4 was never
// told about.  A local of the name won and a file-scope var of the name won; the
// field alone lost, so a field named after a unit the file uses could neither be
// read nor called.

class Tower;
public:
var Bells := nil;
begin
    constructor Init ();
    begin
        Bells := [1, 2, 3];
    end

    // Read as a value, where the unit answered
    // `Undefined name 'Length' in unit 'Bells'.`
    function Counted () : Integer;
    begin
        Exit Bells.Length;
    end

    // And CALLED, which is the same question one spelling along: the C back end
    // called that one `not supported by the C back end yet`.
    function Pushed () : Integer;
    begin
        Bells.Add (4);

        Exit Bells.Length;
    end
end

var T := Tower ();
WriteLn (T.Counted ());
WriteLn (T.Pushed ());

// THE QUALIFIER IS UNTOUCHED WHERE NO FIELD HAS THE NAME, which is what keeps
// the unit reachable: from a class that declares none,
class Plain;
public:
var Other := nil;
begin
    constructor Init (); begin end

    function Reach () : Integer;
    begin
        Exit Bells.Peal + Bells.Ring (1);
    end
end

WriteLn (Plain ().Reach ());

// and from outside any class at all.
WriteLn (Bells.Peal);

// AN INHERITED FIELD IS A FIELD OF THE RECEIVER [CLS-006], so it outranks the
// unit from the subclass's own body.
class Base;
public:
var Bells := nil;
begin
    constructor Init (); begin end
end

class Derived (Base);
public:
begin
    constructor Init ();
    begin
        Bells := 'the parent''s field';
    end

    function Shown () : String;
    begin
        Exit Str (Bells);
    end
end

WriteLn (Derived ().Shown ());
```

```console
$ algc conformance/0243-a-field-beats-a-unit-name.a24
3
4
104
3
the parent's field
```

##### conformance/0245-a-member-beats-a-builtin-at-a-call.a24

```algol24
// CLS-019: a bare call inside a class reaches a MEMBER of the receiver before a
// built-in, which is the last step of the call's order as it is of the read's.
// Three processors gave three answers here, and at the built-in's own argument
// count the disagreement was silent.

class Shown;
public:
var Items := nil;
begin
    constructor Init ();
    begin
        Items := [1, 2];
    end

    // Named after Str, at the BUILT-IN'S OWN COUNT -- the silent case.
    function Str (V : Any) : String;
    begin
        Exit '<' + System.Str (V) + '>';
    end

    // And named after Length, at a count no built-in takes, which failed
    // loudly instead: `Expected 1 arguments but got 0.`
    function Length () : Integer;
    begin
        Exit 99;
    end

    function Report () : String;
    begin
        Exit Str (Length ());
    end

    // The qualifier still reaches the built-in from inside the class, which is
    // what keeps a member from putting one out of reach [RT-027], [MOD-011].
    function Counted () : Integer;
    begin
        Exit System.Length ('abcd');
    end
end

WriteLn (Shown ().Report ());
WriteLn (Shown ().Counted ());

// And the built-in answers everywhere a member does not.
WriteLn (Str (5));
WriteLn (Length ('abcde'));
```

```console
$ algc conformance/0245-a-member-beats-a-builtin-at-a-call.a24
<99>
4
5
5
```

**It is silent when it goes wrong, which is why the order is written down.** A
field named after a built-in answered `<fn Pos>` from inside its own class and
the field everywhere else, so nothing failed where the confusion was: the method
handed back a function value and the program died later, in unrelated
arithmetic, with a message carrying no location. The built-in names that are
also plausible field names include `Pos`, `Length`, `Copy`, `Str`, `Val`,
`Write`, `Set`, `Map`, `List` and `Buffer`.

    conformance  0213-a-bare-name-inside-a-method.a24

##### conformance/0213-a-bare-name-inside-a-method.a24

```algol24
// CLS-019: the order a bare name inside a method resolves in.  Pos, Length and
// Str are all built-ins [RT-001]; Cursor is not.
var Pos := 'the global';

class Thing;
var
    Pos    : Integer;
    Length : Integer;
    Cursor : Integer;

begin
    constructor Init ();
    begin
        this.Pos    := 42;
        this.Length := 7;
        this.Cursor := 9;
    end

    // A LOCAL first, over the global and over the field alike.
    function Local () : Any;      begin var Pos := 'the local'; Exit Pos; end

    // Then a VISIBLE GLOBAL, over a field of the same name.
    function Global () : Any;     begin Exit Pos; end

    // Then a FIELD, over a BUILT-IN -- which is the step a successful lookup
    // used to run straight past, answering '<fn Length>' from inside the class
    // where every other spelling answers the field.
    function Field () : Any;      begin Exit Length; end

    // A field whose name is no built-in, as the control.
    function Control () : Any;    begin Exit Cursor; end

    // Explicitly through the receiver, which reaches the field whatever else
    // the name means.
    function Qualified () : Any;  begin Exit this.Pos; end
end

var T := Thing ();
WriteLn ('local     : ' + Str (T.Local ()));
WriteLn ('global    : ' + Str (T.Global ()));
WriteLn ('field     : ' + Str (T.Field ()));
WriteLn ('control   : ' + Str (T.Control ()));
WriteLn ('qualified : ' + Str (T.Qualified ()));

// A METHOD is reached through the receiver, which answers it whatever else the
// name means -- here a built-in [RT-001].
//
// The BARE spelling of that same name is not pinned here, and deliberately: it
// answers the built-in in both other processors and the C back end cannot hold
// a built-in as a value at all, so a case comparing it would be red for that
// gap rather than for this rule.  finished/PLAN-0.2.4.md item 11 carries it.
class Other;
begin
    constructor Init (); begin end

    function Copy () : Integer; begin Exit 99; end

    function Receiver () : Any;  begin var G := this.Copy;   Exit G (); end
end

var O := Other ();
WriteLn ('this. method  : ' + Str (O.Receiver ()));
```

```console
$ algc conformance/0213-a-bare-name-inside-a-method.a24
local     : the local
global    : the global
field     : 7
control   : 9
qualified : 42
this. method  : 99
```

**STEP 3 IS A VARIABLE AND NOTHING WIDER, which is the half the step's own
wording carries and two processors did not.** A subprogram, a class and an
enumeration's member are each a visible **name**, and not one of them is a
visible **variable** — so a field outranks all three, exactly as it outranks a
built-in. The kind of the declaration decides it and the kind of the *value*
cannot: a `var` holding a subprogram is still a variable.

**It is silent from inside the class and shows only from outside.** A
constructor's write and a method's read go to the same wrong binding, so the
class behaves correctly and the field is simply never set — `nil` to every
reader but itself.

**And the WRITE is where it does damage, because the binding it lands on
belongs to somebody else.** A field named after an imported subprogram
overwrote that subprogram program-wide, so constructing one instance left the
unit that exported it unable to call its own function, and the fault was
reported *there* — in a file nothing had touched. Where the name is a class,
the class itself is overwritten and nothing can construct one afterwards.

**A constant reached through no import of this file is not visible either**
[MOD-009], so a field of its name is the field's own name. Refusing the write
as an assignment to that constant named a declaration the file cannot see,
about a program that is correct — and refused it in all three processors,
since the question was asked from one table for the whole program.

    conformance  0234-a-field-beats-a-name-that-is-no-variable.a24

##### conformance/0234-a-field-beats-a-name-that-is-no-variable.a24

```algol24
uses 'modules/Signage';
uses 'modules/Named';
uses 'modules/Mid';

// CLS-019: Signage imports Sizer, which exports a top-level 'Size', and names
// a FIELD after it.  A subprogram is no visible VARIABLE, so step 4 answers
// and the field is what the class reads and writes.
var S := Sign ('hello');
WriteLn (S.Shout ());

// Seen from outside, which is the only place the confusion showed: the
// constructor and the method agreed with each other and with nothing else.
WriteLn (S.Size);

// And the write stayed inside the instance.  Reaching the import instead
// overwrote it, so this call into Signage's own 'uses' failed in Signage.
WriteLn (Str (Measured ()));

// An enumeration's MEMBER is no variable either [ENU-002].
class Lamp;
public:
var Idle : String;
begin
    constructor Init ();            begin Idle := 'the field'; end
    function Shows () : String;     begin Exit Idle; end
end

var L := Lamp ();
WriteLn (L.Shows ());
WriteLn (L.Idle);

// Nor is a CLASS, where the write is worse than a wrong read: it replaced the
// class, so the second construction below could not be made at all.
class Team;
public:
var Size : Integer := 0;
begin
    constructor Init (N : Integer); begin Size := N; end
end

class Player (Team);
public:
var Team : List;
begin
    constructor Init (Mates : List);
    begin
        super.Init (1);
        Team := Mates;
        Team.Add (this);
    end
end

var Squad := [];
var P := Player (Squad);
WriteLn (Str (Squad.Length));
WriteLn (Str (Team (3).Size));

// MOD-009: Deep declares a 'const Reach' and this file imports Mid, not Deep
// -- so the constant is exported to nobody here and a field of its name is the
// field.  Refusing this write named a constant three files away.
class Reader;
public:
var Reach : Boolean := False;
begin
    constructor Init (); begin Reach := True; end
end

WriteLn (Str (Reader ().Reach));

// Mid still answers, so nothing was taken from it on the way.
WriteLn (MidName ());
```

```console
$ algc conformance/0234-a-field-beats-a-name-that-is-no-variable.a24
hello!
hello
7
the field
the field
1
3
true
from Mid
```

---

## 13. Enumerations

### 13.1 Declaration

**[ENU-001]**  An enumeration is declared with `type`, naming its members in
order.

```
EnumDecl = "type" identifier "=" "(" identifier { "," identifier } ")" ";" .
SubrangeDecl = "type" identifier "=" bound ".." bound ";" .
bound = [ "-" ] integer_lit .
```

##### conformance/0071-enumerations.a24

```algol24
type Colour = (RED, GREEN, BLUE);
type Fruit  = (APPLE, PEAR);

// ENU-002: each member binds as a BARE NAME and is also reachable qualified.
// Both spellings denote the same interned object.
WriteLn (RED);
WriteLn (Colour.RED);
WriteLn (RED = Colour.RED);

// ENU-007: a member renders as its bare name.
WriteLn (Str (BLUE));

// ENU-006: 'is' is true for the member's own type and false for every other.
WriteLn (RED is Colour);
WriteLn (RED is Fruit);
WriteLn (APPLE is Fruit);

// ENU-005: members compare by IDENTITY.  A member is never equal to a member
// of another enumeration, whatever they are called, and not to its own name as
// text.
WriteLn (RED = GREEN);
WriteLn (RED = APPLE);
WriteLn (RED = 'RED');

// ENU-001: the members are named in order, and the declaration is the only
// place that order appears.
var Seen := '';
for var C in [RED, GREEN, BLUE] do Seen := Seen + Str (C) + ' ';
WriteLn (Seen);
```

```console
$ algc conformance/0071-enumerations.a24
RED
RED
true
BLUE
true
false
true
false
false
false
RED GREEN BLUE 
```

**[ENU-002]**  Each member is bound as a **bare name** in the enclosing scope and
is also reachable qualified as `Type.Member`. Both spellings denote the **same
interned object**, so `RED = Color.RED` is true.

    unit         Both Spellings Of An Enum Member Type As The Enum
    conformance  0071-enumerations.a24

**[ENU-003]**  Two enumerations **may** share a member name. Declaring
`type First = (A, B);` and `type Second = (A, C);` in one scope is accepted, and
neither declaration is affected by the other.

The declaration used to be refused with `'A' is already defined.`, so adding
a member to one enumeration could break an unrelated one elsewhere in the
program — and `First.A`, which is unambiguous, never got a chance to help.

    conformance  0123-enumerations-may-share-member-names.a24

**[ENU-011]**  A **bare** member name bound by more than one enumeration in
scope is ambiguous, and using it is refused with
`'A' is ambiguous: First or Second.` The qualified form [ENU-002] resolves it:
`First.A` and `Second.A` are two different members.

A bare name bound by only one enumeration in scope is unambiguous and needs no
qualifier, which is the ordinary case and the reason members bind bare at all.

**The refusal belongs to the use, not to the declaration.** Two enumerations
that never meet an ambiguous use coexist without complaint, and a program is
told about a name only where it actually cannot be resolved.

The ambiguous name is **removed** from the scope's bindings rather than left
in it holding one of the two, so a bare read cannot quietly find one. The
qualified form is unaffected: it reaches the member through the enumeration
rather than through that binding.

##### conformance/0123-enumerations-may-share-member-names.a24

```algol24
type First  = (A, B);
type Second = (A, C);

// Qualified: unambiguous, and they are different members of different types.
WriteLn (First.A);
WriteLn (Second.A);
WriteLn (First.A = Second.A);

// Bare, and bound by only one enumeration each.  A shared name does not make
// its neighbors ambiguous [ENU-003].
WriteLn (B);
WriteLn (C);

// Bare 'A' is the error, and it is the LAST thing that happens: everything
// above ran.  A name is refused where it cannot be resolved, not where it was
// declared.
WriteLn (A);
```

```console
$ algc conformance/0123-enumerations-may-share-member-names.a24
A
A
false
B
C
Uncaught: 'A' is ambiguous: First or Second.
exit: 70
```

**[ENU-004]**  Naming a member the type does not have is `Undefined enum member
'X'.`

##### conformance/0072-unknown-enum-member.a24

```algol24
type Colour = (RED, GREEN);

WriteLn (Colour.RED);

WriteLn (Colour.Nope);
```

```console
$ algc conformance/0072-unknown-enum-member.a24
RED
Uncaught: Undefined enum member 'Nope'.
exit: 70
```

### 13.2 Values

**[ENU-005]**  Members compare by **identity** [VAL-011]. A member of one
enumeration is never equal to a member of another, whatever they are called.

    unit         An Enum Member Does Not Satisfy Another Enum
    conformance  0071-enumerations.a24

**[ENU-006]**  `M is T` is true for the member's own type and false for every
other.

    unit         An Enum Type Name Types As Itself
    conformance  0071-enumerations.a24

**[ENU-007]**  A member renders as its bare name: `Str(RED)` is `RED`.

    conformance  0071-enumerations.a24

**[ENU-008]**  Members are **not ordered**. `RED < GREEN` is `Operands must be
numbers.`

A program that needs an order compares ordinals [ENU-010]. The operators are
left alone deliberately: `<` on two members would have to mean position, and
position is exactly the property [ENU-009] shows to be a trap when it acts
implicitly.

##### conformance/0073-enum-members-are-not-ordered.a24

```algol24
type Colour = (RED, GREEN, BLUE);

WriteLn (RED = RED);
WriteLn (RED <> GREEN);

WriteLn (RED < GREEN);
```

```console
$ algc conformance/0073-enum-members-are-not-ordered.a24
true
true
Uncaught: Operands must be numbers.
exit: 70
```

### 13.3 The ordinal

**[ENU-009]**  The **first member of every enumeration is falsey**, and every
later member is truthy, because truthiness reads the member's position
[VAL-008].

This is deliberate. It lets a program declare its own two-valued types and use
them directly in a condition, with no comparison and no conversion:

```
type Flag   = (Off, On);
type Answer = (No, Yes);

if F then …
```

**The discipline it asks for: put the absent, off or zero member first.** The
position is part of the declaration's meaning, so reordering members changes the
truth of every condition written over them — in the same way, and for the same
reason, that reordering a `case`'s arms changes which one runs. The position is
readable [ENU-010], so nothing here is hidden.

This compiler's own enumerations already follow the convention: `FUN_NONE`
and `CLASS_NONE` are the first members of `FunctionType` and `ClassType`.

##### conformance/0074-enum-truthiness.a24

```algol24
type Colour = (RED, GREEN, BLUE);

// The first member is falsey; every later member is truthy.
if RED   then WriteLn ('RED truthy');   else WriteLn ('RED falsey');
if GREEN then WriteLn ('GREEN truthy'); else WriteLn ('GREEN falsey');
if BLUE  then WriteLn ('BLUE truthy');  else WriteLn ('BLUE falsey');

// Which is the point of the rule: a program may declare its own two-valued
// types and use them directly in a condition, with no comparison and no
// conversion.
type Flag   = (Off, On);
type Answer = (No, Yes);

procedure Report (Label, V);
begin
    if V then WriteLn (Label + ' is on');
    else WriteLn (Label + ' is off');
end

Report ('Off   ', Off);
Report ('On    ', On);
Report ('No    ', No);
Report ('Yes   ', Yes);

// The discipline: the position is part of the declaration's meaning.  These
// two enumerations differ only in the order of their members, and every
// condition written over them differs with it.
type Forward  = (Zero, One);
type Backward = (One2, Zero2);

Report ('Zero  ', Zero);
Report ('Zero2 ', Zero2);
```

```console
$ algc conformance/0074-enum-truthiness.a24
RED falsey
GREEN truthy
BLUE truthy
Off    is off
On     is on
No     is off
Yes    is on
Zero   is off
Zero2  is on
```

**[ENU-010]**  A member answers `Ordinal`, its **zero-based position** in the
declaration. `RED.Ordinal` is 0 and `BLUE.Ordinal` is 2. It answers no other
property.

The ordinal is what a program needs to order members [ENU-008], to index an
array by one, or to write one out and read it back. It also governs truthiness
[ENU-009], and a program could once discover that only by testing a member for
truth.

##### conformance/0113-enum-ordinal.a24

```algol24
type Colour = (RED, GREEN, BLUE);

WriteLn (RED.Ordinal);
WriteLn (GREEN.Ordinal);
WriteLn (BLUE.Ordinal);
WriteLn (RED.Ordinal is Integer);

// The position GOVERNS behavior: truthiness reads it, so the first member
// of every enumeration is falsey [ENU-009].  A program could once discover
// that only by testing a member for truth.
if RED then WriteLn ('RED truthy'); else WriteLn ('RED falsey');
WriteLn (RED.Ordinal = 0);

// It is also what a program needs to put members in an order, which they do
// not have themselves [ENU-008].
WriteLn (RED.Ordinal < BLUE.Ordinal);
```

```console
$ algc conformance/0113-enum-ordinal.a24
0
1
2
true
RED falsey
true
true
```

---

## 14. Collections

**This chapter describes the collections as built-ins, which is what they
are.** A second set written in Algol-24 may one day stand **beside** them
rather than replace them, in which case this chapter keeps describing the
natives and the library's behavior is documented with the library.

**`Array` is what a library implementation would be built on**, and it stays:
nothing in the language can express a fixed-size, constant-time store of
arbitrary values. The literal forms `[…]` and `[:]` also stay, and they are why
`List` and `Map` keep their names in the core whatever a library calls its
own.

**The rules below are therefore expected to leave this specification**, and
their conformance cases with them. That is not a failure of either: a rule that
stops describing the *language* because its subject became a *library* has been
retired, not falsified, and the cases that pinned it become the unit tests of
the unit that replaces it. They are worth writing now precisely because they are
the behavioral target that unit has to meet.

One rule in this chapter is **not** provisional in that way. [COL-007]
specifies insertion order for every collection, including `Set` and `Map`, and
any replacement must reproduce it — it was specified rather than left to the
representation because both processors must agree, and a unit is a third
implementation with the same obligation.

### 14.1 Construction

**[COL-001]**  A bracketed list of values is a `List`, and `[]` is an empty one.
A bracketed list of `key : value` pairs is a `Map`, and `[:]` is an empty one.

##### conformance/0075-collection-construction.a24

```algol24
// COL-001: a bracketed list of values is a List; of key : value pairs, a Map.
var L := [1, 2, 3];
var M := [1 : 'one', 2 : 'two'];
WriteLn (L is List);
WriteLn (M is Map);
WriteLn (L.Length);
WriteLn (M.Length);

// And the empty forms are distinguished by the colon.
WriteLn ([] is List);
WriteLn ([:] is Map);
WriteLn ([].Length);
WriteLn ([:].Length);

// COL-002: the constructors.
WriteLn (List () is List);
WriteLn (Set () is Set);
WriteLn (Stack () is Stack);
WriteLn (Map () is Map);
WriteLn (Array (3) is Array);
WriteLn (Array (3).Length);

// Set(L) builds a Set from a collection, keeping each value once.
WriteLn (Set ([1, 1, 2]).Length);
```

```console
$ algc conformance/0075-collection-construction.a24
true
true
3
2
true
true
0
0
true
true
true
true
true
3
2
```

##### conformance/0143-a-large-computed-literal.a24

```algol24
var N := 7;
var Big := [N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N, N];

WriteLn (Big.Length);
WriteLn (Big[0] + Big[149]);
```

```console
$ algc conformance/0143-a-large-computed-literal.a24
150
14
```

**[COL-002]**  `List()`, `Set()`, `Stack()` and `Map()` construct empty
collections, `Set(L)` builds a Set from a collection, and `Array(N)` an Array of
`N` elements.

    conformance  0075-collection-construction.a24

### 14.2 Members

**[COL-003]**  Every collection answers `Length` and `IsEmpty` as properties, and
`Contains` as a method. Everything else is per kind:

| | List | Set | Stack | Array | Map |
| --- | :-: | :-: | :-: | :-: | :-: |
| `Length` `IsEmpty` `Contains` | ● | ● | ● | ● | ● |
| `Get` | ● | | | ● | ● |
| `Add` | ● | ● | | | |
| `Insert` `RemoveAt` | ● | | | | |
| `IndexOf` `Sort` | ● | | | ● | |
| `Clear` | ● | ● | ● | | ● |
| `Remove` | | ● | | | ● |
| `Set` `Fill` | | | | ● | |
| `Put` `Keys` `Values` | | | | | ● |
| `ToList` | | ● | | | |
| `Push` `Pop` `Peek` | | | ● | | |

This table is checked against the interpreter by `spec/spec.sh`, which asks
`spec/members.a24` which members each kind actually answers for. A matrix
transcribed into a specification and checked by nobody is the most rot-prone
thing this document can hold.

##### conformance/0076-collection-members.a24

```algol24
var L := [3, 1, 2];
WriteLn (Str (L.Length) + ' ' + Str (L.IsEmpty) + ' ' + Str (L.Contains (1)));
WriteLn (L.Get (0));
L.Add (9);      WriteLn (L.Length);
L.Insert (0, 0); WriteLn (L.Get (0));
WriteLn (L.IndexOf (9));
L.RemoveAt (0); WriteLn (L.Get (0));

var S := Set ();
S.Add (1); S.Add (2);
WriteLn (Str (S.Length) + ' ' + Str (S.Contains (1)));
WriteLn (S.ToList () is List);
S.Remove (1);   WriteLn (S.Length);

var K := Stack ();
K.Push (1); K.Push (2);
WriteLn (Str (K.Peek ()) + ' ' + Str (K.Pop ()) + ' ' + Str (K.Length));

var A := Array (3);
A.Set (0, 'x'); WriteLn (A.Get (0));
A.Fill ('y');   WriteLn (Str (A.Get (0)) + Str (A.Get (2)));

var M := Map ();
M.Put (1, 'one');
WriteLn (Str (M.Get (1)) + ' ' + Str (M.Contains (1)));
WriteLn (Str (M.Keys ().Length) + ' ' + Str (M.Values ().Length));
M.Remove (1);   WriteLn (M.Length);

// COL-004: a List has no Remove.  Removing a value means saying WHICH one,
// because a List may hold the same value more than once.
var Dup := [7, 8, 7];
Dup.RemoveAt (Dup.IndexOf (7));
WriteLn (Str (Dup.Length) + ' ' + Str (Dup.Get (0)) + Str (Dup.Get (1)));
```

```console
$ algc conformance/0076-collection-members.a24
3 false true
3
4
0
4
3
2 true
true
1
2 2 1
x
yy
one true
1 1
0
2 87
```

**[COL-004]**  A `List` has **no `Remove`**. Removing a value from a List
means finding it with `IndexOf` and passing that to `RemoveAt`, while a `Set` and
a `Map` remove by value and by key directly.

The asymmetry has a reason, and it is not an oversight. A List may hold the
same value more than once, so "remove this value" has no single meaning — the
first, the last, or all of them — while a Set holds each value once and a Map
each key once, so for those it has exactly one. Making a program write `IndexOf`
and `RemoveAt` is making it say which it meant.

    conformance  0076-collection-members.a24

**[COL-005]**  A member a kind does not have is `Undefined property 'X'.`

A member the kind *does* have is a value before it is a call, as a method of
an instance is [CLS-011]: `L.Sort` reads as something callable. That is also the
only way to ask whether a kind has a member without arranging arguments for it,
which is how `spec/members.a24` — the source [COL-003]'s matrix is checked
against — probes for one.

##### conformance/0077-undefined-collection-member.a24

```algol24
var K := Stack ();
K.Push (1);
WriteLn (K.Peek ());

WriteLn (K.Get (0));
```

```console
$ algc conformance/0077-undefined-collection-member.a24
1
Uncaught: Undefined property 'Get'.
exit: 70
```

##### conformance/0144-a-collection-member-without-the-call.a24

```algol24
var L := [3, 1, 2];

var Sort := L.Sort;
Sort ();
WriteLn (L[0]);

var Add := L.Add;
Add (9);
WriteLn (L.Length);

// A member the kind does not have is refused on this path too [COL-005].
try
    var Nope := L.Push;
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0144-a-collection-member-without-the-call.a24
1
4
Undefined property 'Push'.
```

**[COL-006]**  A collection member's name is matched **case-insensitively**,
as every name in the language is [SRC-011]. `L.Add(2)` and `L.add(2)` are the
same member.

The comparison literals in `ObjCollection`, `ObjFile` and `ObjBuffer` are
written **folded**, and the incoming member is folded to meet them. The
diagnostic still quotes the member as the program wrote it: `L.Zap` is
`Undefined property 'Zap'.`, not `'zap'`.

    conformance  0126-identifiers-are-case-insensitive.a24

### 14.3 Order

**[COL-007]**  Every collection iterates in **insertion order**, including
`Set` and `Map`. This is specified rather than left to the representation,
because both processors must produce the same output.

##### conformance/0078-collection-order.a24

```algol24
// COL-007: every collection iterates in INSERTION order, including Set and
// Map.  Inserted 3, 1, 2 -- so 3, 1, 2 comes back, not 1, 2, 3.
var L := [3, 1, 2];
var S := Set ([3, 1, 2]);
var M := [3 : 'c', 1 : 'a', 2 : 'b'];

procedure Walk (Label, C);
begin
    Write (Label);
    for var E in C do Write (Str (E) + ' ');
    WriteLn ('');
end

Walk ('List : ', L);
Walk ('Set  : ', S);
Walk ('Map  : ', M);

// COL-008: re-assigning an existing key keeps its ORIGINAL position.
M.Put (3, 'changed');
Walk ('Map  : ', M);
WriteLn (M.Get (3));

// A key not present goes to the end.
M.Put (9, 'new');
Walk ('Map  : ', M);

// COL-009: Keys() and Values() answer in that same order, element for element.
Walk ('Keys : ', M.Keys ());
Walk ('Vals : ', M.Values ());
```

```console
$ algc conformance/0078-collection-order.a24
List : 3 1 2 
Set  : 3 1 2 
Map  : 3 1 2 
Map  : 3 1 2 
changed
Map  : 3 1 2 9 
Keys : 3 1 2 9 
Vals : changed a b new 
```

**[COL-008]**  Re-assigning an existing Map key keeps the key's **original
position**. `Put` on a key already present replaces the value and does not move
it to the end.

    conformance  0078-collection-order.a24

**[COL-009]**  `Keys()` and `Values()` answer in that same order, so the two
correspond element for element.

    conformance  0078-collection-order.a24

### 14.4 Behavior

**[COL-010]**  A `Set` holds each value once. Adding a value it already has
leaves its length unchanged.

##### conformance/0079-collection-behavior.a24

```algol24
// COL-010: a Set holds each value once.
var S := Set ([1, 1, 2]);
WriteLn (S.Length);
S.Add (2);
WriteLn (S.Length);
S.Add (3);
WriteLn (S.Length);

// COL-011: Remove answers DIFFERENT KINDS OF THING by kind.
// A Map returns the value removed, and nil when the key was absent.
var M := [1 : 'one'];
WriteLn (M.Remove (1));
WriteLn (M.Remove (99));

// A Set returns whether there was anything to remove.
var T := Set ([1]);
WriteLn (T.Remove (1));
WriteLn (T.Remove (99));
```

```console
$ algc conformance/0079-collection-behavior.a24
2
2
3
one
nil
true
false
```

**[COL-011]**  `Remove` answers **different kinds of thing** by kind. A `Map`
returns the value removed, and `nil` when the key was absent. A `Set` returns
whether there was anything to remove.

Each answer is the useful one for its kind — a Map's removed value is worth
having, and a Set has nothing to hand back but whether it did anything — but the
two cannot be used interchangeably, and nothing in the call says which is coming.

    conformance  0079-collection-behavior.a24

**[COL-012]**  Membership — `Contains`, `in`, and Map key lookup — uses the
equality of [VAL-009], so a collection holding `1.0` contains `1`. See
[VAL-013].

A collection still compares by **identity**, and that is unchanged: two Lists
of the same contents are not equal, so `[1] in [[1]]` is false. Promotion is
between the numeric types, not a structural comparison.

    conformance  0127-membership-follows-equality.a24

**[COL-013]**  `Sort` orders in place and is **stable**. It orders numbers
against numbers and text against text; mixing them is `Can only sort numbers
against numbers, or text against text.`

**Text is ordered by [VAL-014]**, the same ordering `<` gives, rather than by
a second one that happens to agree. Comparing bytes would stop at an embedded
zero a String is entitled to hold, and matches only because UTF-8 is designed so
byte order follows code-point order.

##### conformance/0080-sort.a24

```algol24
// Sort orders in place -- the List itself is changed, and nothing is returned
// that has to be caught.
var N := [3, 1, 2];
N.Sort ();
for var E in N do Write (Str (E) + ' ');
WriteLn ('');

// It orders text against text as well as numbers against numbers.
var T := ['pear', 'apple', 'fig'];
T.Sort ();
for var E in T do Write (E + ' ');
WriteLn ('');

// An Array sorts too.
var A := Array (3);
A.Set (0, 3); A.Set (1, 1); A.Set (2, 2);
A.Sort ();
WriteLn (Str (A.Get (0)) + Str (A.Get (1)) + Str (A.Get (2)));

// Mixing them is refused.
var Mixed := [1, 'text'];
Mixed.Sort ();
```

```console
$ algc conformance/0080-sort.a24
1 2 3 
apple fig pear 
123
Uncaught: Can only sort numbers against numbers, or text against text.
exit: 70
```
    conformance  0166-text-is-ordered.a24

**[COL-014]**  Subscripting reads by position for a `List` and an `Array` and by
key for a `Map`. A `Set` has no positions and is refused with `Subscript target
should be an ordinal.`

##### conformance/0081-subscripting-by-kind.a24

```algol24
// By POSITION for a List and an Array.
var L := [10, 20, 30];
WriteLn (L[1]);

var A := Array (2);
A[0] := 'x';
WriteLn (A[0]);

// By KEY for a Map -- the subscript is the key, not a position.
var M := [7 : 'seven'];
WriteLn (M[7]);

// A String is subscriptable and not assignable, and says so -- a different
// complaint from the one a target without a subscript path gets.
try
    var T := 'abc';
    T[0] := 'x';
except
    on e : String do WriteLn (e);
end

// A Set has no positions.
var S := Set ([1, 2]);
WriteLn (S[0]);
```

```console
$ algc conformance/0081-subscripting-by-kind.a24
20
x
seven
Strings are immutable.
Uncaught: Subscript target should be an ordinal.
exit: 70
```

**[COL-015]**  An `Array` is fixed in size and does not grow on assignment — see
[TYP-008].

    conformance  0029-array-is-fixed.a24

---

## 15. Modules

### 15.1 Importing

**[MOD-001]**  `uses` imports another file. A bare identifier names the file of
that name with `.a24` appended; a quoted string is a path.

```
UsesStmt = "uses" ( identifier | string_lit ) ";" .
```

##### conformance/0082-module-import.a24

```algol24
// MOD-001: a quoted string is a path, resolved beside this file first.
uses 'modules/Alpha';

// MOD-005: a module exports its top-level declarations...
WriteLn (OnlyAlpha ());

// MOD-010: ...and an exported name may be qualified by its unit.  The
// qualifier is resolved statically as a unit, not evaluated as a value.
WriteLn (Alpha.OnlyAlpha ());
WriteLn (Alpha.Shared ());

// MOD-006: 'private' at the top level of a module hides a single declaration.
// Alpha's Hidden is not reachable here -- see 0084 for the diagnostic.
WriteLn (OnlyAlpha () = Alpha.OnlyAlpha ());
```

```console
$ algc conformance/0082-module-import.a24
only in Alpha
only in Alpha
from Alpha
true
```

**[MOD-002]**  A module name is the one place [SRC-011] does **not** reach.
It names a file, and the filesystem decides how that name is matched — case-
insensitively on macOS and Windows, sensitively on Linux. `uses scanner` may
therefore find `Scanner.a24` on one machine and fail on another.

This is stated rather than fixed because the language does not own the
filesystem. A program that wants to run everywhere spells a module name exactly
as the file is named.

**This rule is about the LOOKUP, and it is the only part left to the platform.**
What a found program *means* is the language's, and there the name folds like
any other identifier: two units whose names differ only in case are one name
declared twice and the program is refused, on every platform alike [MOD-018].

A module is looked for **beside the importing file first**, then in the working
directory, then in an **installed library** if there is one. Two directories
may therefore hold files of one name without either reaching the other's.
Failure is `Could not find module 'X': no X.a24 in …`, naming the places
searched.

**Nearer wins, and the installed library is last** — so a unit a program keeps
beside itself always beats one of the same name that happens to be installed,
and installing a library can never change what an existing program means by a
name.

**Where the installed library is, the implementation decides**; the language
does not name a directory. It has no way to be told its own install prefix, so
a processor answers from its own binary's path — this one looks beside the
binary and then in the `bin/../share` layout a package manager makes. A
processor that finds none searches the first two places only, which is what it
did before this rule had a third.

The third place exists because a library has to be *reachable by its name*. A
package manager installs units outside the program's directory, so without it
`uses graph;` could only be written as the full path to the installed file, in
every importing file — which is not a library so much as a convention about
where to copy one.

**A unit that calls into C needs its shared objects found too**, and that is
[FUN-017]: the same directories, asked a different question. A module path
alone would resolve the source and fail at the first foreign call, which is
most of what an installed library is. The working directory is one of those
directories for both, though [FUN-017] asks it later in its order than this
rule does — the note there says why.

    conformance  0082-module-import.a24

**[MOD-003]**  A module is loaded and executed **once**, keyed by its resolved
path, however many files import it. A second import of the same file sees the
names without re-running the body.

##### conformance/0083-module-runs-once.a24

```algol24
uses 'modules/Counted';
uses 'modules/AlsoUsesCounted';

WriteLn (CountedName ());
WriteLn (Reach ());
```

```console
$ algc conformance/0083-module-runs-once.a24
Counted body ran
from Counted
from Counted
```

**[MOD-004]**  A file may open with `unit N;`. If present, `N` must match the
file's own name: `Unit 'Wrong' must match its file name 'Mismatch'.`

##### refusals/0029-unit-name-must-match-the-file.a24

```algol24
uses 'conformance/modules/Mismatch';

WriteLn (W ());
```

```console
$ algc refusals/0029-unit-name-must-match-the-file.a24
[ERROR] conformance/modules/Mismatch.a24: Unit 'Wrong' must match its file name 'Mismatch'.
[ERROR] 4 | unit Wrong;
[ERROR]   |      ^^^^^
Uncaught: Unit 'Wrong' must match its file name 'Mismatch'.
exit: 70
```

The file named is **the module's**, not the importing program's: the mismatched
`unit` header is in `Mismatch.a24` and that is where line 4 is. This case
recorded the program's name until a diagnostic learned to name the file its
token came from [ERR-005], and it is the only case in the corpus that changed
when it did.

### 15.2 Exports

**[MOD-005]**  A module exports its top-level declarations, except those marked
`private`.

    conformance  0082-module-import.a24

**[MOD-006]**  At the top level of a module, `private` precedes a **single
declaration** and hides it. It is not a section marker there, unlike inside a
class [DCL-011].

    unit         Module Private Is Not A Section Marker
    conformance  0082-module-import.a24

**[MOD-007]**  A private name is invisible to an importer both bare and
qualified. Qualified, it is `Undefined name 'Hidden' in unit 'Mid'.`

##### conformance/0084-module-private.a24

```algol24
uses 'modules/Alpha';

WriteLn (Alpha.OnlyAlpha ());

WriteLn (Alpha.Hidden ());
```

```console
$ algc conformance/0084-module-private.a24
only in Alpha
Uncaught: Undefined name 'Hidden' in unit 'Alpha'.
exit: 70
```

**Two units may therefore declare a private subprogram of ONE name**, and that
is a consequence of this rule rather than a separate permission: neither can
see the other's, so neither is a redeclaration. It is worth a case of its own
because it is the only way two top-level subprograms in one program can carry
the same name, which makes their emitted C symbols the same — `prism` reported
a program this shape failing to compile where both other processors ran it.

##### conformance/0229-two-units-hide-one-name.a24

```algol24
// MOD-007: two units may each declare a private subprogram of one name,
// because neither can see the other's -- so both reach the C back end with
// the same mangled symbol, and each file needs its own signature table.
uses 'modules/HidesHelperToo';
uses 'modules/HidesHelper';

WriteLn (FromHere () + ' and ' + FromThere ());
```

```console
$ algc conformance/0229-two-units-hide-one-name.a24
here and there
```

**[MOD-008]**  Two imported modules **may** export one name. Importing both is
accepted, and neither module is affected by the other.

The import used to be refused with `'Clash' is already defined; mark it
private in one of the modules.` — advice to edit a module because of what some
other module, possibly written by someone else, happens to export.

    conformance  0124-modules-may-share-exported-names.a24

**[MOD-013]**  A **bare** name exported by more than one imported module is
ambiguous, and using it is refused with
`'Shared' is ambiguous: Alpha or Beta.` The qualifier [MOD-010] resolves it:
`Alpha.Shared()` and `Beta.Shared()` are two different functions.

A bare name exported by only one imported module is unambiguous and needs no
qualifier, which is the ordinary case.

**The refusal belongs to the use, not to the import.** Two modules that
export a common name and are never used ambiguously coexist without complaint,
and a program is told about a name only where it actually cannot be resolved.

This is [ENU-011] applied to units, and for the same reason: a name that
cannot be resolved is a property of the *use*, not of the declaration. It also
removes the need for the advice the old diagnostic gave — a module should not
have to be edited because of what some other module, possibly written by someone
else, happens to export.

Detected where the name is **resolved through the imports**, which is the
only place the ambiguity is real. Importing one module twice is not a clash with
itself: the same environment appearing twice in the import list is still one
module.

##### conformance/0124-modules-may-share-exported-names.a24

```algol24
uses 'modules/Alpha';
uses 'modules/Beta';

WriteLn (Alpha.Shared ());
WriteLn (Beta.Shared ());

// Bare, and exported by only one module each [MOD-008].
WriteLn (OnlyAlpha ());
WriteLn (OnlyBeta ());

// Bare 'Shared' is the error, and it is the LAST thing that happens.
WriteLn (Shared ());
```

```console
$ algc conformance/0124-modules-may-share-exported-names.a24
from Alpha
from Beta
only in Alpha
only in Beta
Uncaught: 'Shared' is ambiguous: Alpha or Beta.
exit: 70
```

**[MOD-016]**  A file's **own top-level declaration** is resolved before its
imports. A name a file declares itself means that declaration, whatever an
imported module exports under the same name — so a module can never change what
an importing file means by a name the file declares, and [MOD-013]'s ambiguity
does not arise for such a name at all.

It holds for every kind of declaration against every kind of export. A `var` or
a `const` wins over an imported subprogram, over an imported enumeration's
member [ENU-002], and over an imported class; a subprogram wins over an imported
`var`. The file's own declaration is simply nearer, which is [DCL-003] reaching
one scope further out — the imports are the scope enclosing the file, and a
declaration shadows what encloses it.

**It is the silence that makes this worth stating.** An importer whose own
variable lost to an imported enumeration member read as that member, and every
assignment to it was discarded with no diagnostic: the name was permanently
truthy and the arithmetic around it stayed plausible. A program paid out every
win and charged for no spin that way, with its balance climbing from 5,000 to
196,576 before anything compared the totals.

    conformance  0211-own-declaration-beats-an-import.a24

##### conformance/0211-own-declaration-beats-an-import.a24

```algol24
uses 'modules/Named';
uses 'modules/Middle';

// MOD-016: this file declares both names itself, so each means its own
// declaration -- not Named's enumeration member and not Named's function.
var Spinning := False;
var Money    := 5;

WriteLn (Str (Spinning));

// The assignment reaches the variable.  Resolving the read to the member
// instead discarded every write in silence and left the name truthy.
Spinning := True;
WriteLn (Str (Spinning));

WriteLn (Str (Money));

// An imported name this file declares nothing of is reached as usual.
WriteLn (Str (Idle));

// And a unit's own const wins inside IT, over a subprogram of that name
// exported by the unit it imports.
WriteLn (Str (Run (100)));
```

```console
$ algc conformance/0211-own-declaration-beats-an-import.a24
false
true
5
Idle
384
```

**[MOD-018]**  Two units whose names differ **only in case** are one unit name
declared twice, and a program reaching both is refused:

```
Two units whose names differ only in case: 'a/Alpha.a24' and 'b/alpha.a24'.
A unit name is matched without regard to case.
```

A unit name is an identifier and identifiers fold [SRC-011]. [MOD-002] leaves
the *lookup* of a module file to the filesystem, because the language does not
own the filesystem — but what a found program **means** is the language's, and
this is that part: the unit registry, and the file a back end names after a
unit.

**Refused rather than left to the platform**, and the platforms are what force
it. macOS and Windows fold filenames and Linux does not, so the same two files
are one file on two of the three — which means the program cannot even be
*written* on macOS without putting the files in separate directories. Left
unrefused it meant three different things at once: the interpreter ran it, the
bytecode machine answered `Undefined variable` for the second unit's exports,
and the C back end wrote one `.c` for the two units and did not build. None of
those is a defensible reading of a program, and a language whose names fold
cannot have its *unit* names fold on two platforms out of three.

**The diagnostic names the two paths and no unit name.** Neither file's
spelling is the name of the clash, and the folded spelling is one that no file
wrote — a diagnostic quotes what the program wrote [SRC-011].

**Detected where a file is first READ**, in the module loader, so all three
processors refuse alike. Re-importing one file is not a clash with itself: a
path already loaded answers an empty module node [MOD-003] and never reaches
this.

**A QUALIFIER FOLDS AGAINST THE UNIT'S OWN NAME, which is the same half of the
rule read the other way round.** `ALPHA.Shared ()` against `unit Alpha;` is
Alpha's `Shared`, and `system.Length ('abc')` is the built-in [MOD-011]: the
registry answers a name, not a spelling. The C back end keyed its unit tables by
the spelling each unit was DECLARED with and looked them up by the spelling the
program WROTE, so a qualifier in any other case matched nothing — the arm that
reports an undefined name in a unit was skipped, every arm that emits a call
found no unit, and a correct qualified call was refused as
`A call to 'ALPHA.Shared' is not supported by the C back end yet.` A diagnostic
still quotes what the program wrote, so the unit is named in the written
spelling and the lookup is the only thing that folds — the bytecode machine
answered the declared one, which no case compared.
`conformance/0249`.

##### conformance/0249-a-unit-qualifier-folds.a24

```algol24
uses 'modules/Alpha';

// MOD-018: a unit name folds wherever the language decides anything with it,
// and a QUALIFIER is such a decision -- the unit registry answering by the name
// the program wrote.  Every spelling below names 'Alpha'.
WriteLn (Alpha.Shared ());
WriteLn (alpha.Shared ());
WriteLn (ALPHA.OnlyAlpha ());

// The built-ins are a unit too [MOD-011], and its name is no exception.
WriteLn (system.Length ('abc'));
WriteLn (SYSTEM.Copy ('abcdef', 0, 3));

// A name the unit has not got is reported against the spelling the program
// wrote [SRC-011], whichever one that was.
try WriteLn (ALPHA.Missing ()); except on E : String do WriteLn (E); end
try WriteLn (alpha.Missing);    except on E : String do WriteLn (E); end
```

```console
$ algc conformance/0249-a-unit-qualifier-folds.a24
from Alpha
from Alpha
only in Alpha
3
abc
Undefined name 'Missing' in unit 'ALPHA'.
Undefined name 'Missing' in unit 'alpha'.
```

**What is NOT refused is a case-differing *reference*.** `uses alpha;` finding
`Alpha.a24` is the lookup [MOD-002] describes, and it still succeeds or fails by
the filesystem's rules. Folding that would mean the loader enumerating a
directory and comparing each stem folded, which [RT-026]'s `Entries` now makes
possible — so this is a **decision** rather than a limit: the lookup is still
the filesystem's because no project has yet reported a `uses` that resolves on
one platform and fails on another, and changing which file a program finds is a
change to what existing programs mean.

    refusals      0200-two-units-differing-only-in-case.a24

##### refusals/0200-two-units-differing-only-in-case.a24

```algol24
uses 'conformance/modules/casea/Twin';
uses 'conformance/modules/caseb/twin';

WriteLn (FromUpper ());
WriteLn (FromLower ());
```

```console
$ algc refusals/0200-two-units-differing-only-in-case.a24
[ERROR] refusals/0200-two-units-differing-only-in-case.a24: Two units whose names differ only in case: 'conformance/modules/casea/Twin.a24' and 'conformance/modules/caseb/twin.a24'. A unit name is matched without regard to case.
[ERROR] 2 | uses 'conformance/modules/caseb/twin';
[ERROR]   |      ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Uncaught: Two units whose names differ only in case: 'conformance/modules/casea/Twin.a24' and 'conformance/modules/caseb/twin.a24'. A unit name is matched without regard to case.
exit: 70
```

**[MOD-017]**  A top-level subprogram **visible in a file** — one the file
declares, or one an import of that file exports — is resolved before a **member
of a class declared in the same file**, called by its bare name. A subprogram
that is **not** visible there does not enter the question, and the member
answers.

So the same class body means two different things depending on what its own unit
imports, and nothing else:

```
unit Boxed;                     unit Crated;
                                uses 'Sizer';        // exports Size

class Box;                      class Crate;
  ...                             ...
  function Size () ...            function Size (N) ...
  function Report ();             function Report ();
  begin                           begin
      Exit Size ();                   Exit Size (3);
  end                             end                // Sizer's, not the method's
```

**Visibility is the whole of it, and asking whether a subprogram EXISTS instead
is a defect.** A unit that imports nothing cannot be reached by a name declared
in a unit it has never heard of — and treating it as though it could made every
unit's private method names reserved across every other unit that might ever be
linked beside it, which no one can check by reading either file. One program
declaring a camera helper `Measure` replaced an imported font class's
`Font.Measure` inside that class's own three calls to itself, in a unit the
program never touched.

**The visible half is sharp and this rule does not soften it.** Where the
subprogram *is* visible it wins silently, even at the same argument count, so a
unit that grows a `uses` can change which of two bodies its own method calls
reach. That is [DCL-003] again and all three processors agree about it; a
diagnostic would have to be a warning rather than a refusal, since the program
is well formed.

    conformance  0212-a-visible-subprogram-beats-a-member.a24

##### conformance/0212-a-visible-subprogram-beats-a-member.a24

```algol24
uses 'modules/Boxed';
uses 'modules/Crated';
uses 'modules/Sizer';

// MOD-017: Boxed imports nothing, so Sizer's top-level Size is not visible
// inside it and Box's own method answers the bare call -- 20, twice its width.
//
// Resolving this by whether a subprogram of the name EXISTS anywhere made the
// method unreachable the moment any unit grew one, with the complaint emitted
// into Boxed's own output.
var B := Box (10);
WriteLn (Str (B.Report ()));

// Crated DOES import Sizer, so the bare call in its method reaches Sizer's Size
// -- 3, its argument, and not 1000, a hundred times the width.
var C := Crate (10);
WriteLn (Str (C.Report ()));

// Reached from here too, since this file imports it.
WriteLn (Str (Size (7)));
```

```console
$ algc conformance/0212-a-visible-subprogram-beats-a-member.a24
20
3
7
```

**THE INVISIBLE HALF IS A TYPE QUESTION AS WELL AS A RESOLUTION ONE, and the
checker asked it of the whole program.** Every processor *resolved* such a call
correctly — a `private` subprogram, or one in a unit reached only through
others, never took the call at run time. The static check did: a bare call
inside a method was typed against that unreachable declaration, so a class
whose method answered an Integer was refused as
`Expected Integer, found String.` for the subprogram's return type.

**A correct program refused is the shape to expect here**, rather than a wrong
answer, because the two halves disagreed: removing the type clash made the
program run and give the method's answer. That is what makes a program-wide
table in a checker worth auditing even where the back ends are right.

    conformance  0238-an-invisible-subprogram-types-nothing.a24

##### conformance/0238-an-invisible-subprogram-types-nothing.a24

```algol24
uses 'modules/Lender';
uses 'modules/Mid';

// MOD-017: Lender keeps its Copied PRIVATE, so it is exported to nobody and
// the class's own method is the only thing this bare call can reach.  The two
// differ in type, so a checker reaching the wrong one refuses the program
// instead of merely answering the wrong number.
class Box;
public:
var N : Integer := 0;
begin
    constructor Init ();            begin end
    function Copied (K : Integer) : Integer; begin Exit K + 1; end
    procedure Run ();               begin N := Copied (41); end
end

var B := Box ();
B.Run ();
WriteLn (Str (B.N));

// And the private one still answers inside its own unit, which is the whole
// of what keeping it private is for.
WriteLn (Lend ());

// MOD-009: Deep is reached only through Mid, so its public DeepName is
// exported to nobody here either -- the same question one import further out.
class Teller;
public:
var Count : Integer := 0;
begin
    constructor Init ();                  begin end
    function DeepName () : Integer;       begin Exit 7; end
    procedure Tell ();                    begin Count := DeepName (); end
end

var T := Teller ();
T.Tell ();
WriteLn (Str (T.Count));

// Mid reaches Deep perfectly well, which is what it imported it for.
WriteLn (MidReachesDeep ());
```

```console
$ algc conformance/0238-an-invisible-subprogram-types-nothing.a24
42
abab
7
from Deep
```

**AND A CLASS OF THE NAME IS WHAT THE NAME MEANS**, which the checker got wrong
where a class and an unreachable subprogram share one. It kept one type per
name for the whole program, so a unit constructing its own `World` was typed
by a `private` function `World` in a unit it had never imported, and refused
as `Expected World, found Integer.` Every processor ran it correctly once the
declared type was removed. `prism`'s P-63.

    conformance  0274-a-private-function-does-not-hide-a-class.a24

##### conformance/0274-a-private-function-does-not-hide-a-class.a24

```algol24
uses 'modules/Globe';
uses 'modules/GlobeMaker';
uses 'modules/GlobeHelper';

// MOD-007, MOD-009: GlobeHelper keeps a function named World private, and
// GlobeMaker never imports GlobeHelper at all -- so the World that GlobeMaker
// constructs is Globe's class and nothing else.  The checker kept one type per
// name for the whole program, the function replaced the class there, and a
// correct program was refused as `Expected World, found Integer.`  prism's P-63.
WriteLn (MadeN ());

// And the private function still answers inside its own unit.
WriteLn (Thrice (14));

// Here, where Globe is imported and GlobeHelper's World is not visible, the
// name is the class.
var W : World := World ();
WriteLn (W.N);
```

```console
$ algc conformance/0274-a-private-function-does-not-hide-a-class.a24
42
42
42
```

**A NESTED SUBPROGRAM IS NOT A TOP-LEVEL ONE and does not enter the question
at all.** It is a local of the body that declares it [FUN-012], so nothing
outside that body can name it — which makes it invisible to every file,
including its own. A processor that gathers declarations before emitting has to
claim the top-level ones only: claiming a nested name as well made a class's
own method lose its bare call to a subprogram that exists nowhere a caller can
reach, and the call became a diagnostic for a program that is correct.

**A test block's nested declarations are the same thing**, since a test block
is a block [TST-001] — and so are an ordinary subprogram's, which is the half
the report of this did not cover.

    conformance  0241-a-nested-subprogram-is-not-visible.a24

##### conformance/0241-a-nested-subprogram-is-not-visible.a24

```algol24
uses 'modules/Acting';

// MOD-017: Acting's Box calls its own Changed by the bare name, and both a
// test block and an ordinary procedure in that unit declare a nested
// procedure of that name.  Neither is a top-level declaration, so neither
// enters the call and the method answers -- twice, so that a method which ran
// once by luck would still be wrong here.
var B := Box ();
B.Act ();
B.Act ();

WriteLn (Str (B.N));
```

```console
$ algc conformance/0241-a-nested-subprogram-is-not-visible.a24
2
```

### 15.3 Visibility

**[MOD-009]**  `uses` is **not transitive**. If `A` imports `B` and `B`
imports `C`, then `A` does not see `C`'s names — `B` may use them, and `A` may
not. The diagnostic names the unit that would export it:

```
Undefined variable 'DeepName'. Unit 'Deep' exports it; this file has no 'uses' for it.
```

##### conformance/0085-uses-is-not-transitive.a24

```algol24
uses 'modules/Mid';

WriteLn (MidName ());
WriteLn (MidReachesDeep ());

// The diagnostic names the unit that would export it.
WriteLn (DeepName ());
```

```console
$ algc conformance/0085-uses-is-not-transitive.a24
from Mid
from Deep
Uncaught: Undefined variable 'DeepName'. Unit 'Deep' exports it; this file has no 'uses' for it.
exit: 70
```

**IT HOLDS FOR EVERY KIND OF DECLARATION ALIKE, which is [MOD-016]'s sentence
read the other way round.** A file's own declaration beats an import whatever
the two kinds are; a declaration in a unit the file never imported does not
enter the question at all, whatever ITS kind. So one unit may declare a class
under the name another declares a procedure under, and each unit's bare call
means its own — neither can see the other.

**Asking whether a declaration EXISTS rather than whether it is VISIBLE is a
defect, and a class was the kind that went unasked.** A class anywhere in the
program took a bare call that meant an imported procedure, and the diagnostic
was not about the call: the construction was emitted with a class handle
mangled for the unit the *procedure* came from, so the name belonged to nothing
and the generated C did not compile. [MOD-017] records the same correction for
a subprogram against a member.

**And the arity warning [ERR-010] measured the wrong declaration for it.** A
construction's candidates are the class's constructors, so comparing one
against a subprogram of that name in a unit the file cannot see warned about a
program that is correct. A name the program declares as a type is left alone
there: giving up a warning costs nothing, and a false one costs the reader's
trust in the rest.

⚠️ **THE DIAGNOSTIC IS WHAT A FILE GETS, AND NOT A REFUSAL — the C back end
called this construct unsupported.** The arm that emits the sentence above
asked whether a *subprogram* of the name was declared and visible, so a class
reached only through another unit fell past every arm to
`A call to 'Sapling' is not supported by the C back end yet.` — which describes
a gap in the back end about something the back end implements perfectly well,
and sends a reader to the wrong project. A name declared somewhere and visible
nowhere here is this rule's own sentence, whatever kind declared it; the
emitted program carries the stub and the `[WARN]` the fifth warning gives it,
so the failure arrives when the line runs, as it does in the other two
processors [DCL-007]. `conformance/0248`.

##### conformance/0248-an-unimported-class-is-named-not-refused.a24

```algol24
uses 'modules/Mid';

// MOD-009: 'uses' is not transitive, so a name Deep declares is not a name
// here -- Mid imported it and this file imported Mid.  What the file gets is
// the diagnostic naming the unit that exports it, from every processor: the C
// back end answered `A call to 'Sapling' is not supported by the C back end
// yet.`, calling an ordinary construction a gap in itself.
WriteLn (MidName ());

var Grown := Sapling (2);
WriteLn (Grown.N);
```

```console
$ algc conformance/0248-an-unimported-class-is-named-not-refused.a24
from Mid
Uncaught: Undefined variable 'Sapling'. Unit 'Deep' exports it; this file has no 'uses' for it.
exit: 70
```

    conformance  0236-a-class-is-visible-or-it-is-not.a24

##### conformance/0236-a-class-is-visible-or-it-is-not.a24

```algol24
uses 'modules/Gauge';
uses 'modules/Plotter';
uses 'modules/Sizer';

// MOD-009: Gauge declares a class Size and imports nothing, so Sizer's
// top-level Size is invisible there and its own construction is what the bare
// call means -- 6, the three arguments.
WriteLn (Str (Spanned ()));

// Plotter imports Sizer and declares no class at all, so the same bare name
// there is Sizer's subprogram -- 5, its argument.  Gauge's class is in a unit
// Plotter has never heard of and must not reach this call.
WriteLn (Str (Plotted ()));

// Qualified, where the unit named is the whole of the question [MOD-010]: a
// class of the name in another unit decided this one too, and the emitted
// construction named a symbol nothing declares.
WriteLn (Str (Sizer.Size (7)));
WriteLn (Str (Gauge.Size (1, 2, 3).Span));
```

```console
$ algc conformance/0236-a-class-is-visible-or-it-is-not.a24
6
5
7
6
```

**A SINGLETON AND A NAME READ AS A VALUE ARE THE SAME QUESTION**, and each was
asked program-wide too. A singleton's handle is the same kind of symbol a
class's is, and both are reached by a call and by a bare read — four sites in
all, where only the first was reported. A separate case because the shapes
mask each other: a class of the name is decided before a singleton of it, so
one program cannot show both.

    conformance  0237-a-singleton-is-visible-or-it-is-not.a24

##### conformance/0237-a-singleton-is-visible-or-it-is-not.a24

```algol24
uses 'modules/Plotter';
uses 'modules/Sizer';

// This file declares a singleton under the name Sizer exports a subprogram
// under, which its own declaration wins [MOD-016].  Plotter imports Sizer and
// not this file, so its bare call is the subprogram -- 5, its argument.
//
// MOD-009: a singleton in a file Plotter cannot see decided that call, and the
// emitted 'alg_singleton' named a handle Sizer does not declare.
object Size;
public:
var Span : Integer := 11;
begin
    function Named () : String; begin Exit 'the singleton'; end
end

WriteLn (Str (Plotted ()));

// And here the singleton is what the name means.
WriteLn (Size.Named ());

// A qualified name read as a VALUE [FUN-011] resolves by the unit named, as a
// qualified call does [MOD-010]: this is Sizer's subprogram and not the
// singleton of that name declared above.
var F := Sizer.Size;
WriteLn (Str (F (7)));
```

```console
$ algc conformance/0237-a-singleton-is-visible-or-it-is-not.a24
5
the singleton
7
```

**[MOD-015]**  An extension [FUN-015] is found only among those **visible in
the file being compiled** — declared in it, or exported by a module that file
imports. Visibility is the non-transitive rule names already follow [MOD-009]:
a unit that imports `strings` for its own use does not give *its* importers
`S.Trim ()`.

So `S.Trim ()` compiles in a file whose own `uses` clause reaches the unit
declaring it, and nowhere else. That is what makes the permission local rather
than global: what a value responds to is decided by the importing file's own
list, printed at the top of that file, and no module can reach into another's.

A `private` extension [MOD-006] is visible in its own file alone, since a
private name is not exported at all [MOD-007].

##### conformance/0191-extension-visibility.a24

```algol24
// MOD-015: the extensions visible here are the ones this file's own imports
// export.
uses 'modules/Strings';
uses 'modules/UsesStrings';

var Word : String := 'algol';

WriteLn (Word.Upper ());
WriteLn (Upper (Word));
WriteLn (Word.Repeated (3));

// Strings reaches its own PRIVATE extension by method syntax, which is
// visible in that file and in no other.
WriteLn (Shouted (Word));

// UsesStrings reaches Strings on its own behalf, in its own file.  What it
// does NOT do is pass that reach on -- see refusals/0192.
WriteLn (Shoutier (Word));
```

```console
$ algc conformance/0191-extension-visibility.a24
ALGOL
ALGOL
algolalgolalgol
ALGOL!
ALGOL!!
```

##### refusals/0192-extension-visibility-is-not-transitive.a24

```algol24
// MOD-015: UsesStrings imports Strings and can reach 'Upper' by method syntax.
// This file imports UsesStrings and not Strings, so it cannot -- exactly as it
// cannot see the bare name either [MOD-009].
//
// The path is spelled from the working directory because a module is looked
// for beside the IMPORTING file first [MOD-002], and this one lives in
// refusals/ rather than beside the fixtures.
//
// That UsesStrings itself reaches 'Upper' is shown in
// conformance/0191-extension-visibility.a24; what it cannot do is hand that
// reach to its own importer.
uses 'conformance/modules/UsesStrings';

var Word : String := 'algol';

WriteLn (Word.Upper ());
```

```console
$ algc refusals/0192-extension-visibility-is-not-transitive.a24
Uncaught: Undefined property 'Upper'.
exit: 70
```

**[MOD-010]**  An exported name may be qualified by its unit — `Mid.MidName()` —
and the qualifier is resolved statically as a unit rather than evaluated as a
value.

    conformance  0082-module-import.a24

**[MOD-011]**  `System` is the unit of the built-in functions. No file imports
it and every file may qualify against it: `System.Copy('abcdef', 0, 3)`.

**A VARIADIC built-in takes any number of arguments through the qualifier
too**, because the qualified spelling reaches the same built-in and nothing
about the qualifier is a count. `Write`, `WriteLn` and `ErrorLn` each take any
number [RT-001], including **none**, and `System.WriteLn ('a', 'b')` is
`System.WriteLn` with two arguments and not a different subprogram.

⚠️ **THE C BACK END REFUSED THAT PAST ONE ARGUMENT UNTIL v0.3.2**, which put
exactly what this rule exists to guarantee out of reach — and it landed on one
kind of program in particular. A unit that declares its own `Write` and
`WriteLn` makes the qualified spelling the only console route a program using
it has, so such a program could report a single value and no more. The same
omission refused `Write ()` and `ErrorLn ()` with **no** arguments in either
spelling, the table carrying a no-argument form for `WriteLn` alone.

##### conformance/0086-system-unit.a24

```algol24
WriteLn (System.Copy ('abcdef', 0, 3));
WriteLn (System.Length ('abc'));

// THE QUALIFIER NAMES WHAT IS STILL BUILT IN, AND ONLY THAT.  Max was removed
// [RT-010] and Mod became an operator [RT-011], so System.Max and System.Mod do
// not resolve.  Copy and Length remain, which is why the qualifier is shown
// with those two.

// The bare spellings are the same functions.
WriteLn (System.Copy ('abcdef', 0, 3) = Copy ('abcdef', 0, 3));

// A VARIADIC built-in through the qualifier, at every count: none, one, and
// more than one.  Nothing about a qualifier is a count [RT-001].
System.WriteLn ();
System.WriteLn ('one');
System.WriteLn ('two', '-', 2);
System.Write ('a');
System.Write ('b', 'c');
System.WriteLn ();

// And the bare spelling with no arguments at all, for the two that had no
// no-argument form.
Write ();
WriteLn ('after an empty Write');
```

```console
$ algc conformance/0086-system-unit.a24
abc
3
true

one
two-2
abc
after an empty Write
```

### 15.4 Cycles

**[MOD-012]**  A cycle **between modules** works. `A` uses `B` and `B` uses
`A`, and both are loaded, both bodies run, and the functions of each are
callable — because a module is loaded once by resolved path [MOD-003], so the
second import finds the entry already made rather than descending again.

Cycles of three and more behave the same way.

##### conformance/0087-cycles-between-modules-work.a24

```algol24
uses 'modules/CycA';

WriteLn (AName ());
WriteLn (CycA.AName ());
```

```console
$ algc conformance/0087-cycles-between-modules-work.a24
from CycA
from CycA
```

**[MOD-014]**  A cycle **through the root file** — a module importing the file
that is being run — works as [MOD-012] does. The root is a module in its own
right: a `uses` naming it resolves to the file already loaded, and to the
environment already running.

The root's environment is registered **before its own body runs**, which is
exactly the position an ordinary module is in when a cycle reaches it. An
import-only node carries no statements, so the importer needs the environment to
exist by the time it links to it; a name is looked up when it is *used*, by which
time everything has loaded.

The root's own environment is the **globals**, not a copy, so the importer
sees the same bindings. It exports every name it declares.

The root used to be the one file never entered in the loader's map, so a
module importing it back parsed it a **second** time and the two copies did not
share their names — the root's body printed and then its own imported name was
undefined. Compiled, the duplicate refused with `Two modules named 'X' is not
supported by the C back end yet.`, which was the only known case of a valid
program having no compiled form.

##### conformance/0125-a-cycle-through-the-root.a24

```algol24
uses 'modules/BackRef';

WriteLn ('root body ran');

WriteLn (ModName ());
```

```console
$ algc conformance/0125-a-cycle-through-the-root.a24
root body ran
from the module
```

---

## 16. Built-in functions

### 16.1 The set

**[RT-001]**  Forty-five names are built in. Forty-two are always
available:

```
Length  Copy  Pos   Str        Ord   Char  Val
ToUpper ToLower
Succ    Pred  Foreign
clock   Collect
Coroutine     Yield  Handoff
Fields  TypeOf     Member     Invoke     New   SetMember
List    Set   Stack Array      Map   Buffer
TextFile      FileExists
MkDir   RmDir ChDir GetDir     Entries
ParamCount    ParamStr
Write   WriteLn    ErrorLn    Halt
```

The list is checked against the names the interpreter registers by
`spec/spec.sh`; Annex B is the index.

A built-in is called like any other subprogram, so a call to one checks its
argument count [EXP-011] and reports it the same way — the name existing is what
separates that failure from a reference to something undeclared.

**A built-in's name is not reserved**, and a program may declare a subprogram
with one. It does not overload the built-in on signature the way two
declarations overload each other [FUN-013]: a built-in has no declared parameter
types to select on, so the declaration takes the argument counts it declares and
the built-in keeps the rest [RT-027].

**`Write` and `WriteLn` take any number of values**, rendered as `Str`
renders them [RT-019] and run together with nothing between them — so
`WriteLn ('ABC', 123)` writes `ABC123`, and `WriteLn (1, 2)` writes `12` rather
than `3`. `WriteLn ()` is the newline on its own, which is the same rule and not
a second form: rendering no values gives the empty string.

    conformance  0145-a-builtin-with-the-wrong-arity.a24
    conformance  0225-foreign-takes-the-lists-a-program-built.a24

##### conformance/0225-foreign-takes-the-lists-a-program-built.a24

```algol24
// Foreign is a built-in, so a program may call it directly and hand it Lists
// it built itself.  Those reach the foreign call as the Lists they are: one
// argument here, under every processor, in every run.
var Types := ['String'];
var Args  := ['abc'];

try
    WriteLn (Foreign ('strlen', '', Types, 'Integer', Args));
except
    on e : String do WriteLn (e);
end

// An external declaration reaches the same call by another road, and the two
// must answer alike -- here, as a build without foreign calls must [INI-008].
function TextLength (S : String) : Integer; external 'strlen';

try
    WriteLn (TextLength ('abc'));
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0225-foreign-takes-the-lists-a-program-built.a24
Foreign calls are not available in this build: 'strlen' cannot be reached.
Foreign calls are not available in this build: 'strlen' cannot be reached.
```

##### conformance/0159-write-takes-any-number-of-values.a24

```algol24
WriteLn ();
WriteLn ('ABC');
WriteLn ('ABC', 123);

// Every kind of value renders as Str renders it, so the one-value form and the
// many cannot disagree.
WriteLn ('a', 'b', 'c', 1, 2.5, True, Nil);

// Text concatenation and not addition: this writes '12', not '3'.
WriteLn (1, 2);

Write ('no');
Write ('newline', ' here');
WriteLn ();
```

```console
$ algc conformance/0159-write-takes-any-number-of-values.a24

ABC
ABC123
abc12.5truenil
12
nonewline here
```

##### conformance/0088-builtins.a24

```algol24
WriteLn (Length ('abc'));
WriteLn (Copy ('abcdef', 0, 3));
WriteLn (Pos ('abcdef', 'cd'));
WriteLn (Str (42));
WriteLn (Ord ('A'));
WriteLn (Char (65));
WriteLn (Val ('1.5'));
WriteLn (clock () is Double);

WriteLn (List () is List);
WriteLn (Set () is Set);
WriteLn (Stack () is Stack);
WriteLn (Array (1) is Array);
WriteLn (Map () is Map);
WriteLn (Buffer () is Buffer);
WriteLn (TextFile () is TextFile);
WriteLn (FileExists ('no-such-file-anywhere') = False);
WriteLn (ParamCount ());
WriteLn (Length (ParamStr (0)) > 0);
Write ('written');
WriteLn ('');

// Halt is shown under [RT-018] rather than here: calling it would end this
// program before the rest of the list was reached, and there is no way to ask
// whether it answers without calling it.
```

```console
$ algc conformance/0088-builtins.a24
3
abc
2
42
65
A
1.5
true
true
true
true
true
true
true
true
true
0
true
written
```

**[RT-002]**  The remaining three — `AssertTrue`, `AssertEqual` and `Fail` — are
registered **only while `--test` is running** [see 19]. Calling one outside a
test run is `Undefined variable 'AssertTrue'.`

##### refusals/0030-assert-outside-a-test-run.a24

```algol24
AssertTrue (True);
```

```console
$ algc refusals/0030-assert-outside-a-test-run.a24
Uncaught: Undefined variable 'AssertTrue'.
exit: 70
```

### 16.2 Text

**[RT-003]**  `Length(V)` measures **text**, in characters [SRC-004]. It takes
a String or a Char. Given a collection it is refused — `Length expects text; use
.Length for a collection.` — because a collection's count is a property
[COL-003] and the two are different questions.

It used to stringify whatever it was given, so `Length([10, 20, 30])` was
**12** — the length of the rendering — where `L.Length` is 3. The failure mode
was the bad one: a *plausible number* rather than an error, and the two are
never equal, since a List of *n* one-digit numbers renders as `3n` characters.

A program that means the rendering writes `Length(Str(L))`, which is what it
was getting by accident.

##### conformance/0115-length-refuses-a-collection.a24

```algol24
WriteLn (Length ('abc'));
WriteLn (Length ('a'));
WriteLn ([10, 20, 30].Length);

WriteLn (Length ([10, 20, 30]));
```

```console
$ algc conformance/0115-length-refuses-a-collection.a24
3
1
3
Uncaught: Length expects text; use .Length for a collection.
exit: 70
```

**[RT-017]**  A `String` answers `Length` as a **property**, its count of
characters: `'abc'.Length` is 3. This is the same count `Length('abc')` gives,
and the same spelling every collection uses [COL-003]. It is the **only** member
a `String` has — there are no string methods, and `IsEmpty` is a collection's
[COL-003], not text's. A `Char` has no members at all, because a one-character
literal is a `Char` and not a short `String` [TYP-003].

##### conformance/0114-string-length-property.a24

```algol24
var S := 'abc';

WriteLn (S.Length);
WriteLn (Length (S));
WriteLn (S.Length = Length (S));
WriteLn (''.Length);

// A String was already iterable and subscriptable; not answering for its own
// length was the odd one out.
WriteLn (S[0]);
for var C in S do Write (C);
WriteLn ('');

// A collection answers the same way.
WriteLn ([1, 2, 3].Length);
```

```console
$ algc conformance/0114-string-length-property.a24
3
3
true
0
a
abc
3
```

##### conformance/0180-a-strings-only-member.a24

```algol24
// Length is the ONE member a String has. It is a property, and there is no
// second one: a String is not an object with an interface, and asking it for
// one says so.

var S := 'hello';

WriteLn (S.Length);

try WriteLn (S.IsEmpty);    except on E : String do WriteLn (E); end
try WriteLn (S.ToUpper ()); except on E : String do WriteLn (E); end

// A one-character literal is a Char, and a Char is not a short String: it has
// no properties at all, so it answers the other message.
try WriteLn ('x'.Length);   except on E : String do WriteLn (E); end

// A number answers ToString the same way, and nothing else.
WriteLn ((5).ToString ());
try WriteLn ((5).Length);   except on E : String do WriteLn (E); end

// Only a collection answers both [COL-003].
WriteLn ([1, 2].Length, ' ', [1, 2].IsEmpty);
try WriteLn (Nil.IsEmpty);  except on E : String do WriteLn (E); end
```

```console
$ algc conformance/0180-a-strings-only-member.a24
5
Undefined property 'IsEmpty'.
Undefined property 'ToUpper'.
Only instances have properties.
5
Undefined property 'Length'.
2 false
Only instances have properties.
```

**[RT-004]**  `Copy(Text, Begin, Length)` takes a substring, counting from zero.
The length is clamped to what remains, so `Copy('abcdef', 3, 99)` is `def`. A
start outside the text is `Copy failed: Start -2 out of range 0..6.`

##### conformance/0089-text-builtins.a24

```algol24
// RT-004: Copy counts from zero, and the length is CLAMPED to what remains.

WriteLn (Copy ('abcdef', 0, 3));
WriteLn (Copy ('abcdef', 3, 3));
WriteLn (Copy ('abcdef', 3, 99));
WriteLn (Copy ('abcdef', 6, 1));

// RT-005: Pos is zero-based, and -1 when absent.
WriteLn (Pos ('abcdef', 'a'));
WriteLn (Pos ('abcdef', 'cd'));
WriteLn (Pos ('abcdef', 'z'));

// RT-007: Ord answers a code point as an Integer.
WriteLn (Ord ('A'));
WriteLn (Ord ('A') is Integer);
WriteLn (Ord (' '));
```

```console
$ algc conformance/0089-text-builtins.a24
abc
def
def

0
2
-1
65
true
32
```

**[RT-005]**  `Pos(Text, Part)` answers the zero-based index of `Part` within
`Text`, or **-1** when it is absent.

    conformance  0089-text-builtins.a24
    conformance  0273-an-index-lands-anywhere.a24

**`Pos(Text, Part, Start)` searches from `Start` instead of from the
beginning**, and answers an index into **the whole text** rather than an offset
from `Start`. That is what lets the answer be handed straight back as the next
search's start, which is the scanning loop the third argument exists for:

```algol24
var At := Pos (S, ',');
while At >= 0 do
begin
    ...
    At := Pos (S, ',', At + 1);
end
```

`Start` counts **characters**, as every index in the language does, and is
**checked rather than clamped** — outside `0 … Length(Text)` it is
`Pos failed: Start 7 out of range 0..6.`, the message `Copy` gives for the same
mistake [RT-004]. Clamping would answer -1, which is the one answer that must
keep meaning *absent*; a start the caller computed wrongly would then be
indistinguishable from a part that is not there.

**This is not an overload in the sense [FUN-013] means.** One built-in answers
to the name and accepts two arguments or three, the way `Set` and `Buffer`
accept none or one [RT-001] — so no call to `Pos` selects among signatures at
run time, and none raises the `[WARN]` an overloaded name would [ERR-010].

**Both `Pos` and `Copy` render what they are given**, as `Length` does
[RT-003]: `Pos(42, '2')` is 1 and `Copy(42, 0, 1)` is `4`. Text is what any
value has, and a built-in that measures text takes any value.

##### conformance/0182-pos-from-a-start.a24

```algol24
var S := 'a,b,,c';

// The answer is an index into the WHOLE text, not an offset from Start, so it
// can be handed straight back as the next search's start.
WriteLn (Pos (S, ','));
WriteLn (Pos (S, ',', 0));
WriteLn (Pos (S, ',', 2));
WriteLn (Pos (S, ',', 4));

// Which is what makes the scanning loop the obvious one to write.
var At := Pos (S, ',');
while At >= 0 do
begin
    Write (At, ' ');
    At := Pos (S, ',', At + 1);
end
WriteLn ('');

// Absent from Start onwards is absent, on the same terms as the two-argument
// form [RT-005].
WriteLn (Pos (S, ',', 6));
WriteLn (Pos (S, 'z', 0));

// Start counts CHARACTERS, not bytes, as every index in the language does.
WriteLn (Pos ('café au lait', 'a', 4));

// A start outside the text is refused rather than answered -1, the way Copy
// refuses one [RT-004] -- it is a mistake in the caller's arithmetic, and -1
// would hide it among the ordinary absent answers.
try WriteLn (Pos (S, ',', 7));  except on E : String do WriteLn (E); end
try WriteLn (Pos (S, ',', -1)); except on E : String do WriteLn (E); end

// Two or three, and nothing else.
try WriteLn (Pos (S));          except on E : String do WriteLn (E); end
try WriteLn (Pos (S, ',', 0, 0)); except on E : String do WriteLn (E); end

// Pos renders what it is given, as Length does [RT-003] and as Copy does
// beside it: text is what any value has.
WriteLn (Pos (42, '2'));
WriteLn (Copy (42, 0, 1));
```

```console
$ algc conformance/0182-pos-from-a-start.a24
1
1
3
4
1 3 4 
-1
-1
5
Pos failed: Start 7 out of range 0..6.
Pos failed: Start -1 out of range 0..6.
Expected 2 or 3 arguments but got 1.
Expected 2 or 3 arguments but got 4.
1
4
```

##### conformance/0273-an-index-lands-anywhere.a24

```algol24
// RT-004, RT-005: an index counts characters wherever it lands and in whatever
// order it is asked -- forward, backward, from the end -- in text whose
// characters take one byte, two and four.

var S := 'aé🙂b,aé🙂b,aé🙂b,aé🙂b,';

WriteLn (Length (S));

// Backward, each Copy starting behind the last.
for var I := 15; I >= 0; I := I - 5 do Write (Copy (S, I, 4), ' ');
WriteLn ('');

// Near the end, then near the start, then the end again.
WriteLn (Copy (S, 18, 2), ' ', Copy (S, 1, 2), ' ', S[18], ' ', S[2]);

// The line reader's loop: Pos from a start, and a Copy of each piece.
var From := 0;
var At := Pos (S, ',', From);

while At >= 0 do
begin
    Write (Copy (S, From, At - From), '|');
    From := At + 1;
    At := Pos (S, ',', From);
end
WriteLn ('');

WriteLn (Pos (S, '🙂', 3), ' ', Pos (S, 'é', 19), ' ', Pos (S, 'b,', 8));
```

```console
$ algc conformance/0273-an-index-lands-anywhere.a24
20
aé🙂b aé🙂b aé🙂b aé🙂b 
b, é🙂 b 🙂
aé🙂b|aé🙂b|aé🙂b|aé🙂b|
7 -1 8
```

**[RT-025]**  `ToUpper(T)` and `ToLower(T)` fold the case of text. They answer
**whichever of `Char` and `String` they were given** — case is not a reason to
widen, and `Str` is how widening is asked for [TYP-003] — and they take nothing
else, so `ToUpper(42)` is `ToUpper expects text.` rather than `42`.

**The fold is ASCII, `A`–`Z` against `a`–`z`, and stops there.** `ToUpper('café')`
is `CAFé`. This is the same reach every other case comparison in the language
has: identifiers fold case-insensitively [SRC-011] over the same range, and
Annex G.3 lowercases an identifier over the same range before escaping it. A
built-in that folded further would be the one thing in the language that
disagreed with the rest of it about what case means.

Text outside the range is **unchanged, not damaged**. Folding runs over bytes,
and every byte of a multi-byte character is `80` or above, which no fold
reaches — so a character the fold does not know is copied through whole.

##### conformance/0181-folding-case.a24

```algol24
WriteLn (ToUpper ('hello'));
WriteLn (ToLower ('WORLD'));
WriteLn (ToUpper ('Mixed Case 42!'));

// The fold is ASCII and stops there. Every byte of a multi-byte character is
// outside the range that folds, so the character survives rather than being
// mangled a byte at a time -- it simply does not change.
WriteLn (ToUpper ('café'));
WriteLn (Length (ToUpper ('café')));

// A Char folds to a Char, because case is not a reason to widen [TYP-003].
// `is Char` is what says so; the equalities say only that the text matches,
// since a Char equals a one-character String [VAL-010].
WriteLn (ToUpper ('a') is Char);
WriteLn (ToUpper ('a') = 'A');
WriteLn (ToUpper ('a') = Str ('A'));

// A String of one character stays a String, on the same rule.
WriteLn (ToUpper (Str ('a')) is String);

// Neither takes anything but text -- unlike Length, which measures whatever
// Str renders [RT-003].
try WriteLn (ToUpper (42));   except on E : String do WriteLn (E); end
try WriteLn (ToLower ([1]));  except on E : String do WriteLn (E); end

// The empty string folds to itself.
WriteLn ('[' + ToUpper ('') + ']');
```

```console
$ algc conformance/0181-folding-case.a24
HELLO
world
MIXED CASE 42!
CAFé
4
true
true
true
true
ToUpper expects text.
ToLower expects text.
[]
```

**[RT-006]**  `Str(V)` renders any value: an Integer bare, a Double always with
a point (`1.0`), a Boolean lowercase (`true`), `nil` as `nil`, a List as
`[10, 20, 30]`, a Map as `[1:2]`, an instance by its `ToString` [CLS-009], and
the two resources as `Buffer(4)` [RT-023] and `TextFile('name')` [RT-024].

**A precision is a different form of the same built-in** [RT-028]:
`Str (X, Decimals)` renders a Double with exactly that many places. One
argument stays what it is — the shortest form that round-trips.

**Any value means any value, and a `TextFile` was the one that was not.**
It had no case at all and answered `A value of object kind 14 has no text
form.` — a message naming an internal tag, to a program that has no way to know
what a kind 14 is. The Buffer beside it had always rendered, which is what made
it a defect in the implementation rather than a limit worth writing down.

##### conformance/0090-str.a24

```algol24
WriteLn (Str (42));
WriteLn (Str (1.0));
WriteLn (Str (1.5));
WriteLn (Str (True));
WriteLn (Str (False));
WriteLn (Str (nil));
WriteLn (Str ('text'));
WriteLn (Str ('c'));
WriteLn (Str ([10, 20, 30]));
WriteLn (Str ([1 : 2]));
WriteLn (Str ([]));

class Plain; begin constructor Init (); begin end end
WriteLn (Str (Plain ()));

class Pretty;
begin
    constructor Init (); begin end
    function ToString (); begin Exit 'rendered by ToString'; end
end
WriteLn (Str (Pretty ()));

type Colour = (RED, GREEN);
WriteLn (Str (RED));
```

```console
$ algc conformance/0090-str.a24
42
1.0
1.5
true
false
nil
text
c
[10, 20, 30]
[1:2]
[]
Plain instance
rendered by ToString
RED
```

##### conformance/0177-a-buffers-lifetime.a24

```algol24
procedure Show (What : String, Value : Any);
begin
    WriteLn (What + ' = ' + Str (Value));
end

// Construction.  Buffer(N) is N zero bytes, which is not empty.
var E := Buffer ();
Show ('Buffer () Length', E.Length);
Show ('Buffer () IsEmpty', E.IsEmpty);

var N := Buffer (4);
Show ('Buffer (4) Length', N.Length);
Show ('Buffer (4) IsEmpty', N.IsEmpty);
Show ('Buffer (4) first and last', Str (N[0]) + ', ' + Str (N[3]));

try var Bad := Buffer (-1); except on X : String do WriteLn ('  Buffer (-1): ' + X); end

// Resize truncates, or extends with zero bytes.
var R := Buffer ();
R.Append ('AB');
R.Resize (4);
Show ('grown to 4', Str (R[0]) + ', ' + Str (R[1]) + ', ' + Str (R[2]) + ', ' + Str (R[3]));
R.Resize (1);
Show ('cut to 1', R.Text);
try R.Resize (-1); except on X : String do WriteLn ('  Resize (-1): ' + X); end

// Str is the size, never the contents and never the capacity.
var S := Buffer ();
S.Append ('a longer run of bytes');
Show ('Str of a Buffer', S);

// Free, and what a freed Buffer answers.
S.Free ();
Show ('Str once freed', S);

try WriteLn (S.Length);     except on X : String do WriteLn ('  Length: ' + X); end
try WriteLn (S.Text);       except on X : String do WriteLn ('  Text: ' + X); end
try S.Append ('x');         except on X : String do WriteLn ('  Append: ' + X); end
try S.Resize (2);           except on X : String do WriteLn ('  Resize: ' + X); end
try WriteLn (S[0]);         except on X : String do WriteLn ('  subscript: ' + X); end

// Free is the exception: a second one is a no-op, so a handler may release on
// the way out without knowing how far the program got.
S.Free ();
WriteLn ('a second Free is a no-op');
```

```console
$ algc conformance/0177-a-buffers-lifetime.a24
Buffer () Length = 0
Buffer () IsEmpty = true
Buffer (4) Length = 4
Buffer (4) IsEmpty = false
Buffer (4) first and last = 0, 0
  Buffer (-1): A Buffer's size cannot be negative.
grown to 4 = 65, 66, 0, 0
cut to 1 = A
  Resize (-1): A Buffer's size cannot be negative.
Str of a Buffer = Buffer(21)
Str once freed = Buffer(freed)
  Length: That Buffer has been freed.
  Text: That Buffer has been freed.
  Append: That Buffer has been freed.
  Resize: That Buffer has been freed.
  subscript: That Buffer has been freed.
a second Free is a no-op
```

##### conformance/0178-a-text-files-state.a24

```algol24
// Nothing works before an Assign, except Close.
var F := TextFile ();

try F.Reset ();          except on X : String do WriteLn (X); end
try F.Rewrite ();        except on X : String do WriteLn (X); end
try F.Append ();         except on X : String do WriteLn (X); end
try F.Erase ();          except on X : String do WriteLn (X); end
try F.Rename ('t-b.txt'); except on X : String do WriteLn (X); end

// ... and nothing reads or writes before an open.
try WriteLn (F.Eof);     except on X : String do WriteLn (X); end
try WriteLn (F.ReadLn ()); except on X : String do WriteLn (X); end
try F.Write ('x');       except on X : String do WriteLn (X); end
try F.WriteLn ('x');     except on X : String do WriteLn (X); end
try F.Flush ();          except on X : String do WriteLn (X); end

F.Close ();
WriteLn ('Close before an open is not an error');

// A name must be a String.
try F.Assign (1); except on X : String do WriteLn (X); end

// Rewrite opens for writing.  A direction is exclusive: reading members fail.
F.Assign ('t-state.txt');
WriteLn ('assigned: ' + Str (F));

F.Rewrite ();
F.WriteLn ('one');
F.Write ('two');
F.Flush ();

WriteLn ('Eof while writing = ' + Str (F.Eof));
try WriteLn (F.ReadLn ()); except on X : String do WriteLn (X); end

// The refusals run the other way too: everything that opens, names, deletes or
// renames the file wants it closed first.
try F.Assign ('t-other.txt'); except on X : String do WriteLn (X); end
try F.Reset ();               except on X : String do WriteLn (X); end
try F.Rewrite ();             except on X : String do WriteLn (X); end
try F.Append ();              except on X : String do WriteLn (X); end
try F.Erase ();               except on X : String do WriteLn (X); end
try F.Rename ('t-other.txt'); except on X : String do WriteLn (X); end

F.Close ();

// Reset opens for reading, and now the writing members are the ones that fail.
F.Reset ();
try F.Write ('x'); except on X : String do WriteLn (X); end

WriteLn ('read: ' + F.ReadLn ());
WriteLn ('read: ' + F.ReadLn ());
WriteLn ('Eof after the last line = ' + Str (F.Eof));
try WriteLn (F.ReadLn ()); except on X : String do WriteLn (X); end
F.Close ();

// Rename moves the file and renames the handle with it.
F.Rename ('t-renamed.txt');
WriteLn ('t-state.txt exists = '   + Str (FileExists ('t-state.txt')));
WriteLn ('t-renamed.txt exists = ' + Str (FileExists ('t-renamed.txt')));
WriteLn ('the handle now = ' + Str (F));

F.Erase ();
WriteLn ('after Erase = ' + Str (FileExists ('t-renamed.txt')));
```

```console
$ algc conformance/0178-a-text-files-state.a24
Reset failed: no file has been assigned.
Rewrite failed: no file has been assigned.
Append failed: no file has been assigned.
Erase failed: no file has been assigned.
Rename failed: no file has been assigned.
Eof failed: the file is not open for reading.
ReadLn failed: the file is not open for reading.
Write failed: the file is not open for writing.
WriteLn failed: the file is not open for writing.
Flush failed: the file is not open for writing.
Close before an open is not an error
A file name must be a String.
assigned: TextFile('t-state.txt')
Eof while writing = true
ReadLn failed: the file is not open for reading.
Assign failed: the file is already open.
Reset failed: the file is already open.
Rewrite failed: the file is already open.
Append failed: the file is already open.
Erase failed: the file is already open.
Rename failed: the file is already open.
Write failed: the file is not open for writing.
read: one
read: two
Eof after the last line = true
ReadLn failed: at end of file.
t-state.txt exists = false
t-renamed.txt exists = true
the handle now = TextFile('t-renamed.txt')
after Erase = false
```

**[RT-007]**  `Ord(C)` answers the code point of a single character, as an
**Integer**. Anything longer is `Ord failed: 'ab' has no ordinal.`

    conformance  0089-text-builtins.a24

**[RT-008]**  `Char(N)` answers the character with code point `N`, over the
range of [LEX-025] — 0 … 10FFFF, excluding the surrogates. `Ord` and `Char` are
inverse across it.

`Char(0)` is legal here, and only the **literal** `#0` is refused
[LEX-032] — the scanner's own end-of-input sentinel is `Char(0)`.

**And everything that carries a character has to carry it, including the way
out.** `Write (Char (0))` raised interpreted and printed the byte compiled,
because the interpreter joined `Write`'s values through a `Buffer` and a Buffer
refuses to hand back `Text` when it holds a zero byte [RT-022]. A String carries
its own length and holds one perfectly well; it was the Buffer in the middle
that could not.

    conformance  0128-text-is-characters.a24

##### conformance/0179-a-zero-byte-survives-write.a24

```algol24
var Z := Char (0);

// It has an ordinal, and it is one character long.
WriteLn ('Ord      = ' + Str (Ord (Z)));
WriteLn ('Length   = ' + Str (Length (Str (Z))));

// A String holds it, because a String carries its own length rather than
// stopping at a terminator.
var Sandwiched := 'a' + Str (Z) + 'b';
WriteLn ('in a String = ' + Str (Length (Sandwiched)));
WriteLn ('  first  = ' + Str (Ord (Sandwiched[0])));
WriteLn ('  middle = ' + Str (Ord (Sandwiched[1])));
WriteLn ('  last   = ' + Str (Ord (Sandwiched[2])));

// AND IT SURVIVES Write [RT-015], which is the half that is easy to lose.
// Joining Write's values through a Buffer would not do: a Buffer refuses to
// hand back Text when it holds a zero byte [RT-022], so the byte has to travel
// as a String, which carries its own length.
Write (Sandwiched);
WriteLn ('');

// The many-value form of Write goes the same way, since it is the same join.
Write ('x', Z, 'y');
WriteLn ('');

// A Buffer still refuses, and should: that rule is about the Buffer, not about
// the character.
var B := Buffer ();
B.Append (Z);
WriteLn ('a Buffer holds it: ' + Str (B.Length));
try WriteLn (B.Text); except on E : String do WriteLn ('  but ' + E); end
```

```console
$ algc conformance/0179-a-zero-byte-survives-write.a24
Ord      = 0
Length   = 1
in a String = 3
  first  = 97
  middle = 0
  last   = 98
a^@b
x^@y
a Buffer holds it: 1
  but A Buffer holding a zero byte has no Text.
```
    refusal      0038-char-out-of-range.a24

### 16.3 Numeric

**[RT-009]**  `Val(S)` parses a number from text, answering an **Integer** where
the text has no point and a **Double** where it has one — reading the same
characters the literal rules do [LEX-015], [LEX-020]. Failure is `Val failed:
'abc' is not a number.`

Text that is neither — `'1e5'`, which no literal rule spells [LEX-022] — is
a Double, since only an integer literal yields an Integer.

A **radix** literal and a **separator** are read as well [LEX-015], [LEX-016],
so `'0x1F'` is the Integer 31 and `'1_000'` is 1000. A leading `-` is accepted
though no literal spells a sign, because reading `'-40'` out of a file is the
ordinary use of this built-in; a leading `+` is not.

⚠️ **It read `strtod`'s idea of a number until v0.7.2**, which is a different
language's: `'0x1F'` answered a Double, `'1_000'` was refused, and `' 42'`,
`'.5'`, `'5.'` and `'+7'` were all accepted where no literal spells them.

**`Val` IS THE SCANNER'S OWN NUMBER PARSER, and that bounds what may be
changed here.** `Scanner.a24`'s `ScanNumber` reads a radix literal with
`ScanRadix` and a plain integer with `ToInteger`, and reaches `Val` **only**
where a point or an exponent has already made the literal a Double — and its
`ScanDigits` drops `_` as it goes. So the scanner sends well-formed decimal
text and nothing else, which is what makes the acceptance above safe to
tighten: no literal form depends on the parts that were narrowed.

⚠️ **AND IT CANNOT BE CHECKED AGAINST A LITERAL.** Comparing `Val ('0x1F')`
with the literal `0x1F` is circular wherever the two share a path, so the case
below compares against written decimal instead.

**Only the ACCEPTANCE moved, and the arithmetic did not.** An Algol-24 rewrite
was tried and withdrawn: the literal forms came out right and the exponent did
not, because repeated multiplication and even exponentiation by squaring drift,
so `1.0E300` read back as `1.0000000000000002E300`. A correctly-rounded
decimal-to-binary conversion is a hard numerical problem that `strtod` already
solves. A Double still goes to it; what changed is the test in front of it.

**`Val` therefore has no static type**, and a checker cannot give it one: the
answer depends on the *content* of the text, not on its type. A typed
declaration needs a cast — `var D : Double := Val (S) as Double;` — which is
checked [VAL-007] and fails loudly when the text held the other kind. Declaring
`Val` to be Double, as this implementation once did, is a lie in both
directions: it refused `var I : Integer := Val ('42');`, which works.

##### conformance/0119-val.a24

```algol24
WriteLn (Val ('42'));
WriteLn (Val ('42') is Integer);
WriteLn (Val ('-7'));
WriteLn (Val ('1.5'));
WriteLn (Val ('1.5') is Double);
```

```console
$ algc conformance/0119-val.a24
42
true
-7
1.5
true
```

##### conformance/0265-val-reads-the-languages-numbers.a24

```algol24
// [RT-009]: Val reads the characters the LITERAL rules read, and answers an
// Integer where the text has no point.  It used to read whatever C's `strtod`
// reads, which is a different language: five forms disagreed.
procedure Show (Text : String);
begin
    try
        var V := Val (Text);

        WriteLn (Text + ' -> ' + Str (V) + ', Integer ' + Str (V is Integer));
    except
        on e : String do WriteLn (Text + ' -> ' + e);
    end
end

// Radix and separators are Integers [LEX-015], [LEX-016].
Show ('0x1F');
Show ('0b1011');
Show ('1_000');
Show ('42');

// A point or an exponent makes it a Double, and only an integer literal
// yields an Integer -- so '1e5' is a Double though no literal spells it.
Show ('3.5');
Show ('1e5');

// Spelled by no rule [LEX-020]: a bare point either side, a leading '+', and
// leading space.
Show (' 42');
Show ('.5');
Show ('5.');
Show ('+7');
```

```console
$ algc conformance/0265-val-reads-the-languages-numbers.a24
0x1F -> 31, Integer true
0b1011 -> 11, Integer true
1_000 -> 1000, Integer true
42 -> 42, Integer true
3.5 -> 3.5, Integer false
1e5 -> 100000.0, Integer false
 42 -> Val failed: ' 42' is not a number.
.5 -> Val failed: '.5' is not a number.
5. -> Val failed: '5.' is not a number.
+7 -> Val failed: '+7' is not a number.
```

**[RT-010]**  ***Removed.*** `Max(A, B)` was a built-in
answering the greater of two numbers. It is not in the language and is not in a
library either: **nothing called it**, and Turbo Pascal never had it.

**Removing it deleted a special case rather than moving one.** `Max`
promoted, so its type came from its arguments rather than from a table, and
`TypeChecker.Reduce` carried a branch for exactly that. `Val` is now the only
built-in with no static return type.

**A removal needs a case as much as an addition does**, or nothing would
notice `Max` quietly coming back.

##### refusals/0178-max-was-removed.a24

```algol24
WriteLn (Max (1, 2));
```

```console
$ algc refusals/0178-max-was-removed.a24
Uncaught: Undefined variable 'Max'.
exit: 70
```

**[RT-011]**  ***Removed.*** `Mod(A, B)` was a built-in answering the
remainder. The operation did not leave the language: it is the `mod` **operator**
[EXP-021], which is what Turbo Pascal always spelled it as.

**It became an operator to stop being the odd one out.** `div` was an operator
and `Mod` was a call, so `A div B` and `Mod (A, B)` wrote one arithmetic two
ways, and a class could define `div` and never its partner [EXP-020]. Neither
half of that had a reason behind it.

**The built-in was removed rather than kept beside the operator.** Keeping both
would leave the language with two spellings of one operation, which is the cost
the asymmetry was already imposing — and `mod` is now a keyword [LEX-010], so
the name is not available to be a function anyway.

**A removal needs a case as much as an addition does**, as [RT-010] found.

##### refusals/0179-mod-was-removed.a24

```algol24
WriteLn (Mod (7, 3));
```

```console
$ algc refusals/0179-mod-was-removed.a24
[ERROR] refusals/0179-mod-was-removed.a24: Expect expression!
[ERROR] 1 | WriteLn (Mod (7, 3));
[ERROR]   |          ^^^
Uncaught: Expect expression!
exit: 70
```

This case **recorded the locationless form** until `Expect expression!` was made
to go through the located path every other parse error takes [ERR-005], and it
is what caught the change. The caret falls on `Mod`, which is the word that is
wrong — `mod` is a keyword [LEX-010], so the name is not available to be a
function and the parse stops there.

**[RT-012]**  `clock()` answers the seconds since the epoch as a **Double**, at
millisecond resolution.

##### conformance/0091-numeric-builtins.a24

```algol24
// RT-012: clock() is a Double.
WriteLn (clock () is Double);
WriteLn (clock () > 0.0);
```

```console
$ algc conformance/0091-numeric-builtins.a24
true
true
```

### 16.4 Environment

**[RT-013]**  `ParamStr(0)` is the program's own name and `ParamCount()` does
not count it, so a program run with no arguments reports zero.

**A RESOLVED path, not the bare word a shell passes.** A program found on
`PATH` is handed `algc` and nothing else, which is a name with nowhere to start
from — so the runtime asks the operating system where the executable really is
and answers that. It is still the program's own name; it is just the whole of
it. Without this, anything wanting a file shipped *beside* the binary cannot
find one, which is exactly what `--compile` needs when it copies the runtime
into the emitted directory.

##### conformance/0092-environment-builtins.a24

```algol24
// RT-013: ParamStr(0) is the program's own name, and ParamCount does not count
// it -- so a program run with no arguments reports zero.
WriteLn (ParamCount ());
WriteLn (Length (ParamStr (0)) > 0);

// RT-014: FileExists.
WriteLn (FileExists ('conformance/0092-environment-builtins.a24'));
WriteLn (FileExists ('no-such-file-anywhere.a24'));
```

```console
$ algc conformance/0092-environment-builtins.a24
0
true
true
false
```

**[RT-014]**  `FileExists(Name)` answers whether the named file exists.

    conformance  0092-environment-builtins.a24

**[RT-026]**  Five built-ins reach the **directory** the program runs in.
`MkDir(Dir)` makes one, `RmDir(Dir)` removes one, `ChDir(Dir)` moves the
program to one, `GetDir()` answers where it is, as an **absolute** path, and
`Entries(Dir)` answers a **List** of the names in one. The three that act
answer `nil`, as `Write` does; the two that read report.

**Each does exactly what its name says, and nothing on the way.** `MkDir` makes
**one** directory — it is not `mkdir -p`, so a missing parent is a failure
rather than something to create — and `RmDir` removes an **empty** one, so it
can never take a tree with it. Neither takes a mode nor a recursive flag,
because a name that promised one thing and did another would be the hazard, not
the missing convenience.

**A failure raises**, in the voice a file that cannot be opened uses [RT-024] —
`MkDir failed: cannot create 'x'.`, `RmDir failed: cannot remove 'x'.`,
`ChDir failed: cannot change to 'x'.` — and names what it was given. None of
them answers a status code to be checked or ignored.

**`GetDir` takes nothing.** Turbo Pascal's selects a drive, and this language
runs where there are none; an argument that could never change the answer would
only read as though it might.

**`GetDir` separates with `/` on every host**, Windows included, where it
answers `C:/work/here` rather than the host's `C:\work\here`. A program joins a
name on with `GetDir () + '/' + Name`, and that has to produce one path in one
spelling, not two separators that compare unequal to a path the program built
itself. Every Windows call a program reaches accepts `/`, so nothing is lost.

**`Entries` answers a name, never a path.** Each element is the entry's own
name as the directory records it, so a program wanting a path joins it to the
directory it asked about — which is the only form that stays right when the
directory was named relatively.

**`.` and `..` are not entries**, which is the one place this is not the
operating system's own reading. They are the directory and its parent rather
than anything in it; every caller would filter them, and the caller that forgot
would recurse forever. Leaving them in would be fidelity to a system call at the
cost of a hazard in the language.

**The order is the filesystem's**, which is neither sorted nor stable between
runs. Sorting would be a decision the name does not imply, and a program that
wants one sorts the List it was given — so a program must not depend on the
order it receives, and a program comparing output sorts.

**A directory that cannot be read raises**, in the same voice as the other
four — `Entries failed: cannot open 'x'.` — so a missing path, a path naming a
file, and a directory the program may not read are one answer and not three.

##### conformance/0183-directories.a24

```algol24
// A directory this case makes, moves into, and removes again, so it leaves
// nothing behind. GetDir answers an ABSOLUTE path, which differs on every
// machine, so what is printed is a relationship between two answers and never
// a path -- and no message below quotes one either.
var Here := GetDir ();

MkDir ('scratch-0183');
ChDir ('scratch-0183');
WriteLn (GetDir () = Here + '/scratch-0183');

ChDir (Here);
WriteLn (GetDir () = Here);

// Each says what failed and names what it was given, in the voice a file that
// cannot be opened uses [RT-024]. Making one that is already there fails
// rather than passing quietly.
try MkDir ('scratch-0183'); except on E : String do WriteLn (E); end

// MkDir makes ONE directory. It is not 'mkdir -p', so a missing parent is a
// failure rather than something to create on the way.
try MkDir ('scratch-0183/absent/deeper'); except on E : String do WriteLn (E); end

// RmDir removes an EMPTY directory only, so it can never take a tree with it.
MkDir ('scratch-0183/inner');
try RmDir ('scratch-0183'); except on E : String do WriteLn (E); end

RmDir ('scratch-0183/inner');
RmDir ('scratch-0183');

// Gone: moving into it now fails the way moving anywhere absent does.
try ChDir ('scratch-0183'); except on E : String do WriteLn (E); end
try RmDir ('scratch-0183'); except on E : String do WriteLn (E); end

// Nothing moved: the case ends where it started.
WriteLn (GetDir () = Here);
```

```console
$ algc conformance/0183-directories.a24
true
true
MkDir failed: cannot create 'scratch-0183'.
MkDir failed: cannot create 'scratch-0183/absent/deeper'.
RmDir failed: cannot remove 'scratch-0183'.
ChDir failed: cannot change to 'scratch-0183'.
RmDir failed: cannot remove 'scratch-0183'.
true
```

##### conformance/0224-a-directory-lists-itself.a24

```algol24
// A directory this case makes, fills, lists and removes again, so it leaves
// nothing behind. Every listing is SORTED before it is printed, because the
// order Entries answers in is the filesystem's and is neither sorted nor
// stable between runs -- which is what a program depending on an order has to
// do, and what makes this case comparable at all.
MkDir ('scratch-0224');

// An empty directory answers an EMPTY List: '.' and '..' are not entries.
// They are the directory and its parent rather than anything in it.
WriteLn (Entries ('scratch-0224').Length);

var F := TextFile ();

for var Name in ['beta.txt', 'alpha.txt', 'gamma.txt'] do
begin
    F.Assign ('scratch-0224/' + Str (Name));
    F.Rewrite ();
    F.Close ();
end

MkDir ('scratch-0224/inner');

// Each element is the entry's own name and never a path, and a directory is
// an entry like any other.
var Found := Entries ('scratch-0224');
Found.Sort ();
WriteLn (Found);

// So reaching one means joining it to the directory that was asked about: the
// name alone is a path to somewhere else.
WriteLn (FileExists ('scratch-0224/' + Str (Found[0])));
WriteLn (FileExists (Str (Found[0])));

// A failure says what failed and names what it was given, in the voice a file
// that cannot be opened uses [RT-024]. A missing path and a path naming a
// FILE are one answer and not two.
try WriteLn (Entries ('scratch-0224/absent'));
except on E : String do WriteLn (E); end

try WriteLn (Entries ('scratch-0224/alpha.txt'));
except on E : String do WriteLn (E); end

// Nothing left behind, which the listing is what makes possible.
for var Name in Found do
    if Str (Name) = 'inner' then RmDir ('scratch-0224/inner');
    else
    begin
        F.Assign ('scratch-0224/' + Str (Name));
        F.Erase ();
    end

RmDir ('scratch-0224');
WriteLn (FileExists ('scratch-0224'));
```

```console
$ algc conformance/0224-a-directory-lists-itself.a24
0
[alpha.txt, beta.txt, gamma.txt, inner]
true
false
Entries failed: cannot open 'scratch-0224/absent'.
Entries failed: cannot open 'scratch-0224/alpha.txt'.
false
```

**[RT-030]**  `ErrorLn` writes its stringified values to the **error stream**,
followed by `#10` — the same byte `WriteLn` ends a line with [RT-015], never the
host's line separator.

It takes **any number of values**, run together with nothing between them, so
`ErrorLn ('at ', 12)` writes one line reading `at 12` and `ErrorLn ()` is the
newline on its own. One call is one line: that is what it is for.

**Standard output is flushed first.** The error stream is unbuffered and
standard output is block-buffered the moment it is redirected, so without this a
program's own output could appear *after* a diagnostic written after it — which
is invisible at a terminal, where output is line-buffered, and wrong in every
pipe and every log.

**Why the language has it at all.** A program that detects something wrong has
somewhere to say so that is not its output, so a diagnostic survives
`prog > results.txt` and does not corrupt what the program produced. Without it
the only way to write anything was standard output, and a program reporting a
problem had to choose between being seen and being separable.

**It is not an error, and raises nothing.** `ErrorLn` writes; `raise` [STM-016]
is how a program fails. A program may use the two together or neither.

    conformance  0217-errorln-writes-the-error-stream.a24

##### conformance/0217-errorln-writes-the-error-stream.a24

```algol24
// RT-030: ErrorLn writes a line to the ERROR stream, where Write and WriteLn
// write to standard output [RT-015].  Both streams reach the same place when
// nothing separates them, which is what a case can compare.
WriteLn ('out: first');
ErrorLn ('err: second');
WriteLn ('out: third');

// Any number of values, run together with nothing between them, exactly as
// WriteLn takes them -- so one line, not one per value.
ErrorLn ('err: ', 'joined', ' ', 4, ' ways');

// It is a name like any other, so it may be held and called from where it
// comes to rest [FUN-011].
var Complain := ErrorLn;
Complain ('err: held');

// ⚠️ And a program's own output cannot appear after a diagnostic written after
// it: ErrorLn flushes standard output first, because stderr is unbuffered and
// stdout is block-buffered the moment it is redirected.
Write ('out: unterminated, ');
ErrorLn ('err: after an unterminated write');
WriteLn ('');
```

```console
$ algc conformance/0217-errorln-writes-the-error-stream.a24
out: first
err: second
out: third
err: joined 4 ways
err: held
out: unterminated, err: after an unterminated write

```

**[RT-031]**  `Fields (X)` answers a `Map` from the name of each field the
value's class declares to the **type written on it**, or `''` where none was
written. An instance answers its class's; a class answers its own.

**Parent-first**, so a subclass's own fields follow what it inherited — the
order a class seeds its fields in [CLS-005], and a reproducible one because
every collection iterates in insertion order [COL-007]. Declaration order
within a class is the order the fields are written.

**A value that is neither an instance nor a class answers an empty `Map`.** An
Integer has no declared fields, and asking is a fair question with a boring
answer rather than a fault — the same bargain `5 is Dog` makes, where a value
simply not being of a declared class is answered rather than refused.

⚠️ **A PRIVATE FIELD APPEARS.** `private` governs what a program may *write*
[DCL-011] and is settled before the program runs; nothing records it at run
time, so this answers every field a class declares. A class whose state is
private is still describable, and still readable by a program that asks this
way — which is a trapdoor, and is stated rather than left to be discovered.

**A `property` does not appear**, because it computes rather than stores
[CLS-017]: there is nothing behind it to write back into, so a record built
from this list can be read back.

    conformance  0218-fields-reads-a-class.a24

##### conformance/0218-fields-reads-a-class.a24

```algol24
// RT-031: the fields a class declares, name to declared type.
class Base;
var
    Id    : Integer;
    Label : String;
begin
    constructor Init ();
    begin
        Id := 1;
        Label := 'base';
    end
end

// Parent-first, so what a subclass inherits comes before what it declares
// [CLS-005], and a Map iterates in insertion order [COL-007].
class Prop (Base);
var
    Worth : Integer;
    Loose;
begin
    constructor Init ();
    begin
        super.Init ();
        Worth := 42;
    end
end

var P := Prop ();

for var F in Fields (P) do
    WriteLn (F, ' : ', Fields (P).Get (F));

// A class answers its own, so an instance is not needed to ask.
WriteLn (Fields (Prop).Length);

// A value with no declared fields answers an empty Map rather than failing.
WriteLn (Fields (42).Length);
WriteLn (Fields ('text').Length);
```

```console
$ algc conformance/0218-fields-reads-a-class.a24
Id : Integer
Label : String
Worth : Integer
Loose : 
4
0
0
```

**[RT-032]**  `TypeOf (X)` answers **X's type, as a value**. A class answers
itself, an instance answers its class, and `nil` answers `nil` — `nil is X` is
false for every `X`, so a type value for it would be a thing to compare that
the language says is not there.

**Every other value answers a type carrying its name** — `Integer`, `String`,
`Char`, `List` and the rest. These are **interned**, so `TypeOf (1)` and
`TypeOf (2)` are the same value: a type is compared by identity as a class is
[VAL-011], and a fresh one per call would make two Integers answer two
different types.

⚠️ **A TYPE IS NOT CONSTRUCTIBLE.** `TypeOf (42) ()` is
`Integer is a type rather than a class, and cannot be constructed.` A declared
class still constructs, because a class answers itself and is what it always
was.

**A class answers three things about itself**, which it could not before: its
`Name`, its `Parent` — the class it extends, or `nil` — and its `Fields`
[RT-031]. They are the runtime's and not the program's: a class declares
fields for its *instances*, so there is no member of a class that a program
could write for one of these to shadow. An instance still answers `ClassName`
[CLS-008], which is a different question asked of a different thing.

**A class also answers its `Methods` and its `Properties`**, each a Map from
the member's name as written to a List of its signatures — a List per name
because two methods of one name are an overload set [FUN-013]. A signature is
the List of its parameters' declared types, bare: a parameter of
`List of Integer` reads as `List`, which is what a field of that type answers
too.

⚠️ **THESE ARE THE CLASS'S OWN, WHERE `Fields` ANSWERS THE WHOLE CHAIN**, and
the asymmetry is the point rather than an oversight. An instance holds every
inherited field as its own state, so a record of it needs all of them — while
an overridden method **replaces** the one above it [CLS-011], so merging the
chain would put an override and an overload under one name with no way to tell
them apart. `Parent` walks.

**A `property` is listed apart from a method** because its read is its call
[CLS-017]: a describer wants both, and a record built from the field list must
not write through one.

**A class answers one METHOD besides these, `Accepts`** [RT-035], and nothing
else: a method of the program's own needs an instance, so a class value's
surface is the runtime's entire answer and
`TypeOf (5).Nope (1)` is `Undefined property 'Nope'.` Every name on it is a
member, so a member wins over an extension of the name [EXP-022] — which
costs an extension called `Name` or `Accepts` the call on a class, and is why
it is a member list rather than a handful of special cases.

    conformance  0219-typeof-answers-a-type.a24
    conformance  0220-a-class-lists-its-methods.a24

##### conformance/0220-a-class-lists-its-methods.a24

```algol24
// RT-032: a class answers the methods and properties it declares ITSELF.
class Base;
begin
    constructor Init ();
    begin
    end

    function Inherited () : Integer;
    begin
        Exit 1;
    end
end

class Shape (Base);
var
    Sides : Integer;
begin
    constructor Init ();
    begin
        super.Init ();
        Sides := 3;
    end

    function Area () : Integer;
    begin
        Exit Sides;
    end

    // Two of one name are an overload set [FUN-013], so a name holds a List
    // of signatures rather than one.
    function Scale (By : Integer) : Integer;
    begin
        Exit Sides * By;
    end

    function Scale (By : Double, Twice : Boolean) : Integer;
    begin
        Exit 0;
    end

    // A property is listed apart, because its read is its call [CLS-017].
    property Wide : Boolean;
    begin
        Exit Sides > 4;
    end
end

var S := Shape ();

WriteLn (TypeOf (S).Methods);
WriteLn (TypeOf (S).Properties);

// Its OWN, so an inherited method is reached through Parent rather than
// merged -- an override replaces where an inherited field does not [CLS-011].
WriteLn (TypeOf (S).Parent.Methods);
```

```console
$ algc conformance/0220-a-class-lists-its-methods.a24
[Init:[[]], Area:[[]], Scale:[[Integer], [Double, Boolean]]]
[Wide:[[]]]
[Init:[[]], Inherited:[[]]]
```

##### conformance/0219-typeof-answers-a-type.a24

```algol24
// RT-032: a value's type, as a value.
class Animal;
var
    Legs : Integer;
begin
    constructor Init ();
    begin
        Legs := 4;
    end
end

class Dog (Animal);
begin
    constructor Init ();
    begin
        super.Init ();
    end
end

var D := Dog ();

// An instance answers its class, which answers its own name and parent.
WriteLn (TypeOf (D).Name);
WriteLn (TypeOf (D).Parent.Name);
WriteLn (TypeOf (D).Fields);

// A class is already a type, so it answers itself.
WriteLn (TypeOf (Dog) = Dog);

// Everything else answers a type carrying its name.  A one-character literal
// is a Char and not a String [TYP-003], which this is a fair reminder of.
WriteLn (TypeOf (42).Name);
WriteLn (TypeOf ('text').Name);
WriteLn (TypeOf ('x').Name);

// Interned, so a type compares by identity as a class does [VAL-011].
WriteLn (TypeOf (1) = TypeOf (2));
WriteLn (TypeOf (1) = TypeOf (1.5));

// nil has no type.
WriteLn (TypeOf (nil) = nil);

// A type is not a class: constructing one is refused rather than answered.
try
    var Wrong := TypeOf (42) ();
    WriteLn ('constructed');
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0219-typeof-answers-a-type.a24
Dog
Animal
[Legs:Integer]
true
Integer
String
Char
true
false
true
Integer is a type rather than a class, and cannot be constructed.
```

**[RT-033]**  `Member (X, Name)` reads a member by a name the program
computed, and `Invoke (X, Name, Args)` calls one. Both answer exactly what the
written form answers, including its diagnostic for a name the class has not
got — `Member (P, 'Nope')` is `Undefined property 'Nope'.`

`Args` is a `List`, empty for a call that takes nothing.

**`Member` reaches a property and `Invoke` does not.** A property's read *is*
its call [CLS-017], so reading one through `Member` runs it and answers the
value, while calling it through `Invoke` is
`'Rich' is a property; read it rather than calling it.` They are two
operations and the class table already tells them apart; letting a call reach
a property would be a second way to do what `Member` does, and would let
generic code "call" something there is nothing to write back through.

⚠️ **THESE REACH A PRIVATE MEMBER, AND THAT IS A TRAPDOOR RATHER THAN AN
OVERSIGHT.** `private` is settled before the program runs and nothing records
it at run time [DCL-011], so a computed name reaches what a written one may
not. Reflection can therefore do what written code cannot. It is stated here
so that it is met on purpose: the guard that remains is `uses`, since the
reading sugar a program actually writes is an extension [MOD-015].

    conformance  0221-a-member-by-computed-name.a24

##### conformance/0221-a-member-by-computed-name.a24

```algol24
// RT-033: reading and calling a member by a name the program computed.
class Prop;
var
    Name  : String;
    Worth : Integer;
begin
    constructor Init ();
    begin
        Name  := 'widget';
        Worth := 42;
    end

    function Scaled (By : Integer) : Integer;
    begin
        Exit Worth * By;
    end

    function Plain () : String;
    begin
        Exit Name;
    end

    property Rich : Boolean;
    begin
        Exit Worth > 10;
    end

    private:
    function Secret () : Integer;
    begin
        Exit Worth + 1;
    end
end

var P := Prop ();

// A generic walk: every field read by a name that came from the class
// itself rather than from the program's text [RT-031].
for var F in Fields (P) do
    WriteLn (F, ' = ', Str (Member (P, F)));

WriteLn (Invoke (P, 'Plain', []));
WriteLn (Invoke (P, 'Scaled', [3]));

// A property is READ and not called.
WriteLn (Member (P, 'Rich'));

try
    WriteLn (Invoke (P, 'Rich', []));
except
    on e : String do WriteLn (e);
end

// A private member is reachable by a computed name, which written code
// cannot do.
WriteLn (Invoke (P, 'Secret', []));

try
    WriteLn (Member (P, 'Nope'));
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0221-a-member-by-computed-name.a24
Name = widget
Worth = 42
widget
126
true
'Rich' is a property; read it rather than calling it.
43
Undefined property 'Nope'.
```

**[RT-034]**  `New (T, Args)` constructs an instance of a type held as a
value, and `SetMember (X, Name, Value)` writes a field by a name the program
computed. `Args` is a `List`, empty for a class that takes nothing.

Both answer exactly what the written form answers. `New` selects among the
constructors on the argument values like a written construction [FUN-013], so
a declared parameter type is checked [CLS-004] and a final `list of T`
absorbs [FUN-005]; a type rather than a class is refused as [RT-032] says.
`SetMember` folds the name [SRC-011] and finds an inherited field, and an
instance is **closed** — a field the class never declared is
`Undefined property 'Nope'.` rather than a new member.

⚠️ **A WRONG COUNT IS REPORTED HERE TOO**, as a written construction reports
it [EXP-011] and on the same terms [EXP-014]: the counts where the name is
unambiguous, the class where several constructors make it ambiguous. `New`
checked the argument *types* and not the count until v0.3.2 — too few leaked
an internal subscript error and too many were **discarded**, answering an
instance. The check belongs where construction happens rather than at a call
site, because this spelling reaches no call site at all.

**A by-name write honours the type the field's declaration wrote**, because an
assignment is an assignment context [VAL-001]: an Integer into a `Double`
field widens to a Double, and a value outside a subrange is refused by name.
Nothing stricter — the gradual check that would refuse a `String` into an
`Integer` field belongs to the type checker, which has no text to look at
here, so `SetMember` is exactly as permissive at run time as
`X.Field := <untyped>` already is.

**A property cannot be written either way.** The written form is refused
before the program runs [CLS-017]; a computed name has nothing to refuse
early, so the same sentence is raised when the write is attempted —
`'Rich' is a property of Thing and cannot be assigned.`

    conformance  0222-construction-and-writing-by-name.a24

##### conformance/0222-construction-and-writing-by-name.a24

```algol24
// RT-034: constructing, and writing a field, by a name the program computed.
type Digit = 0 .. 9;

class Base;
var
    Tag : String;
begin
end

class Thing (Base);
var
    Worth : Integer;
    Ratio : Double;
    Small : Digit;
begin
    constructor Init (W : Integer);
    begin
        Worth := W;
    end

    property Rich : Boolean;
    begin
        Exit Worth > 10;
    end
end

// A type held as a value constructs, selecting on the arguments.
var T := New (TypeOf (Thing (1)), [7]);
WriteLn (Str (T.Worth));

// A class declaring no constructor still answers an instance.
WriteLn (Str (New (Base, []).Tag));

// The write answers the value written, and the name folds [SRC-011].
WriteLn (Str (SetMember (T, 'wORTH', 11)), ' ', Str (T.Rich));

// An INHERITED field is reached, and a declared type is honoured: the
// Integer 3 widens to the Double the field declares [VAL-001].
WriteLn (SetMember (T, 'Tag', 'inherited'));
WriteLn (Str (SetMember (T, 'Ratio', 3)));

try WriteLn (Str (SetMember (T, 'Small', 99)));
except on E : String do WriteLn (E); end

try WriteLn (Str (SetMember (T, 'Rich', True)));
except on E : String do WriteLn (E); end

try WriteLn (Str (SetMember (T, 'Nope', 1)));
except on E : String do WriteLn (E); end

try WriteLn (Str (SetMember (5, 'Nope', 1)));
except on E : String do WriteLn (E); end

try WriteLn (Str (New (TypeOf (5), [])));
except on E : String do WriteLn (E); end

try WriteLn (Str (New (Thing, 3)));
except on E : String do WriteLn (E); end

// A wrong argument type is a SELECTION failure and not an undefined name
// [EXP-013], which is what a wrong count reports for a method too [0049].
try WriteLn (Str (New (Thing, ['x'])));
except on E : String do WriteLn (E); end

// A WRONG COUNT IS REPORTED, exactly as the written form reports it.  New
// answered an internal subscript error for too few arguments and silently
// DISCARDED the extras for too many -- answering a plausible instance, which
// is the shape of fault that reports success.  The check belongs where
// construction happens, so every route into it is held to the same terms.
try WriteLn (Str (New (Thing, [])));
except on E : String do WriteLn (E); end

try WriteLn (Str (New (Thing, [7, 8])));
except on E : String do WriteLn (E); end

// A class with no constructor takes none, through this spelling too [CLS-004].
try WriteLn (Str (New (Base, [1])));
except on E : String do WriteLn (E); end
```

```console
$ algc conformance/0222-construction-and-writing-by-name.a24
7
nil
11 true
inherited
3.0
99 is not in Digit.
'Rich' is a property of Thing and cannot be assigned.
Undefined property 'Nope'.
Only instances have fields.
Integer is a type rather than a class, and cannot be constructed.
New expects a List of arguments.
No matching signature for Thing.
Expected 1 arguments but got 0.
Expected 1 arguments but got 2.
Expected 0 arguments but got 1.
```

**[RT-035]**  `T.Accepts (X)` answers whether `X` satisfies the type `T`,
where `T` is a type held as a **value** [RT-032]. It is the dynamic form of
`is`, and it answers exactly what `X is T` answers where `T` can be written:
an instance satisfies its own class and every class above it [STM-017], a
`nil` satisfies nothing [VAL-005], and an Integer does not satisfy `Double` —
widening is an assignment rule and not a test.

**`is` keeps its written form and this does not replace it.** A written type
name is resolved where the program is compiled — to a kind code or a class
handle, which is worth about 10% where type tests are hot — and a computed
type cannot be. So the two are one decision reached two ways rather than two
rules: each processor answers `Accepts` through whatever already answers `is`.

`T.Accepts` without a call is the member as a value [FUN-011], as any other
member read is.

    conformance  0223-a-type-tested-at-run-time.a24

##### conformance/0223-a-type-tested-at-run-time.a24

```algol24
// RT-035: the dynamic form of `is`, over a type held as a value.
class Animal;
var
    Name : String;
begin
    constructor Init (); begin Name := 'a'; end
end

class Dog (Animal);
begin
end

var D := Dog ();
var A := Animal ();

// A declared class names itself, and an instance satisfies every class above
// it [STM-017] -- but not one below.
WriteLn (Str (Animal.Accepts (D)), ' ', Str (TypeOf (D).Accepts (A)));

// A built-in type answers for the values of that type and no other.  An
// Integer is not a Double: widening is an assignment rule, not a test.
WriteLn (Str (TypeOf (5).Accepts (5)), ' ', Str (TypeOf (5).Accepts ('x')),
         ' ', Str (TypeOf (1.5).Accepts (1)));

// nil HAS NO TYPE, so it satisfies nothing [VAL-005].
WriteLn (Str (TypeOf (5).Accepts (nil)));

// The member read without a call is a value [FUN-011].
var F := TypeOf (5).Accepts;
WriteLn (Str (F), ' ', Str (F (7)));

// A class value answers nothing else: a method of the program's own needs an
// instance, so the surface is the runtime's entire answer [RT-032].
try WriteLn (Str (TypeOf (5).Nope (1)));
except on E : String do WriteLn (E); end

try WriteLn (Str (TypeOf (5).Accepts ()));
except on E : String do WriteLn (E); end
```

```console
$ algc conformance/0223-a-type-tested-at-run-time.a24
true false
true false false
false
<fn Accepts> true
Undefined property 'Nope'.
Expected 1 arguments but got 0.
```

**[RT-015]**  `Write` and `WriteLn` write their stringified values to standard
output, `WriteLn` following them with `#10` — always that byte, never the host's
line separator, so one program writes the same bytes everywhere.

They take **any number of values** [RT-001], run together with nothing between
them, so `WriteLn ('ABC', 123)` writes `ABC123` and `WriteLn ()` is the newline
on its own.

##### conformance/0093-write-and-writeln.a24

```algol24
Write ('a');
Write ('b');
WriteLn ('c');

WriteLn (42);
WriteLn (1.5);
WriteLn (True);
WriteLn (nil);
WriteLn ([1, 2]);

// An empty WriteLn is just the newline.
WriteLn ('');
WriteLn ('after the blank line');
```

```console
$ algc conformance/0093-write-and-writeln.a24
abc
42
1.5
true
nil
[1, 2]

after the blank line
```
    conformance  0159-write-takes-any-number-of-values.a24
    conformance  0179-a-zero-byte-survives-write.a24

**[RT-016]**  `ReadLn` on a `TextFile` splits on the same rule as the scanner
[SRC-006], [SRC-007]: a line ends at `#10`, which is **not** returned; a `#13`
immediately before it comes off with it; and any other `#13` is ordinary text
returned as part of the line.

A file whose only line endings are `#13` is therefore read as a single line
containing those bytes.

##### conformance/0008-readln-line-rule.a24

```algol24
procedure Write3 (Name : String, Body : String);
var
    F : TextFile;
begin
    F := TextFile();
    F.Assign (Name);
    F.Rewrite();
    F.Write (Body);
    F.Close();
end

procedure Show (Name : String);
var
    F : TextFile;
    N : Integer := 0;
begin
    F := TextFile();
    F.Assign (Name);
    F.Reset();
    while not F.Eof do
    begin
        var L := F.ReadLn();
        N := N + 1;
        WriteLn ('  line ' + Str(N) + ' length ' + Str(Length(L)));
    end
    F.Close();
    F.Assign (Name);
    F.Erase();
end

Write3 ('t-lf.txt',   'alpha' + #10 + 'beta' + #10);
Write3 ('t-crlf.txt', 'alpha' + #13 + #10 + 'beta' + #13 + #10);
Write3 ('t-cr.txt',   'alpha' + #13 + 'beta' + #13);

WriteLn ('LF:');   Show ('t-lf.txt');
WriteLn ('CRLF:'); Show ('t-crlf.txt');
WriteLn ('CR:');   Show ('t-cr.txt');
```

```console
$ algc conformance/0008-readln-line-rule.a24
LF:
  line 1 length 5
  line 2 length 4
CRLF:
  line 1 length 5
  line 2 length 4
CR:
  line 1 length 10
```

**[RT-019]**  A number answers `ToString`, which is `Str` by another spelling.
`5.ToString ()` is `'5'`.

**C#'s arrangement, not Java's.** `5.ToString ()` works because an Integer is
a type with members, not because a box wraps a primitive. There is no second
kind of thing that compares differently under `=`, and nothing to unbox.
Java's `int`/`Integer` duality — two things with almost the same name behaving
differently — is what this avoids, and is the same objection [TYP-014] makes to
a `Real` that converts.

**One rendering, so the two spellings cannot disagree.** `ToString` answers
exactly what `Str` does, including for a Double's shortest round-trip form and
for an Integer past the machine's width.

**It reads without being called**, like every other member [COL-005]:
`var T := 7.ToString;` binds something callable and prints `<fn ToString>`
[TYP-012].

##### conformance/0156-number-members.a24

```algol24
WriteLn (5.ToString ());
WriteLn (5.ToString () is String);
WriteLn (1.5.ToString ());
WriteLn ((0 - 42).ToString ());

// ONE rendering, so the two spellings cannot disagree -- including past the
// machine's width [LEX-018].
WriteLn ((9223372036854775807 * 2).ToString ());
WriteLn ((9223372036854775807 * 2).ToString () = Str (9223372036854775807 * 2));
WriteLn (1.5.ToString () = Str (1.5));

// It folds like every other member name [SRC-011].
WriteLn (5.tostring ());

// And it reads WITHOUT being called, like every other member [COL-005].
var T := 7.ToString;
WriteLn (T ());
WriteLn (T);

// A member a number does not have is refused, by either spelling.
try
    WriteLn (5.Nope ());
except
    on e : String do WriteLn (e);
end

try
    WriteLn (5.Nope);
except
    on e : String do WriteLn (e);
end
```

```console
$ algc conformance/0156-number-members.a24
5
true
1.5
-42
18446744073709551614
true
true
5
7
<fn ToString>
Undefined property 'Nope'.
Undefined property 'Nope'.
```

**[RT-020]**  `Succ(X)` and `Pred(X)` step an ordinal. A `Char` moves one code
point, an `Integer` moves one. `Succ ('a')` is `'b'` and `Pred (5)` is `4`.

Anything else is `Succ failed: 'X' has no ordinal.`, and a Char at the end of
the code-point range is `Succ failed: 'X' has no ordinal beyond it.`

**An enum member is not stepped, and the gap is honest rather than chosen.**
Stepping one is the most Pascal use of `Succ` there is, but a member carries its
type's *name* and its ordinal rather than a pointer to the type, so there is no
way from a member to the list it belongs to. That link is a change of its own.

**An Integer has no end to check** because it is unbounded [LEX-018]; a Char
does, stopping at U+10FFFF.

    conformance  0167-character-arithmetic.a24

**[RT-018]**  `Halt(N)` ends the program at once with status `N`. Nothing after
it runs, and no enclosing `except` sees it — it is not an exception.

**It is the only way a program can choose its own exit status.** Without it a
program that wants to exit non-zero has to `raise`, which prints `Uncaught: ` and
the raised value [ERR-008] — output the program did not ask for and cannot
suppress. `algc`'s own `--test` driver did exactly that, so a failing run printed
`Uncaught: Tests failed.` after the report, while the *compiled* form of the same
suite returned the status from `main` and printed nothing. That was the last line
on which the two processors disagreed.

**Buffered output is flushed first.** `stdout` is block-buffered when it is
not a terminal, so ending the process without flushing discards whatever the
program has written — a report that halted would print nothing at all when
piped.

The status is what the program passes. The host takes it modulo 256, as every
process exit status is; that is the operating system's rule, not this language's.

##### conformance/0134-halt.a24

```algol24
WriteLn ('before');

// Buffered output is flushed first.  stdout is block-buffered when it is not
// a terminal, so the line above would be lost without that -- and the output
// here is piped, so the fault would show rather than hide.
Halt (3);

WriteLn ('after');
```

```console
$ algc conformance/0134-halt.a24
before
exit: 3
```

### 16.5 Resources

**[RT-021]**  `Buffer` and `TextFile` build the two **resources** [TYP-001]:
values holding something the program must release rather than abandon. Neither
is a collection — neither answers `Contains`, and only a `Buffer` answers
`Length`. Their members are:

| | Buffer | TextFile |
| --- | :-: | :-: |
| `Length` `IsEmpty` `Text` `Address` | ● | |
| `PutInt` `GetInt` `Resize` `Free` | ● | |
| `PutWord` `GetWord` `PutDouble` `GetDouble` | ● | |
| `PutSingle` `GetSingle` `GetText` | ● | |
| `Load` `Save` | ● | |
| `Append` | ● | ● |
| `Eof` `Assign` `Reset` `Rewrite` | | ● |
| `ReadLn` `Write` `WriteLn` `Flush` | | ● |
| `Close` `Erase` `Rename` | | ● |

`Length`, `IsEmpty`, `Text`, `Address` and `Eof` are **properties**, written
without parentheses; the rest are methods. A member a resource does not have is
`Undefined property 'X'.`, as it is for a collection [COL-005].

This table is checked against the interpreter by `spec/spec.sh`, exactly as
[COL-003]'s is and for the same reason: a matrix transcribed into a
specification and checked by nobody is the most rot-prone thing this document
can hold.

**`Append` is the one name both answer to, and it means different things** —
a Buffer's takes a value and adds its bytes, a file's takes nothing and opens
for writing at the end. Only the receiver says which, which is why both
processors try the file's members and the Buffer's *before* the collections'.

**A resource is not an instance either**, so neither answers `ClassName`
[CLS-008] — the same answer a collection gives [TYP-009]. Both do render
[RT-006]: a Buffer as its size and a file as its name, spelled out in [RT-023]
and [RT-024].

##### conformance/0175-resource-members.a24

```algol24
procedure Has (Kind : String, Name : String, Present : Boolean);
begin
    if Present then WriteLn (Kind + '.' + Name);
    else            WriteLn (Kind + '.' + Name + ' -- no');
end

var B := Buffer ();
var F := TextFile ();

// A Buffer's four properties and twelve methods.
Has ('Buffer', 'Length',  B.Length  = 0);
Has ('Buffer', 'IsEmpty', B.IsEmpty);
Has ('Buffer', 'Text',    B.Text = '');
Has ('Buffer', 'Address', B.Address is Pointer);
Has ('Buffer', 'Append',  Str (B.Append) = '<fn Append>');
Has ('Buffer', 'PutInt',  Str (B.PutInt) = '<fn PutInt>');
Has ('Buffer', 'GetInt',  Str (B.GetInt) = '<fn GetInt>');
Has ('Buffer', 'Resize',  Str (B.Resize) = '<fn Resize>');
Has ('Buffer', 'Free',    Str (B.Free)   = '<fn Free>');
Has ('Buffer', 'PutWord',   Str (B.PutWord)   = '<fn PutWord>');
Has ('Buffer', 'GetWord',   Str (B.GetWord)   = '<fn GetWord>');
Has ('Buffer', 'PutDouble', Str (B.PutDouble) = '<fn PutDouble>');
Has ('Buffer', 'GetDouble', Str (B.GetDouble) = '<fn GetDouble>');
Has ('Buffer', 'GetText',   Str (B.GetText)   = '<fn GetText>');
Has ('Buffer', 'Load',      Str (B.Load)      = '<fn Load>');
Has ('Buffer', 'Save',      Str (B.Save)      = '<fn Save>');

// A TextFile's one property and eleven methods.  Eof needs the file open, so
// it is asked for after a Rewrite rather than here.
Has ('TextFile', 'Assign',  Str (F.Assign)  = '<fn Assign>');
Has ('TextFile', 'Reset',   Str (F.Reset)   = '<fn Reset>');
Has ('TextFile', 'Rewrite', Str (F.Rewrite) = '<fn Rewrite>');
Has ('TextFile', 'Append',  Str (F.Append)  = '<fn Append>');
Has ('TextFile', 'ReadLn',  Str (F.ReadLn)  = '<fn ReadLn>');
Has ('TextFile', 'Write',   Str (F.Write)   = '<fn Write>');
Has ('TextFile', 'WriteLn', Str (F.WriteLn) = '<fn WriteLn>');
Has ('TextFile', 'Flush',   Str (F.Flush)   = '<fn Flush>');
Has ('TextFile', 'Close',   Str (F.Close)   = '<fn Close>');
Has ('TextFile', 'Erase',   Str (F.Erase)   = '<fn Erase>');
Has ('TextFile', 'Rename',  Str (F.Rename)  = '<fn Rename>');

F.Assign ('t-members.txt');
F.Rewrite ();
Has ('TextFile', 'Eof', F.Eof);
F.Close ();
F.Erase ();

// Neither is a collection, and neither is an instance.
procedure Absent (What : String);
begin
    WriteLn ('  ' + What);
end

try WriteLn (B.Contains);  except on E : String do Absent ('Buffer.Contains: '   + E); end
try WriteLn (F.Length);    except on E : String do Absent ('TextFile.Length: '   + E); end
try WriteLn (B.ClassName); except on E : String do Absent ('Buffer.ClassName: '  + E); end
try WriteLn (F.Eof);       except on E : String do Absent ('TextFile.Eof shut: ' + E); end

// Append is the one name both answer to, and only the receiver says which is
// meant: a Buffer's takes a value, a file's takes nothing.
var C := Buffer ();
C.Append ('bytes');
WriteLn ('Buffer.Append (X) -> ' + C.Text);

var G := TextFile ();
G.Assign ('t-append.txt');
G.Rewrite (); G.WriteLn ('first'); G.Close ();
G.Append ();  G.WriteLn ('second'); G.Close ();
G.Reset ();
WriteLn ('TextFile.Append () -> ' + G.ReadLn () + ', ' + G.ReadLn ());
G.Close ();
G.Erase ();
```

```console
$ algc conformance/0175-resource-members.a24
Buffer.Length
Buffer.IsEmpty
Buffer.Text
Buffer.Address
Buffer.Append
Buffer.PutInt
Buffer.GetInt
Buffer.Resize
Buffer.Free
Buffer.PutWord
Buffer.GetWord
Buffer.PutDouble
Buffer.GetDouble
Buffer.GetText
Buffer.Load
Buffer.Save
TextFile.Assign
TextFile.Reset
TextFile.Rewrite
TextFile.Append
TextFile.ReadLn
TextFile.Write
TextFile.WriteLn
TextFile.Flush
TextFile.Close
TextFile.Erase
TextFile.Rename
TextFile.Eof
  Buffer.Contains: Undefined property 'Contains'.
  TextFile.Length: Undefined property 'Length'.
  Buffer.ClassName: Undefined property 'ClassName'.
  TextFile.Eof shut: Eof failed: the file is not open for reading.
Buffer.Append (X) -> bytes
TextFile.Append () -> first, second
```

**[RT-022]**  A `Buffer` holds **bytes**, and `Length` counts them rather than
characters: appending `'é'` makes it 2.

| | |
| --- | --- |
| `B[I]` | the byte at `I`, an Integer 0 … 255 |
| `B[I] := N` | writes one; outside that range, `A byte must be in 0..255.` |
| `Append (X)` | appends the bytes of `Str(X)` [RT-006] |
| `PutInt (At, N)` `GetInt (At)` | a signed four-byte little-endian Integer |
| `PutWord (At, N)` `GetWord (At)` | those four bytes **unsigned**, 0 … 4294967295 |
| `PutDouble (At, X)` `GetDouble (At)` | an eight-byte little-endian IEEE 754 Double |
| `PutSingle (At, X)` `GetSingle (At)` | a four-byte little-endian IEEE 754 **binary32** |
| `GetText (At, Length)` | those `Length` bytes as a String |
| `Text` | the bytes as a String |

An offset outside the buffer is `Offset I out of range 0..N.`, where `N` is the
**last offset a value of that width may start at** — `Length - 1` for a byte,
`Length - 4` for an Integer, a word or a single, `Length - 8` for a Double, and
`Length - N` for `GetText (At, N)`. An empty Buffer therefore says `0..-1`, and
a four-byte one asked for an Integer at 1 says `0..0`. A negative length is
`A GetText length cannot be negative.`

**`PutSingle` is the one member that LOSES something, and it is the only place
in the language that rounds.** Four bytes cannot hold a Double, so the value
is rounded to the nearest binary32 with ties to even — `PutSingle (0, 0.1)`
reads back as `0.10000000149011612`, which is what binary32's `0.1` is as a
Double. `GetSingle` is exact and needs no rule of its own, every binary32
being a Double. An Integer widens first, as it does at any assignment context
[VAR-017].

**It exists because that is the format at the boundary with C**, where a GPU
vertex, a GL uniform and an SDL 3 coordinate are all four bytes. Assembling
one by hand is possible — take a `PutDouble`'s eight bytes back out as two
words, shift the exponent and fraction, round, and write a word — and was
measured at **17× the cost** of writing it directly, which is what moved this
from a program's problem to the language's. `finished/PROPOSAL-SINGLE.md`.

**A finite value too large for binary32 is REFUSED, where one too small
becomes zero.** `PutSingle (0, 1.0E39)` is
`Double 1.0E39 is too large to use here.` — the sentence a too-large Integer
already gets, because refusing a number that will not fit a machine width is
one rule and reads as one. Underflow is the precision loss the rounding does
anyway; a *finite* value turning into `Infinity` is a change of kind, and
turning a mistake into a value is what this language declines to do elsewhere.
`Infinity` and `NaN` themselves pass through, being exactly representable in
binary32 rather than out of range.

**`Single` is a name, and a Buffer is not the only place it appears** — a
foreign declaration may write it to ask for a C `float` [FUN-014]. It is not a
type: a value is never *a Single*, nothing rounds because a type was written,
and the word is refused anywhere but an external declaration.

**`GetText` is the inverse `Append` never had.** A Buffer takes a value's bytes
and could not give a span of them back, so a record written into one could be
read field by field for every type but text — which is the one a file format is
mostly made of. `GetText (At, 0)` is the empty String, including on an empty
Buffer.

**And it answers whatever bytes are there, where `Text` refuses a zero byte.**
That is deliberate rather than an oversight in one of them: a String carries its
own length and holds a zero byte perfectly well, as [RT-008] says where it
explains that it was the Buffer in the middle that could not. So the refusal
belongs to `Text` alone, which every recorded case compares, and a span is
answered whole.

**`GetText` always answers a `String`, never a `Char`.** A one-byte span is a
String of one character, so the type of the answer does not depend on the
length — and the two are equal wherever the text is the same [VAL-010], which
is what makes that safe to rely on.

`Text` on a Buffer holding a zero byte is `A Buffer holding a zero byte has no
Text.`

**The byte order is written down rather than inherited.** Every one of these
accessors lays out least significant byte first whatever the machine does, so a
buffer written on one and read on another agrees — which is the whole point of
putting a record in one. Nothing here reads the host's endianness, and a
program cannot ask what it is.

**`PutWord` and `GetWord` are the same four bytes as `PutInt` and `GetInt`,
read the other way.** A word outside 0 … 4294967295 is
`A word must be in 0..4294967295.`, and a signed Integer outside
−2147483648 … 2147483647 is what `PutInt` has always refused. The pair exists
because a value written as unsigned had to be read back by hand:
`if X < 0 then X := X + 4294967296` was the fixup, and it was duplicated
wherever a program read a packed colour or a flag word.

**`PutDouble` takes an Integer too**, widening it as every other context does
[VAL-001] — `PutDouble (0, 1)` writes `1.0`. `GetDouble` always answers a
Double, so a round trip through eight bytes is exact for every value a Double
can hold, `NaN` and the infinities included.

**Eight bytes is IEEE 754 binary64**, which is what a `Double` is [TYP-005].
This is the one place the specification names a representation, and it does so
because a record format is a promise to something outside the program — a file,
a socket, another language — and a promise about bytes cannot be kept in the
abstract.

**The message names the width by naming the last legal offset**, rather than
by stating it. `0..0` on a four-byte buffer says everything `0..3, minus three
for the width` would, in the terms the program already has.

**`Append` measures with the value's own length, never with a terminator.**
A String carries its length [G.2], which is what lets `Append (Char (0))` put a
zero byte in — and a Buffer that can *hold* one, through `Buffer (N)` and
`B[I] := 0`, but could not be handed one was the asymmetry. `strlen` was how it
got there.

**`Text` is the way to ask for the contents, and it is explicit.** A Buffer
is bytes, which may not be text at all; `Str` gives its size [RT-023].

##### conformance/0176-a-buffers-bytes.a24

```algol24
procedure Show (What : String, Value : Any);
begin
    WriteLn (What + ' = ' + Str (Value));
end

// Length is bytes.  'é' is one character and two bytes.
var B := Buffer ();
B.Append ('é');
Show ('Length of one e-acute', B.Length);
Show ('  its bytes', Str (B[0]) + ', ' + Str (B[1]));

// Append takes the text form of any value [RT-006].
var A := Buffer ();
A.Append ('n=');
A.Append (1);
A.Append (2.5);
A.Append (True);
A.Append ([1, 2]);
Show ('Append renders', A.Text);

// ... and measures with the value's own length, so a zero byte goes in.
var Z := Buffer ();
Z.Append (Char (0));
Show ('Append Char(0) Length', Z.Length);
Show ('  the byte', Z[0]);

// A zero byte has no text form, though.
try WriteLn (Z.Text); except on E : String do WriteLn ('  Text: ' + E); end

// The two forms of subscript.
var S := Buffer ();
S.Append ('AB');
Show ('S[0]', S[0]);
S[0] := 67;
Show ('after S[0] := 67', S.Text);

try S[0] := 256; except on E : String do WriteLn ('  256: ' + E); end
try S[0] := -1;  except on E : String do WriteLn ('  -1: '  + E); end

// An Integer is four bytes, signed and little-endian.
var I := Buffer ();
I.Append ('....');
I.PutInt (0, 1);
Show ('PutInt 1 bytes', Str (I[0]) + ', ' + Str (I[1]) + ', ' + Str (I[2]) + ', ' + Str (I[3]));
I.PutInt (0, -1);
Show ('PutInt -1 round trip', I.GetInt (0));

// A word is those same four bytes, read unsigned.
var W := Buffer (4);
W.PutWord (0, 4294967295);
Show ('PutWord max bytes', Str (W[0]) + ', ' + Str (W[1]) + ', ' + Str (W[2]) + ', ' + Str (W[3]));
Show ('GetWord', W.GetWord (0));
Show ('GetInt of those bytes', W.GetInt (0));
try W.PutWord (0, 4294967296); except on E : String do WriteLn ('  a word too large: ' + E); end
try W.PutWord (0, -1);         except on E : String do WriteLn ('  a word below zero: ' + E); end

// A Double is eight bytes, IEEE 754, least significant first.  1.0 is
// 0x3FF0000000000000, so the last two bytes written are 240 and 63.
var D := Buffer (8);
D.PutDouble (0, 1.0);
Show ('PutDouble 1.0 bytes', Str (D[0]) + ', ' + Str (D[6]) + ', ' + Str (D[7]));
D.PutDouble (0, -0.1);
Show ('PutDouble -0.1 round trip', D.GetDouble (0));

// An Integer widens, as it does everywhere a Double is wanted.
D.PutDouble (0, 12);
Show ('an Integer widens', D.GetDouble (0));

// GetText cuts a span of bytes out as text, which is what Append could not
// undo.  A one-byte span is a String of one character and not a Char.
var T := Buffer ();
T.Append ('A24B');
T.Append (Char (0));
T.Append ('tail');
Show ('GetText (0, 4)', T.GetText (0, 4));
Show ('GetText (5, 4)', T.GetText (5, 4));
Show ('GetText (0, 0)', '[' + T.GetText (0, 0) + ']');
Show ('a one-byte span is a String', T.GetText (0, 1) is String);

// ... and it answers a zero byte, where Text refuses the whole buffer.
Show ('a zero byte comes back', Length (T.GetText (4, 1)));
try WriteLn (T.Text); except on E : String do WriteLn ('  Text: ' + E); end

try WriteLn (T.GetText (6, 4)); except on E : String do WriteLn ('  nine bytes, four at 6: ' + E); end
try WriteLn (T.GetText (0, -1)); except on E : String do WriteLn ('  a negative length: ' + E); end

// The offset message names the last offset a value of that width may start at:
// Length - 1 for a byte, Length - 4 for an Integer or a word, Length - 8 for a
// Double.
var E4 := Buffer ();
try WriteLn (E4[0]);      except on E : String do WriteLn ('  empty, a byte: ' + E); end
try WriteLn (I.GetInt (1)); except on E : String do WriteLn ('  four bytes, an Integer at 1: ' + E); end
try WriteLn (I[9]);       except on E : String do WriteLn ('  four bytes, a byte at 9: ' + E); end
try WriteLn (D.GetDouble (1)); except on E : String do WriteLn ('  eight bytes, a Double at 1: ' + E); end
try WriteLn (I.GetDouble (0)); except on E : String do WriteLn ('  four bytes, a Double at 0: ' + E); end
```

```console
$ algc conformance/0176-a-buffers-bytes.a24
Length of one e-acute = 2
  its bytes = 195, 169
Append renders = n=12.5true[1, 2]
Append Char(0) Length = 1
  the byte = 0
  Text: A Buffer holding a zero byte has no Text.
S[0] = 65
after S[0] := 67 = CB
  256: A byte must be in 0..255.
  -1: A byte must be in 0..255.
PutInt 1 bytes = 1, 0, 0, 0
PutInt -1 round trip = -1
PutWord max bytes = 255, 255, 255, 255
GetWord = 4294967295
GetInt of those bytes = -1
  a word too large: A word must be in 0..4294967295.
  a word below zero: A word must be in 0..4294967295.
PutDouble 1.0 bytes = 0, 240, 63
PutDouble -0.1 round trip = -0.1
an Integer widens = 12.0
GetText (0, 4) = A24B
GetText (5, 4) = tail
GetText (0, 0) = []
a one-byte span is a String = true
a zero byte comes back = 1
  Text: A Buffer holding a zero byte has no Text.
  nine bytes, four at 6: Offset 6 out of range 0..5.
  a negative length: A GetText length cannot be negative.
  empty, a byte: Offset 0 out of range 0..-1.
  four bytes, an Integer at 1: Offset 1 out of range 0..0.
  four bytes, a byte at 9: Offset 9 out of range 0..3.
  eight bytes, a Double at 1: Offset 1 out of range 0..0.
  four bytes, a Double at 0: Offset 0 out of range 0..-4.
```

##### conformance/0227-a-buffer-holds-a-single.a24

```algol24
// Four bytes of IEEE 754 binary32, which is the format at the boundary with C.
var B := Buffer ();
B.Resize (16);

B.PutSingle (0, 1.0);
B.PutSingle (4, -0.1);

// The recorded bit patterns: 1.0 is 00 00 80 3F and -0.1 is CD CC CC BD.
for var I := 0; I < 8; I := I + 1 do Write (Str (B[I]) + ' ');
WriteLn ('');

// GetSingle is exact, because every binary32 is a Double.
WriteLn (B.GetSingle (0));

// PutSingle is not, because four bytes cannot hold a Double.  This is the one
// place in the language that rounds, and 0.1 is what it shows.
B.PutSingle (8, 0.1);
WriteLn (B.GetSingle (8));
WriteLn (B.GetSingle (4));

// An Integer widens first, as at any assignment context.
B.PutSingle (12, 3);
WriteLn (B.GetSingle (12));

// Infinity and NaN pass through: they are exactly representable in binary32,
// so they are not out of range.
B.PutSingle (0, 1.0 / 0.0);
WriteLn (B.GetSingle (0));

// A finite value too SMALL becomes zero, which is the precision loss the
// rounding does anyway.
B.PutSingle (0, 1.0E-60);
WriteLn (B.GetSingle (0));

// A finite value too LARGE is refused, because Infinity would be a change of
// kind rather than a loss of precision.
try B.PutSingle (0, 1.0E39);
except on E : String do WriteLn ('  ' + E); end

// The offsets are PutWord's: four bytes, so the last one a single may start
// at is Length - 4.
B.PutSingle (12, 2.5);
WriteLn (B.GetSingle (12));

try B.PutSingle (13, 1.0);
except on E : String do WriteLn ('  ' + E); end

try WriteLn (B.GetSingle (13));
except on E : String do WriteLn ('  ' + E); end

try B.PutSingle (0, 'text');
except on E : String do WriteLn ('  ' + E); end
```

```console
$ algc conformance/0227-a-buffer-holds-a-single.a24
0 0 128 63 205 204 204 189 
1.0
0.10000000149011612
-0.10000000149011612
3.0
Infinity
0.0
  Double 1.0E39 is too large to use here.
2.5
  Offset 13 out of range 0..12.
  Offset 13 out of range 0..12.
  PutSingle takes a Double.
```

**[RT-023]**  A `Buffer` has an **explicit lifetime**. `Buffer ()` is empty and
`Buffer (N)` is `N` zero bytes; a negative size is `A Buffer's size cannot be
negative.` `Resize (N)` sets the length, truncating or extending with zero
bytes, and `Free ()` releases the bytes.

Every member of a freed Buffer is `That Buffer has been freed.` — except `Free`
itself, which is a no-op the second time.

`Str` of a Buffer is `Buffer(N)`, or `Buffer(freed)`.

**`Free` is the one member a freed Buffer still accepts**, which is the
bargain `Close` makes for a file [RT-024]: a handler can release on the way out
without knowing how far the program got.

**Its size, never its contents and never its capacity.** Capacity is a
function of allocation history, so printing it would make output depend on how a
buffer happened to grow — the non-determinism the fixed-point check exists to
catch. Contents are left out for a plainer reason: a compiler's Buffer holds
700 KB of bytes that may not be text.

**An address does not outlive the bytes** [TYP-017]. `Resize` may move them
and `Free` ends them.

    conformance  0177-a-buffers-lifetime.a24

**[RT-036]**  A `Buffer` reaches a file **whole**. `Load (Name)` replaces its
bytes with the named file's, and `Save (Name)` writes its bytes to the named
file, replacing whatever was there. A name that is not text is
`A file name must be a String.`, as it is for a `TextFile` [RT-024].

| | |
| --- | --- |
| `Load (Name)` | the file's bytes become the Buffer's |
| `Save (Name)` | the Buffer's bytes become the file's |

A file that cannot be opened is `Load failed: cannot open 'name'.` or
`Save failed: cannot open 'name'.`, in the voice a `TextFile` uses [RT-024]; a
read that fails part way through is `Load failed: cannot read 'name'.` and a
write that does is `Save failed: cannot write 'name'.`

**Bytes, not lines, and not text.** A `TextFile` reads and writes lines of text
[RT-024], which is the whole of what it is for and leaves a program no way to
put a byte in a file or take one out — so an image, a record, a sound, a sprite
sheet could be *held* by this language and never stored by it. These two
members are that gap closed, and they are on a `Buffer` because a Buffer is
where bytes live.

**`Load` REPLACES rather than appends**, so loading an empty file empties the
Buffer. Appending is what `Append` is for, and a member that did both depending
on what was already there would be the worst of the two.

**The whole file in one call, because a Buffer holds all of it.** A position, a
record size and a partial read are three pieces of state a Buffer has not got,
and the program that wants them has `TextFile` for text and the foreign
function interface for anything else [FUN-014].

**A `Save` reports at the close as well as at the write**, because a buffered
write succeeds for bytes that never reach the disk. Both failures are
`cannot write`, since from the program's side they are one fact.

##### conformance/0226-a-buffer-reaches-a-file.a24

```algol24
// Bytes out and bytes back, including the ones no text form survives.
var Out := Buffer ();

Out.Append ('A24B');
Out.Append ('....');
Out.PutInt (4, 1234567);
Out.Append (Char (0));
Out.Append ('tail');

WriteLn ('wrote ' + Str (Out.Length) + ' bytes');
Out.Save ('t-image.bin');

var Back := Buffer ();
Back.Load ('t-image.bin');

WriteLn ('read  ' + Str (Back.Length) + ' bytes');
WriteLn ('magic ' + Back.GetText (0, 4));
WriteLn ('int   ' + Str (Back.GetInt (4)));
WriteLn ('zero  ' + Str (Back[8]));
WriteLn ('tail  ' + Back.GetText (9, 4));

// Load replaces: an empty file empties the Buffer.
var None := Buffer ();
None.Save ('t-empty.bin');

Back.Load ('t-empty.bin');
WriteLn ('after an empty file ' + Str (Back.Length) + ' ' + Str (Back.IsEmpty));

// Save replaces too, rather than appending to what was there.
Out.Save ('t-image.bin');
Out.Save ('t-image.bin');
Back.Load ('t-image.bin');
WriteLn ('twice saved ' + Str (Back.Length) + ' bytes');

// The refusals.
try Back.Load ('t-missing.bin');
except on E : String do WriteLn ('  ' + E); end

try Back.Save ('t-nowhere/t.bin');
except on E : String do WriteLn ('  ' + E); end

try Back.Load (7);
except on E : String do WriteLn ('  ' + E); end

// Tidied up through the file member that deletes.
var Scratch := TextFile ();
Scratch.Assign ('t-image.bin'); Scratch.Erase ();
Scratch.Assign ('t-empty.bin'); Scratch.Erase ();
```

```console
$ algc conformance/0226-a-buffer-reaches-a-file.a24
wrote 13 bytes
read  13 bytes
magic A24B
int   1234567
zero  0
tail  tail
after an empty file 0 true
twice saved 13 bytes
  Load failed: cannot open 't-missing.bin'.
  Save failed: cannot open 't-nowhere/t.bin'.
  A file name must be a String.
```

**[RT-037]**  `Coroutine (Body)` answers an **execution of its own** over any
callable [FUN-011], and nothing of it runs until the first `Resume`.

| | |
| --- | --- |
| `C.Resume ()` | runs it until its next `Yield` or its end, and answers **whether it gave way** rather than finished |
| `C.Current` | what its last `Yield` handed over, and `nil` once it is done |
| `C.Done` | whether its body has ended, by returning or by `Close` |
| `C.Close ()` | ends a suspended one, by the unwind [RT-039] describes; answers whether it was closed here, so `false` where it had already finished |

**It has its own stack, which is the whole of what it is for.** A `Yield` may be
written **several frames below** the `Resume`, in subprograms that know nothing
about coroutines and carry no state of their own, and the resume continues
inside the one that gave way with every local of every frame between them
intact. That is what a generator cannot do, and why this is not one.

**Its own stack is its own against whatever the resumer does next.** Between one
turn and the next the resumer may recurse as deeply as it likes, declare what it
likes and suspend coroutines of its own, and the suspended execution is
untouched by all of it — its frames, its locals and the scope its declarations
land in are its own, not a region of the program's that the program may reach
again. `conformance/0258` is that case, and it is the one a shared stack passes
right up until the resumer calls something.

```algol24
procedure Give (Where : String);
begin
    if Yield (Where) then WriteLn ('  gave way from ' + Where);
end

function Outer (N : Integer) : Integer;
begin
    var Mine := N - 1;

    Give ('Outer');

    Exit Inner (N) + Mine;        // Inner gives way again, deeper
end
```

`Resume` on a coroutine that is already running is
`A coroutine cannot resume itself.`, and `Close` on one is
`A coroutine cannot close itself.`

**And it is as large as the main execution's**, so a recursion keeps its depth
when it moves inside a coroutine. That is the portable statement and the only
one: the language promises **no particular depth** anywhere, a processor being
free to run out where it runs out, and the figure differs between processors by
an order of magnitude. What it promises is that moving a call tree into an
execution of its own is not what makes it run out — which matters because
[RT-037] is level 1, and putting a body inside a `Coroutine` is the move it
asks a program to make.

⚠️ **A coroutine's stack was an eighth of the main one until v0.7.1.** A walk
that ran 738 frames deep in the tree walker managed 90 inside a coroutine, so
code that worked ran out of stack on being moved — silently, since an overflow
faults rather than raising. Reported by `algol24-library` as H-4.

**A raise out of the body is carried to the resumer, not jumped.** An uncaught
raise inside a coroutine arrives at its own floor, is recorded, and is raised
again by `Resume` on the resumer's stack — so a handler around the `Resume`
catches it as though the raise had happened there. A `goto` out of a coroutine
is impossible for the reason [STM-024] gives, a label being scoped to its own
subprogram.

**A coroutine collected while suspended does not run its cleanups.** Nothing of
the program's may run inside a collection — it would raise, allocate or give way
— so an abandoned execution's stack is simply released. A program that wants its
cleanups run calls `Close`, which is what `Close` is for.

**A coroutine is available only in a build that has a stack switch**, which is
[INI-008]'s arrangement for a foreign call applied to this. Giving way means
setting one execution's stack aside and taking up another's, and that is
written per calling convention rather than portably:

| build | `Coroutine (Body)` |
| --- | --- |
| with a switch | answers an execution of its own |
| without | refused at the call: `Coroutines are not available in this build.` |

**Only the constructor is conditional.** `V is Coroutine` is false for anything
that is not one and answers in every build, as `is Pointer` does [TYP-017];
`Yield ()` outside a coroutine answers `false` by [RT-038] and needs no switch
to do it. So a program may ask for one, take the refusal and do its work
another way — the refusal is an ordinary runtime error and a handler catches it
[STM-020].

**The corpus runs a build that has one**, which is the opposite of
[INI-008]'s arrangement and for the same reason: there the default build is the
one without, and here every platform the corpus runs on has a switch. So
`conformance/0255`–`0260` describe a build with coroutines and nothing in the
corpus describes one without.

##### conformance/0255-a-coroutine-gives-way-from-deep-in-a-call-tree.a24

```algol24
// RT-037: a coroutine is an execution of its own, so a Yield several frames
// BELOW the Resume comes back to where it stopped with every local between
// them intact.  Give, Leaf, Inner and Outer know nothing about coroutines and
// carry no state of their own -- which is what a generator cannot do.
procedure Give (Where : String);
begin
    if Yield (Where) then WriteLn ('  gave way from ' + Where);
end

function Leaf (N : Integer) : Integer;
begin
    var Mine := N * 7;

    Give ('Leaf');

    Exit Mine + N;
end

function Inner (N : Integer) : Integer;
begin
    var Mine := N + 100;

    Give ('Inner');

    Exit Leaf (N) + Mine;
end

function Outer (N : Integer) : Integer;
begin
    var Mine := N - 1;

    Give ('Outer');

    Exit Inner (N) + Mine;
end

var Answer := 0;

procedure Body ();
begin
    Answer := Outer (5);
end

// Nothing of it runs until the first Resume.
var C := Coroutine (Body);
WriteLn ('before any resume: Done = ' + Str (C.Done) + ', Answer = ' + Str (Answer));

var Turns := 0;

while C.Resume () do
begin
    Turns := Turns + 1;

    WriteLn ('turn ' + Str (Turns) + ', Current = ' + Str (C.Current));
end

WriteLn ('Done = ' + Str (C.Done) + ', turns = ' + Str (Turns));
WriteLn ('Answer = ' + Str (Answer) + ', Current = ' + Str (C.Current));
```

```console
$ algc conformance/0255-a-coroutine-gives-way-from-deep-in-a-call-tree.a24
before any resume: Done = false, Answer = 0
turn 1, Current = Outer
  gave way from Outer
turn 2, Current = Inner
  gave way from Inner
turn 3, Current = Leaf
  gave way from Leaf
Done = true, turns = 3
Answer = 149, Current = nil
```

##### conformance/0258-a-coroutine-keeps-its-stack-across-the-resumers-work.a24

```algol24
// RT-037: an execution of its own means its own stack, and the test of that
// is a RESUMER that does deep work of its own between the turns.  Sharing one
// set of stacks is invisible until it does: the coroutine's frames sit above
// the resumer's, so the two meet only when the resumer calls something.
function Four (N : Integer) : Integer;
begin
    var Mine := N * 10;

    Yield ('deep');

    Exit Mine + N;
end

function Three (N : Integer) : Integer;
begin
    var Mine := N + 100;

    Exit Four (N) + Mine;
end

function Two (N : Integer) : Integer;
begin
    var Mine := N + 1000;

    Exit Three (N) + Mine;
end

var Answer := 0;

procedure Body ();
begin
    Answer := Two (7);
end

// The resumer's own recursion, deeper than the coroutine's and run between its
// turns.
function Busy (N : Integer) : Integer;
begin
    if N = 0 then Exit 0;

    var Mine := N;

    Exit Mine + Busy (N - 1);
end

var C := Coroutine (Body);

WriteLn ('gave way: ' + Str (C.Resume ()) + ', Current = ' + Str (C.Current));
WriteLn ('the resumer counted: ' + Str (Busy (40)));

// Its own scope too: a declaration made between the turns belongs to the
// program, not to whatever the coroutine was in the middle of.
var After := 'the program''s own';

WriteLn ('again: ' + Str (C.Resume ()));
WriteLn ('Answer = ' + Str (Answer) + ', ' + After);

// And a second coroutine makes its own, rather than taking over the first's.
var D := Coroutine (Body);

D.Resume ();

WriteLn ('two suspended at once, ' + After);
WriteLn ('D done: ' + Str (D.Done) + ', C done: ' + Str (C.Done));
```

```console
$ algc conformance/0258-a-coroutine-keeps-its-stack-across-the-resumers-work.a24
gave way: true, Current = deep
the resumer counted: 820
again: false
Answer = 1191, the program's own
two suspended at once, the program's own
D done: false, C done: true
```

**And the TEXT it is in the middle of is its own too**, which is less obvious
than its stack and fails more quietly. A `Str` of a collection whose element
renders through a `ToString` that gives way leaves a **partial render** live
across the resumer's next safe point; the block repeated `+` is extending is a
single slot two executions would otherwise ping-pong; and a number renders into
buffers handed out in rotation. Each is the suspended execution's own.
`conformance/0260` is the case, and each piece was seen to fail without it —
an empty render, and a thousand megabytes of text where three hundred
kilobytes do.

##### conformance/0260-a-coroutine-keeps-the-text-it-is-in-the-middle-of.a24

```algol24
// The text an execution is in the middle of is ITS OWN: a render it has not
// finished, the block repeated `+` is extending, and the buffers a number
// renders into.  A coroutine suspended inside Str holds all three while the
// other side renders and reaches a safe point.
class Chatty;
var
    Tag : String;

begin
    constructor Init (Tag : String);
    begin
        this.Tag := Tag;
    end

    /// Gives way from inside the render, which is where a partial one is live.
    function ToString () : String;
    begin
        Yield (Tag);

        Exit '<' + Tag + '>';
    end
end

var Built := '';

procedure Body ();
begin
    // A render of a collection, suspended part way through building it.
    var Rendered := Str ([Chatty ('one'), Chatty ('two'), Chatty ('three')]);

    // And a string built by repeated `+`, which extends the block concat last
    // wrote -- the slot the other side is using between every turn.
    for var I : Integer := 1; I <= 4; I := I + 1 do
        Built := Built + 'a' + Str (I);

    WriteLn ('rendered: ' + Rendered);
end

var C := Coroutine (Body);
var Turns := 0;

while C.Resume () do
begin
    Turns := Turns + 1;

    // FOUR numbers, which is what wraps the scratch ring, and a string of its
    // own extending the same tail slot.
    var Mine := Str (Turns) + '/' + Str (Turns * 2) + '/'
              + Str (Turns * 3) + '/' + Str (Turns * 4);

    WriteLn ('turn ' + Mine + ' while it holds ' + Str (C.Current));

    // A safe point, where a shared render list would be released under it.
    Collect ();
end

WriteLn ('turns: ' + Str (Turns));
WriteLn ('built: ' + Built);
```

```console
$ algc conformance/0260-a-coroutine-keeps-the-text-it-is-in-the-middle-of.a24
turn 1/2/3/4 while it holds one
turn 2/4/6/8 while it holds two
turn 3/6/9/12 while it holds three
rendered: [<one>, <two>, <three>]
turns: 3
built: a1a2a3a4
```

**And it is alive while it runs, however it is held.** While a coroutine runs,
its resumer's locals are reachable only through it, and a coroutine held by
nothing but those locals is a cycle nothing outside reaches. Until v0.9.0 a
collection inside such a coroutine released it and unmapped the stack it was
running on: `The program faulted.` on the machine and compiled, from a block
that resumes one or a loop that makes many. `algol24.com` found it.

    conformance  0275-a-running-coroutine-is-alive.a24

##### conformance/0275-a-running-coroutine-is-alive.a24

```algol24
// RT-037: a coroutine is alive while it runs, however the program holds it.
// Its resumer's locals are reachable only through it while it runs, and here
// those locals are all that hold it -- so a collection inside it released it
// and unmapped the stack it was running on: `The program faulted.` on the
// machine and compiled.  Found by algol24.com at v0.8.12.

procedure Inner ();
begin
    Collect ();
    Yield (2);
end

procedure Outer ();
begin
    var Mid := ['mid ' + Str (1)];
    var I := Coroutine (Inner);

    // One coroutine resuming another: each resumer's record is held by the
    // coroutine it resumed, so the whole chain has to be marked.
    I.Resume ();
    WriteLn (Mid);
    Collect ();
    Yield (1);
end

procedure Run ();
begin
    var Top := ['top ' + Str (1)];
    var O := Coroutine (Outer);

    O.Resume ();
    WriteLn (Top);
    WriteLn ('Current = ' + Str (O.Current));
end

Run ();

// And one held by nothing at all once it gives way.
procedure Body (); begin Collect (); Yield (3); end

WriteLn (Coroutine (Body).Resume ());
WriteLn ('done');
```

```console
$ algc conformance/0275-a-running-coroutine-is-alive.a24
[mid 1]
[top 1]
Current = 1
true
done
```

**[RT-038]**  `Yield ()` and `Yield (V)` give way to whoever resumed this
execution, and **answer whether there was one**: `true` where it gave way and
`false` where nothing had resumed it. `Yield (V)` sets `Current` to `V`; a bare
`Yield ()` sets it to `nil`.

**The answer is the point, and it is per call site rather than global.** The
question is not *is there a scheduler* but *am I, here, on something that can
give way* — and those differ in the case that decides it. A waiting verb reached
from inside a coroutine and from the main program in one run of one program must
give way in the first and sleep in the second, and a global predicate answers one
thing for both:

```algol24
var Until := clock () + Ms / 1000.0;

if Yield () then while clock () < Until do Yield ();
else Nap (Ms);
```

`clock ()` answers **seconds** [RT-012], which is why a deadline in
milliseconds divides.

**It needs no import and reserves nothing.** `Yield (V)` hands a value over and
what a resumer makes of `Current` is the resumer's business — this rule says
only that it is handed over.

##### conformance/0256-yield-answers-whether-it-gave-way.a24

```algol24
// RT-038: Yield answers whether it GAVE WAY, which is a question about this
// call site rather than about the program -- and that is what lets a waiting
// verb ask without importing anything.
procedure Waits (Named : String);
begin
    if Yield () then WriteLn ('  ' + Named + ' gave way');
    else WriteLn ('  ' + Named + ' had no resumer, so it did the other thing');
end

// From the main program there is no resumer.
Waits ('the main program');

// From inside a coroutine there is one, at the same call site.
procedure Body ();
begin
    Waits ('the coroutine');
    Waits ('the coroutine again');
end

var C := Coroutine (Body);

while C.Resume () do WriteLn ('resumed, Current = ' + Str (C.Current));

WriteLn ('done = ' + Str (C.Done));

// Yield (V) sets Current; a bare Yield () sets it to nil.
procedure Sends ();
begin
    Yield ('a value');
    Yield ();
end

var D := Coroutine (Sends);

D.Resume ();
WriteLn ('after Yield (V):  ' + Str (D.Current));
D.Resume ();
WriteLn ('after bare Yield: ' + Str (D.Current));
```

```console
$ algc conformance/0256-yield-answers-whether-it-gave-way.a24
  the main program had no resumer, so it did the other thing
resumed, Current = nil
  the coroutine gave way
resumed, Current = nil
  the coroutine again gave way
done = true
after Yield (V):  a value
after bare Yield: nil
```

**[RT-039]**  `C.Close ()` ends a **suspended** coroutine by resuming it with
its `Yield` **unwinding** instead of answering. Every `finally` between that
`Yield` and the body runs, innermost first, and **no handler matches the
unwind** — not a typed `except` arm, not a catch-all [STM-019]. It answers
whether it was closed here, so `false` where the body had already ended: a
close is safe to repeat and safe on a coroutine that ran to its end. One never
resumed has nothing on its stack and is closed without running anything.

**It is not a raise, which is why it is a rule of its own.** [STM-020] makes a
runtime error catchable and [STM-017] and [STM-018] select a handler with no
notion of something unselectable. This is the one unwind a program may clean
up after and may not catch — and `Close` does not raise at whoever called it:
the unwind stops at the body, the coroutine is `Done`, and the program goes on
from the `Close`.

**A cleanup may still raise, and that raise REPLACES the close** as it
replaces anything else leaving [STM-025] — so it surfaces at whoever called
`Close`, where a handler around it takes it in the ordinary way.

**A `Yield` inside a cleanup the close is running** is
`A coroutine cannot yield while closing.` There is nothing to give way to: the
close is already on its way out, and answering would leave the execution
suspended part way through its own cleanups while `Close` reported success.

##### conformance/0257-closing-a-coroutine.a24

```algol24
// RT-039: Close resumes a suspended coroutine with its Yield unwinding, so
// every `finally` between that Yield and the body runs, innermost first, and
// no handler matches the unwind -- not a typed arm, not a catch-all.
procedure Deep (N : Integer);
begin
    if N = 0 then
    begin
        Yield ();

        Exit;
    end

    try
        Deep (N - 1);
    except
        on e : String do WriteLn ('  a typed arm took it at ' + Str (N));
        WriteLn ('  THE CATCH-ALL TOOK IT at ' + Str (N));
    finally
        WriteLn ('  cleanup at ' + Str (N));
    end
end

procedure Body ();
begin
    Deep (3);

    WriteLn ('  the body ran to its end');
end

var C := Coroutine (Body);

WriteLn ('gave way: ' + Str (C.Resume ()));
WriteLn ('closed: '   + Str (C.Close ()));
WriteLn ('done: '     + Str (C.Done));

// Answers false where the body had already ended, so closing twice is not an
// error.
WriteLn ('closed again: ' + Str (C.Close ()));

// One never resumed has nothing on its stack and runs nothing.
var Fresh := Coroutine (Body);

WriteLn ('closed a fresh one: ' + Str (Fresh.Close ()));

// The same cleanups on the ordinary way out, where the body ends by itself.
var D := Coroutine (Body);

while D.Resume () do WriteLn ('turn');

WriteLn ('done: ' + Str (D.Done));

// A raise in a cleanup REPLACES the close [STM-025], so it surfaces at
// whoever called Close.
procedure Objects ();
begin
    try
        Yield ();
    finally
        raise 'the cleanup had something to say';
    end
end

var E := Coroutine (Objects);

E.Resume ();

try
    E.Close ();
except
    on e : String do WriteLn ('Close raised: ' + e);
end

// And a Yield inside a cleanup the close is running has nothing to give way
// to.
procedure Gives ();
begin
    try
        Yield ();
    finally
        Yield ();
    end
end

var G := Coroutine (Gives);

G.Resume ();

try
    G.Close ();
except
    on e : String do WriteLn ('Close raised: ' + e);
end
```

```console
$ algc conformance/0257-closing-a-coroutine.a24
gave way: true
  cleanup at 1
  cleanup at 2
  cleanup at 3
closed: true
done: true
closed again: false
closed a fresh one: true
turn
  cleanup at 1
  cleanup at 2
  cleanup at 3
  the body ran to its end
done: true
Close raised: the cleanup had something to say
Close raised: A coroutine cannot yield while closing.
```

**[RT-040]**  `Handoff (Work)` **parks** anything callable [FUN-011] for a
**carrier** to run, and answers an opaque **handle** — an Integer that is never
0, so a cell holding none cannot name the first thing parked. Parking is the
whole of what a program does with it: a carrier is an operating-system thread,
which the language does not create and cannot see, so what runs the parked work
comes from outside the program.

The table a handle names is a **collector root**. A parked body is reachable
from no variable — the only thing holding it is an integer somewhere outside the
language — so nothing else could keep it alive, and a program may park work and
let a carrier take it much later.

**Whether a carrier can run the work is the processor's answer and not the
language's.** Parking answers alike everywhere; running needs per-carrier
execution state, and a processor without it refuses by name rather than
corrupting the execution already in progress, as a build without a stack switch
refuses a coroutine [INI-008]. No program can provoke that difference from
inside the language, a carrier having to come from outside it.

##### conformance/0268-handing-work-off-answers-a-handle.a24

```algol24
// RT-040: parking answers an opaque handle, and a handle is never 0 -- so a
// cell holding none cannot name the first thing parked.  Any callable may be
// parked, a coroutine among them, and each gets a handle of its own.
procedure Work ();
begin
    WriteLn ('never run here: a carrier is what runs it');
end

var First  := Handoff (Work);
var Second := Handoff (Coroutine (Work));

WriteLn ('two handles, neither zero: ', First <> 0, ' ', Second <> 0);
WriteLn ('and they differ: ', First <> Second);
```

```console
$ algc conformance/0268-handing-work-off-answers-a-handle.a24
two handles, neither zero: true true
and they differ: true
```

**[RT-024]**  A `TextFile` is opened in one of three ways, and every member says
what it needed when it does not have it:

| | |
| --- | --- |
| `Assign (Name)` | names the file; a name must be a String |
| `Reset` | opens it for reading |
| `Rewrite` | opens it for writing, emptying it first |
| `Append` | opens it for writing at the end |
| `Close` `Erase` `Rename (Name)` | closes, deletes, renames |

`Eof` and `ReadLn` need it open for reading and `Write`, `WriteLn` and `Flush`
open for writing; otherwise the member fails with `X failed: the file is not
open for reading.` or `… for writing.` Every member but `Close` needs a name,
and without one fails with `X failed: no file has been assigned.` `ReadLn` past
the last line is `ReadLn failed: at end of file.`

The refusals run the other way too: **`Assign`, `Reset`, `Rewrite`, `Append`,
`Erase` and `Rename` all require the file to be closed**, and on an open one
fail with `X failed: the file is already open.` `Close` and the reading and
writing members are the only ones an open file accepts.

`Rename` renames the file **and the handle**: the name it was given is the name
the handle then has. `Str` of a `TextFile` is `TextFile('name')`, or
`TextFile()` before an `Assign`.

**`Eof` is TRUE on a file open for writing**, as it is in Turbo Pascal: the
position on an output file is always the end. It is a *position* query rather
than a report of a failed read, which is why a file open for reading keeps one
line of lookahead — `Eof` must answer *at* the end, which a line reader cannot
know without having looked.

**Every failure names the member that failed**, in one shape: the member, a
colon, and what it needed. That is what makes the messages worth quoting here —
there is one sentence pattern rather than eleven.

**`Close` on a file that is not open is not an error**, for the reason
`Free`'s second call is not [RT-023].

What `ReadLn` treats as a line is [RT-016], which is the scanner's rule
[SRC-006] rather than a second one.

    conformance  0178-a-text-files-state.a24

**[RT-028]**  `Str` takes a **precision** as well. `Str (X, Decimals)` renders
a Double with exactly that many places, and `Str (X, Width, Decimals)` does the
same right-aligned in `Width`. One native answering three counts, as `Pos`
answers two [RT-005], rather than an overload [FUN-013].

| | |
| --- | --- |
| `Str (1.5, 3)` | `1.500` |
| `Str (2.5, 0)` | `2` |
| `Str (1.0E16, 2)` | `10000000000000000.00` |
| `Str (1234.5, 10, 2)` | `'   1234.50'` |

**Exactly that many places, and never exponent form.** That is the whole point
of the form. A fixed-decimal rendering of `1.0E16` is seventeen digits and a
fraction, which is long and correct; one that answered `1.0E` would be useless.
A caller who wants the short round-tripping form already has one-argument `Str`
[RT-006].

**A trailing zero survives, because it is text.** `Str (1.5, 3)` is `1.500`,
and that is the half arithmetic cannot do: `1.500` is not a Double distinct
from `1.5`, so no amount of rounding before rendering can produce it.

**Correctly rounded from the VALUE, not from a rendering of it.**
`Str (2.675, 2)` is `2.67`, because 2.675 is held as 2.6749999999999998 and the
midpoint is above the value. Text surgery on `'2.675'` cannot know that — the
digit that would say so has already been discarded — and `Round (X * 100) / 100`
cannot either, because the multiplication introduces an error of its own.

**A true tie goes to the even neighbour.** `Str (0.125, 2)` is `0.12` and
`Str (0.375, 2)` is `0.38`; both are exactly representable, so both are real
ties. Ties to even is what IEEE 754 does for every arithmetic result, and what
does not accumulate a bias over a column of them. A formatter rounding half away
from zero would disagree with the arithmetic that produced its argument.

**`Decimals` of zero yields no point.** `Str (2.5, 0)` is `2`, not `2.`

**`Width` right-aligns with spaces and never truncates.** A result wider than
`Width` overflows the field instead: breaking a column is a cosmetic fault and
truncating a number is a lie.

**`NaN` and the infinities render as the words** one-argument `Str` gives them —
`NaN`, `Infinity`, `-Infinity` — padded to `Width`, and never as digits. A
negative zero keeps its sign, as it does with one argument: `Str (-0.0, 2)` is
`-0.00`.

**A Double, not an Integer.** `Str (5, 2)` is refused with `Str with decimals
takes a Double.` Two arguments would otherwise mean a precision for one type and
a width for another — one arity meaning different things by argument type, which
is what [ERR-010] exists to warn about. An Integer is already exact and has no
precision to ask for.

A negative `Decimals` is `Decimals cannot be negative.`, and a negative `Width`
is `A width cannot be negative.`

##### conformance/0199-str-with-a-precision.a24

```algol24
// RT-028: exactly that many places, and never exponent form.
WriteLn (Str (1.5, 3));
WriteLn (Str (2.5, 0));
WriteLn (Str (1.0E16, 2));

// Correctly rounded from the VALUE.  2.675 is held as 2.6749999999999998, so
// two places is 2.67 -- which surgery on the text '2.675' cannot know, and
// which Round (X * 100) / 100 gets wrong the other way.
WriteLn (Str (2.675, 2));
WriteLn (Str (1.005, 2));
WriteLn (Str (8.835, 2));
WriteLn (Str (0.00001234, 2));

// A true tie goes to the even neighbour.  Both of these are exactly
// representable, so both are real ties.
WriteLn (Str (0.125, 2));
WriteLn (Str (0.375, 2));

// Width right-aligns, and overflows rather than truncating.
WriteLn ('[' + Str (1234.5, 10, 2) + ']');
WriteLn ('[' + Str (1234.5, 4, 2) + ']');
WriteLn ('[' + Str (1.5, 8, 0) + ']');

// The specials render as the words, padded.
WriteLn ('[' + Str (0.0 / 0.0, 6, 2) + ']');
WriteLn ('[' + Str (1.0 / 0.0, 10, 2) + ']');
WriteLn ('[' + Str (-1.0 / 0.0, 2, 2) + ']');

// A negative zero keeps its sign, as it does with one argument.
WriteLn (Str (-0.0, 2));

// One argument is untouched: the shortest form that round-trips.
WriteLn (Str (2.675));

try WriteLn (Str (5, 2));       except on E : String do WriteLn ('  an Integer: ' + E); end
try WriteLn (Str (1.5, -1));    except on E : String do WriteLn ('  decimals: ' + E); end
try WriteLn (Str (1.5, -1, 2)); except on E : String do WriteLn ('  width: ' + E); end
try WriteLn (Str (1.5, 2, 3, 4)); except on E : String do WriteLn ('  four: ' + E); end
```

```console
$ algc conformance/0199-str-with-a-precision.a24
1.500
2
10000000000000000.00
2.67
1.00
8.84
0.00
0.12
0.38
[   1234.50]
[1234.50]
[       2]
[   NaN]
[  Infinity]
[-Infinity]
-0.00
2.675
  an Integer: Str with decimals takes a Double.
  decimals: Decimals cannot be negative.
  width: A width cannot be negative.
  four: Expected 1, 2 or 3 arguments but got 4.
```

**[RT-027]**  A subprogram may be declared with a **built-in's name**. It takes
over the **argument counts it declares**, and the built-in keeps the rest.

```
function Length (A : Integer, B : Integer) : Integer; begin Exit A + B; end

Length (3, 4);      // the declaration's, which took two
Length ('abc');     // the built-in's, which still has one
```

**The count is all a built-in can be selected on**, and this rule follows from
that rather than choosing it. A built-in's parameters are not declared in this
language at all — they exist only as a count [RT-001], which is the same fact
that leaves it no named parameters [EXP-013]. There are no declared types for a
selection pass to match, so a built-in cannot be a candidate the way a
subprogram is, and the only question it can answer is how many arguments it
takes.

**A declared count is taken over entirely.** Where a declaration claims a count,
the built-in is not reached at that count even for arguments the declaration does
not fit — that is *No matching signature for <name>.* [EXP-014] and not a
reason to fall through. Otherwise a wrong call would silently reach a different
subprogram than the one written, which is the failure this rule exists to avoid.

**Anything that is not a subprogram takes the name entire.** A class, an object,
a variable or an enumeration of a built-in's name replaces it, because none of
them has an argument count to share the name by.

**The qualified spelling always reaches the built-in** [MOD-011]. `System.Length`
is the built-in whatever has been declared, which is what makes taking a name
over safe: nothing is put out of reach.

##### conformance/0187-declaring-a-builtins-name.a24

```algol24
function Length (A : Integer, B : Integer) : Integer;
begin
    Exit A + B;
end

// The declaration took two arguments; the built-in still answers to one.
WriteLn (Length (3, 4));
WriteLn (Length ('abc'));

// And is still reachable under its qualifier whatever was declared.
WriteLn (System.Length ('abcd'));

// A gathering declaration takes its fixed count and every greater one
// [FUN-005], so the built-in keeps the counts below it.
procedure WriteLn (Tag : String, Level : Integer, Rest : List of String);
begin
    System.Write (Tag);
    System.Write (Str (Level));
    for var Each in Rest do System.Write (Str (Each));
    System.WriteLn ();
end

WriteLn ('n=', 1, 'a', 'b');
WriteLn ('plain');
```

```console
$ algc conformance/0187-declaring-a-builtins-name.a24
7
3
4
n=1ab
plain
```

**[RT-029]**  `Collect()` **requests** that unreachable objects be released,
and answers how many were. An implementation may release none and answer `0`.

**It is a request rather than an instruction, and that is normative.** Whether
a collection is safe depends on where it is asked from, which the language has
no way to express: a value reachable only from the host's own call stack is
invisible to a collector, so an implementation that cannot see all of its roots
must decline rather than release something still in use. Declining is
conformant.

**A program may therefore not depend on the count**, nor on anything being
released. `Collect` changes how much memory a correct program uses and never
what it computes — a program whose output differs with and without it was
already wrong.

**All three processors release, and the rule still permits one not to.** Every
one of them reaches the same collector, whose roots are **precise**: a
module-level variable is a C static whose address the emitter knows, and an
Algol-24 local is registered on a shadow stack where it is declared. So there is
no stack scanning and nothing is guessed at.

⚠️ **The interpreter answered `0` until v0.2.4, and the reason it gave had
stopped being true.** It was *"its live values sit in C locals all through a
recursive evaluator, where no collector can see them"* — correct when written,
and overtaken by the shadow stack: the tree walker is itself a compiled
Algol-24 program, so its evaluator's locals are exactly what the collector
walks. Measured when the refusal was removed: **1,400,104 objects released**
where it had answered 0, with all 275 corpus cases byte-identical to the run
that declined.

**Each processor collects at its own safe point**, and what makes a point safe
is the same in all three — no half-built value held anywhere the collector
cannot see. The machine collects at the top of its dispatch loop; the tree
walker between statements; compiled code wherever the program asks.

    conformance  0203-collect-is-a-request.a24

##### conformance/0203-collect-is-a-request.a24

```algol24
// What a program may rely on is here, and the COUNT is not: one processor
// releases and the other declines, and both are conformant.
var Kept := [1, 2, 3];

for var I : Integer := 0; I < 2000; I := I + 1 do
begin
    var Rubbish := [I, I + 1];

    Rubbish.Add (I);
end

var Released := Collect ();

// An Integer, and never negative.
WriteLn (Released is Integer);
WriteLn (Released >= 0);

// What a collection may never do is change what the program computes.
WriteLn (Kept.Length);
WriteLn (Kept[0] + Kept[2]);

// And asking twice is no more an instruction than asking once.
WriteLn (Collect () >= 0);
```

```console
$ algc conformance/0203-collect-is-a-request.a24
true
true
3
4
true
```

---

## 17. Program initialization and execution

### 17.1 A program

**[INI-001]**  A program is one file. Its top-level statements are executed in
the order they are written, and there is no distinguished entry point — no
`main`, and no statement that begins execution.

##### conformance/0094-program-order.a24

```algol24
WriteLn ('1');

var X := 2;
WriteLn (X);

begin
    WriteLn ('3, from a block in place');
end

// A counted for is a block too [STM-006], so this is deferred compiled for
// the same reason -- and it is the case that matters, because a bare block at
// the top level is rare and a counted loop is ordinary code.
for var I := 1; I <= 2; I := I + 1 do WriteLn ('3.' + Str (I) + ', from a loop in place');

procedure P (); begin WriteLn ('5, when called'); end

WriteLn ('4');
P ();
WriteLn ('6');
```

```console
$ algc conformance/0094-program-order.a24
1
2
3, from a block in place
3.1, from a loop in place
3.2, from a loop in place
4
5, when called
6
```

**[INI-002]**  A **variable or constant** takes effect when its statement is
reached, so a name is undefined above its declaration [DCL-016]. A **function or
class** is visible throughout the file wherever it is written [DCL-006].

A **variable** is still bound when its statement runs, and only a function or
a class is hoisted — `refusals/0033` pins the difference.

    conformance  0122-functions-are-hoisted.a24

### 17.2 Module initialization

**[INI-003]**  A `uses` loads and runs its module **at the point it appears**.
Root statements written between two `uses` clauses therefore run between the two
module bodies:

```
WriteLn ('1 root');          →  1 root
uses Alpha;                  →    Alpha body
WriteLn ('2 root');          →  2 root
uses Gamma;                  →    Gamma body
WriteLn ('3 root');          →  3 root
```

##### conformance/0095-module-init-order.a24

```algol24
// INI-003: a uses loads and runs its module AT THE POINT IT APPEARS, so root
// statements between two uses clauses run between the two module bodies.
WriteLn ('1 root');

uses 'modules/Alpha2';

WriteLn ('2 root');

uses 'modules/Gamma';

WriteLn ('3 root');

// INI-004: a module's imports are initialized before it, so its own body may
// use anything it imported -- and Alpha2 is not run a second time [MOD-003].
uses 'modules/UsesAlpha2';

WriteLn (Reach ());
```

```console
$ algc conformance/0095-module-init-order.a24
1 root
  Alpha body
2 root
  Gamma body
3 root
  UsesAlpha2 body, after its import
alpha
```

**[INI-004]**  A module is initialized once [MOD-003], and its imports are
initialized before it, so a module's own body may use anything it imported.

    conformance  0095-module-init-order.a24

**This follows from [INI-003] rather than needing its own mechanism**: a
module's `uses` clauses stand at the top of its body, so its initializer runs
them before its own statements.

### 17.3 Termination

**[INI-005]**  A program that reaches the end of its statements exits with
status **0**, and **only** such a program does. A run that never began — because
the file could not be read — is a failure and exits non-zero [INI-006].

**No case in `conformance/` covers the second half, and none can.** Every
case is run by handing `algc` a file that exists, so a run that never began is
not reachable from inside the corpus. It is checked by hand:

```
$ bootstrap/algc /no/such/file.a24 ; echo $?
algc: cannot open /no/such/file.a24
70
```

It used to print that line and exit **0**, so the driver reported a failure and
reported success at the same time.

    conformance  0094-program-order.a24

**[INI-006]**  Every failure the language reports exits with status **70** —
an uncaught `raise` [STM-021], and equally a scan, parse, resolution or type
error, which are reported before any statement runs.

##### conformance/0096-exit-status.a24

```algol24
WriteLn ('this program raises');

raise 'boom';
```

```console
$ algc conformance/0096-exit-status.a24
this program raises
Uncaught: boom
exit: 70
```

> **One status for every kind of failure** is deliberate rather than
> unconsidered. A caller wanting to tell a compile error from a runtime one
> reads the diagnostic; the alternative — a second status for failures found
> before execution — buys a little for tooling and costs every existing caller a
> change. What was *not* deliberate was a failure exiting **0**, and that is fixed.

### 17.4 Arguments

**[INI-007]**  A program reads its command line through `ParamCount` and
`ParamStr` [RT-013]. `ParamStr(0)` is the program's own name, and arguments
follow from index 1.

    conformance  0092-environment-builtins.a24

**[INI-008]**  A foreign call [FUN-014] is available only in a build that has
one. Two configurations exist:

| build | `external` |
| --- | --- |
| default | refused at the call: `Foreign calls are not available in this build: 'X' cannot be reached.` |
| with libffi | the call is made |

**The corpus runs the default build**, and this is what decides what it can
test: that an `external` declaration parses, checks and reaches the runtime in
both processors, and that the refusal reads the same either way. What a foreign
call *does* is outside the corpus, because it is outside this specification
[FUN-014].

**Both processors still agree within a build**, which is what the standing
rule asks. The configuration is a property of the runtime the two share, not a
difference between them.

**The default is the one without**, so that the bootstrap needs a C compiler
and nothing else — a claim about how `algc` is obtained from nothing, not about
what a program may link against.

    conformance  0174-a-foreign-call.a24

---

## 18. Errors

### 18.1 Phases

**[ERR-001]**  A program passes through five phases: **scan**, **parse**,
**resolve**, **check**, **run**. The first four complete over the whole program
— its imports included — before any statement is executed.

    conformance  0097-error-phases.a24

**[ERR-002]**  An error in any of the first four phases means **no statement
runs at all**. A program cannot produce output and then fail to compile.

##### conformance/0097-error-phases.a24

```algol24
WriteLn ('this line is never reached');
WriteLn ('nor this one');

var X : Integer := 'text';
```

```console
$ algc conformance/0097-error-phases.a24
[ERROR] conformance/0097-error-phases.a24: Expected Integer, found String.
[ERROR] 4 | var X : Integer := 'text';
[ERROR]   |     ^
Uncaught: Expected Integer, found String.
exit: 70
```

    refusal      0008-declared-type-constrains.a24

**[ERR-003]**  A runtime error occurs during execution. Statements before it
have run and their output stands.

**A runtime error carries no file, line or call stack**, where a parse error
carries all three [ERR-005]. It prints one sentence.

⚠️ **THE DECISION: compiled Algol-24 does not carry source information at run
time, and is not going to.** Carrying it means the emitted C storing a position
before every statement, which is a cost every program pays forever so that a
failing one can be read — and the nearest measured comparison, the collector's
shadow stack, is **+5.8%** for registering a root per block. A program compiled
for speed should not pay for a diagnostic it is not having.

**What a program gets instead is the bytecode machine.** `algvm` runs the same
program and can **disassemble it** — `--list` walks every chunk, `--trace N`
keeps a ring of the last N instructions with the stack pointer, the frame base
and the call depth, and `--watch TEXT` dumps the instant a message is raised,
caught or not. That is the division of labour the machine exists for: the
compiled back end is the fast one, the machine is the one you can see inside,
and a program that fails in a way its output cannot explain is run under the
machine.

**The other two processors are expected to carry a location**, and that they do
not yet is a defect rather than a decision — see
`finished/PROPOSAL-RUNTIME-LOCATION.md`. A tree walker holds a token for every node it
evaluates, and a chunk can carry a line per instruction for nothing until
something fails; neither has the compiled back end's excuse.

⚠️ **So the three reports will not agree, and the harness has to know that.**
`conform.sh` compares the interpreter against the compiled back end, so a
location present in one and absent in the other is a divergence it would report
and should not: it is the same situation as a `[WARN]`, which `render` already
drops from both sides because a diagnostic *about* a program is not output *of*
it. Whatever carries the location must be dropped the same way, or every
runtime-error case in the corpus diverges at once.

##### conformance/0098-runtime-errors-follow-output.a24

```algol24
WriteLn ('this line runs');
WriteLn ('and so does this one');

var L := [1, 2];
WriteLn (L[9]);

WriteLn ('never reached');
```

```console
$ algc conformance/0098-runtime-errors-follow-output.a24
this line runs
and so does this one
Uncaught: Index 9 out of range 0..1.
exit: 70
```

### 18.2 Diagnostics

Diagnostics are part of the observable surface [1.2]; their wording and shape
are specified.

**[ERR-004]**  A **scan** error reads `[line N] Error: <message>` and carries no
source excerpt. Like every error in the first four phases it prevents execution
[ERR-002].

**That is the whole of the requirement.** This rule previously went on to say
the error is "recorded rather than raised: the scanner sets a flag and keeps the
message, and a driver must ask" — which describes how *this* implementation
happens to work, not what an implementation must do. A specification that
mandates a mechanism forbids a better one; what matters is that the error is
reported in the shape above and that no statement runs. The mechanism, and the
hazard that comes with it, are recorded in Annex G, G.1.

    unit         Scan Unrecognized Character Is Recorded

##### conformance/0099-scan-error-shape.a24

```algol24
WriteLn ('never reached');

@
```

```console
$ algc conformance/0099-scan-error-shape.a24
Uncaught: [line 3] Error: Unexpected character: @
exit: 70
```

**[ERR-005]**  A **parse** or **resolution** error prints a three-line excerpt
naming the file, the line and the offending token, and then the message:

```
[ERROR] e.a24: Expect variable name.
[ERROR] 2 | var := 1;
[ERROR]   | ^^^
Uncaught: Expect variable name.
```

⚠️ **The excerpt comes FIRST, and that it used not to was a buffering
artefact.** The excerpt is written to standard output as the front end fails;
the `Uncaught:` sentence is written to the error stream afterwards. Standard
output is block-buffered the moment it is redirected, so the sentence used to
appear first merely because the excerpt was still in a buffer — which also meant
a *program's* own output appeared after the error that stopped it [ERR-003].
Flushing standard output before a diagnostic fixes that and puts these in the
order they are actually written.

⚠️ **A RESOLUTION ERROR PRINTED NO EXCERPT AT ALL UNTIL DEF-38, which made
resolution the only unlocated kind in the language.** A parse error located, a
runtime error located in [ERR-003]'s own second-line shape, and the pass between
them printed its message alone — so a refusal in a program with more than one
candidate site named none of them. Every one of the Resolver's refusals goes
through one funnel now, as the Parser's do.

⚠️ **NO GATE COULD CATCH IT, AND THE CORPUS PINNED IT.** Every fixture in that
family had been transcribed from actual output — which is the advice everywhere
else, copying output beating retyping it — so the recorded answer agreed with
the implementation rather than with this rule, and `spec/spec.sh` checks that a
citation resolves and never that a sentence is true. **Worse, the four cases
that would have shown it were empty programs**: `refusals/0016`, `0017`, `0022`
and `0027` were each one byte, expecting `exit: 0`, so they printed no
diagnostic to compare. All four are resolution errors, and all four carry real
programs now. A case that cannot fail is not a weaker check than a wrong one —
it is no check, and it reads identically to a passing one in every report.

⚠️ **It was reported by `algol24-library` as L-8, by ADOPTING a feature rather
than by reading the design.** `finally`'s jump-out refusal is the Resolver's, so
a diagnostic shipped in v0.6.0 inherited a gap older than itself, and the
project that wrote the first `try … finally` met it on its first run.

##### conformance/0100-parse-error-shape.a24

```algol24
var := 1;
```

```console
$ algc conformance/0100-parse-error-shape.a24
[ERROR] conformance/0100-parse-error-shape.a24: Expect variable name.
[ERROR] 1 | var := 1;
[ERROR]   | ^^^
Uncaught: Expect variable name.
exit: 70
```

**EVERY parse error, with no exception.** One was raised bare for a long time —
`Expect expression!`, from where the recursive descent bottoms out — so it
printed the sentence on stderr and nothing at all on either stream saying where.
That is the error a **semicolon after `end`** produces, which is the most likely
typo in a language of this shape, and the message alone narrows nothing in a
file of any size. A second case pins it, because a rule holding for all but one
of its instances is how that one survived.

    conformance  0214-every-parse-error-is-located.a24

**THE FILE IT NAMES IS THE FILE THE TOKEN CAME FROM**, which for a long time it
was not. A program and the modules it imports are scanned by a scanner each,
and the recorded text was kept in one place keyed by line number alone — so the
name came from the root and the quoted line from whichever file had written that
number last. An error inside an imported unit was reported against the
*program*, over a line the program need not even have:

```
[ERROR] refusals/0199-...a24: Expect ';' after exit value.   <- the program
[ERROR] 12 |     Exit N * 2                                  <- the unit's line 12
```

The program there is three lines long. Both halves point somewhere real and
they are different files, so the reader is sent to an innocent line — which is
where a search starts, and the wrong place to begin it.

    refusals      0199-a-diagnostic-names-the-file-it-came-from.a24

##### refusals/0199-a-diagnostic-names-the-file-it-came-from.a24

```algol24
uses 'conformance/modules/Broken';

WriteLn (Twice (5));
```

```console
$ algc refusals/0199-a-diagnostic-names-the-file-it-came-from.a24
[ERROR] conformance/modules/Broken.a24: Expect ';' after exit value.
[ERROR] 12 |     Exit N * 2
[ERROR]    |              ^
Uncaught: Expect ';' after exit value.
exit: 70
```

##### conformance/0214-every-parse-error-is-located.a24

```algol24
// ERR-005: a parse error prints the message and a three-line excerpt.  This is
// the one that did not -- a semicolon after 'end', which is the most likely
// typo in a Pascal-shaped language and was reported as a bare sentence on
// stderr with nothing on either stream saying where.
begin
    WriteLn (1);
end;
```

```console
$ algc conformance/0214-every-parse-error-is-located.a24
[ERROR] conformance/0214-every-parse-error-is-located.a24: Expect expression!
[ERROR] 7 | end;
[ERROR]   |    ^
Uncaught: Expect expression!
exit: 70
```

**[ERR-006]**  A **type** error carries the same three-line excerpt a parse
error does [ERR-005], and names both types:

```
Uncaught: Expected Integer, found String.
[ERROR] e.a24: Expected Integer, found String.
[ERROR] 1 | var Count : Integer := 'text';
[ERROR]   |     ^^^^^
```

An expression the checker could not type at all is `an untyped expression`
rather than a type name:

```
Uncaught: Expected Integer, found an untyped expression.
```

**The caret names the declaration or the assignment, not the offending
value.** A literal carries no token, so there is nothing inside the initializer
to point at without giving every expression one — and the message already names
both types, which is what the caret would otherwise have to convey.

**This compounds with [ERR-002]:** a type error stops the program before any
statement runs, so there is no output to orient by either. The message is the
only information available, which is why it has to carry some.

##### conformance/0108-type-error-shape.a24

```algol24
var Count : Integer := 'text';
```

```console
$ algc conformance/0108-type-error-shape.a24
[ERROR] conformance/0108-type-error-shape.a24: Expected Integer, found String.
[ERROR] 1 | var Count : Integer := 'text';
[ERROR]   |     ^^^^^
Uncaught: Expected Integer, found String.
exit: 70
```

##### conformance/0109-type-error-untyped.a24

```algol24
function G (); begin Exit 1; end

var Y : Integer := G ();
```

```console
$ algc conformance/0109-type-error-untyped.a24
[ERROR] conformance/0109-type-error-untyped.a24: Expected Integer, found an untyped expression.
[ERROR] 3 | var Y : Integer := G ();
[ERROR]   |     ^
Uncaught: Expected Integer, found an untyped expression.
exit: 70
```

### 18.3 Catching

**[ERR-007]**  Only **runtime** errors are catchable, and they are caught as a
String carrying the diagnostic [STM-020].

##### conformance/0101-catching.a24

```algol24
// ERR-007: only RUNTIME errors are catchable, as a String carrying the
// diagnostic.
try
    WriteLn (1 div 0);
except
    on e : String do WriteLn ('caught: ' + e);
end

try
    var L := [1];
    WriteLn (L[9]);
except
    on e : String do WriteLn ('caught: ' + e);
end

// ERR-008: a try around a compile-phase error catches nothing, because those
// phases complete before the try is reached.  The nearest thing this file can
// show is that the handler is entered only for runtime faults -- a mistyped
// declaration inside the try would stop the whole program, which [STM-017]
// states and a refusal of its own shows.
WriteLn ('reached the end');
```

```console
$ algc conformance/0101-catching.a24
caught: Division by zero.
caught: Index 9 out of range 0..0.
reached the end
```

**[ERR-008]**  A `try` around a scan, parse, resolution or type error catches
nothing, because those phases complete before the `try` is reached. Wrapping a
mistyped declaration in a handler does not suppress it.

    conformance  0101-catching.a24

### 18.4 Status

**[ERR-009]**  Every failure exits with status **70**, whichever phase reported
it [INI-006].

A failure that never reaches a phase at all — a file that cannot be read — is
still a failure and must not exit 0 [INI-005].

    conformance  0096-exit-status.a24

### 18.4 Warnings

**[ERR-010]**  A **warning** reports a cost, not a fault. It is written with a
`[WARN]` tag in **yellow**, beside `[INFO]` and `[ERROR]`, on the **error
stream**, and it is **non-blocking**: the program compiles and runs exactly as
it would without it, and its exit status is unaffected [ERR-009].

⚠️ **THE STREAM IS WHAT TELLS A WARNING FROM AN `[ERROR]` EXCERPT.** Those go
to standard output [ERR-005], and may, because a parse or type error means **no
statement runs** [ERR-002] — there is no program output for them to mix with. A
warning is the opposite case by construction: the program runs and prints, so a
warning sharing that stream interleaves with what the program produced. It was
written to standard output until v0.3.2, which broke anything comparing a
program's output byte for byte and made a legitimately ambiguous overload — or,
after extension functions, a name some class gains a member of in a later
version — able to narrate into the output of a program that had done nothing
wrong. Standard output is flushed first [RT-030], so a warning never appears
ahead of output already written.

**Nine warnings are raised.** The first: a call that will select among
overloads **at run time** [FUN-013] says so.

```
[WARN] spec/warning.a24:17: 'Log' selects among 2 overloads at run time.
```

**The count is what this call could reach, not what the name has.** Three
subprograms are declared as `Log`; the call passes one argument, and only two of
them take one. Reporting three would name a candidate the call could never have
selected.

**It is not raised where the argument COUNT decides the call.** Arity is not a
type and settles nothing about a value, which is exactly why it can be read
early: a call written with one argument cannot reach a two-argument overload
however gradual the types are, and both counts are known before the program
runs. Where one signature is left, the call binds as surely as an unoverloaded
name does and there is no cost to report. A **gathering** parameter [FUN-005]
answers to its fixed count and every greater one, so it is a candidate at each
of them.

This narrows the warning without weakening it. Where several signatures take
the count written, every one of them still warns, because from there only the
argument *types* could tell them apart and no static rule may read those.

**Every wording is checked against what is printed**, by `spec/spec.sh` running
`spec/warning.a24` and comparing **every** `[WARN]` line it raises against the
lines quoted here, in order — the treatment the keyword table, Annex B and [COL-003]'s
matrix already get, and for the same reason. A message quoted in a specification
and checked by nobody is the most rot-prone thing this document can hold.

**The second: a member hides a visible extension of its name** [EXP-022].

```
[WARN] spec/warning.a24:41: 'Size' is a member of Box, so the extension of that name is not reached.
```

Step 1 gives the member the call, which is what keeps every program that
compiles today meaning exactly what it did. It is also the one way an extension
can be taken away **silently**: the class declares a member of that name in some
later version, and every call site reaching the extension quietly changes
meaning. No opt-in scheme prevents that — opting in does not stop a class from
gaining members — so the answer is to report it where it is incurred, which is
every call site the new member captures.

**Only where the receiver's type is written**, since otherwise there is nothing
to compare: a gradual type says nothing about the value it will hold. **And only
for a class or an object**, because a member cannot be added to a built-in type
and so can never take anything over there.

The remedy is to say which was meant. The prefix spelling reaches the extension
past the member — `Size (B)` is not a method call and never consults one — and
renaming either is the other way out.

**The third: an operand of `and`, `or` or `not` is an Integer** [EXP-023].

```
[WARN] spec/warning.a24:57: an operand of 'and' is an Integer, where '&', '|' and '~' are the bitwise operators.
```

**The fourth: a call whose argument count matches no declaration of the name.**

```
[WARN] spec/warning.a24:73: 'Pair' is called with 1 argument(s), which no declaration of it takes.
```

Every fact needed is in hand while compiling — the parameter list has been
parsed and so has the argument list — and the call is nevertheless counted when
the line runs. So a program compiles, links, passes every gate and raises
`Expected 2 arguments but got 1.` the first time that line is reached. One
shipped program could not start at all for however long its signature had had
twelve parameters, because its single call site sat past a `Halt` the unattended
gate returned before.

**A warning and not a refusal**, because the call is legal: a free name in a
body is resolved when the body runs [DCL-007], so a call on a path that never
runs is never counted and refusing it would forbid a program the language
permits. What is wanted is the cost made visible.

**Narrow, and every guard is load-bearing.** Nothing is said where selection
could still answer: not for a callee that is not a plain name, not where
arguments are **named** [FUN-016], and not for a name a **built-in** also
answers, since a declaration takes over only the counts it declares and the
built-in keeps the rest [RT-027]. A **gathering** parameter answers its fixed
count and every greater one [FUN-005]. And nothing is said about a name the
enclosing class declares as a member: such a call may reach the member rather
than any top-level declaration [MOD-017], and the table this warning counts
against holds **top-level** names alone — so measuring one against the other
compares a call with a declaration it was never going to reach. A warning that
does not fire costs nothing; a false one costs the reader's trust in the other
four.

**The fifth: a bare call inside a class passes over a member of its name**,
because a visible top-level subprogram is resolved first [MOD-017].

```
[WARN] spec/warning.a24:94: 'Jot' is a member of Diary, so the visible subprogram of that name is called instead.
```

**It reports the silent half of [MOD-017].** Where the subprogram is visible it
wins **even at the same argument count**, so a unit that grows a `uses` changes
which of two bodies its own methods reach — and neither declaration says so.
One project met it twice in two days, each time by declaring a method whose name
a unit it imported already used, and renamed the method both times.

**A warning rather than a refusal**, for the reason the fourth gives: the
program is well formed and the rule decides it, so refusing would forbid
something the language permits. The remedy is to say which was meant —
`this.Jot (…)` reaches the member, the unit's qualifier reaches the subprogram
[MOD-010], and renaming either is the other way out.

**Visibility is the whole of the guard**, which is what the fourth warning
declines to measure and this one must: a subprogram the file cannot see does not
enter the question at all, and reporting one would describe a call that is
reaching the member perfectly well. A **local** or a parameter of the name takes
the call ahead of both, so nothing is lost and nothing is said.

**The sixth: a written type that the value given to it does not establish**
[VAL-001].

```
[WARN] spec/warning.a24:115: 'Promises' answers Integer, so an untyped expression here is not checked against it.
[WARN] spec/warning.a24:128: 'Total' is declared Integer, so an untyped expression here is not checked against it.
```

**It reports the two assignment contexts that adopted an untyped expression
where the other two refuse one.** A declaration and an assignment answer
`Expected Integer, found an untyped expression.`; a declared **return type** and
a **field** took the value and kept the written type, so the type stopped
meaning anything about it. `function Promises () : Integer` handed back a String
and every caller read `Kept is Integer` as **false** — the same value
`var N : Integer := …` refuses by name. `algol24-library`'s L-7, open since
v0.6.0, and the **field** half of it was in no report.

**A warning rather than a refusal, measured rather than chosen.** Making these
two refuse was built and run over three projects, and it reported **88 sites** —
every single one of them an untyped expression rather than a wrong type, because
a **known** mismatch is refused already by the check that was there. So the
strict form forbids working code and catches no fault, which is the fourth and
fifth warnings' argument arriving at the same place from a different direction.

**The remedy is the cast the other two contexts have always wanted.**
`Exit X as Integer` establishes the type the signature promises, and fails where
it is not true — which is what makes the warning actionable rather than noise.
Every one of this implementation's own sites was given one, so nothing in
`compiler/*.a24` or `vm/*.a24` raises it.

**Only where a type is WRITTEN**, since a subprogram declaring no return type
accepts anything by construction, and only for an untyped or `Any` value: a type
that is known and fits is silent, and one that is known and does not is an
error rather than a warning.

**The seventh: a name that cannot be reached from where it is written**, raised
while **emitting C**.

```
[WARN] spec/warning-emitted.a24:16: Undefined variable 'NoSuchName'.
```

**It belongs to the back end that had the problem.** The interpreter raises the
moment the line runs and the bytecode machine refuses by name; only the C back
end wrote the complaint into the program as a stub, so a program compiled,
linked, passed every gate and aborted the first time a run reached the call.
It bites hardest off the common path — one project's was in a window setup no
unit test opens, and another's reached a device where the diagnostic goes to a
stream nobody reads and the player sees the application vanish. **An error
deferred to run time is deferred to *whatever* run time, including the ones
with no console.**

Every fact in the sentence was already in hand: the name is not in scope, and
the exporting unit had been found in order to name it. Only the moment was
wrong.

**A warning and not a refusal**, for [DCL-007]'s reason again — a free name on
a path that never runs is never resolved — and **an assertion outside a test
run is exempt**, since that stub is deliberate [RT-001] and warning about it
would warn about every unit that has tests.

Because it is raised while emitting, an interpreted run cannot provoke it: it
has a fixture of its own, `spec/warning-emitted.a24`, compiled rather than run.

**The eighth: a visible variable hides a field of the class** [CLS-019].

```
[WARN] spec/warning-field.a24:19: 'Kind' is a field of Parcel, so the visible variable of that name is used instead.
[WARN] spec/warning-field.a24:33: 'Kind' is a field of Crate, so the visible variable of that name is used instead.
```

A visible variable comes before a field in a method, so a constructor writing
`Kind := Given;` sets the file's variable and leaves the field nil, and nothing
else says so. `prism` found it by the nil.

`this.Kind` is how to say the field is meant. Nothing is said about a local or a
parameter of the name, which the reader can see beside the use, and nothing
about a call, which is the fifth warning's question.

**It was counted before it was added**: 141 files of three projects and this
compiler raised it once, and that one was a mistake.

It is raised while names are resolved, ahead of the others, so its fixture is
`spec/warning-field.a24`.

**The ninth: a `.?` chain whose value meets `not`, `=` or `<>`** [EXP-025].

```
[WARN] spec/warning-chain.a24:16: 'Focused.?Visible' is nil where Focused is nil, so 'not' answers true there.
[WARN] spec/warning-chain.a24:18: 'Focused.?Kind' is nil where Focused is nil, so '<>' answers true there.
[WARN] spec/warning-chain.a24:20: 'Focused.?Kind' is nil where Focused is nil, so '=' answers false there.
```

A stopped chain is nil. A call and a truth read are safe with that: the call
does nothing and the condition is not taken. These three are not, because each
turns nil into an answer: `not nil` is true, `nil <> 2` is true and `nil = 1` is
false. So `if not Focused.?Visible then` is taken where nothing is focused,
which is the opposite of what the guard it replaces did.

**It was counted before `.?` was added.** Of 223 nil guards in five projects, 49
compared the member or negated it. Each is correct as written and would be
wrong rewritten with `.?`.

A comparison with a written `nil` is not reported, being the question asked
outright. A program that means one of the others writes the nil test out, as it
did before.

`and`, `or` and `not` test truthiness and yield an *operand* [EXP-010]; `&`,
`|` and `~` combine bits. A reader arriving from Pascal — where `and` on
integers **is** bitwise — writes the first and means the second, and gets a
plausible wrong number with nothing to say so: `6 and 3` is `3` where `6 & 3`
is `2`.

**Only where the type is known**, which is all that can be said statically. An
operand whose type is `Any` may hold anything, and truthiness is defined for
every value [VAL-008], so there is nothing wrong to report.

**It was measured before it was written.** A compiler instrumented to report
every Integer operand of these three at run time saw none across 1,774 tests in
three codebases — this compiler, the library and the other large user — and
fired only on the two corpus cases that use them deliberately. So the warning
arrives on new code rather than on anything already written, which is what
makes it a scalpel rather than a migration.

**Both spellings of an extension call report the first alike** [FUN-016]. `Same (X)`
and `X.Same ()` are one call, so the choice of spelling cannot change the
diagnostic; the receiver counts as the argument it is, so the count the warning
is decided on is one more than was written [EXP-022].

**It is not raised where a named argument decides the call** [EXP-013].
Naming the parameters identifies one signature, so nothing is left to select at
run time — the warning and its remedy arrived together, and a warning whose
remedy did not exist would point at nothing.

**A warning is not a refusal, and the boundary matters.** Refusal is for what
the C back end cannot express; a construct that is legal and merely costly gets
a warning instead, which is what keeps `<X> is not supported by the C back end
yet.` meaning only one thing.

**It is not part of a program's output**, and the corpus drops it from both
sides. The front end is shared, so the same warning appears when an interpreted
program *runs* and when a compiled one is *emitted* — different moments, so
comparing them would report a divergence where the two processors agree
completely. Dropped rather than suppressed: it is meant to be seen by whoever is
compiling, and only the comparison must not see it.

**All three are silent on this compiler.** No top-level name in
`compiler/*.a24` is overloaded, it declares no extensions, and nothing in it
applies `and`, `or` or `not` to an Integer — so `algc` compiling itself raises
none at all, which is the evidence that they are scalpels rather than noise.

    unit         Declares Member Walks The Chain
    conformance  0158-varargs-from-an-element-type.a24

---

## 19. Test blocks

A test block is a declaration that a test run executes and an ordinary run
ignores. The report it produces is specified line for line, because it is the
surface on which two implementations are compared.

### 19.1 Declaration

**[TST-001]**  A test is written `test` followed by a **quoted literal** naming
it, then a block.

```
TestDecl = "test" ( string_lit | char_lit ) ";" Block .
```

`test` is not a keyword [LEX-011]; it is recognized here by the quoted name that
follows it, so a variable may still be called `test`.

**Either quoted form**, because the name is *text* and a one-character name is
an ordinary thing to write. `'X'` is a Char rather than a String [LEX-023], and
that distinction belongs to values rather than to a declaration naming itself.

##### conformance/0102-test-declaration.a24

```algol24
test 'This block does not run';
begin
    WriteLn ('a test body ran, which it must not have');
end

// 'test' is not a keyword [LEX-011] -- it is recognized here by the quoted
// name that follows it, so a variable may still be called 'test'.
var test := 7;
WriteLn (test);

WriteLn ('the program ran');
```

```console
$ algc conformance/0102-test-declaration.a24
7
the program ran
```

##### conformance/0116-one-character-test-name.a24

```algol24
test 'X';
begin
    AssertTrue (True);
end

test 'A longer name';
begin
    AssertTrue (True);
end
```

```console
$ algc --test conformance/0116-one-character-test-name.a24
[INFO] Running 2 tests...
[INFO] < conformance/0116-one-character-test-name.a24 >
[INFO] Test: A longer name .......................................... [ PASS ]
[INFO] Test: X ...................................................... [ PASS ]
[INFO] 
[INFO] All 2 tests passed.
```

**Being a block, it may declare a subprogram of its own**, and two blocks may
each declare one of the same name — each is a local declaration of its own
block, exactly as it would be in two ordinary bodies. A processor that gave
the two one identity would be treating a test block as less than a block;
`prism` reported a file of this shape emitting two C functions of one name.

##### conformance/0232-two-test-blocks-name-one-nested.a24

```algol24
// TST-001: a test block is a BLOCK, so it may declare a nested subprogram --
// and two blocks may each declare one of the same name, exactly as two
// ordinary bodies may.  Each is a local declaration of its own block.
test 'The First Block Has Its Own';
begin
    function Read () : Integer; begin Exit 1; end

    AssertEqual (1, Read ());
end

test 'And The Second Has Its Own';
begin
    function Read () : Integer; begin Exit 2; end

    AssertEqual (2, Read ());
end

// A third, naming it something else, so the report shows all three ran rather
// than two of them colliding into one.
test 'A Third Names It Differently';
begin
    function Other () : Integer; begin Exit 3; end

    AssertEqual (3, Other ());
end
```

```console
$ algc --test conformance/0232-two-test-blocks-name-one-nested.a24
[INFO] Running 3 tests...
[INFO] < conformance/0232-two-test-blocks-name-one-nested.a24 >
[INFO] Test: A Third Names It Differently ........................... [ PASS ]
[INFO] Test: And The Second Has Its Own ............................. [ PASS ]
[INFO] Test: The First Block Has Its Own ............................ [ PASS ]
[INFO] 
[INFO] All 3 tests passed.
```

**[TST-002]**  A test block is a declaration and does not run when the program
runs.

    conformance  0102-test-declaration.a24

### 19.2 Running

**[TST-003]**  A test run executes the test blocks **instead of** the program.
The top-level statements do not run — only the declarations they would have
created.

**A DECLARATION IS THEREFORE EVALUATED IN A STATE THE PROGRAM MAY NEVER REACH,
and that follows from the rule rather than qualifying it.** A declaration whose
initializer depends on a top-level *statement* above it — a list a statement
filled, a counter a statement advanced — gets the value it would have had
before that statement ran, which is a value no execution of the program can
produce. Both halves are necessary and neither can be dropped: a test body
reaches the declarations around it, so skipping those would leave it nothing
to test, and running the statements would run the program, which is what a
test run exists not to do. What a program can do about it is make each
declaration whole on its own — one literal rather than a declaration and the
statements that finish it.

**The failure is a raise with a location on it** [ERR-003], naming the
declaration. That is the whole of what a reader gets, so it has to be there:
`algc --test` reported the message without the line for as long as there was a
`--test`, which left a program failing in a mode it does not otherwise fail in
and nothing to point at. Reported by `shroom-slots` as R-20 and R-21.

##### conformance/0103-a-test-run.a24

```algol24
WriteLn ('a top-level statement, which must not run');

function Helper (); begin Exit 7; end

test 'A declaration is still available';
begin
    AssertEqual (7, Helper ());
end

test 'Output from a test body is swallowed';
begin
    WriteLn ('this must not appear in the report');
    AssertTrue (True);
end

// TST-011: every test passed, so the summary says so and the run exits 0.
```

```console
$ algc --test conformance/0103-a-test-run.a24
[INFO] Running 2 tests...
[INFO] < conformance/0103-a-test-run.a24 >
[INFO] Test: A declaration is still available ....................... [ PASS ]
[INFO] Test: Output from a test body is swallowed ................... [ PASS ]
[INFO] 
[INFO] All 2 tests passed.
```

**[TST-004]**  Tests are collected from the root file and from every module it
reaches, each file contributing once however many ways it is reached.

##### conformance/0104-test-collection-and-order.a24

```algol24
uses 'modules/Tested';

test 'Zebra is reported last';
begin
    AssertTrue (True);
end

test 'Alpha is reported first';
begin
    AssertTrue (True);
end

test 'Middle is reported between them';
begin
    AssertTrue (True);
end
```

```console
$ algc --test conformance/0104-test-collection-and-order.a24
[INFO] Running 4 tests...
[INFO] < conformance/modules/Tested.a24 >
[INFO] Test: A test in an imported module ........................... [ PASS ]
[INFO] 
[INFO] < conformance/0104-test-collection-and-order.a24 >
[INFO] Test: Alpha is reported first ................................ [ PASS ]
[INFO] Test: Middle is reported between them ........................ [ PASS ]
[INFO] Test: Zebra is reported last ................................. [ PASS ]
[INFO] 
[INFO] All 4 tests passed.
```

**[TST-005]**  Tests are reported **sorted by name within a file**, and files in
the order their first test was met — which for `uses` is load order. Source
order within a file is not preserved.

    conformance  0104-test-collection-and-order.a24

**[TST-006]**  A program's own `Write` and `WriteLn` output is **swallowed**
during a test run, so it cannot interleave with the report.

    conformance  0103-a-test-run.a24

**[TST-007]**  A value raised inside a test body and not caught makes that test
**fail**; it does not end the run, and later tests still execute.

##### conformance/0105-report-format.a24

```algol24
test 'A raise is a failure, not an abort';
begin
    raise 'thrown';
end

test 'B still runs after the failure above';
begin
    AssertTrue (True);
end

test 'C fails on an assertion';
begin
    AssertEqual (5, 4);
end

test 'D still runs after that one too';
begin
    AssertTrue (True);
end
```

```console
$ algc --test conformance/0105-report-format.a24
[INFO] Running 4 tests...
[INFO] < conformance/0105-report-format.a24 >
[INFO] Test: A raise is a failure, not an abort ..................... [ FAIL ]
[ERROR] conformance/0105-report-format.a24: thrown
[INFO] Test: B still runs after the failure above ................... [ PASS ]
[INFO] Test: C fails on an assertion ................................ [ FAIL ]
[ERROR] conformance/0105-report-format.a24: Assertion failed.  Expected '5' but got '4'.
[INFO] Test: D still runs after that one too ........................ [ PASS ]
[INFO] 
[INFO] 2 of 4 tests failed.
exit: 70
```

### 19.3 The report

**[TST-008]**  The report consists of these lines, in this order:

```
[INFO] Running N tests...
[INFO] < file >
[INFO] Test: <name> <leader> [ PASS ]
[ERROR] <file>: <message>          only after a FAIL, and only interpreted
[INFO]
[INFO] All N tests passed.
```

A file's block is opened by its `< file >` line, and a blank `[INFO] ` line
separates files and precedes the summary.

    conformance  0105-report-format.a24

**[TST-009]**  The dot leader is `55 - Length(name)` dots, clamped to a minimum
of one, so a name longer than the banner still produces a well-formed line.

##### conformance/0106-dot-leader.a24

```algol24
test 'Xy';
begin
    AssertTrue (True);
end

test 'A name of exactly forty characters here!';
begin
    AssertTrue (True);
end

test 'A name of exactly fifty-four characters, padded out ok';
begin
    AssertTrue (True);
end

test 'A name far longer than the banner allows, which must still produce a well-formed line';
begin
    AssertTrue (True);
end
```

```console
$ algc --test conformance/0106-dot-leader.a24
[INFO] Running 4 tests...
[INFO] < conformance/0106-dot-leader.a24 >
[INFO] Test: A name far longer than the banner allows, which must still produce a well-formed line . [ PASS ]
[INFO] Test: A name of exactly fifty-four characters, padded out ok . [ PASS ]
[INFO] Test: A name of exactly forty characters here! ............... [ PASS ]
[INFO] Test: Xy ..................................................... [ PASS ]
[INFO] 
[INFO] All 4 tests passed.
```

**[TST-010]**  The report is colored, and the colors are part of it: the
`[INFO]` tag white and blue, `[ERROR]` white and red, the file name cyan, `PASS`
green, `FAIL` red, and the summary green when all passed and red otherwise.

The escapes are emitted **unconditionally**, whether or not the output is a
terminal — the language has no way to ask — so anything reading a report strips
or transliterates them.

    conformance  0105-report-format.a24

**[TST-011]**  The summary is `All N tests passed.` or `N of M tests failed.`,
and the run exits **0** when every test passed and **70** when any failed.

    conformance  0103-a-test-run.a24

### 19.4 Assertions

**[TST-012]**  Three assertions exist, and only during a test run [RT-002]:

| Call | Message on failure |
| --- | --- |
| `AssertTrue(V)` | `Assertion failed.  Expected true but got 'V'.` |
| `AssertEqual(E, A)` | `Assertion failed.  Expected 'E' but got 'A'.` |
| `AssertEqual(E, A)`, where the two render alike | `Assertion failed.  Expected T 'E' but got U 'A'.` |
| `Fail(M)` | `Failed.  M` |

Two spaces follow the full stop in each.

**The third form is not an alternative wording but a different case**, and it
is the reason the second is not enough: an `Integer` and a `Char` both render
as `1` and are not equal [VAL-009], so a message quoting only the rendered
values would read `Expected '1' but got '1'.` Naming the types is what makes
that legible. Both processors already do this, and it was missing from this
table.

The example used to be a `Char` against a one-character `String`, which was the
form's original motivation. Those are equal now [VAL-010], so the pair no
longer reaches this message — the form is still wanted, and a number against
text is the case that needs it.

Every form used to begin `Assertion 'left = right' failed.` — including
`AssertTrue`, which makes no comparison and has no left or right. The stem read
like a template nobody filled in.

**The two processors disagreed here**, and nothing caught it: the C runtime
said only `Assertion failed.` for `AssertTrue`, with no value at all. A report
comparison drops the `[ERROR]` lines an assertion failure prints, so the one
message a programmer reads most often was outside everything that checks the two
against each other.

##### conformance/0132-assertion-messages.a24

```algol24
test 'AssertTrue names the value that was false';
begin
    AssertTrue (False);
end

test 'AssertEqual names both values';
begin
    AssertEqual (5, 4);
end

// The types are named only when the renderings MATCH, which is the case that
// otherwise reads as nonsense: an Integer and a Char both render as '1' and
// are not equal, so the message would read 'Expected ''1'' but got ''1''.'
test 'AssertEqual names the types when the renderings match';
begin
    AssertEqual (1, '1');
end

test 'Fail carries its message';
begin
    Fail ('deliberate');
end
```

```console
$ algc --test conformance/0132-assertion-messages.a24
[INFO] Running 4 tests...
[INFO] < conformance/0132-assertion-messages.a24 >
[INFO] Test: AssertEqual names both values .......................... [ FAIL ]
[ERROR] conformance/0132-assertion-messages.a24: Assertion failed.  Expected '5' but got '4'.
[INFO] Test: AssertEqual names the types when the renderings match .. [ FAIL ]
[ERROR] conformance/0132-assertion-messages.a24: Assertion failed.  Expected Integer '1' but got Char '1'.
[INFO] Test: AssertTrue names the value that was false .............. [ FAIL ]
[ERROR] conformance/0132-assertion-messages.a24: Assertion failed.  Expected true but got 'false'.
[INFO] Test: Fail carries its message ............................... [ FAIL ]
[ERROR] conformance/0132-assertion-messages.a24: Failed.  deliberate
[INFO] 
[INFO] 4 of 4 tests failed.
exit: 70
```

**[TST-013]**  `AssertEqual` compares with `=` [VAL-009], so it promotes
numerically and holds a `Char` **equal** to a one-character `String` [VAL-010].
It asserts nothing the language does not already answer.

##### conformance/0107-assert-equal-comparison.a24

```algol24
test 'AssertEqual promotes numerically';
begin
    AssertEqual (1, 1.0);
    AssertEqual (0, 0.0);
end

test 'AssertEqual holds a Char equal to a one-character String';
begin
    // Text compares as text [VAL-010], so the Char and the String Copy
    // yields are the same character written two ways.
    AssertEqual ('a', Copy ('abc', 0, 1));

    // And differing text still fails, which is the only reason it can.
    AssertTrue (not ('a' = Copy ('abc', 0, 2)));
end
```

```console
$ algc --test conformance/0107-assert-equal-comparison.a24
[INFO] Running 2 tests...
[INFO] < conformance/0107-assert-equal-comparison.a24 >
[INFO] Test: AssertEqual holds a Char equal to a one-character String . [ PASS ]
[INFO] Test: AssertEqual promotes numerically ....................... [ PASS ]
[INFO] 
[INFO] All 2 tests passed.
```

### 19.5 Compiled runs

**[TST-014]**  The report is **the same from any implementation**, line for
line and color for color. It is the surface on which two implementations are
compared, so a difference in it is a difference in conformance and not a matter
of presentation.

**Both processors meet this**, line for line and color for color, over the
whole suite — which is the strongest available check that the two implementations
agree, since a test report is built from almost everything the language has.

This rule previously stated only that the compiled report differs, which said
nothing about what an implementation must **do**. The requirement is agreement,
and it is now met.

    conformance  0105-report-format.a24

---

## Annex A — grammar summary *(non-normative)*

Every production stated in the chapters, collected. This annex adds nothing:
each line appears in the chapter that specifies it, and `spec/spec.sh` checks
that none has been added here or lost from here.

**The grammar is partial, deliberately.** Where a construct's shape was
verified by running it rather than by writing a production, the chapter states
it in prose and no production appears below. The gaps are named at the end of
this annex rather than filled with plausible-looking rules, because a production
nobody checked is exactly the kind of claim this specification exists to avoid.

### Lexical

```
letter          = "a" … "z" | "A" … "Z" | "_" | unicode_letter .
decimal_digit   = "0" … "9" .
hex_digit       = decimal_digit | "a" … "f" | "A" … "F" .
binary_digit    = "0" | "1" .
identifier_mark = "?" | "!" .

identifier      = letter { letter | decimal_digit | identifier_mark } .

integer_lit     = decimal_lit | hex_lit | binary_lit .
decimal_lit     = decimal_digit { [ "_" ] decimal_digit } .
hex_lit         = "0x" hex_digit { [ "_" ] hex_digit } .
binary_lit      = "0b" binary_digit { [ "_" ] binary_digit } .

double_lit      = decimal_lit "." decimal_lit [ exponent ] | decimal_lit exponent .
exponent        = ( "e" | "E" ) [ "+" | "-" ] decimal_lit .

char_lit        = "'" source_character "'" | "#" decimal_digit { decimal_digit } .
string_lit      = "'" { source_character_other_than_quote | "''" } "'" .
```

### Declarations

```
VarDecl    = "var" identifier [ ":" Type ] [ ":=" Expression ] ";" .
ConstDecl  = "const" identifier [ ":" Type ] ":=" Expression ";" .
Type       = identifier [ "of" identifier ] .

VarSection = "var" { identifier { "," identifier } [ ":" Type ]
                     [ ":=" Expression ] ";" } .

FunDecl    = ( "function" | "procedure" ) identifier "(" [ Params ] ")"
             [ ":" Type ] ";" [ Sections ] Block .
Params     = identifier [ ":" Type ] { "," identifier [ ":" Type ] } .
ExtDecl    = "extension" FunDecl .

ClassDecl  = "class" identifier [ "(" identifier ")" ] ";"
             [ Sections ] "begin" { Member } "end" .
EnumDecl   = "type" identifier "=" "(" identifier { "," identifier } ")" ";" .
SubrangeDecl = "type" identifier "=" bound ".." bound ";" .
bound      = [ "-" ] integer_lit .

UsesStmt   = "uses" ( identifier | string_lit ) ";" .
TestDecl   = "test" string_lit ";" Block .
```

### Statements

```
CaseStmt = "case" Expression "of" { Arm } [ "else" Statement ] "end" .
Arm      = Expression { "," Expression } ":" Statement .
GotoStmt = "goto" identifier ";" .
TryStmt  = "try" Statements
           ( "except" Handlers [ "finally" Statements ] | "finally" Statements )
           "end" .
```

### What is specified in prose instead

These constructs are specified by rule and verified by probe, without a
production:

| Construct | Specified by |
| --- | --- |
| Operator precedence and associativity | [EXP-001], [EXP-002] — a table, derived by running distinguishing cases |
| `if`, `while`, counted `for`, `for … in` | [STM-003] … [STM-007] |
| `break`, `Exit`, `raise`, `print` | [STM-010], [STM-014], [STM-016], [STM-022] |
| `try` / `except` / `on` handlers, and `finally` | [STM-017] … [STM-019], [STM-025] |
| Blocks and expression statements | [STM-001], [STM-002] |
| Visibility sections | [DCL-011], [DCL-012] |

`Sections`, `Block`, `Member` and `Statement` are referenced above and not
themselves defined. Completing the grammar is worth doing; inventing those four
productions from memory is not.

---

## Annex B — index of built-in functions *(non-normative)*

The forty-five built-in names, with the rule specifying each. `spec/spec.sh`
checks this list — and the count in this sentence — against the names the
interpreter actually registers.

| Name | Rule | Summary |
| --- | --- | --- |
| `AssertEqual` | [TST-012] | Fails unless two values are equal; test runs only |
| `AssertTrue` | [TST-012] | Fails unless a value is truthy; test runs only |
| `Fail` | [TST-012] | Fails outright with a message; test runs only |
| `ErrorLn` | [RT-030] | Writes a line to the error stream |
| `Halt` | [RT-018] | Ends the program with a chosen exit status |
| `Array` | [COL-002] | An Array of N elements, each `nil` |
| `Buffer` | [RT-023] | Growable bytes with an explicit lifetime |
| `List` | [COL-002] | An empty List |
| `Map` | [COL-002] | An empty Map |
| `Set` | [COL-002] | An empty Set, or a Set of a collection's values |
| `Stack` | [COL-002] | An empty Stack |
| `Fields` | [RT-031] | The fields a value's class declares, name to declared type |
| `TypeOf` | [RT-032] | A value's type, as a value |
| `Member` | [RT-033] | A member read by a computed name |
| `Invoke` | [RT-033] | A method called by a computed name |
| `New` | [RT-034] | An instance of a type held as a value |
| `SetMember` | [RT-034] | A field written by a computed name |
| `Ord` | [RT-007] | The code point of one character, as an Integer |
| `Succ` | [RT-020] | The next ordinal — a Char or an Integer |
| `Pred` | [RT-020] | The previous ordinal, on the same terms |
| `Char` | [RT-008] | The character with a code point, 0 … 10FFFF, surrogates excluded |
| `Copy` | [RT-004] | A substring, from a zero-based start, length clamped |
| `Length` | [RT-003] | The length of the argument's **text**, not a count |
| `Foreign` | [FUN-014] | The FFI's own plumbing. `external` is the spelling a program uses; this is what it becomes, and it exists because the tree-walker can reach C no other way |
| `Pos` | [RT-005] | A zero-based index, or -1 when absent; from a start index when given one |
| `ToUpper` | [RT-025] | Text folded up, ASCII only; a Char stays a Char |
| `ToLower` | [RT-025] | Text folded down, on the same terms |
| `Str` | [RT-006] | Any value rendered as text |
| `Val` | [RT-009] | A number parsed from text — an **Integer** without a point, a Double with one |
| `clock` | [RT-012] | Seconds since the epoch, as a Double |
| `Coroutine` | [RT-037] | An execution of its own over a callable, not yet entered |
| `Yield` | [RT-038] | Gives way to whoever resumed this execution; answers whether there was one |
| `Collect` | [RT-029] | Requests a collection; answers how many objects were released |
| `Handoff` | [RT-040] | Parks a callable for a carrier to run; answers an opaque handle |
| `FileExists` | [RT-014] | Whether a named file exists |
| `MkDir` | [RT-026] | Makes one directory; a missing parent is a failure |
| `RmDir` | [RT-026] | Removes an empty directory, never a tree |
| `ChDir` | [RT-026] | Moves the program to another directory |
| `GetDir` | [RT-026] | Where the program is, as an absolute path |
| `Entries` | [RT-026] | The names in a directory, as a List; `.` and `..` left out |
| `TextFile` | [RT-024] | A text file handle |
| `ParamCount` | [RT-013] | The argument count, not counting the program |
| `ParamStr` | [RT-013] | An argument by index; 0 is the program |
| `Write` | [RT-015] | Writes a value |
| `WriteLn` | [RT-015] | Writes a value and `#10` |

`clock` is the only built-in spelled in lower case, and the only one whose
name is not a noun or an imperative. Nothing depends on this; it is noted
because a reader will wonder.

---
## Annex G — implementation notes *(non-normative)*

Guidance for implementers. Nothing here is a rule; an implementation may reach
these ends by other means.

### G.1 Reporting a scan error

[ERR-004] specifies the shape of a scan error and that it prevents execution. It
deliberately says nothing about the mechanism, because this implementation's
mechanism has a hazard worth describing rather than mandating.

`compiler/Scanner.a24` **records** rather than raises: it sets `HadError` and
keeps the message in `LastError`, and a driver must ask. Two consequences follow:

- **A driver that does not ask carries on** over a damaged token stream.
  `compiler/Main.a24` calls `CheckScanned` **twice** — once after scanning for
  the right message, and once after parsing so that modules loaded by `uses` are
  covered — and both calls are load-bearing.
- **`HadError` and `LastError` are module-level, not per instance.** Two
  scanners in one process share them, so an error from one is visible to the
  other and a later clean scan does not clear an earlier failure. Nothing in the
  language reaches this — a program cannot construct a `Scanner` — but any tool
  that scans more than one source in a process can.

An implementation that raises instead has neither problem and conforms equally.

### G.2 The cost of `+` on Strings, and what fixes it

**Fixed.** This section is kept because the reasoning is worth having, and
because the fix it proposed was *not* the one that worked.

A String is immutable and `concat` copied both operands, so building one a piece
at a time allocated the sum of the lengths — about n²/2 bytes — and the arena
never reclaims, so all of it stayed live:

| 40,000 appends of `S := S + 'x'` | before | after |
| --- | --- | --- |
| compiled | 807 MB | **1.7 MB** |
| interpreted | 882 MB | **77 MB** |

The interpreted figure still carries the tree-walker's own per-iteration
allocation, which is unrelated; it is linear in n now, where it was quadratic.

**This is an allocation-volume problem, not a reclamation one.** A collector
would not help: the bytes are allocated whether or not they are later freed, and
the copying is what makes it quadratic. `Buffer` avoids it by appending in
place, which is why the compiler's own hot paths use one.

**The fix this section proposed does not work, and it is instructive.** It
said: append in place when the left operand is *the arena's most recent
allocation* — write at `arena_next`, bump, return the left operand's pointer.

That test **never fires**. `S := S + 'x'` evaluates `'x'` first, and a Char is an
arena allocation, so something always sits between the string and the free
space. The prediction assumed the concatenation was the only allocator in the
statement, and it never is.

**What works is reserving the room in advance.** `concat` allocates double what
it needs and remembers the capacity, so the slack lies *inside* the string's own
block where no later allocation can take it. A subsequent append writes into
that slack; when it runs out, the next copy doubles again. A string built a
piece at a time is then copied a logarithmic number of times rather than once
per piece. No collector, no refcounting, no escape analysis.

**What makes it unsafe is that a String is a NUL-terminated `char *`.** Any
other value holding that pointer would see the extension, because its length is
read from the bytes:

```
var A := 'ab' + 'cd';     A is the most recent allocation
var B := A;               B aliases it
var C := A + 'ef';        extending in place would change B
```

**An explicit length makes it safe**, and for a reason worth stating exactly:
`B` holds `{p, 4}` and reads only `[0, 4)`, which the append never touches — it
writes at `p + 4` and yields `{p, 6}`. The alias is correct because it carries
its own length rather than looking for a terminator. This is why the two changes
had to land in that order, and they did.

**Capacity is not enough on its own: the test must be IDENTITY.** The left
operand has to *be* the string the reserved block currently holds — pointer
**and** length together. Checking only that the capacity fits lets two appends
from one base both succeed, and the second overwrites the first:

```
var A := 'x';   var B := A + 'y';   var C := A + 'z';
```

leaves `B` reading `xz`. This was found by the compiler's own test suite
printing corrupted ANSI escapes, because `Console` builds its tags by
concatenating shared constants — so a shared operand was appended to twice.

**The consumers cost less than this section feared.** It expected every
consumer handing a String's bytes to C to need the length. In practice only the
value-semantic operations do — concat, output, equality, hashing, `Copy`, `Pos`,
`Length`, subscript. The twenty-odd places that build a *diagnostic* still want a
plain C string, and get one: `as_text` checks the byte at the length and copies
only when an append has overwritten a terminator, which is one comparison on a
path that almost never takes it.

### G.3 Mangling identifiers into C

The C back end must map an Algol-24 identifier — which may hold `_`, **any
Unicode character**, and the marks `?` and `!` [SRC-005] — onto a C identifier,
which may not.

Because identifiers are case-insensitive [SRC-011], **case carries no
information**, and lowercasing the name is lossless. That frees the entire
uppercase range to act as escape markers:

| Source | Emitted |
| --- | --- |
| any letter or digit | lowercased |
| `?` | `Q` |
| `!` | `E` |
| `_` | `V` |
| any other character | `U` followed by six hexadecimal digits |

**The last row is what admits all of Unicode.** `🙂` is U+1F642 and emits as
`U01F642`. Nothing has to be classified or excluded, which is why [SRC-005]
needs no letter table and the language carries none.

`_` remains unused by the mapping and is therefore available as a separator
wherever two escapes would otherwise run together ambiguously.

The per-kind prefixes keep the emitter's names clear of C's. Every one is built
by a constructor of its own, never by concatenating a prefix by hand:

| | |
| --- | --- |
| `v_` | a variable, or a constant — a `const` differs in what may assign to it, not in how it is stored |
| `d_` | the flag saying a file-scope variable's declaration has run [DCL-016] |
| `c_` | a **cell**: a variable a nested function captured, which lives on the heap |
| `f_` | a subprogram |
| `fn_` | its closure, so the name can be used as a value [FUN-011] |
| `o_` | the set of subprograms sharing one name — or a lone one that still needs selecting: a **variadic**, whose C symbol takes a fixed count and so cannot answer an absorbing call, or one declared with a **built-in's name**, whose counts are selected on types as any set's are [FUN-013], [FUN-005], [RT-027] |
| `k_` | a class or an object |
| `i_` | its field initializer |
| `m_` | a method, with its signature |
| `e_` | an enumeration, and with a member appended, one of its members |
| `t_` | the **parameter list** a subprogram or method was declared with, as a static array the runtime selects against |
| `lb_` | where a labelled `break` lands — after the loop [STM-010] |
| `lc_` | where a labelled `continue` lands — the last thing in the loop's body, so falling off the end runs the C `for` increment |
| `lg_` | where a `goto` lands [STM-024] |

A prefix names a *kind*, so a name that reaches C twice reaches it through
two constructors rather than one string built by hand: `d_` goes through
`Mangle` exactly as `v_` does, or a variable spelled `Gate?` would have a legal
symbol and an illegal flag.

Symbols not derived from a name at all — a hoisted literal, a method's
parameter-type table, a test body, a `try` frame — are numbered rather than
mangled, and need none of this.

**This scheme is injective, and the one it replaced was not.** That one wrote
`?` as `_q` and passed letters through untouched, so `Ready?` and `Ready_q`
emitted one symbol between them and `cc` refused the result. Here they are
`readyQ` and `readyVq`.

**The same argument answers the escape's own collision.** An identifier
spelled `U01F642` and the character `🙂` would both want that symbol; lowercasing
separates them into `u01f642` and `U01F642`.

The two decisions depend on each other. Lowercasing is only lossless because
identifiers are case-insensitive, and the uppercase escape space only exists
because of the lowercasing. Neither works alone.

**`_` is escaped to `V` rather than passed through**, which is what leaves it
free as a separator. A caller joining parts — a method's owner and name, an
enum's type and member, a private name and its unit — escapes each part and puts
a raw `_` between them. Escaping the *joined* string instead would put the
separator back into the alphabet the escape uses: `Name__Unit` would give
`nameVVunit`, which an identifier spelled `NameVVUnit` also gives.

---

---
