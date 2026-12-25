# CLAUDE.md

Guidance for Claude Code (claude.ai/code) working in this repository.

## What this is

Algol-24 (`.a24`) is a **retro-modern** language: classic Pascal syntax over
unbounded integers, full Unicode, gradual types, closures, extension functions
and a foreign function interface. Its compiler — `algc` — is written in Algol-24
and compiles itself. There is no JDK, no Maven, no make: a C compiler is the
only dependency, because the only way into the language is a checked-in copy of
its own output.

⚠️ **Do not describe it as "Pascal-flavored".** That sells it as a derivative of
an old thing, when the old-looking surface is the deliberate part and the
capability behind it is the point. Pascal may be named as the *syntax's*
lineage, never as the language's identity.

**v0.9.0.** The language is **stable, not closed**: it changes only on measured
demand from a project using it, and the measurement goes in the proposal. That
is the whole policy, and it replaces the sentence this file used to carry about
the language being done — which had to be rewritten at every release that
disproved it.

⚠️ **THE COLLECTOR'S REGISTRY IS CHECKED BY COUNTING ITS SEGMENTS**, under
`ALG_MEM_REPORT=1`, because neither output nor the arena shows it growing. And
`collector.sh` had been comparing the arena alone for releases: it looked for
`room` where the report prints `room,`, and a pattern that never matches reads
as a figure that never changes.

⚠️ **A `carrier var` ON THE MACHINE HAS INSTRUCTIONS OF ITS OWN**, chosen in
`EmitGlobal`, so a global's read does not ask which kind it is. An annotation the
parser records and one back end ignores is silent: grep every back end for it.

v0.9.0 is **a member read that stops at nil, and a profile of a running
program**: `.?` [EXP-025] (`finished/PROPOSAL-NIL-MEMBER.md`), which is why the
minor version moves, the profiler (`finished/PROPOSAL-PROFILER.md`), a
collection marked in slices, and the open defects closed.

⚠️ **A SUBPROGRAM'S BODY STARTS WITH NO LOOP AND NO `try` OPEN, in every pass
that counts them.** The parser counted loops straight through a declaration,
so a `break` in a procedure declared inside a loop was accepted [STM-010]; the
machine's emitter kept its open `try`s, so a nested `Exit` ran the enclosing
`finally` at every call (`prism`'s P-53). `Parser.EnterBody` and
`VmEmitter.HideTries` are the fixes, and anything new a pass counts by nesting
wants the same question asked: does a body declared inside it inherit it?

⚠️ **A CLASS'S OWN NAMES ARE CHECKED IN `Resolver.VisitClassStmt`, which every
class passes through.** `CheckDuplicates` walks top-level declarations and
units, so a check placed there misses a class declared in a body: two methods
of one signature were refused at the top level and accepted inside a
procedure until v0.9.0. A field declared twice was refused nowhere
(`prism`'s P-57).

v0.8.12 is **a hidden field is reported**: an eighth [ERR-010] warning, and two
fixes. Nothing in the language changed.

⚠️ **A NAME BOUND WITHOUT A TYPE MUST STILL HIDE AN OUTER ONE'S.** The checker
keeps deduced types in a table of their own, so a loop variable, a parameter, a
local or a handler's name with none fell through to a global of the name, in any
file. `TypeLookup.Bind` is how a body binds a name; `SetType` alone is the bug.

⚠️ **A WARNING IS COMPARED IN THE ORDER IT IS RAISED.** The resolver speaks before
the checker, so this one has a fixture of its own, `spec/warning-field.a24`.

v0.8.11 was **collecting when the heap has grown**, and nothing in the language
changed. One rule for all three processors: collect once the heap has grown by
what was alive after the last collection, and by 4 MB at least.

⚠️ **GIVE BACK WHAT AN OBJECT OWNS, not only its body.** An instance's fields, a
Map's index and a large Integer's digits were dropped by every sweep there had
ever been. `flat-owned` in `collector.sh` is the check, and a new kind of object
that owns a block wants a case in it.

⚠️ **NOTHING MAY BE ADDED TO `NO_VALUES` IN `Vm.a24`.** It is one empty List for
every carrier and every call, where each call used to make up to five objects
nobody wrote to. `for ... in` walks a COPY, so a List looked through at every
call is walked by index. `defects.sh`'s VM-1 counts collections to hold it.

⚠️ **HISTOGRAM THE ALLOCATIONS BEFORE TUNING WHEN TO COLLECT THEM.** The rule
halved `prism`'s collections; not making the Lists left a sixth of those.

v0.8.10 was **collections shared between threads**, and nothing in the language
changed. Marking and sweeping go to up to four threads of the runtime's own,
which are on no roster and run no guest code. NOT the stopped carriers: in the
ordinary program everybody but one is inside a blocking call.

⚠️ **A CACHE KEYED ON AN ADDRESS IS DROPPED BY EVERYBODY'S COLLECTION, not only
by the carrier that collected.** `text_release` told its own carrier's cache of
lengths and no other, so a carrier that had measured another's text went on
answering the old length once the memory was used again: wrong answers from
0.8.0 to 0.8.9. Each compares a count of collections now. Ask of every
thread-local cache WHOSE collection can make it wrong.

⚠️ **WHAT A THREAD-LOCAL NAMES IS LOST WITH THE THREAD.** An ended carrier left
its arena block, text chunks and free lists behind, a megabyte each. `Estate`
hands them to the next. And what a sweep frees goes to pools, where it used to
stay with whoever collected while the rest took fresh ground.

⚠️ **PROBE A SMALL-WORK PATH BY TAKING ITS FLOOR OUT.** A heap under 20,000
objects is collected alone, so `carriers.sh` edits `MARK_ALONE` and `MARK_BLOCK`
in the probe's own runtime, and checks that the edit took.

v0.8.9 was **the machine letting go of the syntax tree**, and nothing in the
language changed. The emitter's tables and the resolver's unused `Interpreter`,
held by the `SetInstanceShown` hook, kept all of it: 173,000 of 313,000 live
objects in `prism`'s game, marked by every collection. `ForgetProgram` empties
them once the chunk is made.

⚠️ **COUNT WHAT IS ALIVE BY CLASS BEFORE MAKING THE MARKING FASTER.** A pause is
the live set, and over half of this one was ours.

⚠️ **A MARK IS A STAMP, 1 AND 2 BY TURNS, so nothing clears it.** Everything
registered must leave a collection with the current stamp or 0, an ABANDONED one
included -- which `collector.sh` forces, no ordinary run reaching it. And the
failure has to be KEPT UP as a real one would be: dropping one object left the
check green with the safeguard removed.

v0.8.8 was **collections that stay level, and a collector that is always woken**,
and nothing in the language changed. `prism` reported a registry that only grew,
a `carrier var` the machine shared, and a mark phase that overflowed the stack.

⚠️ **A CARRIER THAT ENDS MUST WAKE THE COLLECTOR, as one that parks does.** A stop
waits for a COUNT, so everything that lowers the count has to signal, and
`alg_carrier_leave` did not. The check that could meet it had been green for
releases and hung one run in seventeen: loop a carrier check before calling a
single hang a fluke, and loop the RELEASED runtime beside it.

⚠️ **A SETTING READ AT THE FIRST USE MAY BE READ TOO LATE.** `ALG_COLLECT_EVERY`
was read at the first tick, a whole default interval in, so short programs
ignored it and any probe relying on it tested nothing. `tick_policy` reads it at
start-up.

v0.8.7 was **a carrier that has left is not read again**, and nothing in the
language changed. `alg_carrier_leave` gave the slot back and left its span count
standing, so every collection until the slot was reused read `carrier var`s in
storage the thread had taken with it. `prism` found it under AddressSanitizer.

⚠️ **A PLAIN RUN PASSES, SO THE GATE IS A SANITIZER BUILD.** Freed memory usually
still holds the old bytes. `carriers.sh`'s last check builds with
`-fsanitize=address` and says NOT RUN where the compiler has none.

v0.8.6 was **carriers on the machine, and at their own speed**, and nothing in the
language changed. `prism` reported five faults with a patch, and checking them
found more. `carriers.sh`'s checks 15 to 17 and
`conformance/0269`–`0270` hold them.

⚠️ **ASK OF EVERY SHARED VARIABLE WHETHER IT IS ONE PER CARRIER OR ONE PER
PROCESS, because this release has it wrong in both directions.** `Wide`,
`PENDING_VALUE`, `SITE_*`, `Tick` and `OUT_OF_ROOM` were one per process and
each carrier needs its own. `close_answered` and the C runtime's type table were
one per CARRIER where the process has one — and the comment above the first said
*a property of the PROCESS* on the line that declared it otherwise. 0.8.3's
sweep for shared statics read `algol.c` alone, so it never saw the machine's own
module variables, and missed a function-local `static` in the file it did read.

⚠️ **A `carrier var` IN `Vm.a24` NEEDS ITS FIRST VALUE IN `RunHandoff` TOO**, an
initializer running on one carrier [VAR-019]. And what a raise leaves behind is
cleared for EVERY piece of work rather than for the first: `ForgetRaise`.

⚠️ **A RAISE CARRIES ITS VALUE AND IS RENDERED ONLY WHERE IT IS REPORTED.**
`RaiseValue` called `Str` to give the host exception its text, which ran the
program's `ToString` for a raise somebody catches and let that `ToString`'s own
raise overwrite the value in flight. The patch guarded the render; not rendering
removes the question. `EscapedText` and the tree walker's `UncaughtText` do it.
So `--watch` sees `a raised value` for an object rather than its text.

⚠️ **THE PREFIX IS REACHED PAST 256 CONSTANTS IN ONE CHUNK, NOT 256 GLOBALS**,
globals having long forms of their own. A probe written for globals stayed green
with `Wide` deliberately shared — sabotaging ONE variable is what showed it,
where running the whole old release went red for its other faults.

⚠️ **AN ALTERNATE SIGNAL STACK IS PER THREAD WHERE THE HANDLER IS PER PROCESS**,
so a carrier's overflow reached a handler it had nowhere to run. The same
question again, asked of the operating system's state rather than of ours.

⚠️ **A TABLE BUILT BY A FUNCTION MUST COME AFTER THE FUNCTION in
`Vm.a24`.** A run hoists subprograms; `algc --test` evaluating the declarations
does not reach one written below the `var` that calls it.

v0.8.5 is **carriers, as a consumer's pool uses them**, and nothing in the
language changed. It is the first release cut under the scheme 0.8.4 ends with:
three builds were STAGED for `algol24-library` in
`~/workspace-copilot/algol24-staged/` and only this one reached the tap, so its
release note covers what three would have. `algol24-library`'s
`Offload (Body) : Job` runs on it, and their `examples/offload.a24` answers
identical bytes interpreted, compiled without carriers and compiled with them.

⚠️ **ALL THREE FIXES ARE CONFIRMED FROM OUTSIDE THIS REPOSITORY, BY THE
INSTRUMENT THAT FOUND EACH, WITH A RED CONTROL.** Their sanitizer gate reported
ten races against 0.8.4 and refused, zero on the release candidate across four
runs, and zero with carriers OFF -- which puts every one of the ten on the
carriers. Read by which reports went away rather than by the count: the
generated statics went 4 -> 0 at dev.2 while the handoff table stayed at 5, and
went to 0 at dev.3. A count going down is consistent with a dozen things; WHICH
reports went is evidence.

⚠️ **0.8.5 AND NOT 0.9.0, and the first staged build was misnumbered by exactly
that mistake.** A tap release being reserved for a capability says nothing about
which NUMBER it carries. Every minor bump here moved for a LANGUAGE change --
`finally`, what `for ... in` means, `carrier var` and `Handoff` -- so carriers
moved the minor at 0.8.0 and finishing them is a patch. Pick the number from
what the language gained; pick the release from what a user would upgrade for.

v0.8.5 makes **entering and leaving a carrier a pair.** `alg_carrier_enter` is
idempotent -- a thread already registered is answered the slot it has -- and
its answer never said whether it ACQUIRED one, so the obvious shape, enter / use
/ leave, evicted a thread that was already registered. On main that evicts
carrier 0: the program runs on with its own roots unmarked and the collector
sweeps what main is holding. `algol24-library` wrote exactly that pair, and
every program of theirs that reached a carrier ran that way from its first
`Offload`. A per-thread depth counts the pair now.

⚠️ **THE NOTE THAT STOOD BESIDE IT SAID THE ASYMMETRY WAS FINE** -- *"one
`leave` frees the slot, and a thread that entered twice asked for one thing"* --
which is true of the roster and false of the CALLER. And the guard a consumer
proposed, `which != carrier_slot`, would never have fired: the evicting call
passes the caller's OWN slot. Measured before being believed. The fault was the
pairing, not the argument.

⚠️ **AND THE CONSUMER'S READING OF IT WAS THE OPPOSITE OF THE TRUTH WHILE THEIR
DATA WAS RIGHT.** Their probe answered `0` every round and they called that the
roster recognising main; a fresh thread answers `1` on 0.8.4 and only a thread
whose slot 0 was FREE answers `0`. Running both readings against both releases
is what separated them -- the idempotent path answered `0` on 0.8.3 too, so it
could never have produced the climbing numbers that started L-14.

v0.8.5 also locks **the handoff table, which half of its callers did not lock**.
`alg_handoff` and `handoff_forget` took `handoff_lock`; `alg_carrier_call`,
`alg_carrier_runnable` and `alg_handed` read the table and cleared slots with
NO LOCK AT ALL -- so a carrier clearing a slot raced the scan in `alg_handoff`
looking for a free one, and two carriers could be handed the same slot.
`algol24-library`'s L-16, sent as seven TSan reports with no diagnosis
attached, which is what made them cheap to act on: the **mutex column** was the
finding, one side showing a lock and the other showing none.

⚠️ **AND MY OWN "TSan-CLEAN" CLAIM WAS TOO BROAD, which is how it survived.** I
had exercised enter, leave, the churn and collection, and said the carrier
paths were clean. The handoff path I had never run. A claim about an instrument
is only as wide as what was put through it, and stating the wider version is
what let a consumer find this rather than me.

⚠️ **THE FIX IS A PAIR OF HELPERS RATHER THAN A LOCK AROUND THE EXISTING
SHAPE**, because the slot must stay LIVE across the run: the machine's entry
asks `alg_handed` for the work by the same handle, so releasing first answered
`That handle names no handed-off work` about work that was sitting there.
`handoff_claimed` copies the work out under the lock and leaves the slot live;
`handoff_release` gives it back. Every access to the table now goes through
those two, `alg_handoff`, `alg_handoff_discard` or `handoff_forget`, and
`alg_error` stays OUTSIDE the lock -- a raise longjmps and would leave the
mutex held for the life of the process.

⚠️ **`handoff_lock` IS A LEAF, and that is the rule that keeps it safe.**
Nothing is taken while holding it, and it is taken while holding neither
`heap_lock` nor `world_lock`. The collector's marking walk takes it too, even
though the world is stopped, because *nobody touches the table during a stop* is
a reasoned invariant across two locks -- and reasoning of exactly that shape
produced every carrier defect this release closed.

⚠️ **AND `carriers.sh`'s FOURTEENTH CHECK WOULD NOT HAVE FOUND IT, which the
check says in its own comment.** A torn read of a bool misbehaves too rarely for
any behavioural probe; six races before the lock and none after is a
ThreadSanitizer result, not a test result. What the check guards is what a
BROKEN table does -- a slot handed twice, or never given back -- and it was seen
red by making the release a no-op, which exhausts the table in under a second.

v0.8.5 also fixes **a short-circuit operand that two carriers shared**, and it
is the first finding to arrive from a SANITIZER rather than from a wrong answer
somebody saw. `and` and `or` yield an operand [EXP-010] and `CEmitter`
materialised it into a numbered slot -- `static Value or_6;`, FILE SCOPE -- so
two carriers evaluating the same `and` wrote one cell, and the one that
SHORT-CIRCUITS reads it for its answer. `100 < 10 and 1 < 10` answered **true**
about a hundred times in eighty million on two carriers, from a pure
comparison, with no diagnostic. `algol24-library`'s L-15, read out of their
EMITTED C after TSan named the static.

⚠️ **ALL 58 OF THEIR TESTS PASSED IN THE SAME RUN, which is why no number of
green runs would have found it.** They had just finished telling Joel that
twenty repetitions is not thirty-three; the honest correction is that
repetition was never the instrument for this one. Nothing observable goes
wrong -- a short-circuit answers the wrong operand and the program carries on.

⚠️ **AND `ALG_PER_CARRIER` ON EACH SLOT COST 60% BEFORE THE RIGHT SHAPE COST
NOTHING.** One thread-local per occurrence took a self-compile from 4.47-4.56 s
to **7.08-7.10**, isolated by building the same seed with the qualifier
expanding to nothing (4.30-4.49). The cost of a thread-local is the number of
DESCRIPTOR LOOKUPS a function needs, so a function with six short-circuits paid
six -- which is `alg_stacks`'s own finding, six separate thread-locals at +16%
against one record at nothing, met again from the other side. **One
`ALG_PER_CARRIER Value or_slots[N]` per file** is one lookup the C compiler
hoists, and measures 4.40-4.61.

⚠️ **PER CARRIER IS SUFFICIENT BECAUSE THE WINDOW HOLDS NO GUEST CODE.** The
slot is written, read by `alg_truthy`, and read once more on the short-circuit
branch -- no call a `Yield` could reach and no safe point, the emitter putting
those at the top of a loop BODY. So a coroutine cannot interleave there and
only real parallelism can. Checked rather than assumed, because a plain static
would otherwise have been a coroutine defect since 0.7.0.

⚠️ **AND THE SWEEP FOUND ONE OTHER EMITTED MUTABLE STATIC AND IT IS SAFE.**
`shared_N`, the temporary a `var` group's initializer goes through, is a static
only at top level -- where it is written once in `init_<Unit>`, before any
carrier exists -- and a C local inside a body. Everything else the emitter
declares `static` is a function, a `const char *` table or a module-level
variable, which is shared BY DESIGN and has `carrier var` for when it should
not be [VAR-019].

v0.8.4 is **a slot that was never given back**, and the language gains one
more [ERR-010] warning and nothing else. `alg_carrier_enter` took the next slot
and never looked for one a carrier had RETURNED, so a process got
**64 registrations and no more, ever** --
matched pairs of `enter` and `leave` exhausted the roster exactly as unmatched
ones would, and the 65th answered -1 while the roster held nothing at all. A
pool starting ten carriers a phase refused at its seventh, after which handed
work falls back to the calling execution: right answers at a fraction of the
speed, silently. `algol24-library`'s L-14. The roster counts OCCUPANCY now --
120 registrations reach a highest slot of 3, 5,000 reach 6, and 80 carriers at
once still get 63 slots and 17 refusals.

⚠️ **AND THE FACT WAS WRITTEN DOWN TWICE IN THE SAME FILE.**
`carriers_running` carries *`carriers_known` IS THE HIGH-WATER MARK AND NOT THE
COUNT* and `alg_carrier_call` carries *`alg_carrier_enter` and
`alg_carrier_leave` are the only writers of it, so nothing else puts it back*.
Both true, both written about a STOP that waited for a departed carrier, and
neither ever read as the other question: what happens to the SLOT. A note is
only as good as the question somebody brings to it.

⚠️ **THE LEAK WAS HIDING A USE-AFTER-FREE, and the probe for it EXITED 0 AGAINST
0.8.3 AFTER 63 CARRIERS.** A collection asked `carriers_known > 1` and skipped
the stop where it was 1 -- but *is anyone else here* CANNOT BE ANSWERED AT THAT
MOMENT, because somebody can arrive during the answer. A carrier registering
while the sweep walked the registry had no stop to park on, ran beside the
collector, and a brand-new object is born `marked = false`: the sweep freed it
under the carrier holding it. With a slot never returned, a churning program
stopped making carriers and spent the rest of the run doing nothing, so the race
had a fraction of a second and then nothing left to race. **A CHECK THAT CANNOT
FAIL READS EXACTLY LIKE A PASSING ONE** -- met before in one-byte refusal cases
and a sabotaged blocking declaration. The consumer saw this as a fault once in
three runs and filed it unexplained beside L-14; it is the same report's other
half. A collection stops the world unconditionally now, and an arriving carrier
parks under the lock the stop is decided with.

⚠️ **AND THE SLOT COMING BACK MADE THE SEGMENT OWNER AMBIGUOUS, which the FIX
introduced rather than found.** A registry segment records the SLOT that may
append to it, which named one thread for the whole run while a slot was never
reused. Reused, a thread that left slot 2 and came back as slot 1 still appended
to the owner-2 segment while the carrier now holding slot 2 adopted the same one
-- two threads writing one `count`, an object registered twice, released twice,
its body handed to two owners. Seen as a 60-element List answering `Index 59 out
of range 0..0`. Leaving relinquishes the segment it was filling. **Ask what a
number IDENTIFIED before making it reusable.**

⚠️ **AND A COLLECTION FROM A THREAD THAT IS NOT A CARRIER WAITED FOR ONE TOO
FEW.** Every stop asked for `carriers_running() - 1` parkers, right only where
the collector is itself on the roster -- and `alg_collect` is reachable from a
thread the library never registered, one refused a slot, or one between a
`leave` and its next `enter`. Found by reading.

v0.8.4 also gives **[ERR-010]'s newest warning**: a declared RETURN TYPE and a
FIELD are assignment contexts [VAL-001] like a declaration and an assignment,
and those two REFUSE an untyped expression where these two ADOPTED it. So
`function Promises () : Integer` handed back a String through an untyped call
and every caller read `Kept is Integer` as false -- the same value
`var N : Integer := …` refuses by name. `algol24-library`'s L-7, open since
v0.6.0 on all three processors, and **the FIELD half was in no report**: two of
the four written contexts adopted what the other two refuse, and writing the
reproduction is what found the second.

⚠️ **A WARNING RATHER THAN A REFUSAL, AND THE STRICT VERSION WAS BUILT AND
THROWN AWAY TO FIND OUT.** Refusing reported **88 sites across three projects**
-- 25 here, 55 in `algol24-library`, 8 in `prism` -- and EVERY ONE was an
untyped expression rather than a wrong type, a KNOWN mismatch having always
been refused by the check already there. So the strict form forbids working
code and catches no fault. **Measure what a tightening would refuse before
tightening**, because "the implementation disagrees with the rule" says nothing
about which of the two should move.

⚠️ **AND ALL FORTY-THREE OF OUR OWN SITES TOOK THE CAST**, which is what keeps
this file's claim that nothing in `compiler/*.a24` or `vm/*.a24` raises a
warning -- `Exit X as T`, the remedy the declaration contexts have always
wanted. Measured at nothing: `algc --compile compiler/Main.a24` reads 4.47-4.56 s
against the 4.40-4.62 band before, and `algvm`'s `Fib (27)` is unchanged.

⚠️ **AND THE WARNING FIRES ON `Exit this.W * 2`, which is the shape to expect.**
A field read through `this` is untyped to the checker, so a method returning an
expression over its own fields warns -- which is most of the 88 and is why
`./defects.sh` went red: R-9's fixture is exactly that, so two of its three
captures grew a line and the compiled one did not, its warning going to an emit
log the harness keeps apart. `conform.sh` has dropped `[WARN]` from both sides
for releases with the reason written beside it; **defects.sh had never adopted
the rule**, and a harness that compares processors has to.

⚠️ **THE CARRIER PATHS ARE ThreadSanitizer-CLEAN, and that is the instrument to
reach for here.** Three faults in this release were found by probe and the
remaining four reports were formal races with no measured consequence: the
roster's slot and its bound written under `heap_lock` and read under
`world_lock`, the one-time `ALG_POISON` read racing every allocation, and the
stop flag. All closed, measured at nothing (`algc --compile compiler/Main.a24`
reads 4.62/4.42/4.43 s before and 4.60/4.40/4.40 after, interleaved). A known
race nobody can tell from a consumer's own is worse than its cost. **`carriers.sh` grew two
checks**, both seen red against 0.8.3 before being trusted.

v0.8.3 is **a static that was correct while there was one execution**, and
nothing in the language changed. A pure computation answered DIFFERENTLY FROM
ITSELF on concurrent carriers where it rendered a number: `as_text` renders an
Integer into one of four rotating scratch buffers, and the main execution's set
was ONE STATIC ARRAY that every carrier's execution took. `Str (I)` came back
holding another carrier's digits, so `'pool ' + Str (I)` was a different LENGTH
and a sum of lengths disagreed with itself -- in both directions.
`algol24-library`'s L-13.

⚠️ **THE COMMENT ON THAT STATIC SAID SO OUT LOUD.** *The main execution's set is a
static of its own, so a program that never makes a coroutine allocates nothing
extra* -- true when written, false the moment a carrier had an execution of its
own, and nothing re-read it. THAT IS THE SHAPE TO SWEEP FOR: a static that was
correct while there was one execution.

⚠️ **FOUR MEASUREMENTS, ONE MECHANISM, NOTHING LEFT OVER**, which is what closed
it rather than a green run. Wrong at every interval INCLUDING 0, so not
collection; clean at one carrier and 1/4/7 at two/three/four, so four buffers
colliding; pure arithmetic clean, so only rendering; and three approximations
here clean because `S := S + 'x'` NEVER CALLS `Str`. When a reproduction will not
transfer, the difference between the two programs IS the evidence.

⚠️ **AND THE SWEEP FOUND TWO MORE, NEITHER REPORTED BY ANYONE.** The literal
intern table was unguarded and REALLOCS -- a use-after-free rather than a wrong
answer, in a window that is a literal's first encounter only. The built-in value
table appended without a lock, and a second value for one name makes
`Length = Length` FALSE [VAL-011], which is the only reason it exists. Everything
else was checked: the file list, arena chunks, registry segments and the roster
take the heap lock; handoff and the world counters have their own; eighteen are
already per carrier; the rest are written before any carrier exists.

⚠️ **AND THE LITERAL LOCK IS ON A HOT PATH, which the release notes first claimed
it was not.** Generated code calls `alg_literal` for EVERY string literal it
evaluates, and the lock is taken on every call rather than only on a literal's
first encounter -- the read path cannot be lock-free while the table reallocs.
Measured at about **10% on a loop that evaluates a literal and does nothing
else** (0.11 s against 0.10 over three million) and **nothing measurable on a
real compile** (4.45-4.62 s either way), which is this project's microbenchmark
lesson again: a figure without its workload is worthless. The sentence saying
*locked once and never again* was written from the WRITE path and never checked
against the read one.

⚠️ **AND A NEGATIVE RETURN IS WHAT MAKES A WRONG-WIDTH DECLARATION BITE, which a
consumer met within the hour.** The carrier primitives answer `int32_t`; declared
`int64_t` in a hand-written `extern`, -2 arrives zero-extended as 4294967294,
which is `>= 0` -- so a shim's own test for *this build has no carriers* PASSES
and it starts threads anyway. While `alg_carrier_enter` RAISED there, the upper
half was zero either way and the mismatch was invisible. `algol24-library` had
four of them declared wide for a day. Nothing in the runtime can detect it, so
`algol.h` now says so beside the declaration -- that header is copied beside
every emitted program, which is what makes it the authority over any description
of it, this file included.

v0.8.3 also makes **`alg_carrier_enter` answer -2 rather than raise**. Without
carriers the stacks record is one shared struct, so a raise from a thread a shim
created longjmps onto main's `jmp_buf`: the program CONTINUES ON THAT THREAD with
an eighth of the stack -- 524 KB against 8176 -- and main abandoned in
`pthread_join`, faulting arbitrarily later wherever something recurses.

v0.8.3 also gives **`Int32`**, and DEF-43: a negative C `int` read as a huge
positive, every integer foreign type having been declared to libffi as 64 bits.
It was the RETURN and not the argument, so every call that merely passed integers
was always right.

⚠️ **AND A `carriers.sh` ARM WAS A FALSE GREEN**, matching the FOREIGN-CALL
refusal where it meant the carrier one.

⚠️ **AND A COUNT OF THE CHECKS DOES NOT BELONG IN THIS SENTENCE.** It said six,
then nine, then eleven, which is the rule the rest of this file already follows:
`./carriers.sh` prints its own total, having counted it.

v0.8.2 is **a processor that will not run handed work answers**, and nothing in
the language changed. `alg_carrier_call` answers 3 where the processor does not
run handed work, where it RAISED -- the same shape 0.8.1 closed one door along,
on the processor someone trying carriers first will point a loop at. The tree
walker refuses by decision and `alg_carrier_enter` SUCCEEDS there, so a first
loop registers a carrier and then abandons the registration.

⚠️ **3 RATHER THAN A NEGATIVE, AND THE CALLER IS WHY.** A caller testing the
answer for truth reads any non-zero as *raised*, which is survivable; a negative
reads as *runnable* to one testing `!= 0`, which starts a carrier on a processor
that cannot run one. `algol24-library` had written that exact line against the
encoding as shipped -- this language's own `and`/`or` hazard in C clothing.

⚠️ **AND A HANDLE-FREE PREDICATE WANTS A FORTY-SIXTH BUILT-IN, established by
trying.** The runtime cannot tell `algc` interpreting from a compiled program,
BOTH BEING COMPILED PROGRAMS, so the distinction is the kind of value the guest
parks; the tree walker would have to declare itself, and a no-library `external`
is unreachable in a default build [INI-008]. Parking a do-nothing and calling it
asks the same question now that calling is safe.

v0.8.1 is **a raise out of carrier work is answered**, and nothing in the
language changed. `alg_carrier_call` answers 2 where the work raised, and on the
machine it did not -- the raise unwound through the C frame into whatever guest
`try` surrounded the foreign call. `algol24-library` found it within hours of
0.8.0, by counting either side of the call: entered 1, left 0.

⚠️ **IT IS A HANG RATHER THAN A WRONG ANSWER.** The natural carrier loop is
`enter`, `call`, `leave`, and a raise that unwinds past the call LOSES THE LEAVE
-- the carrier stays on the roster and the next collection waits on a thread
that will never park. The assurance that a span is left on every way out was
about `AlgFrame` and the blocking depth; REGISTRATION IS A DIFFERENT STACK.

⚠️ **AND THE CAUSE IS A RULE THIS FILE ALREADY CARRIES.** The handler read
`on E : Any`, which matches NOTHING [VAL-005] -- the note is a few hundred lines
below and `vm/Vm.a24` cites it elsewhere. A handler without `on` is the catch-all
[STM-019]. Reading a rule and writing its counterexample in the same file is the
failure mode no gate catches, which is why `carriers.sh` now has a seventh check
rather than a comment.

`alg_handoff_discard` forgets parked work that will never be run, because parking
is a collector ROOT -- every handle on a processor that cannot run one would
otherwise be permanent.

v0.8.0 was **a carrier can be handed work**, and the minor version moved twice
over: `carrier var` is a context-sensitive keyword [VAR-019] and `Handoff` is a
built-in [RT-040]. `algol24-library` asked for both and measured what their
absence costs.

⚠️ **PARKING IS UNIFORM AND RUNNING IS NOT, which is what makes it language
rather than a divergence.** All three processors answer `Handoff` alike; whether
a carrier can RUN the work is the runtime's business, and no program can provoke
the difference from inside the language, a carrier having to come from outside
it. That is why it is a built-in where an earlier reading withheld it.

⚠️ **THE BARRIER WAS NOT PER-CARRIER STATE BUT WHO CAN CALL THE CALLABLE, and I
had it wrong until a program asked.** `alg_call` runs what the HOST can call;
the machine's callable is a `VmClosure` and the tree walker's an `ObjFunction`,
both guest instances of those processors' own classes, so each needs ITSELF to
run its own work. The machine offers `alg_vm_offer_handoff` at start-up —
registered rather than looked up, because `dlfcn.h` is included under ALG_FFI
alone and the runtime every compiled program links must not depend on the
machine existing. `vm/entry.c` is hand-written and always compiled, where
`vm/dispatch.c` is generated and conditional.

⚠️ **THE PER-CARRIER SET IS NOT THE ONE `Stacks`/`Standing` EXCHANGE.** Eighteen
was the coroutine list; the machine's REGISTERS — `Running`, `CodeBytes`,
`Constants`, `IP`, `Base`, `Cells`, `Answer`, `Live` — are a second set that
`NestedRun` saves, invisible while only one execution runs at a time. With
eighteen marked and eight shared, main's List came back reading
`<fn MainHolds>`. Twenty-six now, about +7% on `Fib (27)`.

⚠️ **AN INITIALIZER RUNS ON ONE CARRIER, which is the hazard in the feature
rather than in a program.** `carrier var Live := True;` is nil on every carrier
but the one that loaded the unit, so a loop guarded by it runs no iterations and
REPORTS SUCCESS — the machine ran the work, printed nothing and answered 0.
[VAR-019] says so outright.

⚠️ **THE TREE WALKER REFUSES RATHER THAN CARRYING, by decision.** It keeps one
environment per `Interpreter`, and its own test blocks construct an Interpreter
INSIDE a running one, so module-level per-carrier state would have the inner
constructor clobber the outer's. Per-instance AND per-carrier is about
eighty-five sites in `LookupVariable` and the visitors, in the processor
everything else is measured against.

v0.8.0 also makes **the runtime declare its own blocking I/O** — eleven spans,
since a carrier inside `fgetc` reaches no safe point and a collector waiting for
it to park waits for ever. Four are deliberately not declared: `fault_report` is
a signal handler where a mutex is the deadlock `fflush` is already guarded
against, and three are program-ending paths.

⚠️ **AND `alg_carrier_blocking` HAD A DEADLOCK FROM THE DAY IT WAS WRITTEN.**
Leaving a span decrements `world_blocking` and then waits, without counting
itself as parked while waiting — so a collector already waiting on
`parked + blocking` waits for a thread that is itself waiting for it. Nothing
reached it because the only declarations were in a library's shims, whose
carrier never collects. A span is left on every way out, a raise included:
`AlgFrame` records the depth and `alg_raise` unwinds to it.

⚠️ **AND THE FIRST PROBE PASSED WITH THE DECLARATION SABOTAGED.** A 200-line file
never depends on it: the emitter puts a safe point at the top of every loop body,
so a program reading short lines parks there constantly. `carriers.sh` reads from
a FIFO whose writer sleeps three seconds, and a SECOND check covers the deadlock
because the first stays green with the unwind reverted.

v0.7.7 was **the binaries that ship can carry**, and nothing in the language
changed. v0.7.6 added the primitives and shipped binaries that could not use
them: `ALG_CARRIERS` was off in both builds, so `alg_carrier_blocking` was
absent from every installed `algc` and `algvm`. Both builds define it now and
link `-lpthread`.

⚠️ **AND `alg_carrier_enter` SUCCEEDED THERE, WHICH IS WORSE THAN MISSING.** It
sat outside the guard, so it handed out roster slots while `ALG_PER_CARRIER`
expanded to nothing — every carrier sharing one record, one arena bump, one
registry segment and one set of caches. The installed 0.7.6 `algc` answers
`entered as carrier 0` to this day. An API that reports success and silently
shares state is the worst shape an API can take.

⚠️ **CARRIERS ARE NOT A SWITCH ON THE MACHINE, for the reason foreign calls are
not — and that is a DIFFERENT question from libffi.** The compiler must build
from a C compiler and nothing else, so libffi is a dependency it cannot assume;
pthreads are POSIX and MinGW has them, so `--ffi` stays a switch and this does
not. `CARRIERS=0` opts out for a platform where the link fails, and a build
without carriers raises `Carriers are not available in this build.` by name
[INI-008] rather than answering wrongly. An emitted program wanting them adds
`-DALG_CARRIERS -lpthread`, as one wanting foreign calls adds
`-DALG_FFI -lffi -lm`.

⚠️ **NO GATE FOUND THIS AND THE INSTALLED BINARY DID, which is why `carriers.sh`
now asks by RESOLVING THE NAMES rather than reading the symbol table.** The
source was right, the build was right, fourteen gates were green, and the
artifact could not do the thing the release was about. The first version of the
new check used `nm` and reported all six primitives missing from an installed
`algc` that resolves them perfectly well — Homebrew strips, and `dlsym` reads
the dynamic exports rather than the table `nm` prints. **A release is what
ships, not what compiles**, and a check on the artifact is the only thing that
says so.

v0.7.6 was **the primitives a carrier needs**, and nothing in the language
changed. The core half of level 3: a carrier owns its record, its arena block,
its registry segment, its free lists, its text heap and its four caches, while
the arena's chunk list and the registry's segment list stay shared so the
collector walks every object once. `algol24-library` builds over
`alg_carrier_enter`, `alg_carrier_leave`, `alg_carrier_blocking` and the
interlocked three.

⚠️ **AND THE SURFACE IT BUILDS IS `Offload`, NOT `Carrier` — this file said
`Carrier` for several releases and was wrong about the name of the thing these
primitives exist for.** It is `Offload (Body) : Job` with `Job.Finished`,
`WaitFor` and `Failure`, plus `CarriersAvailable ()`, and `Offload` is an
**extension** [FUN-015] so `Mesh.Offload ().WaitFor (500)` chains. Joel named
it. Worth keeping right here, because the completion test for carriers is
stated in terms of it: not a count of primitives shipped, but that surface
working on a consumer's own pool.

⚠️ **THE LIBRARY MAKES A CARRIER AND THE CORE ACCEPTS ONE.**
`alg_carrier_enter` takes no thread: it registers the caller. Creating an
operating-system thread is something a shim can do, so the core must not; giving
that thread a record the collector can reach is something nobody else can, so
the core must. That is `PLAN-THREADS.md`'s rule, sharpened to *do what no one
else can and not what someone else can*.

⚠️ **SEGMENTED AND NOT PARTITIONED, which is what makes handover a non-question.**
A registry per CARRIER would change the invariant from "each object exactly
once" to "once per carrier", and then a carrier handing a value back is an
object one of them sweeps while the other holds it —
`spike/carriers/handover.c` reads `[1999999, 2000000]` for `[11, 22]` and is
silent about it in every configuration but `ALG_POISON=1`.

⚠️ **THE COST IS THE NUMBER OF DESCRIPTOR LOOKUPS A FUNCTION NEEDS, NOT THE
QUALIFIER.** Six separate thread-locals measured **+16%**; one record measured
nothing, because the compiler hoists one lookup per function. That decides every
shape here: the bump pair is a record reached once, a free list is a qualifier
read once.

⚠️ **A COLLECTION THAT FREES NOTHING PASSES EVERY CHECK, which is how the six
defects in the barrier hid.** Twenty stops freeing zero objects read as success
because the warm-up call's own safe points had swept the garbage first. Seven
defects in all: the seventh was a loop nested inside another, merged three
increments earlier, correct by scoping luck and invisible to fourteen gates.

⚠️ **`./carriers.sh` IS THE FOURTEENTH GATE**, bounded because a deadlock is this
subsystem's natural failure, and every one of its checks was seen red. Its first
two probes are C because there is no way to make a carrier from Algol-24 — that
is the library's to do. Its **third and fourth are Algol-24**, and they ask the
only question the first two cannot: whether the BINARY THAT SHIPS can reach the
primitives at all.

⚠️ **PARALLEL MARKING WAS NOT HERE; v0.8.10 HAS IT.** A collection marked on one carrier, so the
serial fraction is the whole mark rather than the mark divided by N — about 3.3x
against 3.9x at four carriers on `prism`'s profile. It needs no language change
and no library change, and the part that would help a live-heavy program is the
transitive closure, which wants a work deque rather than a partition.

v0.7.5 was **the machine collects on its own policy**, and nothing in the
demand from a project using it, and the measurement goes in the proposal. That
is the whole policy, and it replaces the sentence this file used to carry about
the language being done — which had to be rewritten at every release that
disproved it.

v0.7.5 is **the machine collects on its own policy**, and nothing in the
language changed. It stated one — `--collect N`, 2,000,000 instructions — and
ran a SECOND underneath it: `algvm` is a compiled Algol-24 program, so the
emitter's safe points fired inside it at `ALG_COLLECT_EVERY`'s 100,000 loop
iterations, four fifths of the machine's collections coming from the knob that
was not its own. `alg_own_collection` hands it over. `prism`'s world build goes
from 87.3 s to **57.7**, 14.4 fps to **19.7**, for 18% more peak.

⚠️ **`--collect 0` TURNS COLLECTION OFF NOW, AND HAD NOT FOR SEVERAL
RELEASES.** The note elsewhere in this file saying it *does not turn off the
collector that matters* was right and is now stale: the loop tick kept
collecting whatever the flag said. That is worth more than its documentation,
because `--collect 0` is the obvious way to ask whether the collector is
involved in a defect at all, and answering the wrong question cost exactly that
during the `DEF-42` hunt.

⚠️ **A KNOB WHOSE WHOLE RANGE MOVES THE NUMBER BY 7% IS A KNOB CONNECTED TO
NOTHING, and that should have been read as a finding.** `vm/run.a24`'s knee
table recorded 780 MB at 5,000,000 against 658 at 200,000 — a 25-fold change in
the interval — and was quoted for releases as the measurement that put the
default where it is. It measured the OTHER driver. One driver reads 242 MB
against 90 over the same range.

⚠️ **WHAT THE KNOB BUYS DEPENDS ON THE WORKLOAD, and a compile is the
favourable case.** It discards its ASTs and its strings; a program whose peak is
LIVE data does not answer the knob at all — the world build reads 319 MB at
2,000,000 and 358 at 500,000, flat to noisy while the time climbs 19%. An
instruction count cannot control a heap whose size is what the program holds,
which is `prism`'s argument for a rule measured against the live set and the
next thing to price.

⚠️ **THE TWO DRIVERS COVERED DIFFERENT WORK, which is why the hand-over is said
at the run rather than at start-up.** The loop tick is what collects while a
program is COMPILED, where the machine's instruction interval does not apply:
compiling `prism`'s engine peaks at 86 MB with it and 185 without. An explicit
`ALG_COLLECT_EVERY` still overrides everything, which keeps the interval sweep
working and the old profile one variable away.

v0.7.4 was **a pointer the runtime had stopped owning**, and nothing in the
language changed. `DEF-42` is fixed and **v0.7.3 named its cause wrong**: that
release closed it on a green run at one collection schedule, and the library
swept the schedule and found the fault intact with the default merely clear of
a failing band.

⚠️ **IT WAS A RAW POINTER COMPARED AFTER ITS OBJECT WAS REUSED, NOT A MISSED
MARK.** `closing_co` is an `ObjCoroutine *` compared by IDENTITY, and
`alg_coroutine_close` saves and restores it around the resume -- so a cleanup
that RAISES during a close jumps past the restore and leaves it naming a
coroutine that is over. The next coroutine at that address then answers
`closing_co == co` and its first `Yield` reports `A coroutine cannot yield
while closing.` about a close that finished before it existed. `obj_release`
forgets it now -- the rule the text cache already carried: ANY CACHE KEYED ON
AN ADDRESS MUST BE DROPPED WHEN THE BLOCK IS RELEASED.

⚠️ **MARKING WAS COMPLETE THE WHOLE TIME, and the argument that it was not is
worth keeping as good reasoning from a false premise.** Collecting at every
safe point failed while never collecting passed, which says the rate is
innocent and reachability is at fault; two sessions concluded marking from it.
What settled it was a checker asking, after marking and before sweeping,
whether any live container still names an unmarked object -- *complete*, across
sequences, cells and instances, on the failing run. A dangling pointer is
invisible to any marking check and `ALG_POISON=1` hides it perfectly, a
withheld body being unable to impersonate anything.

⚠️ **A DEFECT WHOSE SYMPTOM MOVES WITH THE SCHEDULE CANNOT BE CLOSED BY A
GREEN RUN AT ONE SCHEDULE.** The sweep that finds it is the sweep that has to
confirm it. That is the whole of why v0.7.3 was wrong, and it is a rule about
every timing-sensitive defect rather than about this one.

v0.7.3 was **the machine's two dispatch loops collect in the same places**, and
nothing in the language changed. It was reported as `DEF-42`'s fix and was not
one — v0.7.4 names the cause — and **this file's account of it was wrong on a
point of fact**, which v0.7.5 is what finally untangled.

⚠️ **THE C LOOP HAD A SAFE POINT ALL ALONG, and the sentence saying it had
none was false.** v0.7.2's `vm/dispatch.c` carries the machine's own
`COLLECT_EVERY` check at the instruction boundary. What it lacked was
`alg_safe_point ()` — the HOST's loop tick, which `CEmitter` puts at the top of
any compiled loop body and therefore in `Vm.a24`'s `RunLoop` but not in the C
rewrite of it. Those are two different drivers on two different schedules, and
confusing them is what made every account of this period hard to hold still.

⚠️ **SO `--collect 0` CHANGING NOTHING HAD A DIFFERENT REASON THAN THE ONE
RECORDED.** It was not that the machine's interval lived in a body the C loop
replaced — the C loop had it. It was that turning the machine's own driver off
left the HOST tick collecting, which is the same confusion one step along, and
v0.7.5 is where `--collect 0` finally means what it says.

⚠️ **WHAT FOUND THE PLACEMENT PROBLEM WAS A QUESTION: WHICH LOOP FAILS?** It
moved under observation — an `fprintf` in the release path changed which test
failed — and it resisted reduction, because cutting anything out changed the
schedule. `--algol-loop` passed and the C loop did not, and the difference was
one line. **Ask which of the two loops fails before instrumenting either**,
because the machine is the one program here with two implementations of the
same thing. That the answer pointed at a real difference and NOT at the defect
is the lesson: a true difference between two implementations is not thereby the
cause of the bug in front of you.

⚠️ **AND NOTHING HOLDS THE TWO LOOPS TO EACH OTHER, still.** `vm/conform.sh`
runs the corpus under the C loop alone, so this defect was the only thing that
ever compared them. `vm/dispatch.sh` fails if the generated loop has no safe
point, which catches the regression that happened and not the class.

v0.7.2 was **the defects annex is empty**, and nothing in the language changed.
Four were open and all four are closed: `Val` read `strtod`'s numbers rather
than the language's [RT-009]; a type deduced from an initializer was invisible
above its own declaration, so a correct program was refused [DCL-007],
[VAR-006]; a class declared in a BODY was unboxed on the machine and an
`alg_error` stub when compiled; and a boxed local, with a closure's array of
them, was never reclaimed. `conformance/0264`–`0266` are the cases and
`collector/flat-cells.a24` is the scale case.

⚠️ **A CELL IS AN `OBJ_CELL` NOW, AND THAT MOVED A FROZEN CONTRACT.** `cells`
in `AlgFunction` is an array of cell VALUES where it was an array of pointers to
values, which is the convention `vm/dispatch.c` reaches Algol-24 handlers
through — `vm/dispatch.sh` regenerates against it, and its own note that "the
breakage is a regeneration away" proved exactly right, handlers being called
with `NULL` for cells so that only the declarations changed. What the object
buys is everything else for free: the shadow stack already roots a frame's
locals, so `mark_value` reaches a cell and `obj_release` hands its body back by
size class, with no third root stack and no header trick.

⚠️ **CHANGING `alg_cell`'s SIGNATURE NEEDED A GENERATION TO CROSS, and the
normal reseed cannot do it.** The checked-in seed CALLS `alg_cell`, so the old
seed does not compile against the new runtime at all — the same hazard as
removing a runtime function in one generation, and worse in kind, because it is
a build failure in `bootstrap/` rather than a missing symbol. The way across is
to build generation 1 against the **old** runtime, emit generation 2 with it,
and compile that against the new one; the committed state is then consistent and
`fixedpoint.sh` reproduces it in one generation. Keep the old runtime aside
before starting, because `git checkout -- bootstrap/algol.c` takes every other
change to that file with it.

⚠️ **A LEAK LOOKED LIKE IT SURVIVED THE FIX AND HAD NOT, which is the trap
`flat-text` already names one scale down.** `flat-cells` read 3 MB at 20,000
rounds and 12 at 200,000, which reads as linear growth and is the arena warming
to its high-water mark; from 200,000 to 2,000,000 it does not move. So that case
takes TEN TIMES the scales the other two use, and the figure to compare is the
one after steady state rather than the first one measured.

⚠️ **`Val` IS THE SCANNER'S OWN NUMBER PARSER, and that is narrower than it
sounds.** `ScanNumber` reads a radix literal with `ScanRadix` and a plain
integer with `ToInteger`, and reaches `Val` ONLY where a point or an exponent
has already made the literal a Double — and `ScanDigits` drops `_` as it goes.
So the scanner sends well-formed decimal text and nothing else, which is what
made tightening the acceptance safe. Only the acceptance moved: a Double still
goes to `strtod`, because an Algol-24 rewrite got every literal form right and
read `1.0E300` back as `1.0000000000000002E300`.

v0.7.1 is **a caught name belongs to its arm**, and nothing in the language
changed — one thing it had never said now has an answer. An `except` arm's
variable was bound in the ENCLOSING scope by the tree walker, so it assigned
over a variable of that name, created one where there was none, and outlived
the arm; the machine and the C back end both scoped it. `conformance/0261` and
`0262` are the cases, and `algol24-library`'s L-9 is the report.

⚠️ **[STM-017] HAD THE ANSWER IN THE RULES ALREADY, which is why this needed no
adjudication.** Two handlers for one TYPE are refused and two for one NAME are
not [STM-023], so `on e : Alpha` beside `on e : Beta` is a legal program — and
an enclosing binding would make it one name declared three times in one scope,
which [VAR-007] refuses in every scope. Both rules stand only if each arm
scopes its own. When two processors disagree and the rule is silent, look for
the derivation before deciding: the report that brought this one offered it as
the core's judgment call and it was not one.

⚠️ **THE DAMAGE WAS A TYPE AND NOT A NAME, which is what made it worth a
release.** `on Count : String` over an `Integer` accumulator left it holding
`boom1` — the String assigned over the 0, after which `Count + 1` concatenated.
Nothing raised and nothing warned [VAR-006]. The bare `except` form bound the
raised value to a variable named **`Any`**, a type's name, for a form that
writes no variable at all.

⚠️ **AND THE FIX HAD TO MIRROR THE RESOLVER EXACTLY.** A name is bound to how
many scopes out it was found, so one extra scope in the interpreter that the
Resolver does not open reads every enclosing local one scope too near. Both
sides open exactly one per arm — `Resolver.VisitTryStmt` declares the binding
in it as `VisitForInStmt` does, and `Interpreter.Handle` defines it there — and
`ExceptHandler` carries the name's TOKEN so the Resolver has something to
declare, nil for the bare form that writes none.

v0.7.1 also gives **a coroutine as much stack as the main execution**, where it
had an eighth. A recursive walk ran 738 frames deep in the tree walker and 90
inside a coroutine, which is a megabyte against the eight the OS gives the main
thread — so code that worked ran out of stack on being MOVED inside a
`Coroutine`, which is the move level 1 asks for. `algol24-library`'s H-4.

⚠️ **EACH PLATFORM MATCHES ITS OWN MAIN THREAD, and that is what makes the
property portable where the figure is not.** macOS and Linux default `ulimit
-s` to 8 MB and a PE image reserves 1 MB, so `ALG_STACK_ROOM` is per platform
and [RT-037] promises "as much as the main execution" rather than a number.
Measured free on POSIX — ten thousand suspended coroutines read 440 MB either
way, interleaved, an untouched page never being committed — and NOT free on
Windows, where `coroutine_region_make` commits its whole region, so the figure
there bounds how many a program may have.

⚠️ **THE DEPTH IS INDEPENDENT OF `ulimit`, which is how H-4's cause was
established from outside.** The coroutine figure does not move when the process
stack is cut to an eighth while the main figure is linear in it and meets the
coroutine's exactly at a megabyte. The library measured that without reading
`algol.c` at all, which is the form of evidence that survives the constant
changing.

v0.7.1 also makes **a stack that runs out say so** instead of taking the
program's output with it. An overflow faults on the guard page, and stdout is
fully buffered once redirected, so a runaway recursion printed NOTHING a pipe
could see — not even lines completed long before. The tree walker and compiled
programs flush, report `Uncaught: The call stack overflowed.` and exit 70, which
is what the machine already said, so all three fail alike.

⚠️ **IT HID FROM THE ONE PLACE A PERSON WATCHES.** At a terminal stdout is
line-buffered, so the output survives and nothing looks wrong; every harness
redirects, so every harness saw a program that appeared never to start. The
same lesson is already written on `report_uncaught` for the ordinary uncaught
path — this is the signal path, which that one cannot reach.

⚠️ **THE FLUSH IS GUARDED BY A FLAG, because `fflush` IS NOT ASYNC-SIGNAL-SAFE
AND A HANG IS WORSE THAN SILENCE.** The deepest frame of a runaway recursion is
often the `WriteLn` that tips the stack over, and flushing a stream whose lock
the faulting code holds deadlocks inside the handler. `fault_in_stdio` is set
around the runtime's own stdout writes, the flush is attempted only where it is
clear, and the diagnostic goes out by `write` either way.

⚠️ **AND A SANITIZER'S HANDLER MUST NOT BE REPLACED.** `prism` builds this
runtime under UBSan and ASan, which install their own and report far more than
a sentence, so `fault_install` returns early under either — installing over
them would turn a diagnosed fault into `The program faulted.`

v0.7.1 also fixes **an arm reading the RAISING frame's captures** on the
machine. `Unwind` restored the chunk, the frame, the base and the stack depth
into the handler and not `Cells`, so an arm or a cleanup reading a captured
variable answered `Index N out of range 0..-1` — the empty list, wherever the
raising frame captured nothing. `TryCells` records them with the region now,
as `TryOf` and `TryBase` already did. `conformance/0263`,
`algol24-library`'s L-10.

⚠️ **THE FRAME TABLE COULD NOT ANSWER IT, which is the trap in the obvious
fix.** `FrameCells[FrameDepth]` is written where a frame CALLS, so a raise in
the same frame as its own `try` — which never called — would read whatever a
previous frame at that depth left there, turning a correct `Cells` into a wrong
one. The try record is the right home because it already carries everything
else needed to resume the handler's frame.

⚠️ **AND IT IS A FOUR-WAY PRODUCT, WITH NO COROUTINE IN IT.** A nested
subprogram that captures, a `try` inside it, a raise from a DEEPER frame, and
an arm that reads a capture — `conformance/0209` has the first two and raises
in the capturing frame, which is exactly the case that passes. So this was
reachable from ordinary code since long before coroutines existed, and was
found only because `threads.a24` closes a thread suspended inside `Sleep`,
several frames below the body. Reduced to twenty-three lines here; the
library could not get below one of its own units, having no access to this
source.

⚠️ **THE REPORT CALLED IT A VM-ONLY DEFECT IN A LIBRARY UNIT AND IT IS A VM
DEFECT FULL STOP.** Worth re-reducing a report against the machine's own
source before accepting where it says the fault lives — the library's eight
eliminations were all correct and all missed it, because every one of them
either raised in the capturing frame or had no capture to read.

⚠️ **A CLASS DECLARED IN A BODY IS A LOCAL, AND IT WAS THE FOURTH SITE TO
FORGET `OP_CELL`** — after the handler's variable, the `for … in` variable and
a nested subprogram's own name. The class stays where it was made and that
slot IS the local, exactly as a `var`'s value does, so in a boxing frame every
read of the name is an `OP_GET_BOX`: a raw `VmClass` answered
`Undefined property 'Held'`. The cell goes on AFTER the parent is attached,
because `OP_INHERIT` reads the class off the stack and a cell is not a class.
Found by running `algol24-library`'s own threads suite on the machine, which
declares a `Thread` subclass inside a test block that also declares nested
subprograms.

⚠️ **RUN A CONSUMER'S SUITE BEFORE CALLING A PAIRING GOOD.** The corpus,
`vm/conform.sh` and every other gate were green with this defect present; what
found it was `algvm --test threads.a24` against the library release being
pinned. Two of its thirty-three failed, and a third failure was the one the
report had already named. The library's own report said the unit was green on
two processors and named one VM defect; there were two.

⚠️ **AND `bootstrap/algc` CANNOT RUN THAT SUITE AT ALL WITHOUT `--ffi`.** Four
of the thirty-three answered
`Foreign calls are not available in this build` [INI-008] — which is the
default build, so reading those as failures of the library would be reading
this repository's own configuration. Build `--ffi` to test anything of theirs,
and rebuild plainly before `conform.sh`, which the note above about 0174, 0210
and 0225 already says.

⚠️ **THE C BACK END EMITS A STUB FOR THE SAME DECLARATION, which is `DEF-41`
and NOT a refusal.** A class declared in a body — boxing or not — compiles to
`alg_error("Undefined variable 'X'.")` at the construction. That is why
neither machine fix has a conformance case: *is the interpreter right?* — it
is, so the case belongs in `conformance/` and the back end failing it is a
compiler GAP, which `conform.sh` counts as a failure rather than a report. So
the case cannot be written until the emission exists, and `defects.sh` holds
the two processors that implement it to each other meanwhile.

v0.7.0 is **an execution of its own**: `Coroutine`, `Yield` and `Close`
[RT-037]–[RT-039], and a **lazy walk** over one [TYP-018]. The minor version
moves for the WALK rather than for the coroutines — `for … in` means something
new where the thing walked offers `Next` and `Current`, where three built-ins
only add names. A `Yield` may sit **several frames below** the `Resume`, in
subprograms that know nothing about coroutines, and the resume continues inside
the one that gave way with every intermediate local intact; that is what a
generator cannot do. This is **level 1 of three** in `PROPOSAL-THREADS.md`: the
scheduler is `algol24-library`'s over these primitives, and carriers are
designed, priced at +15% and not built. `conformance/0255`–`0260` are the
cases, `collector/flat-coroutines.a24` the scale case.

⚠️ **NOTHING RUNS IN PARALLEL, and that is the whole of why none of it costs a
program that does not use it.** One execution runs at a time and gives way
where the program says so. `finished/PROPOSAL-CONCURRENCY.md` is rejected and
replaced by the proposal above — its refusal of real threads was never
refuted, only deferred to the level that prices it.

v0.6.1 is **the pass between two that located said nothing**, and nothing in the
language changed — only what a refused program is told. A **resolution** error
prints [ERR-005]'s three-line excerpt now; the Resolver printed its message
alone for all of its refusals, which made resolution the only unlocated kind
here, with a parse error locating above it and a runtime error below it
[DEF-38]. And a duplicate name answers [VAR-007]'s own wording **in every
scope**: the top level did, a block, a body and a parameter list gave
`Already a variable with this name in this scope.` instead, naming neither the
identifier nor either declaration [DEF-39]. `algol24-library`'s L-8.

⚠️ **FOUR CASES IN THE CORPUS WERE EMPTY PROGRAMS, which is why neither
survived scrutiny and both survived every gate.** `refusals/0016`, `0017`,
`0022` and `0027` were one byte each, expecting `exit: 0` — all four resolution
errors, so none printed a diagnostic to compare against. A case that cannot
fail reads identically to a passing one in every report. They carry real
programs now, eleven recorded fixtures gained the excerpt they should always
have had, and `refusals/0204` covers the scope [VAR-007] had never been
measured in.

⚠️ **AND THE FIXTURES WERE RECORDED CORRECTLY, BY THE RULE THAT SAYS TO.**
*Copy the output rather than retyping it* appears throughout this file and is
right — it prevents a typo. It is worthless for checking a claim, and nothing
in the advice says which of the two you are doing. [ERR-005] stated the correct
answer in the authoritative place, twenty lines from fixtures that contradicted
it, both halves machine-readable, and no script read both. So the sentence
below about citations being the sharpest thing no script can check is **wrong
about which case is sharpest**: a rule quoting an exact diagnostic beside a
fixture recording a different one is sharper, both being machine-readable.

v0.6.0 is **a cleanup that runs on every way out, and a walk hands over a fresh
variable**, and the language gains **`finally`** [STM-025] — a keyword, which
is why the minor version moves. `algol24-library` asked for it and counted what
not having one costs them. A raise inside the cleanup REPLACES whatever was
leaving, and leaving a cleanup by `Exit`, `break`, `continue` or `goto` is
refused where it is written, as C# refuses it and Java does not. The `for … in`
variable is now the pass's own [DCL-008] where the counted `for` keeps one for
the whole loop — a divergence rather than a redefinition, the machine having
been the only processor that shared it. And **[STM-026]** says where a raise
reaches, which nothing said before: a member a processor invoked on the
program's behalf is an ordinary call, so the handler is the one written around
the expression that provoked it. `conformance/0250`–`0254` are the cases,
`refusals/0202`–`0203` the refusals. **This release is the first of a pair**:
0.7.0 is coroutines and the library's `threads.a24`, bottled together, and
`PLAN-THREADS.md` is the design both consumers signed off.

v0.5.7 is **a name is asked at a scope, and a shift is a shift**, and the
language gains **one more [ERR-010] warning** and nothing else. Eight reports
from `prism`, nine defects behind them, and the one report that was not a
defect is the one the warning exists for. A field lost to a visible UNIT's name
where a local and a file-scope `var` of that name already won [CLS-019]; a
nested subprogram's own parameter and local read and WROTE the enclosing
frame's cell of the same name, compiled and silently [FUN-009]; a type deduced
from an initializer did not cross a `uses`, and a local without a written type
was typed as the field it shadows [VAR-003]; a bare call reached a built-in
past a member of the receiver, three ways in three processors; three
diagnostics named the wrong culprit, a unit qualifier among them, which folds
[MOD-018]; and `<<`/`>>` cost a generic multiplication per bit shifted.
`conformance/0242`–`0249` are the cases.

v0.5.6 is **a nested name belongs to its body**, and nothing in the language
changed: the other half of 0.5.5's sentence. `CollectFunctions` claimed every
nested subprogram as one of its unit's declarations, so `VisibleSubprogram`
answered true for a name no caller can reach and a method lost its own bare
call [MOD-017] to an `alg_error` stub. The C back end alone, and a diagnostic
rather than a wrong answer. `conformance/0241` is the case.

v0.5.5 is **a body is a body**, and nothing in the language changed: three
defects `prism` found building its editor, each one something treating a place
declarations live as less than a body. A scope at a program's top level is a
capture site and neither back end knew it; a METHOD is an enclosure for the
purpose of qualifying a nested symbol, which is `EmitTest`'s own bug one body
along; and a subprogram no import makes visible typed a method's bare call,
where every processor had always resolved it correctly. The standing known
issue about a nested subprogram in a block calling a later sibling is closed
with them. `conformance/0238`–`0240` are the cases.

v0.5.4 is **a name is visible or it is not**, and nothing in the language
changed: four defects `prism` found building its GUI and its save file, and
three of them one mistake at different scopes. [CLS-019]'s step 3 is a visible
**variable** and two processors read it as any visible declaration, so a field
lost to an imported subprogram, a class or an enumeration's member — and the
WRITE went to the import, which left another unit unable to call its own
function. A `const` in a unit reached only through others refused an
assignment three files away, in all three processors. A class and another
unit's procedure of one name emitted C that would not build, at four sites
rather than the one reported. And a field holding a subprogram could not be
called compiled, by any spelling. `conformance/0234`–`0237` are the cases.

v0.5.3 is **a nested subprogram can call itself**, and nothing in the
language changed: two more defects `prism` found by porting itself, both in
the back ends. A recursive helper kept local to its function answered
`Undefined variable` on the machine and compiled where the tree walker ran it,
and a compiled `test` block left its locals registered as collector roots.
`conformance/0233` is the case; the root leak is gated by the runtime naming
any body that leaves one.

v0.5.2 is **five defects behind three reports**, all of them found by `prism`
porting itself and none of them a language change. Three were wrong ANSWERS
rather than refusals, which is the reason it is a release:
`conformance/0229`–`0232` are the cases, and each defect was sitting beside
another that no report mentioned. The notes are filed where their mechanisms
are — the two emitter ones under *Emitted C*, the machine ones in the VM
section beside the bugs they repeat.

v0.5.1 is **four bytes, where C keeps its floats** — `Buffer.PutSingle` and
`GetSingle`, and `Single` as a foreign type. The measured demand is `prism`, a
voxel engine over SDL 3 and OpenGL ES: binary32 assembled by hand costs 1052 ns
a value against 62, so a 20,000-vertex chunk went from about 170 ms to about
10. `finished/PROPOSAL-SINGLE.md` declined the *type* that proposal asked for
and took the *format*, and the review at the end of it is why.

v0.5.0 is **a compiled program as a file**, and the measured demand is the
clearest this policy has had: `shroom-slots` spends about **3.4 s** compiling the
Dew Drop Inn on a laptop and about **13 s** on a Pixel Fold, none of it in the
dispatch loop. `algvm --emit` writes the bytecode and `algvm` loads it in
**14 ms**. The language's own part of it is three members on a `Buffer` —
`Load`, `Save` and `GetText` — because bytes could be held and not stored.
`finished/PROPOSAL-BYTECODE-IMAGE.md`.

v0.2.0 is the **bytecode machine** — a third processor, `algvm`, beside the
interpreter and the compiled back end — with a **precise garbage collector**
under both of them. The language itself gained nothing and had five rules
*corrected*, every one of them found by building a third processor rather than
by reading: [CLS-004] (a constructor goes through selection), [CLS-005] (field
initializers are seeded chain-first before any constructor body), [CLS-010]
(`super` is not exempt), [CLS-012] and [VAL-014] (NaN is not ordered, and the
inclusive comparisons are no exception).

v0.2.1 adds the one thing a library needs to BE one: [MOD-002]'s third place,
so `uses graph;` reaches a library a package manager installed rather than only
one beside the program. Found by trying to write the formula that installs it.

⚠️ **THAT WAS HALF AN ANSWER UNTIL [FUN-017], and the other half was worked
around in packaging for four releases.** A unit that calls into C is most of
the library, and a bare name in an `in` clause went straight to `dlopen` — so
`uses graph;` resolved and the first foreign call failed, and the formula
papered over it by wrapping the binary in a script that set
`DYLD_LIBRARY_PATH`. A shim is now searched where its unit is, and the wrapper
no longer sets a loader path at all.

⚠️ **[MOD-002] is about the LOOKUP only, and [MOD-018] owns the rest.** A unit
name folds like any other identifier where the language decides anything with
it: two units whose names differ only in case are one name declared twice, and
the program is refused on every platform alike. Only whether `uses alpha;`
*finds* `Alpha.a24` is still the filesystem's.

⚠️ **macOS is the case-INSENSITIVE platform and Linux is the outlier**, which
is the opposite of the natural guess. Writing `unit.a24` beside `Unit.a24` on
APFS overwrites it — one file. So a two-unit case clash cannot even be written
in one directory here, which is why `conformance/modules/casea` and `caseb`
exist.

⚠️ **Folding the LOOKUP is now POSSIBLE and is still not done, which makes it a
decision rather than a limit.** It needed a directory listing the core did not
have; `Entries` is [RT-026]'s fifth built-in and the loader could fold every
stem it finds. It does not, because changing which file a program finds changes
what existing programs mean, and nobody has yet reported a `uses` that resolves
on one platform and fails on another — which is the measurement the policy
asks for. [MOD-018]'s own text says so now, and
`finished/PROPOSAL-DIRECTORY-LISTING.md` is the record.

What the language still does not have is a library written in Algol-24, which is
the whole of what *alpha* means here; nothing in the language is provisional.

Opened twice so far, both times by `algol24-library` as a user:

- **Extension functions** in v0.1.5 [FUN-015]. A top-level subprogram marked
  `extension` may *also* be called with method syntax on its first parameter, so
  `S.Trim ()` and `Trim (S)` are one call.
- **Bitwise operators, a precision for `Str`, and wider `Buffer` accessors** in
  v0.1.6 [EXP-023], [EXP-024], [RT-028], [RT-022].

⚠️ **An extension is permission, not a new kind of declaration.** It is an
ordinary top-level subprogram whose first parameter has a written type, and
every later pass treats it as one: a member of the name always wins at a call
[EXP-022], visibility is the file's own `uses` list and nothing wider
[MOD-015], and `extension` is a context-sensitive identifier rather than a
keyword [LEX-011].

⚠️ **THE `[WARN]`s ARE ALL IN `ERR-010`** and all checked against what
`algc` prints by `spec/spec.sh` — the lines compared **in order**. A warning
raised and not quoted there fails the run, so adding one means editing the
rule, a fixture and nothing else. Nothing in `compiler/*.a24` or `vm/*.a24`
raises any of them, which is checked by compiling both.

⚠️ **THE BARE-CALL ONE FOUND A LIVE ONE IN OUR OWN SOURCES ON ITS FIRST RUN, which is
the argument for it.** It reports a bare call inside a class reaching a visible
top-level subprogram where the class declares a member of that name [MOD-017] —
the rule's silent half, which `prism` met twice in two days. Compiling
`compiler/Main.a24` then raised it seven times: `CEmitter` declared a method
`AnyNamed` **byte-identical** to the one `ObjFunction` exports, and since
`CEmitter` imports `ObjFunction` the import had been answering all seven calls
and the method was dead code nobody knew about. Deleting the duplicate is what
keeps this file's claim that nothing in `compiler/*.a24` or `vm/*.a24` raises a
warning — a claim this gate checks by compiling all four roots.

⚠️ **THE FOURTH WARNING STILL DECLINES THE SAME QUESTION, and the reason
changed.** It used to say visibility was "a per-file question this pass does not
answer"; the checker has had `VisibleSubprograms` since 0.5.5, so it can. What
it still cannot do is MEASURE a member against `Overloads`, which holds
top-level names alone — so it leaves a name the class declares alone, and the
bare-call warning is what speaks about those calls instead.

⚠️ **TWO FIXTURES, because the LAST one is raised while EMITTING C.** An
interpreted run never reaches the C back end, so `spec/warning.a24` cannot
provoke it however it is written — `spec/warning-emitted.a24` is **compiled**
for that one, and `spec.sh` appends its warnings after the first fixture's.
Quote them in that order or the comparison fails on ordering alone.

⚠️ **A warning is the answer where a construct is LEGAL and carries a hidden
cost, and `conform.sh` is built for it.** `render()` drops `[WARN]` from BOTH
sides, because the front end is shared and the two processors raise a warning at
different moments — so a conformance case can exercise a warning but never see
it, and `spec.sh` is the only thing holding the wording. Without that, the
arity warning would have diverged every case with a wrong-count call in it,
`0049` among them.

- `spec/ALGOL-24.md` — **the authority.** Every rule is claimed by a case.
  The implementation is measured against it: where the two disagree,
  `spec/DEFECTS.md` names the defect and carries a program that reproduces it,
  and `spec/HISTORY.md` holds the closed divergences and settled questions.
- `compiler/*.a24` — the source. Scanner, Parser, Resolver, TypeChecker,
  tree-walking Interpreter, and the C back end.
- `bootstrap/` — the seed. `algol.c` / `algol.h` are the hand-written C runtime;
  **every other `.c`/`.h` is generated** from `compiler/*.a24` and is marked
  `/* Generated from Algol-24. Do not edit. */`. Edit the `.a24` and re-emit.
- `conformance/`, `refusals/`, `defects/` — the corpus. One question decides
  which directory a case belongs in: *is the interpreter right?*

  ⚠️ **Those three directories are GENERATED and git-ignored.** A case lives in
  `spec/ALGOL-24.md`, under the rule it pins, as a `##### conformance/NAME.a24`
  header followed by an ```` ```algol24 ```` block and a ```` ```console ````
  block holding `$ algc conformance/NAME.a24`, the expected output, and
  `exit: N` when it is not 0. `conform.sh` **deletes** `conformance/*.a24`,
  `*.out`, `*.args` and the `refusals/` equivalents and extracts them fresh —
  so a case written straight into the directory is a build artifact that the
  next run removes, and writing one there looked like the files being eaten by
  something. The point is that a case and the rule it demonstrates cannot
  drift: they are the same text.
- `RELEASES.md` — the cumulative release notes, newest first. What changed in
  each version and why, written for someone deciding whether to upgrade and for
  whoever maintains the website. **A release updates this**, and it quotes no
  counts for the reason nothing else here does.
- `finished/` — proposals and plans whose subject has been built. Each carries a
  header saying what it decided, when that landed, and **what remains open**,
  because several still carry live questions. A proposal that was refused or is
  still open stays in the root.
- `spec/DOCUMENTATION.md` — how `///` doc comments are written here.
- `examples/hello-scripts/` — a pie chart and Unicode text drawn into an SDL2
  window by an Algol-24 program.
- `packaging/` — the Homebrew formula and its CI.
- `vm/` — the bytecode VM, now started. `OpCode.a24`, `Chunk.a24` and
  `Vm.a24` hold 24 opcodes — constants, locals, globals, comparisons,
  arithmetic, jumps — enough for a `while` loop, at **13.1 M instr/s** over a
  realistic mix. 32 tests, agreeing byte for byte under both processors.
  Numbered as clox numbers them, so the book reads alongside the file. Run them
  with **`./test.sh vm/Vm.a24`**: `test.sh`'s default root is
  `compiler/Main.a24`, which does not import the VM, so **the VM's tests are
  not in the default run.**

  ⚠️ **A global is a SLOT, not a name — this departs from clox deliberately.**
  The Resolver binds every variable before emission, so a module-level one gets
  a fixed index and a subscript instead of clox's hash-per-access. Measured at
  **12.8 M instr/s against a local's 13.1**, so the definite-assignment check
  costs about 3%. Two consequences: an emitter needs a **pre-pass**, because a
  module-level subprogram may refer to a global declared *below* it; and the
  chunk still carries `GlobalNames`, read **only** to say which variable was
  `Undefined` — a declaration is what defines a global, so `var X;` is nil
  while a read from above its declaration raises.

  ⚠️ **`<=` and `>=` ARE opcodes, and spelling them as a negation was wrong
  about NaN.** `clox` emits `>=` as `OP_LESS` + `OP_NOT` and saves two numbers
  by it; every ordered comparison with NaN is false, so negating one answers
  **true** and `NaN <= 1.0` came out true where both other processors answer
  false. `OP_LESS_EQUAL` and `OP_GREATER_EQUAL` defer to the host's own
  operators, which is the rule the arithmetic already follows.

  ⚠️ **`<>` keeps its negation and is RIGHT to**, which is what makes the
  other two easy to get wrong by analogy. Equality is defined for NaN
  [VAL-011] — it is not equal to itself — so `OP_EQUAL` + `OP_NOT` answers
  true, which is what `NaN <> NaN` should say. Only the ORDERED pair breaks.

  ⚠️ **264 corpus programs could not catch it, and a library assertion
  could.** `AssertNear` guards itself with
  `not (Difference <= Tolerance)` — exactly the shape the negation inverts —
  so a NaN difference **passed** a test written to catch it, in four of
  `algol24-library`'s units at once. `conformance/0208` is the case now. The
  corpus had no program that compared a NaN at all.

  ⚠️ **`and` and `or` need no opcodes**, and must not get any. They yield an
  *operand* [EXP-010], which is exactly what a jump plus an `OP_POP` produces,
  and `OP_JUMP_IF_FALSE` deliberately does not pop so that the operand is still
  there. Truthiness is free for the same reason the arithmetic is: a guest value
  **is** a host value, so the host's own `not` decides it and the machine cannot
  hold a second opinion.

  ⚠️ **`IP := IP + ReadShort ()` is a bug, and it fails as a plausible wrong
  answer.** The left `IP` is read before `ReadShort` advances it past the two
  operand bytes, so the jump lands two bytes short — on the operand of whatever
  follows. Read the distance into a local first.

  ⚠️ **Assert `SP` after a run, not just the answer.** A backward jump landing
  early still computes the right result when the result is read from a local
  slot, while leaking a value per iteration — that passed 25 tests. A correct
  emitter leaves a balanced stack, and checking it is what catches the class.

  ⚠️ **Two things cost 3x each in a dispatch loop, both found by measuring.**
  A unit's bare STATEMENTS do not run under `--test` -- only a declaration's
  initializer does -- so the handler table is built by `BuildHandlers ()` and
  assigned in the `var`; a table half-built the other way fails as `Can only
  call functions and classes` at the first instruction. And reading the chunk
  through `Running.At (IP)` dispatches by method NAME through the runtime once
  per instruction: 5.2 M instr/s against **16.1 M** for the same loop reading a
  module-level Buffer lifted out of the chunk at `Run`.

  **`vm/run.a24` is a second binary, not a mode of `algc`** — it imports the
  compiler's front end rather than being imported into it, so `compiler/` is
  untouched and the VM stays out of the seed. `compiler/VmEmitter.a24` is the
  third back end, reached from there and **not** from `Main.a24`, which is why
  `fixedpoint.sh` never sees it. **`./vm/build.sh` is how it is built**, into
  `vm/algvm`.

  ⚠️ **Foreign calls are NOT a switch on the machine, and `algc`'s switch does
  not generalise to it.** A foreign call is a feature of the language
  [FUN-014], so `vm/build.sh` always passes `-DALG_FFI -lffi` and FAILS if it
  cannot, rather than producing a binary that answers `Foreign calls are not
  available in this build`. `algc` has the switch for a reason that does not
  apply here: the compiler must build from a C compiler and nothing else,
  because the only way into the language is a checked-in copy of its own
  output. The machine is built by someone who already has `algc` and is in no
  bootstrap path, so it carries the dependency.

  ⚠️ **One fixture therefore does not describe the machine, and the script says
  so rather than skipping it.** `conformance/0174`'s recorded output is a build
  WITHOUT libffi saying so at each call — `algc`'s default configuration
  [INI-008] — so `vm/conform.sh` compares that case against an `--ffi`
  interpreter it builds itself, and reports it on a line of its own. The
  fixture names itself: nothing but a no-foreign build prints that message, so
  the rule needs no list to maintain. Currently **259 identical to the fixture,
  1 identical to the FFI interpreter, 0 refused, 0 not applicable, 0
  diverged** — all 260 compared, none skipped.

  **`vm/conform.sh` is the third column** — the corpus on the machine, rendered
  exactly as `conform.sh` renders it, over **both** corpora. Currently **260
  identical, 0 refused by name, 0 not applicable, 0 diverged**: every case the
  corpus records, the machine answers as recorded. A refusal is work to do; a
  divergence is a bug, and refusing by name is what keeps the two apart — so
  the first refusal to reappear is the thing to look at.

  **`vm/REFERENCE.md` is the opcode reference, and `./vm/reference.sh` is what
  keeps it honest.** One uniform entry per opcode in the shape of the 1987 IBM
  Macro Assembler reference — Encoding, Stack, Operation, Satisfies, Raises,
  See also — written toward an assembly-like front end that would make the
  mnemonics user-facing syntax. **Every opcode has an entry**, grouped by what
  an instruction is for with an alphabetical index, and `./vm/reference.sh`
  holds every one of them to `OpCode.a24`. The count that used to stand in
  this sentence said 78 where the file carried 80 — the script prints the
  figure, having counted it.

  ⚠️ **EVERY ENTRY CARRIES ONE EXAMPLE, AND IT IS THE MACHINE'S OWN OUTPUT.**
  A whole program — not a fragment — and the window of `algvm --list` where
  that instruction appears. `vm/reference.sh` writes each program out, lists
  it, and requires the window back **contiguously and in order**, so eighty
  hand-copied disassemblies cannot quietly drift the first time the emitter
  changes. That is `conform.sh`'s bargain applied to a reference: the example
  and the thing it describes are one text.

  ⚠️ **`./vm/reference.sh --examples` REWRITES every window from live output**,
  keeping each one's shape — the same chunk, the same lines before and after —
  and finding the instruction by its own text first, its mnemonic second. It
  is what makes the check affordable: an emitter change moves most of the
  offsets at once, and a check whose repair is seventy-six hand edits is a
  check that gets deleted. `vm/dispatch.sh`'s generate/`--check` split, with
  the default the other way round.

  ⚠️ **A LEADING `== name ==` IS AN ASSERTION ABOUT WHICH CHUNK, not a line the
  window sits next to.** An example inside a subprogram names its chunk and
  then shows a window from the middle of it, so a literal contiguity test
  fails on exactly those five. The checker locates the header and confines the
  search to that chunk.

  ⚠️ **Four entries are NOT RUN and say so**, because the only program that
  reaches them declares three hundred globals: `OP_LONG` and the three long
  global forms. Same shape as the `variable-width` and `not-an-opcode`
  exemptions — a marker beside its reason, counted and named in the report
  rather than hidden.

  ⚠️ **The three `OP_SUBRANGE` at the head of every script are the machine
  registering the language's own subranges**, before a program's first
  statement. They are noise in every example but `OP_SUBRANGE`'s own, which is
  why no window opens on them — and why that one entry shows the FOURTH, the
  one a `type` declaration adds.

  ⚠️ **Two awk traps cost a round each here.** An apostrophe inside a
  single-quoted awk program closes the shell string, and the error arrives as
  `syntax error near unexpected token` pointing at a brace sixty lines away.
  And `close()` on a file read with `getline` REWINDS it, so reading the first
  line, closing, then looping read line one twice — every window came back
  with its first line doubled.

  ⚠️ **What no script can check is whether a sentence is TRUE, and the
  citations are the sharpest case.** The checker confirms a cited rule exists,
  not that it says what the entry claims — and five citations of `[EXP-020]`
  (operator overloading) were meant to be `[EXP-017]` (assignment is an
  expression), having been copied into four files before anything noticed. Read
  a citation in a comment as a pointer to check, never as a checked fact.

  ⚠️ **`OP_GET_MEMBER` and `OP_GET_FIELD` share ONE handler, and keeping both
  is a decision rather than a leftover.** They are one operation — a name from
  the constants, a value popped, whatever the shared `MemberOf` answers — and
  the difference is a CLASSIFICATION the emitter made: `OP_GET_FIELD` where it
  KNOWS the receiver's class (a field of `this`, or of a declared type) and
  `OP_GET_MEMBER` where the receiver is an arbitrary expression.

  That split is exactly the split between the member reads whose slot could be
  computed at emit time and the ones that cannot. A field read is **one Map
  lookup by folded name** where the field holds anything but nil and two where
  it holds nil, which is still the shape already optimised away for globals —
  a hash per access became a fixed index and a subscript, 12.8 against 13.1 M
  instr/s. A slot-indexed field read lands on `OP_GET_FIELD`, and collapsing
  the two would throw away the classification it needs.

  ⚠️ **The SECOND lookup is what tells a nil field from a name the class has
  not got, and dropping it raises on a perfectly good field.** `Map.Get`
  answers nil for a missing key and for a field seeded nil alike, so only a nil
  answer needs `Contains` — and `VmInstance` seeds every field of the chain
  present [CLS-006], which is what makes that question answerable at all.
  Removing the guard was seen to make `H.Empty` raise
  `Undefined property 'Empty'.`

  ⚠️ **`FindMethodFolded` and `HasPropertyFolded` exist because MemberOf folds
  ONCE and asks three questions.** Each call through the folding version would
  fold again — a string allocation per question, on the hottest path the
  machine has. The folding pair delegate to them, so the chain walk lives once.
  Worth **1.3–1.6% on the Inn** and nothing on `Fib`, which reads no fields;
  measured interleaved under the software renderer, because the effect is
  smaller than a real display's run-to-run variance.

  ⚠️ **It was `OP_PROPERTY`, and the name was wrong twice over.** It said the
  runtime's five properties and meant every member; and it sat one near-
  identical name from `OP_DECLARE_PROPERTY`, a pair that cost an afternoon when
  an emitter edit silently did not apply and emitted a valid opcode doing the
  wrong thing. An opcode's NUMBER is not interface but its MNEMONIC is, the
  more so with an assembly front end intended — so a misleading one is worth
  renaming while it is still cheap.

  ⚠️ **Four opcode doc comments had gone stale, and writing an entry from each
  is what found them.** `OP_CONSTANT` still said a chunk holds 256 constants
  and that a wider form would come "when a program needs it" — `OP_LONG` has
  existed for several increments; `OP_LIST` still quoted its 255-element cap;
  `OP_CLOSURE` still described its captures as bare slot numbers rather than
  flag-and-short descriptors; and `OP_RETURN` said it "stops the machine",
  which is only its floor-frame case. A fifth was a stray line: `OP_COUNT`'s
  one-line doc had been left stranded above `OP_CALL_NAMED` when that opcode
  was inserted below it.

  ⚠️ **The checker reads ONE row per entry, and that is the whole design.** The
  first bracketed row in an entry's fence carries the opcode's number, its
  operand letters and its byte count, all three compared against `OpCode.a24`
  and `OpShape`. Reading the letters from the whole row instead took the `b`
  and the `s` out of the words `5 bytes` and called every multi-operand opcode
  wrong.

  ⚠️ **It caught a stale number in its first run, in three files at once.**
  `OP_LONG`'s rationale said nineteen opcodes carry a constant index where
  twenty-four do, and the figure had been copied from `OpCode.a24` into
  `CLAUDE.md` and into the draft. No count belongs in that sentence; the
  argument for a prefix is that the number grows.

  ⚠️ **A section header is matched as a HEADER, not as a word that appears.** A
  loose substring match passed an entry whose `**Stack**` header had been
  mangled into prose, because the mangled line still contained the word — the
  one check of ten that did not go red when broken.

  ⚠️ **An opcode `OpShape` cannot describe must SAY so, and a name that is
  deliberately not an opcode must say that too.** `OP_CLOSURE` is variable-width
  and declares it in its fence, which exempts it from the shape comparison and
  lists it in the report rather than hiding it — dropping the marker is caught,
  and so is claiming it for an opcode whose shape is known. `OP_WIDE` is named
  in prose as a name that does not exist, and carries
  `<!-- reference.sh: not-an-opcode OP_WIDE -->` beside the sentence that needs
  it, so the exemption sits with its reason.

  ⚠️ **An opcode's NUMBER is not interface; its mnemonic is.** A script
  renumbers every opcode from its declaration order, so nothing may hard-code
  37 for `OP_LIST` — which the reference says outright, because an assembly
  front end would otherwise invite exactly that.

  ⚠️ **The STACK section is now THREE terms and two of them are measured.**
  `OpStack` declares `pops pushes needs` for every opcode, `vm/reference.sh`
  holds each entry to it, and `vm/Vm.a24` holds the declaration to a RUN — so
  an entry is two steps from something that executes. `pushes - pops` is what a
  run reveals; `needs` is what running one value shallower reveals, since `Pop`
  raises `The value stack underflowed.` and a peeking handler faults on a
  negative index instead.

  ⚠️ **`needs` exists because the two-term version was WRONG, and the probe
  that found it is the lesson.** Declaring `OP_DUP` as `1 2` instead of `0 1`
  passed both checks: the net is the same and it does fail at depth 0. So pops
  and "the depth required" are different questions — an instruction may READ
  the top without taking it, which is every assignment opcode [EXP-017] as well
  as `OP_DUP`.

  ⚠️ **All but ELEVEN opcodes are held to their declaration by a RUN, and the
  eleven are NAMED.** The gap is a declared `Unmeasurable` set compared
  against `OP_COUNT`, so an opcode added with neither a measurement nor a
  reason fails — and a name declared unmeasurable that IS measured fails too,
  since a stale exemption quietly shrinks what the test checks. Both
  directions were seen to go red before being trusted.

  The eleven, with their reasons: `OP_LOOP` and `OP_RETURN` do not come back;
  `OP_LONG` is a prefix, so measuring it measures what follows; `OP_RAISE`
  unwinds, so the SP afterwards is the handler's; `OP_THIS` reads below a base
  the floor frame has not got; and `OP_SET_FIELD`, `OP_GET_CELL`,
  `OP_SET_CELL`, `OP_INVOKE_NAMED`, `OP_INVOKE_EXT_NAMED` and `OP_SUPER` want a
  guest instance or a closure's cells — context the harness declines to build,
  because building it would make the measurement depend on the very opcodes it
  is measuring.

  ⚠️ **What made the other 36 reachable was PRIMING the stack with bytes, not
  a depth.** Most of them want something other than a number beneath them — a
  class, a collection, a cell, a defined global — so `MeasuredAfter` takes raw
  prime bytes and the caller says how deep they leave it. Every prime is
  two-byte pushes, which is what lets the depth probe drop the last one by
  dropping two bytes.

  ⚠️ **Three traps in the primes, each a real asymmetry rather than a slip.**
  The collection is the RIGHT operand of `in`, so it goes on top; `Length` the
  BUILT-IN takes text and answers
  `Length expects text; use .Length for a collection.`, where the property of
  that name answers a collection; and a one-element list has no index 1, which
  the Integer filler is.

  ⚠️ **`OP_PRINT` is measurable only because a test run SWALLOWS it.** `DoPrint`
  returns early under `TESTING`, which is what 0103 needs so a test body's
  output does not interleave with the report — and it is what lets the
  harness measure a printing instruction at all.

  ⚠️ **The SPLIT between pops and pushes is unobservable, and that is settled
  rather than assumed.** Popping a value and pushing two copies moves the stack
  exactly as reading it and pushing one does — checked with distinct sentinels,
  which showed slot 0 holding the same value either way. So the split says what
  the handler is written to mean and nothing can hold it to that; the
  difference and the depth are what the tests assert. `1 2 1` for `OP_DUP`
  still passes, and the doc comment says so.

  ⚠️ **Three traps in one small test, all of them in CLAUDE.md already.**
  `Set` takes a COLLECTION and not members, so `Set (A, B, C)` is
  `Expected 0 or 1 arguments but got 3.`; a one-character literal is a **Char**,
  which through v0.2.5 never equalled the String `Copy` answers, so a set of
  bare `'0'` matched nothing — **no longer so** [VAL-010]; and a second
  top-level `StackTerm` in `Vm.a24` clashed with the one
  in `OpCode.a24`, which is why both helpers live beside `OpStack`.

  ⚠️ **There is no `Split` built-in**, so `StackPart` cuts the terms out with
  `Pos` and `Copy` — and `Pos (Text, Part)` takes the text first.

  `Fib (27)` runs in **0.91 s on the VM against 6.24 s interpreted** — both
  native binaries, so that 6.9× is bytecode against an AST walk. It was 0.79 s
  before exceptions: the `try` around the dispatch loop costs about 15%.

  ⚠️ **FFI cost almost nothing, because the dynamic entry point is a
  BUILT-IN.** `Foreign` is one of [RT-001]'s thirty always-available names, so
  an `external` call needs no libffi of its own and no opcode: `VmFunction`
  carries Symbol, Library, Types and Returns, and `CallValue` hands those to
  the host's `Foreign` instead of entering a frame. That is the interpreter's
  own single line for it, so the machine's foreign call **is** the host's —
  including the message a build without libffi gives.

  ⚠️ **An external never reaches `EnterFrame`, so it checks its own count.**
  It has no bytecode to enter, and skipping the check let a wrong-arity call
  through to the foreign boundary.

  ⚠️ **`is Pointer` was a missing literal, not a missing feature.** The host
  answers `5 is Pointer` as false in every build, so the only thing wrong was
  that `pointer` was absent from `TESTABLE_TYPES` and from `TypeMatches`'s
  chain. A Pointer is only a *value* under `--ffi` [TYP-017]; the *test* is
  answerable always.

  ⚠️ **libffi IS here, and the note that said otherwise was wrong about both
  halves.** macOS ships it in the SDK: `-lffi` links against
  `MacOSX.sdk/usr/lib/libffi.tbd`, and the header is at
  `$(xcrun --show-sdk-path)/usr/include/ffi/ffi.h` — one directory down, which
  is why a bare `#include <ffi.h>` fails and `algol.c` writes
  `#include <ffi/ffi.h>` on Apple. `./bootstrap/build.sh --ffi` works as it
  stands. The claim had stood unchecked beside a note describing which cases an
  `--ffi` build fails, which cannot both be true; two minutes of `cc` settled
  it.

  ⚠️ **The machine's foreign path is VERIFIED, SDL included.** `algvm` built
  `--ffi` answers 0174 byte-identically to the interpreter, and a probe making
  real calls into `/opt/homebrew/lib/libSDL2.dylib` — `SDL_Init`,
  `SDL_CreateWindow` answering a Pointer, `SDL_GetNumVideoDisplays`,
  `SDL_DestroyWindow`, `SDL_Quit` — agrees line for line under
  `SDL_VIDEODRIVER=dummy`.

  ⚠️ **`in` takes a LITERAL, so a library path cannot be hoisted into a
  `const`.** `external 'SDL_Init' in SDL` is `Expect a library name after
  'in'`, which is why `hello.a24` repeats the dylib path at every declaration.

  ⚠️ **`'libm'` cannot be opened on macOS**, because libm is part of
  libSystem rather than a dylib of its own. 0174 expects that failure, so the
  case passes; a program wanting `pow` needs no library name at all.

  ⚠️ **A BARE LIBRARY NAME IS SEARCHED AND A PATH IS NOT** [FUN-017]. Beside
  the running binary, then `lib` beside it, then `bin/../share/algol24/lib`,
  then **the working directory** — the same places a unit is looked for
  [MOD-002], because a library's units and its shims are one install — and
  only then the operating system's own resolution. A name holding a separator
  is that exact file, so `in '/opt/homebrew/lib/libSDL2.dylib'` means what it
  always meant, and its failure names no place because none was tried.

  ⚠️ **THE WORKING DIRECTORY WAS MISSING UNTIL 0.4.1, AND ONLY LINUX COULD
  SHOW IT.** A unit is found there and its shim was not, so a program run from
  the directory holding both resolved the `uses` and failed its first foreign
  call — one place short of the half-measure [FUN-017] exists to end, which is
  the shape a library is DEVELOPED in. macOS and Windows search the current
  directory in their own loaders, so the OS step was already finding the file;
  Linux does not, and the library's whole suite failed at its first unit.
  `installed.sh` has the check and **it cannot go red on macOS** for exactly
  that reason — the same thing already true of its two Windows-only checks.

  ⚠️ **IT IS LAST OF OURS RATHER THAN SECOND**, where [MOD-002] puts it for a
  unit. Second would change which file an existing program opens; last can only
  turn a failure into a success. So a unit taken from the working directory may
  still pair with a shim from an install, which needs one name duplicated
  across both places to happen at all.

  ⚠️ **AN `--ffi` LINK MUST NOW PASS `-lm`, and that is deliberate rather than
  incidental.** A bare-named `external` resolves from the running program, so
  `external 'atan'` wants libm *in the process* — and on Linux it is a library
  of its own that nothing in the runtime called, so `--as-needed` dropped an
  unreferenced `-lm` and `ldd` showed libc alone. `algol.c` holds a reference
  under `ALG_FFI` so the dependency is real, which means a `-DALG_FFI` link
  without `-lm` now fails to link naming `atan` rather than running and
  answering `No foreign symbol`. Five link lines here pass it:
  `bootstrap/build.sh`, `vm/build.sh`, `installed.sh`, `vm/conform.sh` and the
  hello-scripts README. The default build is untouched, so
  `cc -std=c11 -O2 -o DIR/prog DIR/*.c` still needs nothing.

  ⚠️ **AND A SHIM LINKED *INTO* A PROGRAM NEEDS THE PROGRAM TO EXPORT ITS OWN
  SYMBOLS, which is the same lesson `vm/build.sh` already probes for.** No
  library name means the running program [FUN-014] — and an executable's own
  symbols do not enter the table a by-name lookup searches unless it was linked
  to export them. So a self-contained application builds and then answers
  `No foreign symbol` at its first call, on **Linux alone**: Mach-O needs
  nothing and PE wants `--export-all-symbols`. `-rdynamic` is the driver's
  spelling on ELF.

  ⚠️ **THERE IS NO RUNTIME ANSWER TO IT, which was measured rather than
  assumed.** `dlopen(NULL, RTLD_GLOBAL)` succeeds and `dlsym` on that handle
  still does not find the symbol, so the runtime cannot work around a link that
  did not export. Only the link can put a symbol in that table.

  ⚠️ **NOTHING HERE BUILT THAT SHAPE, which is why it was found downstream.**
  Every other check loads a shim from a FILE; a program that links its own C
  and resolves it from itself is what an application is, and
  `algol24-library`'s example app is one — `No foreign symbol
  'alg_random_seed'`, with a comment in its build script asserting ELF needed
  no flag and citing `vm/build.sh` while concluding the opposite.
  `installed.sh` has the check now, and it exercises **both** halves of
  [FUN-014]'s build requirement at once: the emitted program links `-lm` and
  calls a bare `external 'atan'` beside the linked-in shim.

  ⚠️ **A FILE-SCOPE POINTER COULD NOT HOLD THAT REFERENCE.** `double
  (*const anchor)(double) = atan;` is discarded under `-flto`: LTO sees the
  whole program, finds nothing that reads it, internalizes it and drops it, and
  `ldd` read libc alone a second time. The reference has to be an *access* —
  a `volatile` local initialized from `atan`, called once from
  `alg_set_arguments`, which every generated `main` calls first.

  ⚠️ **THE DIAGNOSTIC NAMES SHAPES AND NOT PATHS, and that is forced rather
  than terse.** The places come from the running binary's own location, so
  `vm/conform.sh` — which compares 0174 between an `--ffi` algc it builds in a
  work directory and the checked-in `algvm` — would read two different
  messages as a divergence where the two agree perfectly.

  ⚠️ **THE CORPUS CANNOT HOLD ANY OF IT**, because every conformance run is a
  build without libffi [INI-008], where no library is opened at all.
  `./installed.sh` is where the two checks live, and both were seen red: with
  the search skipped, `uses Probe;` resolves and the first foreign call fails,
  which is the half-measure the proposal predicted.

  ⚠️ **NO `ALGOL24_PATH`, and the reason is the language rather than taste.**
  There is no `GetEnv` built-in, so a variable the runtime honored for shared
  objects would be unreachable from the module loader in
  `compiler/Parser.a24` — one spelling meaning two different things for the
  two kinds of file. `finished/PROPOSAL-LIBRARY-PATH.md` offered it and its
  header records the refusal.

  ⚠️ **A bare name inside a method is a VARIABLE first and a member of `this`
  second — except that a BUILT-IN comes last.** The full order is **[CLS-019]**,
  pinned by `conformance/0213`: a local, a capture, a **visible variable**, a
  **field of the receiver**, then a built-in. A declared variable beats a field;
  a built-in loses to one, because a built-in is the only name in that list
  nobody wrote down in this program.

  ⚠️ **STEP 3 IS A `var` OR A `const` AND NOTHING WIDER, and both the tree
  walker and the machine read it as "any visible declaration".** A subprogram,
  a class and an enumeration's member are each a visible NAME and not one of
  them is a visible VARIABLE, so a field outranks all three exactly as it
  outranks a built-in. The C back end was the only processor right about it,
  and only because `Globals`/`GlobalsIn` hold `VarStmt` and `VarGroupStmt`
  names alone while `Declared`/`DeclaredIn` hold every kind — two tables where
  the other two had one. `prism`'s P-8, `conformance/0234`.

  ⚠️ **THE VALUE'S KIND CANNOT ANSWER IT, which is why this needed the
  Resolver.** `var F := Length;` is a variable holding a built-in and
  `var H := Hello;` one holding a subprogram, so testing what the lookup FOUND
  prefers the field in exactly the cases where step 3 should win. Only the
  DECLARATION's kind decides, which the environment does not carry — so
  `Resolver.GlobalVariables` answers it and `VariableExpr.FieldFirst` carries
  the answer to the interpreter on the node, beside `AssignExpr.Declared`,
  which is on a node for the same reason. `Found is Native` stays as its own
  test because a `Native` can only ever BE a built-in.

  ⚠️ **A UNIT NAME IS THE FIFTH KIND AND WAS THE LAST ONE MISSING, and the
  DOTTED spelling is where it shows.** `Bells.Length` inside a class with a
  field `Bells`, in a file that `uses bells`, read as the unit — so the field
  could be neither read nor called and no spelling could reach it. The ranking
  was already inconsistent, which is what settles it: a **local** of the name
  won, a **file-scope var** of the name won, and the field alone lost, in all
  three processors. An enum type and a singleton of the name already lost to a
  field, so this was one kind short rather than a new question.
  `prism`'s P-14 and P-21, `conformance/0243`.

  ⚠️ **ONE SITE FIXED ALL FOUR PASSES, because the decision is RECORDED ON THE
  NODE.** `Resolver.IsUnitQualifier` is the only thing that asks, and
  `VisitGetExpr`/`VisitSetExpr` write `TheExpr.Unit` — which the checker, the
  tree walker and both emitters read. Its doc comment already wrote the order
  out (local, then `Dottable`, then a unit); the field was the missing step.
  The Resolver has no class table, so `ClassFields` and `ClassParents` are
  collected on `CollectDottable`'s own walk and `CurrentFields` is the chain's
  union, saved and replaced around each class.

  ⚠️ **A SECOND CLASS OF ONE NAME DROPS BOTH ENTRIES, and that is the safe
  direction HERE and not elsewhere.** This table's only caller turns a
  qualifier into a field read, so claiming a field a class has not got sends a
  correct qualified name to a name that does not exist — where `Dottable` over-
  approximates safely because it only ever declines to qualify. Same table
  shape, opposite failure, so the two comments say opposite things on purpose.

  ⚠️ **A CALL RANKS THEM DIFFERENTLY FROM A READ, and conflating the two would
  have broken 0212.** A bare call reaches a visible top-level subprogram ahead
  of a member [MOD-017]; a bare READ is a field read, where that subprogram is
  no variable at all [CLS-019]. So `Resolver.ResolveBare` takes an `AsCallee`
  argument and `VisitCall` is the one caller that passes True — an argument
  rather than a flag, because a flag left set across an argument list is a
  rediscovery waiting to happen. On the machine the same split is two
  functions: `VariableSlot` for step 3 and `VisibleSlot` for what `BareSlot`
  needs, since narrowing the one in place left a perfectly good bare call
  unresolved.

  ⚠️ **AND THE CALL'S LAST STEP WAS THREE ANSWERS IN THREE PROCESSORS.** A
  built-in comes last for a call exactly as it does for a read — nobody wrote
  it down in this program — so a class declaring a method named `Length` must
  reach it by calling it, that being the only spelling a method of a built-in's
  name has. The tree walker answered the built-in, the machine answered the
  method, and the C back end answered whichever the COUNT suited: the built-in
  where it takes that many arguments and the method where it does not. At the
  matching count it was **silent** — `Str (5)` inside a class declaring `Str`
  printed `5` two ways and `<5>` the third. The fix is `ReceiverMember` (a
  member, where `ReceiverField` is the field alone [CLS-007]) reached through
  `BareIsCallee`, and a `Member` guard on `CEmitter`'s three built-in arms.
  `conformance/0245`.

  ⚠️ **`Round` IS NOT A BUILT-IN, and believing it was cost a round of
  wrong conclusions.** `prism` reported "a method named as a built-in is the
  built-in"; their `Round` is `algol24-library`'s own top-level function, so
  what they met was [MOD-017] working as written. The title named a real defect
  anyway — the one above — but the reproduction had to be rebuilt from a name
  the runtime actually answers. Check a name against [RT-001] before reasoning
  about it: `algc` on one line settles it.

  ⚠️ **THE WRITE IS WHERE IT DID DAMAGE, and the damage landed in another
  file.** A field named after an imported subprogram had its write go to the
  IMPORT, so constructing one instance left the exporting unit unable to call
  its own function — reported at that unit's own line, in a file nothing had
  touched. Where the name is a class, the class itself is overwritten and
  nothing constructs one afterwards. A wrong read is silent from inside the
  class, because the constructor's write and the method's read agree with each
  other; it shows only from outside, as a field that is forever nil.

  ⚠️ **A `const` IN A UNIT REACHED ONLY THROUGH OTHERS REFUSED AN ASSIGNMENT
  THREE FILES AWAY, in all three processors at once.**
  `Resolver.GlobalConstants` was ONE map for the whole program, keyed by bare
  folded name — where `Units` and `Extensions` sit in the same class and are
  **saved and replaced** around every `ModuleStmt` precisely so that
  qualification and extension visibility stay non-transitive [MOD-009]. Both
  carry doc comments saying so; the constants table had never been given the
  same treatment, so a field named after a constant it could not see was
  `Can't assign to constant 'Whole'.` `prism`'s P-9, `conformance/0234`.

  ⚠️ **ONLY THE WRITE, which is worth knowing before hunting the read.** All
  three processors answered the FIELD for a bare read of that same name — the
  refusal lives in `VisitAssignExpr` alone, and `IsConstant` is its only
  caller. So the symptom is a correct program refused rather than a wrong
  answer, which is the better half of the two.

  ⚠️ **THE TABLE IS FILLED BY A PRE-PASS, not in resolution order.** A class
  declared above a `var` still reaches it, so a running tally would make a
  field of that name win above the declaration and lose below it. `BindingsOf`
  walks a file's top-level statements, `PublicBindings` drops what the unit
  keeps `private` [MOD-007], and `ExportedBindings` records it per unit so a
  RE-import hands over what the first import did — which is `Exported`'s own
  shape for extensions, and for its reason.

  The interpreter looks the variable up and reaches for `this` when that
  *raises* (`ThisField`) — and, since this was fixed, **also when it succeeds
  with a `Native`**, which is the step the built-ins used to jump: they live in
  the environment every file encloses, so the lookup never failed and a class
  with a field named `Pos` answered `<fn Pos>` from inside its own method. If
  the field is missing too it re-raises the ORIGINAL undefined-variable message.
  The emitter decides it statically instead: not a local, not a capture, not a
  visible global, and a member of the class being compiled. `VisibleSlot` exists
  as a question separate from `BareSlot`'s answer because a field WRITE must put
  the receiver on the stack before the value, so it cannot be decided after the
  value is already there.

  ⚠️ **The built-in tiebreak must ask for a FIELD, not a member, and going
  through `Get` introduced a divergence.** `ObjInstance.Get` answers `ClassName`
  and a bound method as well, so routing it there made a bare name answer a
  *method* of that name — `99` interpreted where the machine answers the
  built-in's arity complaint. `GetField` is the narrow accessor and [CLS-007] is
  why: a bare name read without parentheses is a **field** read, so a method of
  the name is reached by `this.M` or by a call and never bare. A bare *call* is
  a different question entirely — [MOD-017].

  ⚠️ **`CEmitter` had the mirror-image bug and nobody had reported it.** It
  tested only for a LOCAL before answering a field, so a **visible global**
  named after a field read as the field inside the class's own methods — the one
  answer of the three that the C back end gave alone, for an imported global as
  well as its own. `VisibleGlobal` guards the write as well as the read: a write
  that disagreed with the read would be worse than either.

  ⚠️ **Methods matter more than fields here.** Of shroom-slots' 28 units, the
  field half unblocked 2 and the bare *method* call unblocked **18** — the
  library writes `while not AtEnd () do` inside a class constantly. Both are
  the same implicit `this`; only the opcode differs (`OP_GET_FIELD` against
  `OP_INVOKE`).

  ⚠️ **A nested subprogram has its OWN frame, so `this` is not one below its
  base — it is a CAPTURE.** A method whose body declares a nested subprogram
  boxes the receiver as a local named `this`, which is the whole of what makes
  it reachable: a capture is found by NAME among the enclosing locals, so
  `this` has to be one of them. `EmitReceiver` then emits `OP_THIS` in a method
  and `OP_GET_CELL` in a subprogram nested inside one, and `MemberOfReceiver`
  asks the two together — a field read, a field write, a bare method call and
  an explicit `this` all go through that one pair. This is what `CEmitter`
  already did for the same problem, and 0148 is the case.

  ⚠️ **A TEST BLOCK IS AN ENCLOSURE AND DID NOT SAY SO, which is the same
qualifier bug one place along.** `VisitFunctionStmt` sets `NestedIn` so a
nested subprogram's symbol is qualified by its parent's — but the test branch
calls `EmitTest` and returns, and `EmitTest` saves and restores a dozen pieces
of state without that one. So two test blocks each declaring a `Read` both
emitted `f_read`: `error: redefinition of 'f_read'`. The test's own
`t_<Unit>_<N>` is unique by construction and was sitting there as the
qualifier. `prism`'s P-3, `conformance/0232`.

⚠️ **`conform.sh` COULD ALWAYS HAVE CAUGHT THAT, and no case asked.** A case
whose console line reads `$ algc --test …` is emitted with
`--compile --test`, so the compiled test runner is gated — there was simply no
case with two test blocks declaring same-named nested subprograms. The
mechanism being present and unused is a different gap from a mechanism being
absent, and the cheaper one to close.

⚠️ **A `--test` CASE RECORDS THE `[INFO]` PREFIXES, which `render()` keeps.**
Transcribing a test report into the specification without them fails as
*the interpreter does not match the specification* — which is the right way
round for a bad fixture, and not a code failure. Copy the output rather than
retyping it.

⚠️ **A NESTED SUBPROGRAM IS HOISTED NOW, and until v0.5.3 neither emitter did
it — so one could not call ITSELF.** A top-level subprogram recurses because a
global is bound before any body runs; a nested one is a local, and both
emitters declared that local *after* compiling its body, so the name was in no
capture list and the recursive call answered `Undefined variable`. The fix is
to reserve the slot — a boxed nil — before the body, and write the closure
**into that same cell**, which is the shape the language already offered by
hand: assigning `Self := Down` through an outer local always worked, for
exactly this reason. `prism`'s P-4, `conformance/0233`.

⚠️ **THE C BACK END NEVER BOXED A NESTED NAME AT ALL, which is why no nested
name resolved there — not even a sibling's.** `CollectBindings` walked
`VarStmt`, `VarGroupStmt` and `ForInStmt` and never `FunctionStmt`, so the name
was not in `Boxed`, had no cell, and had nothing for a nested body to capture;
the reference became an `alg_error("Undefined variable …")` stub at emit time.
Adding it there plus `HoistCells` closed the self-call AND the sibling call in
both directions — which is what retired the known issue this file carried for
several releases.

⚠️ **HOISTING IS A PRE-PASS OR IT IS ONLY HALF OF IT.** Reserving each slot at
its own declaration fixes self-recursion and an EARLIER sibling, and leaves a
LATER one failing — which is what the machine did until `HoistNested` reserved
every direct declaration of a body before emitting any of them. `HoistCells`
was already that shape in the C back end, which is why one change there bought
all three directions at once.

⚠️ **AN EXTERNAL MUST BE EXCLUDED FROM BOTH, and including it broke a passing
case.** An external has no body in this language, so it can neither call
itself nor be reached from a sibling's body — and boxing its name left
`EmitForeign`'s own plain local beside a cell nobody filled, so
`conformance/0210` answered `Can only call functions and classes.` for a call
that works perfectly well. Second time in one session that adding a name to a
shared table surfaced in a case about an unrelated feature: run `conform.sh`
*before* believing a front-end change.

⚠️ **A nested subprogram's C SYMBOL was its bare name**, so two of one name
  in different parents emitted one function and the file did not compile:
  `error: redefinition of 'f_shared'`. `FunctionSymbol` qualifies a nested one
  by its parent's **symbol** rather than its parent's name, because a name is
  not unique — two overloads of one name each carry their signature, and a
  nested subprogram inside each would collide again.

  ⚠️ **The qualifier's ORDER is the whole of getting it right.** `NestedIn`
  must be this subprogram's symbol while its BODY is emitted and restored
  BEFORE its own prototype: left set, `FunctionSymbol` qualifies it by itself
  and the definition stops matching the closure that binds it. Set it before
  reading it and every nested subprogram is qualified by its own name instead.

  ⚠️ **A METHOD IS AN ENCLOSURE AND DID NOT SAY SO EITHER, which is P-3 one
  body along.** `EmitMethod` saves and restores a dozen pieces of state and
  never touched `NestedIn`, so two classes whose constructors each declared a
  `Heard` both emitted `f_heard`: `error: redefinition of 'f_heard'`, where
  both other processors run it. `MethodSymbol` carries the owner and the whole
  signature, so it is unique by construction and was sitting there — the same
  shape as the test block's own `t_<Unit>_<N>`. **Three bodies set this now**
  and the list is `VisitFunctionStmt`, `EmitTest` and `EmitMethod`; a fourth
  kind of body would need it too. `prism`'s P-12, `conformance/0240`.

  ⚠️ **AND THE QUALIFIER ALONE WAS NOT ENOUGH, because a method's symbol
  carries its CLASS and not its unit.** Two units may each declare a class of
  one name [MOD-016], so `m_reel_init_0` is the same string in both and the
  qualified nested names collided again — at the LINK this time rather than in
  one file: `duplicate symbol '_f_heard_in_m_reel_init_0'`. Found by auditing
  the fix rather than by a second report, and it fails identically in 0.5.4
  with the shorter name.

  ⚠️ **THE FIX IS THE LINKAGE, not a wider symbol, and `Exported` was being
  asked the wrong question.** `Prototype` chose `static` by
  `Exported (lexeme)` — which asks whether another UNIT may link to a
  top-level name — and a nested subprogram has no top-level name at all: it
  cannot be referenced from outside the body that declares it. So every nested
  subprogram in a unit got external linkage, where the root file's were static
  and could not collide. `NestedIn = ''` is the test, and it is the same
  question `FunctionSymbol` already asks to qualify the symbol. Methods were
  always `static`, which is why a same-named method in two units never
  collided and this looked like a nesting problem alone.

  ⚠️ **A nested `external` binds a LOCAL, like any other nested subprogram.**
  `EmitForeign` declared a global handle whatever the nesting, so the enclosing
  body looked for a local of the name, found none, and the generated C called
  `alg_error("Undefined variable 'Len'.")`. Its symbol needs no qualifying
  there: `EmitForeign` is reached before `VisitFunctionStmt` touches
  `NestedIn`, so it still sees the enclosing subprogram's qualifier.

  ⚠️ **A NESTED `external` is still an external, and the machine answered
  NIL.** `CallValue` asked `Callee is VmFunction`, where a subprogram declared
  inside another is a `VmClosure` **wrapping** one — so the foreign path was
  skipped, the machine entered a body an external has not got, and the call
  answered nil. Not an error: a wrong answer, which is the worst shape a
  foreign call can fail in. Unwrap the closure before asking.

  ⚠️ **AN OVERLOADED external gave the IDENTICAL nil, one level along, and the
  note above was not enough to prevent it.** The foreign check runs before
  every other kind of callee, so for an overload set it ran on the **SET** —
  which is no `VmFunction` however far you unwrap it — and selection happens
  *after* that point. `EnterFrame (Picked, …)` then entered a body an external
  has not got: `4 nil nil nil` where both other processors answer `4 3 5 5`.
  `CalledForeign` is the check as a function, asked once at the top and again
  on the candidate a set picked, so the two sites cannot drift. The lesson is
  that "unwrap the closure before asking" was a fix for one wrapper where the
  real rule is **ask of whatever will actually be entered**.
  `conformance/0230`.

  ⚠️ **IT WAS FOUND BY WRITING THE CASE FOR A DIFFERENT DEFECT, in another
  processor.** `conformance/0230` was written for the C back end's
  overload-set bug; `vm/conform.sh` put it in the FFI comparison group on its
  own and the machine went red immediately. A case written for one processor
  is a case all three must answer, which is the whole argument for the corpus
  being shared rather than per back end.

  ⚠️ **A HANDLER's variable is a local, so a boxing frame must BOX it.**
  `EmitHandlerArm` claimed the slot the raised value already occupies without
  the `OP_CELL` every other local-declaring site emits — so in a frame that
  declares a nested subprogram the handler's own first read answered
  `Undefined property 'Held'`, naming `VmCell`'s field at a program that has no
  such name. **Any `try` in such a frame was broken**, and the corpus of the day
  reach none of them. `conformance/0209` is the case.

  ⚠️ **A `for ... in` LOOP VARIABLE IS A LOCAL TOO, and it was the THIRD site
  to forget `OP_CELL`.** The desugaring claims three locals — the materialized
  sequence, the index, and the variable — and emitted the unconditional
  `OP_NIL` for the last without the `if Boxing then Into.Emit (OP_CELL)` every
  other local-declaring site has. In a boxing frame **every local read is an
  `OP_GET_BOX`**, so the slot holding a raw value answered
  `Undefined property 'Held'` the moment the loop BODY mentioned the variable.
  `prism`'s P-2, `conformance/0231`.

  ⚠️ **THE LOOP'S OWN MACHINERY IS WHY IT WENT UNNOTICED.** The condition, the
  per-iteration assignment and the step all read those slots with explicit
  `OP_GET_LOCAL`/`OP_SET_LOCAL`, so the loop RAN correctly and only a body
  reference failed. A site that reads its own state by slot rather than by
  name cannot discover that the name is broken.

  ⚠️ **BOTH HALVES OF THAT FIX ARE LOAD-BEARING, measured by breaking one.**
  `OP_CELL` alone is not enough: the per-pass write must store a **cell**, or
  the first pass puts a raw value over the one the declaration made and undoes
  the boxing. A machine built with the cell and without that goes red on the
  case's first line. The two internal slots stay RAW deliberately — their names
  hold spaces, so no program can write one and no nested subprogram can capture
  one.

  ⚠️ **THAT WRITE WAS `OP_SET_BOX` AND IS NOW `OP_CELL` + `OP_SET_LOCAL`, the
  same pair used the other way round.** Writing INTO the standing cell kept the
  boxing and made every pass share one variable, so a subprogram made on one
  pass read whatever the LAST pass left — `13 23 33` where both other
  processors answer `11 22 33`. A **fresh cell per pass** is what makes the
  `for … in` variable the pass's own [DCL-008], because a capture takes
  whichever cell the slot holds at the moment the closure is made. P-2's fix
  was to keep the cell; this one is to replace it. `conformance/0253`.

  ⚠️ **It costs about 10% on a loop that does nothing and NOTHING on a real
  program**, which is the shape of a per-iteration allocation. Four million
  passes of `Total := Total + Each` in a boxing frame read 4.76 s against 5.26
  interleaved; the machine hosting the whole compiler reads **6.47 s either
  way**. Only a boxing frame pays at all — nothing in a plain frame can
  capture, so one slot written per pass is unobservable there and the emitter
  still does it.

  ⚠️ **THE REPORT'S DIAGNOSIS WAS WRONG WHERE ITS DATA WAS RIGHT, and that is
  worth reading for.** P-2 was filed as *a captured variable lost by a loop
  over its Map whose body indexes the Map*. The Map is irrelevant — a List and
  a String fail identically, the String saying
  `Only instances have properties.` because a Char has no `.Held` either — the
  indexing is irrelevant, and no captured variable is lost. Every bullet in
  the report was a true observation; the sentence drawn from them was not.
  Re-narrow a report before believing its title, and *my* first narrowing was
  wrong too: a probe piped through `head -1` hid a failure that happened
  after the program had printed.

  ⚠️ **`DeclaresNested` walked the handler ARM rather than its BODY**, which
  made the walk it already had useless. An arm is not a statement — it carries
  a `Name` and a `Body` — so no kind matched and it answered False for every
  handler there is; a nested subprogram declared inside an arm then sat in an
  unboxed frame and capturing the handler's variable reported
  `Undefined variable 'e'`. The existing note below says a missing statement
  kind is a wrong answer; so is a present one handed the wrong node.

  ⚠️ **`DeclaresNested` missing a statement kind is a WRONG ANSWER, not a
  refusal.** It decides whether a body boxes its locals, and it did not walk a
  `try` — so a nested subprogram inside one captured locals nobody had boxed,
  read whatever was in the slot, and a program that raises nothing took its
  handler. A counted `for` is a `WhileStmt` with an `Increment`, which is why
  that one was covered by accident. `LabelStmt` wraps what it labels, so
  missing it would miss everything under a label.

  ⚠️ **A PARENT's field initializers have to run too.** An instance already
  has every inherited field *present*, because `VmInstance` walks the chain for
  the names — what was missing was the value, so an inherited field read as
  nil. Parent first, so a subclass's initializer still wins by running after.
  Invisible until implicit `this` made the bare read reachable.

  ⚠️ **A refusal is only ever first in line.** Of the 7 corpus cases blocked on
  `A reference to 'X'`, implicit `this` fixed **2**; the other 5 wanted
  properties, `Elements` [TYP-011], `Compare` [VAL-014] and operator
  overloading — each of which is now implemented, and each of which was its own
  increment. Measure what a refusal is actually hiding before sizing the work
  behind it: one refusal's wording covered four unrelated features.

  ⚠️ **Refuse the PROTOCOL, not the shape.** Refusing iteration for every
  instance broke 0032, where an instance with no `Elements` must raise
  `Can only iterate a collection or a String.` — a fault in the program, not a
  gap in the machine. The refusal is conditional on the class declaring the
  protocol.

  ⚠️ **A limit must be phrased as a REFUSAL or `vm/conform.sh` calls it a
  divergence.** `EmitConstant`'s 256-constant cap raised a plain error, so a
  program the machine simply cannot hold looked like a wrong answer. The script
  sorts the two by the words `is not supported by the bytecode back end yet`.

  ⚠️ **ALL 28 shroom-slots units now compile and run**, and `verify.a24` — the
  phase-one gate that recomputes the slot math against the Unity export's
  recorded figures — answers **59 lines byte-identical to the interpreter** at
  **6.7×** its speed (11.97 s against 80.68 s). That matches `Fib`'s 6.9×, so
  the microbenchmark was not flattering the machine.

  ⚠️ **A method table holds a LIST per name, and nothing gathers it.** Two
  methods of a name are an overload set [FUN-013]; emitting `OP_METHOD` for
  each is what builds it, because `AddMethod` appends. The emitter needed only
  to stop refusing.

  ⚠️ **Each selection pass runs the WHOLE inheritance chain before the next
  begins** [EXP-014]. An exact match on a parent must beat a widened match on
  the child, or adding an overload to a subclass silently captures calls the
  parent was answering exactly — so it is pass-major over the chain, never
  class-major. And a failed match must **fall through** to the superclass
  rather than return, or a class declaring `Take (String)` hides an inherited
  `Take (Integer)` entirely. `ObjClass.Fitting` records having made that
  mistake; this mirrors the fix rather than rediscovering it.

  ⚠️ **The member tables must be keyed `unit:class`, and bare keying cost an
  afternoon.** shroom-slots declares a `Reel` in `walk` and another in `reels`,
  so one bare-keyed `CLASS_FIELDS` entry kept whichever was surveyed last and a
  field of the other read as an undefined name. The symptom appeared only when
  compiling `inn.a24`, which reaches both — every unit alone was fine, and so
  was every import of `inn` alone. **What found it was instrumenting the
  refusal** to print the unit and class; what hid it for twenty minutes was
  `grep` being case-sensitive where the language is not, so searching `Shown`
  missed nothing and searching the right file never happened.

  ⚠️ **A CONSTRUCTOR is held to its declared parameter types, and all three
  processors used to agree that it was not.** [CLS-004] said construction
  *checks its arity*, where a constructor is a member and a method overloads on
  the whole signature [FUN-013] — so the narrow sentence was an incomplete rule
  rather than a different one. The leniency was one thing in each processor: the
  interpreter fell through to `FindMethod` after `FindOverload` declined, the
  compiled back end passed `strict = false` at `algol.c`'s one `find_method`
  call for `Init` where an invoke and a `super` call pass `true`, and the
  machine carried an `ENTERING_INIT` flag put there deliberately to match the
  other two. Three identical wrong answers are no divergence, which is why
  nothing caught it — not the corpus, not the differential habit.
  `conformance/0204` is the case now.

  ⚠️ **An unchecked parameter is where a WRONG ANNOTATION lives, and the
  compiler's own source had one.** `compiler/Expr.a24` declared
  `LiteralExpr.Value : Expr` for a field holding a literal's *value* — an
  Integer, a String, a Boolean — and a gradually typed language has no other
  place a written type is inert enough to hide that. Fix the mis-declaration
  **before** making the check strict, or the change bricks the bootstrap.

  ⚠️ **A SYNTHESIZED arity-0 constructor HID the inherited one, and that one
  decision was three bugs.** The emitter gives a class with no constructor an
  `Init` that runs the field initializers — so a subclass declaring none got an
  arity-0 `Init` of its own, which (1) made `K ('s')` where the parent takes an
  Integer answer `Expected 0 arguments but got 1.` instead of naming the
  selection failure, because selection walked the chain and the fallback did
  not, and (2) meant the subclass's OWN field initializers never ran when the
  inherited constructor did — `K` with a field of its own read **nil** where
  both other processors read its initializer. The third was `super.Init`
  entering the parent's `Init`, which re-ran the parent chain's initializers:
  twice per instance, against [CLS-005].

  ⚠️ **The fix is a second entry point, `CTOR_BODY`, and the reason is
  ordering.** A constructor's body is emitted twice — as `Init`, with the field
  prologue ahead of it, and as `'ctor body'`, a method name holding a **space**
  that no program can write. A subclass declaring no constructor then gets one
  forwarding `Init` **per inherited signature**: its own chain's initializers,
  parent-first, then an `OP_INVOKE` of `'ctor body'`. Nothing else keeps the
  order the language needs — every field in the chain seeded before any
  constructor body — which is what lets a parent's constructor call an
  overridden method or read a subclass's field. `super.Init` reaches
  `'ctor body'` for the same reason.

  ⚠️ **`super` ACROSS A `uses` recursed until the stack overflowed, and the
  fix is to resolve the parent the way a bare name is resolved.** The super
  site asked `Script.QualifiedSlot (unit, Bare)`, which **allocates** when the
  key is absent — and a class in another unit is keyed `unit:name`, so a root
  file's `:b` matched nothing, a fresh and forever undefined global was
  claimed, and `super.Tag ()` called itself. `EmitInheritance` had always used
  `BareSlot` for the same name, which is why `class D (B)` worked while
  `super.M ()` inside it did not. `ClassSlotFrom` is the non-emitting version
  of the question, and a parent it cannot resolve is now refused by name.
  Pre-existing, and invisible to 262 corpus cases: the corpus has inheritance
  cases and module cases and had none of their **product** — the same gap that
  hid five bugs earlier in this work. `conformance/0206` is the case.

  ⚠️ **A MISSING MEMBER ON A SUPERCLASS answers `Undefined property 'X'.`,
  and the question was never about `Init`.** `super.Init` where the parent
  declares no constructor said three different things in three processors — and
  so did `super.Anything` the parent does not declare, which is what the
  divergence actually was. [CLS-010] is unqualified, so the rule had the answer
  all along: a name the parent chain does not declare is a member the class
  does not have. Each processor was wrong its own way, and none was a majority
  to defer to: `Only instances have properties.` interpreted (true of nothing —
  the receiver IS an instance and the fault is the name), `Undefined method on
  the superclass.` compiled (naming neither member nor class), and on the
  machine a **fabricated `<fn M>`** for a read plus a selection failure for a
  call. `conformance/0207` is the case.

  ⚠️ **The machine checks that in `DoSuper`, not at the call, because
  `super.M` is a VALUE** [FUN-011]. Binding one for a member nothing declares
  answered `<fn Missing>` — a wrong answer rather than a wrong message — and
  deferring the check to the call would have left that read intact.

  ⚠️ **`CTOR_BODY` moved to `vm/OpCode.a24` for the message's sake.** It is
  emitter-to-machine contract like an opcode's number, and the machine needs
  the name in order NOT to print it: `super.Init` reaches that entry, so the
  fault reported straight from the constant read `Undefined property
  'ctor body'.` for a parent that merely declares no constructor.
  `ReportedMember` answers the name a program could have written.

  ⚠️ **A VARIADIC constructor was the one subprogram in the language that did
  not gather**, in the interpreter and the compiled back end both. The same
  signature on a method and on a top-level function absorbed. Three separate
  places had to learn that a class absorbs too: `ObjClass.Absorbs` and
  `ObjClass.Variadic` (a class is not an `ObjFunction`, and the interpreter
  counts arguments before `ObjFunction.Call` ever reaches its `Absorb`), and
  `should_absorb` at `algol.c`'s construction site. A variadic mismatch is a
  **selection** failure and not a count [FUN-005, 0158] — the element type
  replaces the arity check and is stricter than it — so the split a plain call
  makes is mirrored rather than reinvented.

  ⚠️ **An `Exit` inside a CONSTRUCTOR answers the instance, not its own
  value.** `ObjFunction.Call` answers `this` on the Return path *and* on
  falling off the end, so both other processors do it and it is the language
  rather than one of them — though [CLS-004] does not say so. Emitting the
  value instead made `Atlas (S, Folder)` answer nil the moment its early
  `Exit` was taken, and the failure surfaced two calls later as
  `Undefined property 'Ready'` on a nil receiver. The value is still evaluated
  and dropped, because the interpreter evaluates it into the `Return` it raises.

  ⚠️ **The VM and the interpreter now produce IDENTICAL output on the Dew Drop
  Inn**, modulo the randomly-chosen barmaid — 32 lines, both stopping in the
  same place for the same reason.

  ⚠️ **That place is a bug in shroom-slots, not in the machine.**
  `inn.a24:422` declares `var PX := Edge;` and `chrome.a24:37` declares
  `function Px (N, Wide)`. Identifiers fold [SRC-011], so `PX` **is** `Px`, and
  `Px (14, Wide)` at `inn.a24:446` calls an Integer. Both processors say so.
  Renaming the local is the fix; it is used at 463 and 466 only.

  ⚠️ **`Can only call functions and classes.` is the wording**, and the
  machine had invented `Can only call a subprogram.` `conformance/0070`
  compares the real one but is refused for `ObjectStmt`, so the difference was
  latent until the Inn raised it and the two processors printed different text
  for one fault. A message no case reaches is still a divergence.

  ⚠️ **A LOCAL slot widens by the same prefix, and `OpShape` now has `l` for
  it.** Third instance of the one-byte operand, after globals and constants.
  The invariant that makes one flag sound is **at most one widenable operand
  per opcode**, and there is a test for it — `OP_CLOSURE` is the one that could
  break it, carrying an index *and* a slot per capture, so its capture slots
  stay narrow and a closure inside a subprogram of more than 256 locals is
  refused by name instead.

  ⚠️ **`NameOfType` answering 'Any' for a type it does not know is a silent
  selection failure.** `Pointer` was missing, so every Pointer reported `Any`,
  satisfied no declared type, and `Screen.DrawOnto (Tex : Pointer)` failed to
  select — reported as a selection failure, which names the call and not the
  cause even now that it names the call at all. The same omission had already
  cost `is Pointer`. A
  type missing from that chain cannot be refused, only mis-answered.

  ⚠️ **`bootstrap/algc` built `--ffi` FAILS the conformance cases that**
  **record a build without libffi**, rightly: 0174, 0210 and 0225. Rebuild
  plainly before trusting `conform.sh` — failures like these appeared that way and
  were the build, not the code. `vm/conform.sh` builds its own `--ffi` algc in
  its work directory for exactly this reason, so running it leaves no trap.

  ⚠️ **Rebuilding `bootstrap/algc` while a comparison is RUNNING invalidates
  it.** A harness that shells out to `algc` picks up whichever binary is on
  disk at the moment it spawns, so a rebuild part way through means the first
  half of a run and the second half used different compilers — and the failures
  that appear look like findings. Copy the binary somewhere stable and point the
  run at the copy.

  ⚠️ **A constant index widens by a PREFIX, not by a long form per opcode.**
  Most opcodes carry an index into the constants, so a long form each would be
  that many numbers, names, handlers and chances to miss one. **No count
  belongs in that sentence** — it said nineteen in three files while the figure
  had grown to twenty-four, which is the whole argument for the prefix making
  itself felt.
  `OP_LONG` precedes an instruction and widens its index — the JVM's `wide`,
  and it covers an opcode added later for free. Measured free on the narrow
  path: Fib (27) interleaved against the prior commit reads 0.98–0.99 s both
  ways.

  ⚠️ **It is `OP_LONG`, not `OP_WIDE`, because `OP_WIDEN` already exists** and
  widens a *value* to a declared type. Two opcodes a letter apart meaning
  unrelated things is a misreading waiting to happen — and it happened to me
  inside ten minutes, grepping a disassembly for the prefix and matching the
  other one.

  ⚠️ **The machine clears the wide flag on the first index READ; the
  disassembler cannot.** `ReadIndex` consults a flag, so it does not care where
  in the operands the index sits — which matters because `OP_BUILTIN` carries
  it first and `OP_OVERLOADS` carries it second. A disassembler has to know
  *which* operand it is, so `OpShape` tells `i` from `b`: an index from a mere
  byte. Widening "the first operand" would have rendered `OP_OVERLOADS`
  wrongly and put every later offset out.

  ⚠️ **Two prefixed instructions in a row is the case that catches a stale
  flag.** Clearing at the end of the instruction instead of at the read leaves
  the second one reading a byte where a short was written, and everything after
  it drifts. There is a test for exactly that pair.

  ⚠️ **A global slot is a SHORT where it has to be, and the cap was never the
  interesting part.** One byte addresses 256 globals; shroom-slots and its
  library declare about **1,700** names between them, so `OP_GET_GLOBAL_LONG`,
  `OP_DEFINE_GLOBAL_LONG` and `OP_SET_GLOBAL_LONG` take a short and the emitter
  picks the narrow form when the slot fits. That is `clox`'s split for its
  constants, kept for its reason: a global read is in the dispatch loop.
  Measured at **no cost** — Fib (27) is 0.96 s against 0.95 s before.

  ⚠️ **The 256-CONSTANT cap was waste, not a limit.** `AddConstant` appended
  without interning, so 400 globals each initialised to `7` took 400 constant
  slots and the chunk ran out. Interning primitives fixed it with no wide form
  needed. **The type is compared before the value**, because `1` and `1.0`
  compare equal and render differently — interning on equality alone would
  print the wrong one. An OBJECT is never interned: two subprogram bodies that
  compare equal are still two subprograms.

  ⚠️ **Two operand bytes are not one operand, so an opcode has a SHAPE.**
  `OpShape` answers one letter per operand — `b` a byte, `s` a short — and
  `OpOperands` is derived from it rather than listed beside it. A count could
  not describe `OP_EXTEND` once its slot went wide, because it carries a byte
  and a short *together*; the old count-plus-is-it-a-jump pair had already
  rendered `OP_INVOKE 5 1` as `OP_INVOKE 1281`.

  ⚠️ **What the REAL program wants is two features, and the corpus never said
  so.** With the cap gone, all 28 shroom-slots units compile past it, and what
  they stop on is: **20 units** on a bare field read inside a method (implicit
  `this`) and **8** on `external` (SDL). The corpus ranked implicit `this` at 7
  cases among 33 refusals and said nothing about the FFI. Point `algvm` at the
  program before choosing the next increment.

  ⚠️ **A global slot must mean the same thing in every chunk of one program.**
  A table per chunk let a subprogram resolve its own name to slot 0 of its own
  table where the caller had it in slot 2 of the script's, so recursion read
  the wrong variable and answered 28 where 55 was right. Every global resolves
  against the outermost chunk.

  ⚠️ **Only a name the pre-pass CLAIMED may be emitted as a global.** Resolving
  every unknown name to a fresh slot turned a built-in into `Undefined variable
  'Str'` — a wrong answer where a refusal was wanted. Built-ins, captures and
  overload sets are each refused by name now, which is why the refused count
  went *up* while divergences went to zero.

  ⚠️ **`STACK_ROOM` is derived from `FRAME_ROOM`, as clox derives it.** With the
  two equal, runaway recursion overflowed the *value* stack first and said so —
  true, but about the wrong thing.

  ⚠️ **A built-in is called by NAME, and every arm ends in the host's own.**
  `OP_BUILTIN` carries the name's constant index and an argument count, and
  `DoBuiltin` dispatches on both — because six built-ins are variadic. That
  keeps the interpreter's guarantee for a third processor: `Length` on the
  machine **is** host `Length`, rather than a second one that must agree
  forever.

  ⚠️ **`ParamCount` and `ParamStr` are the exception and cannot be forwarded.**
  The host's answer is about the *process*, which is the driver, not the program
  being run — so the machine keeps its own `Arguments` and the driver calls
  `SetArguments`. The interpreter has the identical split with its own
  `ProgramArguments`, which is the thing to copy rather than rediscover.

  ⚠️ **A collection literal is read off the stack by INDEX, not popped.**
  Popping reverses the elements, and a reversed list literal reads as a parser
  bug rather than as a back-end one.

  ⚠️ **A dynamic member name cannot be reached from Algol-24**, so `is`,
  properties, built-ins and method invocation are each a chain with the name
  written as a literal in every arm — the same shape four times. The emitter
  refuses any name the chain lacks, so a gap is work to do rather than a wrong
  answer. Methods and built-ins key on the **name and the count**, because one
  name means different things at different arities: `Append` with one argument
  is a Buffer's, with none a TextFile's.

  ⚠️ **Absorption is the THIRD pass, and the pass ORDER is the rule.** Exact,
  then widening, then gathering — so "a fixed-arity signature beats a variadic
  one" is written nowhere [EXP-014] and needs no code of its own. Putting
  gathering anywhere but last makes a gathering candidate declared first win
  calls a fixed one answered exactly.

  ⚠️ **Gathering belongs in `EnterFrame`, not at the call sites.** Every way
  into a frame then absorbs on the same terms — a plain call, a method, a
  constructor and a selected overload — and 0158 exercises all four.

  ⚠️ **`Fits` must be asked before gathering, and comparing COUNTS is not
  enough.** `Total ('a', [1, 2, 3])` has the right count and passes the list;
  `Total ('a', 1)` has the right count too and still has to gather, because the
  Integer does not fit `List`. A count test alone silently binds the Integer to
  the list parameter.

  ⚠️ **A variadic mismatch is a SELECTION failure, not a count.** The element
  type *replaces* the arity check and is stricter than it, so
  `Total ('a', 1, 2, 'red')` fails because `'red'` is not an Integer — not
  because there are four arguments. `Expected 2 arguments but got 4.` is the
  plausible wrong answer, and 0158 compares the text.

  ⚠️ **Whether a parameter absorbs goes through `CanonicalType`**, not through
  a raw string compare. All three back ends used to test the written spelling
  against `'List'` exactly, so `list of Integer` did not absorb — a defect
  against [TYP-002], since a type is written as an identifier and folds like
  any other name. Fixed rather than matched; see the type-name note below.

  ⚠️ **The name-clash trap bit again, and it cost 76 divergences.** A
  top-level `Absorbs` and `SignatureOf` in `vm/Vm.a24` collided with
  `ObjFunction.Absorbs` and `Resolver.SignatureOf` — both **methods called
  bare from inside their own class** — and the whole corpus broke at once in
  cases with no variadic in them. What found it was this emitter's own new
  diagnostic, `Undefined variable 'SignatureOf'. Unit 'Vm' exports it; this
  file has no 'uses' for it`, naming the colliding unit outright. Run the clash
  check *before* adding a top-level name to `vm/*.a24`, not after.

  **`Fits` and `FitsAt` collide the same way and measure clean**, which is
  recorded so neither gets "fixed" on suspicion: `ObjFunction` has methods of
  both names and calls them bare, yet overload selection through `algvm`
  answers correctly — a `Char` argument takes the `Char` overload and a
  `String` the `String` one. Not every collision breaks; the ones that do break
  loudly and nowhere near themselves.

  ⚠️ **An extension is decided at the CALL, on the receiver's VALUE.** A
  member wins [EXP-022] and only the running receiver can say whether there is
  one, so `OP_INVOKE_EXT` carries the name, the argument count *and* the
  extension's slot and chooses at run time — the type system is gradual, so
  `X.Size ()` may be a method on one value and an extension on the next. The
  Resolver's `Extension` field says **could**, not does. `RespondsTo` is the
  choice, and it mirrors the interpreter's `Responds` rather than improving on
  it: a String answers only to `Length`, a number only to `ToString`, a Char to
  **nothing** — which is what lets an extension take one.

  ⚠️ **A host object cannot be asked whether it responds, so it is asked by
  name.** The interpreter can `try Obj.Get (Name)` and catch; the machine
  cannot, because a dynamic member name is unreachable from Algol-24. It checks
  `HOST_METHODS` — the same list `OP_INVOKE` dispatches against, so the two
  cannot drift — plus the runtime's five properties.

  ⚠️ **`S.Trim` without parentheses is a VALUE** [FUN-011], so `OP_EXTEND`
  pushes a `VmExtension` holding the receiver, and `OP_CALL` unpacks it. The
  receiver is held rather than re-evaluated because it is evaluated **once**
  whichever step answers — 0190 counts the calls to prove it. Unpacking at the
  call and not at `OP_EXTEND` is forced: only the call knows how many arguments
  were written.

  ⚠️ **`Prepend` must be given the receiver, not read it off the stack.** The
  two callers keep it in different places — `OP_INVOKE_EXT` has it in the
  callee's slot, a bound extension carries it *inside* the value sitting there.
  Taking it from the stack read the `VmExtension` itself as the receiver, and
  the extension then asked a function for its `Length`.

  ⚠️ **`extension` needs nothing at the declaration.** It is permission, not a
  kind of declaration, so dropping the refusal in `EmitFunction` was the whole
  of that half — the Parser has already refused it on a method, a constructor,
  a property and a nested subprogram.

  ⚠️ **Two byte operands are not a 16-bit operand, and `--list` conflated
  them.** A jump's pair is one distance; `OP_INVOKE`'s is a name index beside a
  count. Rendering every pair as `hi * 256 + lo` printed `OP_INVOKE 5 1` as
  `OP_INVOKE 1281`, so `OpReadsShort` now tells them apart. `OP_CLOSURE` was
  worse: `OpOperands` answers 0 for it because it is **variable-width** (a
  constant, a capture count, then one slot per capture), and its doc claimed
  `run.a24` special-cased it when `run.a24` did not — so every offset after a
  nested subprogram was fiction.

  ⚠️ **A member call is an EXPRESSION, even when it reads like a procedure.**
  Treating `Sort`, `Clear` and `Remove` as void and pushing nil was right for
  most and wrong for the ones with something to say — `Remove` answers the
  value removed from a Map and a Boolean from a Set [COL-011]. Every arm pushes
  the call's result.

  ⚠️ **Classes are `VmClass`/`VmInstance`, and a member read is ONE path.**
  Fields, `ClassName`, methods and the runtime's five properties are all
  answered by `MemberOf`, in that order — a class declaring `Length` shadows
  the runtime's property, which is the asymmetry [CLS-007] rests on, and
  `ClassName` answers **ahead of** a field of that name [CLS-008].

  ⚠️ **Widening is an opcode and it has five contexts, not one.** A
  declaration, an assignment, a **parameter**, a **declared return type** and a
  **field** — each is an assignment context [VAL-001], and 0140 names all five.
  Missing any of them is a quietly wrong number rather than a failure. A
  subrange annotation is refused, because its bounds live in the compiler's
  table and a chunk cannot reach them.

  ⚠️ **Overload selection is at the CALL, on the argument values** [FUN-013] —
  two passes, EXACT then WIDENING, candidates in declaration order so a tie
  goes to the one written first. The interpreter's third pass, ABSORBING, is
  for a **variadic** candidate, which the emitter refuses instead — two passes
  would otherwise pick a wrong candidate silently.

  ⚠️ **A subprogram carries its parameter types only so a set can select**, and
  they arrive **resolved**: a subrange is recorded as the type it constrains,
  because the subrange table is the compiler's and not a chunk's. With the
  types missing every candidate accepted everything and the first always won —
  which looks exactly like a selection bug rather than a missing field.

  ⚠️ **A `LabelStmt` WRAPS the statement it labels** — `Inner` — rather than
  preceding it. Emitting nothing for the label emitted nothing for the loop
  too, so `Outer: for ...` compiled to **no bytecode at all** and the whole
  loop silently vanished.

  ⚠️ **`break` and `continue` must close what they jump out of — both kinds.**
  Locals declared since the loop opened need an `OP_POP` each, *and* every
  `try` opened inside it needs an `OP_UNTRY`: the jump skips the one the `try`
  would have run, so the handler stack keeps an entry whose frame and stack
  depths are stale and the **next** raise unwinds to it. The corpus passed
  before that fix by luck.

  ⚠️ **`continue` lands on the INCREMENT, not the condition.** One target
  serves both loop forms — a counted `for` runs its step and falls into the
  backward jump, a `while` has no step and falls straight into it — which is
  also why `continue` needs no backward jump of its own.

  ⚠️ **Closures BOX rather than closing over stack slots**, which is what
  `CEmitter` already does for the same problem — so there is no open-upvalue
  list and nothing to close. A subprogram that declares a nested one boxes
  **every** local, conservatively, because working out exactly which are
  captured needs a free-variable analysis and boxing too many costs only an
  indirection. Capture-by-reference, outliving the call, and a fresh set per
  call [FUN-009, FUN-010] all fall out of the cell being heap-allocated.
  **One level of nesting**; two would need a capture to come from a capture,
  which is the distinction clox draws with its is-local flag.

  ⚠️ **Closures were ONE corpus case.** Measure the refusal list before
  choosing what to build: overloads are 8 cases, private members 5, nested
  `uses` 5. The biggest remaining *piece of work* was nearly the smallest gain.

  ⚠️ **`is` and `as` are not the same rule, in two places.** `nil` has **no
  type**, so `nil is X` is false for every X — but a *cast* passes nil, by
  [VAR-005]. And `is Any` is **false** for everything, where `as Any` always
  passes: `Any` is the absence of a written type rather than a type a value can
  be tested against. Both were true-for-everything first, and both are
  one-line differences in two handlers that look like they should agree.

  ⚠️ **`5 is Dog` answers false, not an error.** A type name the machine cannot
  test is the *emitter's* job to refuse; a declared class the value simply
  isn't is a fair question with a boring answer. Raising on it reported a gap
  that was not there.

  ⚠️ **Exceptions are a handler stack, not `setjmp`.** `OP_TRY` records where
  to resume **and the call depth and stack depth** it was opened at, so a raise
  several frames down puts all three back before the handler runs. A raise does
  **not** travel as a host exception, because a raised value may be any value
  and a host exception carries a String.

  ⚠️ **One `try` wraps the whole dispatch loop**, which is what makes a runtime
  error catchable [STM-020] — a host error arrives as a String and becomes a
  raise of it. One try for the run rather than one per instruction, and it
  still costs about 15%.

  ⚠️ **`except` arms are ordered MOST DERIVED FIRST by the emitter**, because
  they compile to a chain of type tests that runs in order — so the order *is*
  the selection rule [STM-018]. The catch-all is keyed `'default'` by the
  Parser and always goes last.

  ⚠️ **Three places where writing or reading does less than it looks.** Writing
  to a global does **not** bind it — only a declaration does [0044]. An
  instance is **closed**: writing an undeclared field raises rather than
  creating one [0169]. And `as` is a **check**, not a conversion — dropping it
  silently made `'text' as Integer` answer `'text'`.

  ⚠️ **A SELECTION FAILURE NAMES WHAT WAS CALLED, and the sentence that named
  nothing is gone.** `No matching signature for function.` was of no use to
  generic code reading it, which is what `algol24-library` asked to have fixed.
  It is now `No matching signature for <what was called>.` — a subprogram or a
  class by its own name, a method as `Class.Member` — and **where the name is
  unambiguous the counts are reported instead** [EXP-014]. That removes the
  asymmetry this note used to describe: a method answered a selection failure
  for a wrong count where a subprogram's and a constructor's reported the
  counts, so one fault read two ways. All five reports in `0049` are still
  compared.

  ⚠️ **A BUILT-IN SHARING THE NAME MAKES THE COUNT AMBIGUOUS**, however few
  declarations there are. One `Length (A, B)` beside the built-in answers both
  1 and 2 arguments [RT-027], so `Expected 2 arguments but got 3.` would name a
  count as the only one accepted while `Length ('abc')` plainly works.
  `ObjOverloads.Fallback` being non-nil is what withholds the counts.

  ⚠️ **A CONSTRUCTOR names the class ALONE**, because `Init` is not a name a
  call site writes — a construction is `C (...)`. The compiled back end
  answered `Holder.Init` from one of the several routes into a constructor's
  selection while the other two answered `Holder`, so the rule lives in the
  reporter (`NoMatch`, `no_match`, `NoMatchFor`) rather than at the call sites.

  ⚠️ **The machine counts a class's OWN constructors, not the chain's.** The
  emitter gives a class with none a synthesized arity-0 `Init` and a subclass
  declaring none a forwarder *per inherited signature*, so the chain holds the
  same signatures twice and `class AlsoBare (Bare)` looked like two candidates
  — ambiguous, where both other processors reported the counts. A method wants
  the chain (`CandidateCount`); a constructor wants `OwnCandidates`.

  ⚠️ **`on E : Any` MATCHES NOTHING, and it reads as a catch-all.** `Any` is the
  absence of a written type rather than a type a value can be tested against,
  so `X is Any` is false for everything [VAL-005] and the arm never selects —
  a raise flies straight past it. `on e : String` is what the machine's own
  handlers use and is complete there: a host error is a String, and a guest
  raise no handler took arrives as one too, its value in `PENDING_VALUE`.

  ⚠️ **BOTH DRIVERS CARRIED AN `on e : Any` ARM THIS NOTE CALLED HARMLESS, and
  it was hiding a wrong report.** A value whose `ToString` raises escaped the
  tree walker as a non-String, flew past the arm that looked like it covered
  that, and `algc` printed `Uncaught: Raised instance` — its own private class —
  where both other processors named the value. The arms are gone, and
  `UncaughtText` and the machine's `EscapedText` render before the driver is
  reached. A dead arm is a claim that a case is handled.

  ⚠️ **`TypeMatches` TAKES A FOLDED NAME, and two `ToLower` calls inside it
  hide that.** The subrange lookup and the singleton recursion fold their own
  argument; every comparison after them is against a lowercase literal. Handing
  it the written `Integer` made `TypeOf (5).Accepts (5)` answer false — and
  false for everything else too, which looks like a missing feature rather than
  a missing fold.

  ⚠️ **A RAISE INSIDE A NESTED RUN HAS TO RESTORE THE MACHINE, and for the
  machine's whole life it did not.** `NestedRun` sets `StopDepth` and used to
  put it back only on the way out, so a selection failure or a property guard
  skipped the restore — and the program then gave every right answer and died
  at its **last statement** with `Index -1 out of range`, which is `FrameOf[-1]`
  after the floor test `FrameDepth = StopDepth` compared 0 against the stale 1.
  Reachable through `Invoke` from the day it was written; `New` reached it the
  same way. It is a **`finally`** now [STM-025] rather than a handler that
  restored and re-raised beside a second copy for the normal path — and the
  handler was `on E : String`, so a raise of anything else flew past it and
  skipped the restore after all.

  ⚠️ **AND THAT WAS HALF THE STORY: A HANDLER BELOW THE FLOOR WAS TAKEN, WHICH
  NO CLEANUP CAN FIX, because control never LEAVES.** `StopDepth` bounds
  returns and nothing bounded raises, so a `try` written around the expression
  that provoked a protocol call was still a candidate from inside that call —
  and `Unwind` took it, leaving `FrameDepth` below the floor with the nested
  loop running the program and the outer loop suspended inside the host
  operation. No host exception travels, so `NestedRun`'s cleanup never runs,
  `finally` or not. **What the program saw depended on what it did NEXT**,
  which is the worst property a defect can have: the rest of it running in the
  nested loop and dying at the script's own return with `Index -1 out of
  range`, or a LATER protocol call returning at the stale floor, its value
  handed back as the first operation's answer and the protected statements
  **resuming** after the handler had already run. Both arms of one `try` ran
  and the exit status was 0. `Unwind` declines at the floor now, leaving the
  record for whoever is entitled to it: the raise escapes as a host exception,
  the `finally` puts the machine back, and the raise goes on from the host
  operation where that handler is an ordinary candidate in its own frame.
  [STM-026], `conformance/0254`.

  ⚠️ **IT IS EVERY CLASS PROTOCOL AND NOT A REFLECTION CORNER**, which is what
  makes the silent half serious: the twelve overloaded operators, `ToString`
  [CLS-009], `Compare` [VAL-014], `Elements` [TYP-011], `Get`/`Put` [COL-003],
  `Next` [TYP-018], a property method, `New`/`Invoke`/`Member` and a
  singleton's `Init` — about twenty-five `CallNested` sites. **Both other
  processors are immune for a structural reason**: they are recursive host
  evaluators, so a protocol call is an ordinary host call and a guest raise
  unwinds the host stack through it for free. Only the machine has an explicit
  frame stack, so only the machine has to say what a handler below the floor
  means.

  ⚠️ **THE VALUE NEEDS A CARRIER, and without one the WRONG HANDLER selects.**
  A host exception carries a String, so a declined raise of `Fault ('why')`
  would reach the handler that does take it as the text `Fault instance` and
  `on e : Fault` would stop matching. `PENDING_VALUE`/`PENDING_SET` carry it
  beside the String — armed in `DoRaise`, read where `RunLoop` re-enters
  `Unwind`, and **cleared only where a handler is found**, so a raise declined
  at several floors in turn keeps its value for each level out. Seen to fail:
  with the carrier ignored, a two-floor case prints
  `arrived as a STRING, losing its type: Fault instance`.

  ⚠️ **A PROGRAM'S OWN RAISE CANNOT REACH THE NEW BRANCH**, which is what
  bounds the risk of it: `StopDepth` is 0 outside a nested run and a recorded
  frame depth is never negative, so the compare costs one integer test and
  decides nothing until a protocol call is on the stack.

  ⚠️ **TWO HARNESS HAZARDS COST A WRONG READING HERE, and one is not the rule
  already written down.** `vm/conform.sh` BUILDS ITS OWN MACHINE from
  `vm/Vm.a24`, so editing that source while it runs makes it test the edit —
  it reported green for a fix that was not yet built, and the result was true
  while the method was not. CLAUDE.md's existing note covers rebuilding a
  BINARY mid-run; this is the source a gate builds from. And `spec/spec.sh`
  checks that every cited case file exists in the GENERATED `conformance/`
  directory, so run alone after adding a case it fails as
  `the specification cites things that do not exist` — a corpus not yet
  extracted, reading exactly like a bad citation. Run `conform.sh` first.

  ⚠️ **AN EXECUTION OWNS ITS STACKS, AND SHARING THEM LOST A COROUTINE
  ENTIRELY.** The host gives each execution its own C stack, its own shadow
  stack of roots and its own held temporaries; the machine's ten arrays —
  `Slots`, the four `Frame*` and the five `Try*` — were one set for the whole
  process. A coroutine's frames sit ABOVE the resumer's and the depths are
  saved per execution, so the two met only when the resumer CALLED something
  between turns: its frames then overwrote the suspended coroutine's at the
  same indices, a `Yield` four frames down came back into a frame belonging to
  the resumer, and `Resume` answered false as though the body had finished. A
  scheduler does work between turns by definition, so `threads.a24` could not
  have been written on it. `Stacks ()`/`Standing ()` exchange the references
  and `OwnStacks ()` installs a fresh set in `Enter`; `conformance/0258` is the
  case.

  ⚠️ **THE HANDLER STACK IS ONE OF THEM, which `Close` found first.** The
  coroutine's open `try` sat at depth 0 and the resumer's at depth 1, so a
  raise inside the coroutine took the INNERMOST record by index — the
  resumer's — whose frame depth is below the coroutine's floor, which
  [STM-026] then rightly declined. The cleanups ran when the resumer had no
  `try` open and silently did not when it had, which is the worst shape a
  defect can take.

  ⚠️ **THE TREE WALKER HAD THE SAME DEFECT IN ITS OWN CURRENCY, and the
  compiled back end has none.** `Interpreter.Env` is a FIELD, and every block,
  body and handler that moves it puts it back in a `finally` — which a yield
  does not reach, a switch not being a way out of the block. So after the first
  `Resume` the program's own top-level `var` was defined into the coroutine's
  body scope: it read back correctly, and a SECOND coroutine's first turn
  installed a scope that had never seen it, so the name was `Undefined
  variable`. `Switching ()`/`Switched ()` and the `Gives`/`Across` pair are the
  fix. Compiled code needs nothing: its registers are C frames, which the
  runtime's own switch already exchanges. **Three processors, three currencies,
  one defect** — so ask what each one keeps outside the C stack before
  trusting a switch.

  ⚠️ **THE ROOMS GROW NOW, and the ceilings are what they grow to.**
  `FRAME_ROOM`'s own note recorded 4096 frames costing about 34 MB resident for
  a one-line program and said the cost falls on every script whether it
  recurses or not. It falls on the ones that do: `SLOTS_FIRST`, `FRAMES_FIRST`
  and `TRIES_FIRST` start at 256, 16 and 32, `Widen*` doubles to the ceiling,
  and the ceilings and their diagnostics are unchanged. Measured: **Fib (27)
  0.73-0.76 s either way** interleaved, a one-line program **36.0 MB to 3.5**,
  and ten thousand suspended coroutines **killed by the OS at about 2 GB to
  339 MB** — which is what makes an execution of its own affordable at all.
  Growing is safe for the C dispatch loop because its fast arm reads
  `alg_array_slots (Slots)` per instruction and holds it across none.

  ⚠️ **A CLOSE IS ANSWERED BY THE YIELD RATHER THAN RAISED AT IT, for the
  machine alone.** A raise is a C unwind, which is the right unwind for the two
  processors whose guest frames ARE C frames — the tree walker evaluates
  recursively and compiled code is C, so a `longjmp` runs every `finally`
  between the `Yield` and the body. The machine's guest frames are its own
  arrays and its cleanups are BYTECODE, so the same `longjmp` leaves the
  dispatch loop and runs none of them: `Close` reported success having run
  nothing. `alg_answer_close` is the one no-library `external` that says so,
  and `Gave` then raises the machine's own mark through `Unwind` — so the
  `finally` machinery needs nothing new.

  ⚠️ **AND THE MACHINE COULD NOT SIMPLY CATCH IT, which is why the external
  exists.** `vm/Vm.a24` is compiled by the same back end a guest program is, so
  its own `try` around `Yield` gets the same close guard a guest's does and
  cannot take one. One `Yield` built-in cannot mean two things to two callers
  of one emitter.

  ⚠️ **A CLOSE'S MARK IS THE MACHINE'S OWN AND NOT THE HOST'S, which is a
  handler away from mattering.** The host's is a Pointer [TYP-017], so a guest
  writing `on e : Pointer do` would take a close — which is why the C back end
  asks `alg_closing` ahead of its WHOLE handler chain where the machine asks
  `OP_IS CLOSE_TYPE` at the catch-all alone. A typed arm asks for a type the
  program named, and a `VmClose` is none of them however the type is spelled.

  ⚠️ **A `Yield` IN A CLEANUP THE CLOSE IS RUNNING LEFT A HALF-CLOSED
  EXECUTION, and both processors agreed about it.** It switched back to whoever
  called `Close`, which then reported success over a coroutine suspended part
  way through its own cleanups with `Done` false. `A coroutine cannot yield
  while closing.` is the answer, and it is `closing_co` — WHICH execution is
  being closed, not whether one is — because a cleanup may resume a different
  coroutine, whose ordinary yield must still answer.

  ⚠️ **THE FIRST DECLINE OWNS THE REPORTED SITE.** A raise may be declined at
  several floors in turn — a nested run's, and a coroutine's, where it is
  carried across the switch and raised again by `Resume` — and each decline
  recorded wherever THAT loop's `IP` stood. An uncaught raise from a
  coroutine's cleanup was reported at the `Close` that provoked it where both
  other processors name the `raise` itself. `SITE_SET` is cleared wherever
  `PENDING_SET` is, which is the same question: is a raise still travelling.

  ⚠️ **A `for … in` WALKS A CURSOR NOW, and the lazy half is why.** `OP_ITER`
  answers the materialized List for a collection [STM-009] and the walked
  value ITSELF where it walks lazily [TYP-018] — a coroutine, or an instance
  whose class declares `Next` and `Current` — and `OP_MORE`/`OP_ELEMENT`
  replace `At < Over.Length` and `Over[At]`. A coroutine has no length to
  answer and asking for one would have to drain it, which is the opposite of
  walking it lazily. One loop shape serves both, which is the whole reason the
  question moved into an instruction rather than the loop forking into two
  copies of its own body.

  ⚠️ **IT IS 1.15× FASTER ON AN ORDINARY WALK, which was not the point and is
  worth knowing.** Four million passes over a List read **4.35–4.60 s before
  and 3.77–3.97 after**, interleaved: the old condition asked
  `OP_GET_MEMBER 'Length'` — a member lookup by FOLDED name — once an
  iteration, where `OP_MORE` reads the sequence's count directly. `Fib (27)`
  is 0.73 s either way, having no walk in it.

  ⚠️ **THE TWO MEMBERS ARE THE RULE AND A REAL CLASS IS WHY.** The walk binds
  `Current`, so a class offering `Next` alone satisfies nothing. Keying on
  `Next` by itself would be a silent wrong answer: `algol24-library`'s
  `Directory` declares `function Next () : String` and no `Current`, so it
  would become iterable and hand the loop a String where it wants a Boolean,
  every non-empty name being truthy and the walk ending only at the empty one.
  They found it by auditing their own thirteen units against the design and
  asked rather than discovering it later.

  ⚠️ **AND A PROPERTY IS *CALLED* WHERE A FIELD IS READ, which `Get` alone
  does not do.** A property is a method of arity zero marked as one, so the
  tree walker's `ObjInstance.Get` answers it BOUND — the walk bound a
  subprogram as every element and printed `<fn Current>` three times where the
  machine answered the numbers. `VisitGetExpr` already had the shape; the new
  reader needed it too. The compiled back end is immune, `alg_property` being
  the one entry point either way.

  ⚠️ **A RUNTIME FUNCTION THE SEED CALLS CANNOT GO IN THE SAME GENERATION.**
  `alg_iterable_count` was replaced by `alg_iterable_more`, and deleting it
  outright left the checked-in `bootstrap/*.c` — emitted by the previous
  generation — calling a function the runtime no longer had: `call to
  undeclared function 'alg_iterable_count'` from every unit at once. It is the
  same shape as a new operator needing two commits, one layer along. Keep it
  while generation 1 builds, reseed, and delete it once the new seed does not
  call it; that is two reseeds in one commit rather than two commits.

  ⚠️ **Subprograms, classes and enums are HOISTED; a `var` is not.** A class is
  hoisted but its **parent is attached in source order** — binding the parent
  early reported `Undefined variable` for a name the program had declared
  perfectly well [0112].

  ⚠️ **An enum member with ordinal 0 is FALSEY, and the host cannot tell.**
  It sees one of the machine's objects and calls every object truthy, so
  `OP_NOT` and `OP_JUMP_IF_FALSE` go through the machine's own `Truthy` —
  the only place the machine must *not* defer to the host about truth
  [ENU-009].

  ⚠️ **`for ... in` asks the host what to visit.** `OP_ITER` builds a List by
  running the host's own `for ... in`, so a Map yields keys, a String yields
  Chars and a Set yields members without the machine deciding any of it. It
  **materializes** the sequence, so a collection mutated during its own loop
  would be iterated as it was — a recorded trade, since no corpus case does it.

  ⚠️ **Renumber opcodes from DECLARATION ORDER, never by hand.** Inserting one
  while renumbering those above it left a gap twice and a collision once, in
  four increments. `The Numbering Is Contiguous And Unique` is the test that
  catches it — and this sentence used to promise "a script that renumbers
  every opcode from its position in the file", which **does not exist**. There
  is no such script; the test is the whole safeguard. Simplest is to APPEND a
  new opcode above `OP_COUNT` and renumber nothing, which is sound because an
  opcode's number is not interface.

  ⚠️ **`Exit` inside a loop leaves the whole subprogram.** An untyped parameter
  stopped every later one from being widened, because the skip was written as
  `Exit` rather than a condition.

  ⚠️ **`Stack` is a built-in**, so the machine's value stack is called `Slots`.
  A module-level `Stack` shadowed it inside the built-in dispatcher and a guest
  program calling `Stack ()` reached the Array instead.

  ⚠️ **"Every opcode has a handler" compares against `DoUnknown`** rather than
  running each opcode. The running version needed a special case per opcode
  whose operand is a constant INDEX — a type name, a built-in name, a property,
  something callable — and each one it lacked failed as a refusal that looked
  like a real finding. It still catches a gap in the numbering, which is what
  it is for.

  ⚠️ **A collection built-in crosses the guest-heap boundary.** `List`, `Map`,
  `Set`, `Array`, `Buffer`, `Stack` and `TextFile` hand back a **host** object
  in an arena that never frees. Deliberate for now and matching the
  interpreter, but it is exactly what the `Buffer` guest heap in
  `finished/PROPOSAL-GC.md` exists to fix.

  ⚠️ **An Algol-24 LOCAL is a GC root, and `CEmitter` emits the shadow stack
  that makes it one.** `alg_roots` covers module-level variables, whose
  addresses the emitter knows once; a local has no such address, so a frame
  registers its argument array as ONE entry, each block saves and restores
  `alg_root_top` across its own braces, and each local is one entry pushed where
  it is declared. Measured at **+5.8%** on the VM's Fib (27) and **+1.3%** on
  `algc --compile`: a per-call frame costs most where the callee does least,
  which is LTO's own finding in reverse.

  ⚠️ **`alg_root_top` is read and written DIRECTLY by generated code, and
  `alg_root` is inline.** A block boundary is far more common than a
  declaration, so a call per brace is a cost the generated code must not carry.
  Both live in `algol.h` for that reason, which is why the contract there
  exposes runtime internals it otherwise would not.

  ⚠️ **A return evaluates its value BEFORE truncating, and a raise truncates in
  `alg_raise`.** `return <expr>;` after the reset would evaluate an allocating
  expression with the frame already unregistered, so `EmitReturn` uses a slot —
  the shape `Exit` already had for popping try frames. And a raise skips every
  block between it and the handler, so `AlgFrame` records the depth at
  `alg_push_frame` and the raise restores it before the `longjmp`.

  ⚠️ **A `volatile` local must be registered as one.** The emitter marks a local
  inside a `try` volatile so it survives the `longjmp`; `AlgRoots.slots` is
  `volatile Value *` because registering it through a plain `Value *` compiled
  fine and cast the qualifier away 101 times in one build.

  ⚠️ **A TEMPORARY IS A ROOT TOO, and the gap this used to describe is
  closed.** An intermediate inside one expression — the left operand of a `+`
  whose right operand is a call — is in no local and no argument array, so the
  shadow stack could not see it. That was survivable while a collection
  happened only where a program ASKED for one, because an expression is never
  interrupted by its own statement boundary; it stopped being survivable the
  moment collection became automatic, because a safe point inside a CALLEE
  fires while the caller is part way through an expression. `CEmitter` wraps
  each intermediate in `alg_hold`, which pushes the VALUE and not a pointer to
  it — there is no C local whose address could be taken.

  ⚠️ **HOLDS HAVE A STACK OF THEIR OWN, and sharing the shadow stack was both
  slower and harder to emit.** An entry there is a pointer and a count, so a
  held value needed a third field and three stores where this needs one — and
  the two have different LIFETIMES: a declaration's root lives to the end of
  its block, a temporary to the end of its statement. Separate tops mean a
  statement boundary restores one without the other, so a declaration in the
  middle of a block needs no special case at all.

  ⚠️ **A LOOP'S CONDITION AND STEP ARE NOT STATEMENTS**, so nothing else
  releases what they hold — and they run once an ITERATION, so a temporary in
  either accumulated for the whole loop. Both reset first, through a comma
  expression in the C header.

  ⚠️ **A HALF-BUILT COLLECTION LITERAL IS A TEMPORARY TOO, and holding the
  FINISHED one is not the same thing.** `[A, B, F ()]` emits a chain —
  `alg_list_keep(alg_list_keep(alg_list(), q_0), ...)` — and every partial
  result in it lives in a C temporary the shadow stack cannot see. `InOrder`
  hoists all but the LAST operand into a held `q_N`, so the final element is
  the one evaluated while the collection already exists: a call there reaches a
  safe point with the list half filled and registered nowhere, the sweep takes
  it, and the append that follows writes into a released object. `Evaluate`'s
  own hold of the expression is applied to the finished chain, which is after
  the window. One `alg_hold` on the `alg_list()` / `alg_map()` at the base
  covers all of it, because `alg_list_keep` and `alg_map_keep` answer the
  collection they were given rather than a new one — every link is the same
  object. `collector/0008`.

  ⚠️ **NOTHING RAN `algvm --test`, which is why a crash in the machine's own
  emitter was found downstream.** `./test.sh vm/Vm.a24` runs the machine's
  tests under `algc`, and `vm/conform.sh` runs a corpus with no test block in
  it — so the machine compiling a test block was exercised by no gate at all.
  It segfaulted with no diagnostic on three of `shroom-slots`' units (R-19),
  and on `vm/Vm.a24` and `vm/run.a24` here, through `VmEmitter.Survey`'s own
  `TESTS_FOUND.Add ([CurrentFile, Str (Name.Literal), Script.QualifiedSlot (…)])`
  — that exact shape, with the call last. `defects.sh` runs it over the
  machine's own sources now.

  ⚠️ **`--collect 0` TURNS THE COLLECTOR OFF SINCE v0.7.5, AND DID NOT BEFORE
  IT** — reading it as though it did ruled the collector out of R-19 wrongly,
  and the same reading cost a wrong conclusion in the `DEF-42` hunt two
  releases later. `--collect` is the machine's own interval; `algvm` is itself
  a compiled Algol-24 program, so its emitted safe points answered to
  `ALG_COLLECT_EVERY` as well, and four fifths of the collections came from
  there. The machine hands that driver over now, so `--collect 0` is a
  sufficient way to ask whether the collector is involved. `ALG_COLLECT_EVERY=0`
  still answers it on any build, and `ALG_POISON=1` is what NAMES it — *The
  collector released a List that a collection still needs* on the first run.

  ⚠️ **An expression that answers VOID in C must not be held**, which is a
  compile error in the GENERATED file rather than in the emitter.
  `alg_writeln`, `alg_write`, `alg_stderr_line`, `alg_halt` and the three
  assertions are the list, and `CEmitter.VoidCall` reads it off the emitted
  text because that is where the decision has already been made.

  ⚠️ **The cost is 13% on the MACHINE and nothing measurable anywhere else.** A
  hold costs where a program moves heap references about, which is what the
  machine's handlers do once per instruction: `Fib (27)` on `algvm` is 0.79 s
  against 0.70 before, while compiled `Fib (27)` is unchanged because an
  Integer is not pushed at all. `collector/0006` is the case,
  and an explicit `Collect ()` CANNOT catch it — a call written as a statement
  is a statement boundary, so every live value is already a local.

  ⚠️ **A TEXTFILE is exempt from the sweep, because it is on a list the
  runtime walks** — `all_files`, which `close_open_files` reads at exit. A
  released `ObjFile` stayed linked with its `next` overwritten by
  `obj_release`'s free-list link, and `close_open_files` walked in a circle at
  exit, finding the handle already NULL every pass. Twenty-six minutes of spin
  on one run, every collecting run, never the baseline. The price of exempting
  rather than unlinking is that an abandoned TextFile is not reclaimed until
  the process ends; unlinking would also close it EARLY, which is observable
  because an unflushed write is lost.

  ⚠️ **A BUFFER WAS EXEMPT HERE TOO AND IS NOT ANY MORE, because its list had
  no reader.** `all_buffers` was written and never read — its one reader,
  `free_all_buffers`, was deleted when the arena stopped being freed at exit —
  so the exemption outlived its reason and cost an object body per Buffer
  forever. A program accumulating text the way this language recommends grew by
  48 bytes an iteration. `obj_release` frees its bytes now, guarded so that
  `Free` releasing one EARLY stays safe, and the list is gone.

  ⚠️ **"Poisoning works, reuse does not" was the whole diagnosis three times** —
  the registry duplicate, the missing local roots, and the file list. Under
  `ALG_POISON=1` a body is never handed back out, so any bug that needs reuse
  vanishes. Read that split first.

  ⚠️ **A stage label in a trace means "about to", not "done".** `[exit] files`
  prints *before* `close_open_files` runs; reading it the other way blamed the
  next stage along and sent a round of work at the wrong function.

  ⚠️ **The arena is NOT freed at exit, and `alg_shutdown` closes files only.**
  `atexit` is its one caller, so every `free` it did returned memory the kernel
  was about to reclaim. `free_all_buffers` and `seq_forget_spares` were deleted
  with the calls rather than left as dead code.

  ⚠️ **Collection is worth 2.4× on the Inn over a LONG run, and a figure here
  is worthless without its frame count.** 3,000 frames at `--collect 200000`:
  peak footprint **2.58 GB** against 6.10 GB uncollected, maximum resident
  **3.54 GB** against 5.28 GB, and 19 frames a second against 20 — so about 5%
  for 2.4× less memory.

  The figure this replaces read 8.1× from **30 frames** (14.53 GB against
  1.80 GB) and claimed maximum resident went the other way. Neither survives at
  3,000 frames, where both numbers move together and the ratio is a third of
  what the short run showed. A short run is dominated by start-up, so it
  measures the arena filling rather than a program in steady state.

  ⚠️ **`ALG_POISON=1` is how to debug this class at all.** The sweep retags
  each released body `OBJ_RELEASED`, withholds it from the free list, and
  `check_live` names the kind and the site at the first misuse — so `exit=139`
  becomes `The collector released a List that a value being printed still
  needs.` It still recycles the backing BLOCKS and withholds only the object
  body, which is what makes it diagnostic: the Inn ran to completion under it
  after releasing 19,369,686 objects, separating *marking is wrong* from
  *reuse is wrong* in one run.

  ⚠️ **A MODULE's statements get the same two passes the root's do, and for a
  long time they got one.** `EmitInheritance` was called only from the loop
  over the root file's statements, and a `ModuleStmt` is not a `ClassStmt` — so
  **no class declared in any unit ever had its parent attached**. An instance
  of such a subclass had none of its inherited fields, which is how the
  library's `AppendFile` — a subclass of `OutFile` declaring no fields of its
  own — failed as `Undefined property 'Handle'` on the parent's field. The one
  pass also meant a unit's declarations were not HOISTED, though a class and a
  subprogram are visible above their own declaration [0044, 0122].

  ⚠️ **The corpus has inheritance cases and module cases but not their
  PRODUCT.** 0068 and 0112 cover inheritance, 0085 covers transitive modules,
  and inheritance *inside* a unit needed a subclass whose parent is in that
  same unit, instantiated from an importing file. Five bugs this session hid in
  a combination of two features the corpus tests separately.

  ⚠️ **An overload set's candidates are PARKED IN SLOTS, not left on the
  stack.** `OP_OVERLOADS` reads a window of `Count` values from the top, and
  leaving each declaration's closure there until the last arrives only works
  when a name's declarations are ADJACENT IN THE FILE. Interleave two
  overloaded names — `Tint`, `Where`, `Tint`, `Where` — and the window takes
  one candidate of each, so a perfectly good call fails with `No matching
  signature for function.` Five lines reproduce it.

  ⚠️ **The corpus cannot catch that, and the reason generalises.** A focused
  case declares a name's variants together; a library organised by TOPIC
  declares `TextColor`, `WhereY`, `NormVideo` and only much later their
  `Window`-taking variants. So `algol24-library`'s `graph` interleaves nearly
  every overloaded name it has, and this one bug was **ten of its fourteen**
  divergences. When a real program fails where the corpus passes, suspect a
  shape a test case would never be written in.

  ⚠️ **The comment that described this was right about the mechanism and wrong
  about the premise** — "the set is built when the LAST of them is reached,
  because only then are all its candidates on the stack". True of the code,
  false of the stack. A comment stating a reason is still a claim.

  ⚠️ **`vm/conform.sh` runs BOTH corpora, and for a long time it ran only
  conformance/.** A `refusals/` case is a program that must FAIL with a
  particular diagnostic — exactly what a back end gets wrong quietly — and the
  omission hid `refusals/0042` for the machine's whole life: a lone
  subprogram's declared parameter type was never checked, so `G ('a string')`
  where `G` takes an Integer ran and printed the string. It stayed hidden
  because refuse-by-name answered most refusal cases with a refusal, so there
  was nothing to compare; the hole only began to bite once the machine started
  emitting run-time diagnostics instead. **A count that says `0 diverged` is
  only as good as the set it walked.**

  ⚠️ **`EmitWidening` emits for `double` and `string` ONLY, because those are
  the two that convert — and a declared type also has to be CHECKED.**
  `EnterFrame` asked `Fits` and then fell through to the arity check, so a
  wrong type at the right count entered the frame. [EXP-013] puts even a lone
  candidate through selection, so the answer is
  `No matching signature for <name>.` — guarded on the count, since a wrong
  count reports the counts where the name is unambiguous [0049, EXP-014].

  ⚠️ **A `test` block is a `FunctionStmt` whose NAME TOKEN is the quoted
  name**, which is how the interpreter finds them and how the machine used to
  miss them: it emitted every test in every imported unit as an ordinary
  subprogram. Without `--test` that is dead code that can never run — and one
  construct it lacks refuses the whole program. `graph.a24` has a test pinning
  its documented parameter names, written with named arguments, and emitting it
  refused **all 57** of the library's reference examples that import `graph`.
  So a test block is emitted only when `TESTS_WANTED` says the run asked for
  one, which is how `algvm --test` and an ordinary run share the emitter. `DeclaresATest` is the predicate, named so it collides with
  neither `CEmitter.IsTest` nor `Parser.IsTestBlock`.

  ⚠️ **A DECLARATION of a built-in's name is one overload set with it**
  [FUN-005, 0187], not a shadowing — the declaration answers the argument
  COUNTS it declares and the built-in keeps the rest. **The rule is about the
  count alone**, which is what makes it a decision the emitter can take rather
  than an instruction that tries one and falls back: `ObjOverloads.Declares`
  asks nothing about the argument types, so a declared count wins even when the
  argument types do not fit it — a failure rather than a reason to reach past
  the declaration. `EXACT_ARITIES` and `GATHERED_FROM` record what the visible
  declarations answer, a gathering parameter lowering the floor to its own
  arity minus one, and a non-subprogram declaration of the name — `class Stack`
  — recording a floor of zero because it simply binds the name. A lone
  gathering parameter is the shape `crt` and `graph` use to redirect `Write` to
  a graphical console, and it answers every count.

  ⚠️ **Nesting goes to ANY depth now [FUN-012], and the old limit was a wrong
  answer rather than a refusal.** `CompileNested` set `Boxing := False`, so a
  subprogram two deep went down the plain-function path, resolved an enclosing
  name to a capture index anyway, and read cell 0 of a frame with no cells —
  `Index 0 out of range 0..-1.` The guard meant to refuse it sat in
  `CompileNested`, which that path never reached. 0063 passes either way
  because its middle subprogram has no locals to capture.

  ⚠️ **A capture DESCRIPTOR is what makes depth work, and it is clox's
  is-local flag.** `OP_CLOSURE` now writes, per capture, a flag byte saying
  whether it comes from this frame's own slot — which holds a cell, since a
  frame that declares a nested subprogram boxes every local — or from a cell
  this frame itself captured. A child's capture list is the parent's locals
  followed by the parent's own captures, in that order, so a name reached from
  three levels out is captured again at each level. Conservative, like the
  boxing.

  ⚠️ **Two caps were operand WIDTH, not design, and both are gone.** The
  capture count and each descriptor index are unconditional shorts, and
  `OP_LIST`/`OP_MAP` take a short count — all three instructions run once per
  closure or literal rather than in the dispatch loop, so a fixed second byte
  costs nothing measurable. What bounds a literal now is the value stack, which
  answers `The value stack overflowed.` at run time instead of refusing a
  program the machine could nearly hold.

  ⚠️ **`FRAME_ROOM` was clox's 64 and made the machine the most restrictive of
  the three processors by an order of magnitude.** It stopped at 63 frames
  where the interpreter manages about 800 and the compiled back end more than
  50,000 — and recursive descent is an ordinary thing to write, this compiler's
  own parser being one. Now 1024, measured at **no runtime cost** (Fib (27) is
  1.23 s either way, depth being a bound and not a loop) and about **7.7 MB**
  more resident. Both other processors SEGFAULT at their own limit with no
  diagnostic, so the honest message is this machine's advantage.

  ⚠️ **`STACK_ROOM`'s multiplier was a GUARANTEE and is now only a margin.**
  It held while a local slot was one byte, making 256 every frame's ceiling;
  local slots widened to a short, so a frame may hold more and a program of
  very many locals can reach the value stack first after all.

  ⚠️ **A SINGLETON's members were keyed by `ClassKeyFor` and a class's are
  not**, which is two faults in one call. `ClassKeyFor` wants a FOLDED name, as
  its other callers pass, so a mixed-case `SourceCode` matched nothing and the
  members went under the key `''`; and it resolves through the unit's imports,
  which is the question to ask about a class being USED and the wrong one about
  a class being DECLARED. The symptom was `Undefined variable 'Lines'` — a bare
  field read inside a singleton's own method, which is how this compiler's own
  `SourceCode` is written, so it is what stopped `algvm` running `algc`.

  ⚠️ **A class declared INSIDE a subprogram works, and took THREE holes to
  fix.** `Survey` walks top-level statements and `ModuleStmt`s only, so such a
  class was in no member table — `SurveyBodies` is a second walk that records
  members and claims nothing. Its PARENT was never attached, because
  `EmitInheritance` reads a top-level class back from a global the class in a
  body has not got — it is attached inline instead, with the class still on the
  stack, which a body's lack of hoisting makes correct. And `ClassKeyFor` is
  blind to a body-declared class at two sites, since it resolves through
  `DECLARED_NAMES` and the unit's imports and such a class is in neither;
  `ParentKey` tries the unit's own entry first.

  ⚠️ **The machine HOSTS `algc`, and the front end plus the C back end are
  byte-exact.** `algvm compiler/Main.a24 --compile --out=DIR X.a24` emits C
  **identical** to `bootstrap/algc`'s, for programs of any size tried — so
  Scanner, Parser, Resolver, TypeChecker and CEmitter all run correctly on the
  machine. What unblocked it was the constructor-type divergence below;
  `LiteralExpr.Init (Value : Expr)` is handed a literal's VALUE, so a strict
  reading stopped the machine at the first literal it parsed.

  ⚠️ **`TRY_ROOM` was 128 and a tree walker opens a region per EVALUATION**,
  so the handler stack gave way at a recursion depth of about 125 — long before
  the call stack. Derived from `FRAME_ROOM` now, at two per frame.

  ⚠️ **A capacity limit must not be CATCHABLE, and that was the real bug.**
  [STM-020] makes a runtime error catchable, which is right for the program's
  own faults — but the machine's limits travel the same way, as a raised
  String, so an ordinary `except on e : String` swallowed them: `Deep (200)`
  guarded by a handler answered **125** where both other processors answer 200,
  silently. In the hosted compiler the raised String was bound where a loop
  counter belonged, and `I := I + 1` then concatenated onto
  `Too many nested try blocks.1111…`, which is what finally named it.
  `OUT_OF_ROOM` makes `Unwind` decline those four, so they escape to the
  driver as the diagnostics they are.

  ⚠️ **THE MACHINE COMPILES THE COMPILER, and the output IS the seed.**
  `algvm compiler/Main.a24 --compile --out=DIR compiler/Main.a24` emits C
  byte-identical to `bootstrap/algc`'s own emission and to every generated file
  in `bootstrap/` — and that C builds into a compiler passing its whole suite.
  30.85 s against 1.77 s native, so **17.4×**, well above `Fib`'s 6.9×:
  compilation allocates where `Fib` computes. Peak 3.07 GB resident, and the
  frame stack never goes deeper than **272**.

  ⚠️ **`algvm` → `algc` → `algc` is CORRECT and does not fit on 16 GB.** The
  machine hosting the compiler hosting the compiler emits byte-identical C for
  a 233-line unit (4.1 GB, 736 frames) and a 1198-line one (6.9 GB, 2095
  frames), and is **killed by the OS** at about 9 GB for anything larger —
  1605 lines reaches 9005 MB, and `Main.a24` itself 9166 MB after 52 minutes.
  The native two-level run needs 8.97 GB and succeeds, so the machine loses by
  **2%** on a box with 16 GB of RAM and swap capped at 4 GB.

  ⚠️ **Collecting harder does NOT help that, and it is the obvious wrong
  instinct.** Peak footprint is 64.25 GB at `--collect 200000` and 61.4 GB for
  the native run that uses no VM collector at all — the interval made no
  difference across 5×, because the memory is **live**: the outer tree-walker
  holds the inner compiler's whole AST and every environment. A collector
  cannot reclaim what is reachable. What this needs is a bigger machine, not a
  smaller interval.

  ⚠️ **Hosting an interpreter multiplies frame depth by about SEVEN, and that
  is what `FRAME_ROOM` has to cover.** Two points rather than a law: 256 frames
  at one level of hosting became 2095 at two, and 60 became 736 — so
  `3-level ≈ 320 + 6.93 × 2-level`, a fixed base plus a per-guest-frame cost,
  which fits better than a ratio. **The ratio alone misleads**: it reads 12.5×
  at depth 60 and 8.2× at depth 256, and projecting from the shallow point
  alone over-estimated `Main.a24`'s need by 50%.

  ⚠️ **THE MACHINE RUNS `algc`, AND THE WHOLE CORPUS AGREES.** All **196**
  conformance cases answer identically through the machine-hosted compiler —
  195 against `bootstrap/algc` directly, and `0174` against an `--ffi`
  interpreter, since `algvm` always has foreign calls where the default `algc`
  has none. Both back ends: `--compile` emits byte-identical C as well.

  ⚠️ **A frame that RETURNS from inside a `try` must close it, and that one bug
  was 68 of the 69 failures.** `OP_TRY` records a base and a stack depth; an
  `Exit` from inside the region skips the `OP_UNTRY` that would remove the
  record, so it outlived its frame and the NEXT raise unwound into a frame that
  no longer existed — reading slot 0 as whatever live code had since put there.
  CLAUDE.md already carried this rule for `break` and `continue`; `Exit` was
  never held to it.

  Fixed in `DoReturn` and not in the emitter, because a frame is left FOUR ways
  — an `Exit`, falling off the end, a constructor answering its instance, and a
  selected overload — and one runtime truncation covers all of them where four
  emitter sites would each be a chance to forget. `CallNested`'s restore does
  the same, since a nested run can leave a region open too.

  ⚠️ **It was found by the TRACE, and could not have been found by reading.**
  Both chunks' bytecode had already been disassembled and their stack
  discipline verified by hand — correctly. The fault was a RECORD outliving its
  frame, which only shows as a `base` that does not match the `depth`.

  ⚠️ **`--trace N` keeps a RING of the last N instructions**, with `ip`,
  opcode, `sp`, `base` and `depth` — dumped where a raised value escapes. A
  ring and not a stream, because the machine runs millions of instructions
  before a wrong answer surfaces and the last few hundred are what is wanted.
  `sp` and `base` are the columns that pay: correct bytecode with a wrong
  answer is a frame reading the wrong slot.

  ⚠️ **`--watch TEXT` is the part that made it work.** Dumping only where a
  raise ESCAPES found nothing, because the interesting raise is almost always
  caught — a machine fault inside a program that guards itself never reaches
  the driver. Watching for the message dumps the instant it is raised, caught
  or not.

  ⚠️ **The trace costs 2.5% when OFF**, which is one Boolean test an
  instruction: Fib (27) reads 1.22 s with it against 1.19 s without, four runs
  each. Paid by every program whether it asks or not. The first draft of that
  comment said "measured free" before anything had measured it.

  ⚠️ **`--list` walks EVERY chunk now, not just the script's.** A nested
  subprogram's body is a constant of the chunk that declares it, so listing
  only the root showed nothing of the code that misbehaves — and a method's
  body is where a slot question gets answered. The lister queues any
  `VmFunction` among the constants.

  ⚠️ **Where the remaining hunt stands, so it is not restarted from zero.**
  `0047` is the smallest failing case: the interpreter's `Handle` reaches
  `Env.Define (Handler.Name, Value)` with `Handler` **nil**, which means the
  `if Handler = Nil then raise Original;` two lines above answered FALSE for a
  nil. Tagging all six `Undefined property` sites in `MemberOf` confirms it —
  site 1834, receiver `nil=true`.

  Both chunks were then disassembled and their stack discipline traced BY HAND,
  and **both are correct**: `Handle`'s four slots (three parameters and
  `Handler`) are balanced across every branch, and `VisitTryStmt`'s three-arm
  handler chain leaves the raised value in slot 1 and balances to empty. The
  `OP_INVOKE 5 3` that enters `Handle` puts the receiver and all three
  arguments exactly where the callee expects them.

  So the emission is right and the fault is at RUN time — which makes the next
  step a trace of `Base` and `SP` at that call rather than more static reading.
  ⚠️ And inserting debug statements between the nil check and the use makes it
  PASS, so whatever it is, is sensitive to statement layout.

  Ruled out, each with its own probe, so none of these is worth retrying:
  handler binding against locals; multi-arm `except` selection including three
  arms binding one name; a field named `Name` with and without an initializer;
  several classes in one unit each declaring `Name`; the
  `if X = Nil and Y.Contains (K)` shape in isolation; a method called from
  inside an `except` arm; and Maps and Sets keyed by 500 instances. `algvm compiler/Main.a24 X.a24` — the interpret path — is
  correct for a program of 15 top-level statements and wrong at 16. The
  threshold is hard and the symptom varies with the program:
  `Operands must be numbers.`, `Undefined property 'Add'`,
  `Only instances have properties.`, or silence. Narrowed so far:

  - **Deterministic.** `ALG_POISON=1` changes nothing, so it is not the
    collector handing a live body back out.
  - **Not the front end.** The emitted C is identical for the same program, so
    everything up to and including CEmitter is faithful.
  - **Not the machine's collections.** A Map and a Set keyed by 500 instances
    answer every lookup correctly, and object keys compare by identity as
    [VAL-011] requires.
  - **Not a feature of the input.** The first reproduction needed a class with
    two nested-subprogram methods, which was a red herring — `var T := 0;`
    followed by sixteen `T := T + 1;` is enough.
  - **Nothing in `vm/*.a24` has a capacity of 16**, so the number is not an
    array bound in the machine.

  The reproduction is three lines of Python and worth keeping: generate N
  statements, run both ways, bisect N. 15 passes, 16 fails.

  ⚠️ **The C BACK END holds one too, as a closure of arity -1.** `alg_builtin`
interns it by name in the RUNTIME, which is what makes `Length = Length` true
across units as well as within one — a static per generated unit would make two
reads two objects, where these compare by identity [VAL-011]. Arity -1 is the
interpreter's own convention (`Native ('Str', -1)`) and means the callee checks
the count; gathering cannot stand in for it, because a gathered list and a
single `List` argument arrive identically. `alg_writeln`, `alg_write` and
`alg_halt` answer **void** in C, so a thunk calls them and answers nil itself.
[FUN-011], `conformance/0216`.

⚠️ **The interned table is marked by the collector, and that is REASONED rather
than demonstrated.** It is a C static holding `Value`s, invisible to the
collector, and `OBJ_CLOSURE` is both marked and recycled by size class — so the
marking is necessary by construction. No probe would go red without it, though:
the released body is never handed back at its own size class, which is case
0004's trap. Do not remove it on the strength of a green run.

⚠️ **A BUILT-IN held as a value is a CONSTANT, not an opcode.** A built-in
  has no body to enter and no slot of its own, so reading one [FUN-011] pushes
  a `VmBuiltin` carrying its name, and `CallValue` sends that to the same
  `CallBuiltin (Name, Count)` dispatch `OP_BUILTIN` reaches — which is the
  whole guarantee: `var F := Length; F ('abc')` IS host `Length`, not a second
  one that would have to agree with it forever. The arity report comes free,
  since no arm matches a wrong count and the fallback already words it as a
  subprogram's.

  ⚠️ **It must be INTERNED or `Length = Length` is false.** A built-in is one
  value — the interpreter keeps a single native per name in the environment
  every file encloses — and these compare by identity [VAL-011], so a fresh
  object per read answers false. The table is program-wide and not per chunk,
  because a read in the script and a read inside a subprogram are the same
  built-in. Constant interning does not cover it: an OBJECT is never interned.

  ⚠️ **A built-in answers nothing about frames, so `CallValue` lifts the
  answer over the callee by hand.** The callee still sits beneath its
  arguments, where a subprogram's `OP_RETURN` would truncate to `Base - 1`.

  ⚠️ **Calling a subprogram held in a FIELD was a separate wrong answer here
  and is FIXED on the machine; the C back end was the one that still had it.**
  `X.F := Up; X.F ('ab')` reported `C has no method f.` where the interpreter
  answers, because `InvokeMember` never fell back to a field holding a
  callable. `var G := X.F; G ('ab')` always worked, which is what localised it
  to the invoke path. The compiled back end's `alg_invoke` had the identical
  gap in **three** spellings at once — a bare call inside a method, through
  `this.`, and from outside the class — and `prism`'s P-7 reported only the
  first. `conformance/0235`.

  ⚠️ **A guest object renders through `ToString`, and without one the host
  says `<Class> instance`.** `as_text` invokes a `ToString` it finds, which is
  why `Str (Green)` was right while `WriteLn ([Red, Green])` printed
  `[VmEnum instance, VmEnum instance]` — the machine answered `Str` itself and
  never gave the host anything to render.

  ⚠️ **EVERY machine class a program can see needs one, and seven were
  missing.** `Rendered` is the machine's own renderer and is reached only when
  the machine renders the TOP value — from `OP_PRINT` and from `Str` — so a
  value the HOST renders, inside a collection or a diagnostic, went to
  `as_text` instead. `VmClass`, `VmSingleton`, `VmFunction`, `VmClosure`,
  `VmOverloads`, `VmExtension` and `VmInstance` each have one now: a class
  reads as its name, a singleton as its class's name, and a subprogram, an
  overload set, a closure and a bound extension all as `<fn Name>`.

  ⚠️ **`VmInstance` needed a HOOK, because `VmClass.a24` cannot import
  `Vm.a24`.** A class may say how its instances read [CLS-009], and reaching
  that means entering a frame, which only `Vm.a24` can do. So `VmClass.a24`
  holds `INSTANCE_RENDERER` and `RunChunk` fills it with `Rendered` — set
  there and not in a unit initializer, because a unit's bare statements do not
  run under `--test`.

  ⚠️ **THREE processor disagreements are closed, all by changing whoever was
  the odd one out.** None was covered by a case and none was settled by a rule,
  so each was decided by majority:

  - `Ord (X)` on an instance declaring `ToString` answered `'Fancy instance'`
    interpreted and `'F2'` the other two ways. `ObjInstance.ToString` never
    consulted the class's own rendering, which [CLS-009] gives it wherever a
    value is written — and the RUNTIME writes one inside its own diagnostics.
  - A CALL of a name that is both a field and a method took the FIELD
    interpreted and the METHOD the other two ways. A plain read answers the
    field in all three, which is what makes the call the only question.
  - `object S` declaring `ToString` printed the bare name on the MACHINE and
    `custom` the other two ways — the interpreter's singleton being a SUBCLASS
    of its instance, so its `Stringify` finds the method without being asked.
    That one was this machine's own regression, from adding
    `VmSingleton.ToString`.

  ⚠️ **The interpreter's two fixes both wanted a HOOK, for the reason the
  machine's did.** A class's declared rendering has to be *called*, which needs
  an interpreter — and `ObjInstance` cannot import the unit that imports it. So
  `INSTANCE_SHOWN` lives there and the interpreter installs `Shown` at
  construction.

  ⚠️ **That hook must NOT answer through `Stringify`.** `Stringify` ends in
  `Str (Value)`, which comes back to `ObjInstance.ToString` — so a class
  declaring nothing would recurse forever. It answers the default directly.

  ⚠️ **A method wins at a call by a flag the OUTERMOST member read clears.**
  `VisitCall` sets `MemberIsCallee` when its callee is a `GetExpr`;
  `VisitGetExpr` reads and clears it BEFORE evaluating the receiver. Without
  the clearing, `A.B.F (...)` would prefer a method for `B` on its way to `F`.

  ⚠️ **Two hooks may not share a name.** Naming the machine's
  `INSTANCE_SHOWN` too would have put one top-level name in two units that
  `vm/run.a24` imports both of; the machine's stays `INSTANCE_RENDERER`.

  ⚠️ **`Ord` of an enum member is the machine's answer, not the host's** — the
  same split truthiness has. The host holds one of the machine's objects and
  reports `has no ordinal` where the other two processors answer the position
  [ENU-010]. No corpus case asks, which is why it survived 260 of them.

  ⚠️ **An enumeration inside a subprogram is LOCALS, and the slots must be
  reserved first.** `OP_ENUM_MEMBER` reads the enumeration on top of the stack
  and pushes the member, which works for globals because defining one pops it
  and leaves the enumeration there. A local *is* its stack slot, so the members
  cannot stay on top: each is reserved nil, the enumeration goes above them,
  and every member is written back into its own slot and popped. The
  enumeration is boxed last, because `OP_ENUM_MEMBER` wanted it bare.

  ⚠️ **Named arguments reach a unit qualifier and an extension too.** A
  qualifier decides which declaration a call reaches and nothing else, so it
  takes `OP_CALL_NAMED` unchanged; an extension needs `OP_INVOKE_EXT_NAMED`,
  which packs the member name and the argument names into the one constant
  `OP_INVOKE_NAMED` already packs two names into — and **the receiver stays
  positional**, so the written names shift up one when it is prepended
  [FUN-016].

  ⚠️ **The ROOT file's unit name is the empty string, so `''` cannot mean "no
  unit".** Answering the visible-declaration question with a unit name and `''`
  for none made every top-level declaration read as no declaration at all, and
  0187 then sent a declared call to the built-in. Resolve and answer in one
  function, as `VisibleSlot` does.

  ⚠️ **Asking only about the CURRENT unit made that a silent divergence.** A
  program that `uses crt` and called `Write` reached the built-in and wrote to
  stdout, losing the redirect the interpreter honoured. `VisibleSlot`, not
  `DeclaredIn (CurrentUnit, …)`.

  ⚠️ **A FAST PATH is where a wrong answer hides, and `WriteLn`'s cost two
  bugs.** `WriteLn` with one argument short-circuits to `OP_PRINT` *above* the
  built-in branch, so it escaped both the visible-declaration question (the
  redirect) and the named-argument question (`WriteLn (V: 'abc')` printed
  `abc` instead of raising). Both guards sit on it now. Add a check to the
  general path and ask what skips it.

  ⚠️ **Named arguments are arranged at RUN TIME, and `OP_INVOKE_NAMED` packs
  two names into one constant.** The arrangement mirrors
  `ObjFunction.Arrange` — a slot per parameter, each filled once, all filled —
  so a name no parameter has, a parameter named twice and a half-filled call
  are one answer. It is run time because the callee may be a variable:
  `var F := Log; F (Message: 'held', Level: 'warn')` keeps the names of
  whatever `F` holds. And it is **why naming the absorbing parameter turns
  gathering off with no rule of its own** [FUN-005]: an arrangement has exactly
  the declared arity, so the exact pass takes it first. The member name and the
  argument names share one constant because at most one operand per opcode may
  widen.

  ⚠️ **A local named `Slots` shadows the VALUE STACK.** Writing the arrangement
  with `Slots` as its working list made `Slots[SP - Count + I]` read that list
  instead of the stack, arranging nothing. The stack is `Slots` because `Stack`
  is a built-in — same trap as a module-level table losing to a local.

  ⚠️ **The machine may not import anything from `compiler/`.** `TypeNameOf`
  looked like a built-in and is a function of `compiler/ObjFunction`, so `is`
  is a chain over the five primitive type names using the host's own `is` with
  each written as a literal — the language's answer rather than an imitation.
  It cannot reach a subrange or a class, because `alg_is` takes the type as a
  string the **emitter** wrote, so the emitter refuses every other type name.

  ⚠️ **`uses` takes a PATH when the name is quoted** — `uses 'vm/OpCode';`,
  `uses 'compiler/Parser';`. The corpus has used `uses 'modules/Alpha';`
  throughout from the start. A bare name may not contain `/`.

  ⚠️ **A top-level subprogram shadows another unit's class METHOD of the same
  name, and this cost fifteen renames.** `Vm.a24` declaring `Peek` broke
  `Parser.Peek() : Token`, which `Parser` calls bare ten times — surfacing as
  `Expected Token, found Any` at a line number in the merged source map,
  nowhere near either declaration. Then `BeginScope`, `EndScope` and
  `ResolveLocal` all collided with `Resolver` methods at once.

  **A method is not the protection it looks like, and all three processors
  agree about it** — a bare call inside a class finds an imported unit's
  top-level function over the class's own method, which is **[MOD-017]** and
  `conformance/0212`. So before adding a top-level name to a program that
  imports `compiler/*.a24`, check it against every declaration there including
  the indented ones; `shroom-slots` keeps `tools/name-clash.py` for exactly
  this and it is worth copying.

  ⚠️ **VISIBILITY decides that, and the sentence above used to overstate it.**
  The subprogram wins only where the *unit declaring the class* can see it —
  its own declaration, or one of its own `uses`. A name declared in a unit that
  class's unit never imported does **not** enter the call, and the method
  answers. Both halves are measured: `Crated`, which imports `Sizer`, reaches
  `Sizer.Size` from inside its own method even at a matching argument count;
  `Boxed`, which imports nothing, reaches its own.

  ⚠️ **The C back end used to get the invisible half wrong, and it was four
  defects.** It asked whether any unit declares a subprogram of the name —
  program-wide — rather than whether one is visible here, so an unrelated unit
  growing a top-level `Measure` emitted
  `alg_error("Undefined variable 'Measure'...")` into an imported font unit's
  own C, at **eight** call sites, naming the wrong unit as the one to import.
  `DeclaredIn` and `VisibleDeclared` are the per-unit tables that answer it;
  `Declared` stays program-wide and now answers only `MissingName`'s
  program-wide question. See [MOD-016], [MOD-017] and `defects.sh`.

  ⚠️ **A CLASS WAS THE KIND THAT WENT UNASKED, in BOTH spellings of a call,
  and `VisibleClasses` was already sitting there.** The call site tested the
  program-wide `Classes`, so a class anywhere took a bare call that meant an
  imported procedure — and `ClassHandle` then mangled the `k_` symbol through
  `Renames`, which in that file resolves the name to the unit the PROCEDURE
  came from. The result names a class handle for a unit that declares no class:
  `use of undeclared identifier 'k_shape__geometry'`. The table existed for
  `ResolvedClass`'s sake and the construction test had never adopted it.
  `prism`'s P-6, `conformance/0236`.

  ⚠️ **THE QUALIFIED SPELLING WANTED A DIFFERENT QUESTION, not the same one.**
  `geometry.Shape (1, 2)` means geometry's declaration and nothing else, so
  `VisibleClasses` — which is about this FILE — is the wrong table there;
  `ClassDeclaredIn (Unit, Name)` reads `ClassesIn` for the unit actually
  named. Reachable from a single file with two imports, where the bare shape
  needs a chain of three, so it is the easier of the two to write and was not
  what the report carried.

  ⚠️ **IT WAS FOUR SITES AND THE REPORT NAMED ONE, found by grepping the
  remaining `Classes.Contains` rather than by another report.** A class-like
  name is reached by a bare call, a qualified call, a qualified **value** read
  (`var F := Sizer.Size;`) and — the same three again — as a **singleton**, so
  `ObjectsIn` and `VisibleObjects` now mirror `ClassesIn` and
  `VisibleClasses`. Two guards there are deliberately left program-wide: the
  ones that only ever SUPPRESS a warning, where over-approximating declines to
  warn and can never emit a wrong symbol.

  ⚠️ **THE TWO SHAPES MASK EACH OTHER, so they are two cases.** A class of the
  name is decided before a singleton of it, so a program declaring both fails
  in the class arm and the singleton arm is never reached — `conformance/0236`
  covers the class and `0237` the singleton with no class of that name in
  sight. Worth knowing before trying to write one case for a chain of arms.

  ⚠️ **AND THE FRONT END WARNED ABOUT IT ON ALL THREE PROCESSORS, which the
  report read as a back-end fault.** `TypeChecker.Overloads` is one map of
  top-level subprograms for the whole program, so a class's own construction
  was measured against a procedure of its name in a unit the file cannot see:
  `'Shape' is called with 3 argument(s), which no declaration of it takes.`
  about a correct program. `WarnIfNoArity` now leaves any name the program
  declares as a TYPE alone — suppressing is the safe direction, which is what
  makes a program-wide table good enough there, and it is the reasoning the
  guard beside it already carried for a method.

  ⚠️ **THE CHECKER'S `Lookup` WAS THE SAME MISTAKE WHERE SUPPRESSING IS NOT
  AN OPTION, and it refused correct programs.** `Reduce`'s bare-name arm asks
  `Lookup.GetType` first, and `MapType` fills that flat table from every
  `FunctionStmt` in the program — no unit key, no `private` filter. So a bare
  call inside a method was TYPED against a subprogram in a unit the file never
  imported, or one that unit kept private, and a class whose method answers an
  Integer was refused as `Expected Integer, found String.` `prism`'s P-10,
  `conformance/0238`.

  ⚠️ **EVERY PROCESSOR RESOLVED IT CORRECTLY, so this was the static check
  ALONE — and that is the thing to measure first.** Remove the type clash and
  the private case answers the method while the public-and-visible case
  answers the subprogram [MOD-017], in all three. A correct program refused is
  the better half of the two failures a program-wide table can cause, and
  recognising which one you have tells you whether to look at the emitter at
  all.

  ⚠️ **`Lookup` IS SCOPED, and that is what made the fix narrow.** `GetType`
  searches its open scopes before the flat table, so `InScope` tells a local, a
  parameter or a field from a declaration of some unit's — which is the whole
  of how `UnreachableSubprogram` can blank an answer without ever shadowing
  something nearer. `VisibleSubprograms` is saved and replaced around a module
  exactly as the Resolver's own tables are.

  ⚠️ **AND `Lookup`'S FLAT TABLE HOLDS ONE TYPE PER NAME, so a class and a
  subprogram of one name in two units are one entry, whichever was mapped
  last.** `UnreachableSubprogram` stood aside for any declared type, so a unit
  constructing its own `World` was typed by another unit's private function
  `World` until v0.9.0. `TypeDeclarations` answers the class's type there now.
  `prism`'s P-63, `conformance/0274`.

  ⚠️ **A DEDUCED TYPE IS RECORDED WHERE A DECLARATION IS *CHECKED*, AND
  `Inferred` IS SCOPED — so a unit's went out of scope with the unit.** The
  `ModuleStmt` arm opens a scope, checks the unit's statements and closes it, so
  `const Pi := 3.14159;` three files away made every expression it appeared in
  untyped: `var Lat : Double := D * Pi / 180.0;` was refused as *found an
  untyped expression* about a correct program, while the same expression
  assigned to an inferred local was accepted — which is why a project can carry
  it for months without meeting it. A WRITTEN type never had the problem,
  because `MapType` walks every unit. `ClaimInferred` reads the module's
  entries while its scope is still open and `AdoptInferred` puts them in the
  enclosing one after it closes, which is what keeps them non-transitive, per
  unit for the re-import, and filtered by `private`. `prism`'s P-18 —
  **not about `Pi`**, which is simply the untyped const every program meets
  first. `conformance/0246`.

  ⚠️ **AND THE FIELD WALK RAN BEFORE `Inferred`, so a LOCAL was typed as a
  FIELD.** `var Made := Thing ();` inside a method of a class with a
  `Made : String` resolved to the local everywhere — the assignment, the member
  reads — and `Exit Made` alone was `Expected Thing, found String.`, because
  that is the one place a type is compared. A local's deduced type lives in
  `Inferred` and a field's under `Class::Field`, so asking `Lookup` alone
  cannot see the local at all: `Inferred.InScope` goes ahead of the chain walk.
  [VAR-003]'s own table of blind spots already said "after the scoped lookup so
  a local still shadows" — the sentence was right and the order was not.
  `prism`'s P-19, `conformance/0247`.

  ⚠️ **Four Buffer and Char traps, all of which compile and then misbehave.**
  `Str (B)` on a Buffer answers its PRINTED form, so use `B.Text`; `Buffer (N)`
  pre-fills N **zero** bytes and a Buffer holding one has no Text, so use
  `Buffer ()` to accumulate; `Length (B)` answers the printed form's length
  where a List raises (DEF-36), so use `B.Length`; and a one-character operator
  literal is a **Char**, which through v0.2.5 made `Op = '+'` against a String
  quietly false while `Op = '<>'` worked — refusing all the arithmetic while
  the comparisons passed. **That one no longer bites**: text compares as text
  [VAL-010].

  ⚠️ **A BUFFER REACHES A FILE WHOLE, and a byte cannot be APPENDED**
  [RT-036], [RT-022]. `Load (Name)` replaces its bytes with the file's and
  `Save (Name)` writes them out — the whole file either way, because a Buffer
  holds all of one. `GetText (At, Length)` cuts a span of bytes out as text,
  which is the inverse `Append` never had, and it answers a zero byte where
  `Text` refuses the whole buffer.

  ⚠️ **FOUR BYTES IS `PutSingle`/`GetSingle` AND `Single` IS NOT A TYPE**
  [RT-022], [TYP-014], [FUN-014]. IEEE binary32 is the format at the boundary
  with C — a GPU vertex, a GL uniform, an SDL 3 coordinate — and assembling one
  by hand was measured at **17×** the cost of writing it (1052 ns against 62,
  compiled, where `PutDouble` is 63). So the four bytes are a Buffer member,
  and `Single` is a name for that format in the only two places it IS the
  format: those members, and a foreign declaration's parameter or return type,
  where it means `ffi_type_float`.

  ⚠️ **IT IS REFUSED EVERYWHERE ELSE, AND THAT IS THE FEATURE.** `var S : Single`
  would read as a precision and hold a Double, so the Parser answers
  `'Single' may be written only in an external declaration.` [VAR-018] gives
  the reason in its own words — choosing how to lose precision is not a
  decision a declaration should make silently. `finished/PROPOSAL-SINGLE.md`
  declined the type and took the format, and the answer is at the end of it.

  ⚠️ **`Single` MUST NOT GO IN `TYPE_SPELLINGS`, and that is what makes it
  work at all.** The **Parser** canonicalises a written type where it reads
  one, so an entry there would replace `Single` with whatever it mapped to
  before the declaration could carry the written name to `foreign_type` — and
  the written name is the whole of how a C float is asked for. It goes in
  `UnderlyingType` instead, which is the one function both `Assignable` and
  `ObjFunction.FitsAt` consult, so a Double satisfies a `Single` parameter in
  the checker and in selection without any processor learning a new type.

  ⚠️ **AN EXTERNAL'S SIGNATURE IS READ BEFORE THE CLAUSE THAT JUSTIFIES IT.**
  `external 'sym'` comes *after* the parameters and the return type, so
  `ParameterType` cannot know whether `Single` is allowed where it sees it. It
  lets the word through and `ParseFunction` refuses it on the path that has a
  body — the same split an operator needs, since an operator is never external.
  An element type is refused outright, including in an external: a foreign
  type is read from the BASE name, so `List of Single` asks for a float nowhere.

  ⚠️ **OVERFLOW REFUSES AND UNDERFLOW DOES NOT.** A finite Double past
  binary32's largest finite is `Double 1.0E39 is too large to use here.` —
  `as_integer`'s own sentence, because refusing a number that will not fit a
  machine width is one rule. Underflow to zero is the precision loss the
  rounding does anyway; a finite value becoming `Infinity` is a change of
  kind. `Infinity` and `NaN` pass through, being exactly representable.

  ⚠️ **`Append` TAKES A VALUE'S TEXT AND NOT ITS BYTES**, so `Char (200)`
  appends the TWO bytes of its UTF-8 and there is no way to append one
  arbitrary byte at all. A fixed-width field is written by reserving that many
  ASCII characters and overwriting them —
  `var At := Out.Length; Out.Append ('....'); Out.PutInt (At, N);` — which is
  the idiom `vm/Image.a24` is built out of. The same trick measures a String's
  **byte** length, which is what a reader has to be told and what `Length`
  does not answer: append it and take the difference.

  ⚠️ **`ClassNameOf` is a METHOD** on TypeChecker and on Interpreter, not a
  built-in. A third walker needs its own; it is `Node.ClassName` in a `try`.

  ⚠️ **`and` and `or` are a `LogicalExpr`, not a `BinaryExpr`.** They are their
  own node because they short-circuit.

  `vm/spike/` holds the programs that
  measured whether it is worth writing, and **`vm/spike/measure.sh` reproduces
  every figure** in `finished/PROPOSAL-VM.md` in about ten minutes — so run it rather
  than trusting a number quoted in prose. The short of it: an Algol-24 dispatch
  loop compiled to C runs about **12× slower** than the same work compiled
  directly, which is what the proposal weighs. Reserved for a real GC, because
  the runtime's bump allocator never frees — see the memory section of
  `bootstrap/algol.c`.

  ⚠️ **Two findings there are about the emitter, not the VM, and they are not
  conditional on it.** `build.sh` now probes for **`-flto`** and uses it
  (`LTO=0` opts out), because `algol.c` is a separate translation unit and every
  `alg_*` call crosses it. And `BoundValue` elides `alg_widen` where the
  declared type is `''` or `Any` **and now also where `Elidable` proves the call
  the identity** — the declared and actual types agree and the declared one is
  not a subrange. So annotating a variable costs nothing *where the checker
  knows the actual type*; where it does not, the annotation still buys a call,
  which is DEF-35's territory rather than this emitter's.

  ⚠️ **LTO's size depends entirely on the shape of the work**, and a number
  quoted without its workload is useless: 42% on a tight arithmetic loop, 24% on
  a VM dispatch loop, **3% on `algc --test` and 1% on `algc --compile`**. It
  removes call overhead, so it helps exactly where the callee does little. Do
  not repeat the 42% as though it were general -- `finished/PROPOSAL-VM.md` did, and it
  was wrong.

  ⚠️ **The frame budget is MEASURED on the machine, and the ALGOL-24 dispatch
  loop misses 30 fps where the C one clears it.** A played session on the
  Algol-24 loop — 4,941 frames in 196.4 s with automatic collection on — runs
  at **39.75 ms a frame, 25 fps**, which is **119% of a 30 fps frame**; the C
  loop below takes the same game to 32.18 ms. Quote a long run, not a short
  one: 30 frames reads 19–21 fps because the first frames dominate, and the
  game's own `frames`/`rate` lines are the only honest source.

  ⚠️ **The projection this section used to carry was optimistic by 2.2×.** It
  reasoned from the Inn spending **2.0 ms a frame** in compiled Algol-24 (plus
  0.3 ms in SDL) to 18.4 ms on the VM, "comfortably inside a 30 fps one"; the
  machine actually takes 39.75 ms. A per-frame cost projected through a
  microbenchmark factor is a guess, and this one was wrong in the direction
  that flatters the machine. The two facts that survive are about the *game*
  rather than the VM: it is **logic-bound, not SDL-bound** — foreign calls are
  13% of its frame — and **the Inn is the program that decides this, not
  `play`**, whose reel engine at 0.74 ms fits at 60 fps either way.

  ⚠️ **Collection is free at this scale, which 30 frames could not have
  shown.** The 25 fps above is *with* `--collect 5000000` running for the whole
  session, and the no-collection comparison over 30 frames reads 19 against 21
  — so the cost does not accumulate over thousands of frames. It buys **8.1×**
  less peak memory: 14.53 GB of footprint against **1.80 GB**.

  ⚠️ **THE DISPATCH LOOP IS IN C NOW, and it is 1.51× rather than the toy's
  1.7×.** `vm/dispatch.c` holds `alg_vm_dispatch` — eighty `case` arms calling
  the same Algol-24 handlers — and the Inn on a real display goes from **48.71
  ms a frame to 32.18 ms**, 20 fps to **31**, over 1500 frames. `Fib (27)`
  reads the same factor (1.35 s against 0.89 s), and that agreement is what
  says the factor belongs to the loop rather than to either program. So the
  Inn **clears 30 fps at 97% of the frame**, with nothing to spare.

  ⚠️ **A SOFTWARE RENDERER halves the measured gain.** Under
  `SDL_VIDEODRIVER=dummy` with `SDL_RENDER_DRIVER=software` the same pair reads
  52.47 ms against 42.96 — **1.22×** — because the renderer burns CPU inside
  SDL where the dispatch loop cannot reach it. Measure this one on a display or
  it understates by a third.

  ⚠️ **`vm/dispatch.c` is GENERATED, and `vm/dispatch.sh --check` is what keeps
  it honest.** The arms are written from `OpCode.a24`'s numbers and
  `Vm.a24`'s `BuildHandlers` table, so an opcode added to one and not the other
  fails the build rather than dispatching to the wrong handler.
  `vm/build.sh` runs the check before it compiles.

  ⚠️ **A FAST ARM IS A SHORTCUT PAST THE PLUMBING, NOT A SECOND
  IMPLEMENTATION, and `FAST` in `vm/dispatch.sh` is where they live.** One
  entry per opcode, generated into the switch like any other arm, and anything
  the fast path declines falls through to the Algol-24 handler — which stays
  the definition. `OP_ADD` is the first: two numbers held inline cannot be a
  `VmInstance`, so [EXP-020]'s overload check cannot apply, and `alg_add` still
  does the adding, so unbounded overflow and the type rules stay in one place.
  That is what keeps this out of the "two implementations to hold in agreement"
  trade a wholesale handler rewrite would make.

  ⚠️ **What a fast arm actually saves is the STACK, not the arithmetic.**
  `Slots` is an Array, so `Push` and `Pop` each go through
  `alg_subscript_get`/`alg_subscript_set`, which try Map, Buffer, Set,
  sequence and text in turn before they can index — 18.5% of the Inn's frame
  is stack plumbing against 19.5% for all arithmetic and comparison together.
  `alg_array_slots` is the companion to `alg_buffer_bytes` and answers the
  backing store; it is safe to touch that way only because the stack is
  allocated once at a fixed size and never grows.

  ⚠️ **`OP_ADD` alone is worth about 2.6%, and ONE OPCODE IS AT THE NOISE
  FLOOR.** Fib (27) reads 1.028–1.043× over four interleaved pairs; the Inn
  reads 1.036× and 1.015× over two, where the baseline alone spans
  26.95–27.46 ms. So measure the whole set at once rather than an arm at a
  time — a single arm cannot be told from variance on a real display.

  ⚠️ **A fast arm must be SEEN to run.** It is indistinguishable from an arm
  that always falls through, which would measure as a disappointing result
  rather than a broken one. Sabotaging the arithmetic made `2 + 3` answer
  1002 while `'ab' + 'cd'` stayed correct, which is the check worth repeating
  for each new arm.

  ⚠️ **`CodeBytes` is swapped per frame, so the loop re-reads the byte pointer
  EVERY instruction.** `alg_buffer_bytes` is in `algol.h` for that — caching it
  across instructions reads the previous frame's code after any call or return.

  ⚠️ **It is a FLAG, and both loops still exist.** `C_DISPATCH` is False in
  `Vm.a24` and `vm/run.a24` calls `UseCDispatch ()`, so the machine's own tests
  under `algc` exercise the Algol-24 loop while the shipped binary runs the C
  one. That is what lets `./test.sh vm/Vm.a24` keep testing the handlers, and
  it is also a drift risk: the two loops must agree, and only `vm/conform.sh`
  holds them to it.

  ⚠️ **A green run proves nothing until the C loop is seen to RUN.** It is
  reached through an `external` with no library name, so a binary that cannot
  find its own symbols does not run it. Sabotage an arm and watch the failure
  before trusting a figure.

  ⚠️ **THE TWO NAMES THE LOOP OFFERS THE GUEST ARE ANNOTATED, not left to a
  linker flag.** `ALG_VM_EXPORTED` is `__declspec(dllexport)` on Windows and
  `__attribute__((used, visibility("default")))` elsewhere — the first is what
  the LTO plugin understands and the second is what stops it discarding a
  function nothing references. Without it, `-flto` and
  `--export-all-symbols` disagreed about the ADDRESS on MinGW: the symbol was
  found, the pointer was not the function, and the call landed in the middle of
  nowhere. `foreign_resolve` could not catch it, because it checks for NULL and
  the answer was not NULL.

  ⚠️ **WINDOWS RUNS LTO PERFECTLY WELL, and blaming LTO was the wrong
  diagnosis.** `bootstrap/build.sh` probes for `-flto` too and `algc` works
  there; `algc` is simply never asked to find its own symbols. With the
  annotation Windows keeps both LTO and `--export-all-symbols`.

  ⚠️ **The flag is still PROBED, over (LTO, flag) PAIRS, and the probe RUNS.**
  `-export_dynamic` is Apple's, `--export-dynamic` is GNU/ELF's, and PE exports
  nothing from an executable without `--export-all-symbols` — so the spelling
  cannot be assumed. The probe puts its target in **its own translation unit**
  with the same annotation, links it as the real build does with `$LTO`,
  **calls through the pointer**, and compares its **output**. Every one of
  those four things was needed: a same-unit target, a NULL-check-only test, no
  LTO, or an exit-status test each passed a combination the real binary could
  not use. `-export_dynamic` on MinGW is the sharpest case — it links, and
  produces an executable that runs and prints nothing at all.

  ⚠️ **AND THE THIRD WAY IS A HANG, WHICH OUTPUT CANNOT CATCH — `./vm/build.sh`
  DID NOT FINISH ON LINUX AT ALL.** GNU ld reads `-export_dynamic` as
  `-e xport_dynamic`, the **entry symbol**: it warns `cannot find entry symbol
  xport_dynamic`, links anyway, and the executable begins in the middle of
  nothing and spins at 100% for ever. Apple's spelling was tried SECOND and
  GNU/ELF's third, so the working flag was never reached — with `2>/dev/null`
  hiding the warning and nothing bounding the run, the build simply never
  returned. An hour of a probe at 99% CPU is what named it. The ELF spelling
  goes first now, and a link naming an entry symbol is refused however it is
  spelled; macOS lands on `-rdynamic`, measured still running the C loop
  (0.73 s against 1.27 for `--algol-loop`).

  ⚠️ **THAT IS WHY THIS PROBE HAS NO BOUND AND `collector.sh` DOES.** The same
  rule is already written down one section along — *a collector failure may be
  a HANG, so each run is bounded* — and the probe runs a binary built from a
  flag combination nothing has vouched for, which is strictly the more
  dangerous thing to run. It is not bounded because `timeout` is coreutils and
  macOS does not ship it, so the check here is the warning rather than a clock.
  A portable bound is the better answer and wants more than a line.

  ⚠️ **macOS needs NO flag at all, which is why a wrong one went unnoticed.**
  The lookup succeeds with `-export_dynamic`, with `-rdynamic` and with
  nothing, so the hard-coded flag was never load-bearing here and could not
  fail where it was written.

  ⚠️ **`--algol-loop` RUNS WITHOUT THE C LOOP, and not having it was its own
  gap.** The loop is an optimization over handlers that remain the definition,
  so there has to be a way to run without it — a platform where it misbehaved
  otherwise had no working machine and no way to say whether the loop was the
  cause. It is load-bearing: Fib (27) reads 0.69 s against 1.07 s.
  `CDISPATCH=0 ./vm/build.sh` leaves the loop out of the binary entirely, and
  `Vm.a24` asks `alg_vm_dispatch_present` inside a `try` so such a build falls
  back rather than dying at the first instruction.

  ⚠️ **THREE GREEN STEPS PRECEDED THE FAILURE, and that is the lesson.**
  `algvm --version` does not run the loop and `./test.sh vm/Vm.a24` runs the
  machine's tests under `algc`, which has the Algol-24 one — so **nothing in CI
  exercised the C loop until a program ran**. The two-live-loops arrangement is
  what hid it. And `test "$(...)" = ...` in the workflow hid the output and the
  diagnostic both, so three rounds saw only `exit code 1`.

  ⚠️ **The cost is that giving C a stable name to call FREEZES the
  `Value **cells, Value *args, int32_t count` calling convention**, which was
  private before this and has changed before.

## The bytecode image

**A program can be written out as bytecode and loaded instead of compiled.**
`algvm --emit prog.a24 --out=prog.a24b` writes one and `algvm prog.a24b` runs
it; `vm/Image.a24` is the format and `./vm/image.sh` is the gate.
`finished/PROPOSAL-BYTECODE-IMAGE.md` has the design and the measurements.

**The compile is what it saves, and the compile is nearly all of the
start-up.** The Dew Drop Inn: scan 76 ms, **parse 1,731**, resolve 67, check
104, **emit 1,399** — about 3.4 s before the machine runs one instruction, and
about 13 s on a Pixel Fold. The image is 554 KB, written in 32 ms and **loaded
in 14**, so the process goes from 3.4 s to 0.02.

⚠️ **THE FILE SAYS WHICH IT IS, not its name.** The first four bytes are
`A24B` for an image and anything else is source, so `.a24b` is a convention
and `algvm anything` works either way. `IsAnImage` reads the whole file to
ask, which costs a source run one `fread` and saves an image from being read
twice.

⚠️ **AN IMAGE IS NOT A SEED AND IS REFUSED BY ANY OTHER BUILD.** An opcode's
NUMBER is not interface — this file's own advice for adding one is to append it
above `OP_COUNT` and renumber nothing — so the same bytes mean different
instructions in two builds. The release that wrote an image is in its header
and a mismatch says *This image was written by algvm X and this is algvm Y.
Re-emit it.* That answers `finished/PROPOSAL-VM.md`'s open question 3 the other
way from committing one.

⚠️ **THE FORMAT VERSION IS NOT THE RELEASE, and they answer different
questions.** The release says whether the BYTECODE is this machine's; the
format version says whether the WRAPPER around it is. A reader that could not
tell them apart would report an encoding it cannot read as a stale program.

⚠️ **`--test` IS A SECOND IMAGE AND CANNOT BE THE SAME ONE** [TST-003]. Under
`--test` a unit's bare statements are not compiled and its test bodies are, so
what is in the chunk differs — `--emit --test` writes a test image and asking
for the wrong mode is refused by name. Worth the second artifact for R-19's
reason: nothing ran `algvm --test` until a crash in the machine's own emitter
was found downstream, and a three-second wait per run is part of why.
`lobby.a24`'s 151 tests run identically from an image and 2.5 s faster.

⚠️ **THE IMAGE CARRIES THE SOURCE'S PATH so that a failing test names it.** A
test report names its ROOT file, and an image naming itself there would make
the two reports differ over a path rather than over a test. Found by reading
the reports rather than by anything going red — every test passed either way.

⚠️ **A BACK-REFERENCE IS WHAT KEEPS THE OBJECT GRAPH'S SHAPE** rather than
merely its contents. A built-in held as a value is ONE value per name —
`Length = Length` is true and these compare by identity [VAL-011] — so a fresh
`VmBuiltin` per constant would answer false where the compiler's interning
answers true. Writer and reader keep the same list of objects in the order
first seen, so an index means the same object on both sides without being in
the file. A **List** constant is written out every time instead, because no
program can reach one: they are a named call's argument names and a subrange's
bounds, read by the machine alone.

⚠️ **AN INTEGER IS UNBOUNDED, so no fixed field holds every one** [LEX-018].
One past four bytes goes as its decimal digits and is rebuilt by arithmetic —
`Val` would answer a Double [RT-009] and round it.

⚠️ **`Count` BYTES OF CODE AND NOT `Code.Length`.** A chunk's Buffer is longer
than its instructions, the slack being what `Write` appends into, so writing
all of it would put the last doubling's leftovers between one chunk and the
next. There is a unit test on exactly that: the round trip would otherwise
succeed and the file would simply be bigger than the program.

⚠️ **A CHUNK OF NO CODE STILL NEEDS A BYTE.** `Buffer (0)` has no bytes at all
and the C dispatch loop takes their address, so an `external` declaration's
empty body is given one byte it never reads.

⚠️ **NOTHING IS WRITTEN FOR CLASSES, ENUMERATIONS OR SUBRANGES**, and that is
the machine's existing design rather than a shortcut: a class is built at run
time by `OP_CLASS`, `OP_METHOD` and `OP_FIELD`, an enumeration by `OP_ENUM`,
and a subrange by `OP_SUBRANGE`. `vm/Vm.a24` already says that is what keeps a
chunk self-describing, and this is the first thing to depend on it.

⚠️ **`./vm/image.sh`'S ORACLE IS THE MACHINE ITSELF, not the fixtures.** The
question is whether a program loaded from a file answers what the same program
compiled answers, so each case is run both ways and compared. The fixtures are
the wrong oracle twice over: a case the emitter refuses by name has no recorded
output, and a case whose fixture records a build without foreign calls
describes neither run — both of which `vm/conform.sh` has to work around.
Currently **222 identical to the compile, 63 refused before emitting, 0
diverged**.

⚠️ **A CASE REFUSED BEFORE EMITTING IS STILL COMPARED**: the program never got
as far as an image, so what is checked is that `--emit` refuses it exactly as a
run does. And the script **builds its own machine**, because a stale one passes
this check perfectly — it would write an image and read it back with the same
wrong opcodes.

⚠️ **WHAT IT CANNOT CHECK is a program printing its own name.** `ParamStr (0)`
is the image's path where a compiled run answers the source's [RT-013]. Two
corpus cases reach for it and both ask only whether it is non-empty, so nothing
had to be rendered away — a case that printed it would need the treatment
`render()` gives a `[WARN]`.

⚠️ **NOTHING CHECKS THAT AN IMAGE IS NEWER THAN ITS SOURCE**, because the
language cannot ask a file its age. So a stale image runs stale code until it
is re-emitted, which is a hazard the format cannot close on its own.

## The collector

⚠️ **ALL THREE PROCESSORS COLLECT, and the interpreter's refusal was stale.**
`Collect ()` is a request [RT-029] and every processor now honours it. The tree
walker answered `0` until v0.2.4, reasoned as *"its live values sit in C locals
all through a recursive evaluator"* — true when written, and overtaken by the
shadow stack: the walker is itself a compiled Algol-24 program, so its
evaluator's locals are exactly what the collector walks. Removing the refusal
released **1,400,104** objects where it had answered 0, with all 275 corpus
cases byte-identical to the run that declined.

⚠️ **The COMPILED back end has had a precise collector since v0.2.0, and
`collector.sh` tests it and nothing else.** This is easy to misremember as a VM
feature: it is not. `CEmitter` emits the roots and the shadow stack, and the
VM's roots come free from that because `Slots`, `GlobalCells` and the frame
arrays are module-level variables of `Vm.a24`. A program may depend on neither
the count nor on anything being freed: `Collect` changes how much memory a
correct program uses and never what it computes.

⚠️ **GROWTH DECIDES WHEN, FOR ALL THREE PROCESSORS, since v0.8.11.** A
collection runs once the heap has grown by what was alive after the last one,
and by `COLLECT_FLOOR` (4 MB) at least. The walker's 200,000 statements, the
machine's 2,000,000 instructions and compiled code's 100,000 iterations are
gone: a count cannot control a heap whose size is what the program holds.
`alg_safe_point` still says WHERE, and is the only place a collection happens.

⚠️ **THE FLOOR TRADES HOW OFTEN AGAINST HOW LONG.** On `prism`'s benchmark at six
carriers 4 MB stopped 655 times for 3.2 ms each, and 16 MB 238 times for 6.5.

⚠️ **`ALG_COLLECT_EVERY=N` AND `--collect N` STILL ASK FOR AN INTERVAL, and 0 for
none.** That is for asking whether the collector is involved in a fault, where
the schedule has to repeat. `--collect` calls `alg_own_collection`, so there is
one driver and not two.

The claim this replaces said automatic collection was UNSAFE and named the Inn
failing as `Only instances have properties.` Disproven, most likely by the
precise-roots and shadow-stack work that landed after it was written — exactly
the missing-root class it described. The note that replaced *that* one said
flipping the default was unlicensed because the evidence was "a scripted walk,
headless video, one path through the game". That is what the flip answered:
**the whole corpus (0 diverged), `algol24-library`'s suite across every
unit, shroom-slots' `verify.a24` 59 lines identical to the interpreter, the
compiler's own self-compile byte-identical, and the Inn closing cleanly at 400
frames — 19 fps against 20.** An explicit `Collect ()` was always unaffected
and works either way.

⚠️ **`ToUpper` AND `ToLower` INTERN THEIR ANSWERS, because the arena never
frees and a fold is a COPY.** That made the cost proportional to the number of
CALLS rather than to the number of distinct strings — and the machine folds a
name for every member read and every built-in call, so a loop containing one
call to a built-in grew without bound. It took `shroom-slots` to 10.1 GB on a
15.6 GB device, where the low-memory killer took it with no error and nothing
in the crash buffer, because nothing had gone wrong in the program. R-18.
`folded` now keys a 4096-slot table on the input bytes; the minimal case goes
from 64.5/111.0/173.0 MB at 1/4/8 M calls to **flat at 49 MB**.

⚠️ **THE KEY IS A COPY OF THE INPUT, and the table is BOUNDED by overwriting.**
A Buffer's bytes move when it grows and `Free` releases them, so storing the
caller's pointer would compare against memory that had become something else.
And the input may be program DATA rather than a name — a program folding a
million lines must not fill the table — so a slot is overwritten rather than
chained: a hot name keeps its slot, cold text pays the copy it would have paid
anyway. Eviction FORGETS rather than reclaims, since the arena cannot.

⚠️ **4096 slots is enough, measured: 65536 changes nothing.** So the Inn's
remaining growth is not this table thrashing.

⚠️ **R-18's own minimal case was NOT minimal, and the List in it was
incidental.** It reported a List that "does not give its memory back", and
both free lists round-trip perfectly — 83,430 item blocks and 83,622 object
bodies returned per sweep and fully consumed by the next cycle. A loop
containing `Length ('abc')` and nothing else leaks at the same rate.

⚠️ **WHAT FOUND IT WAS A HISTOGRAM OF ARENA REQUESTS BY CALL SITE**, after
reading got nowhere. Sizes alone said 8–15 bytes and that was not enough; a
`__LINE__` histogram named the line in one run. Worth repeating for the next
arena question: `obj_alloc` and the items array showed flat while one line
climbed by exactly 2 per iteration.

⚠️ **COMPILED ALGOL-24 COLLECTS AUTOMATICALLY NOW, at the top of every loop
body.** It used to collect only where a program called `Collect` itself, so
R-18's case compiled was 156.8/611.8/1222.4 MB at 1/4/8 M lists; it is **flat
at 17.4 MB**. `alg_safe_point` is `static inline` in `algol.h` and
`CEmitter.EmitSafePoint` puts one at the top of each loop body — both forms,
`WhileStmt` and `ForInStmt`.

⚠️ **THE EMITTER HAS TO PLACE IT, because the runtime cannot know where it is
safe.** An intermediate inside one expression is in no local and registered
nowhere — `alg_add(v_t, alg_text_length(alg_str(v_i)))` holds a string the
shadow stack cannot see — so collecting from `obj_alloc` would sweep a value
in use. At the top of a loop body every live value is a registered local or a
module-level root, which is the compiled equivalent of the machine's
top-of-dispatch-loop and the walker's statement boundary. A `for ... in`'s
snapshot is safe there because `DeclareLocal` roots it.

⚠️ **A LOOP IS THE ONLY SHAPE THAT ALLOCATES WITHOUT BOUND**, which is why
this is per iteration rather than per statement. The tree walker ticks per
statement because it has no cheaper boundary; compiled code has one.

⚠️ **It makes the compiler 24% LIGHTER at no cost in time**, measured
interleaved: `algc --compile compiler/Main.a24` goes from 77.8 MB to **58.9**,
and 2.91 s either way.

⚠️ **AN EARLIER FIGURE SAID THE PEAK DID NOT FALL, and it was measuring the
wrong binary.** Generation 2 is emitted BY generation 1, so it *emits* safe
points without *containing* any — only generation 3 collects while it
compiles. Comparing gen1 against gen2 compares two binaries that both lack
them. After a reseed the real comparison is available and goes the other way.
Anything measuring a change to CEmitter must reach the generation that
contains it.

⚠️ **The Inn is 81% better and not flat.** Growth over 1000 frames falls from
229 KB a frame to **43**, and peak drops about 540 MB, measured interleaved.

⚠️ **THE REST OF IT IS TEXT, AND A STRING IS NOT COLLECTABLE.** The same
histogram found the remaining 43 KB a frame in three lines, and they are one
family: `as_text` rendering an Integer (`arena_alloc(24)`, +977,722 over 1200
frames), string **concatenation** (`arena_alloc(max(64, (need+1)*2))`,
+587,164), and `file_read_line` (128 bytes a line, +116,281). Measured on
minimal cases, both unbounded and linear:

| | per call |
| --- | --- |
| `Str (N)` in a loop | **23 bytes** |
| `'row ' + Str (N) + ' of many'` | **84 bytes** |

⚠️ **THREE OF THEM WERE SCRATCH RATHER THAN RESULT, and those are fixed.**
A render and a line-read allocate a working buffer whose answer is consumed at
once, so neither needs the arena:

| | before | after |
| --- | --- | --- |
| `Str (N)` | 23 bytes a call | **7.8** |
| `'row ' + Str (N) + ' of many'` | 84 bytes an iteration | **38** |
| the Inn's arena | 119 MB, +43 KB a frame | **68 MB, +20** |

`as_text` renders an Integer into one of **four rotating scratch buffers**
instead of `arena_alloc(24)`; `file_read_line` keeps **one buffer it reuses**
rather than taking 128 bytes a line and another 256 when a line outgrows it;
and `concat`'s floor went from **64 bytes to 32**, which was most of its cost
for short text while still leaving a short result twice the room it asked for.

⚠️ **A SCRATCH ANSWER MUST BE COPIED BEFORE IT BECOMES A VALUE**, and that is
the whole hazard. `alg_str` copies at the length the render actually had, and
the `ToString` property goes through `alg_str` for the same reason rather than
calling `alg_string(as_text(...))` — which would have left a Value pointing at
a buffer the next four renders overwrite. Text itself never uses scratch: it
answers its own durable bytes, which is why `concat`'s left-and-right pair and
the FFI's eight marshalled strings are safe.

⚠️ **DOUBLING SURVIVES, and it is what the floor protects.** Repeated `+` stays
linear because the slack is what the in-place extension writes into — 400 k,
800 k and 1.6 M appends measure 0, 0.01 and 0.03 s, where a quadratic would
show sixteen times. Lowering the floor further would start to cost that.

⚠️ **The Inn's RSS barely moves while its ARENA halves**, which is the measure
to trust here: RSS is dominated by SDL and lags the arena's reservation. 13.4
KB a frame of RSS against 43 of arena before; 12.5 against 20 after.

⚠️ **INTERNING CANNOT FIX THE REST, which is what makes it structural rather
than another R-18.** Folding repeats — the machine folds the same handful of
names forever — so a table of answers bounds it. `Str (N)` for varying N and
`A + B` for varying text produce a DIFFERENT answer every time, so a cache
only delays the growth.

The reason is one sentence: a `VAL_STRING` carries a raw `const char *` into
the arena **with no owning object**, so the collector has nothing to sweep and
the arena never frees. Every `Str`, every `+`, every `Copy` and every fold is
held for the life of the process. Making strings collectable means giving them
an owner the registry can walk, which is a change to the value representation
and wants a proposal rather than a patch.

⚠️ **`Buffer` IS THE EXISTING ANSWER and the note recommending it undersells
why.** CLAUDE.md has long said to accumulate text with `Buffer` "for anything
large" on the grounds that `+` is linear — the stronger reason is that a
Buffer's bytes are **malloc'd and explicitly freed**, so a Buffer is the only
text in the language whose memory comes back.

⚠️ **The registry must be COMPACTED by the sweep, or collection costs O(every
object ever allocated).** Keeping released objects registered made clearing
marks and sweeping both walk the whole history, so each collection grew slower
than the last and the Inn could not finish 120 frames. A released object leaves
the registry and `obj_alloc` re-enters it if it is ever handed out again.

⚠️ **A free-list link must not go in the object's FIRST word.** `seq_recycle`
puts one there because a bare block has no header to protect; an OBJECT does.
Writing it at offset zero put it straight over `type`, `marked` and `dead` —
destroying the `dead` flag the line above had just set, so the next collection
read a garbage byte and released the same object twice. It goes after
`sizeof(Obj)`, where every object has at least a pointer.

⚠️ **VM startup dominates a short run and is not the frame cost.** 10 frames of
the Inn is 488 ms of frames inside a **41.5 s** process: the machine compiles
the whole program first. Quote the game's own `frames`/`rate` lines, never
process wall time.

⚠️ **Roots are PRECISE because a module-level variable is a C static.**
`CEmitter` emits `static Value *roots_<Unit>[]` of their addresses and calls
`alg_roots` in `init_<Unit>()`. No stack scanning, no guessing — and the VM's
roots come free from it, because `Slots`, `GlobalCells`, `Cells` and the frame
arrays are module-level variables of `Vm.a24`. The VM's *structures* need no
tracer either: `Chunk`, `VmFunction` and `VmClass` are ordinary classes, so
they arrive as `OBJ_INSTANCE` and the generic slot walk covers them.

⚠️ **A released object KEEPS its registry slot, so it needs a `dead` bit.** It
keeps its place in the arena and may be handed out again, so without the bit
the next collection finds it unmarked and releases it twice — one block on a
free list twice, handed to two owners. And `obj_release` must set that bit
FIRST, because it recycles the owned block before discovering whether the
object's own body has a size class, and an early return would otherwise leave
a recycled block for the next sweep to recycle again.

⚠️ **The owned block is where the memory is.** A List's `items` array is 392 MB
of the compiler's arena against 183 MB for the headers, so a sweep hands the
array back to `seq_recycle`'s size-class lists — the same lists a growing List
draws from. Measured: a program keeping one List and abandoning 100,000 peaks
at 17.50 MB uncollected and **1.39 MB** collecting every 1000 iterations.

⚠️ **A Buffer IS swept now, and `Free` is how a program releases one EARLY.**
Its bytes are malloc'd, so `obj_release` frees them rather than handing a block
to a spare list. The claim this replaces — that an object the language can
already release is not the collector's business — was true of nothing: it meant
a body per Buffer was permanent, which `collector.sh`'s `flat-text` now
catches.

⚠️ **A SUSPENDED EXECUTION'S RENDERS MUST BE MARKED, AND EXCHANGING THEM WAS
NOT ENOUGH.** A render is text no Value owns, so nothing marks it and
`text_sweep` frees every block it cannot reach — the one execution whose
renders are safe is the RUNNING one, whose `renders_forget` releases them a
line before the sweep. A suspended one's were simply swept. `Str` of a
collection whose element renders through a `ToString` that gives way holds a
PARTIAL render across the resumer's safe point: the machine exited **139**
there, and under `ALG_POISON=1` the render came back with its first byte
poisoned. `mark_object` marks them now, and the concat tail is DROPPED there
rather than marked — which is what `text_sweep` does with the running
execution's, since after a sweep the block may be on a free list and extending
it would write into released text.

⚠️ **AND THE SWAP ITSELF IS LOAD-BEARING, SEEN RED FOR TWO OF THE THREE TEXT
PIECES.** With `renders` left out of the exchange the machine answers an EMPTY
render; with the concat tail left out, two coroutines each appending 20,000
times cost **1062 MB of text against 0.3** — the quadratic cliff the doubling
exists to prevent, and the number behind the design's "worth switching for the
cost alone". The tree walker survives the render one, because its collections
render in Algol-24 rather than through the host's `as_text`: this is the
machine's hazard and compiled code's.

⚠️ **AN OBJECT BODY PAST THE LAST SIZE CLASS IS NEVER HANDED BACK OUT, and one
kind grew past it in silence.** `obj_class_of` answers -1 above the cap and
`obj_release` drops the body: it keeps its arena bytes for the life of the
process. 24 classes is 192 bytes, which every object here fitted until
`ObjCoroutine` arrived carrying its four render buffers inline — about 450
bytes, so **every coroutine a program made cost one body permanently**, which
is exactly what a scheduler does per thread. Making and abandoning coroutines
read 1, 9 and 88 MB of arena across three scales; it reads 1.0 at all three
now. The cap is 64 and a `_Static_assert` holds it, so the next large body
fails to compile rather than leaking.

⚠️ **`collector.sh` HAS A SECOND SCALE CASE FOR IT, because output cannot see
any of this.** `flat-coroutines.a24` suspends one with live locals and an
unfinished render and abandons it, and the memory the runtime reports must be
the same at two scales ten times apart — `flat-text`'s bargain applied to
stacks. **Its body captures nothing, deliberately**: a nested body that
captures a variable grows the arena at this scale with NO coroutine in the
program at all, which is a separate and still-open thing, so capturing here
would fail the case for a reason it is not about.

⚠️ **A RUNNING COROUTINE IS A ROOT, through `AlgStacks.coroutine`.** While a
coroutine runs, its object's `own` holds the RESUMER's record, so the resumer's
locals were reachable only through the coroutine and the coroutine, often, only
through them: a cycle nothing rooted. A collection inside it released it and
unmapped the stack it was running on, on the machine and compiled, from 0.7.0
to 0.8.12. The record names its coroutine and is exchanged with the rest, so
marking any record marks the chain. `algol24.com` found it, and
`conformance/0275` is the case. **Poisoning cannot catch it**: the release
itself unmaps the stack, so nothing is ever reused.

⚠️ **A COLLECTION THAT CAME DUE BY GROWTH IS MARKED IN SLICES, SINCE 0.9.0.**
It stops the world for about 2 ms (`ALG_SLICE_US`) at a time, from what was
reachable when it began, until a slice finds nothing left to mark; what is made
meanwhile is born marked. The segments no carrier is filling are swept after
the stop, on a thread of the runtime's own with carriers and at the program's
own safe points without, and each carrier sweeps its own text at its next safe
point. `Collect` and an asked-for interval still collect in one stop, and
`ALG_INCREMENTAL=0` turns it off. `prism`'s P-127, and the later sweep is their
edit 17.

⚠️ **EVERY STORE THAT OVERWRITES OR REMOVES A VALUE IN AN OBJECT CALLS
`alg_losing` FIRST**, in `algol.c` and in `algol.h`'s cell writes, and a store
site added without it sweeps a live value arbitrarily later. A root needs none.
`ALG_INCREMENTAL_CHECK=1` walks what is reachable before each sweep and faults
naming what was missed and its holder; `collector.sh` runs every case that way
too, and `carriers.sh`'s check 23 runs four carriers so.

⚠️ **A PROBE OF THE BARRIER MUST MOVE A VALUE BETWEEN TWO CONTAINERS.** Moved
within one, it is marked wherever it goes along with the container, so the
first carrier probe stayed green with the barrier taken out. Two lists and a
swap between them went red at once.

⚠️ **WHAT IS BORN WHILE MARKING SETS NO DUE POINT.** It lives a cycle longer,
which is the price, but counted as alive it pushed each due point out and the
next further: `growth` went from 142 MB to 276. The due point is taken from
the heap when marking began, and the slices are paced by growth as well as by
time. And a later sweep's due point counts what it FREED, not the heap when it
ends, which holds what the program made meanwhile.

⚠️ **TEXT IS FREED OUTSIDE THE STOP NOW, so a cache keyed on a text address is
checked at its lookup and never cleared from one place.** Each carrier sweeps
its own text at its own safe point while the others run, so a table cleared in
the stop refills before the blocks it names are freed, and a shared table
cleared by one carrier is torn under another's lookup. `text_cache_renew` is
the shape: per carrier, comparing `text_sweeps`, which every sweep moves first.
`prism`'s per-class member caches met both halves, as `Undefined property`.

⚠️ **EVERY CARRIER'S FOLD CACHE IS A ROOT, and only the collector's was.** A hit
hands its answer out as a Value, so text held through a cache alone when a
collection starts can be stored anywhere after, and its slot taken before the
owner sweeps. While only the collector's text was swept, nobody else's cache
mattered; sweeping every carrier's made it a wrong answer on `prism`'s works
carriers. `carriers.sh`'s check 24. **SWEEPING SOMETHING NEW EXPOSES WHAT NOTHING
MARKED**: ask what held text that was never freed before.

⚠️ **THE OPENING STOP COSTS THE SIZE OF THE ROOT SET, and a hold stack that only
grows is paid there.** `mark_roots` is not sliced. `prism`'s hand-written
dispatch loop called the selection functions straight from C and never put
`alg_hold_top` back, about 8 holds a call: 8.5 million after four minutes, and
an opening stop of 42 ms where every slice kept its 2 ms. Ours has no such
path, a handler resetting its own holds at each statement. Count the roots by
kind before timing them.

⚠️ **`ALG_PROFILE=path` WRITES A LINE FOR EACH STOP**, with what it spent
reaching the stop, on its roots, marking, and sweeping objects and text, and a
line for each sweep that ran after one. That is the collector's part of
`finished/PROPOSAL-PROFILER.md`. The five
`alg_profile_*` entry points give a window of a run, and `algol24-library`'s
unit finds them BY NAME at run time, so they are never renamed. Off, it is one
relaxed load per stop and no clock read. `carriers.sh` holds both.

⚠️ **`A.?B` STOPS ITS CHAIN WHERE `A` IS NIL** [EXP-025], and it is two nodes
that each behave as a grouping: `GuardExpr` around the receiver and `ChainExpr`
around the chain. A pass that takes `(A).B` takes it, so a new pass needs
`VisitGuard` and `VisitChain` and nothing in its member read. The tree walker
hands a private `ChainStop` up to the `ChainExpr`; the machine jumps with
`OP_JUMP_IF_NIL`, leaving the nil; C tests a held temporary in a conditional.

⚠️ **THE RECEIVER MUST BE THE FIRST THING A CHAIN PUSHES ON THE MACHINE.** The
jump leaves one value, the nil. An emission that put anything beneath a
receiver would leave it there.

⚠️ **THE MACHINE NAMED THE MEMBER FOR A VALUE THAT HAS NONE.** Nil, a Boolean, a
Char and a subprogram are `Only instances have properties.` on the other two;
no case read a member of one until `.?` made a nil receiver something to write
a case about. `NoMember` words it, `conformance/0278`.

⚠️ **A CHECK THAT COUNTS WHAT HAPPENED IN A FIXED AMOUNT OF WORK IS A CHECK OF
THE SCHEDULER.** `carriers.sh`'s churn made 2000 collections and wanted 200
registrations: 50 ms on Linux, and 36 to 783 from one binary. It collects until
200 have registered now. Since 1330dc6 a carrier there waits longer to enter
under back-to-back stops, 2.6 s against 0.2 for 2000; why is not known.

⚠️ **ON THE MACHINE A PROFILE SAMPLES THE PROGRAM'S OWN STACK**, which no native
profiler can: it sees `alg_add` and `f_push`. The runtime counts periods and
the machine OFFERS a walker (`alg_profile_offer`, from `vm/entry.c`), so the
runtime still knows nothing of the machine. Compiled code offers none and has
no samples, its subprograms being C functions a native profiler names.

⚠️ **THE REQUEST TRAVELS IN `alg_carrier_stop`, bit 2**, the word a safe point
already loads, so a run that does not profile pays no new load. `world_stop`
and `world_go` set and clear bit 1 alone now. Measured at nothing on a 4.3 s
run, on and off interleaved.

⚠️ **A CARRIER COUNTS THE PERIODS IT MISSED**, and gives them to its stack under
`[foreign: symbol]`, `[blocked]`, `[stopped]` or `[collecting]` on its way
back. So with the sampler's bit never raised, a program that prints still has
every period, all under `[blocked]`: the check for stacks is the one that names
a FUNCTION, and the other stays green.

⚠️ **A PERIOD IS WHAT THE CLOCK SAYS IT WAS.** A sleep of 1 ms measured 1.5 on a
loaded machine, so the report multiplies by the measured period and prints both.

⚠️ **AN ALLOCATION IS SAMPLED AT A RANDOM INTERVAL THAT AVERAGES N, never at N.**
A loop making a List and a piece of text each pass makes them in step, so
every 4096th thing was the text: 800,000 pieces of text and not one List.
`ALG_PROFILE_ALLOC=N`, 4096 by default, 0 for none. Off, an allocation pays one
relaxed load: `algc --compile compiler/Main.a24` reads 1.59-1.60 s before and
1.60-1.62 after, interleaved. On the machine a guest object is a `VmInstance`,
the runtime knowing no other class for it; the stack names what made it.

⚠️ **A REPORT COPIES UNDER `profile_lock` AND NAMES WITHOUT IT.** Naming runs the
machine's own code, which allocates and reaches safe points: a sample there
asks for the lock, and a collection there waits for it to mark what the
samples name. The first version held it across both and no gate met it.

⚠️ **A SLICE CANNOT STOP INSIDE ONE OBJECT**, so a List of 400,000 items is a
4 ms slice whatever the budget. Resuming partway would skip an item a removal
shifts below the cursor.

⚠️ **AN ASSIGNMENT BEFORE A SHELL FUNCTION CALL OUTLIVES THE CALL.** `/bin/sh`
keeps it set, and exported, so `carriers.sh`'s check 2 wrote
`ALG_COLLECT_EVERY=5000 bounded ...` and every later check collected at that
interval, chosen by nobody. Check 23 found it by marking in one stop. Counting
each probe's collections both ways decided the repair: 7 and 13 lost tens of
thousands they say they do not need, and 14 and 15, which hold a root table and
the machine's collection tick, ask for the interval now. Put such an assignment
in a subshell.

## The text heap

⚠️ **EVERY STRING AND CHAR IS COLLECTABLE, and text used to be permanent.** It
came from the arena, which never frees, so a program building one string a
frame grew until the operating system killed it — `shroom-slots` R-18, whose
floor turned out to be lower than the `folded` cache it was first traced to.
`finished/PROPOSAL-COLLECTABLE-TEXT.md` is the record, including the two
attempts that were built and withdrawn.

⚠️ **A `Value` STILL CARRIES `const char *string`, which is the whole reason
this is small.** The pointer is the payload and an eight-byte header sits
immediately before it, so all thirty places that read a string's bytes are
unchanged — only construction, marking and sweeping moved. The two withdrawn
attempts each gave text an `ObjText` of its own and touched every reader.

⚠️ **ONE function sets a text Value's bytes, and that is the invariant marking
depends on.** `text_value` is the only assignment to `.string` in the runtime
— `grep '\.string *='` says so — which is what makes `text_head(v.string)`
safe in `mark_value`. A Value pointing anywhere else would have the collector
writing its mark into whatever lies eight bytes before it.

⚠️ **A LITERAL IS INTERNED BY ITS ADDRESS**, not by its bytes. Generated code
calls `alg_literal` with a C static whose address is stable for the run, so one
permanent copy serves every call — and the hash MIXES the low bits, because
shifting them away assumes distinct literals are eight-byte aligned and
`ascii_one` is a `[128][2]` array whose rows are two bytes apart.

⚠️ **A BLOCK ABOVE 512 BYTES BANDS TO THE NEXT POWER OF TWO**, wasting up to
half, and that is what makes a large block REUSABLE. Sizing those exactly
would mean a long string released is never handed out again — a leak for any
program reading a file line by line.

⚠️ **A RENDER is text no `Value` owns**, which is what `as_text` answers for a
collection or a `Buffer(12)`. Those are released at the next safe point, which
is sound for the same reason the temporaries gap was survivable: a collection
happens only between statements, and a render is produced and consumed inside
one expression. An Integer still renders into a rotating scratch buffer and
allocates nothing at all.

⚠️ **`Str` ON SOMETHING ALREADY TEXT MUST NOT COPY, and one line that did cost
EIGHT GIGABYTES.** `Str` only widens a Char to a String there [TYP-003] — a
change of tag and not of bytes — and the compiler calls it on nearly every name
it handles, including whole emitted units. Routing it through `alg_string_n`,
which copies into the heap, took `algc --compile` of its own sources from 53 MB
to 6.9 GB: **471,174 copies averaging 18 KB**. It is also what the two
withdrawn attempts were really measuring, and why both concluded the wrong
thing.

⚠️ **What found that was ATTRIBUTION, after reasoning had failed three
times.** A per-call-site histogram of the heap's own allocations named
`alg_string_n` in one run; the list of its callers in `algol.c` is short enough
to read. Two rounds of guessing had already landed on the chunk displacement
(real, worth 0.2%) and on `concat`'s doubling (six big allocations in the whole
run).

⚠️ **`ALG_MEM_REPORT=1` writes what the heap and the arena hold at exit**, and
it earns its place: the figure above is what it printed. Chunks, room, bytes
used, bytes live and the sweep count, plus the arena's total. It costs one
counter per CHUNK.

⚠️ **THE FOLD CACHE'S SLOTS ARE ROOTS, and permanent was a leak.** `folded`
remembers an answer per input; overwriting a slot forgot its key and its answer
where nothing could free them, so two million different inputs left two million
answers behind — 61 MB of live text in a battery written to prove there was
none. The occupied slots are marked instead, so an evicted entry is simply no
longer marked and a Value still holding an answer keeps it through the ordinary
root path.

⚠️ **A FILE OWNS ITS LINE BUFFER, and a shared one could not be returned.**
`lookahead` holds a line until a later statement consumes it, so a copy per
line was the price of sharing — and a program reading a large file paid it per
line and never got it back. Per file there is no copy at all: nothing points at
the buffer while `looked` is false.

⚠️ **A STORED `const char *` MUST BE COPIED OUT OF THE HEAP.** An `ObjFile`
keeps its name for as long as it is open, and the Value it came from may be
swept long before — so `file_name_argument` copies into the arena, where a
handful per program is the right trade.

⚠️ **AND ANY CACHE KEYED ON A TEXT ADDRESS MUST BE DROPPED WHEN THE BLOCK IS
RELEASED, which is the one thing the heap changed about an address.** While
text came from an arena that never freed, a pointer identified its bytes for
the life of the process — so (pointer, byte length) was a safe identity, and
`text_info` cached a string's character count and its all-ASCII flag under
exactly that key. A recycled block breaks it: a different string of the same
BYTE length arrives at the same address and is answered with the old one's
count. `text_cache_renew` drops the whole table when a collection has happened since,
whoever's it was [v0.8.10].

⚠️ **IT TAKES A MULTI-BYTE CHARACTER TO SHOW AT ALL**, which is why one
program found it and no gate did. In all-ASCII text the character count IS the
byte count, so a stale entry answers the same number and nothing is wrong.
`algol24.com` D-3 is the report: one line in 27,875, where
`bytes=41 cached(ascii=0 chars=39) real(ascii=1 chars=41)` — a 41-byte line
carrying one em dash is 39 characters, and the plain-ASCII 41-byte line that
landed on its block afterwards was answered 39 and came back two characters
short. Twelve stale hits in a 500 KB render, six in each direction.

⚠️ **WHAT FOUND IT WAS RECOMPUTING ON A CACHE HIT AND COMPARING**, after three
probes guessed wrong — the first had the direction backwards, the next two had
the right direction and never hit, because reuse at the same address with the
entry still live is a coincidence a small program does not reach. The check
printed the mechanism in one run. `collector/0007` is the case, and it took
the exact byte lengths off that output to be reproducible at all: `Copy` rather
than concatenation, because concatenation reserves slack for the in-place
extension and two strings built that way never land in one size band.

⚠️ **`alg_collect` MUST NOT BAIL WHEN THERE ARE NO OBJECTS.** It returned early
on `obj_registry == NULL`, which skipped the text sweep — and a program that
does nothing but build text allocates no object at all, so two million
discarded strings got not one collection: 138.7 MB where it should be 8.2.

⚠️ **THE TEXT CACHE IS KEYED ON AN ADDRESS AND A BYTE LENGTH, so asking it about
part of a text evicts the whole.** `Pos` counted the characters before its match
through it, which put the prefix in the text's own slot, and every call then
measured all of the text again; a small text landing in a large one's slot did
the same, one `Copy` in 64. A line-by-line read cost the lines times the text
until v0.9.0 (`prism`'s P-109). `utf8_chars_in` asks nothing of the cache now,
a text of 4 KB or more has a table of its own, and the cursor steps backward
as well as forward. `defects.sh`'s P-109 is the bound.

⚠️ **`ALG_TEXT_CHECK=1` RECOMPUTES WHAT THE CACHE ANSWERED and faults where
the two disagree**, which is what `ALG_POISON=1` does for a released object
body. It exists because the wrong answer is otherwise INVISIBLE: a stale
character count is a plausible number, it truncates one line in a megabyte,
nothing crashes, and the program that notices has to be rendering enough text
to hit the coincidence. It costs one `getenv` per cache HIT, which is already
the path that does no work.

⚠️ **IT IS A DIAGNOSTIC AS MUCH AS A GATE, and that is worth being honest
about: nothing in this repository's harnesses trips it today.** `collector.sh`
runs every case a third way under it, but the coincidence it catches — a block
recycled at the same address with its cache entry still live — is one a small
program does not reach. D-3 was found by a program in ANOTHER project rendering
half a megabyte of mixed text, and this repository has no equivalent. So
`collector/0007` is the regression gate; this is what makes the next one of
its class cost one run instead of an afternoon.

⚠️ **`ALG_POISON=1` COVERS TEXT**, filling a released block with `0xDD` and
withholding it, which is the same *marking is wrong* / *reuse is wrong* split
the objects have. It is how the first bug in this work was localised in one
run — and the probe that found the SECOND needed a stale READ to be caught
rather than a released one, because a short string read from a reused block
sees the free-list pointer, whose bytes include zeros.


## Commands

Build the compiler from the seed (needs only a C compiler; ~2 s):

```sh
./bootstrap/build.sh          # -> bootstrap/algc
./bootstrap/build.sh --ffi    # ... able to call C, needs libffi
./vm/build.sh                 # -> vm/algvm, which ALWAYS calls C
```

⚠️ **`bootstrap/algol.c` HAS SIX CONFIGURATIONS AND ALL SIX MUST COMPILE
CLEAN, which is four more than were ever checked.** After touching it:

```sh
for v in "" "-DALG_FFI" "-DALG_NO_COROUTINES" "-DALG_FFI -DALG_NO_COROUTINES" \
         "-DALG_CARRIERS" "-DALG_FFI -DALG_CARRIERS"; do
    cc -std=c11 -O2 -Wall -Wextra $v -c -o /dev/null bootstrap/algol.c
done
```

⚠️ **THE CARRIER PAIR IS WHAT THE BUILDS ACTUALLY SHIP, and the no-carrier half
is now the one nothing runs.** Both build scripts define `ALG_CARRIERS`, so the
configuration this list calls "(default)" reaches only a program compiled by
hand — which is the inversion of the `ALG_NO_COROUTINES` case above, where the
flag exists to make an unreachable half buildable. Here the flag's ABSENCE is
the unreachable half, so it is the one to read when changing anything guarded.

⚠️ **A CONFIGURATION NOBODY COMPILES IS A CONFIGURATION THAT IS BROKEN**, and
the stack switch is the case that proved it. `ALG_COROUTINES` is derived from
the PLATFORM, so the no-switch half of that `#if` is unreachable on every
machine this repository is developed on — this one and the Linux container
both being aarch64. `as_coroutine` sat inside the gate while three members
outside it called it, and the first compiler to say so was **MinGW in CI,
after a green pull request and a release commit**. `-DALG_NO_COROUTINES` exists
to make that half buildable in one command; the flag is for checking, and the
platform decides what actually ships.

⚠️ **AND AN ARM THAT NOTHING RUNS PASSES CI, which is the same lesson one turn
further on.** All three switches — AArch64, x86-64 SysV and Microsoft x64 —
are written now, and the Windows one went GREEN on the run that first carried
it, because no test block on any platform makes a coroutine: green meant the
assembly assembled. The step that resumes one, yields two frames down, closes
it and raises out of it **segfaulted on its first run**, and the cause was
entry parity — a frame handing the body `rsp` congruent to 0 modulo 16 where a
`call` leaves 8, which Microsoft x64 minds because it spills vector registers
with the aligned form. The POSIX arms hand over 0 and work, measured. So: the
arm you cannot run is the one to write to the RULE rather than to what the
other arms get away with, and `windows.yml` must exercise a feature rather
than link it.

⚠️ **AND THE NO-SWITCH BUILD IS WORTH RUNNING, not just compiling.** A
coroutine program there answers `Coroutines are not available in this build.`
and exits 70, which is [INI-008]'s own shape for a build without foreign
calls. The three suites the Windows job runs — the compiler's, the machine's
and the image's — all pass under one, because no test block makes a coroutine.
The corpus is a different matter and is **not** run on Windows:
`conformance/0255`–`0260` need a switch and would fail there.

⚠️ **x86-64 IS TESTABLE HERE, which removes the last excuse for an untested
architecture arm.** Apple Silicon builds one with `cc -arch x86_64` and Rosetta
runs it, so the **x86-64 SysV stack switch** is exercised rather than assumed:

```sh
mkdir -p /tmp/x64 && cp bootstrap/*.c bootstrap/*.h /tmp/x64/
cc -arch x86_64 -std=c11 -O2 -o /tmp/x64/algc /tmp/x64/*.c
/tmp/x64/algc --test compiler/Main.a24          # 252, and the probes agree
```

Worth doing before tagging anything that touches architecture-gated code in
`algol.c`. The colima container is aarch64 too and this repository has no Linux
CI, so without this the x86-64 paths wait for the `x86_64_linux` bottle build —
which runs **after** the tag is pushed, making a failure there a 0.7.1 rather
than an amended branch.

⚠️ **AND WINDOWS NEEDS NO WINDOWS MACHINE EITHER.** The switch is a string in
`algol.c`, so writing one wants the ABI and nothing else, and
`.github/workflows/windows.yml` builds both binaries on a runner and runs all
three suites. That loop is proven: it is what caught `as_coroutine` on the
wrong side of the platform gate. Write the arm, push a branch, read the run.

Run, test, and compile (from the repository root, so `uses` resolves):

```sh
bootstrap/algc <file.a24>                       # run a program
bootstrap/algc --test <file.a24>                # run its test blocks
bootstrap/algc --test compiler/Main.a24         # the whole compiler suite
bootstrap/algc --compile --out=DIR <file.a24>   # emit C into DIR (must already exist)
bootstrap/algc --compile --test --out=DIR <f>   # emit the tests plus a runner
```

And the machine, which keeps the compile rather than repeating it:

```sh
vm/algvm <file.a24>                             # compile and run
vm/algvm --emit <file.a24> --out=<file.a24b>    # compile and write the bytecode
vm/algvm <file.a24b>                            # load it and run -- 239x faster to start
vm/algvm --emit --test <f.a24> --out=<f.a24b>   # a TEST image, which is a different one
```

⚠️ **`algc` HAS NO `--emit` AND MUST NOT GROW ONE.**
`compiler/VmEmitter.a24` is deliberately unreachable from `Main.a24`, which is
what keeps the machine out of the seed in `bootstrap/` — so the emitting half
of the image lives in the machine's own driver, beside the reading half.

The emitted directory **is** self-contained: `--compile` copies `algol.c` and
`algol.h` in beside the generated files, so `cc -std=c11 -O2 -o DIR/prog DIR/*.c`
is the whole build. `RuntimeFolder` in `Main.a24` looks in three places — beside
the binary, `bin/../share/algol24` for a package manager, and `bootstrap/`
relative to the working directory — because the language has no way to be told
its own install prefix.

⚠️ **An Integer is unbounded** (`LEX-018`): arithmetic past the machine width
grows rather than raising or wrapping, and demotes again the moment a result
fits. There is no build switch.

⚠️ **There is no per-test filter, and no per-file one either.** `--test X.a24`
runs every test block reachable from `X.a24`, its imports included — the
narrowest thing you can run is a leaf module. `compiler/Token.a24` (2 tests) is a
useful fast loop; `compiler/Main.a24` imports everything.

## The harnesses

All of them must pass. They are the definition of done.

```sh
./test.sh          # the unit tests, inline in the source they cover
./conform.sh       # the corpus, under BOTH processors
./spec/spec.sh     # every rule cites something that exists; the release agrees
./fixedpoint.sh    # the seed matches what the compiler emits, and emits itself
./docs.sh          # every unit is documented per spec/DOCUMENTATION.md
./collector.sh     # the collector keeps what a program holds, both ways
./installed.sh     # a program reaches an installed unit by name
./defects.sh       # every defect a project using the language reported
./carriers.sh      # the switch switches, and several carriers answer correctly
```

And the machine's, which `test.sh`'s default root does not reach:

```sh
./test.sh vm/Vm.a24     # the machine's own tests
./test.sh vm/Image.a24  # the bytecode image's own tests
./test.sh vm/run.a24    # all of the machine's, the driver's included
./vm/conform.sh         # the corpus on the machine, both corpora
./vm/image.sh           # the corpus from an image, against the compile
./vm/reference.sh       # every opcode entry agrees with OpCode.a24
```

⚠️ **`vm/Image.a24` IS NOT REACHED BY `./test.sh vm/Vm.a24` EITHER.** It is
imported by `vm/run.a24` and not by `Vm.a24`, so its tests need naming the way
the machine's do — the same trap one level along, and the reason the list above
is no longer "the machine's three".

⚠️ **EVERY SCRIPT HERE IS sh AND awk, AND THAT IS A RULE RATHER THAN A
HABIT.** A C compiler is the only thing this repository needs to build itself,
so a generator or checker that reaches for python quietly makes that untrue —
`docs.sh` has carried the sentence since it was written, and `vm/dispatch.sh`
was added in python anyway, because the rule was stated only inside another
script where nothing surfaced it. The Windows job is what caught it:
`./vm/build.sh` died with `python3: command not found` on the one platform
where the checked-in `vm/dispatch.c` would then have gone unchecked. Ported to
awk, and the port was verified by generating byte-identical output to what
python wrote.

⚠️ **The count used to be in this heading and went stale twice.** There were
six, then seven, then eight; a number in a heading is a claim nothing checks,
which is the same rule this file applies to every other count.

⚠️ **`./defects.sh` is the newest and is a REGRESSION gate rather than a
development one.** It carries every defect `shroom-slots` and `algol24.com`
reported, each reduced to the smallest program that shows it, and it was
written red and finished green — the count stood in this sentence and went
stale the first time the file grew, which is the rule the rest of this file
already follows. Seven of them divide the processors, so
those checks compare the three answers to each other rather than to recorded
text: a divergence has no single expected output, and comparing is what stays
honest if the right answer is later decided differently than the script
guessed.

⚠️ **A REPORT MAY NOT BE A DEFECT, which is why `report` has a third status.**
`SPECIFIED` is for a report that describes a rule working as written — a
*hazard* in the taxonomy the reporting projects use. There is nothing to
repair and the check still belongs there, because it holds the rule: R-20 is
[TST-003], and the check is that all three processors still agree about what a
`--test` run evaluates. Calling that FIXED would be a claim about a repair
nobody made.

⚠️ **It caught two things neither corpus did**, which is the argument for
keeping it. A **stale `vm/algvm`** — both binaries link the hand-written
`algol.c`, and `vm/conform.sh` builds its own `algc` while using the
checked-in machine, so a stale machine passes there and fails a three-way
comparison. And the **error-stub grep** over emitted C, which `shroom-slots`
added after one cost it an afternoon and which found three latent aborts on its
first run.

⚠️ **`spec/spec.sh` now also holds the RELEASE in its three places.**
`compiler/Release.a24`'s `VERSION`, `bootstrap/algol.h`'s
`ALG_RUNTIME_VERSION` and the `_Static_assert` in `bootstrap/algol.c` must
agree, so bumping the release is a three-file change or the gate goes red.
Both halves of the runtime are hand-written and copied verbatim by `--compile`,
so nothing derives either number — this check is the only thing that keeps them
in step, and it was seen red in all three directions before being trusted.

⚠️ **The runtime pair is a PAIR, and a mismatched one used to read as a corrupt
runtime.** `--compile` emits `algol.c` and `algol.h` together and the body uses
what the header declares. Anything assembling a build out of both the
compiler's output and a checkout of the compiler can take one of each — a
project packaging for Android did, and got twenty `cc` errors beginning
`call to undeclared function 'alg_collect'`, none of which said *two versions*.
The assertion makes it one line.

⚠️ **`./installed.sh` asks the one question every other gate assumes away.**
They all run from the repository root with a program's modules beside it, so
none of them asks whether a program in some *other* directory can reach a unit
installed somewhere else. Two portability defects hid in that gap and neither
was reachable from any corpus case of the day: `FolderOf` cut a path at `/`
alone, so a Windows binary found no install prefix at all; and `FileExists`
OPENS the path, and `fopen` on a **directory** succeeds on macOS and Linux and
fails on Windows, so a tested `lib` was found on two platforms and not the
third.

⚠️ **It would have caught NEITHER on a Unix, which was checked rather than
assumed.** With the directory test put back it still passes every check on
macOS — `fopen` on a directory succeeding here is exactly why the defect reached
Windows undetected. So the separator defect is guarded by a Parser unit test
handing `FolderOf` a literal backslash, and the directory defect by this script
running in the **windows** workflow. What it guards everywhere is the layout
itself: both places a processor looks, under all three processors, and that a
nearer unit still wins.

Each prints its own totals. **Do not copy those totals into this file or the
README**: every count written down here has gone stale, and a number in prose is
a claim nothing checks.

⚠️ **`./collector.sh` runs the COMPILED back end only**, which was the rule
when the interpreter declined and is now merely where the cases happen to run.
The interpreter collects too, so there would be something to compare — worth
revisiting if a collector case ever needs to be about more than the compiled
path. `conform.sh` is where the processors are held to each other.

⚠️ **Every collector case runs TWICE — plainly and under `ALG_POISON=1`** —
because that split *is* the diagnosis. Poisoning withholds a released body
instead of reusing it, so a case that passes one way and fails the other says
whether marking or reuse is at fault. Three bugs in the hunt that produced
these cases had exactly that signature.

⚠️ **`flat-text` IS A SCALE CASE AND NOT AN OUTPUT ONE, because a text leak
is invisible to output.** Comparing what a program prints cannot catch one, so
`collector/flat-text.a24` takes a round count and is run at two scales ten
times apart with `ALG_MEM_REPORT=1`: the memory the runtime reports must be
the SAME. The small scale is **20,000 rather than 2,000** because the heap has
to reach steady state first — 2,000 rounds peaks BELOW the figure it settles
on, so comparing against that would read a leak as the heap merely warming up.
It was seen red against both leaks it guards: the fold cache's permanent
blocks, and a Buffer exempt from the sweep.

⚠️ **A collector failure may be a HANG, so each run is bounded** (`--limit N`,
default 120s). 0004 guards a released TextFile left linked in `all_files`, whose
symptom was `close_open_files` walking in a circle at exit — comparing output
alone waits for it forever.

⚠️ **A green collector case proves nothing until it has been seen to go red.**
0004 passed with the bug deliberately reinstated, because a released body only
does damage when it is handed to an object OF ITS OWN SIZE CLASS: the case
churned Lists, `sizeof(ObjSeq)` is a different band from `sizeof(ObjFile)`, and
the bodies were never reused. It now allocates handles after the collection and
fails in 30 seconds with the fix removed. Validate a new case against the
reverted fix before trusting it.

⚠️ **A compiler gap is a failure, not a report.** Every case in `conformance/`
and `refusals/` must pass under the interpreter *and* the compiled back end.
`conform.sh --lenient` shows work in progress and is not a way to finish
anything.

⚠️ **`./test.sh` takes a file name but not a test name**, and naming a file runs
every test it can *reach*. A file that fails to parse reports nothing at all, so
the script says `no tests ran` rather than passing.

### Checking the fixed point

`./fixedpoint.sh` builds its own compiler from the seed and runs two checks:
**seed in sync** (is `bootstrap/*.c` what the compiler emits today?) and **fixed
point** (does it emit the same C once compiled by itself?).

⚠️ **One reseed is not always enough**, which is why it iterates. Generation 1
holds the new emitter's *source* written by the *old* emitter's rules; only at
generation 2 do the two agree.

### Reseeding after a change to `compiler/*.a24`

`bootstrap/*.c` is a fixed point: the checked-in C is byte-identical to what the
current compiler emits. Any change must be reseeded through the old binary:

```sh
./bootstrap/build.sh                                     # stage 1, from the old seed
mkdir -p /tmp/stage2
bootstrap/algc --compile --out=/tmp/stage2 compiler/Main.a24
cp /tmp/stage2/*.c /tmp/stage2/*.h bootstrap/
./bootstrap/build.sh                                     # stage 2 builds itself
bootstrap/algc --test compiler/Main.a24
```

⚠️ **Copying a generation into `bootstrap/` does not remove what is no longer
generated.** Deleting a unit means deleting its `bootstrap/*.c` and `*.h` by
hand. This bit three times: `System.c` and `Core.c` in Generation 9, and
`AstPrinter.c` when that unit was cut.

⚠️ **A change that makes the compiler refuse its own sources bricks the
bootstrap.** The way out is the seed in git:
`git checkout -- bootstrap/ && ./bootstrap/build.sh`. So check *before* seeding:
build stage 2, emit again with it, and only then trust the change.

## Architecture

One front end, two back ends. `compiler/Main.a24` wires it, and `Run`, `RunTests`
and `Compile` deliberately share the same front end — a program that fails to
parse or type-check must fail identically whichever back end is asked for, or the
two stop describing one language.

```
Scanner → Parser → Resolver → TypeChecker → ┬→ Interpreter  (tree-walking)
                                            └→ CEmitter     (C11 + algol.c runtime)
```

- **Scanner** records errors instead of raising (`HadError` / `LastError`,
  module-level, not per instance). Drivers must ask — `Main.a24`'s
  `CheckScanned` is called *twice*, once after scanning for the right message and
  once after parsing for coverage of modules loaded by `uses`.
- **Parser** is also the module loader. A `uses Foo;` resolves `Foo.a24` beside
  the importing file first, then the working directory, parses it inline, and
  returns a `ModuleStmt`. The `Loaded` map is shared with sub-parsers so a
  diamond loads once; a re-import yields an **empty module node** rather than
  nothing, so the second importer still *sees* it. `Parse` enters its own file in
  `Loaded` before reading its `uses` clauses, which is what lets a module import
  the root back.
- **Resolver** binds variables to scope depth, tracks constants (every name is
  recorded, not just the constant ones, so an inner `var` may shadow an outer
  `const`), and decides whether a dotted name is a unit qualifier or a receiver.
  `System` — the built-ins — is in every file's unit set and is imported by
  nobody.
- **TypeChecker** is gradual: an unknown symbol answers `''`, which is normal
  rather than an error. Every check goes through one helper, `Assignable`.
- **Interpreter** is a tree walker. The built-ins are one class with a case, so
  interpreted `Length` *is* host `Length` and the two cannot disagree. `Obj*.a24`
  are its runtime objects.
- **CEmitter** **refuses by name** what it cannot emit
  (`'<X> is not supported by the C back end yet.'`) rather than emitting nothing.
  Silent gaps would produce a binary that disagrees with the interpreter.

### What the C back end refuses

Coverage is the language as this compiler uses it — it compiles itself, tests
included. What remains refused, by name:

| |
| --- |
| a `var` as an unbraced branch or loop body |
| a nested `uses` |
| two modules named the same |
| `'super'` outside a class |
| a capture of, or a read from, a nested function it cannot reach |
| a literal of a type it has no spelling for |
| a unary or binary operator it does not know |
| a call or assignment through a unit qualifier it cannot resolve |

### Emitted C

One `.c`/`.h` pair per source unit. Names are mangled by kind — `v_` variable,
`f_` function, `fn_` its closure value, `k_` class handle, `e_` enum, `c_` const,
`m_` method — always through `Mangle`/`SymbolOf`, never by hand-concatenating a
prefix. Each unit gets an `init_<Unit>()`, and generated `main` calls them in
dependency order before `init_Main()`.

Names are mangled per `spec/ALGOL-24.md` Annex G.3: every letter and digit
**lowercases**, `?` becomes `Q`, `!` becomes `E`, `_` becomes `V`, and any other
character becomes `U` plus six hexadecimal digits — so `🙂` emits as `U01F642`
and any Unicode identifier compiles.

⚠️ **The lowercasing is what makes the escapes possible.** Identifiers are
case-insensitive (`SRC-011`), so case carries no information and lowering is
lossless, which frees the whole uppercase range to mean "escape". Neither half
works alone, and adopting one without the other is not injective.

⚠️ **`_` is escaped, not passed through**, which is exactly what leaves it free
as a separator. Join composite symbols by escaping each part and putting a raw
separator between them — never escape a string that already contains one.

⚠️ **`alg_invoke` FALLS BACK TO A FIELD HOLDING A CALLABLE, and not having
done so was three wrong answers.** An instance member call ended at
`find_method(...) == NULL → undefined("property", name)`, where both other
processors read the member and call what it answers — the only call path either
has. So a handler kept in a field failed compiled as
`Undefined variable 'OnClick'` bare, `Undefined property 'OnClick'` through
`this.`, and the same from outside the class, while `var G := X.F; G ()`
worked. A method still wins where a class declares both, which is why this is
the fallback arm; a field holding something uncallable then reports
`Can only call functions and classes.` from `alg_call`, naming the fault rather
than the name. `conformance/0235`.

⚠️ **The BARE spelling needed the emitter as well as the runtime**, because the
name never reached an invoke at all: `CEmitter`'s implicit-`this` arm tested
`VisibleMethods` alone, so a field fell past it to the `Undefined variable`
stub. `VisibleFields` was already maintained beside it, for the field READ.
The `not VisibleSubprogram (Name)` guard on that arm stays exactly as it was —
that is [MOD-017], and widening the arm without it would have taken calls a
visible subprogram must answer.

⚠️ **`Read` ASKED `Captured` BEFORE THE FRAME'S OWN LOCALS, and it was a silent
WRONG ANSWER in both directions.** A nested subprogram inherits a cell per
binding of the body that declares it, so its own **parameter** or **local** of
one of those names read `(*cells[N])` — and an assignment to one **wrote** it,
leaving the enclosing frame changed by a subprogram that never mentioned the
variable. `Inner (4)` printed the outer `Width`; `Scale := Scale + 1` inside it
left the outer `Scale` reading `the outer scale1`. Nothing was reported either
way, and `prism` met it only because its version divided by the captured nil:
`Operands must be numbers.` The order is own box, own local, then capture —
`Boxed` first because an own-boxed local is still read through its cell. One
funnel, so the read, the assignment and the call of a name all got it at once.
`prism`'s P-20, `conformance/0244`.

⚠️ **`Locals` GROWS IN EMISSION ORDER AND THAT IS WHY IT IS THE RIGHT TABLE.**
`DeclareLocal` adds a name where its declaration is emitted, which is the
Resolver's own view of when the name became local — so a read above a
declaration still finds the capture, and nothing had to be re-derived. Boxed
locals are added up front by `HoistCells`, which is deliberate: a frame that
boxes hoists its cells, so such a name is this frame's from the top.

⚠️ **`A call to 'X' is not supported by the C back end yet.` WAS THE WRONG
SENTENCE FOR A NAME THIS FILE CANNOT SEE.** The bare-call arm's last guard
asked the program-wide `Classes`/`Objects`, so a class reached only through
another unit fell past every arm into `Unsupported` — a gap in the back end
reported about something the back end implements perfectly well, sending a
reader to the wrong project. The arm above it already had the right answer for
a subprogram (`Declared` and not `ShadowNames`), so the fix was to ask it of
every kind. The emitted program then carries the stub and that `[WARN]`,
and fails when the line runs, as [DCL-007] says. **Fifth site** of the
`Classes.Contains` correction 0.5.4 made at four. `prism`'s P-14,
`conformance/0248`.

⚠️ **AND EVERY UNIT-KEYED TABLE HERE IS KEYED BY THE DECLARED SPELLING WHILE A
QUALIFIER ARRIVES AS THE PROGRAM WROTE IT.** `Ball.Length` against `unit ball;`
matched nothing: the arm reporting an undefined name in a unit was skipped,
every arm that emits a call found no unit, and the call was refused as
unsupported — and `system.Length ('abc')`, which both other processors answer,
failed the same way, since the `System` branch is a string compare too.
`UnitCanonical` answers the declared spelling for a written one and
`UnitSpelled` is asked at the three entry points; the **diagnostic keeps the
written spelling**, which is `Spelled`'s own rule for an ordinary name and what
made the machine the odd one out there. `conformance/0249`.

`algol.h` is the contract between emitter and runtime and is heavily commented —
read it before touching either side. Values are tagged (`Value` with a C11
anonymous union) because the checker is gradual and most expressions have no
known C type at emit time. Method and property access dispatch at run time
through `alg_invoke` / `alg_property`; overloads select on the whole signature,
not arity. Exceptions are `setjmp`/`longjmp` over a frame stack.

⚠️ **THE PER-UNIT RESET BLOCK IS A LIST TO AUDIT AS A WHOLE, and reading it
one entry at a time is how two defects hid in it.** Anything recording *what
has already been emitted into `Declarations`* must be reset wherever that
buffer is, because the declaration is `static` and belongs to one file. The
block already carried `BuiltinThunks := Set();` with a comment naming the
exact symptom — *the first unit emitted the thunk and every later one
referenced it without declaring one, `use of undeclared identifier bq_length`* —
and `Tables`, one line away, was never reset at all. Same bug, same message,
four releases apart. `prism`'s **P-1**: two units each declaring a
`private function Helper (Ask)` emitted `t_f_helper` for the first and
referenced it from the second. `conformance/0229`.

⚠️ **PRIVATE IS WHAT MAKES THAT REACHABLE, and it is the only way two
top-level subprograms in one program share a name.** Two units may each
declare a private `Helper` precisely because neither sees the other's
[MOD-007], so their mangled symbols are the same — where a public pair is
refused long before the emitter. That is another feature PRODUCT the corpus
had module cases and private cases for and not their combination.

⚠️ **SWEEPING THAT BLOCK FOUND A SECOND, WORSE ONE: an overloaded EXTERNAL
built its set once per declaration.** `EmitForeign` guarded with
`Declared.Contains (SetName (Name))`, a question that can never answer true —
`Declared` holds the bare lexemes the survey found and `SetName` answers
`o_name` — so `o_name = alg_overloads(...)` was emitted per candidate, and
each call builds a FRESH set that discards everything registered before it.
Only the LAST candidate survived. `SetsBuilt` is the set the ordinary overload
path has always used, and it is keyed on the bare name, so sharing it also
fixes a name overloaded across an external and an ordinary declaration.

⚠️ **AND THAT ONE IS NOT AN FFI EDGE CASE.** `function Size (S : String)` with
a body, beside `function Size (N : Integer); external 'abs'`, made the plain
call `Size ('abcd')` answer `Uncaught: No matching signature for Size.` and
exit 70 compiled, where both other processors print 4. A program whose foreign
half was never called still died. `conformance/0230`.

⚠️ **BOTH ARE CONFORMANCE CASES AND NEITHER IS A `defects.sh` ENTRY**, by the
one question that decides it: *is the interpreter right?* It is, in all three
shapes — so these are cases the compiled back end must pass, and
`conform.sh`'s own "compiler gap" column is what reports them. `defects.sh` is
for a report that divides the processors with no single right answer.

⚠️ **EACH SHAPE WAS SEEN RED BEFORE BEING TRUSTED**, against a compiler built
from the COMMITTED seed — `git archive HEAD bootstrap | tar -x -C DIR` and
`cc DIR/bootstrap/*.c`, with `algol.c` and `algol.h` copied up beside the
binary so `RuntimeFolder` finds them. That is the cheap way to get a pre-fix
compiler without disturbing the working tree, and it is worth doing: a
regression case that has only ever been green proves nothing.

⚠️ **A NAME QUESTION IS ASKED AT A SCOPE AND ABOUT A KIND, and getting
either wrong is the same defect wearing a different coat.** Four reports in one
round — `prism`'s P-6 to P-9 — and three were this: *any class anywhere*
where the rule says a **visible** class, *any visible declaration* where it
says a visible **variable**, *any constant anywhere* where it says a visible
constant. The right table usually exists already and the wrong one is simply
nearer to hand — `VisibleClasses` was being used for `is`, `GlobalsIn` for the
C back end's own step 3, and `Units` and `Extensions` were being swapped per
module while the constants beside them were not. So when a name resolves to
something a file cannot see, look for the narrow table before writing one.

⚠️ **AND THE REPORT'S PROCESSOR IS A GUESS, THREE TIMES OUT OF FOUR.** P-7 was
filed against the C back end and is also three spellings rather than the one
reported; P-8 was filed against the machine and the tree walker had it
identically; P-6 was filed against the C back end and its warning half fires
on all three. Run every shape on all three processors before believing the
heading — `algc`, `algvm`, and `--compile` plus `cc` — because a report is
written from where the program happened to be run.

⚠️ **ONE REPORT WAS THREE DEFECTS, IN TWO PROCESSORS, and the report named
only the first.** P-1 described the missing table; sweeping the reset block
found the overload-set guard beside it; and writing the case for *that* found
the machine answering nil for the same shape. So a reported defect is a sample
of its class rather than the whole of it — which this file already says about
`algol24-library`'s L-5 — and the sample may not even be in the processor that
was reported.

⚠️ **A REPORT'S TITLE AND ITS REPRODUCTION MAY NAME DIFFERENT THINGS, and both
can be worth acting on.** Of `prism`'s P-14 to P-21: **P-17** reproduced as
[MOD-017] working exactly as written — their `Round` is the library's own
top-level function, not a built-in — and yet its *title*, "a method named as a
built-in is the built-in", named a real three-way divergence that no case
covered. **P-21** was P-14's second shape in its call spelling, with a unit
`grass` beside a field `Grass`; `Free` and `Buffer` were coincidence. **P-18**
was not about `Pi` but about any const whose type is deduced. **P-14** was three
defects in three passes. So: reduce the report, then read the title again as a
separate claim. And where a report says *it depends which unit is tested*,
measure that specifically — here it did not, in any of the three processors.

⚠️ **AND WRITING THE REDUCTION IS WHAT FINDS THE OTHER HALF, twice this
round.** P-20 came with "not reduced: the same shape in a unit of its own
passes on both", so the reproduction had to start from `prism`'s real unit —
`rsync` the project, move the subprogram back inside its test, read the emitted
C — and the eight-line case that fell out of it is a **silent wrong answer**
where their version merely crashed. The emitted C is the place to look for an
emitter defect: `(*cells[13])` where `v_l` was declared two lines above says the
whole thing.

⚠️ **A LARGE LOCAL IN A RUNTIME ENTRY POINT IS PAID BY EVERY NESTED CALL,
whether or not that call wanted it.** `Buffer.Load` was first written reading
into a `char block[65536]` and appending, which put a 64 KB frame on
`buffer_method` — a function generated code calls for EVERY member of a Buffer
— so the emitter's own recursion overflowed the stack and `algc` **segfaulted
compiling itself**, with exit 139 and nothing else to go on. It reads straight
into the Buffer now and keeps no block of its own. The three places this could
bite again are `buffer_method`, `file_method` and `alg_invoke`.

⚠️ **A collection literal above a hundred elements is emitted as a helper
function**, not as nested calls, because `cc` gives up at 256 bracket levels.
That only works when every element is itself a literal; a large literal of
*computed* elements is passed into a helper instead.

⚠️ **`is` and `as` AGAINST A BUILT-IN TYPE ARE RESOLVED AT EMIT TIME, and the
two functions they used to call were the heaviest in a profile of a real
program.** `alg_is` and `alg_cast` take the type as a string the emitter wrote,
so every test paid a linear scan of the subrange table and a case-insensitive
comparison for something fixed when the C was written.
`CEmitter.ResolvedKind` answers an `ALG_KIND_*` code for the thirteen built-in
type names, and `alg_is_kind` / `alg_cast_kind` are `static inline` in
`algol.h`, so the test is an integer compare. Measured at **11% on the VM's
Fib (27)** — 0.89 s to 0.79 — and **10% on the Dew Drop Inn**, 32.18 ms a frame
to 28.82, 31 fps to 34.

⚠️ **A BUILT-IN TYPE NAME IS NOT RESERVED, which is the whole of what the guard
is for.** `class List` is legal, and after it `X is List` must answer for an
instance of that class *as well as* for a List — both are true today. So
`ResolvedKind` refuses any name the program declares as a class, a singleton,
an enumeration or a subrange, and every one of those keeps the string form.
Resolving one of them would be a silently wrong answer rather than a failure,
which is why `DeclaresType` asks four questions and not one.

⚠️ **INLINE is more than half the gain, measured both ways.** Interning the
names *behind* `alg_is` at run time — the same resolution, still an
out-of-line call — measured **1.05×** on the Inn where resolving at emit time
measures **1.12×**. That is why `Obj`'s layout is public in `algol.h`, for the
same reason `alg_root_top` is.

⚠️ **A CLASS NAME IS RESOLVED TO ITS HANDLE TOO, and that walk compares
`ObjClass` POINTERS rather than names.** `alg_is_class`/`alg_cast_class` are
out of line, unlike the built-in pair, because `ObjClass` is private to
`algol.c` and exposing it would be a far wider contract than `Obj`'s three
fields; the win here is the strings rather than the call, since the name
version compares one per class per level and a member read walks that chain
several times. All 43 class tests in `Vm.c` resolve. Measured at **1.11× on
Fib (27)** — 0.79 s to 0.71 — and about **1.04× on the Inn**.

⚠️ **FOUR conditions decide it, and every one is correctness rather than
caution.** `CEmitter.ResolvedClass` requires that the program declare a class
of the name; that the handle be IN SCOPE in the file being emitted, since it is
a C symbol and `static` in a root file; that **exactly one** class carry the
name; and that no built-in type name, singleton, enumeration or subrange share
it. Two of those were seen to go red before being trusted.

⚠️ **TWO CLASSES OF ONE NAME ARE TWO OBJECTS, where the other two processors
match a class by NAME.** `Interpreter.SatisfiesType` ends in `InheritsFrom`,
which walks comparing names, so an instance of *one* unit's `Thing` answers
true for the *other* unit's `Thing`. Comparing handles answers false. Removing
the uniqueness guard was seen to produce exactly that divergence, so a repeated
name keeps the string form.

⚠️ **A class sharing a BUILT-IN's name is reachable by either route.**
`class List` is legal and `[1] is List` is **true** as well as `X is List` on
an instance — the value's own type name answers for the List where no chain
walk can. So `BuiltinTypeName` is asked without regard to declarations, which
is why it is split from `ResolvedKind`: the two callers want opposite things
from one list.

⚠️ **RUN-TO-RUN VARIANCE ON A REAL DISPLAY IS THE SAME SIZE AS THIS EFFECT, and
reading two separate runs said it did nothing.** 1500-frame runs read 28.82 ms
and 28.81 ms, which looked like a ceiling and nearly got written down as one;
interleaved 1200-frame pairs read 29.95 → 28.79 and 28.75 → 27.48, and the same
binary spans 28.75–29.95 by itself. Interleave the pairs for anything under
about 5% here, and prefer the software renderer when the question is purely
about CPU: `SDL_VIDEODRIVER=dummy` with `SDL_RENDER_DRIVER=software` reads
41.13 → 40.09 ms over 1500 frames, which is the cleanest form of this one.

⚠️ **It is worth ~10% where type tests are hot and NOTHING where they are
not.** `algc --compile` is unchanged at 1.00× and `algc --test` gains 4%: the
compile path is string building, where the tree walker asks `is` per node. The
VM gains because its handlers are full of `is`/`as` — 243 sites in `vm/*.a24`,
71% of them against a built-in type. `finished/PROPOSAL-VM.md` put this rung at
**1.45×**, off a three-instruction loop where one `alg_cast` was a thirteenth
of the iteration; a toy rung does not transfer, and this is the second time
that has been measured.

## Tests

Tests live inline in the source they cover, as `test 'Name'; begin … end` blocks
using `AssertEqual`, `AssertTrue` and `Fail`. `--test` runs them instead of the
program; the main block never executes. Failures exit 70 via `Halt(70)`.

The compiled test runner reproduces the interpreter's report **line for line,
including the `[ERROR]` line naming why each failure failed.**

⚠️ A test failure prints exactly one `[ERROR]` line, not three: `Console.Error`
adds a source line and a caret, and a test failure does not go through it.

⚠️ **A COMPILED TEST BODY IS A FRAME AND HAD NO BASE, so every local a passing
test declared stayed a collector root after it returned.** `DeclareLocal`
registers one whatever else is true, and nothing took them off: the roots then
pointed into a frame that was gone, and a later collection marked whatever had
since occupied those words — following it as a text where it looked like one,
which is a bus error inside `text_mark` arbitrarily later. Measured at four
locals, four roots, accumulating across every passing test: `0 → 5 → … → 70`
over fourteen of them. `prism`'s P-5, and the VM was unaffected.

⚠️ **THE FIX IS IN THE EMITTER AND NOT IN `alg_test_run`, which was a choice
between two working fixes.** For every other body the normal path is restored
by emitted code and the raising path by `alg_raise` — so cleaning a test body
up in the runtime would have made it the one body whose normal path the
runtime owns, and would have hidden an emitter that stopped emitting the pair.
`EmitTest` already emitted the HOLD half (`rh_N` saved and reset per
statement); only the root half was missing from the same place.

⚠️ **AND `alg_test_run` NAMES A BODY THAT LEAVES ROOTS RATHER THAN RESTORING
FOR IT** — `The test 'X' left N root(s) registered.`, one integer compare per
test, unconditional. It exists because the failure is otherwise INVISIBLE, and
because **neither output nor `ALG_POISON=1` can catch it**: poisoning withholds
released HEAP bodies where this is a dangling pointer into the STACK, which was
measured rather than assumed. It also makes `conform.sh` the gate for free,
since a case whose console line reads `$ algc --test …` is compiled with
`--compile --test`.

⚠️ **`--test` EVALUATES THE TOP-LEVEL DECLARATIONS AND NOT THE STATEMENTS
BETWEEN THEM** [TST-003], so a declaration whose initializer depends on a
statement above it gets a value no run of the program can produce. That is what
makes a unit testable at all — `vm/Vm.a24`'s handler table is built by
`BuildHandlers ()` *in a `var`* for exactly this reason — and it is also a
trap: `shroom-slots` filled a list with four `Add` statements and a later
declaration took `mod Crew.Length`, which under `--test` was `mod 0`. **Neither
half of [TST-003] can be dropped**: a test body reaches the declarations around
it, so skipping those leaves it nothing to test (`conformance/0103` requires
it), and running the statements runs the program. The answer in a program is to
make each declaration whole on its own — one literal rather than a declaration
and the statements that finish it. R-20, and it is a HAZARD rather than a
defect.

⚠️ **`Main.RunTests` REPORTS THROUGH `ReportRuntime`, and it did not until
R-21.** A raise from the declaration phase escaped into `algc`'s own uncaught
path — where compiled Algol-24 carries no location [ERR-003] — so
`algc --test` printed the message and nothing else, while `algc` and
`algvm --test` both named the file and the line. That is the one mode where
the location is the whole of what a reader gets: the failing statement is a
declaration the program would never have reached in that state, so there is
nothing in its behaviour to read the cause off. Three thousand lines, a raise
with no line, and the processor that would have named it crashing on the same
file (R-19) is what it cost.

⚠️ **COMPILED ALGOL-24 DOES NOT CARRY SOURCE INFORMATION AT RUN TIME, and
that is a DECISION rather than a gap** — [ERR-003]. Carrying it means the
emitted C storing a position before every statement, which every program would
pay for so that a failing one could be read; the shadow stack's +5.8% for a
root per block is the nearest measured comparison. **What a program gets
instead is the machine**, which runs the same program and can disassemble it:
`--list`, `--trace N` and `--watch TEXT`. That is the division of labour
`algvm` exists for. The interpreter and the machine ARE expected to carry a
location and do not yet, which is a defect — `finished/PROPOSAL-RUNTIME-LOCATION.md`.

⚠️ **A RUNTIME ERROR NAMES ITS FILE AND LINE in the tree walker and the
machine, and NOT in compiled Algol-24** [ERR-003]. The location is a SECOND
line — `       at file:line` — and never part of the message, which is forced:
69 corpus cases print a caught message, 20 assertions here compare one exactly,
and the library has 38 handlers.

⚠️ **BOTH harnesses drop that line, and teaching only one cost 37
divergences.** `conform.sh` and `vm/conform.sh` keep separate copies of
`render()`, deliberately identical — so a rule applied to one must be applied
to the other. The processors are MEANT to differ here, so a location in one and
absent in another is agreement rather than divergence.

⚠️ **Each processor finds the location its own way, and the machine's is
free.** The tree walker publishes per statement (`Stmt` carries `Line`/`File`,
stamped at `Parser.Statement`, the one funnel); the machine **recovers it from
`IP`** where its dispatch loop catches a host error, so it pays nothing until
something fails. Its line table is SPARSE — an entry only where the line or the
**file** changes, one row per statement rather than clox's one per byte.

⚠️ **THE FILE IS PER ENTRY BECAUSE THE SCRIPT CHUNK IS EMITTED FROM EVERY UNIT,
and one per chunk read somebody else's file.** `Chunk.SourceFile` was set by the
first statement emitted into a chunk, with a doc comment giving the premise —
*a chunk is emitted from one file, since a subprogram's body is a chunk of its
own* — which is true of every chunk but the SCRIPT, where each unit's top-level
statements land. So every statement of the root file reported whichever unit was
hoisted first: the line right, the file wrong, and only for a program with a
`uses`. `LineFiles` is the third parallel list, an entry written when either
column changes (two files may hold a statement on the same line), `FileAt` is
`LineAt`'s own walk so the pair cannot come from different rows, and
`SourceFile` stays as the fallback. The image format version went to **2** for
the extra column. `prism`'s P-14.

⚠️ **NEITHER CORPUS CAN GATE THAT, which is why `defects.sh` carries it.**
`conform.sh` and `vm/conform.sh` both drop the `at file:line` line on purpose —
the processors are meant to differ about carrying a location at all [ERR-003] —
so WHICH file a location names is checked by a three-way comparison and nothing
else. P-14's entry there was seen red against the 0.5.6 machine before it was
trusted.

⚠️ **STDOUT IS FLUSHED BEFORE ANY DIAGNOSTIC NOW, and that reordered every
LOCATED one.** `Console.Error` writes its excerpt to stdout as the front end
fails and the `Uncaught:` sentence goes to stderr afterwards — so the excerpt
was always written first and only *appeared* second because it sat in a buffer.
[ERR-005] shows excerpt-then-sentence, which is what every other compiler
prints. 75 cases in the specification, one defect `.current` file and one prose
example were regenerated for it.

⚠️ **A `[WARN]` GOES TO STDERR AND AN `[ERROR]` EXCERPT GOES TO STDOUT, and
the distinction is whether the PROGRAM RUNS.** A parse or type error means no
statement runs [ERR-002], so an excerpt has no program output to mix with; a
warning is non-blocking by definition, so the program runs and prints, and a
warning sharing that stream interleaves with it. `Console.Warn` used `WriteLn`
until v0.3.2 — reported by `algol24-library` as L-4 and defended against there
by auditing extension names, since nothing in the language offered a defence.
It goes through `ErrorLn`, which flushes stdout first [RT-030].

⚠️ **`spec/spec.sh` CHECKS BOTH HALVES OF THAT, and the first one alone would
not have noticed.** Its ERR-010 comparison greps a MERGED capture, so a
warning on the wrong stream still matches the quoted wording — there is a
second check asserting nothing matching `[WARN]` reaches stdout, and it was
seen red with the fix reverted. The corpus cannot hold either: `render()`
drops `[WARN]` from both sides by design.

⚠️ **`New (T, Args)` REACHES NO CALL SITE, so a constructor's count must be
checked where construction HAPPENS.** `VisitCall` checked it and
`ObjClass.Call` did not, which left `New` checking a constructor's argument
*types* and not its count — too few leaked `Index 0 out of range 0..-1.` from
`ObjFunction.Call` subscripting an empty `Arguments`, and too many were
silently **discarded**, answering a plausible instance. `algol24-library`'s
L-6. The machine was the one processor that got it right, because it checks in
`EnterFrame` — every way into a frame on the same terms.

⚠️ **And `ObjClass.Call`'s comment SAID the count came from
`ObjFunction.Call`, which checks nothing at all.** It binds `Arguments[I]` per
declared parameter; that subscript IS the error. A comment stating where a
check lives is a claim like any other.

⚠️ **TWO CHECKS FOR ONE QUESTION DISAGREED about an OVERLOADED constructor.**
`Callee.Arity()` is one particular `Init`'s arity, so `Pair (1, 2, 3)` where
two constructors each take one argument reported `Expected 1 arguments but got
3.` as though that arity were the only one — where the count is ambiguous and
the class is what to name [EXP-014]. `VisitCall` no longer counts a class at
all; `ObjClass.Call` does, because only it can ask how many candidates there
are.

⚠️ **A VARIADIC BUILT-IN NEEDS THE SAME PATH IN BOTH SPELLINGS.** The plain
one had the join inline and `UnitCall`'s `System` branch asked only the
name/count table — which a variadic built-in has no one count to key on — so
`System.WriteLn ('a', 'b')` was refused by the C back end while
`WriteLn ('a', 'b')` compiled. `algol24-library`'s L-5, and it lands on a
`graph` program specifically: `graph` shadows `Write` and `WriteLn`, so the
qualified spelling is the only console route such a program has.
`CEmitter.JoiningBuiltin` is the one definition both now call.

⚠️ **MEASURE THE WHOLE SURFACE, NOT THE REPORTED CELL.** L-5 named
`System.WriteLn` past one argument; a matrix of Write/WriteLn/ErrorLn × 0–3
arguments × both spellings × three processors found **eight** wrong cells, two
of them in the PLAIN spelling — `Write ()` and `ErrorLn ()` with no arguments,
because the table carried `writeln/0` and neither of the other two.

⚠️ **CONSTRUCTION SELECTS AMONG A CLASS'S OWN CONSTRUCTORS, NEVER THE
CHAIN'S**, and the machine walked the chain. The emitter gives a
constructor-less class a synthesized arity-0 `Init`, so `class Thing (Base)`
declaring `Init (W : Integer)` over a `Base` that declares none found Base's
synthesized one — and `Thing ()` **constructed an instance with its field
unset** where both other processors answer `Expected 1 arguments but got 0.`
An implicit no-argument constructor is a property of a class that HAS none
[CLS-004], not a signature a subclass inherits. `OwnChosenMethod` and
`OwnFindMethod` are the own-only pair; a method still wants
`ChosenMethod`/`FindMethod`, which walk.

⚠️ **The emitter already makes that set complete, which is what makes
own-only correct** — a subclass declaring no constructor gets a forwarder per
inherited signature, so its own list covers everything it can be constructed
with. `OwnCandidates` exists for the same reason one step along: counting the
chain made `class AlsoBare (Bare)` look like two candidates.

⚠️ **ADDING THE MISSING CASES IS WHAT FOUND IT.** Three defects were reported;
writing the corpus cases for them surfaced a fourth that no report mentioned,
in the written spelling rather than the reflective one. A reported defect is
worth treating as a sample of its class rather than as the whole of it.

⚠️ **`bootstrap/algc` AND `vm/algvm` both link the hand-written `algol.c`, so
changing it means rebuilding BOTH.** Rebuilding only the compiler left the
machine on the old runtime, and `defects.sh` caught it where neither corpus did
— `vm/conform.sh` builds its own `algc` but uses the checked-in machine, so a
stale machine passes there and fails a three-way comparison.

⚠️ The file named is the **root**, not the file the failing test lives in. The
compiled runner copies that deliberately, since the reports are compared, and
`TestReport.RootFile` is where it comes from.

⚠️ **That is now the TEST REPORT only, and `SourceCode` no longer works that
way.** It used to hold one file's lines and one name, so a *located* diagnostic
named the root too — and the scanner for an imported file overwrote lines in
place without renaming, so the name and the quoted text could come from
different files. A `Token` carries its own `File` now, `SourceCode` keys a
record per file, and `Console.Error` reads the token's. [ERR-005],
`refusals/0199`.

⚠️ **An empty file name means the ROOT, and ONE function must answer that for
the write, the read and the printed name.** Resolving it on the read alone
stored a nameless scanner's lines under `''` and looked them up under the
root's, so every located diagnostic lost its source line — 36 cases, on the
MACHINE only, because `vm/run.a24` names its file to `Begins` rather than to
the `Scanner` while the compiler's own drivers name it to both. `conform.sh`
stayed green and `vm/conform.sh` went red, which is the pair worth running
together after touching this.

## Documentation comments

`spec/DOCUMENTATION.md` is the convention and `./docs.sh` enforces it. In short:

- A `///` block documents the declaration beneath it. A **unit** is documented
  above its `unit Name;` header, which must come **before** the `uses` clauses.
- The summary is one sentence, ending in a full stop, wrapping no further than a
  second line, and saying something the signature does not.
- Sections, in order: `# Raises`, `# Safety`, `# Examples`, `# Satisfies`,
  `# Since`. `# Examples` cites a test by name rather than carrying a fragment.
- `# Satisfies` names the rules a declaration implements, sorted, on the lowest
  declaration they apply to.
- **No `⚠️` in a doc comment.** It reads as a hazard needing action, where what
  is being recorded is settled knowledge. State the constraint in the
  paragraph's first sentence instead.
- No author, no date, no version, no change log, no `@param` vocabulary.

⚠️ `docs.sh` treats a file with a `unit` declaration as one that must be fully
documented. That is the scheduling mechanism, and it is also why every unit now
carries a header.

## Working in `.a24`

Style is visible and consistent: `///` doc comments above declarations, `//`
inline. Language points that bite when editing:

- `Exit` returns (`Exit Value;` in a function). Keywords are case-insensitive;
  `unit`, `test` and `on` are context-sensitive identifiers, not keywords.
- Strings are 0-based. `Pos` returns `-1` when absent; `Copy` clamps its end but
  not its start. **No backslash escapes** — `'\n'` is two characters; `#10` is a
  newline, `#27` is ESC.
- A one-character literal is a **Char** and not a String — the TYPES differ,
  so `'a' is String` is false — but **the two are equal where the text is the
  same** [VAL-010]. `'a' = Copy ('abc', 0, 1)` is true, a Map keyed either way
  is reached by the other, and only differing text makes an equality fail.
  `Str(…)` still widens, and is still needed where a *type* is wanted.
- `/` is **real division** and always answers a Double, so `7 / 2` is 3.5 and
  `4 / 2` is `2.0`. `div` and `mod` are the Integer pair: both refuse a Double
  rather than truncating it, and both are the only things that raise on a zero
  divisor — `7 / 0` is `Infinity`. There is no `Mod` built-in.
- Truthiness is not Lox's: `nil`, `False`, the Integer `0`, and an enum member
  with ordinal 0 are falsey; `0.0`, `''` and any Char are truthy.
- `?` and `!` are identifier characters (`Gate?` is one word).
- Accumulate text with `Buffer` for anything large. `+` is linear, not
  quadratic — concatenation appends into reserved slack — but a `Buffer` is
  still the right tool, and the emitter's five buffers are the difference
  between 1.25 GB and tens of MB.
- ⚠️ `uses` order in `Main.a24` matters: a module's functions close over the
  environment its file was loaded in, so `TypeChecker` must come after `Parser`
  for its test blocks to reach the parser.
- ⚠️ The `for var X in C do` form has **no slot for a type**. Only the counted
  `for var I : Integer := 0; …` form accepts one.
- ⚠️ **ALL_CAPS is not a namespace.** Identifiers are case-insensitive
  [SRC-011], so a module-level `HIDDEN` and a local `var Hidden` are **one
  name** and the local wins — `HIDDEN.Put` then runs on whatever the local
  holds and reports `Undefined property 'Put'`, which reads like a type bug
  rather than a shadowing one. Give a module-level table a name no local would
  reach for: the underscores in `ENUM_NAMES` and `CLASS_PARENTS` are what has
  kept those safe, and single-word `HIDDEN` is what was not.
- ⚠️ **A written type name FOLDS, and `CanonicalType` is the one place that
  decides it.** A type is written as an identifier [TYP-002], so `integer` is
  `Integer` in a declaration, a parameter, a return type, a class header's
  parent and after `of`. This was a defect through v0.1.6 — `1 is integer` was
  true while `var X : integer` was refused — and the sharpest symptom was
  silent: gathering is decided by the written type being a `List` with an
  element type [FUN-005], so `list of Integer` did not absorb and the call
  failed as a wrong argument count. A diagnostic answers in the **canonical**
  spelling, which is [TYP-014]'s treatment of `Real` reaching case too.
- ⚠️ **A BUILT-IN's name folds too, and `CEmitter.Builtin` was the one table
  that did not.** It compared `Name + '/' + Count` against the canonical
  spellings as literals, so `writeln`, `STR`, `length` and `Clock` each missed
  the table, fell through to `MissingName` and became an
  `alg_error("Undefined variable ...")` stub — a latent abort in the C back end
  where both other processors answer. Eleven of eleven spellings tried. It bit
  unevenly, which is why it lasted: a built-in whose canonical spelling is the
  one people write never missed, and **`clock` is the only one spelt
  lower-case**, so writing the natural `Clock` was enough —
  `algol24-library`'s `graph.a24` had exactly that, waiting for a caller.
  `conformance/0215`.
- ⚠️ **Folding a table's keys means folding every READ, and missing one broke
  the next generation rather than this one.** `CEmitter` keys its class and
  singleton tables by name; folding the writes and five of six reads left every
  singleton reference emitting `alg_error("Undefined variable 'SourceCode'…")`
  into the generated C. Tests passed, the corpus passed, and `fixedpoint.sh`
  caught it — which is what it iterates for.
- ⚠️ **A Map keyed by a String WAS not reachable with a Char key, and that trap
  is gone.** Through v0.2.5 a field map used String keys while
  `Fields.Put ('n', 21)` keyed it with a **Char**, adding a SECOND entry while
  the String one still held nil — and the symptom read as the *reader* being
  broken, `MemberOf` answering nil for a field that was plainly there.
  Membership is equality [VAL-013] and the hash folds the two tags, so one key
  is now one entry whichever way it is written. Recorded because the shape of
  the old symptom is worth recognising in anything written before the change.
- ⚠️ **`Str (X)` does not give the checker a String when `X` is untyped.** The
  type does not propagate — `ToLower (Str (Thing.Field))` is an *untyped*
  expression, so a parameter declared `String` refuses it and the message is
  `Expected String, found an untyped expression`. `as String` is the fix, and
  it is the same cast the duck-typed passes already use for `as Set` and
  `as List`.
- An **extension** is declared `extension function F (Receiver : T, …)` at the
  top level only, and the receiver's type must be written: an untyped one would
  be a member of everything. It is refused on a method, a constructor, a
  property and a nested subprogram. Both spellings always work, so a plain
  function may gain or lose the word without breaking a call site.
- ⚠️ **`and` is not bitwise and never was.** It tests truthiness and yields an
  *operand* [EXP-010], so `6 and 3` is 3 where `6 & 3` is 2 — the Pascal
  reader's trap, and now a `[WARN]` where an operand's type is Integer. `&`,
  `|`, `^`, `~`, `<<` and `>>` are the bitwise six [EXP-023], over an Integer
  that is two's complement extended infinitely to the left, so `~0` is -1 and
  `1 << 70` grows.
- ⚠️ **`>>` is not `div`.** It floors where `div` truncates toward zero, so
  `-7 >> 1` is -4 and `-7 div 2` is -3 [EXP-024]. They agree whenever the
  shifted-out bits are zero, which is what makes the difference easy to miss.
- ⚠️ **A SHIFT IS NATIVE WHERE BOTH OPERANDS FIT A MACHINE WORD, and it used to
  cost a generic multiplication PER BIT.** `power_of_two` built 2^n by calling
  `alg_multiply` n times — each asking first whether its operand overloads `*`
  — so `V >> 47` was 47 of those and a division. A program packing fields into
  one Integer does nothing else: `prism`'s octree reads a node with
  `(V >> 47) & 0xFF`, and `alg_multiply` was the busiest function in its
  profile. Now `power_of_two` is one shift below 63, `>>` is the host's own
  arithmetic shift for two machine integers, and `<<` takes the native product
  where `__builtin_mul_overflow` says it fits — **7× on a shift-bound loop**
  (0.36 s to 0.05), and prism measured their world build 10.9 s → 7.1. Every
  answer is identical to the arithmetic it replaces, checked over 196 value and
  count pairs against the pre-fix runtime and pinned by `conformance/0242`:
  a left shift still GROWS past the width, `>>` past the width leaves the
  leading run, and an unbounded Integer keeps the old path. `prism`'s P-15.
- ⚠️ **`memcpy(NULL, p, 0)` AND `NULL + 0` ARE UNDEFINED, and `buffer_append`
  did both.** Appending nothing to an empty Buffer — whose `bytes` are NULL
  until something is reserved — stopped UndefinedBehaviorSanitizer's
  pointer-overflow check in six conformance cases, copying no byte either way.
  `if (added == 0) return;` is the fix, and nothing in the repository would
  ever have caught it: it takes a sanitizer build, which `prism` runs over its
  own copy of the runtime. P-16.
- **`ErrorLn` writes to the ERROR stream** [RT-030], taking any number of values
  and joining them exactly as `WriteLn` does — one call is one line. It flushes
  standard output first, so a program's own output cannot appear after a
  diagnostic written after it. It is how a program says something is wrong
  without corrupting what it produced; `raise` [STM-016] is how it fails.
- `Str (X, Decimals)` renders a Double with exactly that many places and never
  in exponent form, and `Str (X, Width, Decimals)` right-aligns it [RT-028].
  Correctly rounded from the value, so `Str (2.675, 2)` is 2.67; text surgery
  on `Str (X)` cannot get that right and the arithmetic cannot either.

If you add a token to `compiler/TokenType.a24` and register it in `Scanner.a24`'s
`Keywords`, mirror it into `vscode/syntaxes/algol24.tmLanguage.json` —
`spec/spec.sh` checks that every keyword is **coloured by some rule** there, and
that every **built-in** is too.

⚠️ **"APPEARS IN THE GRAMMAR" WAS THE OLD CHECK AND IT PASSED THREE KEYWORDS
THAT WERE COLOURED BY NOTHING.** The annotation rule carries a negative
lookahead naming every keyword, so a case arm is not read as a declared type —
so `external`, `operator` and `property` were *present* in the file and
rendered as plain identifiers. That exclusion list is the only pattern with a
LOOKBEHIND and the grammar's prose lives in `"comment"` fields, so both are
dropped before the search; the second was needed because the first fix added a
sentence naming `external` and kept the check green by itself.

⚠️ **THE BUILT-IN AND TYPE LISTS ROT THE SAME WAY AND HAD, FOUR WAYS.** `Max`
and `Mod` were coloured as built-ins for releases after [RT-010] and [RT-011]
**removed** them; `IsEmpty` was listed as a built-in where it is a collection's
property; and `Window` and `Raised` were coloured as built-in TYPES while
appearing nowhere in the specification at all. Nineteen real built-ins had no
colour — `ErrorLn` beside `WriteLn`, `ToUpper` beside `Str`, `Halt`, and the
whole of [RT-026]'s directory set and [RT-031]–[RT-035]'s reflection set. Three
questions hold it now: every Annex B name is coloured, the function rule claims
only built-ins, and the type rule claims only type names.

⚠️ **A token that is a SYMBOL is not checked**, because that check reads the
keyword table. The six bitwise symbols still went into the grammar, and a new
one should too — for the reader rather than for the harness. Match it *before*
the comparison rule if it starts with `<` or `>`, or `<<` colours as two `<`s.
`..` is the same shape and was missing: a subrange's bounds rendered as two
member accessors.

⚠️ **THE LITERAL FORMS HAVE NO TABLE TO BE CHECKED AGAINST, and three of the
four were absent.** Hexadecimal, binary, the `_` digit separator and the
exponent [LEX-015], [LEX-016], [LEX-022] all coloured as a number followed by a
name — `0xFF` as `0` and then `xFF`, `1e5` as `1` and then `e5`. Adding one
means editing the grammar by hand and reading it, which is what the absence of
a table costs.

⚠️ **THE EXTENSION RUNS ALL THREE PROCESSORS**, and the Test Explorer's default
profile is the **machine**: a suite is what gets run over and over, bytecode
against an AST walk is about 6.9×, and the report is byte-identical, so one
parser serves them. `Run File` falls back from the machine to the interpreter
and names which it used; a profile called *Machine* refuses instead, because the
point of three profiles is that the three must agree.

⚠️ **A new operator cannot be used in `compiler/*.a24` until the seed lexes
it.** The generation that introduces one has to be written without it — the
bitwise operators were implemented in `div`/`mod` arithmetic first and rewritten
to use themselves after the reseed. Expect two commits, and expect
`fixedpoint.sh` to need more than one generation.

⚠️ **A NEW BUILT-IN IS THE SAME SHAPE, and it needs no second commit.** The
interpreter's arm *calls* the built-in, so the checked-in seed has to know the
name before it can emit a call to it: generation 1 raises
`[WARN] compiler/Interpreter.a24:NNN: Undefined variable 'Entries'.` and emits
`alg_error("Undefined variable 'Entries'.")` into `Interpreter.c`, and
generation 2 is the first that works. That intermediate compiler **compiles
correctly and cannot interpret the new built-in**, which is survivable because
nothing in `compiler/*.a24` interprets one — so reseeding twice in one commit
is enough, and `fixedpoint.sh` is what confirms it.

⚠️ **A BUILT-IN THAT ANSWERS A COLLECTION MUST BE WRAPPED FOR THE TREE
WALKER.** The interpreter's collections are `ObjCollection` and never the
host's, so `Exit Entries (...)` handed back a value that *rendered* as a List
and was one to nothing else: `E.Length` reported `Only instances have
properties.` and `E is List` was false, while `Str (E)` printed
`[alpha.txt, …]` perfectly. `List`, `Map`, `Set`, `Stack` and `Array` were
already written that way and `TextFile` and `Buffer` have their own wrappers;
the four directory built-ins answer `nil` or a String, so nothing had met it
since. The machine and the C back end hand back a host object and were right
from the first build — so two processors green out of three is the signature.

⚠️ **A SCOPE AT THE PROGRAM'S TOP LEVEL IS A CAPTURE SITE, and both back ends
stopped there.** A subprogram declared in a top-level block, loop body or `if`
arm captures that scope's variables exactly as one nested in a subprogram
does, and the tree walker ran it from the start. The machine never made the
script a boxing frame at all (`CompileProgram` left `Boxing` False), and
`CEmitter`'s top-level site tested `TheStmt is BlockStmt` — so a counted `for`
worked there, being parsed as a block wrapping a loop, while a plain `while`,
a `for … in`, an `if` arm and a `try` were refused by name. `prism`'s P-11,
`conformance/0239`.

⚠️ **A TOP-LEVEL `var` IS A GLOBAL, which is why the decision is PER SCOPE and
not per program.** On the machine `Boxing` is frame-wide, so setting it for the
whole script would send a subprogram declared DIRECTLY at the top level down
the closure path — where the slot is -1 and the overload set the plain path
gathers is never built. `EmitTopLevel` therefore decides it per container
statement, which is also the shape `CEmitter` already had.

⚠️ **A NESTED SUBPROGRAM IS NOT ONE OF ITS UNIT'S DECLARATIONS, and
`CollectFunctions` claimed every one as though it were.** The pre-pass recurses
into a body so that a class, a singleton or an enumeration declared there gets
its tables — and its `FunctionStmt` arm claimed the name too, so `Declared`
held names no caller can reach. `VisibleSubprogram` then answered true inside
a class, the implicit-`this` arm was skipped [MOD-017], and the method's own
bare call fell through to an `alg_error("Undefined variable ...")` stub for a
program both other processors run. `prism`'s P-13, `conformance/0241`.

⚠️ **THE TEST BLOCK IN THE REPORT WAS INCIDENTAL, and an ordinary subprogram
does it identically.** `IsTest` already kept the test's OWN name out of
`Declared`, which is what made a test block look like the special case — the
recursion into its body claimed its nested procedures all the same, exactly as
it did for any subprogram's. So the fix is a `TopLevel` argument on the walk
rather than anything about tests, and the case covers both shapes.

⚠️ **`LabelStmt` WAS MISSING FROM `CEmitter`'s PAIR, found by auditing rather
than reported.** `CollectBindings` and `DeclaresNested` walked blocks, loops,
`if` arms and `try` and not a label — and a label wraps what it labels, so
`Outer: for … do` left the loop's own locals unboxed and a nested subprogram
capturing one was refused, **inside an ordinary procedure** where neither of
the other two processors failed. The lesson about a missing statement kind was
already written down one section along; this is the same table, one kind
short.

## Known issues

**`spec/DEFECTS.md` is EMPTY as of v0.7.2**, for the first time since it was
written — it held thirty-six over the project's life and holds none. That says
what is true today and nothing about the implementation being finished: the
next report from a project using the language opens it again, which is what the
file is for. The notes below are hazards rather than defects: things that work
as specified and surprise people anyway.

⚠️ **DO NOT READ AN EMPTY ANNEX AS A CLEAN BILL.** Three of the four closed in
v0.7.2 were invisible to every gate in this repository until something outside
it looked: `Val`'s acceptance, because the scanner never sends it the
disagreeing forms; a deduced type above its declaration, because a *written*
type was visible and the absence of one was what kept this compiler compiling;
and a class in a body, which `algol24-library`'s own suite found after eleven
green gates here. The fourth was a leak, which output cannot see at all.

⚠️ **AND THE CLOSED ONES STAY NAMED IN THAT FILE, because a case may cite one.**
`spec/spec.sh` resolves a `DEF-NN` cited from inside a case against
`spec/DEFECTS.md`, and a case comment often points at the defect that caused
it. Emptying the annex without keeping the names was seen to strand
`refusals/0204`, which cites DEF-39.

⚠️ **Overload selection is at run time and no amount of type annotation changes
that.** [EXP-013] requires it: the type system is gradual, so an argument's
declared type may be `Any` while its value has a definite type. The `[WARN]` a
call raises is decided by whether the *name* is overloaded, never by argument
types — **named arguments** are the only thing that removes it. Both spellings
of an extension call raise it alike, the receiver counting as the argument it
is, because they are one call [FUN-016].
