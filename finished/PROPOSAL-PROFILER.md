# Proposal: a sampling profiler in the runtime

**Status:** built, and released in v0.9.0. Accepted on 2026-12-24 with the
changes in the review at the end. **Built: §4, the collector's account; the five entry points; §1, time sampling
on the machine; and §3, allocation sampling.** A method is named with its class
where a global holds the class, a period is reported as the clock measured it,
and an allocation is sampled at a random interval averaging N. On the machine a
guest object is counted as a `VmInstance`, not by the program's class. Written 2026-12-22 out of the `prism` port, after a week of finding
where the time goes by guessing and printing; copied here from `prism`'s vendored
copy of the core, where it was filed. The unit in §2 is `algol24-library`'s to
write, over entry points the runtime exports.

This proposes **a sampling profiler for Algol-24**: switched on from outside a
program without changing it, costing a program nothing when off, and answering
three questions a program cannot answer about itself today:

1. **Where does the time go**, by function and by line, on every carrier?
2. **Who makes the garbage**: which functions allocate what, and how much?
3. **What did the collector cost**: each pause, and what it was marking and sweeping?

## Why

`prism` is a game of about 58 000 lines on `algvm`, with work on several
carriers at once. In one week, every performance question cost a hand-made
instrument, a rebuild and several runs, and the answer still came by elimination:

- **A hitch every 17 seconds (prism P-127).** Finding that it was the collector
  took a patched copy of `algol.c` printing each pause. Finding what made the
  garbage took a second patch sampling allocations by function name. Each patch
  was thrown away afterwards.
- **Four seconds of 100–385 ms frames after landing.** Finding the function
  took three probe builds, each adding `WriteLn` timings to a scratch copy of the
  game. It was one procedure called from one place.
- **A cave section's ground takes 2–7 seconds to build on a carrier (P-129).**
  Still unexplained: the meshing, the map lookups and the collector are all
  suspects, and there is nothing to ask.

Each of these would have been a single run with a profiler.

## What the core is asked to build

Three things, separable, in the order they are wanted:

1. **[§1] Time sampling.** A sampler thread in `algol.c` takes each running
   carrier's Algol-24 call stack every period (1 ms by default) and counts it.
2. **[§3] Allocation sampling.** Every Nth object made records the stack that
   made it and the object's type.
3. **[§4] The collector's own account.** Each collection's pause, its parts, and
   how much it marked and freed, written beside the samples.

**Not asked:**

- **Instrumenting each call** (entry and exit counted). It is exact but costs
  every call, and it changes what it measures; sampling does not.
- **A viewer.** The output is text, in a format existing flame graph tools read (§5).

## §1 Time sampling

**What a sample is.** For one carrier at one moment, a list of frames from
outermost to innermost, each a function and a line. On `algvm` this is already
in the carrier's own variables:

- `FrameOf[0 .. FrameDepth - 1]`, the chunk of each frame;
- `FrameResume[...]`, where each one resumes;
- `Running` and `IP`, the frame now running.

`Chunk.LineAt` turns an offset into a line. **No call or return does anything
new.** The sampler reads what the machine already keeps for its traces.

**How it is taken, safely.** A sampler thread wakes every period and sets a
per-carrier flag. Each carrier checks the flag at its next safe point, where it
already counts instructions for `COLLECT_EVERY`, and records its own stack. A
carrier reading its own variables needs no lock, and the sample is exact.

**Time in C.** A carrier inside a foreign call (GL, SDL, a file) reaches no
safe point until the call returns, so it cannot answer the flag meanwhile.
Today the runtime knows only about *declared* blocking spans: its own I/O,
which declares itself so the collector does not wait for it. An ordinary
`external` call goes straight to `ffi_call` with no mark.

So `alg_foreign` is asked for two stores around `ffi_call`, made only while
profiling: the time it began and the symbol, in the carrier's own variables.
When the call returns, the carrier records one sample for each period it was
away, its stack with `[foreign: symbol]` as the innermost frame. No thread
reads another's variables, and the milliseconds spent waiting on the GPU are
named rather than lost.

**Carriers apart.** Each sample is tagged with its carrier, so the main thread's
frame and the work on others can be read separately. Time a carrier spends idle,
waiting for work, is counted as `[idle]`, not dropped, so the shares add up.

**Cost when on.** One flag load per instruction at the safe point already there,
and a stack walk once a period per carrier: at a 1 ms period and stacks of
30–60 frames, a few microseconds a millisecond, well under 1%. To be measured
as part of the build, and stated in the report's header.

**Cost when off.** Nothing beyond what the machine has now: the flag is never
set, the branch at the safe point is always false, and `alg_foreign` makes no
stores.

## §2 Switching it on

- **From outside:** `ALG_PROFILE=path` profiles the whole run and writes the
  report to `path` at exit. `ALG_PROFILE_PERIOD=microseconds` sets the period.
  No rebuild and no change to the program, as with `ALG_MARKERS` and
  `ALG_SWEEP_LATER` today.
- **From inside**, for a window of a run (the four seconds after landing, not
  the four minutes around them), a small unit `profiler`:

  ```algol24
  uses profiler;

  ProfileStart ();                 // begin counting, or go on
  ProfileStop ();                  // stop counting; what was counted is kept
  ProfileMark ('landed');          // a labelled point in the timeline
  ProfileWrite ('build/land.prof');// the report so far, written now
  ProfileReset ();                 // forget what was counted
  ```

  A game binds these to a key. Each is a no-op where the runtime has no profiler.

## §3 Allocation sampling

Every Nth object made (`ALG_PROFILE_ALLOC=N`, default 4096) records the
allocating stack and the object's type: List, Map, Array, Buffer, text, or an
instance of a named class. The report gives, by function, the objects made and
of which types, scaled back up by N.

This is what found prism's garbage by hand: two or three 16-number arrays per
joint per frame in `ApplyPose`, and `for … in` copying its list each time.

## §4 The collector's account

Each collection writes one line into the profile's timeline:

- when it happened and which carrier asked;
- the pause, split into reaching the roots, marking, sweeping and text;
- objects live and objects freed;
- for a stop marked by a sweep left to run later, how long that sweep took.

Laid beside the samples, this separates "the frame was slow because the world
stopped" from "the frame was slow because of the game's own code".

## §5 The report

One text file, three parts:

1. **A header:** the program, the period, how many samples, the measured cost of
   sampling, and the carriers seen.
2. **Tables**, by carrier and for all together: each function's **self** time
   (innermost frame) and **total** time (anywhere on the stack), as shares and
   milliseconds; the same for its hottest lines; allocation by function and type.
3. **Folded stacks**, one line per distinct stack with its count:

   ```
   main;Frame;DrawCaveFormations;FormedModelsOf 3146
   carrier 2;Run;NodeWork.Run;PlanetMesher.Make;Carving 6620
   ```

   This is the format flame graph tools take as it is, so a picture costs nothing to build here.

## §6 The other processors

**`algvm`** is the first and the one asked for: it has the frames (§1).

**Compiled C (`algc`)** keeps Algol-24 calls as C calls, so its stack is a C
stack. Two ways to answer, left to the core:

- keep a small shadow stack of `[function, line]` in the runtime, as compiled
  code may already need for its traces; or
- sample the C stack and name frames through the symbol table, which needs
  per-platform code.

**The tree walker** is a reference processor and is not asked to profile.

## Open questions

1. Whether the flag at the safe point (§1) or a sampler reading the carriers'
   published frame state directly is cheaper and simpler. The flag is proposed
   because it is exact and race-free.
2. Whether `ProfileMark` labels belong in the folded stacks or only in the timeline.
3. The default period: 1 ms is the usual answer, and 0.25 ms may be wanted for
   one-frame events at 60 fps.

## Review

Taken, because the demand is measured and no other tool can answer it: on
`algvm`, Instruments or `perf` see the machine's handlers -- `alg_add`,
`f_push` -- and never the guest's functions, which only the machine knows. No
language changes, so this is runtime and tooling. Seven changes, in order of
weight:

1. **The sampler cannot live entirely in `algol.c`.** The runtime has never
   known about the machine, which is a compiled program on it. The runtime
   owns the sampler thread, the request, foreign-call timing, allocation
   counting, the collector's account and the report; the machine REGISTERS a
   function that walks its own frames, as it registers `alg_vm_offer_handoff`.

2. **Free when off means no new per-instruction load.** The safe point already
   loads one global word on every pass, `alg_carrier_stop`; a sample request
   travels in the same word, so a run that does not profile pays nothing new.
   The C dispatch loop reaches `alg_safe_point`; `COLLECT_EVERY`, which §1
   names, is the Algol-24 loop's interval.

3. **Compiled C needs no shadow stack.** A `[function, line]` per call is the
   cost [ERR-003] declined for every program. Native profilers already name
   compiled code: a subprogram is `f_` and its mangled name (Annex G.3). §6
   becomes a pointer to Instruments and `perf`, and perhaps a script that turns
   a symbol back into its name. The tree walker stays out, as proposed.

4. **`uses profiler` is `algol24-library`'s.** The core ships no units. It
   exports `alg_profile_start`, `_stop`, `_mark`, `_write` and `_reset`, and
   the library's unit declares them, as `Offload` is built over the carrier
   primitives. The environment variables are the core's.

5. **A sample names the file as well as the line.** The script chunk holds
   every unit's top-level statements, so `Chunk.FileAt` goes beside `LineAt`,
   which `prism`'s P-14 found by naming the wrong file.

6. **`[idle]` needs defining.** A pool thread waiting on a condition variable is,
   to the runtime, a foreign call or a blocking span. Say which of those counts
   as idle and which as `[foreign: symbol]`.

7. **Allocation sampling costs every allocation when off**, a counter in
   `obj_alloc`, so it is measured as everything else is.

**Order:** §4 first, being mostly there -- the `[gc]` summary, `ALG_MEM_REPORT`
and the per-stop timing P-127 brought -- then §1 on the machine, then §3.

**The open questions:** a flag, carried in the existing word; marks in the
timeline only; 1 ms by default, the period adjustable.

## The entry points, agreed with `algol24-library`

`int32_t alg_profile_start(void)`, `alg_profile_stop(void)`,
`alg_profile_mark(const char *label)`, `alg_profile_write(const char *path)`
and `alg_profile_reset(void)`, exported for `dlsym`, and **never renamed once a
build carrying them is sent**: the unit finds them at run time so that a program
using it still loads on a release without them, and that lookup cannot catch a
misspelling at link time.

- Each answers **1** where it did something, **0** where the build has no
  profiler, and **2** where it failed -- a path `alg_profile_write` could not
  write. Positive and not negative, by `alg_carrier_call`'s reasoning in
  0.8.2: a caller testing the answer for truth must never read a failure as
  success. The library's rule that every foreign call has a test asserting a
  known value is why a void no-op would not do.
- `alg_profile_mark` copies its label, a String handed to C being promised for
  the length of the call alone.
- A mark is a point in the timeline and appears in no folded stack, which would
  split one stack's count across every label it ran under.
