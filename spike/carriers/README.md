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
| `driver.c` | runs one guest subprogram on N operating-system threads |
| `demo.c` | exercises a stop and a race rather than timing them |
| `world.c` | the ownership check and the stop-the-world barrier |
| `own.awk`, `tick.awk` | the runtime patches, kept as files so they can be read |
