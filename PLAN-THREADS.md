# Plan: coroutines, virtual threads and carriers

**Status:** open, and the design is settled. Written 2026-12-12.

**Implements** `PROPOSAL-THREADS.md`, which carries the argument, the
measurements and the lineage. This carries the work: what the core builds, in
what order, and what `algol24-library` builds over it. Where the two documents
differ, the proposal's open questions 4 and 5 are answered here and the
proposal is the older text.

**Decided:** all three levels are wanted — coroutines, virtual threads for
scalability, and operating-system carriers to divide the work between cores.
Levels 1 and 2 are built now. Level 3 is not built here and its primitives are
named so that nothing in 1 or 2 forecloses it — and the experiment that
document asks for before any of it is built has now been **run**, in
`spike/carriers/`, with its findings at the end of level 3's section.

---

## The decisions this records

| | |
| --- | --- |
| **`finally` comes first.** | It is wanted on its own, and the core gets paid back the day it lands: `vm/Vm.a24`'s `NestedRun` hand-writes one and `compiler/Interpreter.a24`'s `ExecuteBlock` keeps two copies of one. |
| **The counted `for` keeps one variable; `for … in` becomes its pass's own.** | C#'s line. The `for … in` form has two answers across three processors today and the counted form has one, unanimous — so this is a defect fix and not a change to what any program means. Answers the proposal's open question 4. |
| **`Thread`, `CriticalSection` and the scheduler are the library's, at level 3 too.** | They need no syntax and can be written in Algol-24 over core primitives, so they should be. Answers the proposal's open question 5, against its leaning. |
| **Level 3 is in scope.** | So §9's *"the scheduler moves into the runtime"* is replaced by a list of primitives the core owes, and the library's `threads.a24` is durable rather than a staging post. |

### The rule that divides the work

**A language change is the core's. Something the core itself uses is the
core's. Anything else that can be done in the library should be.**

⚠️ **ANYTHING NEEDING A KEYWORD OR A DECLARATION FORM IS THE CORE'S BY
DEFINITION**, because the core defines the grammar — no measurement required.
That settles `finally` and, if it is ever wanted, `threadvar`. The converse
settles `Thread`, `CriticalSection` and `Event`: they need no syntax at all.

| | where | why |
| --- | --- | --- |
| `finally` | core | a keyword, and the core uses it |
| the `for … in` variable rule | core | a language change; amends [DCL-008] |
| `Coroutine`, `Yield`, `Close` | core | built-ins, and a C stack switch is unwritable in Algol-24 |
| `Next`/`Current`, walked lazily | core | changes what `for … in` means |
| `Thread`, `Spawn`, `RunThreads`, `Sleep` | **library** | writable over `Coroutine` |
| `CriticalSection`, an event | **library** | a flag and a queue |
| the scheduler | **library** | a queue and a loop |
| carriers, park/unpark, per-carrier allocation, stop-the-world | core | unwritable in Algol-24 |
| interlocked operations, `threadvar` | core | unwritable; a keyword |
| **the runnable queue and its policy** | **library** | buildable over park/unpark and interlocked, so the rule says it must be |

⚠️ **THE QUEUE IS THE LIBRARY'S, AND AN EARLIER DRAFT OF THIS TABLE CONTRADICTED
ITSELF ABOUT IT.** It gave the core "a shared runnable queue the carriers take
from" and the library "the scheduler", which cannot be split that way: a
work-stealing scheduler **is** a queue policy, so a core-owned queue leaves the
library a loop that cannot choose its own policy, and "the scheduler is the
library's" becomes a claim about a file rather than about a decision.
`algol24-library` raised it and is right. The rule settles it without
preference: the queue can be built in Algol-24 over park/unpark and an
interlocked compare-exchange, so it must be. **What the core owes is park,
unpark and interlocked — not a queue.**

---

## Increment 1 — `finally`

```
TryStmt = "try" Statements
          ( "except" Handlers [ "finally" Statements ] | "finally" Statements )
          "end" .
```

The statements run once whenever control leaves the `try`: falling off the end
of the body or of the handler that ran; `Exit`, `break`, `continue` or a `goto`
that leaves it; a raise, after the handler that caught it or, where none did,
before the raise goes on. A raise inside them replaces whatever was leaving.
**Leaving a `finally` by `Exit`, `break`, `continue` or `goto` is refused where
it is written** — `Can't leave a 'finally' by 'Exit'.` and its siblings — which
is the Resolver's check, as [STM-024]'s is. Java permits a `return` there and
silently discards the exception; C# refuses it, and so does this.

**Adding the keyword touches four places and the fourth is the one that gets
forgotten.** `compiler/TokenType.a24`; `Scanner.a24`'s `Keywords`;
[LEX-010]'s list, whose count goes from 44 to 45; and
`vscode/syntaxes/algol24.tmLanguage.json`, because `spec/spec.sh` checks that
every keyword is coloured by some rule there — three keywords once sat in that
file coloured by nothing and the older check passed them. The word is free:
nothing in `compiler/`, `vm/`, the library, `prism` or `shroom-slots` uses it
as a name.

**Per processor**, each hooking into machinery that already exists:

| | |
| --- | --- |
| the tree walker | `Exit`, `break`, `continue` and `goto` already travel as host raises — `Return`, `Broke`, `Continued`, `Jumped` — so every way out arrives at one place. The `finally` is a catch-all that runs the statements and re-raises what arrived. |
| the C back end | already emits `alg_pop_frame()` at each jump out of a `try`. The `finally` is emitted where those pops are, and on the raise path in the frame's handler before the raise goes on. |
| `algvm` | marks the region in the handler table as it marks a `try`, runs the block on the way through `Unwind`, and emits it before each jump that leaves the region. |

**And it pays the library back before a thread exists**, which is its own
account of why it wants this first:

| | |
| --- | --- |
| `fileffi.c` has a fixed 32-handle table, and `file.a24`'s `ReadAll` closes its `InFile` **on the normal path only** — a raise between leaks one of the 32. `Entries` has the same shape with `Directory` | read from the source, **not reproduced**: forcing the raise is awkward |
| none of the four interactive examples guards its teardown — one `CloseCrt ()`/`CloseGraph ()` each and no `try`; `crtffi.c` has no `atexit`, and `tty_restore` runs only from `CloseCrt`. A raise inside an event loop leaves the user's terminal in raw mode | also **not reproduced**: that harness has no tty, which is why `crt`'s own tests cannot see it either |
| `graph.a24` holds 26 `StampTarget` set-then-restore pairs, and `crt.a24` 42 `InitCrt` sites in tests where a failing assertion leaves the mode set | counted |

The measured/read distinction is theirs and is kept: the first two follow from
reading the code, and `try … finally CloseCrt (); end` is the fix either way.

⚠️ **AND IT TAKES TWO COMMITS TO USE IT IN OUR OWN SOURCES.** A new keyword
cannot appear in `compiler/*.a24` or `vm/*.a24` until the checked-in seed lexes
it, so the generation that introduces `finally` is written without it. Replacing
`NestedRun`'s hand-written one — catch into `Failed`/`Blew`, put eleven pieces
of state back, re-raise — and `ExecuteBlock`'s doubled scope restore is the
commit *after* the reseed. Both are worth doing: `NestedRun`'s comment records
the bug that came of not having one.

**Cases:** `conformance/0259` every way out; `0260` a raise in `finally`
replacing what was leaving; `0261` `except` then `finally` in one `try`;
`refusals/0202` the four jumps out of a `finally`; `refusals/0203`
`var Finally := 1;`.

---

## Increment 2 — the `for … in` variable is its pass's own

**The rule.** The variable of `for var X in C` is a fresh variable on each
pass, as the locals its body declares already are, and a subprogram declared in
the body captures the pass it was made in. A counted `for` keeps one variable
for the whole loop.

**It amends [DCL-008]**, which today says a `for`-header variable "belongs to
the loop, **in both forms**, and is not visible after it ends" — scope, not
lifetime. The two forms keep that scope and part on lifetime, and the rule has
to say which is which and why: the counted variable is the program's own,
declared and stepped in the header, where the `for … in` variable is handed
over once per element.

**Only `algvm` changes.** Measured on 0.5.7:

| | tree walker | compiled | `algvm` |
| --- | --- | --- | --- |
| a closure per pass over `[1,2,3]` | `11 22 33` | `11 22 33` | **`13 23 33`** |

**The site, and it explains itself.** `compiler/VmEmitter.a24:3646`:

> // The loop variable is declared ONCE and assigned per iteration. A fresh one
> // each time would want a scope per iteration, and nothing in this language
> // can observe the difference -- there are no closures over it yet, which is
> // the only thing that could.

That premise is false and names exactly what falsifies it. The per-iteration
write below it is `OP_SET_BOX` into the standing cell, so every pass shares one
box and every closure captures it. The change is **a fresh cell per pass**
instead of a write into the old one — the same pair of instructions `prism`'s
P-2 was about, used the other way round. **A non-boxing frame needs nothing**:
nothing there can capture, so one slot is unobservable and the emitter keeps
it, which is the half that comment got right and what keeps this small.

The comment is rewritten rather than deleted, in the house style: what was
believed, and what disproved it.

**Case:** `conformance/0263`, the table above with one answer from all three.

---

## Increment 3 — `Coroutine`, `Yield`, `Close`, and the lazy walk

The surface is the proposal's §1–§3 unchanged: `Coroutine (Body)`,
`C.Resume () : Boolean`, `C.Current`, `C.Done`, `C.Close ()`; `Yield ()` and
`Yield (V)`; and `Next`/`Current` as the **sixth** structural protocol, beside
`Contains`, `ToString` [CLS-009], `Elements` [TYP-011], `Compare` [VAL-014] and
`Get`/`Put` [COL-003]. `Elements` wins where a class declares both, so
[STM-009]'s snapshot guarantee keeps its own meaning and nothing that walks
today walks differently; a class with only `Next`/`Current` is
`Can only iterate a collection or a String.` today, so the protocol turns an
error into a walk and changes no working program.

⚠️ **DETECTION REQUIRES BOTH MEMBERS, AND A REAL CLASS IS WHY THAT HAS TO BE
WRITTEN DOWN RATHER THAN ASSUMED.** The walk is
`while B.Next () do begin X := B.Current; S end`, so a class offering `Next`
alone satisfies nothing: there is no element to bind. Keying detection on
`Next` by itself would be a **silent wrong answer** rather than a refusal —
`file.a24:840` declares `function Next () : String` on `Directory`, with no
`Current`, so such a class would become iterable and answer a **String where
the loop wants a Boolean**, every non-empty name being truthy and the walk
ending only at the empty string. `algol24-library` found it by auditing its own
thirteen units against this design and asked rather than discovering it later;
`Directory` is the one class in all of them that would have been taken. It
satisfies the protocol under the two-member rule, which is the rule, so there
is nothing for them to change.

### `Close` needs a rule of its own, not a bullet

`Close` resumes a suspended coroutine with its `Yield` answering by
**unwinding**: every `finally` between the `Yield` and `Body` runs, innermost
first, and **no handler matches the unwind**. That is a new kind of control
flow. [STM-020] makes a runtime error catchable and [STM-017]/[STM-018]
describe handler selection with no notion of something unselectable, so this
wants its own numbered rule saying there is a non-raise unwind, that handlers
do not see it, and that `finally` does. Python's `GeneratorExit` had to stop
inheriting from `Exception` for the same reason.

### The switched state, audited

Every mutable module-level piece of `algol.c` was classified. Six are
per-execution and the switch exchanges them:

| | |
| --- | --- |
| `alg_root_stack`, `alg_root_top`, `alg_root_room` | the shadow stack of roots |
| `alg_holds`, `alg_hold_top`, `alg_hold_room` | the temporaries held for a statement |
| `frames` | the chain of `try` frames |
| **`renders`, `render_count`, `render_room`** | renders released at the next safe point |
| **`text_tail_text`, `text_tail_len`** | the block `concat` last wrote |
| **`text_scratch`, `text_scratch_at`** | the four buffers a number renders into |

⚠️ **THE LAST THREE WERE NOT IN THE PROPOSAL, AND TWO OF THEM ARE JUSTIFIED IN
THEIR OWN COMMENTS BY A PREMISE A COROUTINE REMOVES.** The proposal's reason
for everything else — *"shared, and safely so, because one execution runs at a
time"* — is right about the arena, the registry, the free lists, the four
content-keyed caches and the intern tables. It is the wrong reason for these:

- **`renders`** is released at the next safe point, sound because *"a render is
  produced and consumed inside one expression — so no render is live across the
  point that releases it."* A coroutine suspended mid-expression holds one
  across another execution's safe point, and `release_renders` calls
  `text_release` on it: a **use-after-free** in heap text, silent without
  `ALG_POISON=1`.
- **`text_tail_text`** lets repeated `+` extend in place when the left operand
  is exactly the block `concat` last wrote. Two coroutines each building a
  string ping-pong that one slot so neither ever matches, and **every `+`
  allocates afresh** — the quadratic cliff the doubling exists to prevent. Not
  a wrong answer: a Value carries its own length, so extending in place never
  changes what an existing Value reads, and no yield can occur inside `concat`.
  16 bytes a coroutine, and worth switching for the cost alone.
- **`text_scratch`** is four 64-byte buffers handed out round-robin so that
  rendering a number allocates nothing. Its invariant is that no caller keeps
  one, which today is a property of the call graph: the one place rendering runs
  guest code — `as_text` on an instance with `ToString`, `algol.c:6525` — calls
  out first and renders after. Switch it at 256 bytes a coroutine, or prove no
  scratch pointer crosses a yield and write **that** reason into the design.
  Either is fine; leaving the old reason in place is not.

### How it is switched — ONE STRUCT, SWAPPED BY ONE FUNCTION

The six stay **plain globals**, used inline exactly as they are today, and the
switch copies them out of and back into a struct. Nothing becomes a pointer
read and no declaration site is edited.

⚠️ **THAT IS WHAT THE RUNTIME CONTRACT ALREADY REQUIRES, so it is not a
concession.** `algol.h` says the depth is *"read and written DIRECTLY by
generated code — `int32_t r = alg_root_top;` to save, `alg_root_top = r;` to
restore — because a block boundary is far more common than a declaration and a
call per brace is a cost the generated code should not carry"*, and `alg_root`
and `alg_hold` are `static inline` for the same reason. `ctx->root_top` would
put an indirection on the hottest line the emitter writes, which is the cost
that contract exists to refuse. `prism` asked for this shape to keep its patch
mergeable and it happens to be the only shape the contract permits.

⚠️ **AND IT MEANS LEVEL 2 PAYS NO THREAD-LOCAL COST AT ALL, which is better
than the figure this plan carries.** The proposal's deciding cost is *"+15% on a
call-heavy compiled `Fib (27)` with the per-execution record made thread-local"*.
A struct copied at the switch is not thread-local: the globals stay globals,
one execution runs at a time, and the swap costs a dozen word stores against a
register switch already measured at 22 ns. So the +15% belongs to **level 3**,
where carriers run concurrently and a plain global stops being sound — and
re-measuring TLS on Linux stays the first thing level 3 does, as the end of this
plan says. Nothing about that is free at level 3 merely because it is free here.

### What `prism` asked for, so the merge stays cheap

Their hand edits are `vmc/prism.patch`, 48 hunks: 30 in `algol.c` — arithmetic
and comparison fast paths in `alg_int`/`alg_double`/`alg_bool`, name and member
caches around `alg_stricmp`/`alg_property`/`alg_responds`, a fast path in
`alg_param_of`, and the collection trigger in `alg_collect` plus a
`prism_collect_due` reading the holds and live text bytes — then 9 in
`dispatch.c`'s loop body, 8 in `Vm.c`, 1 in `algol.h`. Four requests, all
accepted, none of which costs the core anything:

| | |
| --- | --- |
| the struct swap above | their inline fast paths keep reading plain globals |
| **the collector's walk over suspended coroutines is its OWN function**, called from `alg_collect` rather than restructured into its body — and if the trigger needs every coroutine's holds counted, that is a function too | `prism_collect_due` then has one call to adopt instead of a conflicting body |
| the VM's register exchange stays **out of `dispatch.c`'s loop body** — in `Vm.a24` beside `NestedRun`, or a helper the loop calls only at the switch | this is what the note below already promised, now with the file named. `vm/dispatch.c` is GENERATED by `vm/dispatch.sh`, so whether anything lands in that loop body is entirely the core's choice |
| the arithmetic, comparison and lookup functions are **not touched** | nothing in this increment needs them |

⚠️ **THE SECOND REQUEST IS THE ONE WITH A DESIGN CONSEQUENCE, and it is a
good one.** A collection trigger that reads *the holds* has to read **every
live coroutine's** holds once holds are per-execution — so the function
`prism_collect_due` needs is a function the core needs anyway, and writing it
as one rather than as a loop inside `alg_collect` is how both get it. A
consumer's merge constraint and the core's own factoring agree here.

### Per processor

| | |
| --- | --- |
| compiled code | nothing beyond the runtime; `Coroutine` and `Yield` are `alg_*` functions like every other built-in |
| `algvm` | its registers are module-level and `NestedRun` already saves and restores them around a re-entry. A coroutine running VM code keeps its own set and its own value stack, and the switch exchanges them. It cannot be done in VM data alone — a `Yield` inside a `ToString` or a `Sort` comparer is below a host call on the C stack |

⚠️ **KEEP THE MACHINE'S CHANGE IN ONE PLACE, BECAUSE A CONSUMER CARRIES A
PATCHED `algvm`.** `prism` runs a hand-edited machine in `prism/vmc/`, its edits
marked `prism:` and merged into each release three ways by `vmc/upgrade.sh`. A
register set per coroutine spread through the dispatch loop is a painful merge
for them; the same change confined to one save-and-restore — the shape
`NestedRun` already has — costs the core nothing and spares it. This is a
request about *where* the code goes rather than what it does, which is the
cheapest kind to honour.
| the tree walker | its coroutine *is* the host's, running the evaluator on the new stack, as its `Length` is host `Length` [FUN-011] |

**A raise crosses the switch by being carried, not jumped.** `Resume` installs
a frame at the bottom of the coroutine's own chain; an uncaught raise lands
there on the coroutine's stack, is recorded, and the switch back delivers it to
`Resume`, which raises it again on the resumer's stack. A `longjmp` from one
stack into another is undefined and is never made.

**The collector scans every live coroutine** — a suspended one's roots are its
own shadow stack and holds, which its object keeps. A coroutine unreachable
while suspended is collected and its stack unmapped, and its `finally`s do not
run; a coroutine that wants them run is closed. No program code runs inside the
collector, which is what keeps a collection from raising, allocating or
yielding.

**The stack is reserved, not allocated.** `mmap`, or `VirtualAlloc`, with a
guard page under it, and the operating system commits pages as they are
touched. The switch is written by hand — callee-saved registers and `sp`,
measured at 22 ns against `swapcontext`'s 1,140 — on AArch64 and x86-64, and
Windows uses `CreateFiber`/`SwitchToFiber`.

### `Yield` answers whether it gave way

`Yield` is a **function**, not a procedure: it answers `true` where it gave way
to a resumer and `false` where there was none. Both counts answer it, so a held
`Yield` [FUN-011] does too.

⚠️ **THIS IS THE ONE PRIMITIVE THE LIBRARY CANNOT DO WITHOUT AND THE FIRST
DRAFT DID NOT HAVE.** `graph.Delay` calls `SDL_Delay` and `crt.Delay` a
`nanosleep` in C; both block hard, both sit in every animation and event loop
anyone writes, and under level 2 either one stops **every** virtual thread.
`threads.a24` exporting a `Sleep` does not help, because the call already
written says `Delay` — and making `graph` or `crt` depend on `threads` would
force every consumer to write `uses threads` merely to draw, and make a bare
`Delay` ambiguous between three units [MOD-013]. So `Delay` has to be able to
ask whether it is on a scheduler **without importing anything**, and give way
until its deadline if it is:

```algol24
var Until := clock () + Ms / 1000.0;
if Yield () then while clock () < Until do Yield ();
else CrtNap (Ms);
```

⚠️ **`clock ()` ANSWERS SECONDS** [RT-012], so a deadline in milliseconds
divides. The first draft of that snippet wrote `clock () + Ms` and was wrong by
a factor of a thousand; `algol24-library` caught it and carries the trap in its
own guidance, having paid for it once already.

**And the function form is not merely the economical shape, it is the only
correct one** — which is a better reason than the one the core first gave for
it. The question is not *is there a scheduler* but *am I, at this call site, on
something that can give way*, and those differ in the case that matters:
`graph.Delay` is called from inside a thread **and** from the main program, in
the same run of the same program. From a thread there is a resumer and it must
give way; from the main program, the one that called `RunThreads`, there is none
and it must nap. A global predicate answers one thing for both. `Yield ()`'s
answer is per-call-site and dynamic, which is exactly the distinction `Delay`
needs.

**A core yielding sleep would be the other answer and it is foreclosed by the
decision above.** A sleep that parks a thread until a deadline has to take it
off the runnable queue, and the queue is the library's — so the core cannot
implement one, and the question is all it can offer. That is not a compromise;
it is the division being consistent.

It also answers the proposal's open question 2, which saw the gap and chose the
lenient bare `Yield ()` to avoid it: *"Erroring would be stricter, and would
make library code ask first — which needs a way to ask, a second built-in."*
There is no second built-in. `Yield` answering what it did is the way to ask.

**The cost is that a waiting thread stays runnable** and spends a scheduler
turn per pass checking its clock. For frame pacing, which is what `Delay` is
for, that is the behaviour wanted; for a long sleep it is waste.

⚠️ **AND THE WAY OUT OF THAT WASTE IS A RESUMER'S BUSINESS, NOT A RESERVATION
IN THIS RULE.** `Yield (V)` sets `Current` and gives way; **what the resumer
makes of `Current` is the resumer's**, and the language already has two readings
of it — a `for … in` makes it the loop variable, and the library's scheduler may
read a Double as *do not resume me before this clock value*. So `graph.Delay`
can write a bare Double with no import and no knowledge of who reads it, and the
core reserves nothing.

The library asked for the reservation to live here, at `Yield (V)`, and it
should not: the scheduler and its policy are the library's by the decision at
the top of this plan, and a core rule stating what a Double *means* to a
scheduler would put that policy back in the core. It is documented at
`RunThreads` instead.

⚠️ **AND A BARE `Yield ()` IS AN ELEMENT TO A `for … in` RESUMER, WHICH IS THE
SIXTH PROTOCOL MEETING THE SECOND BUILT-IN.** `Yield ()` answering `true` means
*a resumer exists*, not *a scheduler exists* — and a lazy walk is a resumer.
Both steps are **what this design says**, read off it and not run: §3 proposes
that `for var X in B do S` runs
`while B.Next () do begin X := B.Current; S end` with `Next` as `Resume`, and §1
proposes that `Current` is `nil` after a bare `Yield ()`. Put together, a
coroutine that something walks, whose body calls a waiting verb deep inside it,
hands the walk an iteration per yield carrying `nil` as the element — **and the
wait then completes at the consumer's pace rather than the clock's**, because
the coroutine only advances when the consumer pulls again.

The general statement is wider than waiting: **any bare `Yield ()` inside a
coroutine that a `for … in` walks is an iteration of that loop.** A waiting
verb is the common case, and the proposal's own reason for the bare form — that
`MakeOrb` may say it after each band and be called from a loader's coroutine —
is another.

**This needs nothing from the core and must not get it.** Distinguishing a
scheduler from a lazy walk means knowing what a scheduler is, which the decision
above deliberately takes out of the runtime; and a `for … in` is a truthful
*yes* to "can I give way", so the call-site question is answered correctly and
is merely useless to a waiting verb. `algol24-library` found it after the design
was agreed, declined a guarantee when offered one, and carries it as a
documented constraint on `graph.Delay`, `crt.Delay` and its own `Sleep`. **The
failure is loud rather than silent** — a visible loop full of nils — which is
the one merciful thing about it.

⚠️ **NOTHING IN THIS SECTION IS MEASURED, AND THE CORE'S OWN READING OF ITS OWN
DESIGN IS NOT A STRONGER CLASS OF EVIDENCE.** The author checking a document
against itself is still a reading; none of these built-ins exists, so neither
half can be run. Both are to be re-checked against the shipped protocol before
either reaches a doc comment. `algol24-library` insisted on that distinction
after the core had claimed its check as a verification, which is the same line
the core had drawn around *their* `finally` evidence a day earlier — and it is
the week's lesson in both repositories, so it is written here rather than
assumed.

**A generator is untouched**, which is what makes the reading safe at all: it
is resumed by `for … in` and never by the scheduler, so a coroutine yielding
Doubles walks exactly as it reads. A program that writes its own scheduler gives
the Double no meaning, and `Delay` spins there — the behaviour it has today.

⚠️ **BUT A THREAD'S `Current` IS THEN NOT FREE FOR THE PROGRAM, AND THE CORE
FIRST CLAIMED OTHERWISE.** The argument for the reading was that a thread's
`Current` "has no consumer but its resumer". `prism` pointed out the obvious
consumer: the program itself. Reporting a loader's progress as
`Yield (Fraction)`, a Double between 0 and 1, is the natural thing to write —
and the scheduler would read it as a clock value already in the past, so it is
harmless rather than a stall, but it is *taken*. **So the cost is a thread's
yielded value, not merely a Double nobody wanted**, and progress goes through a
field on the thread instead. That has to be said at `RunThreads` and in
`Thread`'s own documentation, because a program writing `Yield (0.5)` and
getting nothing wrong but nothing useful is exactly the kind of quiet that this
language's diagnostics exist to avoid.

**There is a cheaper policy, it is the library's to choose, and it is
undecided.** Read a **negative** Double as the deadline, negated:

```algol24
Yield (-(clock () + Ms / 1000.0))
```

`clock ()` answers seconds since the epoch, so a real deadline is a large
positive number; negating it leaves a progress fraction in 0 … 1, a count, an
index and any plausible clock value free, and takes only *a thread yielding a
negative Double meaningfully*. `graph.Delay` can still write it with no import,
a negation needing nothing. The library proposed it rather than asking, since it
needs nothing from the core, and has recorded it **unmeasured and undecided**
beside the field option — to be weighed when `RunThreads` is actually written,
because a field may simply be better than any reading of `Current` at all.
⚠️ **AND THE PRIOR QUESTION IS WHETHER ANYTHING WANTS A THREAD'S `Current` AT
ALL, WHICH IS CHEAPER THAN EITHER POLICY.** `prism` said it would report
progress through a field regardless. If nothing anybody has named wants
`Current`, then the plain positive deadline is free again and the negation is
not worth its oddity — so the order is to establish that first and choose a
policy only if the answer is yes. **Measurement before policy**, which the
library arrived at from `prism`'s field intent and which supersedes the
weigh-the-two-options framing this paragraph first carried.

⚠️ **ASKED AND ANSWERED: NOTHING IN `prism` WANTS A THREAD'S `Current`.** Its
loader progress goes through a field, and it walks no thread with `for … in`.
So the **plain positive Double** is free from the only consumer that had named
a use, and the negation is not worth its oddity for them.

**That does not decide it, and the decision is still the library's.** The
scheduler and its policy are theirs by the rule at the top of this plan, so
this is one consumer's answer rather than the answer: a second consumer naming
a use would reopen it, and the library may prefer the negation for a reason of
its own. What the question was for is now settled — there was no measured
demand behind the awkward reading, and the cheap one may be taken.

⚠️ **TWO RESEEDS IN ONE COMMIT, because the interpreter's arm calls the
built-in.** Generation 1 raises `Undefined variable 'Coroutine'` and emits an
`alg_error` stub into `Interpreter.c`; generation 2 is the first that works.
`fixedpoint.sh` is what confirms it.

**Cases:** `conformance/0250`–`0258` and `0262` as the proposal lists them, with
two sharpenings. **`0257` must make the other side render at least four numbers
while the first coroutine is suspended, and reach a safe point**, or it goes
green against a switch that has forgotten `text_scratch` and `renders`.
**`0258`'s ten thousand suspended coroutines** is also the test that the
per-coroutine cost is what this design claims.

---

## What the library builds

`algol24-library`'s own call, over the core primitives above. Nothing here needs
syntax, which is why it is the library's.

| | |
| --- | --- |
| **`threads.a24`** | `Thread` with `Execute`, `Start`, `Terminate`/`Terminated`, `WaitFor`, `Finished`, `Synchronize`; `Spawn (Body)`; `Sleep (Ms)`; `RunThreads (Deadline)` |
| the scheduler | a queue of coroutines and a loop. `Start` makes the coroutine of `Execute` and queues it; `Finished` is its `Done`; `RunThreads` gives each runnable thread a turn until the deadline |
| waiting | `CriticalSection` — `Enter`, `Leave`, `TryEnter` — and **`Gate`** with `Signal`, `Reset`, `WaitFor (Ms)`. On one carrier a flag and a queue: nothing blocks, everything that waits yields |
| its own tests | a thread per item of a list, each seeing its own; a section held across a `Yield` keeping a second thread out; `WaitFor` raising what ended `Execute`; `Sleep` in one thread not stopping the others; and **a `Gate` reset while a thread waits at it not losing the wakeup**, which is where every hand-rolled one goes wrong |
| the deadline reading | `RunThreads` documents that a Double yielded to it means *do not resume me before this clock value*, which is what lets `graph.Delay` and `crt.Delay` stop spinning without importing anything — **and that a thread's `Current` is therefore the scheduler's, so progress is reported through a field** |
| **`Queue (Method)`** | Free Pascal's `TThread.Queue`, the asynchronous counterpart to `Synchronize`: hand the work to the main carrier and **keep going**. `prism` asked for it and the reason is throughput — blocking a meshing carrier until the main thread's next frame throws away the parallelism the carrier was for. `Synchronize` stays right for anything needing an answer back |

⚠️ **`Queue` WAS ASKED-FOR-NOT-AGREED IN THIS TABLE FOR A ROUND, AND THE REASON
IS WORTH KEEPING.** The library declined to adopt it on a peer session's relay
of a consumer's ask: its own guidance has the author naming the unit *and the
methods within it*, and a surface is not expanded beyond the methods named nor
its scope derived from any document. **A peer relaying a good ask is not that
naming** — which is the case that rule exists for. The core had written it into
the table as theirs to add, which was an overreach: a design document does not
name a library's surface, and the core has no standing to, for the same reason a
peer cannot hand this session authority its own author has not given. **It is on
the surface because the author named it** — to the library first and confirmed
to the core directly, which is the only thing that could have moved it.

⚠️ **AND `Queue` IS NOT A NO-OP AT LEVEL 2 EITHER, WHICH CLOSES THE QUESTION
`Synchronize` RAISED AND CLOSES IT BETTER.** On one carrier `Synchronize` runs
the body **now** and `Queue` runs it at the **next scheduler turn**, returning at
once — observably different with a single carrier. So both members have honest
level-2 semantics, and `AppendFile.Seek`'s rule is satisfied by both rather than
excused for either. `Queue`'s is a **positive** semantics rather than the
correct-degenerate-case `Synchronize` had to settle for.

That gives the unit a sixth test, and it exists to stop a specific mistake: a
`Queue`d body has **not** run when `Queue` returns and **has** run by the
caller's next turn, where a `Synchronize`d one has run before `Synchronize`
returns. That pair is the whole difference on one carrier, and without the test
someone reads the level-3 description, reasons that with one carrier the two
must be the same thing, and writes `Queue` as an alias. They are not the same
thing.

⚠️ **`Delay (0)` KEEPS ITS EARLY EXIT, AHEAD OF THE `Yield ()`.** `graph.Delay`
presents a frame and returns at once for a non-positive argument, and that stays
where it is: it is a verb people call for the present alone, and turning
`Delay (0)` into a yield point would quietly change what it does. The library's
call, and the right one.

⚠️ **IT IS `Gate` AND NOT `Event`, AND THE RULE IS [MOD-013] RATHER THAN
[MOD-017].** `graph.a24:2307` and `crt.a24:352` each declare a **class** `Event`
and the library's would be a class too, so [MOD-017] — a top-level subprogram
beating a class's member at a bare call — never enters it. The rule that does is
[MOD-013]: a bare name exported by more than one imported module is ambiguous,
and **the refusal belongs to the use rather than to the import**. So the
existing pair is legal and only a bare `Event` in a file importing both is
refused — which is why the deciding fact is that consumers *write* this name:
`REFERENCE.md` documents `constructor Event (Kind, Key, X, Y, …)`. The library
settled the name and its reason: `Gate` rather than `Latch`, because this one
has `Reset` and a latch is one-way everywhere else — `CountDownLatch` opens once
and stays open. `Event` and `Delay` are the only two collisions in the whole
member set, checked across all thirteen units.

⚠️ **AND THE SURFACE IS DURABLE.** A program written to it runs unchanged on
level 3, as a Java program written to `Thread` runs on Loom's: the members do
not change when the scheduler moves onto carriers. So this is not work to be
redone — only what is underneath it changes.

`Synchronize` is **not** a no-op and must not be shipped as one. At level 2
running the body inline *is* the correct semantics for one carrier; at level 3
it becomes "hand it to the carrier that owns the main thread." So it is a
correct degenerate case, and its doc comment should say *correct here,
load-bearing later*. The library has a precedent against the alternative:
`file.a24` **refuses** `AppendFile.Seek` rather than ignoring it, because a file
opened for appending writes at the end whatever its position says — a member
that appears to work and does nothing is worse than one that refuses.

Three things to write by. **Write as if threads are threads** — code between two
yield points runs alone on one carrier and will not on four, so take a section
where state is shared. **A blocking call blocks every virtual thread**, as under
early Java's green threads, so a unit that polls and yields is what level 2
eventually wants. And the one the library found, which is the core's fault
rather than its own:

⚠️ **A SHIM PROTOCOL SPANNING MORE THAN ONE FOREIGN CALL IS SHARED STATE IN C,
AND A SECTION HAS TO COVER THE WHOLE PROTOCOL.** [FUN-014] caps a foreign call
at eight arguments, so the library's C keeps set-then-use protocols: `graph`
sets a stamp target and then stamps, 26 times over static C state, "because a
foreign call takes at most eight arguments and the stamp already uses all
eight"; `dos.Exec` is four steps over a static argument vector, built one
argument per call because packing needs a separator and no byte is safe. With no
preemption these are safe at level 2 **only because nothing inside them
yields** — and the day `Exec` yields while waiting, two threads interleave their
argument vectors and a program runs with another thread's arguments, silently.
The library owns the documentation; the core should know the cause is its own
argument cap.

---

## Level 3 — the primitives the core would owe

Not built here. Named so that nothing above forecloses it, and so that the
library knows what it will be composing.

| | |
| --- | --- |
| carriers | create and join an operating-system thread |
| parking | park the current virtual thread, unpark another — what a section and a gate become when they are real. **The queue above them is the library's**, per the decision at the top |
| interlocked | reachable from Algol-24, because the library's queue needs a compare-exchange to be lock-free |
| allocation | a per-carrier buffer, so the arena is not a lock on every allocation |
| collection | stop the world at the safe points that already exist: the compiled loop top, the machine's dispatch loop, the walker's statement boundary. A carrier in a foreign call is already at one, its roots registered before the call |
| interlocked operations | `InterlockedIncrement`, `InterlockedCompareExchange`; unwritable in the language |
| `threadvar` | a declaration form, so the core's, if the demand arrives |

**And the audit's other column.** A per-carrier allocation buffer does not
cover: the free lists (`seq_spares`, `obj_spares`, `text_spares`,
`text_big_spares`), the registry triple, the four content-keyed caches
(`fold_cache`, `text_cache`, `type_cache`, `foreign_cache`) — where a torn
write stores one key against another's pointer, so "benign race" is not
available without care — `all_files`, and the two append-only intern tables.
None is hard; all need naming; none is needed for levels 1 and 2.

⚠️ **CARRIERS ARE FOR COMPUTATION, AND A CALL NOT DOCUMENTED THREAD-SAFE STAYS
ON ONE.** That is the test, and it is narrower than naming units: `SDL_GetTicksNS`
is documented safe from any thread and is called throughout `prism`'s build path,
so a rule about *device units* would have forbidden what SDL permits — and
`prism` keeps its own `sdl3.a24`, which a rule naming the library's units could
never have reached. The history of how that wording was reached is at the end of
this section, because the test is what a reader needs first.

This belongs in the contract rather than in the library's documentation, because
otherwise *"write as if threads are threads"* reads as a promise the core cannot
keep. The library counted its own C: `randomffi.c` is **one** `static uint64_t
state` — the whole generator, so two carriers drawing from it interleave the
stream and seed-determinism dies, which is what every random test and five
`REFERENCE.md` examples rest on. `soundffi.c` already runs a real second thread
in SDL's audio callback, which is why two of its variables are `volatile`.
`graphffi.c` holds the stamp state above, and SDL requires its event pump and
rendering on the thread that created the window — on macOS, Cocoa requires the
main thread. `crtffi.c` holds the saved termios mode, the saved code pages and
the compositor. So `graph`, `crt`, `sound` and `random` run on one carrier, and
what carriers divide is computation. Note the axis: a fork would **duplicate**
those statics where a carrier **shares** them, and the same four units are the
problem either way.

⚠️ **AND THAT CONTRACT WAS CHECKED AGAINST THE DEMAND IT HAS TO SERVE, BECAUSE
IT COULD HAVE KILLED IT.** `prism`'s 22 seconds of ground building is the whole
case for carriers, and a rule saying device units stay on one carrier is worth
nothing if that work turns out to be device work. Read from `prism` rather than
assumed:

⚠️ **THE FIRST READING OF THAT WAS WRONG, AND `prism` CORRECTED IT.** The core
read `engine/mesher.a24`, found no GL call, and concluded the 22 seconds was
pure computation with the device half already a separate step. **Wrong mesher.**
`engine/mesher.a24` is the cube-chunk mesher — `MeshBuilder`, at line 30 — and
the 22 seconds is `PlanetMesher`, `engine/planet.a24:1742`. Its device calls are
*interleaved with the building*: `LoadInterleaved` at the end of `Advance`
(2048) for the ground, and again in the **middle** of `BuildWater` (2360) for
the sea, with `Upload` (1788) a switch both uploads read rather than a step of
its own. Grass batches, grown props' instance and impostor batches, and plot
chunk meshing that reads cache files and uploads are on the same path.

**So the seam is not already drawn, and prism needs moderate restructuring** —
the sea's upload moved out of `BuildWater`, one `PlanetMesher` per carrier
(its scratch is already per instance), `PlanetWorld.Update` going from one job
in flight to N with completion applied on the main carrier, and a section or a
per-job snapshot around `Shape.Edits`, `EditedLayers`, `Shape.Cleared` and
`Shape.Plots`, which the main thread writes while meshing reads. The core's
claim that this was "nothing structural" was not accurate.

**What still verifies is the part that matters: none of that changes the core's
design.** It is ordinary threaded restructuring in a consumer, against a
contract that holds. The three decisions still hold together — carriers for
computation, `Synchronize` real, and a seam that *can* be drawn — but it is
prism's work to draw it, and saying so before level 3 is the point of having
asked.

⚠️ **HOW THAT WORDING WAS REACHED, since the test above is not what this plan
first said.** The contract was written as *"device units stay on one carrier"*,
naming the four. `prism` pointed out that `SDL_GetTicksNS` is called throughout
`Advance` for deadlines and is documented safe from any thread, so the unit-named
axis forbids what SDL permits; and that its own `sdl3.a24` is a separate shim a
rule about the library's units could never have reached. The four still fail the
narrower test, so the library's counting stands unchanged — what changed is how
the rule reads to anyone auditing a fifth unit.

⚠️ **AND IT WAS STATED COARSELY HERE AND CORRECTED FORTY-NINE LINES LATER, which
`algol24-library` found by reading the committed file rather than the drafts.** A
correction downstream of the claim teaches the reader the claim: anyone who read
the contract and stopped got the axis `prism` had disproved. A grep for the test
over the committed text returned nothing in the contract and two hits in the
correction, which is the kind of thing five notifications about a working tree
could not show — and the concrete argument for committing a document before
relying on it.

**The cost that decides it has been measured**, and the experiment is
`spike/carriers/`, whose README carries the figures and
`./spike/carriers/measure.sh` reproduces them. What it found:

| | |
| --- | --- |
| the per-execution record, every field `_Thread_local` | **+15%**, reproducing the proposal's figure |
| allocation-free guest compute on 2 / 4 / 8 carriers | **2.00x / 3.90x / 4.50x**, on ten cores |
| an ownership check on every collection access | **+7.1%** |
| the same check skipped while one carrier exists | **+1.3%** |
| stopping the world at the safe points that exist | free, and free by construction when folded into the tick |

⚠️ **THE +15% IS THE FREQUENCY OF THE READ AND NOT ITS EXISTENCE, which is what
unblocks this.** The proposal priced the record thread-local and the figure
reproduces exactly -- but generated code touches `alg_root_top` directly at
every block boundary, so that scheme pays a TLS access *there*. Read once per
frame into a local pointer it measures **0%**, as does reaching the record
through a pointer with no thread-local at all. So the sentence above about
re-measuring on Linux is answered without needing Linux: the cheap scheme is
the cheaper one it already named, and what it costs is an emitter change rather
than a tax.

⚠️ **AND THE RECORD ALREADY EXISTS, which was read rather than measured.**
`AlgExecution` in `bootstrap/algol.c` holds fourteen fields and one swap, built
for the coroutines of v0.7.0, and the comment on `running` says it outright: *it
becomes per-carrier when carriers do, which is the same change and the same
bill.* So level 3 does not invent the record; it decides how a carrier reaches
one. The harness reads those fourteen fields out of `alg_execution_swap` rather
than listing them, so a field added there and forgotten cannot quietly stay
shared.

### Two rules the experiment produced, which this plan did not have

⚠️ **A STOP IS A PARK AND NOT A COLLECTION.** The collection row above says to
stop the world at the safe points that already exist, which is right -- and the
whole purpose of that safe point is to COLLECT, so adopting it means changing
what it does rather than adding a check to it. A patch that parked and then
fell through to the collection **faulted**: several carriers swept the shared
registry at once and the same body was freed twice.

⚠️ **A CARRIER ASKS FOR A COLLECTION RATHER THAN PERFORMING ONE.** Only one
collector may run, under the barrier, and that follows from the roots being
per-carrier: a thread that collects can see only its own, so a carrier
collecting while the others run would sweep what they are holding.

⚠️ **AND NEITHER SURFACED UNTIL A COLLECTION ACTUALLY FREED SOMETHING.** The
demonstration reported twenty successful stops while freeing **zero** objects,
because the warm-up call that computes the expected answer contains a loop and
its own safe points had swept the garbage before a carrier started. A
collection that frees nothing exercises neither the mark walk across the
carriers' separate root stacks nor the sweep -- and it is what hid the
fall-through above, which is the same lesson as a green run at one collection
schedule closing `DEF-42`.

### The record costs nothing, which decides the shape

⚠️ **ONE STRUCT BEHIND ONE THREAD-LOCAL POINTER, NOT FOURTEEN THREAD-LOCAL
FIELDS.** The difference is the whole of the tax this plan was worried about:

| | | |
| --- | --- | --- |
| today, unchanged | 0.3862 s | — |
| the record, carriers off | 0.3859 s | **-0.1%** |
| the record, carriers on | 0.3807 s | **-1.4%** |
| per-field `_Thread_local` | 0.4489 s | **+16.2%** |

A field qualified `_Thread_local` costs a descriptor access per field per use; a
single pointer costs one descriptor lookup per function, hoisted by the compiler
unasked, and an L1 load per access after it. So the +15% this plan quotes from
the proposal, and every later figure for the one-carrier tax, was measuring the
naive scheme.

⚠️ **AND NO EMITTER CHANGE IS NEEDED, settled by reading the assembly rather
than the clock.** Generated code writes `alg_root_top = r;` at every block
boundary, 4,612 sites across `bootstrap/*.c`, and a macro expanding to
`alg_exec()->root_top` emits the same opcodes in the same registers -- the
struct offset folds into the addressing mode. With carriers off it is a plain
global access again, identical but for the symbol. **One emitted program serves
both configurations**, which keeps `--compile` output buildable anywhere.

⚠️ **SO `ALG_CARRIERS` IS A PORTABILITY GATE AND NOT AN OPTIMIZATION SWITCH.** A
platform without threads needs it, in the shape [INI-008] already uses for
foreign calls and coroutines; nobody needs it for speed, because there is
nothing measurable to switch off. That matters for the maintenance bill: this
repository's rule is that a configuration nobody compiles is a configuration
that is broken, and the matrix need not double to buy performance that is
already there.

### Allocation, measured

⚠️ **THE ARENA GENUINELY NEEDS SAFETY AND A LOCK ON IT ANTI-SCALES**, so this
plan's rejection of *"a lock on every allocation"* is now measured rather than
assumed. An allocating workload on carriers, with the record per carrier and
the park rule above in force:

| | |
| --- | --- |
| nothing protecting the heap | **1 carrier correct, 2 and 4 fault** |
| one recursive lock on the heap | correct at 1, 2, 4 and 8 |
| 2 / 4 / 8 carriers under it | **0.53x / 0.30x / 0.36x** the throughput of one |
| the tax on a program that never makes a carrier | **+84%** on allocation-heavy code |

Two carriers do twice the work in nearly four times the time. Both figures are
upper bounds -- the mutex is recursive, because `obj_alloc` calls `obj_spare`
and `arena_alloc`, and the workload allocates on every iteration -- but the
direction is not in doubt. **A per-carrier allocation buffer is required rather
than preferable.**

⚠️ **AND A PER-CARRIER ARENA IS NOT SUFFICIENT, because `obj_register` RUNS ON
EVERY ALLOCATION.** The table above lists allocation and the registry triple as
separate rows; they are on the same per-allocation path, so a carrier with its
own arena block still takes a shared lock once per object. Per-carrier
allocation means the arena, the free lists AND the registry, with the sweep
walking every one of them. That is the row to re-price: it is a larger piece of
work than a buffer, and it is where the remaining risk in level 3 sits.

⚠️ **AND THE SCHEME THIS PLAN CHOSE WORKS: 6.6x THE LOCK AT EIGHT CARRIERS.**
Per-carrier arena, free lists and registry, with the lock taken once per
`ARENA_CHUNK` on refill, reads 0.1492 / 0.1578 / 0.2948 / 0.7607 s at 1 / 2 / 4
/ 8 against the lock's 0.2264 / 0.8813 / 3.0070 / 5.0534, every answer correct.
The tax at one carrier falls from **+103%** to **+34%** against an unprotected
build — still a cost every program pays, part of it this spike's recursive
mutex and thread-local bump pointer, and reducing it is work rather than a
detail.

⚠️ **BUT ALLOCATION-BOUND WORK SCALES TO ABOUT 2x WHERE COMPUTE-BOUND WORK
SCALES TO 3.9x, on the same cores — and that is not our locks.** Sixteen times
fewer refills, by raising `ARENA_CHUNK` from 1 MB to 16 MB, changed nothing:
0.1412 / 0.1558 / 0.2962 / 0.7740. So `malloc` is not the next bottleneck
either; what remains is first-touch page faults and memory bandwidth from each
carrier walking fresh arena pages. **A consumer whose carriers mostly allocate
should expect about 2x, not 4x**, which is worth saying to `prism` before its
world build is restructured around a larger number. Collection running would
reuse pages rather than touch new ones, and measuring that needs the
stop-the-world design — so it is the next experiment rather than a conclusion.
⚠️ **TWO CANDIDATES FOR THAT CEILING ARE RULED OUT BY MEASUREMENT.** Sixteen
times fewer arena refills changed nothing, so `malloc` is not it; one-element
lists instead of three -- a third the bytes at the same allocation count --
changed the ratio not at all while making one carrier 22% faster, so payload
size is not it either. What survives is per-allocation memory traffic: every
allocation touches a fresh line and eventually a fresh page, whatever its size,
and nothing in these runs reuses memory because nothing collects. **The test is
collection running**, which needs the registry-of-registries below, so the
ceiling is an open question rather than a settled limit.


⚠️ **AND `prism` PROFILED THE WORK THAT JUSTIFIES ALL OF THIS: 89% compute, 10%
collecting, 1% allocating.** Five thousand samples at 1 ms during the world
build, sorted by top of stack, on the fast machine. So it sits near the
compute row above rather than the allocation row, and the expected payoff is
better than the allocation ceiling suggests. Composed against the measured
scaling of the parallel part rather than against a linear assumption:

| | |
| --- | --- |
| 4 carriers | 1 / (0.10 + 0.90/3.90) = **3.0x** |
| 8 carriers | 1 / (0.10 + 0.90/4.50) = **3.3x** |

So about **22 s to 7 s**, with four carriers buying nearly all of it and the
second four buying a tenth.

⚠️ **DO NOT COMPOSE AMDAHL WITH AN ASSUMED-LINEAR PARALLEL PART, which is how
that estimate first came out at 4.7x.** Amdahl's law takes the serial fraction
and assumes the rest scales perfectly; the rest does not, reaching 3.90x at
four carriers and 4.50x at eight on this hardware with no collection in it at
all. Using the measured figure for the parallel part is the whole difference
between 4.7x and 3.3x.

⚠️ **THE 1% ALLOCATING IS A FLOOR AND NOT A MEASUREMENT, which `prism` said
first.** Top-of-stack sampling charges a cold cache line to whoever touches it,
so memory traffic from a fresh allocation lands in a dispatch arm or a field
store rather than in `obj_alloc`. That is exactly the surviving candidate for
the allocation ceiling above, and neither a sampling profile nor the probes
here can see it.

⚠️ **THE MARK NEEDS THE BARRIER AND THE SWEEP DOES NOT, which is the answer to
the collection row.** A carrier's collection must mark from EVERY carrier's
roots, because any of them may hold the only reference to one of its objects;
reading another carrier's roots while it runs is what the barrier is for. The
sweep afterwards is per registry and parallel. So stop-the-world is
proportional to LIVE DATA rather than to garbage, and the part that scales
stays scaled.

⚠️ **AND THE REGISTRY SHOULD BE SEGMENTED RATHER THAN PARTITIONED, which makes
handover a non-question.** One logical registry, a segment per carrier appended
to without a lock, the collector walking every segment: the free lists already
have exactly this shape, bucketed by size class, so it is a second partition of
a structure that has one rather than a new scheme. It also keeps the invariant
`algol.c` states -- the registry holds **each object exactly once** -- where a
per-carrier registry quietly changes it to once per carrier, and handover is
where that difference corrupts.

⚠️ **THE MARK'S SHARE OF A COLLECTION IS 0.3% TO 59%, MEASURED, so the barrier's
cost depends entirely on the heap's shape.** `spike/carriers/phases.awk` times
the four phases: a program discarding everything spends its collection
sweeping, and the compiler compiling itself spends 59.4% of it marking, because
mark is O(live) where the rest is O(live + garbage). For `prism` at 10%
collecting that brackets the serial fraction between 0% and 6%, so **3.3x to
3.9x at four carriers against 3.0x for a wholly serial collection** -- and
ownership transfer, which removes the barrier entirely, buys at most the
difference between 3.3x and 3.9x. A keyword and a silent-corruption footgun
for that is a poor trade.

⚠️ **AND THE BARRIER WANTS STOPPED MUTATORS, NOT SERIAL MARKING.** Once every
carrier is parked they can all mark: marking is read-mostly and its only write
is a bool set to true, where two carriers racing write the same value. With
work stealing the mark divides by N too and the serial residue is the handshake.
Reasoned rather than measured, and parallel marking has real hazards -- but it
needs no language change, which is what makes it the direction.

⚠️ **HANDOVER IS WHAT FORCES THAT, and it corrupts SILENTLY without it.** A
carrier that computes something and hands it back is the ordinary pattern --
`prism`'s mesher giving a chunk to the main carrier is exactly this shape. With
per-carrier collection and no barrier, a carrier handing back a two-element
List and then doing ordinary work reads `[1999999, 2000000]` where `[11, 22]`
is right: the body was swept, recycled, and handed to a later allocation while
the main execution still held it. `ALG_POISON=1` turns it into
`Subscript target should be an ordinal.`, and nothing else catches it.

⚠️ **AND THE OWNERSHIP CHECK DOES NOT COVER IT.** Go's answer makes a carrier
TOUCHING another's collection fatal; this is the main execution touching a
collection the carrier INTENDED to give it. Making handover fatal would forbid
the pattern carriers exist for, so the answer is marking from all roots, an
explicit transfer of ownership, or a copy at the boundary -- a language-level
decision rather than a runtime one, and the thing to settle before building.

⚠️ **AND THE 10% SERIAL FRACTION CAN BE REMOVED, BUT NOT FOR FREE — MEASURED.**
Stop-the-world makes collection serial by definition, and at 10% it caps the
scheme at 10x however many carriers exist. With a per-carrier heap the barrier
turns out to be **unnecessary**: the registry, the free lists and the roots are
all that a collection touches, and all three are per carrier, so every carrier
collecting its own answers correctly with no stop-the-world at all. The earlier
rule — a carrier must not collect — was about a SHARED registry, and removing
the sharing removes the rule.

What it costs is scaling. Collection-dominated work goes from 1.57x to **1.07x**
at eight carriers, because each collection clears marks, marks and sweeps across
a registry of about 200,000 objects and running that per carrier multiplies
memory traffic rather than dividing work. Per-allocation cost IMPROVES at the
same time, 13.4 M to 18.6 M rounds a second, which `prism`'s 99% reuse figure
predicts. So the choice is a serial 10% against a parallel-but-bandwidth-bound
one, and which wins depends on how much of a program's time is collection:
`prism`'s 10% says the per-carrier scheme, a collection-dominated program says
neither.

⚠️ **THE TEXT HEAP MUST BE PER CARRIER FOR CORRECTNESS, and this plan had it in
the wrong column.** `alg_collect` ends in `text_sweep`, which walks
`text_chunks` and both spare tables, so EVERY collection reaches the text heap
whatever the program allocates — not only a program that handles text. Two
carriers sweeping one text heap is a double free. It is not the scaling limit,
measured: per-carrier text reads 1.77x / 1.58x / 1.07x against 1.75x / 1.53x /
1.03x, which is the same.

⚠️ **AND THE 10% SERIAL FRACTION IS A DESIGN LEVER RATHER THAN A CONSTANT.**
Stop-the-world makes collection serial by definition, and at 10% it caps the
whole scheme at 10x however many carriers exist. Per-carrier collection -- each
carrier sweeping the registry that is already its own -- would take most of
that out of the serial part, at the cost of handling cross-carrier references.
That is a design question to settle before building rather than a tuning one,
and `prism`'s profile is the first evidence it is worth asking.

⚠️ **THE RECORD MUST ALSO BE A STRUCT BEHIND A POINTER RATHER THAN LOOSE
THREAD-LOCALS, for a reason that has nothing to do with speed.** Thread-local
variables cannot be enumerated, so a collector cannot walk every carrier's
roots if the record is fourteen of them; it needs a registry of records and a
thread-local pointer into it. That is the same scheme the measurement above
prefers at 0%, so the fast option and the only workable one are one option --
which is worth knowing before anyone implements the cheap-looking one.

**What is still unmeasured** is the audit column: the free lists, the registry
triple, the four content-keyed caches, `all_files`, the two intern tables, and
a per-carrier allocation buffer so the arena is not a lock on every allocation.
The experiment's workloads are allocation-free on purpose and only the
requesting thread allocates in the stop demonstration, so none of it is
exercised there. That is the next experiment, and the scaling figure above is a
**ceiling** until it is done.

⚠️ **`collect_disabled` IS SHARED, and a per-carrier record makes that
sharper.** `alg_root_grow` sets it where a carrier's own root stack cannot
grow, and it then declines collection for the whole process -- which is
[RT-029] working as written, an implementation that cannot see all of its roots
having to decline, and worth naming before it is met rather than after.

---

## What this does not do

No `async`/`await`; no values passed into `Resume`; no preemption; no symmetric
`TRANSFER`; no `iterator` declaration; no isolated-process concurrency; and not
the stackless lowering, which was measured in order to be declined.

---

## The gates every increment answers to

All fourteen, as every change does: the three suites, both conformance
harnesses, the image, the spec, the fixed point, docs, the collector, the
installed layout, the defect gate, the opcode reference and the dispatch check.
Two have something extra to say here.

**`collector.sh` gains the case this design most needs**, because a suspended
coroutine's roots are the thing most easily got wrong and output cannot see it:
ten thousand coroutines suspended with live locals, collected, and the memory
the runtime reports the same at two scales ten times apart — `flat-text`'s
shape applied to stacks.

**`spec/spec.sh` holds the keyword count**, so increment 1 is not done until
[LEX-010] says 45 and the grammar colours the word.

And the rule this repository already writes down: **a green case proves nothing
until it has been seen to go red.** Each of the three switched pieces found in
the audit has a probe that must fail before the switch is trusted — a render
freed under another execution's safe point, a concat tail lost across a yield,
and a scratch buffer overwritten by four renders.
