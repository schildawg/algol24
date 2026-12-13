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

**This annex held thirty-six defects and holds none.** Every one has been fixed
and its reproduction removed. That is a statement about today and not a claim
about the implementation being finished: the next report from a project using
the language will open it again, which is what the file is for.

The four that closed last, in v0.7.2, are worth reading as a set, because each
was invisible to a different thing:

| | what hid it |
| --- | --- |
| **DEF-34** `Val` read `strtod`'s numbers, not the language's | the scanner never sends it the disagreeing forms, so no program here met them |
| **DEF-35** a deduced type was invisible above its declaration | a *written* type was visible, so the fault showed only where none was written — and the absence of a type was what kept this compiler's own sources compiling |
| **DEF-40** a boxed local and a closure's cells were never reclaimed | output cannot see a leak, and the two scale cases that could had been written to avoid this one |
| **DEF-41** a class declared in a body compiled to an `alg_error` stub | only the C back end, and only for a declaration no case had placed in a body |

⚠️ **DEF-40 IS THE ONE THAT CHANGED A CONTRACT, which is worth knowing before
reading the runtime.** A cell was a bare `arena_alloc(sizeof(Value))` with no
owning object, so the collector could neither see it nor release it; it is an
`OBJ_CELL` object now, which gives it marking and sweeping for free because the
shadow stack already roots a frame's locals. The cost is that `cells` in
`AlgFunction` became an array of cell **values** where it was an array of
pointers to values — the calling convention `vm/dispatch.c` reaches Algol-24
handlers through, which `vm/dispatch.sh` regenerates against. `collector.sh`'s
`flat-cells` is the gate, seen red at 55 MB against 426 across a tenfold scale.

⚠️ **AND TWO OF THEM NEEDED A GENERATION TO CROSS.** `alg_cell`'s signature
changed, and the checked-in seed CALLS it — so the old seed cannot compile
against the new runtime at all, which is the same hazard as removing a runtime
function in one generation and worse in kind. The bootstrap crossed it by
building generation 1 against the **old** runtime, emitting generation 2 with
it, and compiling that against the new one; the committed state is consistent
and `fixedpoint.sh` reproduces it, but the transition itself is not something
the normal reseed does.

⚠️ **A defect is not the only thing a report can be.** `defects.sh` carries the
reports themselves — including ones that turned out to describe a rule working
as written, which it marks `SPECIFIED` rather than fixed — and several of the
checks there exist because neither corpus can hold them. A report that divides
the processors with no single right answer belongs there; a report where the
interpreter is right belongs in `conformance/`, and the compiled back end
failing it is a **compiler gap**, which `conform.sh` counts as a failure rather
than a report.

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
