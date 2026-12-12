# Algol-24

**Legacy meets the future. Strength meets beauty. Power wrapped in simplicity.**

Algol-24 is a retro-modern language: classic Pascal syntax over unbounded
integers, full Unicode, gradual types, closures, extension functions, bitwise
operators and a foreign function interface. Its compiler is written in Algol-24
and compiles itself.

```pascal
type Color = (Red, Green, Blue);

class Point;
var
    X : Integer;
    Y : Integer;

begin
    constructor Init (X : Integer, Y : Integer);
    begin
        this.X := X;
        this.Y := Y;
    end

    operator + (Other : Point) : Point;
    begin
        Exit Point (X + Other.X, Y + Other.Y);
    end

    function ToString () : String;
    begin
        Exit '(' + Str (X) + ', ' + Str (Y) + ')';
    end
end

var Sum := Point (1, 2) + Point (10, 20);
WriteLn (Sum);                                  // (11, 22)

for var C in [Red, Green, Blue] do
    WriteLn (Str (C) + ' is ' + Str (C.Ordinal));
```

There is **no JDK, no Maven, no make**. A C compiler is the only thing needed to
get from nothing to a working compiler, because the only way into the language
is a checked-in copy of its own output.

## Install

```sh
brew tap schildawg/algol24
brew trust schildawg/algol24
brew install algol24
```

The formula and its CI live in `packaging/`; foreign calls are compiled in, and
on macOS the binary depends on nothing but the operating system.

Or from source — this takes about two seconds:

```sh
git clone https://github.com/schildawg/algol24
cd algol24
./bootstrap/build.sh              # -> bootstrap/algc
./bootstrap/build.sh --ffi        # ... able to call C, needs libffi
```

## Using it

```sh
algc program.a24                         # run it
algc --test program.a24                  # run its test blocks
algc --compile --out=build program.a24   # emit C
cc -std=c11 -O2 -o program build/*.c     # and build it
```

The emitted directory carries the runtime with it, so that last line is all
there is to it.

## Two back ends, one language

```
Scanner → Parser → Resolver → TypeChecker → ┬→ Interpreter  (tree-walking)
                                            └→ CEmitter     (C11)
```

A program that fails to parse or type-check fails identically whichever back end
is asked for. More than that: **every case in the corpus produces byte-identical
output through both**, which is the strongest check the project has that the two
describe one language.

## What it has

Classes, objects and enumerations. Closures and nested subprograms. Exceptions.
Modules, including circular ones. Five collections and two resources.

**Unbounded Integers** — arithmetic past the machine width grows rather than
wrapping. **Unicode throughout** — Unicode source, Unicode identifiers, and text
measured in characters rather than bytes, so `Length ('你好')` is 2.

**Extension functions** — a top-level subprogram marked `extension` may *also*
be called with method syntax on its first parameter, so `Trim (S)` and
`S.Trim ()` are one call and a unit of free functions composes left to right:
`Line.Trimmed ().Shortened (12).Upper ()`. A member of the name always wins, so
no call that compiles today can change meaning, and what a value responds to is
decided by the calling file's own `uses` clauses rather than globally. Where a
member *does* hide an extension you can see, a `[WARN]` says which class took
it — the one way an extension could otherwise be removed silently.

Varargs and named arguments, with a `[WARN]` when a call will bind at run time.
`break`, `continue`, labels and `goto`. Operators a class may define — arithmetic,
comparison through `Compare`, subscripting through `Get` and `Put`. A foreign
function interface that reaches C, so a program can call SDL or libm directly.

`examples/hello-scripts/` draws a pie chart and the word *hello* in Turkish,
Greek, Chinese, Korean and Spanish — with color emoji — into an SDL2 window.
Everything in the picture is drawn by the Algol-24 program.

## How it is checked

Every harness must pass. They are the definition of done.

| | |
| --- | --- |
| `./test.sh` | the unit tests, inline in the source they cover |
| `./conform.sh` | the conformance programs and the refusals, under **both** processors |
| `./spec/spec.sh` | every rule in the specification cites something that exists, and the release agrees in all three places it is written |
| `./fixedpoint.sh` | the seed matches what the compiler emits, and emits itself unchanged |
| `./docs.sh` | every unit is documented, per `spec/DOCUMENTATION.md` |
| `./collector.sh` | the collector keeps what a program holds, and releases what it does not |
| `./installed.sh` | a program reaches an installed unit by name, and the C shim that unit calls into, from a directory holding none of their files |
| `./defects.sh` | every defect a project using the language has reported |

and three more for the bytecode machine, which `./test.sh`'s default root does
not reach:

| | |
| --- | --- |
| `./test.sh vm/Vm.a24` | the machine's own tests |
| `./vm/conform.sh` | the corpus on the machine — the third column, over both corpora |
| `./vm/reference.sh` | every entry in the opcode reference agrees with the machine |

Each prints its own totals, which is why none are quoted here — and why this
table no longer counts itself either. It said *five* through two releases that
added three.

`RELEASES.md` is the cumulative release notes — what changed in each version
and why, newest first. `finished/` holds the proposals and plans whose subject
has been built, each with a header saying what it decided and what remains open.

`spec/ALGOL-24.md` is the specification, and every rule in it is claimed by a
case. It is the authority, and the implementation is measured against it: where
the two disagree, `spec/DEFECTS.md` names the defect and carries a program that
reproduces it. `spec/HISTORY.md` holds how the language arrived.

## Status

**v0.6.1.** The language is **stable, not closed**: it changes only on measured
demand from a project using it, and the measurement goes in the proposal.

v0.6.1 is **the pass between two that located said nothing**, and nothing in
the language changed: every program 0.6.0 accepted it accepts and every one it
refused it refuses. What changed is what a refused program is told. A
**resolution** error now prints the three-line excerpt [ERR-005] has always
asked it for — the file, the line and a caret under the offending token — where
the Resolver printed its message alone for every refusal it had, which made
resolution the only unlocated kind in the language: a parse error located above
it and a runtime error below it, and the pass between them said nothing. And a
**duplicate name now says which name, in every scope**: a duplicate at the top
level gave [VAR-007]'s own wording while one in a block, a body or a parameter
list gave words of its own that named neither the identifier nor either
declaration, so one fault read two ways and the half that named nothing was the
one inside a body. Reported by the library, by adopting `finally` the day it
shipped. What no gate could catch is the part worth reading: four cases in the
corpus were **empty programs** expecting `exit: 0`, all four resolution errors,
so nothing ever printed a diagnostic to compare — and every fixture in the
family had been recorded from actual output, which is the advice everywhere
else, and which prevents a typo while proving nothing about a claim.

v0.6.0 is **a cleanup that runs on every way out, and a walk hands over a
fresh variable** — the first new keyword in the 0.5 line, which is why the
minor version moves. A `try` may carry a **`finally`**, with or without
handlers, and its statements run once whenever control leaves: off the end of
the body or of the handler that ran, by an `Exit`, a `break`, a `continue` or a
`goto`, or by a raise — after the handler that caught it, or before the raise
goes on where none did. A raise inside the cleanup replaces whatever was
leaving, and leaving a cleanup by a jump is refused where it is written, as C#
refuses it and Java does not. Asked for by the library, which counted what not
having one costs: a leaked file handle where a raise crosses a `ReadAll`, a
terminal left in raw mode where one crosses an event loop, and set-then-restore
pairs by the dozen that restore only on the way out. The compiler is paid back
the day it lands — the machine's `NestedRun` hand-wrote one and the tree
walker's `ExecuteBlock` kept two copies of another. A **`for … in` variable is
now the pass's own**, as the locals its body declares already were, so a
subprogram made on one pass keeps that pass's element; the counted `for` keeps
one variable for the whole loop, and [DCL-008] now says which form is which and
why. And a raise reaches the handler written around the **expression** that
provoked a protocol call: an overloaded operator, a `ToString`, a `Compare` and
their kind are ordinary calls that happen to have been made from inside the
language's own machinery, which nothing in the specification had said — so the
machine ran such a handler and then let the protected statements resume, with
exit status 0 and nothing reported.

v0.5.7 is **a name is asked at a scope, and a shift is a shift** — one new
warning and nothing else in the language. Eight more reports from the voxel
engine: a field named after a unit the file imports could be neither read nor
called, where a local and a file-scope variable of that name already won; a
nested subprogram read and wrote the enclosing frame's variable wherever the
two shared a name, compiled, silently; a type deduced from an initializer did
not cross a `uses`, so an expression of Doubles with a library's `Pi` in it was
untyped three files away; a local declared without a type was typed as the
field it shadows; and a bare call inside a class now reaches a member of the
receiver before a built-in, where the three processors had given three answers.
Shifting became a native shift where both operands fit a machine word, having
cost a multiplication a bit: a world build measured 10.9 s to 7.1. The new
warning says where a visible top-level subprogram has taken a bare call that a
class's own member of that name looks like it should answer — the silent half
of a rule that has now cost one project four renames. One of the eight reports
was that rule working as written.

v0.5.6 is **a nested name belongs to its body**, and nothing in the language
changed. It is the other half of what 0.5.5 was about: a method calling
another method of its class answered `Undefined variable` compiled when a
nested subprogram *anywhere in the unit* shared that name, because the pass
that gathers a unit's declarations claimed every nested one as though it were
top-level. A nested subprogram is a local — nothing outside its declaring body
can name it — so it cannot enter a bare call made elsewhere. Both other
processors always ran such a program.

v0.5.5 is **a body is a body**, and nothing in the language changed. Three
more defects from the voxel engine, each one something that treated a place
declarations live as less than a body. A subprogram declared in a block, a
loop body or an `if` arm at a program's top level could not capture that
scope: the machine answered `Undefined variable` and the C back end refused
the read, where the tree walker ran it — and collecting closures in a loop is
the ordinary reason to write that shape. Two methods could not each declare a
nested subprogram of one name without the C back end emitting two functions of
one name, which is the same mistake fixed for test blocks in 0.5.2, one body
along. And a subprogram another unit cannot see — a `private` one, or one in a
unit reached only through others — typed a method's own bare call, so a
correct program was refused by the checker that every processor then ran
correctly. A nested subprogram in a block can also call a later sibling now,
which closes a standing known issue.

v0.5.4 is **a name is visible or it is not**, and nothing in the language
changed. Four more defects from the voxel engine, three of them one mistake
wearing different coats: a question about a name answered at the wrong scope,
or about the wrong kind of declaration. A field named after an imported
subprogram, a class or an enumeration's member lost to that declaration in the
tree walker and the machine, where [CLS-019] gives the field everything but a
visible `var` or `const` — and the write went to the import, so constructing
one instance left another unit unable to call its own function. A `const` in a
unit reached only through others refused an assignment three files away. A
class in one unit and a procedure of its name in another emitted C that would
not build, in four places rather than the one reported. And a field holding a
subprogram could not be called compiled, by any spelling, where both other
processors ran it.

v0.5.3 is **a nested subprogram can call itself**, and nothing in the language
changed. A recursive helper kept local to the function that uses it answered
`Undefined variable` on the machine and compiled, where the tree walker ran it:
a top-level subprogram recurses because a global is bound before any body runs,
and a nested one is a local that both emitters bound *after* compiling its
body. Self-recursion, siblings in either direction, two levels deep and genuine
mutual recursion now agree across all three processors. A compiled `test` block
also left its locals registered as collector roots, which is a crash inside the
collector arbitrarily later; a body that leaves any behind is now named rather
than tolerated.

v0.5.2 is **five defects behind three reports**, and nothing in the language
changed. A voxel engine being ported to Algol-24 reported three while
building, and each was sitting beside another: two units with a same-named
`private` subprogram would not compile, an overloaded `external` kept only its
last candidate in two of the three processors, a `for … in` loop variable was
not boxed where its frame captured, and two test blocks could not each declare
a nested subprogram of one name.

⚠️ **Three of the five were wrong answers rather than refusals**, which is why
they are worth a release: `function Size (S : String)` beside an external
`Size (Integer)` made the plain call `Size ('abcd')` exit 70 compiled where
both other processors print `4`, and the foreign half never had to be called.

v0.5.1 is **four bytes, where C keeps its floats**. IEEE binary32 is the format
at a GPU's door — a vertex, a uniform, an SDL 3 coordinate — and a `Buffer`
could hold an Integer, a word and a Double but not one of those, so a program
took a `PutDouble`'s eight bytes back out as two words and rebuilt the float by
hand. `PutSingle` and `GetSingle` do it directly, measured at **17×** by the
voxel engine that asked for them, and a foreign parameter declared `Single` is
a C `float` — which is the only way such an API can be declared at all.

⚠️ **`Single` is a format and not a type**, and is refused anywhere but an
external declaration. A value is never *a Single*; on a variable the word would
read as a precision and hold a Double, and this language would rather say where
the four bytes are written than accept a declaration that means nothing.

v0.5.0 is **a compiled program as a file**. A game that spends about 3.4 seconds
compiling itself on a laptop and about 13 on a phone now writes its bytecode
out once — `algvm --emit game.a24 --out=game.a24b` — and starts from it in
**14 milliseconds**. None of that time was ever the dispatch loop: scanning,
parsing, resolving, checking and emitting are all finished before the machine
runs an instruction, and an image is that work kept. A file says which it is by
its first four bytes rather than by its name, and is refused by any build but
the one that wrote it, because an opcode's number was never a promise.

The language's own part of it is three members on a `Buffer`: `Load`, `Save`
and `GetText`. Bytes could be *held* by this language and not stored — a
`TextFile` reads and writes lines of text, and a buffer holding a zero byte has
no text at all — so an image, a record, a sound or a sprite sheet needed C to
reach a file. Two projects had already written that C.

And the compiler's Homebrew formula now carries the runtime library, as the
machine's already did. Installing `algol24` alone gave you a language with
nothing to write programs against.

v0.4.2 is **three defects a project found by running its unit tests**, which is
the one check it had not been making when a release landed. The first was the
serious one: a collection literal whose last element is a *call* had the
half-built collection registered with the collector nowhere, so a safe point
inside that call swept it and the compiled program wrote into released memory.
Every compiled Algol-24 program could reach it, and the bytecode machine — the
largest one there is — crashed compiling its own test blocks. Nothing here was
running `algvm --test`, which is why it was found downstream.

v0.4.1 is **Windows and Linux**, and the language gained nothing. A real
session on each found what no harness here could: three processors that agreed
on paper disagreed on the order operands are evaluated in, because the C back
end left that to the C compiler; every path through the runtime decoded by the
ANSI code page rather than as the UTF-8 the language promises; a `setjmp` that
unwound and crashed one raise in five; and a build script that could not
finish on Linux at all. The twelve gates now run on all three platforms.

v0.2.0 is a **third processor**. `algvm` is a bytecode machine that runs the
same language the interpreter and the compiled back end do — 6.9× the
tree-walker, and it hosts `algc` compiling *itself* to byte-identical C. Under
all three there is now a **precise garbage collector**, so the runtime no
longer only ever grows.

The language itself gained nothing and had five rules **corrected**, each found
by building a third processor rather than by reading: a constructor's declared
parameter types are checked, a chain's field initializers are seeded before any
constructor body, `super` is not exempt from the undefined-member rule, and NaN
is not ordered — including by `<=` and `>=`, which a negated `>` had been
answering backwards.

v0.2.1 adds the one thing a library needs in order to *be* one: a `uses` finds
a unit in an installed library, not only one beside the program or in the
working directory. Nearer still wins, so installing a library can never change
what an existing program means by a name.

v0.2.2 is packaging: `algvm` reports `--version` and `--help` like `algc` does,
and both read one constant, because a version in two places is two answers to
one question.

v0.2.3 is four fixes that only an *installed* program could meet, found by
packaging the language for three platforms rather than by reading it. A `uses`
resolves against an installed library on Windows as well — a path is cut at
either separator, and nothing asks whether a directory exists, because
`FileExists` opens the path and opening a directory succeeds on two platforms
of three. A nested subprogram's C symbol carries what it is nested in, so two
of one name in different parents no longer emit one function; and a nested
`external` binds a local rather than a global handle. There is a seventh
harness, `./installed.sh`, for the question the others assume away.

v0.2.4 is **sixteen defects**, every one reported by a project using the
language rather than found by reading it — `shroom-slots`, a game, and
`algol24.com`, this language's own website. All sixteen are closed, and
`./defects.sh` is the harness that holds them closed.

Five of them were **one bug**: a bare name was resolved against every
declaration in the program rather than against the file it was written in, so a
name declared in any unit could silently take over a name in another. Two rules
say what the answer is — a file's own declaration wins, and visibility decides
whether an imported subprogram beats a method. One of those defects made a game
pay out every win and charge for no spin, with nothing warning.

The rest, in brief:

- **A runtime error now says where it happened** — file and line, in the
  interpreter and the bytecode machine. **Compiled Algol-24 deliberately does
  not carry source information at run time**: a program wanting it runs under
  the machine, which can disassemble itself. That is the division of labour the
  machine exists for.
- **`ErrorLn`**, a new built-in, writes a line to the **error stream**. The
  language previously had no way to reach it, so a program reporting a problem
  had to choose between being seen and being separable from its own output.
- **A program's own output now comes before the error that stopped it.** It
  always had, chronologically; a buffer made it look otherwise in every pipe
  and every log.
- **A diagnostic names the file its token came from.** It used to name the root
  file over whichever file had written that line number last, so a fault in an
  imported unit sent the reader to an innocent line in the wrong file.
- **The tree-walking interpreter collects garbage**, which it had declined to
  do for a reason that stopped being true. 2.8× less memory for about 9% more
  time on the heaviest run available.
- **Two warnings** where the compiler knew and waited: a call whose argument
  count matches no declaration, and a name that cannot be reached from where it
  is written. Both are warnings and not refusals, because the programs are
  legal.
- **Smaller fixes with sharp edges**: a built-in's name folds like any other
  identifier, so `Clock` is `clock`; a built-in can be held as a value in
  compiled code; two units whose names differ only in case are refused on every
  platform alike; `algol.c` and `algol.h` refuse to build as a mismatched pair.

What comes next is still a library, written in Algol-24 rather than in the
runtime — that is the whole of what *alpha* means here, and nothing in the
language is provisional.

v0.4.0 is **two features, each the second half of something that shipped
incomplete**. A program can **list a directory**: `Entries (Path)` answers the
names in it — names rather than paths, without `.` or `..`, in the filesystem's
order — which is the one thing [RT-026] could not do, and the thing the module
loader would need in order to fold a `uses` lookup. And a **bare library name
in an `external … in` clause is now searched** where its unit was found: beside
the binary, in `lib` beside it, in `bin/../share/algol24/lib`, and only then
wherever the operating system looks. v0.2.1 made `uses graph;` reach an
installed library and left the shims it calls into unreachable, so the unit
resolved and the first foreign call failed; packaging worked around it for four
releases by setting a loader path, and no longer does. A name holding a
separator is still that exact file, searched nowhere.

v0.3.2 is **three defects reported by the library against 0.3.1**, each a
processor disagreeing with the other two or with the specification, and a
fourth found by fixing them. `New` checked a constructor's argument types and
not its count, so too many arguments were discarded and a plausible instance
came back — the shape of fault that reports success. The C back end refused a
variadic built-in's qualified spelling past one argument, which is the only
console route a program has when it imports a unit that shadows `Write`. And a
`[WARN]` went to standard output, where a non-blocking diagnostic interleaves
with the output of the program that is still running. Nothing in the language
changed.

v0.3.1 is **reflection**, with no new syntax: a program can ask what a class
declares, construct one by a type it was handed, read or write a field by a
computed name, call a method by one, and ask whether a value satisfies a type.
Nothing creates or alters a class at run time, and there is no source and no
syntax tree — the data is distilled when the program is built. One thing in it
changes what an existing program prints: a selection failure now names what was
called, where `No matching signature for function.` named nothing at all.

v0.3.0 is the **first release that changes what an existing program means**: a
`Char` and a `String` holding the same text are now equal, so
`'a' = Copy ('abc', 0, 1)` is true where it was false, and membership follows.
The types stay distinct — a one-character literal is still a Char and
`'a' is String` is still false — and nothing converts. What forced it is that
the language already contradicted itself: `C <= S` and `S <= C` were both true
while `C = S` was false, which is an ordering no value can satisfy. It was also
producing silent defects in real programs. Whether it breaks yours was
established three ways, including a type-checker sweep over 389 files in six
codebases; the shape to check is a collection deliberately holding both a Char
and a one-character String as distinct keys, which are now one key.

v0.2.7 is **one defect v0.2.6 introduced**: making text collectable meant a
block of memory could hold a second string, and a small cache remembering how
many **characters** a string has was keyed on **where its bytes are** — safe
while text came from an allocator that never freed, and not safe once blocks
are recycled. A string could come back a few characters short: a wrong answer
rather than an error, deterministic, and invisible in text that is entirely
ASCII, where the character count *is* the byte count. Upgrade if you are on
v0.2.6.

v0.2.6 is **memory, and nothing else**: text is collectable, so a program that
discards strings gets the memory back. Text used to come from an arena that
never frees, so every `Str`, every `+` and every case fold was held for the
life of the process — the game that decides these things grew about **229 KB a
frame** until the operating system killed it, and its memory is **flat** now.
Compiled programs also collect on their own, at the top of every loop body,
which is the one shape that allocates without bound; all three processors now
manage their memory whether a program asks or not. The cost falls in one place:
the bytecode machine is about **13% slower**, because making an intermediate
visible to the collector costs something each time a program moves a heap
reference, and that is what an instruction handler does. Compiled code pays
nothing measurable. The language itself gained nothing and lost nothing, which
both corpora under three processors is what says.

v0.2.5 is **speed, and nothing else**: `algvm` runs the game that decides it at
**37 fps where it ran at 20** — 48.7 ms a frame down to 26.8, so a 30 fps frame
is 80% full rather than 119% of one. `Fib (27)` is 1.35 s down to 0.69 s. The
dispatch loop is hand-written C over the **same Algol-24 handlers**, which
remain the definition of every opcode, and `--algol-loop` runs without it.

`is` and `as` stopped comparing strings, which is the half that reaches **every
compiled program** rather than only the machine: the type was a string the
compiler wrote, so each test paid a scan and a case-insensitive comparison for
something fixed when the C was emitted — and they were the two heaviest
functions in a profile of the game, above addition. The language itself gained
nothing and lost nothing, which both corpora under three processors is what
says.

v0.1.6 was three things the library asked for, each with its own proposal and
its own measurements:

- **Bitwise operators.** `&`, `|`, `^`, `~`, `<<` and `>>` over Integers, with
  the semantics only the language can get right: every Integer is two's
  complement extended infinitely to the left, so every operation is total and
  no width is named anywhere. `~0` is −1, `1 << 70` grows, and `-1 & 5` is 5. A
  library forced to pick a width is correct for values that fit it and silently
  wrong for values that do not, with nothing in its declaration able to say
  which. `and`, `or` and `not` are untouched — they test truthiness and
  short-circuit — and writing one where a bitwise operator was meant now raises
  a `[WARN]`.
- **A precision for `Str`.** `Str (X, Decimals)` renders a Double with exactly
  that many places and never in exponent form; `Str (X, Width, Decimals)`
  right-aligns it. Correctly rounded from the binary value, so `Str (2.675, 2)`
  is `2.67` — which surgery on `Str (X)`'s output cannot know, because the digit
  that decides has already been discarded, and which `Round (X * 100) / 100`
  gets wrong the other way.
- **Wider `Buffer` accessors.** `PutDouble`/`GetDouble` for eight bytes of IEEE
  754 and `PutWord`/`GetWord` for four read unsigned, both little-endian
  whatever the machine is — so a record written on one and read on another
  agrees.

A class may define the five binary bitwise operators and unary `~` for its own
instances, which needed [EXP-001] to grow three precedence levels first.

v0.1.5 added **extension functions**, asked for by the library project, which
had measured the alternatives: growing the core one verb at a time, or a rich
wrapper over `String` whose seam answered `13` for the length of a
five-character string. Neither is what a language should make people choose
between, and a unit of free functions that composes is.

The rest of v0.1.5 was the runtime, and came from a game rather than from the
specification:

- **A sequence reuses the block it outgrew, and a Char stops allocating.** The
  arena never frees, so everything a program walks away from it keeps for the
  life of the process — and those two sites were walking away from most of it. A
  program that builds a twenty-element list and walks a forty-three character
  string twenty thousand times went from **32.0 MB of peak resident memory to
  11.5 MB** compiled. What it is for is a program that stays open all evening.
- **The runtime compiles for Windows.** `mkdir`, the program's own path,
  `dlopen` and `dlsym`, and the clock, each in Windows' words behind the POSIX
  names. Checked with mingw-w64; the foreign-call half still wants a mingw
  `libffi`.
- **A call to an imported overloaded name compiles.** It named a symbol the
  declaring unit never emits, so the generated C did not build at all, while
  interpreted the same program had always been right. Recorded as C-40.

v0.1.4 was the first release driven by *writing* that library rather than by
reading the specification, and it accepts more than it did:

- **A built-in's name may be declared over.** A subprogram takes the argument
  counts it declares and the built-in keeps the rest, so `Length (A, B)` beside
  `Length ('abc')` now works where the declaration used to replace the built-in
  outright.
- **The run-time-selection warning reads the argument count.** A call that only
  one signature can take binds statically and says nothing, which is what makes
  a Pascal-style `Print (Window, 'text')` beside `Print ('text')` shippable.
- **Two methods of one signature are refused** instead of silently running the
  first and leaving the second unreachable. This is the one thing that can
  refuse a program that used to run — though such a program was already calling
  a body it did not mean.

v0.1.3 remains the only release that changes what a *working* program means:
**`/` is real division** and always answers a Double, `mod` joins `div` as an
operator, and the `Mod` built-in is gone. A program doing integer division
through `/` must say `div`.

## Licence

MIT.
