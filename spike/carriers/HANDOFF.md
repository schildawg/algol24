# Starting guest work on a carrier

`Handoff` parks a callable and answers a handle; a carrier's thread calls
`alg_carrier_call` with it and the work runs there. `handoff-shim.c` is the
shim and `handoff.a24` the program.

## The first design resumed a coroutine from C, and it was wrong

`alg_coroutine_resume` exchanges the runtime's execution record — roots, holds,
frames, renders. It does **not** exchange the machine's ten arrays, which
`Vm.a24` swaps in its own `Resume`, nor the tree walker's environment, which
`Switching`/`Switched` swap. A C-side resume goes around both, so the work ran
on the resumer's slots and overwrote them: a local of main's came back holding
another value's bytes, under the machine, silently.

That is this runtime's own rule one layer along — *three processors, three
currencies, one defect; ask what each keeps outside the C stack before trusting
a switch.* A carrier therefore starts **guest** code, and whatever resuming
happens is the guest's own.

## Two defects found by building the harness rather than by a report

`running`, `closing_co`, `close_answered` and `starting` were process-wide
statics, so two carriers resuming coroutines would share them and one carrier's
`Yield` would walk another's chain.

And the main execution was on no carrier roster, so `carriers_running()`
undercounted: a collection from a carrier stopped nobody, and the harness built
to catch an undeclared blocking call could not go red.

## ⚠️ The harness lied twice before it measured anything

**A 60,000-iteration churn never collected.** `ALG_COLLECT_EVERY` is read inside
`alg_tick_over`, which runs only once the DEFAULT 100,000 threshold is crossed —
so the override has no effect at all below it, and every green reported from a
smaller loop was about a program that never swept. Cross the default first.

**And `sweep(s)` counts the TEXT heap.** A churn allocating Lists reports 0
sweeps while collecting perfectly well, so the churn has to allocate text for
the figure to mean anything.

**`ALG_COLLECT_EVERY=1` over 400,000 iterations is not a deadlock, it is
400,000 stop-the-world handshakes.** It was read as a hang at 90 seconds. 150,000
iterations at the same interval completes, with 50,002 sweeps.

## Measured

| | |
| --- | --- |
| compiled, 150k iterations, `ALG_COLLECT_EVERY=1` | ok, **50,002 sweeps** |
| compiled, 400k, `EVERY=100` / `1000` / unset | ok, 3001 / 301 / 4 sweeps |
| the control, blocking NOT declared | **hangs**, as it must |
| the machine, the tree walker | refused by name |

## Where it stands, and what the remaining gap actually is

`Handoff` is a built-in on all three processors [RT-040]: **parking is
uniform** — a value into a table and an Integer back, `handles: 1 2` everywhere.
Only RUNNING the work differs, and the difference is not the one this file first
recorded.

⚠️ **IT IS NOT "PER-CARRIER STATE", IT IS WHO CAN CALL THE CALLABLE.**
`alg_carrier_call` runs the work through `alg_call`, which runs what the HOST can
call — a compiled subprogram. The machine's callable is a `VmClosure` and the
tree walker's an `ObjFunction`, both guest instances of those processors' own
classes, so each needs its own processor to run its own work. The machine now
has per-carrier stacks and still cannot be entered from C.

An earlier version of the refusal said "or run it on the machine" and was
measured wrong the first time a program asked: the machine refuses too, for this
reason rather than for want of state.

| | |
| --- | --- |
| compiled | **runs it** — 50,002 sweeps at `ALG_COLLECT_EVERY=1`, main's locals intact |
| the machine | refused: needs an entry point of its own |
| the tree walker | refused: needs per-carrier `Env`, declined as not worth the cost |

**What the machine needs** is the shape `alg_answer_close` and
`INSTANCE_RENDERER` already use: a hook the machine registers at start-up and
`alg_carrier_call` calls when present, so a carrier's thread enters the dispatch
loop rather than `alg_call`. Its per-carrier stacks are the half that is done.
