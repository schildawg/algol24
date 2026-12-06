# Algol-24 for VS Code

Syntax coloring and a Test Explorer for `.a24` files: a TextMate grammar, a
language configuration, and a `TestController` that runs `test` blocks through
**any of the three processors** — the bytecode machine, the tree-walking
interpreter, or the C back end. No language server and no diagnostics — the
compiler already reports those, and this does not duplicate them.

## Installing

The extension has no dependencies and nothing to compile, so a link into the
extensions directory is the whole of it:

```sh
ln -s "$PWD/vscode" ~/.vscode/extensions/algol24-0.2.0
```

Then restart VS Code. Open any `.a24` file and the status bar should read
**Algol-24**; if it reads Plain Text, the link is in the wrong place or the
window has not been reloaded.

To build a `.vsix` instead, `npx @vscode/vsce package` from this directory.

## Running a program

On the editor title bar for a `.a24` file, in the command palette under
**Algol-24**, and on <kbd>Ctrl</kbd>+<kbd>F5</kbd>
(<kbd>Cmd</kbd>+<kbd>F5</kbd> on macOS):

| | |
| --- | --- |
| **Run File** | the machine if there is one, the interpreter if not |
| **Run File (Machine)** | `algvm <file>` |
| **Run File (Interpreted)** | `algc <file>` |
| **Run File (Compiled)** | emit C, copy the runtime in, `cc`, run |
| **Run File Through Every Processor** | all three, one after another, in one terminal |
| **Disassemble File** | `algvm --list <file>`, on <kbd>Ctrl</kbd>+<kbd>F6</kbd> |

⚠️ **Run File is a verb, not a claim about a processor.** It takes the machine
when one is there and the interpreter when one is not, and the echoed command
line names which — `$ vm/algvm lobby.a24` or `$ bootstrap/algc lobby.a24`. That
is what keeps the fallback honest rather than silent, and it is why the *test
profiles* do not do the same: a profile called **Machine** must run the machine
or say it cannot.

**Run File Through Every Processor** is the one worth having in this repository.
All three must agree, a disagreement is the class of bug this project exists to
catch, and the closed ones are recorded in `spec/HISTORY.md`'s Annex C — so
seeing the outputs one above the other is worth a click. With no machine
installed it runs the two it has and **says the third did not run**, rather than
reading as a three-way agreement measured over two.

**Disassemble File** is the question the other two processors cannot be asked.
Compiled Algol-24 carries no source location at run time, by decision, so what
a program got compiled *into* is what there is to read when a wrong answer has
no obvious cause — which is the division of labour `algvm` exists for.

⚠️ **A pseudoterminal, not an output channel**, for two reasons that are both
about this language. Its output is **colored unconditionally** — `Console.a24`
writes the escapes without asking whether anything is listening, because the
language has no way to ask — and an output channel renders them as gibberish.
And the **exit status is specified behavior**: 0 for a program that reached the
end of its statements, 70 for every failure whichever phase reported it. The
terminal prints it, because a program that raised on its last line otherwise
looks like one that finished.

### Run Code, from the right-click menu

If [Code Runner](https://marketplace.visualstudio.com/items?itemName=formulahendry.code-runner)
is installed, **right-click → Run Code** works too — but only because
`.vscode/settings.json` in this repository tells it how. Without those entries
it answers *"Code language not supported or defined."*, because Code Runner has
no built-in knowledge of Algol-24.

That path is **interpreted only**, deliberately: the compiled path is four steps
and does not fit a one-line executor. Use the title-bar commands above for it.

⚠️ The settings also set `code-runner.runInTerminal`, for the same reason this
extension uses a pseudoterminal — the Output panel renders this language's
color escapes as gibberish.

⚠️ **The working directory is the workspace root**, for every processor. `uses`
resolves beside the importing file first and then the working directory, which
is why this repository's own instructions say to run from the root.

The file is saved before it runs. Closing the terminal kills whatever is running
in it.

## What it colors

Derived from `compiler/Scanner.a24` and `compiler/TokenType.a24` rather than
from a Pascal grammar, because the two differ in ways that show:

- **Keywords are case-insensitive.** `begin`, `Begin` and `BEGIN` are one word,
  and every keyword pattern is written `(?i:…)` to match. They are exactly the
  ones in `Scanner.a24`'s `Keywords` table, which `spec/spec.sh` checks both
  ways — so none is missing and none is invented. No count is written here,
  because every count written here has gone stale.
- **`unit`, `test` and `on` are not keywords.** They are context-sensitive
  identifiers — a variable may be called `test` — so each is colored only in
  the position that makes it structural: `unit` opening a file, `test` before a
  block's quoted name, `on` before a handler's `e : Type`. A variable named
  `test` stays a variable.
- **A one-character literal is a `Char`**, never a `String`, and is scoped as
  one. `''''` is the quote itself and counts as a Char; `''` is the empty
  String.
- **`#27` is a Char by code point**, which is how `Console.a24` writes `ESC`.
- **A `Double` needs a digit on both sides of the point.** `1.` is an Integer
  followed by a dot, and colors that way.
- **Three bases, a digit separator and an exponent.** `0xFF`, `0b1010`,
  `1_000_000`, `1e5` and `1.5e-3` are all literals, and all five used to color
  as a number followed by a name — `0xFF` as `0` and then `xFF`. There is no
  octal. A separator *separates two digits*, so `100_` is refused by the
  language and is left uncolored here, which is the honest rendering of
  something that is not a literal.
- **`..` is one token.** `type Digit = 0 .. 9` is a subrange, and without a rule
  for it the bounds read as two member accessors.
- **The doc comment's own structure is colored**: the five section headers
  `spec/DOCUMENTATION.md` defines, and a rule identifier like `[RT-036]`
  wherever prose cites one. `⚠️` is picked out too — to make it *stand out*
  rather than to bless it, since the convention forbids one in a doc comment.
- **`?` and `!` are identifier characters.** `Gate?` is one word to
  double-click, one word to the grammar, and one word to the scanner.
- **`///` is distinguished from `//`.** The scanner does not tell them apart —
  both run to end of line — but the project's doc comments are `///` by
  convention, and `⚠️`, which marks a hard-won constraint, is picked out inside
  them.

## The Test Explorer

`extension.js` contributes a `TestController`, so `test` blocks appear in the
Testing view with a run button in the gutter beside each one. Three profiles:

- **Machine** (the default) — `algvm --test <file>`, run from the workspace
  root.
- **Interpreted** — `algc --test <file>`, also from the root.
- **Compiled** — into a temporary directory: emit C, `cc`, run the binary from
  the file's own directory.

⚠️ **The machine is the default because a suite is what gets run over and
over.** Bytecode against an AST walk is about 6.9×, and the report is identical,
so nothing about the feedback changes with it. The interpreter is the
*definition* where the three disagree, and is the one profile that needs nothing
built — `algc` is the only binary the language cannot be had without.

⚠️ **The working directories are not interchangeable**: a suite that touches
files can tell the difference, so each profile uses the one that matches how it
would be run by hand.

⚠️ **One parser serves all three, because the report is one text.** Every line
comes from `compiler/TestReport`, and the three are byte-identical once the
color escapes are stripped — measured over a passing test, a failed assertion
and an uncaught raise. A processor that drifted would show up here as readily as
in the corpus.

## Which binaries it runs

Two of them, each found in three places, most explicit first:

| | the compiler | the machine |
| --- | --- | --- |
| setting | `algol24.compilerPath` | `algol24.machinePath` |
| in the workspace | `bootstrap/algc` | `vm/algvm` |
| on `PATH` | `algc` | `algvm` |

A setting may contain `${workspaceFolder}` and may start with `~`. The workspace
copy is kept ahead of `PATH` so that working *on* the language runs the one just
built rather than the one installed. Nothing else assumes this repository's
shape, which is what lets the extension run in a project that only *uses*
Algol-24.

⚠️ **A missing machine is ordinary, not exceptional.** `algc` and `algvm` are
two Homebrew formulae, so someone who installed the compiler alone has no
machine; and in the language's own repository `vm/algvm` is git-ignored and
built by `./vm/build.sh`, so a fresh clone has none either. That is why **Run
File** falls back and names what it used, while the **Machine** profile reports
what is missing and how to get it.

⚠️ **Discovery is per test; running is per file.** The language has no per-test
filter, so asking for one test runs every test its file can reach, and the
results for all of them are reported. That is not a shortcut — those tests
really did run — but it does mean a run of `compiler/Parser.a24` reports into
other files' items as well, because a module's tests come with its imports'.

⚠️ **A file in an import cycle with the root reports its own tests twice**, and
that is a defect rather than a quirk of this view. `Parser.a24` uses
`Interpreter`, which uses `Parser`, and the root file is never entered in the
parser's `Loaded` map — so the second `uses` loads it again and hoists its tests
a second time. The whole suite is unaffected, because nothing imports
`Main.a24`.

Failures carry the processor's own message: a failed assertion reads
`Assertion failed.  Expected '99' but got '4'.` and an uncaught raise inside a
test body reads `Division by zero.`

⚠️ **That used to say a compiled failure carries no message, and it was
stale.** All three print one — the report is `compiler/TestReport`'s in every
processor. A missing message is still tolerated rather than treated as a defect,
because the FAIL is the finding and the message is the explanation.

A file the C back end refuses reports every one of its tests as *errored*,
carrying the refusal: `Two modules named 'Resolver' is not supported by the C
back end yet.` That is the honest answer — the tests did not run — and it is how
the remaining gaps stay visible.

⚠️ **The Test Explorer is a way to read a failure, not a gate.** It reports per
test and knows nothing about totals, so whatever this repository decides to gate
on lives outside it.

## What it does not do

- **No `begin`/`end` bracket matching.** VS Code's bracket pairs are character
  pairs, and these are words. Folding and indentation are configured for them,
  so they behave; they just do not highlight as a pair.
- **User-defined types color only where they are declared or annotated.** The
  annotation rule reads `Name : Type`, and deliberately declines three shapes
  that look like it and are not: a map literal (`'and':TOKEN_AND`), a case arm
  (`#10 : begin`), and a call in a case arm (`#39 : ScanString()`). All three
  occur in `Scanner.a24`, which is what they were tested against.
- **No semantic coloring.** Nothing here knows that a name is a class, that a
  method is private, or that a `uses` resolves. `Length` is colored as a
  built-in wherever it appears, including where a program has shadowed it.

## Keeping it honest

The keyword list, the built-in list and the type list are copies of what the
language does, and copies go stale. **`spec/spec.sh` holds three of them**, and
each check was written after finding what it catches:

- every keyword in `Scanner.a24`'s `Keywords` is colored by some rule;
- every built-in the interpreter registers is colored, and nothing is colored
  as a built-in that is not one;
- nothing is colored as a built-in *type* that is not a type name.

⚠️ **The keyword check used to ask only whether a keyword APPEARED in the
file**, and reading it as more than that hid three. The annotation rule carries
a negative lookahead naming every keyword, so that a case arm is not mistaken
for a declared type — which meant `external`, `operator` and `property` were
present, colored by nothing, and passed. Both that exclusion list and the
grammar's own prose comments are dropped before the search now; the second of
those was needed because the first fix added a sentence naming `external` and
kept the check green on its own.

⚠️ **The built-in and type lists had rotted four ways**, which is what that
check was written for: `Max` and `Mod` were colored as built-ins for releases
after they were *removed* from the language, `IsEmpty` was listed as a built-in
where it is a collection's property, and `Window` and `Raised` were colored as
built-in types while appearing nowhere in the specification at all. Nineteen
real built-ins had no color — `ErrorLn`, `Halt`, `ToUpper`, `TypeOf`, the five
directory names and the rest of the reflection set among them.

**What still nothing checks** is which *rule* a name landed in — a keyword
mirrored into the wrong one would color oddly and pass — and the literal forms,
the operators and the context-sensitive positions, which have no table to be
compared against.
