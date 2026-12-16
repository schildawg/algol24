# Finished proposals and plans

A proposal lands here when its subject is **settled** — built, or decided
against. It is kept rather than deleted because the measurements in it are the
reason the thing looks the way it does, and because a proposal is the only
place that records what was considered and rejected.

⚠️ **A REJECTED PROPOSAL LANDS HERE ONLY ONCE SOMETHING REPLACES IT**, and
that is the distinction the word "settled" is carrying. A refusal with nothing
in its place is a question still open, and open questions live in the root
where they are read. `PROPOSAL-CONCURRENCY.md` is the first of this kind: it
was rejected by `PROPOSAL-THREADS.md`, which answered its one objection to
coroutines on the merits, so the question it asked is no longer waiting on
anybody. Its header says what survived, and half of it did.

⚠️ **Landing here does not mean every question in the document is answered.**
Several carry open questions that were future work when the proposal was
accepted and still are. Each file's header says what it decided, when that
landed, and what remains — read the header before assuming the body is
history.

A proposal that is still **open**, or that was refused with **nothing in its
place**, stays in the repository root. Those are live documents; these are not.

| | decided | what remains |
| --- | --- | --- |
| `PROPOSAL-GC.md` | v0.2.0 — a precise collector under every processor | four questions about arena sizing and region lifetimes |
| `PROPOSAL-VM.md` | v0.2.0 — `algvm`, a third processor | the bytecode artifact, a `case` jump table, and whether 25 fps suits the Inn |
| `PROPOSAL-RUNTIME-LOCATION.md` | v0.2.4 — a runtime error names its file and line | the call stack, deliberately deferred |
| `PROPOSAL-COLLECTABLE-TEXT.md` | v0.2.6 — every String and Char is swept | the value representation, which this deliberately did not change |
| `PROPOSAL-CHAR-EQUALITY.md` | v0.3.0 — a Char equals a one-character String | nothing; the `as` observation was never a request |
| `PROPOSAL-REFLECTION.md` | v0.3.1 — a class readable at run time, and written to | whether a serializer needs the enum and subrange tables, which is the library's call |
| `PROPOSAL-DIRECTORY-LISTING.md` | v0.4.0 — `Entries`, [RT-026]'s fifth directory built-in | whether the library's three `external`s come out, which is its own call |
| `PROPOSAL-LIBRARY-PATH.md` | v0.2.1 for the module path, v0.4.0 for the shims [FUN-017] | whether `--compile` copies a used unit's shims, and a `--where` flag |
| `PROPOSAL-BYTECODE-IMAGE.md` | v0.5.0 — a compiled program as a file | nothing checks an image against its source's age, and the whole file is in memory twice while it decodes |
| `PROPOSAL-SINGLE.md` | v0.5.1 — the binary32 **format**, and not a type | whether `var S : Single` ever earns its place, and whether `Half` follows |
| `PROPOSAL-CONCURRENCY.md` | **rejected**, by `PROPOSAL-THREADS.md` answering its one objection to coroutines | the rule it asked for — what the execution model IS — was never written, and the re-entry convention is untouched |
| `REPORT-CARRIERS.md`, `.patch` | v0.8.6 — five defects `prism` reported in 0.8.5, all fixed; the patch was not taken verbatim | nothing |
| `PLAN-0.1.6.md` | v0.1.6 — four items | nothing |
| `PLAN-0.2.4.md` | v0.2.4 — sixteen defects, all closed | nothing |

Still live, in the root:

| | |
| --- | --- |
| `PROPOSAL-THREADS.md` | **open.** Levels 1 and 2 are built — the core's coroutines in v0.7.0, the library's virtual threads in `algol24-library 0.4.1`. Level 3, carriers, is designed so that nothing above forecloses it, priced at +15%, and **not built**: its first step is an experiment rather than a build |
| `PLAN-THREADS.md` | **open.** Every increment of levels 1 and 2 is done, the library's half included. What remains is level 3, which this plan deliberately does not cover |

⚠️ **NEITHER THREADS DOCUMENT MOVES HERE YET, and level 2 being built is not
what decides it.** `PROPOSAL-THREADS.md` proposed three levels and the third is
unbuilt, so its subject is not settled; `PLAN-THREADS.md` is the plan those two
levels were built from and stays beside it. The rule below — that a downstream
project's adoption is not part of the test — is about whether a consumer *took
up* what was built, and says nothing about a level the proposal itself still
describes as future work.

⚠️ **AND BOTH ENTRIES WERE STALE FOR A DAY**, saying level 2 was "proposed and
not built" after `algol24-library 0.4.1` shipped it and v0.7.3 pinned it —
while `PLAN-THREADS.md`'s own text already said "levels 1 and 2 are built now".
A table that indexes live documents can disagree with them, and nothing checks
it.

⚠️ **A DOWNSTREAM PROJECT'S ADOPTION IS NOT PART OF THE TEST.**
`PROPOSAL-REFLECTION.md` sat here for two releases after it was built, because
the library's `testing` had not taken up the `reflect` unit written on top of
what it proposed — work the core cannot do and must not decide, every project
using the language having its own maintainer. Every item that document asked
the CORE for shipped in v0.3.1. The test is whether what a proposal
*proposed* has been built, and nothing else.
