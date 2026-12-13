# Proposal: threads — coroutines in the runtime, virtual threads over them, carriers under them

**Status:** open. Written 2026-12-11 out of the `prism` port, after it learned
to load a world behind its title screen a few milliseconds a frame.

This proposes **threads for Algol-24, virtual first**, in three levels that
share one surface:

| level | what it adds | who switches | shared state | what it costs a program that does not use it |
| --- | --- | --- | --- | --- |
| **1. coroutines** | `Coroutine`, `Yield`, a lazy walk, `finally` | the program, at `Yield` | shared, one runs at a time | nothing |
| **2. virtual threads** | `Thread`, `CriticalSection`, `Event`, a scheduler | the scheduler, at `Yield` and at waits | shared, one runs at a time | nothing |
| **3. carriers** | operating-system threads running level 2's | the scheduler, in parallel | shared, **locks required** | **+15%** on a call-heavy program, measured, until a cheaper scheme is found |

**A program written to level 2 runs unchanged on level 3**, as a Java program
written to `Thread` runs unchanged on Loom's virtual threads: the class is the
same, and code does not ask which kind of thread it is on. The surface is Free
Pascal's `TThread`, named as this language names things.

Levels 1 and 2 are proposed for building. Level 3 is designed here so that
nothing in 1 and 2 forecloses it, and is left to its own measurement. Two
smaller changes ride along because the levels need them and because they were
wanted on their own: **`finally`** (§4), and **a rule for the variable of a
`for … in`** (§5), which the three processors answer two ways today.

## What the core is asked to build

Four things, each separable — any one may be declined, reordered or answered
smaller without the others — in the order they are wanted:

1. **[§5] The variable of a `for … in` is fresh on each pass**, as the tree
   walker and the C back end already make it, and `algvm` brought into line.
   A rule written down and one processor changed.
2. **[§4] `finally`**, closing a `try` after its handlers; a refusal for
   leaving one by `Exit`, `break`, `continue` or `goto`.
3. **[§1, §2, §8] `Coroutine` and `Yield`**, stackful, in `algol.c`: a stack
   switch per platform, the three pieces of per-execution state swapped, the
   collector scanning every coroutine. **`Close`** (§4) once `finally` exists.
4. **[§3] `Next` and `Current` as the sixth structural protocol**, walked
   lazily by `for … in`, which `Coroutine` answers.

**Not asked, and described only so the choice is visible:**

- **The stackless lowering** of §"Two designs". It was measured in order to be
  rejected; nothing in this document wants it built.
- **An `iterator` declaration** or any new syntax for generators (§3).
- **`Thread`, `CriticalSection`, `Event` and the scheduler** (§6, §7). They are
  `algol24-library`'s, written in Algol-24 over items 3 and 4, and are here to
  show the core what its primitive must carry.
- **Level 3**, operating-system carriers (§9). Designed so that nothing above
  forecloses it, and left to its own measurement: its first step is an
  experiment, not a build.

⚠️ **`finished/PROPOSAL-CONCURRENCY.md` WAS REJECTED, AND THIS DOES NOT ARGUE
FROM IT.** It refused coroutines on one ground: *"A feature one processor of
three has is not a feature of this language"*, suspending being easy on
`algvm` and very hard in the tree walker and in compiled code. That ground is
answered below on its merits (§8): **all three processors are C programs built
on one runtime, `algol.c`**, and a coroutine is a switch of C stacks inside it.

---

## The demand, measured

### Work a frame at a time

**`prism` keeps five hand-written resumable tasks, and every one carries its
place in fields that exist only to resume.** Each takes a `Deadline` in
nanoseconds, works until the clock passes it, and remembers where it stopped:

| task | what it does | kept only to resume |
| --- | --- | --- |
| `PlanetMesher.Advance` | meshes a node of the planet's ground | `Next`, `Tiles`, `NextTile`, `Growing`, `Seaed` |
| `PlanetMesher.GrowSome` | grows the props of a node | `PlanetPatch.GrowNext`, `GrowGrown` |
| `Session.StepPlots` | cuts a plot from the ground and meshes its chunks | `PlotJob`: `Next`, `Cuts`, `Chunks`, `Mesh`, `Parts`, `Signed` |
| `Session.ReadPlots` | reads a plot's cubes from its save | a five-element list: shape, plot, file, props file, column |
| `StepLoading` (game) | makes a world behind the title scene | `BoundStage`, eight stage constants, a 115-line `case` |

Nineteen pieces of resume state, and a `case` whose only job is remembering
which line comes next. **The bookkeeping is where the bugs were.** Three parts
of `Advance` — a node's sea, its grass, its upload — ran back to back without
reading the clock, because stopping between them needed a new flag (`Seaed`)
and nobody had written one. A frame budgeted for 19 ms took 40 to 52, in 45
frames of a load. It was found by measuring, not by reading.

### Work no bookkeeping reaches

**Two hitches remain, because the work is a deep call tree rather than a
loop:**

| | |
| --- | --- |
| making the moon's world (`Session.MakeOrb`), when Play lands on the moon | **0.5 s**, in one frame |
| making the character creator's window, from the title's New | **4.2 s**, in one frame |

To pause inside either, every subprogram on the path would have to become
resumable — the mesher's state machine, repeated down the call stack. **Only a
coroutine with a stack of its own can give way from inside a call it did not
write.**

### Work that wants cores

**Building the ground near the player is 22 s of work on one core**: 544 nodes
for the nearest 500 units, 572 for 3,000, each meshed in about 40 ms. Time
slicing shares one core fairly and cannot shorten it. That is level 3's demand,
and it is a real one; §9 is what it would cost.

### Cleanup that a raise skips

**The machine has paid for the missing `finally` once already.** `NestedRun`
(`vm/Vm.a24`) puts eleven registers back after a nested run. When a raise came
through, it once did not, and its comment records what followed: *"The program
then went on to give every right answer and died at its last statement with
`Index -1 out of range`, which names neither the nested run nor the raise."*
The fix catches the raise into two variables, `Failed` and `Blew`, restores,
and raises again — and records a second trap met on the way, that `on E : Any`
matches nothing [VAL-005], so the first version of the handler never ran.

**The tree walker restores its scope twice** for the same reason
(`ExecuteBlock`, `compiler/Interpreter.a24`), in a catch-all that re-raises and
again after the `try`: two copies to keep the same.

**`prism` has the hole open in two places written this week, five settings
between them.** The loader sets `Lending` and `PlotsLater` around making a
session; the title scene sets `UseStill`, `KeepMeshes` and `SkipPlots` around
entering one. A raise between leaves each set for whatever is made next.

---

## Level 1: coroutines

### Two designs, measured

#### Stackless, as C# does it

C# never suspends a stack. A method containing `yield return` is **rewritten by
the compiler** into a class: its locals become fields, its body a `switch` on a
state number inside `MoveNext`. Done in Algol-24's parser — where `case`
already becomes an if chain [STM-012] and the counted `for` a `while` [STM-006]
— every processor would receive ordinary code.

The lowering can be written by hand today, so it was measured: walking
0 … N − 1, N = 2,000,000, the sum checked equal in every row (Appendix A).

| | compiled (`algc --compile`, `cc -O2`) | `algvm` |
| --- | --- | --- |
| the loop itself | 17 ns a value | 0.69 µs |
| a class written to `Next` and `Current` by hand | 89 ns | 3.7 µs |
| lowered into a **closure**: locals captured [FUN-009], a `case` on a state | **145 ns** | **5.5 µs** |
| lowered as **C#** does: a class, locals as fields | 171 ns | 7.0 µs |

⚠️ **C#'S OWN SHAPE IS THE SLOWER ONE HERE.** A field read through `this` costs
more than a captured cell.

It would remove the nineteen fields. **It reaches neither hitch.** A stackless
coroutine pauses only in its own body: `MakeOrb` would have to become an
iterator, and everything it calls that should pause too — the "colored
function" of C#'s `async`, where every caller of an asynchronous method must
become asynchronous itself. And it cannot become a thread, whose code is
ordinary code that waits where it likes.

#### Stackful, as Lua, Modula-2 and Java's virtual threads do it

A coroutine has **a stack of its own**. Resuming switches to it; `Yield`
switches back, from whatever depth it is called at. Loom built virtual threads
on exactly this: a `Continuation` that yields from any depth, and a scheduler.

The switch, measured in C on the machine `prism` runs on (Apple silicon), a
coroutine handing a counter back 2,000,000 times (Appendix B):

| | a resume and its yield |
| --- | --- |
| `swapcontext` (POSIX `ucontext`) | **1,140 ns** |
| a switch written by hand: callee-saved registers and `sp` | **22 ns** |

`swapcontext` saves and restores the signal mask, a system call each way, which
is why a runtime carries its own switch: 25 instructions on AArch64, as few on
x86-64, and on Windows the operating system's own `CreateFiber` and
`SwitchToFiber`.

**Twenty-two nanoseconds is less than the stackless lowering costs.** The rows
are not the same measurement — the stackless one includes a call and a
dispatch per value — but a stackful `Yield` needs no dispatch on the way back
in either: the coroutine continues from the instruction after the call.

**Stackful, then.** It answers both hitches, it is what threads are made of,
and it is not slower.

### 1. `Coroutine`, a built-in class

```algol24
var C := Coroutine (Body);        // Body: a subprogram value taking no arguments
while C.Resume () do WriteLn (C.Current);
```

- **`Coroutine (Body)`** makes a coroutine that has not started. `Body` is any
  subprogram value taking no arguments [FUN-011]: a top-level subprogram, a
  nested one with its captures, a bound method. Nothing runs until the first
  `Resume`, as a C# iterator runs nothing until the first `MoveNext`.
- **`C.Resume () : Boolean`** runs it until it yields, answering `true`, or
  until `Body` returns, answering `false`. Resuming one that has returned is the
  runtime error `Can't resume a finished coroutine.`; resuming one that is
  running — itself, or one further up the chain of resumes — is
  `Can't resume a running coroutine.`
- **`C.Current`** is the value last yielded: `nil` before the first, and after
  a bare `Yield ()`.
- **`C.Done : Boolean`**, a property [CLS-017], is whether `Body` has returned.
- **`C.Close ()`** — §4, once `finally` is in the language.

**Asymmetric, as Lua's and C#'s are.** A coroutine gives way only to whoever
resumed it. Modula-2's `TRANSFER` is symmetric — any coroutine hands control to
any other — and a symmetric transfer is two lines over an asymmetric one with a
scheduler, which is what level 2 is. The reverse is not true of exceptions: an
asymmetric coroutine has a resumer for a raise to return to.

**A raise leaves through `Resume`.** A value raised in `Body` and caught nowhere
there ends the coroutine, which is then `Done`, and `Resume` raises it again in
the resumer, where a `try` around the `Resume` catches it as it would any other
[STM-016].

### 2. `Yield`, a built-in procedure

```algol24
procedure Yield ();            // give way, handing nothing
procedure Yield (V : Any);     // give way, handing V as Current
```

**A procedure, not a statement, and not a keyword.** A stackful `Yield` is a
call, made from any subprogram at any depth below the `Resume`; a keyword would
suggest the opposite, that it belongs to the body it is written in, as C#'s
`yield return` does. It takes one or no arguments, as `Str` takes one, two or
three [RT-028], and a held `Yield` answers both counts [FUN-011].

**Outside every coroutine, `Yield ()` returns at once, and `Yield (V)` is the
runtime error `Yield of a value outside a coroutine.`** The bare form means
*give way if anyone is waiting*, which is what library code wants: `MakeOrb`
can say it after each band of the moon's map and be called from a loader's
coroutine, where it pauses, or from a command-line start, where it does not.
Java's `Thread.yield` and Free Pascal's `ThreadSwitch` mean the same and are
harmless on the main thread. A *value* yielded with nobody to receive it is a
mistake, and saying so is what a value is for.

### 3. `Next` and `Current`, the sixth structural protocol

[TYP-011] makes a class iterable through `Elements`, and **snapshots** what it
answers [STM-009], saying why: *"a lazy protocol would be a different feature
and would take that guarantee away."* This is that different feature, under a
different name, so that guarantee keeps its own.

**A class instance is walked lazily when its class declares `Next` taking no
arguments and a `Current` read without parentheses**, a field or a property.
`for var X in B do S` runs `while B.Next () do begin X := B.Current; S end`,
asking for each element as it goes and snapshotting nothing.

- **`Elements` wins where a class declares both**, so nothing that walks today
  walks differently. A class with only `Next` and `Current` is today
  `Can only iterate a collection or a String.`, so the protocol turns an error
  into a walk and changes no working program.
- **A protocol is a name and a shape** [TYP-011]: `Next` taking an argument, or
  a *field* named `Next` — `prism` has two — is not this one.
- **`break` leaves a lazy walk** as it leaves any other, and the walked instance
  stays where it was.
- **`Coroutine` answers it**, `Next` being `Resume`. A generator needs no
  syntax of its own:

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

That is C#'s `foreach`, which has always been **structural** — it asks for
`GetEnumerator`, `MoveNext` and `Current` by name, not for an interface — as
Algol-24's five protocols already are. The name is `Next` because `MoveNext`
distinguishes an enumerator from an `IEnumerable`, a distinction this language
does not draw.

**A C#-style `iterator` declaration is not proposed.** `function F () :
Coroutine` with a nested `Body` is the whole of what its syntax would save, and
the language changes on measured demand. If programs write the nested `Body`
often enough to count, the sugar lowers onto this at parse time, as [STM-012]'s
does, without touching a processor.

### What it makes of `prism`

`GrowSome` today, then as a coroutine's body:

```algol24
function GrowSome (P : PlanetPatch, Deadline : Integer) : Boolean;
begin
    if P.GrowTiles = nil then Exit true;
    var First := true;
    while P.GrowNext < P.GrowTiles.Length do
    begin
        if not First and (Deadline > 0) and (SDL_GetTicksNS () >= Deadline) then Exit false;
        First := false;
        var Tile := P.GrowTiles[P.GrowNext];
        for var Rule in Shape.Spawning do SpawnInTile (P, Tile[0] as Integer, Tile[1] as Integer, Rule, P.GrowGrown);
        P.GrowNext := P.GrowNext + 1;
    end
    if P.GrowGrown.Length > 0 then P.Spawned := P.GrowGrown;
    P.GrowTiles := nil;
    P.GrowGrown := nil;
    Exit true;
end
```

```algol24
procedure Grow (P : PlanetPatch);
begin
    var Grown := [];
    for var Tile in P.GrowTiles do
    begin
        for var Rule in Shape.Spawning do SpawnInTile (P, Tile[0] as Integer, Tile[1] as Integer, Rule, Grown);
        Yield ();
    end
    if Grown.Length > 0 then P.Spawned := Grown;
end
```

The clock moves to the one place that drives the work — `while
(SDL_GetTicksNS () < Deadline) and Job.Resume () do;` — and a check forgotten
between two parts, `Seaed`'s bug, cannot be written: there is no check to
forget, only a `Yield` to leave out, whose absence makes one longer step rather
than a wrong one.

---

## 4. `finally`

```
TryStmt = "try" Statements
          ( "except" Handlers [ "finally" Statements ] | "finally" Statements )
          "end" .
```

```algol24
var Old := Lending;
Lending := Here;
try
    Bound := MakeSession (Kind);
finally
    Lending := Old;
end
```

**The keyword is Delphi's and Free Pascal's; the combination is C#'s.** Free
Pascal writes `try … finally … end` and `try … except … end` as two statements
and makes a program nest one in the other to have both: two `try`s and two
`end`s to say one thing. Algol-24's `try` is already one statement with its
handlers inside it [STM-017], so `finally` closes it, after them, where C# and
Java put it. `finally` joins [LEX-010]'s list, which grows to 45; no unit in
`compiler/`, `vm/`, `algol24-library`, `prism` or `shroom-slots` uses the word
as a name.

**The rule.** The statements after `finally` run once, whenever control leaves
the `try`: by falling off the end of its body or of the handler that ran; by
`Exit`, `break`, `continue` or a `goto` that leaves it; by a raise, after the
handler that caught it, or, where none did, before the raise goes on; and by a
coroutine being closed while suspended inside it. A raise inside them takes the
place of whatever was leaving, as in C# and Java.

**Leaving a `finally` by `Exit`, `break`, `continue` or `goto` is refused where
it is written**, with `Can't leave a 'finally' by 'Exit'.` and its siblings.
Java allows a `return` there and it silently discards the exception on its way
out, which is the trap; C# refuses it (CS0157), and so does this. The check is
the Resolver's, as [STM-024]'s is.

### `Close`: what a coroutine owes on the way out

A suspended coroutine can now be inside a `try` whose `finally` has not run.
**`C.Close ()` runs them.** It resumes the coroutine with its `Yield` answering
by **unwinding** — not by raising: every `finally` between the `Yield` and
`Body` runs, innermost first, and **no handler matches the unwind**, so a
catch-all cannot swallow it and leave the coroutine running. Python learned
that one the hard way, and made `GeneratorExit` stop inheriting from
`Exception` so that catch-alls would let it pass.

- **A `Yield` during the unwind** is the runtime error
  `A closing coroutine can't yield.`, raised in the closer.
- **Closing one not yet started** marks it `Done`, running nothing; closing one
  `Done` does nothing; closing one running is `Can't close a running coroutine.`
- **A coroutine collected while suspended does not run its `finally`s.** No
  program code runs inside the collector, which is what keeps a collection from
  raising, allocating or yielding. Python runs them at collection; this says
  instead that a coroutine wanting its `finally`s run is closed.
- **A `for … in` left early does not close what it walked** (§3). C#'s
  `foreach` disposes its enumerator, but a C# `foreach` made that enumerator
  itself from an `IEnumerable`; here the coroutine is the program's, which may
  mean to walk on.

### How each processor does it

- **The tree walker** already sends `Exit`, `break`, `continue` and `goto` up
  the host's stack as exceptions — the reason [STM-024] cannot jump inward — so
  every way out of a `try` arrives at one place. A `finally` is a catch-all
  there that runs the statements and sends on what arrived.
- **The C back end** already pops a frame at every jump out of a `try`
  ([STM-024]: *"A jump out of a `try` must leave its frame."*). The `finally` is
  emitted where the pop is, and on the raise path in the frame's handler before
  the raise goes on.
- **`algvm`** marks the region in its handler table as it marks a `try`, runs
  the block on the way through `Unwind`, and emits it before each jump that
  leaves the region.

---

## 5. The variable of a `for … in` is its pass's own

**Proposed rule:** the variable of `for var X in C` is **a fresh variable on
each pass**, as the locals its body declares already are, and a subprogram
declared in the body captures the pass it was made in. A counted `for` keeps
**one variable for the whole loop**, as [DCL-008]'s desugaring into a block
around a `while` makes it.

**Two processors of three already do it; the third does not.** A subprogram
declared in the body, called after the loop:

```algol24
var Fs := [];
for var X in [1, 2, 3] do
begin
    var Y := X * 10;
    function F () : Integer; begin Exit X + Y; end
    Fs.Add (F);
end
for var F in Fs do Write (Str (F ()) + ' ');
```

| | `X` | `Y` | prints |
| --- | --- | --- | --- |
| tree walker | its pass's | its pass's | `11 22 33` |
| compiled | its pass's | its pass's | `11 22 33` |
| `algvm` (0.5.7) | **the last pass's** | its pass's | `13 23 33` |

The specification says nothing either way, so it is not quite a defect against a
rule; it is a program with two answers, which is worse. It is also recorded as
`prism`'s DEFECTS.md P-22, where it was found.

**C# made exactly this change, in C# 5**, for exactly this reason: a lambda
capturing the `foreach` variable was the most reported surprise in the
language, and the variable became fresh per pass while the counted `for` kept
one. Go went further in 1.22 and made the counted loop per-pass too. This
proposes C#'s line, because it is the one the tree walker and the C back end
already draw, so that only the VM changes.

**Threads make it urgent.** Starting one per item is the first thing anyone
writes with level 2:

```algol24
for var Path in Sheets do
begin
    procedure Load (); begin Art.Add (ReadSheet (Path)); end
    Spawn (Load);
end
```

On the VM today, every thread loads the last sheet.

---

## Level 2: virtual threads

### 6. `Thread`, in Free Pascal's shape

```algol24
class Loader (Thread);
var Kind : String;
var Made := nil;
begin
    constructor Init (AKind : String); begin super.Init (); Kind := AKind; end

    procedure Execute ();
    begin
        Made := MakeSession (Kind);       // gives way inside, at any depth
        Made.ReadPlots ();
        BuildGround (Made);
    end
end

var L := Loader ('prism:planet');
L.Start ();

// Each frame, in the game's loop: every runnable thread a turn, till the budget is spent.
RunThreads (SDL_GetTicksNS () + Budget);
if L.Finished then MoveInto (L.Made);
```

**The members are `TThread`'s**: `Execute`, overridden — methods override by
name [CLS-011], so nothing more is needed; `Start`; `Terminate` and
`Terminated`; `WaitFor`; `Finished`; `Synchronize (Method)`; and, beside the
class, `Spawn (Body)` for a thread that is only a subprogram, and `Sleep (Ms)`.

- **A thread is a coroutine and a place in the scheduler's queue.** `Start`
  makes the coroutine of `Execute` and queues it. `Finished` is its `Done`.
- **`RunThreads (Deadline)` resumes each runnable thread in turn** until the
  deadline: what `prism`'s `StepLoading` does by hand, an arm of a `case` at a
  time, and what a game loop wants — the threads get the part of the frame it
  can spare.
- **`WaitFor`** from a thread yields until the other is `Finished`; from the
  main program it runs the scheduler until it is.
- **`Sleep (Ms)`** in a thread yields until the clock has passed it; on the
  main program it sleeps.
- **`Terminate` sets `Terminated`**, as Free Pascal's does, for `Execute` to
  notice and return; it does not stop a thread from outside. A thread that must
  stop where it stands is closed (§4), its `finally`s run.
- **`Synchronize (Method)` calls `Method`.** Every virtual thread is on the
  main thread's carrier already; the member is there so that code written now
  is correct on level 3.
- **A raise that ends `Execute`** is kept, as `FatalException` is in Free
  Pascal, and raised again by `WaitFor`.

**The scheduler is written in Algol-24**, in `algol24-library`'s `threads.a24`:
a queue of coroutines and a loop. It moves into the runtime only at level 3,
where it must run on more than one carrier at once; the members do not change
when it does.

### 7. Waiting between threads

**`CriticalSection`** — `Enter`, `Leave`, `TryEnter` — and **`Event`** —
`Signal`, `Reset`, `WaitFor (Ms)` — Free Pascal's `TCriticalSection` and
`TEvent`, with `SetEvent` named as this language would name it. On one carrier
they are a flag and a queue: `Enter` on a section another thread holds parks
the caller — takes it off the runnable queue — and `Leave` puts the next waiter
back. Nothing blocks the carrier; everything that waits yields.

⚠️ **ON ONE CARRIER, THREADS SWITCH ONLY WHERE THEY YIELD OR WAIT**, and code
between two such points runs alone. That is true of level 2 and **false of
level 3**. Code that leans on it — reading and writing shared state with no
section around it, because nothing could switch in between — is correct today
and racy tomorrow. The rule to write by is Loom's: **write as if threads are
threads.** A section that costs a flag test on one carrier is the same code
that is needed on four.

⚠️ **A BLOCKING CALL BLOCKS EVERY VIRTUAL THREAD**, as it did under early
Java's green threads. Loom answered it by rewriting the JDK's I/O to yield
rather than block. The same is open to `algol24-library`'s file and process
units — a read that polls and yields — and is not needed by the demand measured
here, which is all computation.

**`threadvar` is deferred.** Free Pascal's keyword gives each thread its own copy
of a unit variable, and `prism`'s `Lending`, `PlotsLater`, `UseStill`,
`KeepMeshes` and `SkipPlots` are what it is for: settings passed by global,
which two loaders at once would trample. With one loader, `finally` (§4)
suffices. Two loaders at once would be the measurement.

---

## 8. The runtime: one switch, three processors

**All three processors are C programs linked with `algol.c`.** `algc`'s tree
walker is the compiler compiled to C; `algvm` is `vm/*.a24` compiled to C; a
compiled program is its own output compiled to C. A stack switch in `algol.c`
suspends *whatever is running on that stack*: a compiled program's frames, the
VM's dispatch loop, or the tree walker's recursive evaluator. The objection that
*"the tree walker's live state sits in C locals of a recursive evaluator"* is
exactly why switching C stacks works for it: the locals come along with the
stack.

**What each execution owns is three pieces of state** (`bootstrap/algol.h`), and
a switch swaps them:

| | |
| --- | --- |
| the shadow stack of roots | `alg_root_stack`, `alg_root_top`, `alg_root_room` |
| the temporaries held for a statement | `alg_holds`, `alg_hold_top`, `alg_hold_room` |
| the chain of `try` frames | the current `AlgFrame` |

Everything else — the arena, the object registry, the per-unit roots, the
interned built-ins — is **shared, and safely so, because one execution runs at a
time**. No lock, no thread-local, and `alg_root_top` stays the plain global that
generated code reads and writes inline.

**The collector scans every live coroutine.** A suspended coroutine's roots are
its own shadow stack and holds, which its object keeps; the collector walks
them as it walks the running one's. A coroutine unreachable while suspended is
collected and its stack unmapped (§4: its `finally`s do not run).

**A raise crosses the switch by being carried, not jumped.** `Resume` installs a
frame at the bottom of the coroutine's own chain; an uncaught raise lands there,
on the coroutine's stack, is recorded, and the switch back delivers it to
`Resume`, which raises it again on the resumer's stack. A `longjmp` from one
stack into another is undefined behavior, and is never made.

**Each processor's own part is small:**

- **compiled code**: nothing beyond the runtime; `Coroutine` and `Yield` are
  `alg_*` functions like every built-in.
- **`algvm`**: its registers are module-level, and `NestedRun` already saves and
  restores them around a re-entry. A coroutine running VM code keeps a set of
  its own, with its own value stack, and the switch exchanges them. It cannot be
  done in VM data alone, as Lua does, because a `Yield` inside a `ToString` or a
  `Sort` comparer is below a host call on the C stack.
- **the tree walker**: its `Coroutine` *is* the host's, running the evaluator on
  the new stack — as its `Length` is host `Length` [FUN-011].

**A stack is reserved, not allocated.** `mmap` (or `VirtualAlloc`) reserves the
range, with a guard page under it, and the operating system commits pages only
as they are touched: a coroutine that never goes deep costs a page or two.
Copying stacks to grow them, as Go and Loom do, is not open to C, whose stack
holds pointers into itself.

---

## Level 3: carriers

### 9. Operating-system threads, under the same `Thread`

**Designed, not proposed for building.** What it would take, so that nothing in
levels 1 and 2 forecloses it, and what would decide it.

**The scheduler moves into the runtime** and runs on N carriers, each an
operating-system thread taking runnable virtual threads from a shared queue, as
Loom's `ForkJoinPool` does. `Thread`, `RunThreads`, `CriticalSection` and
`Event` keep their members; the sections and events become real ones, parking
virtual threads on the runtime's queue rather than in Algol-24. A program
written to level 2 that took its sections where it shared state runs unchanged.

**The per-execution record becomes per-carrier**, and that is the measured cost
of the whole level. With level 1, the three pieces of state of §8 are already one
record; carriers make *which record is current* thread-local. Measured on a
compiled `Fib (27)`, five runs each, with the six variables and the frame chain
marked `_Thread_local` in a copy of the runtime:

| | |
| --- | --- |
| as today | **16.8 ms** |
| the per-execution state thread-local | **19.4 ms** — **+15%** |

That is the call-heavy worst case, on macOS, where a thread-local is reached
through a descriptor call. It is paid by **every** program, threaded or not, for
as long as it is paid that way — which is why level 3 waits for its own
measurement and a cheaper scheme. The first to try: one thread-local read per
subprogram into a local pointer, the generated code using the pointer from
there, so a frame pays once rather than at every block.

**Collection stops the world at the safe points that already exist.** Every
processor has them — the compiled loop top (`alg_safe_point`), the machine's
dispatch loop, the walker's statement boundary — because the collector already
needed them to be precise. A collection on level 3 asks every carrier to reach
one and wait. A carrier in a foreign call is already at one: its roots are on
its shadow stack, registered before the call.

**Allocation takes a buffer per carrier**, so that the arena is not a lock on
every allocation.

**Races are the decision that level 3 cannot avoid.** Two threads adding to one
`List` without a section is a program bug; the question is what the runtime
owes it:

| | answer | cost |
| --- | --- | --- |
| Free Pascal | none: the program may crash | nothing |
| Go | detected cheaply and fatal: `concurrent map writes` | a flag per collection, set and checked per change |
| Java | memory-safe, results unspecified | the runtime's own structures guarded |

This proposes **Go's**, for the runtime's built-in collections: a raise rather
than a crash, the message naming the collection and the two threads, in a
language whose diagnostics have always named the culprit. It is unmeasured, and
it is the first thing to measure when level 3 is taken up.

**Free Pascal's interlocked operations** — `InterlockedIncrement`,
`InterlockedCompareExchange` — come with it, as built-ins, because they cannot
be written in the language. `threadvar` (§7) would be needed by then too.

**What would decide it:** `prism`'s 22 seconds of ground building on one core,
measured again on four carriers, against the +15%, or whatever the cheaper
scheme measures.

---

## The order of work

1. **§5's rule**, and the VM brought into line. Independent of the rest, and the
   smallest.
2. **`finally`** (§4). Wanted on its own; needed by `Close`.
3. **`Coroutine` and `Yield`** (§1, §2, §8), with the AArch64 and x86-64 switches
   and Windows fibers; **`Close`**; the **lazy walk** (§3).
4. **`threads.a24`** in `algol24-library` (§6, §7), and `prism` moved onto it —
   its loader, its mesher and its plots — as the measurement that the surface is
   right.
5. **Level 3**, on its own measurement (§9).

Each lands with its conformance cases passing under all three processors, as
every change does.

---

## What it does not do

- **No `async` or `await`.** C#'s are a stackless lowering with a scheduler
  behind them, and they color every caller. Virtual threads make waiting code
  cheap instead.
- **No values passed into `Resume`.** Lua passes values both ways; C#'s iterators
  hand them out only, and so does this. Nothing measured wants the other way.
- **No preemption.** A coroutine runs until it yields, a virtual thread until it
  yields or waits. A thread that never does holds its carrier, as one does in
  Loom. The safe points of §9 could be made preemption points later — Go's
  answer — and that would take level 2's run-alone guarantee away, which §7
  already says not to lean on.
- **No symmetric `TRANSFER`.** §1 says why; level 2's scheduler is the
  replacement.
- **No `iterator` declaration.** §3 says what it would save, and when to
  reconsider it.
- **No isolated-process concurrency.** That was the rejected proposal's answer,
  and Free Pascal's shared-state threads are this one's.

---

## Conformance cases this would add

| case | what it pins |
| --- | --- |
| `conformance/0250-a-coroutine-yields-and-resumes.a24` | `Resume`, `Current`, `Done`; nothing runs before the first `Resume` |
| `conformance/0251-yield-from-a-nested-call.a24` | `Yield` three calls below `Body`; every frame's locals intact after |
| `conformance/0252-a-coroutine-is-walked-lazily.a24` | `for … in` over an endless coroutine, left by `break` |
| `conformance/0253-next-and-current-are-a-protocol.a24` | a class walked lazily; `Elements` winning over `Next`; a field `Next` not the protocol |
| `conformance/0254-a-raise-leaves-through-resume.a24` | an uncaught raise in `Body` caught around `Resume`; `Done` after |
| `conformance/0255-yield-outside-a-coroutine.a24` | bare `Yield ()` returns; `Yield (V)` is the error |
| `conformance/0256-resuming-a-finished-or-running-coroutine.a24` | both runtime errors, by message |
| `conformance/0257-yield-inside-a-callback.a24` | `Yield` inside a `ToString` called by `Str`, and inside a `Sort` comparer |
| `conformance/0258-ten-thousand-coroutines.a24` | ten thousand suspended at once; abandoned ones collected |
| `conformance/0259-finally-runs-on-every-way-out.a24` | falling off the end, `Exit`, `break`, `continue`, `goto`, a raise caught and one not |
| `conformance/0260-a-raise-in-finally-replaces.a24` | the raise leaving `finally` is the one the caller sees |
| `conformance/0261-except-then-finally.a24` | both in one `try`: the handler, then the `finally` |
| `conformance/0262-closing-a-coroutine.a24` | `Close` runs the `finally`s innermost first; a catch-all does not stop it; yielding while closing is the error |
| `conformance/0263-a-for-in-variable-is-its-pass-s.a24` | §5's table, one answer from all three processors |
| `refusals/0202-leaving-a-finally.a24` | `Exit`, `break`, `continue` and `goto` out of a `finally` |
| `refusals/0203-finally-is-a-keyword.a24` | `var Finally := 1;` |

`threads.a24`'s own tests live with it in `algol24-library`: a thread per item
of a list, each seeing its own; a section held across a `Yield` keeping a second
thread out; `WaitFor` raising what ended `Execute`; `Sleep` in a thread not
stopping the others.

---

## Open questions

1. **A coroutine's reserved stack size.** The tree walker recurses deeply per
   interpreted call, so interpreted coroutines need more stack than compiled
   ones. One reservation large enough for both (1 MB, nearly free reserved
   rather than committed), or `Coroutine (Body, Size)`?
2. **Bare `Yield ()` outside a coroutine** returning at once (§2). Erroring
   would be stricter, and would make library code ask first — which needs a way
   to ask, a second built-in.
3. **Whether collection should run a suspended coroutine's `finally`s**, as
   Python does (§4). Proposed not: it puts program code inside the collector.
4. **Go's line or C#'s for the counted `for`** (§5). C#'s changes one processor;
   Go's would change all three.
5. **Where `Thread` lives.** In the library at level 2 (§6); at level 3 the
   runtime must know about threads, and `Thread` may then belong in the core, as
   `TThread` belongs in Free Pascal's RTL.
6. **The x86-64 and Windows switches** are not yet written or measured here; the
   AArch64 one is.

---

## Appendix A: the stackless measurement

`bench.a24`, run as `algvm bench.a24`, and as `algc --compile --out=out
bench.a24 && cc -std=c11 -O2 -o bench out/*.c && ./bench`; three runs each, the
middle reported. The lowered form is what a parser would emit for

```algol24
iterator Upto (Last : Integer) : Integer;
begin for var I := 0; I < Last; I := I + 1 do Yield I; end
```

```algol24
class Iteration;
var Step;
var Current : Any;
begin
    constructor Init (AStep); begin Step := AStep; Current := nil; end
    function Next () : Boolean; begin Exit Step (this); end
end

function Upto (Last : Integer) : Iteration;
begin
    var State := 0;
    var I := 0;
    function Step (It : Iteration) : Boolean;
    begin
        while true do
            case State of
                0 : begin I := 0; State := 1; end
                1 : begin
                        if not (I < Last) then begin State := -1; Exit false; end
                        It.Current := I;
                        State := 2;
                        Exit true;
                    end
                2 : begin I := I + 1; State := 1; end
            else
                Exit false;
            end
    end
    Exit Iteration (Step);
end
```

The C#-shaped row is the same `case` as a method of a class whose fields are
`State`, `I`, `Last` and `Current`.

## Appendix B: the stackful measurement

`switch.c` and `switch.S`, built with `cc -O2`. The coroutine's first frame is
laid out so that the switch's `ret` lands in a trampoline that calls the body.
Saved: x19–x30 (x29 the frame pointer, x30 the return address) and d8–d15, the
AArch64 callee-saved set; `sp` stored into the slot of the coroutine left, and
loaded from the one entered.

```asm
_coro_switch:                  // x0: where to keep this sp; x1: the sp to resume
    sub sp, sp, #176
    stp x19, x20, [sp, #0]
    stp x21, x22, [sp, #16]
    stp x23, x24, [sp, #32]
    stp x25, x26, [sp, #48]
    stp x27, x28, [sp, #64]
    stp x29, x30, [sp, #80]
    stp d8, d9, [sp, #96]
    stp d10, d11, [sp, #112]
    stp d12, d13, [sp, #128]
    stp d14, d15, [sp, #144]
    mov x9, sp
    str x9, [x0]
    mov sp, x1
    ldp x19, x20, [sp, #0]
    ldp x21, x22, [sp, #16]
    ldp x23, x24, [sp, #32]
    ldp x25, x26, [sp, #48]
    ldp x27, x28, [sp, #64]
    ldp x29, x30, [sp, #80]
    ldp d8, d9, [sp, #96]
    ldp d10, d11, [sp, #112]
    ldp d12, d13, [sp, #128]
    ldp d14, d15, [sp, #144]
    add sp, sp, #176
    ret
```

The three pieces of runtime state of §8 add six loads and six stores to each
switch, unmeasured here and not expected to show against the 22 ns.

## Appendix C: the thread-local measurement

`fib.a24` — a doubly recursive `Fib (27)`, five times — compiled with
`algc --compile`, then compiled again from a copy of the emitted directory in
which `alg_root_stack`, `alg_root_top`, `alg_root_room`, `alg_holds`,
`alg_hold_top`, `alg_hold_room` and the runtime's `frames` chain are declared
`_Thread_local` in `algol.c` and `algol.h`. `cc -std=c11 -O2`, Apple silicon,
macOS; the two binaries alternated five times, every pair within 0.1 ms of
16.8 and 19.4.
