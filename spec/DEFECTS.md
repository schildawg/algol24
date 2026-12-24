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

**This annex held thirty-nine defects and holds none.** Every one has been
fixed and its reproduction removed. That is a statement about today and not a
claim about the implementation being finished — and this file has already shown
how short "today" can be: it said the same thing for about an hour after v0.7.2
and was contradicted before the ink was dry, and again for a week after v0.8.12.

The last was **DEF-44**, the machine faulting at a coroutine's first switch
when a collection landed there and a frame's local, not a global, held the
coroutine. While a coroutine runs, its object holds its resumer's record, so a
coroutine held only by the resumer's locals was a cycle nothing rooted, and a
collection inside it unmapped the stack it was running on — on the machine and
compiled alike, though only the machine was reported. The execution record
names its coroutine now, so marking any record marks the chain.
`conformance/0275` is the case, and the fix was confirmed as the entry asked:
`--collect` 1, 2, 50 and 1000 and the default, both dispatch loops, and ten
thousand coroutines held in a List. Pre-existing — a v0.7.5 machine faults
identically — and v0.8.11's growth policy is what put a collection at that
moment often enough to meet.
Found by `algol24.com`.

⚠️ **DO NOT READ AN EMPTY ANNEX AS A CLEAN BILL.** The last six closed were
each invisible to a different thing, and none of them to a gate here:

| | what hid it |
| --- | --- |
| **DEF-34** `Val` read `strtod`'s numbers | the scanner never sends it the disagreeing forms |
| **DEF-35** a deduced type invisible above its declaration | a *written* type was visible, so only an un-annotated program met it |
| **DEF-40** boxed locals never reclaimed | output cannot see a leak, and the scale cases had been written to avoid this one |
| **DEF-41** a class in a body stubbed when compiled | only the C back end, and only for a declaration no case had put in a body |
| **DEF-42** a raw pointer compared after its object was reused | every instrument either hid it or moved it, and marking was complete the whole time |
| **DEF-43** a negative `int` returned from C read as a huge positive | no conformance run has libffi, so no case in either corpus can make a foreign call at all |
| **DEF-44** a running coroutine collected under itself | only a collection at its first switch met it, and the old interval put one there rarely |

⚠️ **DEF-43 IS THE ONE THE CORPUS STRUCTURALLY CANNOT HOLD.** A C function
returning `int32_t` or `int` answered **4294967294** for -2, because every
integer foreign type was declared to libffi as 64 bits and a 32-bit return leaves
the upper half of the register unset. Every POSIX `-1` and every negative
`SDL_Init` arrived that way, so `if F () < 0` could never fire — and *nothing in
either corpus could have found it*, because a conformance run is a build without
libffi [INI-008] where no library is opened at all. `Int32` is the fix, as a name
for that format in a foreign declaration and refused everywhere else, which is
`Single`'s own treatment [TYP-014]. Found by a release's own choice of a negative
return code, not by looking.

⚠️ **AND IT WAS THE RETURN AND NOT THE ARGUMENT, which is why years of working
foreign calls said nothing.** A 64-bit value passed where C declares an `int` is
truncated by the callee exactly as C would truncate it, so every call that only
*passed* integers was correct. Only a negative answer was ever wrong.

⚠️ **DEF-42 IS THE ONE TO REMEMBER THE SHAPE OF, AND v0.7.3 NAMED ITS CAUSE
WRONG.** `closing_co` is a raw `ObjCoroutine *` compared by IDENTITY, and
`alg_coroutine_close` saves and restores it around the resume — so a cleanup
that **raises** during a close jumps past the restore and leaves it naming a
coroutine that is over. Harmless until the body is handed out again, at which
point the next coroutine at that address answers `closing_co == co` and its
first `Yield` reports `A coroutine cannot yield while closing.` about a close
that finished before it existed. `obj_release` forgets the pointer now, which
is the rule the text cache already carried one layer down: **any cache keyed on
an ADDRESS must be dropped when the block is released.**

⚠️ **IT WAS NEVER A MARKING FAULT, and the argument that it was is worth
reading as a lesson in good reasoning from a false premise.** Collecting at
every safe point failed while never collecting passed, which says — correctly —
that the rate is innocent and reachability is at fault; both sessions working on
it concluded marking. What settled it was a checker that asks, after marking and
before sweeping, whether any live container still names an unmarked object:
across sequences, cells and instances it answered **complete** on the failing
run. Nothing was unmarked. A dangling pointer was being compared, which no
marking check can see and `ALG_POISON=1` hides perfectly, a withheld body being
unable to impersonate anything.

⚠️ **AND EVERY OTHER INSTRUMENT MISLED.** It moved under observation — an
`fprintf` in the release path changed which test failed — and it resisted
reduction, because cutting anything out changed the allocation schedule. The
C dispatch loop having no safe point was a REAL defect found along the way and
fixed in v0.7.3, and fixing it moved the default clear of the failing band,
which is why v0.7.3 reported this closed and was wrong. A defect whose symptom
moves when the schedule moves cannot be called fixed by a green run at one
schedule; the sweep that found it is the sweep that has to confirm it.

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
