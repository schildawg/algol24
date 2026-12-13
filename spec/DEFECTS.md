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
## There are none

**This annex held thirty-seven defects and holds none.** Every one has been
fixed and its reproduction removed. That is a statement about today and not a
claim about the implementation being finished — and this file has already shown
how short "today" can be: it said the same thing for about an hour after v0.7.2
and was contradicted before the ink was dry.

⚠️ **DO NOT READ AN EMPTY ANNEX AS A CLEAN BILL.** The last five closed were
each invisible to a different thing, and none of them to a gate here:

| | what hid it |
| --- | --- |
| **DEF-34** `Val` read `strtod`'s numbers | the scanner never sends it the disagreeing forms |
| **DEF-35** a deduced type invisible above its declaration | a *written* type was visible, so only an un-annotated program met it |
| **DEF-40** boxed locals never reclaimed | output cannot see a leak, and the scale cases had been written to avoid this one |
| **DEF-41** a class in a body stubbed when compiled | only the C back end, and only for a declaration no case had put in a body |
| **DEF-42** the machine's C dispatch loop had no safe point | eleven green gates, a consumer's suite, and both of the obvious instruments |

⚠️ **DEF-42 IS THE ONE TO REMEMBER THE SHAPE OF.** It moved under observation —
an `fprintf` in the release path changed which test failed — and it resisted
reduction, because cutting anything out of the program changed the allocation
schedule and the schedule was the trigger. What found it was neither: it was
asking which of the machine's two dispatch loops failed. The Algol-24 loop
passed and the C one did not, and the difference was a safe point the emitter
gives a loop body and the hand-written C loop had never had.

Before them, in v0.6.1, came **DEF-38** and **DEF-39**, which arrived together
because the first was found by adopting a feature and the second by scoping its
fix: a **resolution** error printed no excerpt where [ERR-005] asks for one,
making resolution the only unlocated kind in a toolchain that locates a parse
error above it and a runtime error below; and a duplicate name in a **local**
scope answered words of its own instead of [VAR-007]'s, so one fault read two
ways and the half that named neither the identifier nor either declaration was
the one inside a body. `refusals/0204` cites DEF-39 and is the scope [VAR-007]
had never been measured in. Before those, **DEF-37** had `Foreign` handing a
guest List where the runtime reads a host sequence: the count it took from the
wrong field happened to exceed eight on macOS and moved with ASLR on Windows,
so one program answered two ways run to run, which is what found it. It is
`conformance/0225` now.

⚠️ **A CASE MAY CITE A CLOSED DEFECT, so the closed ones stay NAMED here.**
`spec/spec.sh` resolves a `DEF-NN` cited from inside a case against this file,
and a case comment explaining why it exists often points at the defect that
caused it. Emptying this annex without keeping those names was seen to strand
`refusals/0204` in exactly that way.

Three of the thirty-six turned out to be the **rule's** fault rather than the
implementation's, and were closed by changing `spec/ALGOL-24.md` — `SRC-005` on
Unicode identifiers, `LEX-025` on `Char(0)`, and a blocker recorded in a defect
entry that named the wrong data structure. The note at the end of Annex C keeps
that last one, because the lesson is about where a blocker is written down
rather than about the defect.
