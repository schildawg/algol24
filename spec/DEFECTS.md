# Algol-24 — defects

Where the implementation does not do what `spec/ALGOL-24.md` requires.

The specification is the authority: where the two disagree, the implementation
is in error and the difference is recorded here. Each entry names the rules it
violates, what the implementation does today, and the program in `defects/` that
reproduces it.

A defect's test is a **reverse conformance test**. It records the wrong
behavior and passes while that behavior persists, turning **red when the defect
stops reproducing** — because a fix is as much a change to be noticed as a
regression, and a suite that is permanently red is a suite nobody reads.

`./conform.sh` runs these alongside the conformance corpus, interpreted only: a
defect is a statement about the interpreter, and whether the compiler happens to
share the fault says nothing about whether the interpreter still has it.

---

**DEF-34 — `Val` accepts and refuses by `strtod`'s rules, not the language's.**
*(violates [RT-009])*

[RT-009] says `Val` reads "the same characters the literal rules do". It reads
what C's `strtod` reads:

| | is | should be |
| --- | --- | --- |
| `Val ('0x1F')` | Double `31.0` | Integer `31` [LEX-016] |
| `Val ('1_000')` | refused | Integer `1000` |
| `Val (' 42')` | Double `42.0` | refused |
| `Val ('.5')`, `Val ('5.')` | accepted | refused [LEX-020] |
| `Val ('+7')` | Double `7.0` | refused |

⚠️ **The fix must not cost precision.** `Val` is the scanner's number parser, so
whatever it does is what a literal means. An Algol-24 rewrite got every form
above right and then read `1.0E300` back as `1.0000000000000002E300`, because a
correctly-rounded decimal-to-binary conversion is a hard numerical problem and
repeated multiplication is not one. What is wanted is `strtod`'s arithmetic
behind the language's acceptance test — a check on the text *before* handing it
over, not a replacement for it.

    defect  DEF-34-val-follows-strtod.a24

**DEF-35 — A type inferred from an initializer is invisible above the declaration.**
*(violates [VAR-006], [DCL-007])*

[DCL-007] resolves a free name in a subprogram body when the body **runs**, not
where it is written, so a subprogram may read a module-level `var` or `const`
declared below it provided the call comes after that declaration. The checker
does not follow it that far. A declaration whose type is **inferred** is not
recorded until the checker walks the declaration itself, so a body checked above
it reduces the name to no type at all — and [VAR-006] then refuses the
assignment, because a value whose type could not be determined does not satisfy
a written type:

| | |
| --- | --- |
| `Bound := LIMIT;` above `const LIMIT := 7;` | `Expected Integer, found an untyped expression.` |
| the same file with `const LIMIT : Integer := 7;` | runs, prints `7` |

⚠️ **[VAR-006] already rejects this class of fault.** Its own note records that
refusing an untyped value at an assignment "refused *correct code*, and the
wrong trade would have been to punish a program for the checker's blind spot",
and lists three blind spots that had to close for that reason. This is a fourth
of the same family: the value has a type, and the checker has simply not reached
it yet.

⚠️ **It reaches this compiler's own sources.** `ObjFunction.a24` declares
`EXACT`, `WIDENING` and `ABSORBING` below `Select`, which reads them, and
`ObjClass.a24` imports them for the same use — so writing the natural annotation
on that loop, `for var Pass : Integer := EXACT;`, makes `algc` refuse the file it
was built from. The absence of a type is the only reason it compiles, which is
the opposite of what a gradual type system should reward.

⚠️ **A `var` behaves the same way as a `const`**, so this is about the order of
declaration rather than about constants.

    defect  DEF-35-inference-stops-at-a-later-declaration.a24

**DEF-40 — A boxed local, and a closure's array of them, are never reclaimed.**
*(violates no rule; [RT-029] is what it disappoints)*

`alg_cell` answers `arena_alloc (sizeof (Value))` and `alg_closure` takes its
`cells` array the same way. Neither block has an owning object, so the collector
cannot see it, cannot mark it and cannot release it — and a frame that declares
a nested subprogram **boxes every local, conservatively** [FUN-009]. So each
CALL to such a frame leaks one block per local plus one array, for the life of
the process. [RT-029] says `Collect` changes how much memory a correct program
uses; here it cannot.

| | arena |
| --- | --- |
| 10,000 calls to a frame declaring an empty nested subprogram | 1.0 MB |
| 100,000 of the same | 7.0 MB |

⚠️ **THE BODY NEED NOT CAPTURE ANYTHING AND NEED NOT BE CALLED.** Boxing is
decided by `DeclaresNested` and applies to the whole frame, so a nested
subprogram that reads nothing still boxes both of its parent's parameters. That
is what makes the leak proportional to CALLS rather than to captures, and why
reducing it needs only the declaration.

⚠️ **IT IS THE SAME FAMILY AS THE TWO THE COLLECTOR SECTION ALREADY NAMES** —
an instance's `slots`, sized at exactly its field count, and a Map's `index`, an
`int32_t` array — each a block the spare lists decline. The difference is that
those are sized awkwardly where these have no owner at all, so size classes
cannot be the fix: a cell would need an object header, or the frame would need
to own its boxes and release them with the frame.

⚠️ **COMPILED CODE ONLY.** The tree walker's closures capture an `Environment`,
which is an ordinary object the collector walks, and the machine's are `VmCell`
objects in its own heap. Only the C back end allocates a bare block.

⚠️ **OUTPUT CANNOT SEE IT**, which is why the reproduction carries a procedure
rather than an expectation: the program is correct and prints the same thing
either way, and the arena figure at two scales is the whole of the evidence.
`collector/flat-coroutines.a24` had to be written to capture NOTHING for this
reason — a scale case about stacks would otherwise have failed for this instead.

    defect  DEF-40-a-boxed-local-is-never-reclaimed.a24

**DEF-41 — A class declared in a body is an `alg_error` stub when compiled.**
*(violates [CLS-014], [DCL-007])*

A class is a declaration like any other and a body is a place declarations live
[DCL-007]. The C back end emits
`alg_error("Undefined variable 'Thing'.")` at the construction instead of a
class handle, so a program that both other processors run aborts at run time,
naming a name it declared perfectly well:

| | |
| --- | --- |
| interpreted, and on the machine | `field: 5` |
| compiled | `Uncaught: Undefined variable 'Thing'.`, exit 70 |

⚠️ **IT IS NOT REFUSED BY NAME, which is what makes it a defect rather than a
limit.** `CEmitter` answers `'<X> is not supported by the C back end yet.'` for
what it cannot emit, precisely so a gap is work to do rather than a wrong
answer — and the table of what it refuses is in `CLAUDE.md` for reading. A
stub is the latent-abort shape `defects.sh`'s own error-stub grep exists to
hunt, and it reaches no further than the compiler's own sources, which declare
no class in a body.

⚠️ **BOXING IS NOT WHAT DECIDES IT.** A body with no nested subprogram in it
fails identically, so this is about a class in a body at all rather than about
the frame that holds it. The bytecode machine had a separate fault in the
**boxing** case alone — a class in a body is a local and was not put in a cell,
so every read of the name went through a box that was never made — and that one
is fixed in v0.7.1, which is how this came to be measured. `algol24-library`'s
L-10 is the report behind both.

⚠️ **NO CONFORMANCE CASE CAN CARRY IT, and that is the whole reason it is
here.** *Is the interpreter right?* — it is, so by this project's own question
the case belongs in `conformance/` and the compiled back end failing it is a
**compiler gap**, which `conform.sh` counts as a failure rather than a report.
So the case cannot be written until the back end emits one, and until then the
reproduction stands in its place.

    defect  DEF-41-a-class-in-a-body-is-a-stub-when-compiled.a24

⚠️ **This annex held thirty-six defects and holds four.** Every other one has
been fixed and its reproduction removed. The latest is **DEF-41**, which is a
back-end gap wearing a wrong answer's clothes: the thing to fix is that it
STUBS rather than refusing, and the thing to build is the emission itself.
Before it was **DEF-40**, which no harness here can fail on: a leak is
invisible to output, and the two that could see one are scale cases whose shape
had to avoid it. Before it were **DEF-38**
and **DEF-39**, which arrived together because the first was found by adopting
a feature and the second by scoping its fix: a **resolution** error printed no
excerpt where [ERR-005] asks for one, making resolution the only unlocated
kind in a toolchain that locates a parse error above it and a runtime error
below; and a duplicate name in a **local** scope answered words of its own
instead of [VAR-007]'s, so one fault read two ways and the half that named
neither the identifier nor either declaration was the one inside a body.
`refusals/0204` is the scope [VAR-007] had never been measured in, eleven
recorded fixtures gained the excerpt they should always have carried, and the
four empty cases that had hidden the first — `0016`, `0017`, `0022` and
`0027`, each a one-byte program expecting `exit: 0` — carry real programs.

Before them was DEF-37, `Foreign`
handed a guest List where the runtime reads a host sequence: the count it took
from the wrong field happened to exceed eight on macOS, and on Windows moved
with ASLR, so one program answered two ways run to run — which is what found it.
It is `conformance/0225` now. Three of them turned out to be the **rule's** fault
rather than the implementation's, and were closed by changing this document —
`SRC-005` on Unicode identifiers, `LEX-025` on `Char(0)`, and a blocker recorded
in a defect entry that named the wrong data structure. The note at the end of
Annex C keeps that last one, because the lesson is about where a blocker is
written down rather than about the defect.
