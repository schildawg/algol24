# The carriers experiment

`PROPOSAL-THREADS.md` level 3 says its first step is **an experiment, not a
build**. This is that experiment. `./spike/carriers/measure.sh` reproduces every
figure below in a few minutes, and `demo.c` exercises the two mechanisms rather
than timing them.

Nothing here is proposed as an implementation. It is the cheapest thing that
answers what the mechanisms cost and whether they work.

## What it found

| | |
| --- | --- |
| the per-execution record, every field `_Thread_local` | **+15%** on a call-heavy workload |
| allocation-free guest compute on 2 / 4 / 8 carriers | **2.00x / 3.90x / 4.50x** (ten cores) |
| an ownership check on every collection access | **+7.1%** |
| the same check skipped while one carrier exists | **+1.3%** |
| a stop flag tested at every safe point | free, within noise |
| the stop folded into the tick the safe point already tests | free by construction |

⚠️ **THE RECORD ALREADY EXISTS, which is the most useful thing here and was
read rather than measured.** `AlgExecution` has fourteen fields and one swap,
built for coroutines in v0.7.0, and the comment on `running` says it outright:
*it becomes per-carrier when carriers do, which is the same change and the same
bill*. So level 3 does not have to invent the record. The only question is how
a carrier REACHES it, and `measure.sh` reads the fourteen fields out of
`alg_execution_swap` rather than listing them, so a field added there and
forgotten cannot quietly stay shared.

⚠️ **THE +15% REPRODUCES AND IS THE PESSIMISTIC SCHEME.** Generated code touches
`alg_root_top` directly at every block boundary, so making the fields
thread-local puts a TLS access there. Reading the record through a pointer ONCE
PER FRAME measured 0% in a microbenchmark, and that is where the design should
go -- but it needs an emitter change rather than a patch, so it is not measured
here against the real thing.

## Two rules the experiment produced, which PLAN-THREADS.md does not have

⚠️ **A STOP IS A PARK AND NOT A COLLECTION.** The plan says to stop the world at
the safe points that already exist, which is right -- but the whole purpose of
that safe point is to COLLECT, so adopting it means changing what it does. A
patch that parked and then fell through to the collection **faulted**: several
carriers swept the shared registry at once and the same body was freed twice.

⚠️ **A CARRIER ASKS FOR A COLLECTION RATHER THAN PERFORMING ONE.** Only one
collector may run, under the barrier, and that falls straight out of the roots
being per-carrier: a thread that collects can see only its own.

Both are cheap -- the park-and-return is the branch already measured as free --
and both are the difference between a design that works and one that faults as
soon as there is anything to free.

## Allocation, which was the next experiment and is now run

| | |
| --- | --- |
| carriers that allocate, nothing protecting the heap | **1 correct, 2 and 4 fault** |
| the same with one recursive lock on the heap | correct at 1, 2, 4 and 8 |
| 2 / 4 / 8 carriers under that lock | **0.53x / 0.30x / 0.36x** the throughput of one |
| the tax on a program that never makes a carrier | **+84%** on allocation-heavy code |

⚠️ **THE ARENA GENUINELY NEEDS SAFETY, which was assumed before this.** Two
carriers allocating is an immediate fault, so the audit column is not a
precaution.

⚠️ **AND A SINGLE HEAP LOCK ANTI-SCALES, which is worse than failing to help.**
Two carriers do twice the work in nearly four times the time. So
`PLAN-THREADS.md`'s rejection of *"a lock on every allocation"* is right, and a
per-carrier allocation buffer is REQUIRED rather than preferable. Both figures
are upper bounds: the mutex is recursive, because `obj_alloc` calls `obj_spare`
and `arena_alloc`, and the workload allocates on every iteration.

⚠️ **A PER-CARRIER ARENA IS NOT SUFFICIENT, because `obj_register` RUNS ON
EVERY ALLOCATION.** The plan's audit column lists the arena and the registry
triple as separate items; they are on the same per-allocation path, so a
carrier with its own arena block still takes a shared lock once per object.
Per-carrier allocation means the arena, the free lists AND the registry, with
the sweep walking all of them -- which is a larger piece of work than a buffer.

⚠️ **THE LOCK IS APPLIED BY RENAMING AND WRAPPING, and the first attempt was
wrong in a way worth keeping.** Inserting the acquire at the top of each body
and rewriting every `return` to release it missed the returns nested deeper
than the pattern matched -- four of the seven functions have one -- so the lock
would have been held for ever and the next carrier would have blocked on it.
A wrapper cannot miss an exit however the body is written.

⚠️ **AND EACH EXPERIMENT MUST STAND ON THE LAST ONE'S CONCLUSIONS.** This was
first measured on builds without `tick.awk`, so the carriers were still
collecting at their own safe points and the fault observed was section 4's,
re-found. A lock that does not fix a fault is evidence about the fault, not
about the lock.

### And per-carrier allocation, which is the scheme the plan chose

Built far enough to measure: the arena's bump pointer, the four free lists and
the object registry per carrier, with the lock taken once per `ARENA_CHUNK` on
refill instead of once per allocation. `percarrier.awk` is the patch.

| carriers | per-carrier | one lock | per-carrier throughput |
| --- | --- | --- | --- |
| 1 | 0.1492 s | 0.2264 s | 1.00x |
| 2 | 0.1578 s | 0.8813 s | **1.89x** |
| 4 | 0.2948 s | 3.0070 s | **2.02x** |
| 8 | 0.7607 s | 5.0534 s | **1.57x** |

At eight carriers it is **6.6x** faster than the lock, and every answer is
correct in both. The tax at one carrier, against an unprotected build measured
the same way:

| | |
| --- | --- |
| unprotected | 0.1114 s |
| per-carrier | 0.1492 s — **+34%** |
| one lock | 0.2264 s — **+103%** |

⚠️ **SO THE SCHEME WORKS AND STILL TAXES A PROGRAM THAT NEVER MAKES A
CARRIER.** A third of allocation-heavy time is the class of cost
`PROPOSAL-THREADS.md` set out to avoid, and some of it is this spike's
crudeness -- the refill takes a RECURSIVE mutex and the bump pointer is reached
through thread-local storage where today it is a plain static. Reducing it is
work, and pretending it is zero is not.

⚠️ **ALLOCATION-BOUND WORK SCALES TO ABOUT 2x WHERE COMPUTE-BOUND WORK SCALES
TO 3.9x, on the same ten cores.** That is the comparison to keep, because it is
the one a consumer needs: a program whose carriers mostly allocate will not see
what `fib.a24` sees.

⚠️ **AND IT IS NOT `malloc` AND NOT OUR LOCKS, which was measured rather than
assumed.** Sixteen-megabyte arena chunks instead of one-megabyte -- sixteen
times fewer refills, so sixteen times fewer `malloc` calls under the lock --
read 0.1412 / 0.1558 / 0.2962 / 0.7740 against 0.1492 / 0.1578 / 0.2948 /
0.7607. Identical. What remains is first-touch page faults and memory
bandwidth, from each carrier walking fresh arena pages, and no amount of lock
work reaches it. Collection running would reuse pages instead of touching new
ones, which is the next thing to try and needs the stop-the-world design from
the first experiment.

⚠️ **THE FIRST MEASUREMENT OF THIS WAS 26 MILLISECONDS A ROW AND SHOWED TWO
CARRIERS BEATING ONE IN ABSOLUTE TIME.** Twice the work in less time is not a
speedup, it is a window too short to measure -- the third time in this
experiment that a row measuring milliseconds produced a confident figure, and
the lesson `vm/spike/measure.sh`'s own header already records.

### Where the 2x ceiling comes from: two candidates ruled out

| probe | scaling at 2 / 4 / 8 | verdict |
| --- | --- | --- |
| as measured, three-element lists | 1.89x / 2.02x / 1.57x | — |
| `ARENA_CHUNK` 1 MB to 16 MB, sixteen times fewer refills | unchanged | **`malloc` is not the limit** |
| one-element lists, a third the bytes, same count | 1.84x / 2.15x / 1.34x | **payload size is not the limit** |

The thin workload is **22% faster at one carrier** — 0.1162 s against 0.1492 —
and scales no better, so memory affects the absolute speed and not the ratio.

⚠️ **WHAT SURVIVES IS PER-ALLOCATION MEMORY TRAFFIC**, which neither probe
reaches: every allocation touches a fresh cache line and eventually a fresh
page, whatever its size, and nothing here reuses memory because nothing
collects. **The test is collection running**, so that the free lists hand back
warm blocks instead of the arena handing out cold ones.

⚠️ **AND THAT PROBE WAS WEAKER THAN INTENDED, which is worth saying rather than
leaving for someone to notice.** A third the bytes is not a third the cache
lines: 96 bytes and 48 bytes are one or two lines either way, so the probe cut
the payload without cutting the fresh-line count much. It rules out payload
size and does not separate cache lines from page faults.

⚠️ **SO `prism` SHOULD PLAN FOR ABOUT 2x ON ALLOCATION-BOUND WORK**, and that
figure is robust across both probes rather than a single reading. Whether
collection lifts it is the open question, not a detail.

### The next experiment, and why it is not here

A collection with carriers running means `alg_collect` walking EVERY carrier's
registry and roots, where today it walks the running thread's. That is the
registry-of-registries this plan names, and it is implementation rather than
pricing -- restructuring a mark-and-sweep into a loop over carriers is
hand-written C, not an `awk` patch over the shipped runtime.

⚠️ **THERE IS A NEAT WAY IN, worth recording before anyone designs a harder
one.** A thread-local variable has a stable address within its thread, so each
carrier can register `&obj_registry`, `&obj_count`, `&alg_root_stack` and
`&alg_root_top` once when it starts, and the collector reads through those
pointers. No publishing at a safe point, no swapping, and the existing
`AlgExecution` swap stays what it is for coroutines.

### Per-carrier collection: it works, and it does not scale

Prompted by `prism` counting its own allocation: **2.32 M objects a second, 99%
of them recycled from swept spares**, only about 2 MB/s fresh from the arena.
That answers whether collection changes the traffic's character -- it does --
and it prompted the test below, because with `percarrier.awk` the registry, the
free lists and the roots are ALL per carrier, so a carrier collecting its own
registry touches nothing shared.

⚠️ **SO THE BARRIER IS NOT NEEDED FOR A PER-CARRIER HEAP, which is the design
finding.** Every count answers correctly with no stop-the-world at all, and the
earlier rule -- a carrier must not collect -- was about a SHARED registry.
Remove the sharing and the rule goes with it.

| carriers | no collection | each collecting its own |
| --- | --- | --- |
| 2 | 1.89x | **1.77x** |
| 4 | 2.02x | **1.58x** |
| 8 | 1.57x | **1.07x** |

⚠️ **AND REUSE IS CHEAPER PER ALLOCATION WHILE SCALING WORSE, which is the
shape of newly-contended work.** Per-round cost improved from 13.4 M to 18.6 M
rounds a second -- `prism`'s 99% reuse figure predicts exactly that -- while
eight carriers went from 1.57x to 1.07x, which is no scaling at all. Each
collection clears marks, marks and sweeps across a registry holding about
200,000 objects, so running it per carrier multiplies memory traffic rather
than dividing work.

⚠️ **THE TEXT HEAP WAS THE HYPOTHESIS AND WAS WRONG.** `alg_collect` ends in
`text_sweep`, which walks `text_chunks` and both spare tables, so a carrier
"collecting its own" was reaching shared state on every collection whatever the
program allocated. Making those per carrier too reads 1.77x / 1.58x / 1.07x
against 1.75x / 1.53x / 1.03x -- identical. It remains a CORRECTNESS
requirement, two carriers sweeping one text heap being a double free, and the
run before it was correct only because nothing in it allocated text.

⚠️ **AND THIS WORKLOAD IS THE WORST CASE RATHER THAN THE EXPECTED ONE.** It does
nothing but allocate, so collection is most of its time; `prism` measured 10%.
A consumer whose carriers mostly compute is nearer the compute row, and the
composed estimate of about 3x at four carriers stands. What this rules out is
collection-dominated work scaling at all.

### Where the one-carrier tax comes from, and how much of it is real

`PROPOSAL-THREADS.md`'s central constraint is that carriers cost nothing to a
program that never makes one, so the tax is the figure that decides whether any
of this ships. Four builds, each adding one thing, one carrier, median of seven:

| | | |
| --- | --- | --- |
| A | today, unchanged | 0.3860 s |
| B | + an `owner` field on every object | 0.3817 s — **-1.1%** |
| C | + the heap per carrier, refill unlocked | 0.4414 s — **+15.6%** |
| D | + the refill lock, the real scheme | 0.4496 s — **+1.9%** |

⚠️ **THE OWNER FIELD IS FREE AND THE REFILL LOCK IS NEGLIGIBLE, so essentially
all of it is the THREAD-LOCAL ACCESS on the allocation path.** That matters
because it is the component most likely to be reducible: a record reached
through a pointer measured 0% for generated code's block boundaries. Race
detection's storage costs nothing, which leaves gating the check as the whole
question there.

⚠️ **BUT THE 0% WAS MEASURED ON A DIFFERENT PATH, so this is a direction and not
a promise.** That figure was generated code reading `alg_root_top` once per
frame; the allocator reads `arena_next` and `arena_left` once per ALLOCATION,
inside the runtime rather than in emitted code. Removing it there is a change to
how `arena_alloc` is reached, not the emitter change already priced, and nothing
here measures it.

⚠️ **AND THE EARLIER +34% AND THIS +16.5% ARE BOTH REAL, DESCRIBING DIFFERENT
REGIMES.** The earlier pair had carriers not collecting, so every allocation was
fresh from the arena; these collect, so most come from warm spares -- which is
`prism`'s 99% case and the realistic one. Two builds differing in more than the
thing being priced is the mistake, and the lesson is the one the null variant
already taught one section up: compare against a build that differs in exactly
one way.

### The record behind a pointer: the tax was the implementation, not the design

`exec.awk` is the production shape -- one struct for what a carrier owns, one
thread-local POINTER to it, and macros so that neither the runtime's own code
nor the emitted C changes a character.

| | | |
| --- | --- | --- |
| today, unchanged | 0.3862 s | — |
| the record, carriers **off** | 0.3859 s | **-0.1%** |
| the record, carriers **on** | 0.3807 s | **-1.4%** |
| per-field `_Thread_local` | 0.4489 s | **+16.2%** |

⚠️ **SO THE TAX WAS THE NAIVE SCHEME AND NOT THE FEATURE.** Qualifying each of
the fields `_Thread_local` costs a descriptor access per FIELD per use;
qualifying one POINTER costs a descriptor lookup per function, which the
compiler hoists on its own, and an L1 load per access thereafter. The first is
+16%, the second is nothing. Every earlier figure in this file for the
one-carrier tax -- +34%, then +16.5% -- was measuring the first.

⚠️ **AND NO EMITTER CHANGE IS NEEDED, which the assembly settles rather than the
clock.** Generated code writes `alg_root_top = r;` at every block boundary --
4,612 sites across `bootstrap/*.c` -- and a macro expanding to
`alg_exec()->root_top` emits the same opcodes in the same registers, the struct
offset folding into the addressing mode. With carriers OFF it is a plain global
access again, identical but for the symbol. One emitted program, both
configurations, selected by one `-D`.

⚠️ **THE SWITCH WAS SEEN TO SWITCH, which output alone could not show.** The ON
build carries **170** TLS descriptor loads and the OFF build **none**, so the
two are genuinely different programs rather than one compiled twice -- the rule
this repository already applies to a fast dispatch arm.

⚠️ **SO `ALG_CARRIERS` IS WANTED FOR PORTABILITY AND NOT FOR SPEED.** A platform
without threads still needs the gate, in the shape [INI-008] already uses for
foreign calls and coroutines. But it is not an optimization switch, because
there is nothing measurable to switch off -- which also means the
configuration matrix need not double for performance's sake.

### Handover, which corrects the "no barrier needed" finding above

A carrier that computes something and hands it back is the ORDINARY pattern --
`prism`'s mesher building a chunk and giving it to the main carrier is exactly
this shape -- and under per-carrier collection it corrupts silently.

`handover.c`: a carrier allocates a two-element List, publishes it, then does
ordinary work that reaches its own safe points.

| | |
| --- | --- |
| no churn, so no collection | `[11, 22]` — correct |
| 2M rounds, the carrier collects | **`[1999999, 2000000]`** — someone else's data |
| the same under `ALG_POISON=1` | `Subscript target should be an ordinal.` |

Those values are the churn's last iteration: the handed-back body was swept,
recycled, and handed to a later allocation while the main execution still held
it. A **silent wrong answer** in the ordinary configuration, caught only by
poisoning.

⚠️ **SO "THE BARRIER IS NOT NEEDED FOR A PER-CARRIER HEAP" WAS TRUE ONLY OF A
TEST WITH NO CROSS-CARRIER REFERENCES, and that was my own conclusion an hour
before this one.** The earlier runs were correct about what they measured:
carriers that share nothing can collect independently. Nothing in them shared
anything.

⚠️ **THE RESOLUTION IS THAT THE MARK NEEDS THE BARRIER AND THE SWEEP DOES NOT.**
A carrier's collection must mark from EVERY carrier's roots, because any of
them may hold the only reference to one of its objects -- and reading another
carrier's roots while it runs is exactly what the barrier is for. The sweep
afterwards is per registry and parallel. So the stop-the-world is proportional
to live data rather than to garbage, and the part that scales stays scaled:
mark under the barrier, sweep on your own.

⚠️ **AND THE OWNERSHIP CHECK DOES NOT COVER THIS, which is worth separating.**
Go's answer makes a carrier TOUCHING another's collection fatal; this is the
main execution touching a collection the carrier INTENDED to give it. Making
handover fatal would forbid the pattern carriers exist for, so the answer is
either marking from all roots, an explicit transfer of ownership, or a copy at
the boundary -- a language-level decision rather than a runtime one.

### The mark/sweep split, which decides how much the barrier costs

Under the segmented design only the MARK needs every carrier stopped -- it
reads every carrier's roots -- while clearing marks, sweeping and the text
sweep are per segment. `phases.awk` times the four phases, and the answer is
not one number:

| workload | clear | **mark** | sweep | text |
| --- | --- | --- | --- | --- |
| 200,000 discarded Lists, nothing live | 38.2% | **0.3%** | 55.5% | 6.0% |
| the compiler compiling itself | 10.0% | **59.4%** | 13.0% | 17.6% |

⚠️ **MARK IS O(LIVE) AND THE OTHER THREE ARE O(LIVE + GARBAGE), which is why the
share swings by two orders of magnitude.** A program that discards everything
spends its collection sweeping; one holding a large and growing structure
spends it marking. Neither figure describes a program of the other shape, and
quoting either alone would be the toy-rung mistake in a new costume.

For `prism` at 10% collecting and 3.90x parallel scaling, that brackets the
serial fraction between about 0% and 6%:

| | 4 carriers |
| --- | --- |
| the whole collection serial | 3.0x |
| mark serial at 59% of collection | **3.3x** |
| mark serial at 0.3% | **3.9x** |
| no barrier at all | 3.9x |

⚠️ **SO OWNERSHIP TRANSFER BUYS AT MOST 3.3x TO 3.9x, in the worst case for the
barrier, in exchange for a keyword and a silent-corruption footgun.** That is a
poor trade, and it is the measurement that chooses between the handover
options rather than taste.

⚠️ **AND THE BARRIER NEEDS STOPPED MUTATORS, NOT SERIAL MARKING -- which closes
most of even that gap.** Once every carrier is parked they can all mark, in
parallel: marking is read-mostly and its only write is a bool set to true,
where two carriers racing both write the same value. With work stealing the
mark divides by N as well, and the genuinely serial residue is the stop-and-
start handshake. **Reasoned, not measured**, and the hazards of parallel
marking are real -- but it is the direction, and it needs no language change.

⚠️ **THE INSTRUMENT REFUSES TO RUN UNLESS ITS HOOK APPLIED, because the first
attempt built cleanly and printed NOTHING.** `alg_shutdown` is `static` and the
patch expected `void alg_shutdown`, so the report was never called -- a
successful build and a silent run look exactly like a program that collected
nothing. The hook site is counted before the build and a count of zero aborts.

## What it does NOT measure

The scaling row's workload is **allocation-free on purpose**, so the free
lists, the registry triple, the four content-keyed caches and the arena are
never touched. All are still one copy for the process, all are named in
`PLAN-THREADS.md`'s audit column, and making them safe is the next experiment.
In the stop demonstration only the requesting thread allocates, for the same
reason.

⚠️ **SO THE SCALING FIGURE IS A CEILING AND NOT A FORECAST.** A toy rung does
not transfer: `finished/PROPOSAL-VM.md` quoted 42% off a tight arithmetic loop
and 1.45x off a three-instruction one, and both were wrong about real programs
by more than a factor of two. Every figure here is from the real runtime and
the real emitter, which is the most a spike can do about that.

⚠️ **AND `collect_disabled` IS SHARED, which the record being per-carrier makes
sharper.** `alg_root_grow` sets it when a carrier's own root stack cannot grow,
and it then disables collection for the whole process -- correct by [RT-029],
which says an implementation that cannot see all of its roots must decline, and
worth naming before it is met.

## Three harness errors, recorded because each produced confident wrong numbers

⚠️ **A COST THAT COMES OUT NEGATIVE IS THE HARNESS TALKING.** Every check first
measured as making the program FASTER, by up to 17%. Interleaving did not fix
it and nor did rotating the order: the baseline was the only binary not linked
with `world.c`, and it read 0.72 s in the harness against 0.595 s alone. The
fix is a NULL variant -- the field present and the library linked, with no
check inserted -- which also separates what the field costs from what the check
costs, and only the second is a design decision.

⚠️ **`date` HERE HAS ONE-SECOND RESOLUTION**, so the first run of the two cost
questions reported `+0.0%` for everything. The workloads time themselves with
`Clock` [RT-012].

⚠️ **A COLLECTION THAT FREES NOTHING PASSES EVERY CHECK.** The stop
demonstration reported twenty successful stops while freeing zero objects: the
warm-up call that computes the expected answer contains a loop, so its own safe
points collected about twenty times and swept all the garbage before a carrier
started. It exercised neither the mark walk across the carriers' separate root
stacks nor the sweep -- and it is what hid the fall-through fault above. The
garbage is made per stop now, and the count is reported so that a stop which
collected nothing cannot read as a success.

## The files

| | |
| --- | --- |
| `measure.sh` | the harness; `WORK=dir` keeps the sources, `RUNS=n` sets the sample size |
| `fib.a24` | allocation-free compute, recursive, for the scaling ceiling |
| `collections.a24` | subscript-heavy, for what an ownership check costs |
| `churn.a24` | a loop inside the called body, so carriers reach safe points |
| `allocate.a24` | builds and abandons a List every pass, for the allocation question |
| `allocate-thin.a24` | the same count of one-element Lists, for the payload probe |
| `driver.c` | runs one guest subprogram on N operating-system threads |
| `demo.c` | exercises a stop and a race rather than timing them |
| `handover.c` | a carrier hands a value back, then collects -- the last design question |
| `alloc.c` | runs an allocating subprogram on N carriers and checks every answer |
| `world.c` | the ownership check and the stop-the-world barrier |
| `own.awk`, `tick.awk`, `heap.awk`, `percarrier.awk`, `exec.awk`, `phases.awk` | the runtime patches, kept as files so they can be read |
