# Algol-24 — releases

Cumulative, newest first. Each entry says what changed and why, at the level
someone deciding whether to upgrade needs — not at the level of a commit log.

For how the *language* arrived, see `spec/HISTORY.md`. For why a particular
thing looks the way it does, see the proposal in `finished/`. For what the
language **is**, `spec/ALGOL-24.md` is the authority and every rule in it is
claimed by a case.

⚠️ **No counts are quoted here.** Every harness prints its own totals, and a
number in prose is a claim nothing checks — this file has watched three of them
go stale.

---

## v0.9.0 — a member read that stops at nil, and a profile of a running program

The minor version moves for `.?`, an operator.

- **`A.?B` answers nil where `A` is nil**, and so does everything after it in
  the same chain: `Player.?Weapon.Name` reads no `Name` where there is no
  player, and `Shape.?Area ()` calls nothing and evaluates no argument
  [EXP-025]. Parentheses end a chain. It may not be assigned through, and may
  not follow a unit or `super`, neither being ever nil. A chain whose value
  meets `not`, `=` or `<>` raises a warning, a ninth [ERR-010], since nil and
  False then read alike; a comparison with a written `nil` does not.
  `algol24-library` and `prism` counted the guards it replaces.
- **A program can be profiled while it runs.** With `ALG_PROFILE=file` set, or
  between the runtime's `alg_profile_start` and `alg_profile_stop`, a report
  says where the time went and what was made. On the machine it samples the
  program's own stack, by function and by carrier, and names time spent away
  from the program: a foreign call by its symbol, a blocking read, a wait for
  the collector. One in `ALG_PROFILE_ALLOC` things made, 4096 unless said, is
  counted against the stack that made it and its kind. Every stop of the
  collector has a line with its phases. The tree walker and compiled programs
  report the collector's lines and what was made, without stacks.
  `algol24-library`'s `profiler` unit is the way to it from a program, and on
  Linux a compiled program wants `-rdynamic` for the unit to find it.
- **On Linux `./bootstrap/build.sh --ffi` exports the runtime's names**, so a
  library's shim can reach the profiler and the carrier primitives from the
  tree walker as it can from the machine.
- **The machine says `Only instances have properties.`** for a member read of
  nil, a Boolean, a Char or a subprogram, as the other two processors do. It
  said `Undefined property`.
- **A subprogram declared inside a `try` no longer runs its cleanups.** On the
  machine, an `Exit` in a function or method declared inside a `try` ran that
  try's `finally` at every call, as well as once when the block really ended,
  so a cleanup could free something while it was still in use. The tree walker
  and compiled code were right. `prism` found it (P-53).
- **`break` and `continue` in a subprogram declared inside a loop are refused**
  [STM-010], as `goto` to a label outside its subprogram already was. They used
  to be accepted, and then the three processors disagreed: the tree walker left
  the loop from inside the call, the machine faulted, and the compiled C did
  not build. Nothing in any project using the language wrote one.
- **`Pos` and `Copy` cost what they scan.** A `Pos` with a start measured the
  whole text again on every call, and on text with any character past ASCII
  a `Copy` counted from the first character. Reading a text line by line with
  the two cost the lines times the text: 350,000 lines took minutes, and take
  a twentieth of a second now. The answers never changed. `prism` reported it
  (P-109), and `algol24-library` measured it.
- **A field declared twice in one class is refused**, `'Blended' is already
  defined.`, where it made one field of the two and the second declaration's
  type took the first's place. So is a method declared twice with one
  signature in a class declared inside a body, which only a top-level class
  was checked for. A subclass may still declare a field its parent has.
  `prism` reported it (P-57).
- **Making a large Buffer no longer holds up a collection.** `Buffer (N)` wrote
  zeros over all N bytes without reaching a safe point, so another carrier's
  collection waited for it: 70–100 ms for three carriers each making a 90 MB
  Buffer. The bytes come from memory already zeroed now, and a 90 MB Buffer
  takes under a millisecond to make where it took 7–24. `prism` found it.
- **A class is not hidden by a private function of its name in another unit.**
  A unit constructing its own `World` was refused as `Expected World, found
  Integer.` because a unit it never imported kept a private function `World`.
  Only the type check was wrong; every processor ran the program correctly.
  `prism` reported it (P-63).
- **A running coroutine is not collected.** A coroutine held only by its
  resumer's locals, such as one made and resumed inside a block or a
  procedure, was released by a collection that ran inside it, and the program
  faulted: `The program faulted.` on the machine and compiled. It had been so
  since coroutines arrived; the collection rule in 0.8.11 made it common
  enough to meet. `algol24.com` found it.
- **A collection stops a program for a few milliseconds at a time, not for the
  whole of its marking and sweeping.** One that came due as the heap grew
  marks in slices of about 2 ms with the program running between them, and
  sweeps after they end. With 1.5 million objects alive, in a build with
  carriers, the longest stop goes from 26–37 ms to 8. The price is memory, a
  third more in that program, because what a program makes while a collection
  marks lives until the next one. `Collect ()` and an interval asked for still
  collect in one stop. `ALG_INCREMENTAL=0` collects in one stop as before,
  `ALG_SLICE_US` and `ALG_SLICE_GAP_US` set a slice and the least time between
  two, and `ALG_INCREMENTAL_CHECK=1` faults where marking missed something, for
  running a suite under. `ALG_MEM_REPORT=1` counts stops beside collections,
  and so does `alg_collection_stops`. `prism` asked for it (P-127) and wrote the
  sweep after the stop.

---

## v0.8.12 — a hidden field is reported

Nothing in the language changed, and there is one more warning.

- **A warning where a file's variable hides a field.** In a method a bare `Kind`
  is the file's variable before it is the class's field [CLS-019], so a
  constructor could set the wrong one and leave the field nil without a word.
  `this.Kind` reaches the field. `prism` asked about it.
- **An untyped name no longer takes an outer variable's type.** A loop variable,
  a parameter, a local or a handler's name without a written type was checked
  as an outer variable of the same name, even one in another file, and a correct
  program could be refused. `prism` found it. A parameter without a type that
  shares a field's name was taken for the field in the same way, so storing it
  in a typed field now warns.
- **AddressSanitizer no longer reports a coroutine's stack** made at the address
  of one that is over. Nothing was overrun. `algol24-library` found it.

---

## v0.8.11 — collecting when the heap has grown

Nothing in the language changed.

- **A program can read what its collections cost.** Four functions in the
  runtime, reached as `external` with no library: `alg_collections`,
  `alg_collection_micros`, `alg_live_objects` and `alg_memory_bytes`. The first
  two only go up, so the difference between two frames is what that frame paid.
  On a runtime without them the call raises, which a `try` can catch. An emitted
  program on Linux must be linked with `-rdynamic`, as for any name of its own.
- **The machine makes no object to call a subprogram.** Each call made up to five
  Lists that nothing ever wrote to: the cells of a callee that captured nothing,
  the names of a call that named nothing, and copies made to walk the two and to
  look through a method's candidates. A foreign call made one for its
  arguments. `prism` found it.
- **`ALG_MEM_REPORT=1` reports the same figures**, and the longest stop.
- **What an object owns is given back with it.** An instance's fields, a Map's
  index and the digits of a large Integer were never used again, though the
  object itself was: a compiled program kept 48 bytes for every three-field
  instance it ever discarded. Nor were the arguments of a compiled extension,
  named or variadic call.
- **A collection happens when the heap has grown** by as much as was alive after
  the last one, and by at least 4 MB. It was every 100,000 loop iterations,
  200,000 interpreted statements or 2,000,000 instructions. The same rule now
  serves all three processors. `ALG_COLLECT_EVERY` and `--collect N` still ask
  for a fixed interval, and 0 for none.

| | before | now |
| --- | --- | --- |
| `prism`'s benchmark, six jobs, three passes | 130 MB, 4,118 collections | 97 MB, 1,933 |
| the same, one pass, with the calls fixed as well | 1,407 collections, 2,222 ms stopped | 100, 210 ms |
| `algc --test compiler/Parser.a24` | 192 MB | 39 MB |
| `algc --compile compiler/Main.a24` | 52 MB, 20 collections | 58 MB, 12 |

The last line of the table is the trade: a program that keeps most of what it makes holds a
little more, and is stopped less often.

---

## v0.8.10 — collections shared between threads

Nothing in the language changed. Two faults in programs that use carriers, both
as old as carriers themselves, and collections that take about half the time.
Both formulae still bundle `algol24-library` v0.5.3.

**Upgrade if your program uses carriers.** The first fault below is a wrong
answer with nothing to say so.

- **A text's length could be wrong on a carrier.** Each carrier remembers the
  lengths it has worked out, by address. When the carrier that made a text
  collected it and used the memory again, the others went on answering the old
  length. Only text with characters beyond ASCII shows it.
- **A carrier that ended kept its memory.** A thousand carriers, one after
  another, held 780 MB; they hold under 4 now. What a collection frees also goes
  to whichever carrier needs it, where it stayed with the one that collected.
- **Collections are shared between up to four threads.** On a heap the shape of
  `prism`'s game, 12.4 ms became 6.2. Small heaps are still collected by one.
  `ALG_MARKERS=1` turns it off.

---

## v0.8.9 — the machine lets go of the syntax tree

Nothing in the language changed. Collections stop a program for less time. Both
formulae still bundle `algol24-library` v0.5.3.

**Upgrade if you run programs from source on `algvm`.** Loading `prism`'s engine
that way, a collection went from 2.25 ms to 0.73.

- **`algvm` lets go of a program's syntax tree once it has compiled it.** A
  program run from source kept the whole tree alive, and every collection
  marked it again. In `prism`'s game that was 173,000 of 313,000 live objects.
- **A collection no longer walks the heap to clear its marks.** About 11% off a
  pause where objects are scattered through memory.

---

## v0.8.8 — collections that stay level

Nothing in the language changed. Both formulae bundle **`algol24-library`
v0.5.3**, which fixes a deadlock between an idle pool and a collection. `prism` reported three defects while measuring
how long a collection stops a program, and checking the fixes found two more.

**Upgrade if you use carriers: a program could hang on 0.8.7.**

- **Collections got slower the longer a program ran.** The collector keeps a
  list of every object, in segments, and a segment it emptied was never filled
  again, so each collection walked more of them. `prism` measured a stop growing
  from 5 ms to 49 with the same 105,000 objects alive. It stays level now.
- **On `algvm`, every carrier shared one copy of a `carrier var`** [VAR-019],
  where each should have its own. Compiled programs were right. The machine has
  three instructions for them now: `OP_GET_CARRIER`, `OP_DEFINE_CARRIER` and
  `OP_SET_CARRIER`.
- **A long chain of objects ended the program when it was collected**, with
  `The call stack overflowed.` A linked list of 100,000 was enough. The
  collector follows a chain of any length now.
- **A program could hang when a carrier ended while another was collecting.**
  The collector waits until no other carrier is running, and one that ended
  instead of stopping did not wake it. This is in 0.8.7, where our own check met
  it about one run in seventeen. A carrier that ends wakes it now.
- **`ALG_COLLECT_EVERY` did nothing for a program's first 100,000 loop
  iterations.** It is read at start-up now.

**For authors of shims:** `algol.h` now says that a carrier must not come out of
`alg_carrier_blocking` holding a lock another carrier may want. It can deadlock
with a collection.

---

## v0.8.7 — a carrier that has left is not read again

One fix, and nothing in the language changed. Both formulae still bundle
`algol24-library` v0.5.2.

**Upgrade if you use `Offload` or `CarriersAvailable ()`.**

- **A collection read freed memory after a carrier had ended.** A carrier's
  `carrier var`s live in its thread's own storage, and the collector went on
  reading them once the thread was gone. Any program that asks
  `CarriersAvailable ()`, or lets a pool's carriers end, and collects afterwards
  was exposed, in 0.8.6 and earlier. It usually went unnoticed, and could end in
  `The program faulted.` `prism` found it under AddressSanitizer.

---

## v0.8.6 — carriers on the machine, and at their own speed

Nothing in the language changed. `prism` reviewed carriers while vendoring
0.8.5 and reported five faults, with a patch; all five were confirmed on 0.8.5 and
are fixed here, along with others found while checking them.

Both formulae bundle **`algol24-library` v0.5.2**, where `CriticalSection`,
`Gate` and `Sleep` work across carriers. A section did not exclude two
offloaded jobs from each other before it. And a job that runs out of stack under
`algvm` finishes, with a `Failure` saying so, where `WaitFor` used to time out.

**Upgrade if you run `Offload` under `algvm`.** On 0.8.5 that could give wrong
answers or stop the program:

- **Parts of the machine's own state were shared between carriers.** A body
  holding more than 256 constants could have its operands misread by another
  carrier — including when that body was the program's own script — and a raise
  on one carrier could arrive holding another's value.
- **Work that ran out of stack cost every later piece of work its `except`
  arms**, for the rest of the run.
- **`Close` could skip a coroutine's `finally` blocks and report success**, once
  the program's first coroutine had been made on a different carrier from the
  one closing. Main was affected as much as any other.

**Carriers no longer queue for String literals.** Every literal evaluated took
one process-wide lock, so adding carriers made string work slower. `prism`'s
benchmark, in seconds under `algvm`:

| carriers | 1 | 2 | 4 | 8 |
| --- | --- | --- | --- | --- |
| 0.8.5 | 10.4 | 6.6 | 7.7 | 9.1 |
| 0.8.6 | 10.2 | 6.3 | 4.2 | 3.5 |

A program on one carrier is no slower. Each carrier's table of literals is about
48 KB.

**Fixed in compiled programs:**

- `TypeOf (5)` on one carrier did not equal `TypeOf (5)` on another, and a type
  held by a carrier could be collected while in use.
- A `carrier var` was not a collector root in a program built **without**
  `-DALG_CARRIERS`, so what it held was freed. The released binaries set the
  flag and never showed it.
- A carrier that ran out of stack ended the process by signal, printing nothing
  and losing the program's earlier output. It says `The call stack overflowed.`
  and exits 70, as main does.
- Two carriers choosing a variadic overload, or making the first foreign call at
  once, shared a buffer or read a half-filled list.

**Fixed without carriers:**

- Under `algvm`, a value whose `ToString` raises replaced the exception being
  raised, so `on e : Trouble` missed a Trouble. And a raise that was *caught*
  ran the value's `ToString`, which neither other processor does.
- Under `algc`, an uncaught value whose `ToString` raises was reported as
  `Raised instance`, and any uncaught object was reported at its `ToString`'s
  line instead of the `raise`.
- A call inside an imported unit could draw a warning about a subprogram of
  that name in *your* program, which the unit cannot see.

**Still true of running out of stack:** no `finally` runs, so a `CriticalSection`
the job held stays held. In a compiled program it ends the whole program, as
does recursion through a `ToString` under `algvm`.

---

## v0.8.5 — carriers, as a consumer's pool uses them

Nothing in the language changed. This is the first release cut under the scheme
v0.8.4 ends with: the tap carries a release when there is something to upgrade
*for*, and the three builds between were staged for `algol24-library` directly
rather than published. So this one note covers what three would have.

What there is to upgrade for: **a pool of carriers running real work is correct
now, and was not before** — and **both formulae bundle `algol24-library`
v0.5.0**, which is the release that has `Offload`. That pairing is the point:
v0.4.1, which 0.8.4 bundled, predates every line of the carrier work, so the
fixes below would have shipped beside a library that could not reach them.
`algol24-library`'s `Offload (Body) : Job` runs on it — an `extension`, so
`Mesh.Offload ().WaitFor (500)` chains — and their `examples/offload.a24`
answers identical bytes interpreted, compiled without carriers and compiled with
them, which is `Offload`'s promise demonstrated: a program is correct whether or
not a carrier took its work.

Three defects stood between a pool and that, and **all three are confirmed fixed
from outside this repository, by the instrument that found each one**:

| | found by | 0.8.4 | 0.8.5 |
| --- | --- | --- | --- |
| a short-circuit operand shared by every carrier | ThreadSanitizer | 4 races, a wrong answer | 0 |
| the handoff table locked by half its callers | ThreadSanitizer | 7 races | 0 |
| `enter`/`leave` evicting a carrier already registered | a slot instrument | main off the roster | main keeps slot 0 |

### A short-circuit answered another carrier's operand

`and` and `or` yield an operand [EXP-010], and the C back end held the left one
in a numbered slot so it is evaluated once — a **file-scope** `static Value`.
Two carriers evaluating the same `and` wrote one cell, and the one that
short-circuits reads it for its answer. **`100 < 10 and 1 < 10` answered `true`**
94, 108 and 226 times in about eighty million rounds on two carriers, from a
pure comparison, with no diagnostic. `algol24-library`'s L-15.

⚠️ **ALL 58 OF THEIR TESTS PASSED IN THE RUN THAT FOUND IT.** Nothing observable
goes wrong — a short-circuit answers the wrong operand and the program carries
on — so no number of green repetitions would have found it, and the sanitizer
naming the static was the whole of the evidence.

⚠️ **THE FIRST FIX COST 60% AND IS NOT WHAT SHIPPED.** Making each slot a
thread-local took a self-compile from 4.47–4.56 s to 7.08–7.10, isolated by
building the same seed with the qualifier expanding to nothing. A thread-local
costs a descriptor lookup and a function with six short-circuits paid six. One
per-carrier array per file is one lookup the C compiler hoists, and measures
4.40–4.61 — the band before the fix. Per carrier is sufficient because the
window holds no guest code, so a coroutine cannot interleave there; only real
parallelism can.

### The handoff table was locked by half its callers

`alg_handoff` took the table's lock; `alg_carrier_call`, `alg_carrier_runnable`
and `alg_handed` read it and cleared slots with none. So a carrier giving a slot
back raced the scan for a free one, and two carriers could be handed the same
slot. `algol24-library`'s L-16, sent as seven sanitizer reports with no
diagnosis attached — the **mutex column** was the finding, one side showing a
lock and the other none.

⚠️ **THIS PROJECT HAD SAID THE CARRIER PATHS WERE SANITIZER-CLEAN AT 0.8.4, and
that claim is how it survived.** The paths actually put through the sanitizer
were entering, leaving, churn and collection — never the handoff path. A claim
about an instrument is only as wide as what was put through it.

The slot has to stay *live* across the run, because the machine's entry asks
for the work by the same handle, so the fix is a pair that copies the work out
under the lock and gives the slot back afterwards rather than a lock around the
existing shape. The lock is a leaf now — nothing is taken while holding it —
and a raise stays outside it, since a raise longjmps and would leave it held for
the life of the process.

### Entering and leaving a carrier are a pair

`alg_carrier_enter` is idempotent: a thread already registered is answered the
slot it has. But the answer never said whether it **acquired** that slot, so the
obvious shape — enter, use, leave — evicted a thread that was already
registered. On the main execution that evicts carrier 0, and the program runs on
with its own roots unmarked. `algol24-library` wrote exactly that pair, and every
program of theirs that reached a carrier ran that way from its first `Offload`.
A per-thread depth now counts the pair, so the obvious shape is correct rather
than a documented hazard.

⚠️ **A GUARD ON THE ARGUMENT WAS PROPOSED AND WOULD NOT HAVE CAUGHT IT.** The
evicting call passes the caller's *own* slot, so a test for leaving someone
else's never fires. It was measured before being believed. The fault was the
pairing, not the argument.

### For a shim

None of this changes an existing signature or answer, and nothing already
written needs to change. A shim that asks `alg_carrier_slot ()` before entering
and enters only when it holds none — which is what `algol24-library` moved to
before the fix landed — stays correct either way.

`./carriers.sh` gained three checks, each seen red first. The handoff one says
in its own comment that it would **not** have found the race it was written for:
a torn read misbehaves too rarely for any behavioural probe, so the sanitizer
remains the instrument and the check guards what a broken table *does*.

### Verified as it ships

Built the way the formula installs it — both binaries `--ffi`, the library's
units and the shims its own `build.sh` produces in a `lib` beside them — and run
from a directory holding none of the library:

| | `CarriersAvailable ()` | `examples/offload.a24` |
| --- | --- | --- |
| interpreted | false | 32004000, agrees |
| on the machine | **true** | identical |
| compiled with carriers | **true** | identical |

⚠️ **THE FIRST COLUMN IS WHAT MAKES THE SECOND WORTH READING.** Identical output
across three runs proves nothing if every run fell back to the calling
execution. Two of the three really did hand the work to another carrier, and
the answer was the same anyway — which is `Offload`'s promise. The tree walker
answering false is by design: it runs carrier work where it is asked for.

`threads`' own 58 tests pass on both processors against the bundle, with no
`No foreign symbol` — which is what a stale bundled shim produces under
`algvm` while working under `algc`, as v0.3.0 once did. Both formulae build
their shims from v0.5.0 in this release, so neither carries an older snapshot.

### Not in this release

Parallel marking, a lock-free read path for literals, and a built-in that asks
whether handed work can run without running it. Each is deferred for want of a
measurement, and the last is not wanted: `CarriersAvailable ()` settles its
verdict by running a body on a real carrier, which is a measurement rather than
a question.

---

## v0.8.4 — a slot that was never given back, and a type that meant nothing

Nothing in the language changed. `alg_carrier_enter` took the next slot on the
roster and never looked for one a carrier had given back, so **a process got 64
registrations and no more, ever** — matched pairs of `enter` and `leave`
exhausted it exactly as unmatched ones would. The 65th answered -1 while the
roster held nothing at all. A pool that starts ten carriers a phase refused at
its seventh, after which handed-off work falls back to the calling execution:
right answers at a fraction of the speed, and nothing said.
`algol24-library`'s L-14.

⚠️ **THE ROSTER COUNTS OCCUPANCY NOW AND COUNTED REGISTRATIONS BEFORE**, which
is the whole of it. 120 registrations ten at a time reach a highest slot of
**3**; 5,000 registrations ten at a time reach **6** and are refused none, where
the peak concurrency is what the cap should bound. The cap is still a cap: 80
carriers asking at once get 63 slots and 17 refusals, and the roster recovers to
slot 1 once they leave.

⚠️ **AND THE FACT WAS WRITTEN DOWN TWICE IN THE SAME FILE.**
`carriers_running` carries *`carriers_known` IS THE HIGH-WATER MARK AND NOT THE
COUNT* and `alg_carrier_call` carries *`alg_carrier_enter` and
`alg_carrier_leave` are the only writers of it, so nothing else puts it back*.
Both were true, both were written about a **stop that waited for a departed
carrier**, and neither was ever read as the other question: what happens to the
**slot**. A note is only as good as the question somebody brings to it.

⚠️ **THE LEAK WAS HIDING A USE-AFTER-FREE, and that is the more serious half
of this release.** A collection asked `carriers_known > 1` and skipped the stop
where it was 1 — but *is anyone else here* **cannot be answered at that
moment**, because somebody can arrive during the answer. A carrier registering
while the sweep was already walking the registry had no stop to park on, so it
ran beside the collector, and a brand-new object is born unmarked: the sweep
freed it under the carrier holding it. The collection now stops the world
unconditionally and an arriving carrier parks under the same lock the stop is
decided with, which is what makes the two orderable at all.

⚠️ **AND THE PROBE FOR IT EXITED 0 AGAINST v0.8.3 — AFTER 63 CARRIERS.** With
a slot never given back, a program churning carriers stopped creating them and
spent the rest of the run doing nothing, so the race had a window of a fraction
of a second and then nothing left to race. *A check that cannot fail reads
exactly like a passing one*, which this project has now met in four-byte
conformance cases, in a sabotaged blocking declaration, and here. The consumer
saw it as a fault **once in three runs** and recorded it unexplained beside
L-14; it is the same report's other half, and the count the probe prints is what
tells a pass from a vacancy.

⚠️ **THE SLOT COMING BACK MADE THE SEGMENT OWNER AMBIGUOUS, which is a hazard
the fix introduced rather than one it found.** A registry segment records the
**slot** that may append to it, and that named one thread for the whole run
while a slot was never reused. Reused, a thread that left slot 2 and came back
as slot 1 still appended to the owner-2 segment while the carrier now holding
slot 2 adopted the same one — two threads writing one count, so an object is
registered twice, released twice, and its body handed to two owners. Seen as a
60-element List answering `Index 59 out of range 0..0`. Leaving relinquishes the
segment it was filling.

⚠️ **AND A COLLECTION FROM A THREAD THAT IS NOT A CARRIER WAITED FOR ONE TOO
FEW.** Every stop asked for `carriers_running() - 1` parkers, which is right
only where the collector is itself on the roster — and `alg_collect` is
reachable from a thread the library never registered, one that was refused a
slot, or one between a `leave` and its next `enter`. Found by reading rather
than by a failure.

⚠️ **THE CARRIER PATHS ARE ThreadSanitizer-CLEAN NOW, which is worth having
for the consumer rather than for us.** Four reports remained after the faults
were fixed, and all four were formal races with no measured consequence: the
roster's slot and its bound written under `heap_lock` and read under
`world_lock`, the one-time `ALG_POISON` read racing every allocation, and the
stop flag itself. They are closed — the first two by publishing through one
atomic pair each, the third by asking inside the stop, the fourth by a relaxed
load whose instruction is the same one `volatile` emitted. A known race nobody
can tell apart from a consumer's own is worse than its cost, and the cost here
is nothing: `algc --compile compiler/Main.a24` reads 4.62/4.42/4.43 s before and
4.60/4.40/4.40 after, interleaved.

`./carriers.sh` gained two checks, both seen red against v0.8.3 before being
trusted — the roster refusing at round 8, which is the consumer's own
arithmetic, and the churn probe killed outright.

### And a written type that the value given to it does not establish

The language gains **one more [ERR-010] warning** and nothing else. A declared
**return type** and a **field** are assignment contexts [VAL-001] like a
declaration and an assignment — and those two *refuse* an untyped expression
where these two adopted it, so the written type stopped meaning anything about
the value. `function Promises () : Integer` handed back a String through an
untyped call and every caller read `Kept is Integer` as **false**, the same
value `var N : Integer := …` refuses by name. `algol24-library`'s **L-7**, open
since v0.6.0 on all three processors.

⚠️ **AND THE FIELD HALF WAS IN NO REPORT.** Two of the four written contexts
adopted what the other two refuse, and only the return was ever filed. Writing
the reproduction is what found the other — which is the lesson this project
keeps relearning about a report being a sample of its class rather than the
whole of it.

⚠️ **A WARNING RATHER THAN A REFUSAL, AND THE MEASUREMENT IS WHY.** Making the
two contexts refuse was built and run over three projects first: it reported
**88 sites**, and every single one of them was an *untyped* expression rather
than a wrong type, because a **known** mismatch was already refused by the check
that was there. So the strict form forbids working code and catches no fault.
That is the fourth and fifth warnings' argument arriving from a different
direction, and it is what the measurement was for — the strict version was
written, run, and thrown away.

⚠️ **EVERY ONE OF THIS IMPLEMENTATION'S OWN SITES WAS GIVEN THE CAST**, which
is what keeps the claim that nothing in `compiler/*.a24` or `vm/*.a24` raises a
warning. Forty-three of them, each `Exit X as T` or `F := X as T` — the remedy
the declaration contexts have always wanted, and the thing that makes the
warning actionable rather than noise. Measured at nothing: `algc --compile
compiler/Main.a24` reads 4.47–4.56 s against the 4.40–4.62 s band before, and
`algvm`'s `Fib (27)` is unchanged.

⚠️ **AND `./defects.sh` WAS COMPARING A WARNING BETWEEN PROCESSORS.** R-9's
own fixture returns `Exit this.W * 2` from a method declared `Integer`, so two
of its three captures grew a line and the third — the compiled one, whose
warning goes to an emit log the harness keeps separately — did not.
`conform.sh` has dropped `[WARN]` from both sides for releases, with the reason
written out beside it; this harness never adopted the rule. It has it now.

---

## v0.8.3 — a static that was correct while there was one execution

Nothing in the language changed, and three shared statics did. A pure
computation answered **differently from itself** on concurrent carriers where it
rendered a number: `as_text` renders an Integer into one of four rotating scratch
buffers, and the main execution's set was **one static array** that every
carrier's execution took. So two carriers rendering at once wrote into the same
buffer — `Str (I)` came back holding digits another carrier had just put there,
`'pool ' + Str (I)` was a different **length**, and a sum of lengths disagreed
with itself in both directions. `algol24-library`'s L-13.

⚠️ **FOUR MEASUREMENTS, ONE MECHANISM, NOTHING LEFT OVER**, which is why this was
closed on a cause rather than on a green run. Wrong at every collection interval
including 0 — a plain race on a static. Clean at one carrier, 1, 4 and 7 wrong at
two, three and four — four buffers, so collisions rise with contention. Pure
arithmetic clean across eight carriers — nothing renders. And three
approximations here were clean because `S := S + 'x'` never calls `Str` at all.

⚠️ **THE SWEEP FOUND TWO MORE OF THE FAMILY, NEITHER REPORTED BY ANYONE.** The
**literal intern table** was unguarded and it *reallocs*, so two carriers meeting
a literal neither had interned gave one of them a freed array — a use-after-free
rather than a wrong answer — and a torn insertion could match `.at` with
`.payload` still nil and answer a String pointing at nothing. The **built-in
value table** appended without a lock, so two carriers reading a built-in as a
value could append one name twice, which makes `Length = Length` **false**, these
comparing by identity [VAL-011] — the only reason that table exists.

Everything else was checked rather than assumed: the open-file list, the arena
chunks, the registry segments and the carrier roster take the heap lock; the
handoff table and the world counters have their own; eighteen more are already
per carrier; the root tables, the subranges, the arguments and the fault stack
are written before any carrier exists. One of the two new locks is off any hot path and
the other is not: a built-in *call* never reaches the interning function, where
**a literal is locked on every evaluation** and generated code evaluates one for
every string literal it meets. Measured at about **10% on a loop that evaluates
a literal and does nothing else** — 0.11 s against 0.10 over three million — and
**nothing measurable on a real compile**, 4.45–4.62 s either way. The read path
cannot be lock-free while the table reallocs, so the price is paid where
correctness needs it.

**`alg_carrier_enter` answers -2 rather than raising.** Without carriers the
stacks record is one shared struct, so a raise from a thread a shim created
longjmps onto main's `jmp_buf`: the program **continues on that thread**, with an
eighth of the stack — measured 524 KB against 8176 — and main abandoned in
`pthread_join`, so it faults arbitrarily later wherever something recurses.
Registering from a newly created thread is the natural shape, which makes this
the one call whose failure cannot travel as a raise.

**A negative `int` returned from C answers a negative** — `Int32`, and DEF-43.
Every integer foreign type was declared to libffi as 64 bits, and a function
returning 32 bits leaves the upper half of the return register unset: -2 came
back as **4294967294**, taking every POSIX `-1` and every negative `SDL_Init`
with it, so `if F () < 0` could never fire. `Int32` is a name for that format in
a foreign declaration and is refused everywhere else, which is `Single`'s own
treatment. It was the **return** and not the argument, which is why every foreign
call that merely passed integers was always correct.

⚠️ **AND A `carriers.sh` ARM WAS A FALSE GREEN.** It read
`*"not available in this build"*`, which matches the **foreign-call** refusal as
readily as the carrier one it was written for — so it reported that `algc` says
so by name about carriers while being satisfied by a message about libffi.
Narrowing it is what exposed it. `./carriers.sh` has nine checks now, and the two
new ones were each seen red for their own cause.

## v0.8.2 — a processor that will not run handed work answers

Nothing in the language changed. `alg_carrier_call` answers **3** where the
processor does not run handed work, where it raised
`A carrier can run only compiled work; compile the program.` — the same shape
v0.8.1 closed for a raise out of the work, one door along.

⚠️ **IT IS THE SAME HANG ON THE PROCESSOR SOMEONE WILL TRY FIRST.** A raise there
unwinds through the foreign frame into whatever guest `try` surrounds the call,
so the natural carrier loop — `enter`, `call`, `leave` — **loses its leave**, and
the carrier stays on the roster for ever: `alg_carrier_enter` and
`alg_carrier_leave` are its only writers, so nothing else puts it back. The tree
walker refuses by decision [RT-040], and `alg_carrier_enter` succeeds there, so a
first loop registers a carrier and then abandons the registration.
`algol24-library` measured it after 0.8.1 — entered 1, left 0.

⚠️ **3 RATHER THAN A NEGATIVE, AND THE CALLER IS WHY.** A caller testing the
answer for truth reads any non-zero as *raised*, which is survivable; a negative
reads as *runnable* to a caller testing `!= 0`, which starts a carrier on a
processor that cannot run one. `algol24-library` had written
`alg_carrier_runnable (h) != 0 ? 1 : 0` against the encoding as shipped, and that
line is what settled it — the same hazard `and` and `or` carry in this language,
in C clothing.

⚠️ **AND A HANDLE-FREE PREDICATE IS NOT IMPLEMENTABLE WITHOUT A FORTY-SIXTH
BUILT-IN**, which was established by trying rather than assumed. The runtime
cannot tell `algc` interpreting from a compiled program, **both being compiled
programs**, so the distinction lives in the kind of value the guest parks and
nowhere the runtime can see without a handle. The tree walker would have to
declare itself, and a no-library `external` is unreachable in a default build
[INI-008] — the build every conformance run uses. Parking a do-nothing and
calling it answers the same question now that calling is safe.

## v0.8.1 — a raise out of carrier work is answered

Nothing in the language changed. `alg_carrier_call` answers **2** where the work
raised, and for the machine it did not: the raise unwound straight through the C
frame into whatever guest `try` surrounded the foreign call, and 2 was never
answered. `algol24-library` found it within hours of 0.8.0 shipping, by counting
either side of the call — entered 1, left 0.

⚠️ **IT IS A HANG RATHER THAN A WRONG ANSWER, which is what makes it worth a
release of its own.** The natural carrier loop is `enter`, `call`, `leave`, and a
raise that unwinds past the call **loses the leave** — so the carrier stays on
the roster and the next collection waits on a thread that will never park. No
diagnostic, no exit code, no partial output. The assurance that *a span is left
on every way out* was about `AlgFrame` and the blocking depth; registration is a
different stack, and nothing covered it.

⚠️ **THE CAUSE IS A RULE THIS REPOSITORY ALREADY DOCUMENTS.** The handler read
`on E : Any`, and `Any` is the absence of a written type rather than a type a
value can be tested against — so `X is Any` is false for everything [VAL-005] and
the arm never selected. A handler written without `on` is the catch-all
[STM-019]. CLAUDE.md states that outright, and `vm/Vm.a24` cites it elsewhere.

**`alg_handoff_discard` forgets parked work that will never be run.** Parking is
a collector root, so a handle parked and never called is a permanent entry —
which is every handle on a processor that cannot run work, including a test that
parks only to ask `alg_carrier_runnable` and then skip. No built-in is needed: a
handle is an Integer, so it is an ordinary no-library `external`.

⚠️ **AND `./carriers.sh` HAS A SEVENTH CHECK**, because neither corpus can hold
this one: a carrier comes from a shim, so no conformance case can make one. It
was seen red with `on E : Any` put back.

## v0.8.0 — a carrier can be handed work

The minor version moves twice over: **`carrier var`** is a context-sensitive
keyword [VAR-019] and **`Handoff`** is a built-in [RT-040]. Both exist because
`algol24-library` is building `Carrier` over them and measured what their absence
costs.

**`Handoff (Work)` parks anything callable and answers an opaque handle**, never
0, so a cell holding none cannot name the first thing parked. The table is a
collector root, which is the half nobody outside this runtime could do: a parked
body is reachable from no variable, the only thing holding it being an integer
in a shim. `alg_carrier_call` runs it on the calling carrier, and
`alg_carrier_runnable` answers whether this processor can — asked BEFORE the
call, because a test that has already called cannot separate *the processor
declined* from *the work did not run*.

⚠️ **PARKING IS UNIFORM AND RUNNING IS NOT, which is what makes it language
rather than a divergence.** All three processors answer alike; whether a carrier
can run the work is the runtime's business, and no program can provoke the
difference from inside the language, a carrier having to come from outside it.

⚠️ **A CARRIER STARTS GUEST CODE, AND THE FIRST DESIGN RESUMED A COROUTINE FROM
C.** That was measured wrong: `alg_coroutine_resume` exchanges this runtime's
execution record and NOT the machine's own arrays or the tree walker's
environment, so the work ran on the resumer's slots and overwrote them — a local
of main's came back holding another value's bytes, under the machine, silently.
Three processors, three currencies, one defect.

⚠️ **AND THE REAL BARRIER WAS NOT PER-CARRIER STATE BUT WHO CAN CALL THE
CALLABLE.** `alg_call` runs what the HOST can call. The machine's callable is a
`VmClosure` and the tree walker's an `ObjFunction`, both guest instances of those
processors' own classes, so each needs ITSELF to run its own work. The machine
offers `alg_vm_offer_handoff` at start-up — registered rather than looked up,
because `dlfcn.h` is included under ALG_FFI alone and the runtime every compiled
program links must not depend on the machine existing.

**`carrier var X` gives each carrier its own copy** of a module-level variable.
The machine keeps **twenty-six** of them — its value stack, frames, try records
and registers — where one set for the process is right for a coroutine, which
runs alone, and wrong for a carrier. Measured at about +7% on `Fib (27)`.

⚠️ **THE SET IS NOT THE ONE `Stacks`/`Standing` EXCHANGE.** Eighteen was the
coroutine list; the machine's REGISTERS — `Running`, `CodeBytes`, `Constants`,
`IP`, `Base`, `Cells`, `Answer`, `Live` — are a second set that `NestedRun`
saves, invisible while only one execution runs at a time. With eighteen marked
and eight shared, main's List came back reading `<fn MainHolds>`.

⚠️ **AN INITIALIZER RUNS ON ONE CARRIER** [VAR-019], and that is the hazard in
the feature rather than in a program. `carrier var Live := True;` is nil on every
carrier but the one that loaded the unit, so a loop guarded by it runs no
iterations and REPORTS SUCCESS: the machine ran the work, printed nothing and
answered 0.

**The runtime declares its own blocking I/O**, eleven spans — `fopen`, the line
read, the read of a whole file, TextFile's write, flush and close, Buffer's load
and save, the console and the error stream. A carrier inside `fgetc` reaches no
safe point, so a collector waiting for it to park waits for ever. Four are
deliberately not declared: `fault_report` is a signal handler where a mutex is
the deadlock `fflush` is already guarded against, and three are program-ending
paths.

⚠️ **AND `alg_carrier_blocking` HAD A DEADLOCK FROM THE DAY IT WAS WRITTEN.**
Leaving a span decrements `world_blocking` and then waits, without counting
itself as parked while waiting — so a collector already waiting on
`parked + blocking` waits for a thread that is itself waiting for that
collector. Nothing reached it because the only declarations were in a library's
shims, whose carrier never collects. **This release is a floor for anything
running work on a second carrier.**

⚠️ **A SPAN IS LEFT ON EVERY WAY OUT, A RAISE INCLUDED.** `AlgFrame` records the
depth and `alg_raise` unwinds to it, as it already does for the root and hold
stacks. A `file_error` out of a wrapped read would otherwise leave the world
stopped.

**The tree walker refuses rather than carrying**, by decision. It keeps one
environment per `Interpreter`, and its own test blocks construct an Interpreter
inside a running one, so module-level per-carrier state would have the inner
constructor clobber the outer's. Making it per-instance AND per-carrier is about
eighty-five sites in `LookupVariable` and the visitors, in the processor
everything else is measured against.

## v0.7.7 — the binaries that ship can carry

Nothing in the language changed, and no program behaves differently. v0.7.6
added the carrier primitives and shipped binaries that could not use them:
`ALG_CARRIERS` was off in both builds, so `alg_carrier_blocking` was absent from
every installed `algc` and `algvm`.

⚠️ **AND `alg_carrier_enter` SUCCEEDED THERE, WHICH IS WORSE THAN MISSING.** It
sat outside the guard, so it handed out roster slots while `ALG_PER_CARRIER`
expanded to nothing — every carrier sharing one record, one arena bump, one
registry segment and one set of caches. The installed 0.7.6 `algc` answers
`entered as carrier 0` to this day. An API that reports success and silently
shares state is the worst shape an API can take, and this one was reachable the
moment the library declared its first `external`.

**Carriers are not a switch on the machine**, for the reason foreign calls are
not: a carrier is a feature of the language that `algol24-library` builds
`Carrier` over, so a binary without them cannot run a program that asks for one.
`./vm/build.sh` and `./bootstrap/build.sh` both define `ALG_CARRIERS` and link
`-lpthread` now.

⚠️ **AND THAT IS A DIFFERENT QUESTION FROM libffi, which is why `--ffi` stays a
switch and this does not.** The compiler must build from a C compiler and
nothing else, so libffi is a dependency it cannot assume; pthreads are POSIX,
and MinGW has them. `CARRIERS=0` opts out for a platform where the link fails.

**The API is present and honest in a build without carriers.**
`alg_carrier_enter` raises `Carriers are not available in this build.` by name,
which is [INI-008]'s shape for a build without foreign calls and for one without
a stack switch. An emitted program wanting carriers adds
`-DALG_CARRIERS -lpthread`, exactly as one wanting foreign calls adds
`-DALG_FFI -lffi -lm`.

⚠️ **NO GATE FOUND THIS AND THE INSTALLED BINARY DID.** The source was right,
the build was right, fourteen gates were green, and the artifact could not do
the thing the release was about — five primitives, four reachable, and the
fifth the one a carrier cannot work without. `./carriers.sh` has a third and
fourth check now, and they ask by **resolving the names the way a program
does**: the first attempt read the symbol table with `nm` and reported all six
missing from an installed `algc` that resolves them perfectly well, Homebrew
having stripped it while `dlsym` reads the dynamic exports instead. A release is
what ships, not what compiles.

## v0.7.6 — the primitives a carrier needs, and nothing a program sees

**Nothing in the language changed**, and no program behaves differently. This is
the core half of `PROPOSAL-THREADS.md`'s level 3: the runtime can now give an
operating-system thread everything it needs to run guest code, and
`algol24-library` builds `Carrier` over it the way it already builds `Thread`
over coroutines.

**What a carrier owns** is a record reached through one pointer — its roots, its
held temporaries, its frames, its renders, its scratch and its collection tick —
plus its own arena block, its own registry segment, its own free lists, its own
text heap and its own four caches. What stays shared is the arena's chunk list
and the registry's segment list, so the collector still walks every object once.

**What the library calls**, all exported by name and reached by a no-library
`external`:

| | |
| --- | --- |
| `alg_carrier_enter`, `alg_carrier_leave` | join and leave the roster |
| `alg_carrier_blocking` | a call that will reach no safe point |
| `alg_interlocked_add`, `_read`, `_swap` | the three operations the language cannot express |

⚠️ **THE LIBRARY MAKES A CARRIER AND THE CORE ACCEPTS ONE.** `alg_carrier_enter`
takes no thread: it registers the caller. Creating an operating-system thread is
something a shim can do, so by the rule that divides this work the core must not
— and giving that thread a record the collector can reach is something nobody
else can, so the core must.

⚠️ **AND IT COSTS A PROGRAM WITHOUT CARRIERS NOTHING, which was measured rather
than hoped.** `ALG_CARRIERS` is off by default and the record folds back to a
plain global: 322 thread-local accesses with it, none without, and the emitted C
is byte-identical. A per-field thread-local scheme measured +16% on the same
workload; one record measured nothing, because the cost is the number of
descriptor lookups a function needs rather than the qualifier.

⚠️ **`./carriers.sh` IS THE FOURTEENTH GATE, and it exists because six defects
did.** The increment that added the barrier produced six where the five
structural increments before it produced none between them — a carrier count
that was a high-water mark, a carrier that could never park, per-carrier bump
pointers still linking into shared lists, an unbalanced unlock, an
unsynchronised roster, and a carrier queued to collect counted as neither parked
nor blocked. Both of the gate's checks were seen red before being trusted.

⚠️ **PARALLEL MARKING IS NOT IN THIS RELEASE AND IS NOT NEEDED FOR IT.** A
collection stops every carrier and marks on one of them, so its serial fraction
is the whole mark rather than the mark divided by the carriers. On `prism`'s own
profile that is the difference between about 3.3x and 3.9x at four carriers. It
changes how fast a collection finishes and never what it computes, so it needs
no language change and no library change, and lands when it is built.

⚠️ **NO CARRIER HAS YET RUN A LINE OF GUEST ALGOL-24.** Everything here was
exercised by C probes calling the runtime directly, because making a carrier is
the library's to do and the library has not done it yet. The first real test is
theirs, and it is the one that matters.

## v0.7.5 — the machine collects on its own policy

**Nothing in the language changed**, and one driver went away.

The machine states a collection policy — `--collect N`, every N instructions,
2,000,000 by default — and ran a **second** one underneath it. `algvm` is itself
a compiled Algol-24 program, so the emitter's own safe points fired inside it
at `ALG_COLLECT_EVERY`'s default of 100,000 loop iterations, which is a policy
for a compiled program rather than for a machine with an instruction boundary
of its own. Four fifths of the machine's collections came from the knob that
was not its own.

`alg_own_collection` hands collection over, and `vm/run.a24` calls it where the
machine's policy is already stated. On `prism`'s world build:

| | building | frames | peak |
| --- | --- | --- | --- |
| before | 87.3 s | 14.4 fps | 271 MB |
| after | **57.7 s** | **19.7 fps** | 319 MB |

So **34% off the build and 37% more frames, for 18% more peak memory** — and
the old profile is exactly one variable away, because an explicit
`ALG_COLLECT_EVERY` overrides the hand-over and restores both drivers.

**`--collect 0` turns collection off now, which `vm/run.a24` had claimed for
several releases.** It did not: the loop tick kept collecting whatever the flag
said. That matters beyond the documentation, because `--collect 0` is the
obvious instrument for asking whether the collector is involved in a defect at
all, and it answered the wrong question — which cost a wrong conclusion during
the `DEF-42` hunt.

**And the knob reaches the memory now.** Compiling the compiler on the machine
reads 242 MB at 5,000,000 against 90 MB at 200,000, where the figures this
replaces moved from 780 MB to 658 across the same 25-fold change. A knob whose
whole range moves the number by 7% is a knob connected to nothing, and that
should have been read as the finding it was.

⚠️ **WHAT THE KNOB BUYS DEPENDS ON THE WORKLOAD, and a compile is the
favourable case.** It discards its ASTs and its strings, so collecting more
often reclaims more. A program whose peak is LIVE data does not answer the knob
at all: `prism`'s world build reads 319 MB at 2,000,000 and 358 at 500,000 —
flat to noisy in a band, while the time climbs 19%. An instruction count cannot
control a heap whose size is what the program is holding, which is the argument
for a rule measured against the live set instead, and `prism` has proposed one.

⚠️ **THE TWO DRIVERS COVERED DIFFERENT WORK, which is why the hand-over is
said at the run and not at start-up.** The loop tick is what collects while a
program is being COMPILED, where the machine's instruction interval does not
apply at all — compiling `prism`'s engine peaks at 86 MB with it and 185
without. Handing over any earlier would have traded one regression for another.

## v0.7.4 — a pointer the runtime had stopped owning

**`DEF-42` is fixed, and v0.7.3 named its cause wrong.** That release closed it
on the strength of a green run at one collection schedule; the library swept the
schedule and found the fault intact, with the default merely sitting clear of a
failing band.

The cause is not marking. `closing_co` is a raw `ObjCoroutine *` compared by
**identity**, and `alg_coroutine_close` saves and restores it around the resume
— so a cleanup that **raises** during a close jumps past the restore and leaves
it naming a coroutine that is over. Harmless until the body is handed out again:
the next coroutine at that address then answers `closing_co == co`, and its
first `Yield` reports `A coroutine cannot yield while closing.` about a close
that finished before it existed. `obj_release` forgets the pointer now, which is
the rule the text cache already carried one layer down — **any cache keyed on an
address must be dropped when the block is released.**

⚠️ **MARKING WAS COMPLETE THE WHOLE TIME.** Collecting at every safe point
failed while never collecting passed, which says the rate is innocent and
reachability is at fault — and both sessions working on it concluded marking.
What settled it was a checker that asks, after marking and before sweeping,
whether any live container still names an unmarked object: across sequences,
cells and instances it answered *complete* on the failing run. A dangling
pointer was being compared, which no marking check can see and which
`ALG_POISON=1` hides perfectly.

⚠️ **AND A DEFECT WHOSE SYMPTOM MOVES WITH THE SCHEDULE CANNOT BE CLOSED BY A
GREEN RUN AT ONE SCHEDULE.** The sweep that found it is the sweep that has to
confirm it. It is confirmed across intervals 0, 1, 50, 300, 1000, 5000, 10000,
40000 and the default, with repetition, on the shipped library and on a
perturbed copy.

**Every built-in call stops allocating twenty-two heap cells.** `CallBuiltin`'s
`Coroutine` arm declared a nested procedure capturing one local, and boxing is
decided per **frame** and conservatively [FUN-009] — so the whole frame boxed on
every call of every built-in. `prism` measured 22.8 million cells on a load that
allocated none before coroutines existed, and about 40% of its load time; the
nested body lives in a function of its own now. `prism`'s P-24.

⚠️ **ANY NESTED SUBPROGRAM IN A HOT MACHINE FUNCTION DOES THIS**, which is
larger than the case: the emitter cannot know which locals a nested body reads
without a free-variable analysis, so it boxes them all. The right trade where
the frame is cold, and a bad one in the dispatch path.

**The safe point moved off the top of every instruction.** v0.7.3 put it at the
head of the C dispatch loop, where `Fib (27)` measured 1.4% — and `prism`
measured **6%** of both its build and its frame rate, because its instructions
are mostly the fast inline arms. It now sits in the nine arms that can come
round again: `OP_LOOP`, `OP_RETURN`, `OP_LONG` and the six call forms. No
unbounded run of instructions misses all nine, `OP_JUMP` only going forward.
The placement and its reasoning are `prism`'s.

⚠️ **THAT PLACEMENT COULD NOT SHIP UNTIL DEF-42 WAS FIXED, which is worth
recording as evidence rather than as caution.** With the fault still live, the
sparser placement moved the shipped default *into* a failing band — green on
prism's workload and red on the library's, from one change. While a
reachability fault is open, every change to when collections happen is a
lottery over which programs break.

## v0.7.3 — the C dispatch loop collects where the machine says it is safe to

One fix, and it closes the annex again. `DEF-42` was a collection firing
somewhere the machine never promised was safe, and the cause was an absence:
**the C dispatch loop had no safe point at all.**

The Algol-24 dispatch loop is a loop in compiled Algol-24, so the emitter puts
a safe point at the top of its body — and `vm/dispatch.c` replaced that body.
Collections therefore fired only where a handler happened to contain a loop of
its own, which is never the top-of-instruction boundary `Vm.a24` documents:
*every live guest value is on `Slots` or in a module-level variable* is a
statement about **there**, and says nothing about the middle of a handler. The
symptom was a guest `List` reading **empty** while a program still held it,
which stopped a scheduler walking it.

That one absence accounts for every strange thing about it: `--collect 0`
changed nothing, because the machine's own interval lives in the Algol-24 body
the C loop replaces; `ALG_COLLECT_EVERY` controlled it, those being the emitted
safe points inside handlers; and **any** added top-level declaration moved it,
because a declaration shifts which instruction the tick lands on.

⚠️ **THE TWO LOOPS NOW AGREE, which nothing holds them to.** `vm/conform.sh`
runs the corpus under the C loop alone, so the only thing that compared them was
this defect. `vm/dispatch.sh` now fails if the generated loop has no safe point
— seen red by removing it from the generator — which catches this regression
and not the wider class.

⚠️ **IT MOVED UNDER OBSERVATION AND RESISTED REDUCTION**, which is why it took
so long and is worth recording. An `fprintf` in the release path changed which
test failed; cutting anything out of the program changed the allocation schedule
and the schedule was the trigger. What found it was neither instrument but a
question: **which of the two dispatch loops fails?** `--algol-loop` passed and
the C loop did not, and the difference was one line.

**Measured, because this is the dispatch loop.** `Fib (27)` reads **0.72 s
against 0.73**, three interleaved pairs — about 1.4%, beside the 2.5% the trace
test already costs there. One increment and one compare per instruction, which
is what every compiled loop body in the language pays.

The pairing stays on `algol24-library 0.4.1`, and the `revision` v0.7.2_1
carried is reset, the version having moved.

## v0.7.2_1 — the pairing moves to `algol24-library 0.4.1`

A **revision** rather than a release: nothing in the core changed, and bumping
its version would claim a change this repository did not make. What moved is
the pinned library, to a fix of theirs — two readings of `clock ()` that
disagreed about the same instant, so a thread with a millisecond left to sleep
was reported as a deadlock about once in twenty-five runs. Homebrew keys a
bottle on version and revision together, which is what makes an installed keg
take it.

⚠️ **`spec/spec.sh` HOLDS THE LIBRARY PIN IN THREE PLACES NOW** — both formulae
and the Windows workflow's own `ref:` — so this is a three-file change or the
gate goes red. That check exists because v0.7.1 published a Windows package
carrying a different library version from the one the formulae named.

**And `spec/DEFECTS.md` is no longer empty.** `DEF-42` is filed against the
bytecode machine's own collector: `algvm` is itself a compiled Algol-24 program,
something live is not marked, and the damage shows only when the body is handed
back out — a guest `List` that reads empty while a program still holds it. It
is **pre-existing**, reproducing identically on a machine built from the
`v0.7.1` tag, so v0.7.2's own collector change did not cause it.

⚠️ **The annex said "there are none" for about an hour and was wrong**, which
is the hazard of writing a count down at all: the next report arrived while the
ink was wet. `algol24-library`'s L-11.

⚠️ **DEF-42 carries no reproduction in `defects/`, and says so in the entry.**
The only known one is a perturbation of the library's own `threads.a24` — that
file with one unused declaration added — which this repository cannot check in:
the library has its own maintainer and a copy here would be a fork of a file
that moves. `spec/spec.sh` accepts a marked absence and **names it in the
report** rather than hiding it, in the shape `vm/reference.sh` already uses for
an opcode it cannot describe; an exemption claimed for an entry that does have a
reproduction fails, and both directions were seen red.

## v0.7.2 — the defects annex is empty

Every open defect is closed. `spec/DEFECTS.md` held four and holds none, which
it has never done before — and that is a statement about today rather than a
claim that the implementation is finished: the next report from a project using
the language will open it again, which is what the file is for.

Nothing in the language changed. Two of the four were **correct programs being
refused**, one was a **wrong answer**, and one was **memory**.

**`Val` reads the language's numbers instead of C's.** It delegated acceptance
to `strtod`, whose idea of a number is a different language's, so five forms
disagreed with [RT-009]: `'0x1F'` answered a Double where a hex literal is an
Integer, `'1_000'` was refused where a separator is permitted, and `' 42'`,
`'.5'`, `'5.'` and `'+7'` were accepted where no literal spells them.

```algol24
Val ('0x1F')     // was Double 31.0, now Integer 31
Val ('1_000')    // was refused, now Integer 1000
Val ('5.')       // was Double 5.0, now refused
```

⚠️ **Only the acceptance moved; the arithmetic did not.** A Double still goes
to `strtod`, because a correctly-rounded decimal-to-binary conversion is a hard
numerical problem it already solves — an Algol-24 rewrite got every literal
form right and read `1.0E300` back as `1.0000000000000002E300`. What bounded
the risk is that `Val` is the scanner's own number parser: `ScanNumber` reads a
radix literal and a plain integer itself and reaches `Val` only where a point
or an exponent has already made the literal a Double, so no literal form
depended on the parts that were narrowed. `conformance/0265`.

**A deduced type is visible above its own declaration.** [DCL-007] resolves a
free name in a body when the body **runs**, so a subprogram may read a
module-level `var` or `const` declared below it — and a *written* type was
visible there while a *deduced* one was not, so [VAR-006] refused the
assignment as *found an untyped expression* about a correct program. It reached
this compiler's own sources: `ObjFunction.a24` declares `EXACT` below the
`Select` that reads it, so writing the natural `for var Pass : Integer := EXACT;`
made `algc` refuse the file it was built from, and the absence of a type was the
only reason it compiled. The fix is a pass of its own, after the one that
records written types and before any body is checked. `conformance/0266`.

**A class declared in a body is a local like any other**, in all three
processors. The bytecode machine did not box it, so in a frame that also
declares a nested subprogram every read of the class's name went through a box
that was never made — `Undefined property 'Held'`, an internal field named at a
program with no such name. The C back end did not emit the construction at all:
its survey of which classes a file declares walked a unit's **top-level**
statements, so a class in a body had its handle emitted and its construction
refused as `Undefined variable 'Thing'`. `conformance/0264`.

**A boxed local is reclaimed, and so is a closure's array of them.** A frame
that declares a nested subprogram boxes every local, conservatively [FUN-009],
and a cell came from the arena with no owning object — so the collector could
neither see it nor release it, and each **call** to such a frame leaked one
block per local plus one array per closure, for the life of the process. A cell
is an ordinary object now, which gives it marking and sweeping for free: the
shadow stack already roots a frame's locals. `collector.sh`'s new `flat-cells`
is the gate, and it reads a flat 35 MB across a tenfold scale where v0.7.1 read
55 MB against 426.

⚠️ **This moved a contract that was documented as frozen.** `cells` in
`AlgFunction` is an array of cell **values** where it was an array of pointers
to values. That is the convention `vm/dispatch.c` reaches Algol-24 handlers
through, and its own note said the breakage would be a regeneration away —
which proved exactly true, since handlers are called with `NULL` for cells and
only the declarations changed.

⚠️ **And it needed a generation to cross, which the normal reseed does not do.**
`alg_cell`'s signature changed and the checked-in seed *calls* it, so the old
seed cannot compile against the new runtime at all — the same hazard as removing
a runtime function in one generation, and worse in kind. The bootstrap crossed
it by building generation 1 against the **old** runtime, emitting generation 2
with it, and compiling that against the new one. The committed state is
self-consistent and `fixedpoint.sh` reproduces it in one generation.

⚠️ **One new check, because a version pin drifted in v0.7.1.** `windows.yml`
fetches the library separately from the two formulae, and its own comment
claimed the three ship one pairing; nothing held it to that, so the v0.7.1
Windows zip was published carrying `algol24-library 0.3.1` while macOS and Linux
carried 0.4.0. `spec/spec.sh` holds the three pins to each other now. The
published asset was replaced.

## v0.7.1 — a caught name belongs to its arm

Nothing in the language changed and one thing it had never said now has an
answer: **an `except` arm's variable is scoped to that arm**, in every
processor. The tree walker bound it in the *enclosing* scope — assigning over a
variable of that name, or creating one where there was none, and leaving it
behind once the arm was over. The bytecode machine and the C back end both
scoped it, so this was the interpreter alone: the processor a program is
developed on, and the one `./test.sh` uses.

**The damage was a type, not a name.**

```algol24
var Count := 0;

procedure Hit ();
begin
    Count := Count + 1;
end

try
    raise 'boom';
except
    on Count : String do Hit ();
end
WriteLn ('Count = ' + Str (Count));      // was: Count = boom1
```

An `Integer` accumulator came back holding a String, after which `Count + 1`
concatenated rather than added. Nothing raised and nothing warned, in a
language where a written type is not a suggestion [VAR-006]. The bare `except`
form was worse in its way, binding the raised value to a variable named
**`Any`** — a type's name, for a form that writes no variable at all.

**[STM-017] had the answer in the rules already**, which is why this needed no
decision between two defensible readings. Two handlers for one **type** are
refused and two for one **name** are not [STM-023], so `on e : Alpha` beside
`on e : Beta` is a legal program — and a name bound in the enclosing scope
would make that program one name declared three times in one scope, which
[VAR-007] refuses in every scope. Both rules stand only if each arm scopes its
own. The rule says so outright now, as [DCL-008] already does of a `for`
variable one statement along. `conformance/0261` and `0262` are the cases.

Reported by `algol24-library` as L-9, and found the way these things are: a
probe named its coroutine `E` and caught with `on e`, which [SRC-011] makes one
name.

**A coroutine gets as much stack as the main execution**, where it used to get
an eighth of it. A recursive walk that ran 738 frames deep in the tree walker
managed 90 inside a coroutine — the same code, run in the place [RT-037] exists
to let it run — and the ratio was simply the megabyte a coroutine reserved
against the eight the operating system gives the main thread. So a call tree
that worked ran out of stack on being moved inside a `Coroutine`, which is the
move level 1 asks a program to make. Each platform now matches its own main
thread, which is what makes the *property* portable where the figure is not,
and [RT-037] states the property rather than a number. Measured free: ten
thousand suspended coroutines hold the same resident memory at either figure,
an untouched page never being committed. `algol24-library`'s H-4.

**A stack that does run out now says so, instead of taking the program's output
with it.** An overflow faults on the guard page, and stdout is fully buffered
the moment it is redirected — so a program that recursed away printed
**nothing** that a pipe could see, not even lines it had completed long before.
At a terminal it looked fine, stdout being line-buffered there, so it hid from
the one place a person watches and showed itself in every harness. The tree
walker and compiled programs now flush what they wrote, report
`Uncaught: The call stack overflowed.` and exit 70 — the sentence and the exit
status the bytecode machine already gave, so a runaway recursion fails the same
way whichever processor runs it. POSIX only: Windows raises a structured
exception rather than delivering a signal, and closing that is its own piece of
work.

⚠️ **A sanitizer's handler is left alone.** A runtime built under
AddressSanitizer or ThreadSanitizer installs nothing, because those report far
more than a sentence and `prism` builds this runtime under them.

**And an `except` arm reads the captures of its own frame on the bytecode
machine**, where it read the raising frame's. A raise unwinds into the frame
that opened the `try`, which need not be the frame that raised — the machine
restored the chunk, the frame, the base and the stack depth into the handler
and not the captured cells, so an arm or a cleanup reading a captured variable
answered `Index N out of range 0..-1`: the raising frame's cells, which are the
empty list wherever that frame captured nothing.

It takes four things at once, which is why no case had met it — a nested
subprogram that captures, a `try` inside it, a raise from a **deeper** frame,
and an arm that reads a capture. `conformance/0209` has the first two and
raises in the capturing frame itself. The cells are recorded with the region
now, as the chunk and the base already were. `conformance/0263` is the case.

⚠️ **It is not about coroutines and has been there far longer than they
have**, though that is how it was found: `algol24-library`'s L-10, a thread
whose cleanup released a lock after `Close` unwound it from inside `Sleep`,
several frames below the body — which is what made the two frames differ. It
reproduces in twenty-three lines with no coroutine in the program.

**And a class declared in a body is boxed like any other local** on the
machine, which was the **fourth** site to forget it — after the handler's
variable, the `for … in` variable and a nested subprogram's own name. The class
stays where it was made and that slot *is* the local, exactly as a `var`'s
value does, so in a frame that declares a nested subprogram every read of the
name goes through a box. A raw class in the slot answered
`Undefined property 'Held'`, naming an internal field at a program with no such
name, and constructing the class was enough to meet it. `algol24-library`'s
threads unit declares a `Thread` subclass inside a test block that also
declares nested subprograms, which is that shape exactly.

⚠️ **The C back end emits a STUB for the same declaration, and that is now
`DEF-41`.** A class declared in a body — boxing or not — compiles to
`alg_error("Undefined variable 'Thing'.")` at the construction, so a program
both other processors run aborts at run time naming a name it declared. It is
not refused by name, which is what makes it a defect rather than a documented
limit, and it is **why no conformance case carries either fix**: by this
project's own question the interpreter is right, so the case belongs in
`conformance/` and the back end failing it is a compiler gap rather than a
report. `defects.sh` holds the machine's two halves against the interpreter
until the emission exists.

**The library pairing moves to `algol24-library 0.4.0`**, which is the release
carrying `threads.a24` — the scheduler over v0.7.0's primitives, and level 2 of
`PROPOSAL-THREADS.md`. Its surface is the proposal's section 3 and it took
nothing from the core that is not already here.

## v0.7.0 — an execution of its own

The language gains **coroutines** — `Coroutine`, `Yield`, `Close` — and a
**lazy walk** over one. The minor version moves for the walk rather than for the
coroutines: `for … in` means something new where the thing walked offers
`Next` and `Current`, which is a change to what an existing program could mean,
where the three built-ins only add names. `PROPOSAL-THREADS.md` is the demand,
measured out of `prism` learning to load a world behind its title screen a few
milliseconds a frame, and this is **level 1 of three**. The scheduler is
`algol24-library`'s, over these primitives; carriers are designed and priced
and not built.

**An execution of its own, with its own stack.**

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

`C.Resume ()` runs it until its next `Yield` or its end and answers **whether it
gave way** rather than whether it finished; `C.Current` is what the last `Yield`
handed over; `C.Done` says whether the body has ended; `C.Close ()` ends a
suspended one. [RT-037] to [RT-039].

**The stack is the whole of what it is for.** A `Yield` may be written **several
frames below** the `Resume`, in subprograms that know nothing about coroutines
and carry no state of their own, and the resume continues inside the one that
gave way with every local of every frame between them intact. That is what a
generator cannot do, and why this is not one. It is also what lets a project
delete a hand-written state machine rather than rename it.

**`Close` runs every `finally` and matches no handler.** It resumes a suspended
coroutine with its `Yield` **unwinding** instead of answering, so each cleanup
between that `Yield` and the body runs, innermost first, and no `except` arm
takes it — not a typed one, not a catch-all. It answers whether it closed one,
so `false` where the body had already ended, which makes closing twice and
closing a finished one both safe. A cleanup may still raise, and that raise
replaces the close as it replaces anything else leaving [STM-025].

**A lazy walk is the sixth structural protocol** [TYP-018], beside `Contains`,
`ToString`, `Elements`, `Compare` and `Get`/`Put`. A value is walked lazily when
it is a `Coroutine`, or an instance whose class declares `Next` taking no
arguments and a `Current` read without parentheses. **`Elements` wins where a
class declares both**, so [STM-009]'s snapshot keeps its own meaning and nothing
that walks today walks differently — and a class with only the new pair is
`Can only iterate a collection or a String.` without it, so this turns an error
into a walk and changes no working program.

⚠️ **BOTH MEMBERS, AND A REAL CLASS IS WHY THAT IS WRITTEN DOWN.** The walk
binds `Current`, so a class offering `Next` alone satisfies nothing. Keying on
`Next` by itself would be a silent wrong answer rather than a refusal:
`algol24-library`'s `Directory` declares `function Next () : String` and no
`Current`, so it would have become iterable and handed the loop a String where
it wants a Boolean — every non-empty name truthy, the walk ending at the empty
one. They found it by auditing their own thirteen units against the design and
asked, which is the cheapest place that question could have been answered.

**It is faster.** `for … in` now walks a cursor — the materialized sequence for
a collection, the walked value itself where it walks lazily — so the loop asks
`OP_MORE` where it asked `At < Over.Length`. The old condition did a
folded-name member lookup for `Length` once an iteration: four million passes
over a List read **4.35–4.60 s before and 3.77–3.97 after**, interleaved.

**A one-line program holds 3.5 MB where it held 36.0.** The machine's call
stack, value stack and handler stack now grow from a small start to the same
ceilings, which is what makes an execution of its own affordable — ten thousand
suspended coroutines hold **339 MB** where they were killed by the operating
system at about 2 GB. `Fib (27)` reads 0.73–0.76 s either way, and the limits
and their diagnostics are unchanged.

**What this does not have.** Nothing runs in parallel: one execution runs at a
time and gives way where a program says so, which is why none of this costs a
program that does not use it. Real threads are level 3 of the proposal, priced
at **+15%** on a call-heavy program because every piece of the runtime's
process-wide state would have to become thread-local — `alg_root_top` among
them, which generated code reads and writes inline. That objection came from
`finished/PROPOSAL-CONCURRENCY.md`, which this release rejects and replaces,
and it was never refuted: it was deferred to a proposal that prices it.

⚠️ **EVERY PLATFORM THIS SHIPS ON HAS THEM, Windows included, and that was
nearly not true.** Giving way means setting one execution's stack aside and
taking up another's, which is hand-written assembly per calling convention:
AArch64, x86-64 **SysV**, and **Microsoft x64**, the last of which saves
`rdi`, `rsi` and `xmm6`–`xmm15` on top of SysV's six registers and exchanges
the stack bounds Windows keeps in the Thread Environment Block — which x64
unwinding consults, and `setjmp`/`longjmp` is how this runtime raises.

⚠️ **AND THE WINDOWS ARM PASSED CI BEFORE IT WORKED, which is the part worth
reading.** The job built it and ran nothing that used it, because no test
block on any platform makes a coroutine — so a green run meant only that the
assembly ASSEMBLED. A step that resumes one, yields two frames down, closes it
and raises out of it went in, and **segfaulted on its first run**: the frame
handed the body `rsp` congruent to 0 modulo 16 where a `call` leaves 8, and
Microsoft x64 spills vector registers with the aligned form. Eight bytes of
padding fixed it. The POSIX arms hand over 0 and work — measured — so this
was a rule that bites on one platform only, and the arm nobody could run
locally is exactly the one to write to the rule rather than the observation.

A build **without** a switch is still a build the language describes: there,
`Coroutine (Body)` is `Coroutines are not available in this build.` — the
shape [INI-008] already uses for a build without foreign calls, and
**catchable**, so a program may try for one and take another path:

```algol24
try
    Worker := Coroutine (Body);
except
    on e : String do Worker := Nil;      // do it the other way
end
```

Everything else answers the same whether a build has one or not:
`5 is Coroutine` is false rather than an error, `Yield ()` outside a coroutine
answers `false`, and only the constructor refuses [RT-037].

⚠️ **WINDOWS COMMITS A COROUTINE'S STACK WHERE POSIX LEAVES IT LAZY**, which
is the one place the platforms differ in cost rather than in behaviour.
`mmap` commits a page when a page is touched, so ten thousand suspended
coroutines hold 339 MB; Windows faults on reserved-but-uncommitted memory and
grows a real thread's stack with armed guard pages, so a stack of our own
commits its whole reservation. That is charge rather than residency — the
pages stay out of the working set — but it is charged against RAM plus
pagefile, so a Windows program is bounded in how many coroutines it may hold
where a POSIX one is not. Carrying the guard-page scheme is what closes it.

⚠️ **A COROUTINE COLLECTED WHILE SUSPENDED DOES NOT RUN ITS CLEANUPS.** Nothing
of a program's may run inside a collection — it would raise, allocate or give
way — so an abandoned execution's stack is simply released. A program that wants
its cleanups run calls `Close`, which is what `Close` is for.

`conformance/0255`–`0260` are the cases, and `collector/flat-coroutines.a24` is
the scale case that holds the memory claim: an abandoned coroutine's mapped
stack, its roots, its held temporaries, its unfinished renders and its locals
all come back, at two scales ten times apart, which output cannot see.

---

## v0.6.1 — the pass between two that located said nothing

**Nothing in the language changed**: every program v0.6.0 accepted it accepts,
and every program it refused it refuses. What changed is what a *refused*
program is told. Reported by `algol24-library` as L-8, by adopting `finally` the
day it shipped rather than the week after.

**A resolution error now prints its excerpt.**

```
[ERROR] never.a24: Can't leave a 'finally' by 'Exit'.
[ERROR] 10 |         Exit 1;
[ERROR]    |         ^^^^
Uncaught: Can't leave a 'finally' by 'Exit'.
```

The second and third lines are new. [ERR-005] has always asked a "**parse** or
**resolution** error" for a three-line excerpt naming the file, the line and the
offending token; the Resolver printed the message alone, for all of its
refusals, since the pass was written. So **resolution was the only unlocated
kind in the language** — a parse error located above it, a runtime error located
below it in [ERR-003]'s own `at file:line` shape, and the pass between them said
nothing. A program with more than one candidate site named none of them.

Every refusal in that pass goes through one funnel now, as the Parser's do. A
token was already in reach at each: a jump statement carries its keyword, a
declaration its name, an expression its own token. One site needed more — the
inheritance-cycle check walks a map of folded names with no statement in scope,
so it keeps each class's name token beside the edge it contributed, and the
caret lands on the class whose chain closed.

**And a duplicate name says which name, in every scope.**

```algol24
procedure Holds ();
begin
    var Twin := 1;
    var Twin := 2;      // 'Twin' is already defined.
end
```

[VAR-007] says a name may not be declared twice "in one scope" and gives the
wording `'X' is already defined.` A duplicate at the **top level** answered
that; a duplicate in a block, a subprogram body or a parameter list answered
`Already a variable with this name in this scope.`, which names neither the
identifier nor either declaration. **One fault read two ways, and the half that
named nothing was the one inside a body** — where a reader has least context,
and where it was also unlocated. The wording is now the rule's in both, and the
nameless message is gone from the language.

### Why nothing caught either

Worth more than the fix. **Four cases in the corpus were empty programs.**
`refusals/0016` (`this` outside a class), `0017` (`super` outside a class),
`0022` (`Exit` at top level) and `0027` (inherit from self) were each one byte
and expected `exit: 0`. They printed no diagnostic, so there was nothing to
compare — and all four are resolution errors. The corpus hole and the defect
were the same hole. All four carry real programs now, and eleven recorded
fixtures gained the excerpt they should always have carried.

**And the fixtures were recorded correctly, by the rule that says to.** Copy the
output rather than retyping it is the advice throughout this project, and it is
right: it prevents a typo. It is also worthless for checking a claim, and
nothing in the advice says which of the two you are doing. [ERR-005] stated the
correct answer in the authoritative place, twenty lines from fixtures that
contradicted it, both halves machine-readable, and no script read both.

`refusals/0204` covers the scope [VAR-007] had never been measured in:
`refusals/0009` is a duplicate at the top level, which took the correct path, so
the rule's own case could never reach the message that broke it.

---

## v0.6.0 — a cleanup that runs on every way out, and a walk hands over a fresh variable

The language gains **`finally`**, a keyword, which is why the minor version
moves. Asked for by `algol24-library`, which counted what it costs them not to
have one: a leaked file handle where a raise crosses a `ReadAll`, a terminal
left in raw mode where a raise crosses an event loop, and set-then-restore
pairs by the dozen in `graph` and `crt` that restore only on the way out.

**A `try` may carry a `finally`, with or without handlers.**

```algol24
try
    Screen.StampTarget (Buffer);
    Draw (World);
finally
    Screen.StampTarget (nil);      // every way out, not just the happy one
end
```

The statements run **once, whenever control leaves the `try`**: falling off the
end of the body or of the handler that ran; an `Exit`, a `break`, a `continue`
or a `goto` that leaves it; and a raise — after the handler that caught it, or,
where none did, before the raise goes on [STM-025]. A raise inside the cleanup
**replaces** whatever was leaving, which is the one rule a reader has to carry.

**Leaving a `finally` by a jump is refused where it is written.**

```
Uncaught: Can't leave a 'finally' by 'Exit'.
```

A cleanup that is itself abandoned part way through cleans nothing up. Java
permits a `return` there and silently discards the exception in flight; this
refuses it, as C# does, and `break`, `continue` and a `goto` out of its scope
go the same way. A `break` or `continue` belonging to a loop written *inside*
the cleanup is ordinary and stays legal.

**And the compiler pays itself back the day it lands.** The bytecode machine's
`NestedRun` hand-wrote one — catch into a pair of locals, put eleven pieces of
state back, re-raise — and the tree walker's `ExecuteBlock` kept two copies of
one scope restore. Both are a `finally` now. The machine's hand-written version
was also incomplete in a way nobody had noticed: it caught a String alone, so a
raise of anything else skipped the restore after all.

### A `for … in` variable is the pass's own

```algol24
for var N in [1, 2, 3] do
begin
    procedure Shows (); begin Write (Str (N)); end

    Made.Add (Shows);
end
```

Each pass gets its **own** variable, as the locals the body declares already
do, so a subprogram made on one pass keeps that pass's element. The counted
`for` is unchanged and keeps **one** variable for the whole loop, which the
program declares in the header and the header steps.

[DCL-008] said the variable "belongs to the loop, in both forms" — which is
**scope**, where this is **lifetime**, and the rule now says which is which.
Only a subprogram declared in the body can tell the two forms apart, which is
what makes the distinction worth writing down.

This was a divergence rather than a redefinition: the tree walker and the
compiled back end already answered per pass and the machine alone did not, so
no program had one meaning here to change. C# draws the line in the same place,
and for the same reason.

### A raise reaches the handler written around the expression

**[STM-026] is new, and the machine was wrong in the gap where no rule stood.**
The chapter on exceptions said what a handler matches and how handlers are
ordered, and nowhere said where a raise *reaches*. So: a raise leaves the
subprogram it happened in and reaches the nearest enclosing handler however
many calls away, the handler runs, and what was interrupted does not resume.

A member a processor invoked **on the program's behalf** is no exception, and
that is the half that matters. An overloaded operator, a `ToString`, a
`Compare`, an `Elements`, a `Get`/`Put` and a constructor reached through `New`
are each an ordinary call that happens to have been made from inside the
language's own machinery — so the `try` is written around the expression that
provoked the call, never inside the member.

```algol24
try
    Sum := Money (100) + Money (-5);     // the operator raises
except
    on e : String do WriteLn ('caught: ' + e);
end
```

On the machine the handler ran **and then the protected statements resumed**,
with `Sum` holding the answer to an unrelated call further down the program —
both arms of one `try`, and an exit status of 0. Where nothing later in the
program fitted, it instead ran every statement correctly and died at the last
one with `Index -1 out of range`. Which of the two a program got depended on
what it did *after* the handler, and neither was reported. Both other
processors were always right, for a structural reason: they unwind a host stack
through the call, where the machine keeps an explicit frame stack and so had to
be told what a handler below a nested call's floor means.

It was found by writing the probe for `finally`'s own commit, not by a report.

### Upgrading

`finally` is a **keyword** now, so a program using it as a name is refused.
Nothing does: `algol24-library`, `prism`, `shroom-slots`, `art-viewer`, `reel`
and `algol24.com` were each searched and none declares one.

An image written by an earlier release is refused by this one — the bytecode a
number means is not interface between releases. Re-emit with `algvm --emit`.

---

## v0.5.7 — a name is asked at a scope, and a shift is a shift

The language gains **one warning** and nothing else. Eight more reports from
`prism`, building a voxel world — nine defects behind them, one report that
turned out to be the language working as written, and a shift that cost a
multiplication a bit.

**A field may be named after a unit the file imports.**

```algol24
uses grass;

class Patch;
public:
var Grass := nil;              // named after the unit, which is ordinary
begin
    procedure Forget ();
    begin
        Grass.Free ();         // Undefined name 'Free' in unit 'grass'.
    end
end
```

A unit name is a visible **name** and no visible **variable**, so a field of
the receiver outranks it exactly as it outranks a subprogram, a class or an
enumeration's member [CLS-019]. The ranking was already inconsistent, which is
what settles it: a **local** of the name won, a file-scope **var** of the name
won, and the field alone did not — so such a field could be neither read nor
called, by any spelling. An inherited field wins too, and the qualifier is
untouched where the class declares no field of the name.

**A nested subprogram's own parameters and locals are its own.**

```algol24
procedure Outer ();
begin
    procedure Inner (Width : Integer);
    begin
        WriteLn (Width);       // printed the OUTER Width, compiled
    end

    var Width := 'the outer width';

    Inner (4);
end
```

Compiled, a nested subprogram read — and **wrote** — the enclosing frame's
variable wherever the two shared a name, so a parameter answered the wrong
value and an assignment to its own local changed a variable it never
mentioned. Nothing was reported either way. A capture is the furthest binding
such a subprogram has, not the nearest [FUN-009].

**A deduced type crosses a `uses`.**

```algol24
uses math;

var Latitude : Double := Degrees * Pi / 180.0;
```

`math` declares `const Pi := 3.141592653589793;` with no written type, and a
type deduced from an initializer was not carried out of the unit that declared
it — so an expression of Doubles was *an untyped expression* three files away,
and a written type refused it [VAR-003]. Assigning the same expression to an
inferred local was accepted, which is how a program carries this for months
without meeting it. A deduced type is now handed to each importer, filtered by
what the unit keeps `private` and no more transitive than any other name.

**A local declared without a type is a local, not a field of its name.** A
`var Made := Thing ();` inside a method of a class with a `Made : String`
resolved to the local everywhere a program could tell — and `Exit Made` alone
was refused as `Expected Thing, found String.`, that being the one place a type
is compared.

**A bare call reaches a member of the receiver before a built-in**, which is
where a read already reached a field [CLS-019]. So a class may declare a method
named `Length` and call it, that being the only spelling such a method has.
The three processors gave three answers here, and at the built-in's own
argument count the disagreement was silent.

**Shifts are no longer a multiplication a bit.** `V >> 47` built two to the
forty-seventh by multiplying, forty-seven times, each asking first whether its
operand overloads `*`. A program packing fields into one Integer does nothing
else, and `prism`'s octree reads every node that way: their world build goes
from 10.9 s to 7.1, and a shift-bound loop here is seven times quicker. Every
answer is what the arithmetic gave — a left shift still **grows** past the
machine's width, a right shift past it still leaves the leading run, and an
unbounded Integer keeps the old path.

**Three diagnostics stopped being wrong about whose fault it was.** A name
declared in a unit reached only through others was `A call to 'Leaf' is not
supported by the C back end yet.` — a gap in the back end, reported about
something it implements perfectly well; it now answers [MOD-009]'s own
sentence, naming the unit that exports it. A qualifier written in another case
than its unit's declaration was refused the same way, `system.Length ('abc')`
with it, where both other processors answer: a unit name folds like any other
identifier [MOD-018]. And a runtime error in the file a program started from
named an imported unit's file instead, on the machine, because one file per
chunk is true of a subprogram's body and false of the script.

**The new warning is [ERR-010]'s sixth**, and it reports the silent half of
[MOD-017]:

```
[WARN] diary.a24:94: 'Jot' is a member of Diary, so the visible subprogram of that name is called instead.
```

Where a top-level subprogram is visible, a bare call inside a class reaches it
rather than the class's own member of that name — **even at the same argument
count**, with nothing in either declaration to say so. A unit that grows a
`uses` can change which body its own methods reach. `prism` met that twice in
two days and renamed the method both times; it is now said where it is
incurred. On its first run it found a method in this compiler's own sources
that had been dead for releases, shadowed by an identical one an import
exported.

**One report was not a defect.** A method named `Round`, called from inside its
class, reached `algol24-library`'s top-level `Round` instead — which is
[MOD-017] exactly as written, and the warning above is what the language had
to say about it rather than a repair. Its *title* named a real divergence all
the same, which is the one above about built-ins.

Also: appending nothing to an empty `Buffer` no longer adds zero to a null
pointer, which is undefined in C and which a sanitizer build stops on.

An image written by an earlier release is refused by this one, and the image
**format** changed as well — a chunk now records a file per line-table entry,
which is what lets a diagnostic name the right one. Re-emit with
`algvm --emit`.

---

## v0.5.6 — a nested name belongs to its body

Nothing in the language changed. One defect `prism` reported while building its
editor's tests, and it is the other half of the sentence 0.5.5 was about: a
body is a body, and what a body declares is **its own**.

**A method reaches its own method, whatever a nested subprogram elsewhere is
called.**

```algol24
class Box;
…
    procedure Act ();     begin Changed (); end
    procedure Changed (); begin N := N + 1; end
end

test 'A Box Acts';
begin
    procedure Changed (); begin … end
    …
end
```

Compiled, `Act` answered `Undefined variable 'Changed'` — the test block's
nested procedure had taken the name. A nested subprogram is a local of the
body that declares it, so nothing outside that body can name it, which makes
it invisible to every file including its own; the pre-pass that gathers a
unit's declarations was claiming every nested one as though it were top-level.
A visible top-level subprogram beats a member at a bare call [MOD-017], so the
method lost its own call to a function that exists nowhere a caller can reach.

⚠️ **THE TEST BLOCK WAS INCIDENTAL, and an ordinary subprogram does it
identically.** The report named a test block because that is where it was met;
the pre-pass already kept a test's *own* name out, which is what made tests
look like the special case while their bodies were claimed like any other's.

Both other processors ran the program throughout, so this was the C back end
alone, and it failed as a diagnostic rather than a wrong answer.

An image written by 0.5.5 is refused by this release, as its header says it
would be. Re-emit with `algvm --emit`.

---

## v0.5.5 — a body is a body

Nothing in the language changed. Three more defects `prism` reported while
building its editor, and what they have in common is a body: a method, a test
block, a loop body at a program's top level — each is a place declarations
live, and each had something that treated it as less than one.

**A subprogram declared in a scope at the top level can capture that scope.**

```algol24
var Calls := [];

for var Word in ['first', 'second'] do
begin
    var Named := Word;

    procedure Say (); begin WriteLn (Named); end

    Calls.Add (Say);
end
```

Collecting closures in a loop and calling them afterwards is the ordinary
reason to write that, and the tree walker ran it from the start. The machine
answered `Undefined variable 'Named'` and the C back end refused the read by
name — because neither treated a scope opened at the top level as a frame that
might be captured. A top-level `var` is a *global*, so there is nothing to
capture there; only a block, a loop body or an `if` arm has locals at all,
which is why the decision belongs to the scope rather than to the program.

⚠️ **One form worked and the rest did not, and the difference was the parse
rather than the loop.** A counted `for` is a block wrapping a loop, to scope
its variable, so that spelling compiled while a plain `while`, a `for … in`,
an `if` arm and a `try` were refused. Auditing it turned up a third shape
nobody had reported: a **labelled** loop failed the same way *inside an
ordinary procedure*, because a label wraps what it labels and the walk did not
look inside one.

**A nested subprogram in a block can now call a later sibling**, which closes
a gap this file has carried as a known issue for several releases. Everything
declared directly in a body was covered in 0.5.3; a block, a loop body and an
`if` arm are covered now, in all three processors, self-recursion and mutual
recursion alike.

**Two methods may each declare a nested subprogram of one name.**

```algol24
class Left;  … constructor Init (); begin function Heard () … end
class Right; … constructor Init (); begin function Heard () … end
```

A nested subprogram is a local declaration of the body that makes it, and
nothing about a method makes it less of a body — but the C back end qualified
such a name by its enclosing *procedure* and not by its enclosing *method*, so
these emitted two C functions of one name and the file did not build. The same
mistake was fixed for two test blocks in 0.5.2; this is it one body along.

⚠️ **AND IT REACHED ACROSS UNITS, which the qualifier alone did not fix.** Two
units may each declare a class of one name, so the same pair met at the *link*
rather than inside a file. The cause there was linkage: a nested subprogram was
given external linkage in a unit, on a question about top-level names that a
nested one has not got. It cannot be named from outside the body that declares
it, so it is `static` now — which is what the root file's always were, and why
this looked like a nesting problem alone.

**And a subprogram another unit cannot see no longer types a method's call.**
Every processor already *resolved* such a call correctly — a `private`
subprogram, or one in a unit reached only through others, never took the call
at run time. The checker did, so a class whose method answers an Integer was
refused as `Expected Integer, found String.` for the other declaration's
return type. A correct program refused, rather than a wrong answer: removing
the type clash made the same program run and give the method's answer.

An image written by 0.5.4 is refused by this release, as its header says it
would be. Re-emit with `algvm --emit`.

---

## v0.5.4 — a name is visible or it is not

Nothing in the language changed. `prism` reported four more defects while
building its GUI and its save file, and three of them were one mistake wearing
different coats: a question about a NAME answered at the wrong scope, or about
the wrong KIND of declaration.

**A field may be named after anything a declaration elsewhere already uses.**

```algol24
unit shapes;
uses helpers;        // exports a function Words

class Sign;
public:
var Words : String;  // a field of that name, which is this class's own
begin
    constructor Init (S : String); begin Words := S; end
end
```

[CLS-019] has always said a bare name inside a method resolves to a local, a
capture, a visible **variable**, then a **field of the receiver** — and a
subprogram is no variable. The tree walker and the machine both read step 3 as
*any* visible declaration, so the field was never reached: `S.Words` answered
`nil` from outside while the class behaved correctly, because the constructor's
write and the method's read went to the same wrong binding. A class name and an
imported enumeration's member were taken the same way.

⚠️ **The WRITE was the damaging half, and the damage landed in another file.**
Because the write went to the import, constructing one `Sign` left `helpers`
unable to call its own `Words` — reported at a line in `helpers`, a unit
nothing had touched. Where the name was a class, the class itself was
overwritten and nothing could construct one afterwards.

**And a `const` in a unit reached only through others refused an assignment
three files away.** `uses` is not transitive [MOD-009], so such a constant is
exported to nobody — yet a field of its name was `Can't assign to constant`,
in all three processors, because the question was asked from one table for the
whole program. Only the write was affected; every processor read the field
correctly.

**A class in one unit and a procedure of its name in another no longer
collide.** Neither unit can see the other, so each bare call means its own —
but the C back end emitted a construction for a perfectly good call to the
imported procedure, with a class handle mangled for the unit the *procedure*
came from, so the generated C named a symbol nothing declares. The same
question went unasked for a qualified call, for a name read as a value, and for
singletons in all three of those places.

⚠️ **The arity warning was measuring the wrong declaration for it**, on every
processor: a construction's candidates are the class's constructors, so
comparing one against a subprogram of that name warned about a correct program.
A name the program declares as a type is now left alone — giving up a warning
costs nothing, and a false one costs the reader's trust in the rest.

**A field holding a subprogram can be called.**

```algol24
B.OnClick := Hello;
B.Click ();          // the method's body is: if OnClick <> Nil then OnClick ();
```

A handler kept in a field is how a widget is written, and both other processors
ran it, because reading the member and calling what it answers is the only call
path any of them has. Compiled, it was `Undefined variable 'OnClick'` bare and
`Undefined property` through `this.` — and from outside the class as well,
which the report did not cover. A method of the name still wins where a class
declares both, and a field holding something uncallable now names the fault
rather than the name.

Every one of these reached further than its report: three were filed against
one processor and present in another, the field call was three spellings rather
than one plus a fourth with named arguments, and the field-beats-a-name fix
covers enumeration members that nobody had reported at all.

An image written by 0.5.3 is refused by this release, as its header says it
would be. Re-emit with `algvm --emit`.

---

## v0.5.3 — a nested subprogram can call itself

Nothing in the language changed; two more defects `prism` found by porting
itself, in the two back ends.

**A subprogram declared inside another could not call itself.**

```algol24
function Count (N : Integer) : Integer;
begin
    function Down (K : Integer) : Integer;
    begin
        if K = 0 then Exit 0;

        Exit 1 + Down (K - 1);
    end

    Exit Down (N);
end
```

That answered `Undefined variable 'Down'.` on the machine and compiled, where
the tree walker ran it — and a recursive helper kept local to the function that
uses it is an ordinary thing to write. A top-level subprogram recurses because
a global is bound before any body runs; a nested one is a local, and both
emitters bound that local *after* compiling its body, so the name was in no
capture list. [DCL-007] already said what should happen, so the rule needed no
change: a free name in a body is resolved when the body runs.

**The C back end never saw a nested name at all**, not even a sibling's, which
had been a known gap for several releases rather than a reported one. All of it
is closed together: self-recursion, a sibling declared above, a sibling
declared **below**, two levels deep, and genuine mutual recursion all now agree
across the interpreter, the machine and the compiled back end.

⚠️ **A nested subprogram inside a block or an `if` arm is still not hoisted** —
it can call itself and not a later sibling. Only a declaration made directly in
a body is covered.

**And a compiled `test` block left its locals registered as collector roots.**
A passing test returned without taking them off, so the roots pointed into a
frame that no longer existed and a later collection marked whatever had since
occupied those words — following it as a text where it looked like one, which
is a crash inside the collector arbitrarily later and only when the heap's
timing lines up. Four locals left four roots, accumulating across every
passing test. The VM was unaffected; this was the C back end and its runtime.

⚠️ **A test body that leaves roots behind is now NAMED rather than tolerated.**
`The test 'X' left N root(s) registered.` costs one integer compare per test
and is always on, because the failure is otherwise invisible — neither
comparing output nor `ALG_POISON=1` can see it, the latter because poisoning
withholds released heap bodies where this was a dangling pointer into the
stack.

An image written by 0.5.2 is refused by this release, as its header says it
would be. Re-emit with `algvm --emit`.

---

## v0.5.2 — five defects behind three reports

Nothing in the language changed. `prism` — a voxel engine being ported to
Algol-24 over SDL 3 and OpenGL ES — reported three defects while building, and
each of them turned out to be sitting beside another.

**Two units may each declare a `private` subprogram of one name**, because
neither can see the other's, and the C back end emitted the signature table
for the first and referenced it from the second: `use of undeclared identifier
't_f_helper'`, a program that would not build where both other processors ran
it. The set recording which tables a file already holds was never reset
between units, and the declaration is `static`, so sharing one was never
possible.

**An overloaded `external` kept only its last candidate.** The guard meant to
build the overload set once asked a question that could never answer true, so
the set was rebuilt per declaration — and each rebuild discards what came
before. That one is not a foreign-call edge case: an ordinary

```algol24
function Size (S : String) : Integer; begin Exit Length (S); end
function Size (N : Integer) : Integer; external 'abs';
```

made the plain call `Size ('abcd')` fail with `No matching signature for
Size.` and exit 70 compiled, where both other processors print `4`. The
foreign half never had to be called.

**And the machine answered `nil` for the same shape**, because its foreign
check ran on the overload set rather than on the candidate the set picked — so
it entered a body an external has not got. Two processors agreed and the
machine was the odd one out.

**A `for … in` loop variable is boxed** where its frame declares a nested
subprogram, and was not. Every local read in such a frame goes through the
box, so the loop variable held a raw value and the machine failed with
`Undefined property 'Held'` the moment the loop *body* mentioned it. The
loop's own condition, assignment and step read that slot directly, which is
why the loop ran correctly and only a body reference broke.

**A test block encloses what it declares.** Two test blocks each declaring a
nested `Read` emitted two C functions of one name:
`error: redefinition of 'f_read'`. The same shape inside two ordinary
subprograms has been qualified for several releases; a test block was the one
body that did not say it was one.

⚠️ **Three of the five are wrong ANSWERS rather than refusals**, which is the
reason this is a release rather than a note: a program that compiles and then
answers wrongly is worse than one that is refused, and two of these were
invisible to every harness. `conformance/0229` through `0232` are the cases,
and the corpus now holds the feature *products* that hid them — modules with
private names, overload sets with a foreign candidate, a loop variable inside
a closure's frame, and two test blocks at once.

An image written by 0.5.1 is refused by this release, as its header says it
would be. Re-emit with `algvm --emit`.

---

## v0.5.1 — four bytes, where C keeps its floats

IEEE **binary32** is the format at the boundary with C, and nothing else will
do there: a GPU vertex, a GL uniform and an SDL 3 coordinate are four bytes
each. A `Buffer` could hold an Integer, a word and a Double and had no way to
hold one of those, so a program assembling a vertex buffer took a `PutDouble`'s
eight bytes back out as two words, shifted the exponent and fraction apart,
rounded by hand and wrote a word.

```algol24
var Mesh := Buffer ();
Mesh.Resize (Count * 32);

Mesh.PutSingle (At, X);               // four bytes, rounded to nearest even
WriteLn (Mesh.GetSingle (At));        // and exactly back, as a Double

BufferData (GL_ARRAY_BUFFER, Mesh.Length, Mesh.Address, GL_STATIC_DRAW);
```

`prism` — a voxel engine being ported to Algol-24 over SDL 3 and OpenGL ES —
measured the hand-assembled version at **1052 ns a value against 62**, with
`PutDouble` at 63. So a chunk of 20,000 eight-float vertices goes from about
**170 ms to about 10**, which decides whether a world can stream chunks while
the player moves.

**A foreign parameter or result may be declared `Single`, and is then a C
`float`.** Without that, an API taking floats could not be declared at all: a
`Double` puts eight bytes where the callee reads four, and a type name the
marshalling did not know went across as a machine word with nothing said.

```algol24
function Ldexpf (X : Single, E : Integer) : Single; external 'ldexpf';
```

An argument is rounded on the way out by the rule `PutSingle` writes one with,
and a result widened back exactly, every binary32 being a Double.

⚠️ **`Single` is not a type, and is refused anywhere but an external
declaration.** `var S : Single` is
`'Single' may be written only in an external declaration.` A value is never
*a Single* — `TypeOf` answers `Double`, and `is Single` is not a question the
language answers. Allowed on a variable the word would read as a precision and
hold a Double, and [VAR-018] already had the words for why that is worse than
refusing it: choosing how to lose precision is not a decision a declaration
should make silently. So [TYP-014]'s "There is no `Single`" paragraph is
rewritten rather than merely contradicted, and `finished/PROPOSAL-SINGLE.md`
carries the review that declined the type and took the format.

**Overflow refuses where underflow does not.** A finite Double past binary32's
largest finite is `Double 1.0E39 is too large to use here.` — the sentence a
too-large Integer already gets, because refusing a number that will not fit a
machine width is one rule. Underflow to zero is the precision loss the
rounding does anyway; a *finite* value turning into `Infinity` would be a
change of kind. `Infinity` and `NaN` themselves pass through, being exactly
representable.

⚠️ **An image written by 0.5.0 is refused by this release**, as the header in
it says it would be. Re-emit with `algvm --emit`.

Nothing else changed: no new opcodes, no change to any existing diagnostic, and
every recorded case answers as it did.

---

## v0.5.0 — a compiled program as a file

Starting a program on the bytecode machine meant compiling it first, every
time. For `shroom-slots` that is about **3.4 s** on an Apple laptop and about
**13 s** on a Pixel Fold, and none of it is the machine: scanning, parsing,
resolving, checking and emitting all finish before the first instruction runs.
The game then runs at 31 fps, so a player waited about a hundred frames' worth
of compiling before seeing one frame.

```sh
algvm --emit inn.a24 --out=inn.a24b    # once, and keep the file
algvm inn.a24b                         # 14 ms instead of 3.4 s
```

The image for the Dew Drop Inn is 554 KB, writing it costs 32 ms, and the whole
process goes from 3.4 s to **0.02**.

**A file says which kind it is by its first four bytes, not by its name.** So
`.a24b` is a convention, `algvm whatever` works either way, and nothing had to
learn a new command to run an already-compiled program.

**An image is a build artifact and not a second seed.** It carries the release
that wrote it and any other build refuses it:

```
This image was written by algvm 0.5.0 and this is algvm 0.5.1.  Re-emit it.
```

That is not caution. An opcode's **number** has never been part of this
language's interface — the machine renumbers them freely, and the advice for
adding one is to append it and renumber nothing *because* the number promises
nothing. The same bytes therefore mean different instructions in two builds,
and an image is bytecode. Checking the release is what makes that safe to
publish rather than a trap to document.

⚠️ **Nothing checks that an image is newer than the source it came from**,
because the language cannot ask a file its age. A stale image runs stale code
until it is re-emitted, so re-emit it as a build step rather than by hand if
the program is changing.

### Test runs have their own image

`--test` changes what gets compiled rather than what gets run — a unit's bare
statements are left out and its test bodies put in — so one file cannot serve
both modes. `algvm --emit --test lobby.a24 --out=lobby-test.a24b` writes a test
image, and asking for the wrong mode is refused by name rather than run.

Worth the second artifact for a reason the last release recorded: **nothing was
running `algvm --test`** when a crash in the machine's own emitter was found
downstream, and a three-second wait per run is part of why. `lobby.a24`'s suite
now runs from an image, with a report identical to the compiled one.

### A Buffer reaches a file

This is the language's own part of the release, and it closes a gap that had
nothing to do with the machine.

A `Buffer` has been the language's record of bytes for several releases: a
documented byte order, `PutInt`, `GetInt`, `PutWord`, `GetWord`, `PutDouble`,
`GetDouble`, byte subscripting. What it could not do was reach a file. A
`TextFile` reads and writes **lines of text**, and `Buffer.Text` refuses a
buffer holding a zero byte — so bytes could be held by this language and never
stored. An image, a record, a sound, a sprite sheet all needed C, and two
projects had already written that C.

| | |
| --- | --- |
| `B.Load (Name)` | the file's bytes become the Buffer's |
| `B.Save (Name)` | the Buffer's bytes become the file's |
| `B.GetText (At, Length)` | those bytes as a String |

`GetText` is the inverse `Append` never had: a record written into a Buffer
could be read back field by field for every type except text, which is the one
a file format is mostly made of. It answers whatever bytes are there, where
`Text` refuses a zero byte — deliberately, because a String carries its own
length and holds one perfectly well. It was the Buffer in the middle that could
not.

There is no `PutText`, and none is needed. A Buffer grows by `Append`, which
takes a String's bytes already, and a fixed-width field is written by reserving
that many characters and writing through them:

```algol24
var At := Out.Length;

Out.Append ('....');
Out.PutInt (At, N);
```

`Load` and `Save` are **whole-file**, because a Buffer holds all of a file or
none of it — a position, a record size and a partial read are state it has not
got. A program that wants those has `TextFile` for text and the foreign
function interface for anything else.

### The compiler's formula carries the library

`brew install algol24` installed a language with nothing to write programs
against: `uses graph;` resolved nowhere, because the runtime library was
bundled only with `algol24-vm`. Both formulae now carry it, pinned to the same
release, so the compiler and the machine agree about which library is installed
and either one alone is a working setup.

### Upgrading

Nothing to change. Every program that ran before runs unchanged, no rule was
altered, and the three new members are additions — a program that declared its
own `Load` or `Save` on something that is not a `Buffer` is unaffected, since
these are members of a resource and not names in scope.

An image is optional. A program is still run from its source exactly as
before, and the only reason to emit one is that starting it costs more than you
want to pay.

---

## v0.4.2 — what running the unit tests found, which the build and the gate did not

No language change. Three defects, all of them older than the release that
exposed them, all three reported by `shroom-slots` after it did the one thing
it had not been doing when a release landed: running `algc --test` over every
unit rather than only building and running the gate.

That is the shape worth saying once. The gates here are green, the corpus
agrees across three processors, a real session on each of three platforms found
the last release's list — and none of it ran a **test block through the
bytecode machine**. `./test.sh vm/Vm.a24` runs the machine's own tests under
the interpreter; `vm/conform.sh` runs a corpus that contains no test block at
all. So `algvm --test` was exercised by nothing, and a crash in the machine's
own emitter sat there for at least three releases.

### A collection literal's half-built collection was invisible to the collector

This is the one to upgrade for, and it is not about the machine. **Every
compiled Algol-24 program could reach it.**

```algol24
Keep.Add (['head', N, Spin ()]);     // where Spin contains a loop
```

A collection literal is emitted as a chain of calls, one per element, and each
partial result lives in a C temporary that the shadow stack cannot see. All but
the **last** element is evaluated into a held temporary first; the last one is
evaluated inline, which is to say *while the collection already exists*. A call
there reaches a safe point with the collection half filled and rooted nowhere,
the sweep takes it, and the append that follows writes into a released object.

The symptom is a segfault with nothing printed, or — worse, and just as
available — the released block handed to another owner and a program quietly
reading somebody else's values. Both halves of a literal are affected, a List
and a Map alike.

One hold at the base of the chain fixes it, because `alg_list_keep` and
`alg_map_keep` answer the collection they were given rather than a new one, so
every link in the chain is the same object and one entry covers all of it.
Measured at nothing: `algc --compile compiler/Main.a24` reads 3.54–3.58 s
against 3.55–3.74 before, interleaved.

⚠️ **The reported symptom named the wrong component, and the measurement that
ruled out the right one is worth recording.** It arrived as *"`algvm --test`
crashes in its own compile pass"*, with a backtrace through `VmEmitter`'s
`Survey` — and the collector had been ruled out because `--collect 0` crashed
identically. `--collect` is the **guest machine's** interval. `algvm` is itself
a compiled Algol-24 program, so its own safe points answer to
`ALG_COLLECT_EVERY`; set that to 0 and it runs clean, and `ALG_POISON=1` names
the fault outright on the first run. `VmEmitter.Survey` was merely the first
code in the repository to write that literal shape with the call last.

### A test run drops no location any more

`algc --test` reported an uncaught runtime error's message and nothing else,
where a plain `algc` run and `algvm --test` both name the file and the line. A
raise from the top-level declarations escaped into `algc`'s own uncaught path,
and compiled Algol-24 carries no location by decision [ERR-003] — so the one
mode where the location is the whole of what a reader gets was the one mode
without it.

That matters more than its size suggests, because of the next item: the
statement that fails under `--test` is a **declaration** the program would
never have reached in that state, so there is nothing in the program's own
behaviour to read the cause off. Three thousand lines, a raise with no line,
and the processor that would have named it crashing on the same file is what it
cost to find.

### What `--test` evaluates, said where the rule is

A test run executes the test blocks **instead of** the program, so the
top-level declarations are evaluated and the statements between them are not
[TST-003]. That is specified and all three processors agree — and it is a trap,
because a declaration whose initializer depends on a statement above it then
gets a value no execution of the program can produce. A list filled by four
`Add` statements was empty, and the declaration below it took `mod 0`.

Neither half of the rule can be dropped, which is why this is a note rather
than a change. A test body reaches the declarations around it, so skipping
those leaves it nothing to test; running the statements runs the program, which
is what a test run exists not to do. [TST-003] now says the consequence and the
answer: make each declaration whole on its own — one literal rather than a
declaration and the statements that finish it.

### Upgrading

Nothing to change in a program. If you are on 0.4.1 or earlier and you build
collection literals whose elements call anything, this is the release you want:
the defect is a wrong answer or a crash, not a slowdown, and no diagnostic
precedes it.

Both formulae move together as usual, and the bundle carries
`algol24-library` 0.3.1 unchanged.

---

## v0.4.1 — the three platforms agree, and one of them could not finish a build

No language change, and nothing new to call. This is what a real session on
Windows and a real session on Linux found, which is a different list from
anything the harnesses here could produce: every gate was green on macOS the
whole time.

The shape of it is worth saying once. Three processors had agreed for four
releases about everything the corpus asks — and the corpus asks on **one
platform at a time**. Put the same programs on a second C compiler and the
compiled back end answered differently; put them on a second operating system
and the runtime read text it had written and nobody else's.

### Operands evaluate left to right in compiled C

The C back end emitted an operation's operands as a function's arguments —
`alg_add(L, R)`, `alg_invoke(recv, ..., (Value[]){a, b})` — and **C leaves the
order of those unspecified**. clang went left to right, gcc went right to
left, so this read the two lines in opposite orders on the two:

```algol24
var Both := G.ReadLn () + ', ' + G.ReadLn ();
```

The interpreter and the machine both go left to right, so the language does,
and the compiled back end now does too — `conformance/0076`, `0175` and `0222`
are the cases that said so. Where order can matter at all (two non-constant
operands and at least one that can call, assign or raise) every operand but
the last is evaluated into a temporary through a comma expression, which C
*does* sequence. Applied to binary operators, every call path, subscript get
and set, member set and both collection-literal forms, a compound literal's
initializers being as unordered as a call's arguments.

⚠️ **The emitter had been depending on the C compiler that built it.** The old
seed numbered its own temporaries in whatever order gcc evaluated an
expression, which is why reseeding took three generations to settle; from this
seed it takes two. Measured on Windows at `Fib (32)` compiled, ten interleaved
runs each: 341 ms with the change against 347 without, a difference narrower
than either spread.

### Every path and argument goes wide on Windows

The runtime's narrow calls decode by the **ANSI code page** where the
language's text is UTF-8 [SRC-002]. So `TextFile ('café.txt')` opened a file
nobody had named, `GetDir` answered a non-ASCII directory mangled, `Entries`
listed names in a code page the program could not read — and before any of
that, `main`'s own `argv` was already decoded, so `algc café.a24` asked for a
file that did not exist and `ParamStr` answered text never passed.

One set of wrappers widens once and calls the W form: `TextFile`'s open,
`Erase`, `Rename`, `MkDir`, `RmDir`, `ChDir`, `GetDir`, `Entries`,
`FileExists`, the program's own path — which is how an installed unit is found
[MOD-002] — and `dlopen`. `argv` is rebuilt from the wide command line,
reached through `LoadLibrary` rather than linked, because naming `shell32`
would add a library to every documented link line.

⚠️ **A ROUND TRIP INSIDE THE RUNTIME COULD NOT HAVE CAUGHT THIS.** Mangling
every name the same way, it finds and lists its own files perfectly. What
showed it was a name written by something else — `git`.

### A raise crashed one time in five

mingw-w64 spells `setjmp(b)` as `_setjmp(b, __builtin_frame_address(0))`, and
a non-null frame makes `longjmp` unwind through `RtlUnwind` instead of
restoring registers. That walk faulted on 10 of 50 runs of
`conformance/0155` at `-O2` — never at `-O0`, never under a debugger, which
turns ASLR off, and only on cases that raise. The non-unwinding form is what
the header itself picks under its own non-SEH switch, and it is what
`_setjmp`/`_longjmp` already mean on the BSDs and glibc. Nothing here relies
on the unwind: no C++ frames and no `__try`.

### Three smaller things, each where it lives

| | |
| --- | --- |
| **stdout was in text mode** on Windows, so every `#10` left as CRLF — against [RT-015] and [RT-030], which name the character and never the host's separator. Both output streams are binary now; **stdin stays text**, where the translation is what hands `ReadLn` a bare newline. |
| **`GetDir` answers `/` on every host**, so `C:/work/here` rather than `C:\work\here`: a program joins with `GetDir () + '/' + Name`, and two separators in one path compare unequal to a path the program built itself. [RT-026] says so now. |
| **`Foreign` takes the Lists a program built.** The built-in handed the runtime two *guest* Lists where it reads a host sequence, so the count came from whatever field sat at that offset. On macOS that happened to exceed eight and the call was refused; on Windows it moved with ASLR, so one program answered two ways run to run. DEF-37, promoted to `conformance/0225`. |

### The export probe hung the Linux build

`./vm/build.sh` did not finish on Linux at all, and that is why the twelve
gates had never run there. The probe that finds the flag making a binary's own
symbols reachable tried Apple's `-export_dynamic` second; **GNU ld reads that
as `-e xport_dynamic`**, the entry symbol. It warns, links anyway, and the
executable begins in the middle of nothing and spins. The working spelling sat
one place later and was never reached.

A crash the probe already caught, by calling through the pointer rather than
checking for NULL; a silence it already caught, by comparing printed output. A
**hang** was the third way, and output cannot catch it. The ELF spelling goes
first now, and a link that names an entry symbol is refused however it is
spelled.

### Two things only Linux could show

Both are about reaching a *foreign* library, which is why four releases missed
them: every conformance run is a build without libffi [INI-008], so the corpus
opens no library at all and `./installed.sh` is the only gate that can ask.

**A shim is found in the working directory** [FUN-017]. A unit is found there
[MOD-002] and its shim was not, so a program run from the directory holding
both resolved the `uses` and failed its first foreign call — one place short of
the half-measure that rule exists to end, and the shape a library is *developed*
in. macOS and Windows hid it by searching the current directory in their own
loaders; Linux does not, and the library's whole suite failed at its first unit.

⚠️ **It is last of the places searched rather than second**, where [MOD-002]
puts it for a unit. Second would change which file an existing program opens;
last can only turn a failure into a success — the two platforms that already
searched it find the same file one step earlier, and the one that did not now
finds it at all. The rule records the asymmetry that leaves.

**A bare-named `external` reaches libm.** `external 'atan'` with no `in` clause
resolves from the running program, which on macOS means libSystem and has
always carried math. On Linux libm is a library of its own, and nothing in the
runtime called it — so `--as-needed`, the default on Ubuntu, dropped an
unreferenced `-lm` and left the symbol in no loaded object at all. The runtime
holds a reference under `ALG_FFI` now, which is C rather than a GNU-only linker
flag.

⚠️ **A `-DALG_FFI` LINK MUST PASS `-lm`**, and fails naming `atan` if it does
not — which is better than linking and answering `No foreign symbol` at the
call. The default build is untouched, so `cc -std=c11 -O2 -o DIR/prog DIR/*.c`
still needs nothing but a C compiler.

**And a shim linked *into* a program needs the program to export its own
symbols.** No library name means the running program [FUN-014], and an
executable's symbols do not enter the table a by-name lookup searches unless it
was linked to export them — `-rdynamic` on ELF, `--export-all-symbols` on PE,
nothing on Mach-O. A self-contained application otherwise builds and answers
`No foreign symbol` at its first call, on Linux alone.

[FUN-014] says so now, and names the limit plainly: it is the one rule in the
specification that can be satisfied or not by how a *correct* program is
**built**. There is no runtime answer — `dlopen(NULL, RTLD_GLOBAL)` succeeds
and `dlsym` on that handle still does not find the symbol, so only the link can
put it there. `./installed.sh` holds both halves of that requirement now, in
one check that links a shim in and calls a bare `external 'atan'` beside it.

### End-of-line conversion was passing by accident

`collector/**` is held byte-exact in `.gitattributes`, as `conformance/`,
`refusals/` and `defects/` already were. Git for Windows checks out with
autocrlf, so those recorded outputs had CRLF — and matched, because text-mode
stdout was adding the same character. Fixing the streams made seven of eight
cases "fail" on bytes nobody could see. Two wrongs agreeing, found from the
other side.

### Every opcode's entry carries a worked example

`vm/REFERENCE.md` is the opcode reference, written toward an assembly-like front
end that would make the mnemonics user-facing syntax. Each of its entries now
carries one example: a whole program, and the window of `algvm --list` where
that instruction appears, as the disassembler prints it.

They are not transcribed. `./vm/reference.sh` writes each program out, lists it,
and requires the window back contiguously and in order — so eighty hand-copied
disassemblies cannot quietly drift the first time the emitter changes.
`./vm/reference.sh --examples` rewrites every window from live output, which is
what makes the check affordable: an emitter change moves most of the offsets at
once, and a check whose repair is seventy-six hand edits is a check that gets
deleted. Of the eighty, **76 run** and are compared against the machine; four
say they are not, because the only program that reaches them declares three
hundred globals.

### Upgrading

Nothing to change, and one thing to know: **a compiled program's operands now
evaluate in the order they are written.** If a program has two side effects in
one expression and was built with a right-to-left C compiler, it changes
answer — to the one the interpreter and the machine always gave.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares. Anything assembling a build from both a compiler's output and
a checkout of the compiler must take the pair from one release;
`ALG_RUNTIME_VERSION` is what makes a mismatch one line of diagnostic.

⚠️ **A build that calls into C now links `-lm`.** Anything with its own link
line for a `-DALG_FFI` build — a packaging script, a self-contained example —
adds `-lm` beside `-lffi`, or the link fails naming `atan`. The five in this
repository pass it already.

**The bundle moves too.** `algol24-vm` carries `algol24-library` 0.3.1 — 0.3.0
being that library's own Windows release, and 0.3.1 the `-lm` and `-rdynamic`
its link lines need for the two build requirements named above. Its number is
its own and does not track this one.

---

## v0.4.0 — a program can list a directory, and a library's shims are found where its units are

Two features, both asked for by a project using the language, and both of them
the second half of something that shipped incomplete.

```algol24
for var Name in Entries ('art') do          // names, in the filesystem's order
    if Pos (Name, '.png') >= 0 then WriteLn (Name);
```

```algol24
function Draw (X, Y : Integer);
    external 'graph_draw' in 'libgraphffi.so';   // searched, not just dlopen'd
```

### `Entries` — the fifth directory built-in

The language could make a directory, remove one and change into one, and could
not read one [RT-026]. `Entries (Path)` answers a List of the names in it.

| | |
| --- | --- |
| each element | a **name**, never a path — `alpha.txt`, not `art/alpha.txt` |
| `.` and `..` | not answered |
| the order | the **filesystem's**, which is neither sorted nor stable between runs |
| failure | `Entries failed: cannot open '<path>'.`, in the voice the other four use |

A missing path, a path naming a file and a directory that cannot be read are
one answer, because to a program they are one fact: there are no names here to
read.

**Why it is a built-in and not a library unit.** Every other name in [RT-001] is
used by the compiler or the machine itself, which is the bar, and the module
loader is what wants this one: folding a `uses` lookup means enumerating the
stems in a directory, and `compiler/Parser.a24` is in the seed, so it may import
the compiler's own units and nothing else. A library unit is out of its reach by
construction.

⚠️ **It is the first built-in admitted on a caller that is not written yet**,
and that is worth saying plainly: nothing in `compiler/*.a24` or `vm/*.a24`
calls `Entries` today. The bar it clears is "a library version of this would be
unreachable from the seed" rather than "the compiler calls it".
`finished/PROPOSAL-DIRECTORY-LISTING.md` is the record, and
`finished/PROPOSAL-CONCURRENCY.md` states the bar as a rule and now carries
the exception.

⚠️ **THE LIBRARY HAS HAD AN `Entries` SINCE 0.1.6 AND KEEPS IT.** `file`'s
`Entries (Path) : List` is built over its own `Directory` class, and the
built-in's surface was matched to it deliberately — names only, no `.` or `..`,
the filesystem's order — so that the two cannot disagree about an answer. A
declaration forms one overload set with a built-in of the same name at the
counts it declares [FUN-005], so a program that `uses file` still reaches the
library's. Whether those three `external`s come out is the library's own call,
on its own release.

⚠️ **The folded `uses` lookup is now POSSIBLE and is still not done**, which
makes it a decision rather than a limit. Changing which file a program finds
changes what existing programs mean, and nobody has reported a `uses` that
resolves on one platform and fails on another — which is the measurement the
policy asks for. [MOD-018] says so in its own text.

### A bare library name is searched where its unit is

v0.2.1 gave a `uses` three places to look, so `uses graph;` reached a library a
package manager had installed. That was **half an answer for four releases**: a
unit that calls into C is most of what a library is, and a bare name in an
`external … in` clause went straight to the operating system — so the unit
resolved, and the first foreign call failed.

[FUN-017] searches a bare name the same way, and for the same reason: a
library's units and the shared objects they call into are one install.

| | |
| --- | --- |
| 1 | beside the running binary |
| 2 | `lib` beside it |
| 3 | `bin/../share/algol24/lib` |
| 4 | wherever the operating system itself looks |

The system is asked **last**, so a vendored copy wins and a system library is
still reachable. A name holding a separator is **that exact file and nothing is
searched**, so `in '/opt/homebrew/lib/libSDL2.dylib'` means what it always
meant — and its failure names no place, because none was tried.

**Where it fails, it says where it looked.** The commonest cause is a library
installed somewhere the processor does not look, and a message naming only the
library cannot tell that from one never installed at all.

⚠️ **The packaging workaround is gone, and that is the measure of it.** The
formula for `algol24-vm` wrapped the binary in a script that set
`DYLD_LIBRARY_PATH` or `LD_LIBRARY_PATH`, because the library's shims install
into `libexec/lib` and a bare name could not find them. That is the directory
the search looks in second. The wrapper sets no loader path at all now.

⚠️ **THERE IS NO `ALGOL24_PATH`, and the reason is the language rather than
taste.** The proposal offered one and it is refused: there is no `GetEnv`
built-in, so a variable the runtime honored for shared objects would be
unreachable from the module loader — one spelling meaning two different things
for the two kinds of file, which is worse than no spelling at all. Honoring it
for both means a new always-available built-in for a case `cd` answers.

### The gate for it is `./installed.sh`, because no corpus case can hold it

Every conformance run is a build without libffi [INI-008], where no library is
opened at all — so the corpus cannot reach this, and the harness that builds a
prefix is the only thing that can ask. It now installs a unit whose work is
done in C, with its shim beside it, and runs a program from a directory holding
neither. Both of its new checks were seen red before being trusted: with the
search removed, `uses Probe;` resolves and the first foreign call fails, which
is exactly the half-measure this release closes.

It builds its own foreign-call compiler rather than using the checked-in one,
and skips with a note where libffi or a shared library cannot be built — the
bootstrap needs a C compiler and nothing else, and a gate demanding libffi
would make that untrue.

### Upgrading

Nothing to change. Two things are worth knowing:

- **A bare library name now resolves nearer than it used to.** If a shared
  object of the same name sits both beside your binary and in a system
  directory, the nearer one answers where the system's used to. Write the path
  in the `in` clause to pin a particular file; a name with a separator in it is
  not searched.
- **A program declaring its own `Entries`** forms an overload set with the
  built-in [FUN-005] rather than being refused, and answers at the counts it
  declares.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares — `Entries` is new in both. Anything assembling a build from
both a compiler's output and a checkout must take the pair from one release.

**The bundle moves too.** `algol24-vm` carries `algol24-library` 0.2.0, which
adds `reflect` — the library's half of the reflection built-ins v0.3.1 shipped,
as two extension functions that describe a value and compare two by content.
The library's number is its own and does not track this one.

---

## v0.3.2 — three defects the library found by using the language

All three were reported by `algol24-library` against 0.3.1, and all three are
cases where a processor disagreed with the other two or with the
specification. Nothing in the language changed.

### `New` did not check its argument count

[RT-034] says `New` and `SetMember` "answer exactly what the written form
answers", and the **tree walker** did not: it checked a constructor's argument
*types* and not its count.

| `New (Needs, …)` where `constructor Init (Arg : Integer)` | before | now |
| --- | --- | --- |
| `[]` — too few | `Index 0 out of range 0..-1.` | `Expected 1 arguments but got 0.` |
| `[1, 2]` — too many | **answered an instance** | `Expected 1 arguments but got 2.` |

⚠️ **The second was the worse one.** Too many arguments was not refused at
all: the extra was discarded and a plausible instance came back, which is the
shape of fault that reports success. A deserializer calling `New (T, [])` to
make a blank instance is exactly the shape that meets the first.

**The check now lives where construction happens** rather than at the call
site, which is why `New` had missed it — a written construction goes through
the call path and `New` does not. Fixing it there uncovered a second
disagreement about an **overloaded** constructor: `Pair (1, 2, 3)` where two
constructors each take one argument reported `Expected 1 arguments but got 3.`
in two processors, naming one candidate's arity as though it were the only one,
where the count is in fact ambiguous and the class is what to name [EXP-014].
All three now answer alike for every constructor shape and both spellings.

### A variadic built-in refused its qualified spelling when compiled

[RT-001] says `Write` and `WriteLn` "take any number of values" and [MOD-011]
says the qualified spelling always reaches the built-in — "which is what makes
taking a name over safe: nothing is put out of reach." The C back end put
exactly that out of reach past one argument:

```
System.WriteLn ('a', 'b')     ->  A call to 'System.WriteLn' is not supported
                                  by the C back end yet.
```

**It landed on one kind of program in particular.** A unit that declares its
own `Write` and `WriteLn` makes the qualified spelling the only console route a
program using it has — so such a program could report a single value and no
more, and could not be compiled at all.

Measuring the whole surface rather than the reported cell found the same
omission in a second place: `Write ()` and `ErrorLn ()` with **no** arguments
were refused in either spelling, the table carrying a no-argument form for
`WriteLn` alone. All three built-ins now take every count through both
spellings, which is 24 cells all answering alike.

### A warning went to standard output, where it mixed with the program's output

A `[WARN]` is **non-blocking**: the program compiles and runs. Writing the
warning to standard output therefore interleaved a diagnostic with what the
program produced, which broke anything comparing that output byte for byte —
and after extension functions, a name that some class gains a member of in a
later version could start narrating into the output of a program that had done
nothing wrong.

**Warnings go to the error stream now** [ERR-010], with standard output
flushed first so a warning never appears ahead of output already written.

⚠️ **An `[ERROR]` excerpt still goes to standard output, and that is the
distinction.** A parse or type error means **no statement runs** [ERR-002], so
there is no program output for it to mix with. A warning is the opposite case
by construction, and the stream is what tells them apart.

### And a fourth, found by fixing the first three

Adding the missing constructor cases to the corpus turned up one the library
had not reached: a **subclass declaring its own constructor also offered its
parent's implicit one** on the bytecode machine.

```algol24
class Base;  var Tag : String;  begin end           // declares no constructor

class Thing (Base);
var Worth : Integer;
begin
    constructor Init (W : Integer); begin Worth := W; end
end

Thing ()        // refused by two processors; the machine CONSTRUCTED one
```

"A class with no constructor takes no arguments" is a property of a class
*without* one, not a signature a subclass inherits [CLS-004]. The machine gave
`Base` a synthesized no-argument constructor — which is right — and then let
selection walk the chain and find it from `Thing`, answering an instance with
its field unset where the other two refuse. Construction selects among a
class's **own** constructors now; the emitter already makes that set complete,
giving a subclass that declares none a forwarder per inherited signature.

### Upgrading

Nothing to change in a program. Two things to check if you read our
diagnostics with a script:

- **A warning now arrives on the error stream.** Anything grepping stdout for
  `[WARN]` must capture stderr instead — this repository's own `spec/spec.sh`
  needed exactly that change, and now also checks that no warning reaches
  stdout.
- **A wrong constructor count reports differently in two cases** that were
  wrong before: `New` with the wrong count now reports it at all, and an
  overloaded constructor with an ambiguous count names the class rather than
  one candidate's arity.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares. Anything assembling a build from both a compiler's output and
a checkout must take the pair from the same release.

---

## v0.3.1 — a program can read its own shapes

**Reflection.** A program can ask what a class declares, construct one by a
type it was handed, read and write a field by a computed name, call a method by
one, and ask whether a value satisfies a type — all without a single new piece
of syntax. Every one of them is a built-in or a member of a value the language
already had.

```algol24
var Shape := Fields (Thing);            // name -> declared type
for var F in Shape do
    WriteLn (F, ' = ', Str (Member (T, F)));

var Made := New (TypeOf (T), [7]);      // construct by a type held as a value
SetMember (Made, 'Worth', 11);          // write a field by name
WriteLn (Str (Invoke (Made, 'Scaled', [3])));
WriteLn (Str (TypeOf (5).Accepts (5))); // the dynamic form of `is`
```

### What is new

| | |
| --- | --- |
| `Fields (X)` | a Map from each field's name to its declared type, parent-first [RT-031] |
| `TypeOf (X)` | X's type **as a value**; a class answers itself [RT-032] |
| `T.Name` `T.Parent` `T.Fields` `T.Methods` `T.Properties` | what a class says about itself [RT-032] |
| `Member (X, Name)` `Invoke (X, Name, Args)` | a member read, a method called, by a computed name [RT-033] |
| `New (T, Args)` `SetMember (X, Name, Value)` | construction, and a field written, by a computed name [RT-034] |
| `T.Accepts (X)` | whether a value satisfies a type held as a value [RT-035] |

A type value is **interned**, so `TypeOf (1)` and `TypeOf (2)` are the same
value and compare by identity as a class does. A type is not constructible:
`TypeOf (42) ()` says so rather than answering an `Integer instance`.

### What it is not

**No metaclasses, no attribute hooks, nothing creates or alters a class at run
time.** The data is distilled when the program is built, not held as a live
syntax tree — an AST kept alive for the life of a program is thousands of nodes
retained for a few dozen bytes of metadata. There are no frames, no stacks and
no source: this is not Python's `inspect`.

⚠️ **A computed name REACHES A PRIVATE MEMBER, and that is a trapdoor rather
than an oversight.** `private` is settled before the program runs and nothing
records it at run time [DCL-011], so reflection can do what written code may
not. It is stated in the specification so that it is met on purpose; the guard
that remains is `uses`, since the reading sugar a program actually writes is an
extension [MOD-015].

### A diagnostic that named nothing now names what failed

`No matching signature for function.` named no subprogram, no class and no
member — of no use at all to the generic code this release exists to enable. It
is now `No matching signature for <what was called>.`: a subprogram or a class
by its own name, a method as `Class.Member`.

**And where the name is unambiguous the counts are reported instead.** One
candidate of fixed arity called with the wrong number of arguments has the
count as its whole fault, so `Expected N arguments but got M.` says more. That
removes an asymmetry the language had carried from the beginning: a **method**
answered a selection failure for a wrong count where a **subprogram** and a
**constructor** reported the counts, so one fault read two ways depending on
what you had called.

```
Box (1).Only (1, 2)     No matching signature for function.   ->  Expected 1 arguments but got 2.
Two (1, 2)              No matching signature for function.   ->  No matching signature for Two.
Box (1, 2)              Expected 1 arguments but got 2.       ->  unchanged
```

**This is the one thing in the release that changes what an existing program
prints**, and only in its diagnostics. A program that compares the text of a
caught selection failure will see the new sentence; nothing else moves. A
search across the five projects using this language found no test or source
that compares it.

### Also fixed

Three divergences between the three processors, none of them reachable by any
case in the corpus — which is why they had survived:

- **A raise inside a nested run left the bytecode machine's saved state
  unrestored.** Reachable through `Invoke` from the day it was written: the
  program gave every right answer and then died at its *last statement* with
  `Index -1 out of range`, naming neither the raise nor the nested run.
- **`Only an instance has fields.`** was the machine's wording where the other
  two processors say `Only instances have fields.` — latent for the machine's
  whole life, because nothing in the corpus wrote to a non-instance.
- **A by-name invoke with a wrong argument type** said `Undefined property` in
  the tree walker for a method that was plainly declared, where the other two
  reported a selection failure.

And a gate for the class of bug that produced two of them: `spec/spec.sh` now
holds the machine's built-in arity table, and its variadic exemption, against
the names the interpreter actually registers. A built-in added without an arity
there answered a quietly different sentence on one processor and nothing refused
it.

### Upgrading

Nothing to change unless you compare the text of a caught selection failure.
The new built-in names — `Fields`, `TypeOf`, `Member`, `Invoke`, `New`,
`SetMember` — are now built in, and a declaration of one of those names forms
an overload set with it [FUN-005] rather than being refused, so an existing
program that declares a `New` of its own keeps working at the counts it
declares.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares. Anything assembling a build from both a compiler's output and
a checkout must take the pair from the same release.

---

## v0.3.0 — a Char equals a one-character String

**The first release that changes what an existing program means.** Everything
before this either added a capability or fixed something that was wrong; this
one makes a comparison that was false become true. The minor version moves for
that reason and no other.

```algol24
WriteLn ('a' = Copy ('abc', 0, 1));     // false before, TRUE now
```

### What changed, exactly

A `Char` and a `String` holding the same text are now **equal** [VAL-010], and
membership follows [VAL-013] — a Map keyed `Str('a')` is reached by `'a'` and
the other way about. Equality here fails only when the text differs: `'ab'` and
`'a'` are different characters, not different types.

**Nothing else moved.** The types are still distinct, a one-character literal
is still a Char, `'a' is String` is still false, a Char still widens to a
String and never the reverse, and `as String` still refuses a Char. Nothing
converts: neither operand becomes the other's type.

### Why

⚠️ **The language already contradicted itself.** With `C` the Char `'a'` and
`S` the String `Str('a')`, every processor answered `C <= S` **true**,
`S <= C` **true**, `C < S` false, `S < C` false — and `C = S` **false**.
Everywhere else in the language `a <= b` and `b <= a` imply `a = b`. Ordering
had been settled as text while equality refused it, and together they described
an ordering no value can satisfy. One of the two had to give.

⚠️ **And it was producing defects in real programs** — two of them, in two
different projects, both silent, both fixed by this with **no edit to either
program**:

- An image viewer filtered by a mode that could never filter: a cast made one
  side a String while the literal stayed a Char, so the test was always true
  and every entry passed.
- A game never read back its saved window position: the keys came from parsed
  JSON and so were Strings, while `'x'` and `'y'` are one character each and so
  were Chars. ⚠️ **`'zoom'` is why nobody noticed** — the same function reads
  three keys and the four-character one worked, so the window remembered its
  zoom and forgot where it was. A rule that breaks the short keys and not the
  long ones in one function is not a rule a programmer can hold in their head.

The clearest sign was how the old rule was reached: writing a **type
annotation**. `var F : String := 'x';` then `F = 'x'` answered false, where
without the annotation both sides are Chars and it answered true. Adding a
declared type silently changed a comparison's answer.

### Does this break your program?

Almost certainly not, and that was established three ways rather than assumed:

| | |
| --- | --- |
| a search across four codebases | nothing |
| a **type-checker sweep** over 389 files in six codebases | three sites — one was a defect, two were this project's own probes |
| the one shape that would actually break | present in none of the seven codebases |

The shape to check, if you want to check: a collection deliberately holding
**both** a Char and a one-character String as distinct keys. Those are now one
key. Everything else — including the 77 places across these codebases that
wrapped a literal in `Str(…)` to make a comparison work — keeps answering what
it answered, because `Str('x') = 'x'` compares a String to a String either way.

### Upgrading

Nothing to change. Those `Str(…)` wrappers are no longer needed and can go
whenever it suits; they are not wrong, only redundant.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares. Anything assembling a build from both a compiler's output and
a checkout must take the pair from the same release.

---

## v0.2.7 — a line of text could come back two characters short

A correctness release, and the only thing in it is a defect v0.2.6 introduced.
**Upgrade if you are on v0.2.6.**

### What was wrong

v0.2.6 made text collectable, which means a block of memory holding one string
can later hold another. One thing in the runtime had quietly depended on that
never happening: a small cache remembering how many **characters** a string has,
keyed on **where its bytes are**. While text came from an allocator that never
freed, that key was safe — a given address held one string for the life of the
process. With a heap that recycles, a different string of the same **byte**
length can arrive at the same address and be answered with the old one's
character count.

**What a program saw** was a string silently a few characters short — a wrong
answer rather than an error, and deterministic rather than random.

⚠️ **IT TAKES A MULTI-BYTE CHARACTER TO SHOW AT ALL.** In text that is entirely
ASCII the character count *is* the byte count, so a stale answer is the same
answer and nothing goes wrong. It needs a string whose two counts differ — one
containing an emoji, an accent, a CJK character or a typographic dash — to have
occupied the block first. That is why it survived a release: every gate here
passed, and the program that found it renders half a megabyte of mixed text.

**Where it bit:** `algol24.com` D-3. Building the site under the tree-walking
interpreter produced one line out of 27,875 that differed from what the other
two processors produced:

```diff
- <p>Sets the color a viewport's pen draws in.</p>
+ <p>Sets the color a viewport's pen draws i</p>
```

41 bytes of plain ASCII, landing on the block of a 41-byte line that contained
one em dash — 39 characters — and answered 39.

### Who was affected

| | |
| --- | --- |
| text that is entirely ASCII | **not affected**, in any processor |
| a program that never calls `Collect` and runs briefly | **not affected** — nothing is recycled |
| mixed-script text, with collection on | **affected**, rarely and silently |

All three processors share the runtime, so all three could produce it; it was
found in the interpreter because that is what the site compared.

### Two new ways to see memory go wrong

- **`ALG_TEXT_CHECK=1`** recomputes every cached text length where the cache
  answers it, and fails naming both answers. This is what found the defect
  after reading the code three times did not, and it is to a stale length what
  `ALG_POISON=1` is to a released object.
- **`collector.sh` runs every case a third way** under it.

### Upgrading

Nothing to change: a program that ran under v0.2.6 runs here and computes the
same answers, with one fewer way to be wrong.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares. Anything assembling a build from both a compiler's output and
a checkout must take the pair from the same release.

---

## v0.2.6 — text is collectable, so a long-running program stops growing

A memory release. **The language gained nothing and lost nothing**: every rule,
every diagnostic and every answer is what v0.2.5 gave, which the whole corpus
under three processors is what says. What changed is that a program can now run
for a long time without its memory climbing.

The driving measurement is a game that would not stay up. `shroom-slots` ran
the Dew Drop Inn until the operating system killed it — 10.1 GB on a 15.6 GB
device, with no error and nothing in the crash buffer, because nothing had gone
wrong in the program. Its arena grew about **229 KB a frame**. It is **flat**
now, at 29 MB over a thousand frames.

### Why a String used to be permanent

Text came from the arena, which never frees. A `Value` carried a raw pointer
into it with no owning object, so the collector had nothing to sweep — every
`Str`, every `+`, every `Copy` and every case fold was held for the life of the
process. A program that built one string a frame grew without bound, and no
amount of calling `Collect` changed it.

Text now lives in a heap the collector marks and sweeps, like every other kind
of value. **A program that discards text gets the memory back.**

| | before | after |
| --- | --- | --- |
| two million discarded strings | 138.7 MB | **8.2 MB** |
| the Dew Drop Inn's arena, over a thousand frames | +229 KB a frame | **flat** |
| `algc --compile compiler/Main.a24` | 53.0 MB | **46.9 MB** |
| `algc --test compiler/Main.a24` | 298.5 MB | **258.3 MB** |

### Compiled programs collect on their own

Before this, compiled Algol-24 collected only where a program called `Collect`
itself. It now collects at the top of every loop body, which is the one shape
that allocates without bound — the tree walker has done the equivalent since
v0.2.4 and the machine since v0.2.0, so all three processors now manage their
memory whether a program asks or not.

`ALG_COLLECT_EVERY=0` turns it off, and `ALG_COLLECT_EVERY=N` sets the
interval; the default is a measurement rather than a fact, which is why it is
adjustable at all.

### What it costs

**The bytecode machine is about 13% slower and nothing else is measurably
slower at all.** `Fib (27)` on `algvm` goes from 0.70 s to 0.79; the same
program compiled is unchanged, and so is `algc --compile`.

The reason is where the cost falls. Making an intermediate value visible to the
collector costs something each time a program moves a heap reference about, and
that is exactly what the machine's instruction handlers do — once per
instruction. Compiled arithmetic pays a type test and nothing more, because an
Integer is never on the heap to begin with.

So the Dew Drop Inn under the machine gives back part of what v0.2.5 won, and
the compiled Inn is where it was: **42 fps against 43** under a software
renderer. If you are running the machine on something speed-critical and your
program does not build text, `ALG_COLLECT_EVERY=0` is the dial.

### Three smaller leaks, each its own shape

- **A case fold is cached.** `ToUpper` and `ToLower` copied on every call, so
  the cost was proportional to the number of *calls* rather than to the
  distinct strings. The machine folds a name for every member read, so a loop
  containing a single built-in call grew for ever.
- **A file owns its line buffer.** Reading a file line by line allocated one
  buffer per line and never got it back. It allocates once per file now.
- **A Buffer is reclaimed when abandoned.** `Free` is still how a program
  releases one early, and a Buffer is still the right way to accumulate text —
  the difference is that forgetting to free one is no longer permanent.

### Two new diagnostics for memory

- **`ALG_MEM_REPORT=1`** writes what the heap and the arena hold at exit:
  chunks, room, bytes used, bytes live, and how many times the collector ran.
  It earns its place — it is what found a single line costing 6.9 GB.
- **`ALG_POISON=1`** now covers text as well as objects. A released block is
  filled and withheld rather than handed back out, which separates *the
  collector freed something live* from *something reused a block too early*.
  That split was the whole diagnosis four times in this work.

### Upgrading

Nothing to change. A program that ran under v0.2.5 runs here and computes the
same answers; what differs is how much memory it uses while doing it. If you
have been working around text growth — reaching for `Buffer` where `+` would
have read better, or restarting a long-running process — those workarounds are
no longer load-bearing.

⚠️ **Both halves of the runtime move together.** `algol.c` and `algol.h` are
hand-written and copied verbatim by `--compile`, and the body uses what the
header declares. Anything assembling a build from both a compiler's output and
a checkout must take the pair from the same release; a mismatch is one line
now rather than twenty `cc` errors.

---

## v0.2.5 — the machine runs the Dew Drop Inn at 37 fps, where it ran at 20

A performance release. **The language gained nothing and lost nothing**: every
rule, every diagnostic and every answer is what v0.2.4 gave, which the whole
corpus under three processors is what says. What changed is how fast the
bytecode machine runs, and one thing it changed for the compiled back end too.

The driving measurement is `shroom-slots`' Dew Drop Inn, the program that
decides whether the machine is fast enough to play a game on. It went from
**48.7 ms a frame to 26.8** — 20 fps to 37 — so a 30 fps frame is 80% full
where it used to be 119% of one. `Fib (27)` went from 1.35 s to 0.69 s.

### The dispatch loop is written in C

`algvm` now dispatches through hand-written C over the **same Algol-24
handlers**, which remain the definition of every opcode. It is generated from
the machine's own handler table, so adding an opcode means regenerating rather
than remembering, and the build checks that the generated file is current.

Worth **1.51×**, which is the first thing here that corrects a projection: the
proposal that argued for this work estimated 1.7× from a four-opcode spike, and
said to treat that as a reason to try rather than a number to plan with. It was
right to.

`--algol-loop` runs without it. An optimization over handlers that remain the
definition needs a way to be turned off, and not having one is what made a
platform problem hard to diagnose.

### `is` and `as` stopped comparing strings

`alg_is` and `alg_cast` took the type as a **string the compiler wrote**, so
every type test paid a table scan and a case-insensitive comparison for
something fixed when the C was emitted — and in a profile of the Inn they were
the two heaviest functions in the whole program, above addition.

They are resolved at compile time now: a built-in type becomes an integer
compare, and a class becomes a walk comparing class identities rather than
names. This is the one item that reaches **every compiled Algol-24 program**
rather than only the machine, though its size depends entirely on how much a
program asks: the machine gains about 10%, `algc --test` about 4%, and
`algc --compile` nothing measurable.

Three guards decide when a name can be resolved, and each exists because
answering otherwise would be **wrong rather than slow**. A built-in type name
is not reserved — `class List` is legal, and `[1] is List` and `X is List` are
then both true. Two units may declare a class of one name, and the other two
processors match a class by name, so comparing identities there would answer
differently. And a singleton, an enumeration or a subrange sharing the name
keeps the string form.

### A field read is one lookup instead of two

Reading a field asked whether the instance had it and then asked for it; it now
asks once where the field holds anything but nil, which is the common case. The
member read also folds the written name once instead of three times.

### Smaller, and recorded rather than quoted

An `OP_ADD` fast path, worth about 2.6%, whose real finding was that the
**stack costs more than the arithmetic**: the machine's value stack is an Array,
so every push and pop went through the runtime's general subscript. The rest of
that work is written up in `finished/PROPOSAL-VM.md` as the live enhancement,
with the measured reason to expect more from the opcodes that do nothing but
move values.

### Windows

`algvm` on Windows gets the C dispatch loop with link-time optimization, like
every other platform. That was in doubt: the loop is reached by looking up a
symbol in the binary's own exports, and `-flto` and MinGW's
`--export-all-symbols` disagreed about the address — the symbol was found, the
pointer was not the function. Annotating the two names the loop offers is the
fix, and the build now probes for a working combination by **calling through
the pointer** rather than by checking that a flag was accepted.

### Nothing in the language changed, and that is checked rather than claimed

Both corpora pass under all three processors with no divergence, the compiler
is still a fixed point under its own output, every recorded defect still
reproduces, and `shroom-slots`' own verification run answers identically to the
interpreter. The upgrade is safe for any program that ran on v0.2.4; the only
visible difference is that it finishes sooner.

---

## v0.2.4 — sixteen defects, every one reported by a program that uses the language

The first release driven entirely from outside. Nothing here was found by
reading the compiler; every item came from `shroom-slots`, a game of about
twenty units, or from `algol24.com`, this language's own website — both written
in Algol-24 by people meeting the language as users of it. All sixteen reports
are closed, and `./defects.sh` is a new harness that holds them closed.

### Five reports were one bug

A bare name was resolved against **every declaration in the program** rather
than against the file it was written in. So a name declared in any unit could
quietly take over a name in another, and the C back end was the only processor
that got it wrong — which meant a program ran correctly interpreted and
misbehaved when built for release.

Its worst shape: a program-level variable named after an imported enumeration's
member read as **the member**, so every assignment to it was discarded in
silence and the name was permanently truthy. In the game that meant paying out
every win and charging for no spin, with the balance climbing and nothing
warning. Its most confusing shape put an error *inside a unit the program never
edited*, naming the wrong file as the one needing an import.

Two new rules say what the answer is. **[MOD-016]**: a file's own top-level
declaration is resolved before its imports. **[MOD-017]**: a top-level
subprogram *visible in a file* is resolved before a member of a class declared
there — and one that is **not** visible does not enter the question at all. The
second was measured in both directions before it was written, because the
behaviour is sharp: the same class body means different things depending on what
its own unit imports.

### A runtime error now says where it happened

In the **interpreter** and the **bytecode machine**: file and line, on a second
line below the message.

⚠️ **Compiled Algol-24 deliberately does not carry source information at run
time**, and will not. Carrying it means the emitted C storing a position before
every statement — a cost every program pays forever so that a failing one can be
read. A program that wants that runs under the machine, which can **disassemble
itself**: `--list` walks every chunk, `--trace N` keeps a ring of the last N
instructions with the stack pointer, frame base and call depth, and
`--watch TEXT` dumps the instant a message is raised, caught or not. That is the
division of labour the machine exists for, and **[ERR-003]** now states it.

Each processor finds the location its own way, which is the point: the walker
publishes it as it runs, and the machine **recovers it from its own instruction
pointer** where a fault is caught — so the machine pays nothing at all until
something fails.

### `ErrorLn`, and why the language needed it

**[RT-030]** adds one built-in: `ErrorLn` writes a line to the **error stream**,
taking any number of values and joining them exactly as `WriteLn` does.

The language previously had **no way to reach that stream**. A program that
detected something wrong had to write to its own output, so a diagnostic could
not survive `prog > results.txt` without corrupting what the program produced —
it had to choose between being seen and being separable. Fixing the runtime
error above was impossible without it.

It flushes standard output first, which fixes a second thing: **a program's own
output now comes before the error that stopped it.** It always had,
chronologically; standard output is buffered the moment it is redirected, so in
every pipe and every log a program appeared to fail before it had printed
anything. A program's last output before dying is the most useful thing it has.

⚠️ **That reordered every located diagnostic too, and the old order was the
artefact.** A parse error's excerpt was always written before its message and
only *appeared* second because it sat in a buffer. **[ERR-005]** now shows
excerpt-then-message, which is what every other compiler prints.

### A diagnostic names the file its token came from

It used to name the **root** file over whichever file had last written that line
number — so a fault inside an imported unit was reported against the program,
over a line the program need not even have. One case pinned a three-line
program being blamed for line 12.

### The tree-walking interpreter collects garbage

It had declined to, for a reason that had stopped being true: its live values
were said to sit in C locals where no collector could see them, which the
precise shadow stack overtook. **2.8× less memory for about 9% more time** on
the heaviest interpreted run available.

⚠️ **The compiled back end has had a precise collector since v0.2.0** and never
leaked. That is easy to misremember as a machine feature and is not.

### Two warnings where the compiler knew and waited

A call whose argument count matches **no declaration** of the name, and a name
that **cannot be reached** from where it is written. Both used to be discovered
when the line ran — which in one case meant a shipped program that could not
start at all, and in another an abort on a device with no console, where the
language's good message went to a stream nobody was reading.

Both are **warnings and not refusals**, because both programs are legal: a free
name on a path that never runs is never resolved. The cost is made visible
rather than forbidden.

### Smaller fixes, each with a sharp edge

- **A built-in's name folds** like any other identifier, so `Clock` is `clock`.
  It did not in the C back end, where eleven of eleven non-canonical spellings
  became latent aborts. It bit unevenly, which is why it lasted: `clock` is the
  only built-in spelt lower-case, so writing the natural `Clock` was enough —
  and the library had exactly that, waiting for a caller.
- **A built-in can be held as a value** in compiled code, which it could not at
  all. `var F := Length` is interned, so `Length = Length` is true across units.
- **Two units whose names differ only in case** are refused on every platform
  alike. Unrefused the program meant three different things at once.
  ⚠️ macOS and Windows fold filenames and **Linux does not**, which is the
  opposite of the natural guess.
- **A field of `this` beats a built-in** of the same name, read bare inside a
  method; a **visible global** beats the field. Two processors disagreed in
  opposite directions.
- **`algol.c` and `algol.h` refuse to build as a mismatched pair.** Assembling
  one of each used to give twenty errors reading as a corrupt runtime; it now
  gives one naming the real fault.
- **A missing `--out` directory** says so, rather than naming a file nobody
  asked about.
- **`Expect expression!`** carries its file, line and caret, which it alone did
  not — and it is the error a semicolon after `end` produces.

---

## v0.2.3 — four fixes an installed program could meet and a developer could not

Found by packaging the language for three platforms rather than by reading it.
A `uses` resolves against an installed library on Windows as well: a path is cut
at either separator, and nothing asks whether a directory exists, because
`FileExists` opens the path and opening a directory succeeds on two platforms of
three. A nested subprogram's C symbol carries what it is nested in, so two of
one name in different parents no longer emit one function; and a nested
`external` binds a local rather than a global handle.

`./installed.sh` is the harness for the question every other one assumed away.

## v0.2.2 — the machine reports its version, from the one place that holds it

`algvm` answers `--version` and `--help` as `algc` does, and both read one
constant, because a version in two places is two answers to one question.

## v0.2.1 — a `uses` reaches an installed library

The one thing a library needs in order to *be* one: a `uses` finds a unit in an
installed library, not only one beside the program or in the working directory.
**Nearer still wins**, so installing a library can never change what an existing
program means by a name. Found by trying to write the formula that installs it.

## v0.2.0 — a third processor, a collector under all three, and five rules corrected

`algvm` is a bytecode machine that runs the same language the interpreter and
the compiled back end do, and it **hosts `algc` compiling itself** to
byte-identical C. Under all three there is now a **precise** garbage collector —
no stack scanning, because a module-level variable is a C static and an
Algol-24 local is registered where it is declared.

The language itself gained nothing and had **five rules corrected**, every one
found by building a third processor rather than by reading: a constructor goes
through selection, a chain's field initializers are seeded before any
constructor body, `super` is not exempt from the undefined-member rule, and NaN
is not ordered — including by `<=` and `>=`, which a negated `>` had been
answering backwards.

⚠️ That last one is the lesson of the release. `clox` emits `>=` as `<` plus
`not` and saves two opcodes by it; every ordered comparison with NaN is false,
so negating one answers **true**. The corpus could not catch it and a library
assertion could: `AssertNear` guards itself with exactly the shape the negation
inverts, so a NaN difference *passed* a test written to catch it.

## v0.1.6 — the language is stable rather than closed

Three things the library asked for, each with its own proposal and its own
measurements: **bitwise operators** over Integers that are two's complement
extended infinitely to the left, so no width is named anywhere; a **precision
for `Str`**, correctly rounded from the value rather than by text surgery; and
**wider `Buffer` accessors**.

This release replaced the sentence saying the language was *done*, which had
been rewritten at every release that disproved it. The policy since: **the
language is stable, not closed** — it changes only on measured demand from a
project using it, and the measurement goes in the proposal.

## v0.1.5 — the language was opened once

**Extension functions.** A top-level subprogram marked `extension` may also be
called with method syntax on its first parameter, so `S.Trim ()` and `Trim (S)`
are one call. Asked for by `algol24-library` as a user of the language, which is
the shape every later opening has taken.

⚠️ An extension is **permission, not a new kind of declaration**. A member of
the name always wins at a call, visibility is the file's own `uses` list and
nothing wider, and `extension` is a context-sensitive identifier rather than a
keyword.

## v0.1.0 — the language, complete

Nineteen chapters of specification, every rule claimed by a case, and a compiler
written in Algol-24 that compiles itself. A C compiler is the only dependency,
because the only way into the language is a checked-in copy of its own output.
