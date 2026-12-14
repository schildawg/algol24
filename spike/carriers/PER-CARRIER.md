# Per-carrier machine state

The machine keeps **eighteen** module-level variables per execution — `Slots`,
`SlotsMade`, `SP`, the four `Frame*` plus `FramesMade` and `FrameDepth`, the six
`Try*` plus `TriesMade` and `TryDepth`, and `StopDepth` — swapped in `Stacks`
and `Standing`. One set for the process is right for a coroutine, which runs
alone, and wrong for a carrier, which does not.

`carrier var` is how a program says so, and `vm/Vm.a24` marks all eighteen.

## Measured

| | Fib (27) |
| --- | --- |
| one set for the process | **0.88–0.90 s** |
| eighteen per carrier, via `carrier var` | **0.95–0.96 s** |

About **+7%**, interleaved, both built by `./vm/build.sh`, both answering
196418.

⚠️ **A MICROBENCHMARK SAID ALL THREE CANDIDATES WERE IDENTICAL AND THAT WAS
WORTHLESS.** `vmstate.c` compares one set, eighteen separate thread-locals and
one record, and reads them within noise of each other — because with no call
inside the loop the compiler hoists every thread-local lookup out of it, so the
thing being measured is not in the measurement. A benchmark whose loop calls
nothing cannot price a thread-local. The real machine was the only instrument
that answered.

## ⚠️ For a project that vendors the runtime and hand-tunes the emitted C

The same change can be made **without the language feature**, by patching the
generated C directly. That is worth knowing for anyone who vendors `algol.c`,
emits the units and then hand-optimizes `Vm.c` — the recipe is short and the
traps are sharp.

1. In `Vm.c`, `Value v_slots;` becomes `_Thread_local Value v_slots;` for each
   of the eighteen: `v_slots v_slotsmade v_sp v_frameof v_frameresume
   v_framebase v_framecells v_framesmade v_tryip v_tryof v_tryframe v_trybase
   v_trysp v_trycells v_triesmade v_trydepth v_framedepth v_stopdepth`.

2. In `Vm.h`, `extern Value v_X;` becomes `extern _Thread_local Value v_X;` for
   the same eighteen, or the compiler says *thread-local declaration of
   'v_framesmade' follows non-thread-local declaration*.

3. ⚠️ **THE STATIC ROOT TABLE WILL NOT COMPILE**, and this is the step that
   catches people: `&v_slots` is **not a compile-time constant** once the
   variable is per-thread, so `static Value *roots_Vm[] = { &v_slots, … };`
   fails with *initializer element is not a compile-time constant*. Replace
   those eighteen entries with `NULL` and assign them in `init_Vm` **before**
   the `alg_roots(roots_Vm, N)` call.

Measured that way: **1.35 s against 1.41 s**, so **+4.4%**, four interleaved
passes.

⚠️ **THE 4.4% AND THE 7% ARE THE SAME CHANGE MEASURED THROUGH DIFFERENT BUILDS,
and the difference has not been attributed.** The hand-patch was built with a
plain `cc -std=c11 -O2 -flto -DALG_FFI -DALG_CARRIERS` line; the 7% figure comes
from `./vm/build.sh`, which probes for its own flags. So the gap is about the
build rather than the technique, and anyone tuning their own build should expect
a number of their own rather than either of these.

⚠️ **AND A WRONG ROOT FILL READS AS A SPEEDUP.** The first attempt pointed every
`NULL` slot at `&v_slots` instead of the real addresses. The machine faulted —
and the faulting run finished in **0.32 s against the baseline's 1.35**, which
looks exactly like a 4× win until you read what it printed. Check the answer
before the clock: a crash is the fastest possible result.

## What this does NOT do

Per-carrier storage alone does not let a carrier run guest code. The work also
needs the handover (`spike/carriers/HANDOFF.md`) and the runtime's own blocking
I/O to declare itself, since a carrier inside `fread` reaches no safe point and
a collection would wait for it forever.
