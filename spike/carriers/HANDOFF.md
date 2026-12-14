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

The last row is the honest state: a carrier runs **compiled** work. The machine
keeps ten arrays per execution and the tree walker keeps its environment, both
one set per process, so guest code on a second carrier would use the first's.
Until each owns a set per carrier, `Handoff` refuses there rather than
corrupting.
