# Proposal: a written type may be met by an untyped expression

**Status:** open. Written 2026-12-11, reviewing
`algol24-library`'s `PROPOSAL-TYPE-PARAMETERS.md` of the same day.

**From:** `algol24-library`, as a user of the language, which asked for a type
variable on a subprogram — and from `prism` before it, whose
`PROPOSAL-MATH.md` asked the library for typed `Min` and `Max` and set the
whole chain going. This answers the demand both of them measured with a
smaller change. The type variable is not refused here; it is left open as a
separate decision, and the closing section says what would still be left for
it to do.

**Concerns:** [VAL-001]'s five assignment contexts, which do not agree with
each other about an untyped expression. One acceptance rule and one run-time
guard, applied to the contexts that have neither. No new syntax and no new
concept.

---

## Summary

An untyped expression cannot meet a written type:

```console
var D : Double := Min (A, B);
Expected Double, found an untyped expression.
```

`algol24-library`'s `math` has four routines — `Abs`, `Sqr`, `Min`, `Max` —
that take their result type from their argument. The language has no way to
say so, so they are written untyped, and every caller that wants the value in
a typed variable writes a cast. `prism` has written 101 of them.

The library asked for a type variable, `function Min (A : T, B : T) : T`, so
the checker could *know* the type. What the measurement actually shows is that
the checker does not need to know it. **Of the five assignment contexts
[VAL-001] names, two already accept an untyped expression and three refuse
it** — and the three that refuse are where the casts are written.

What is proposed is that all five accept it, and that the three gaining the
acceptance also gain the guard the parameter context already carries. Nothing
is written differently; a hundred-odd casts stop being necessary.

---

## The demand, measured

| | |
| --- | --- |
| casts in `prism/engine/*.a24` to get a typed `Min`/`Max` | **101** |
| routines in `math` untyped for this reason alone | **4** — `Abs`, `Sqr`, `Min`, `Max` |
| positional `Min`/`Max` call sites in the library | **32** — 21 in units, 1 in examples, 10 in `REFERENCE.md` |

Those are the library's figures, taken from its own document. The three that
follow are this one's, measured on 0.5.7.

The library also measured the obvious workaround and declined it: typed
overloads beside the untyped pair work, and a positional call then has three
signatures of its arity, so every one of those 32 sites begins raising
`'Min' selects among 3 overloads at run time.` **That reasoning is sound and
is adopted here.** The warning is honest — selection *is* at run time
[EXP-013] — so the conclusion to draw from it is that the overloads are the
wrong route, not that the warning should be quieter.

---

## The five contexts do not agree, and that is the finding

With an untyped right-hand side, on 0.5.7, identically under all three
processors:

| [VAL-001] context | written as | statically | guarded at run time |
| --- | --- | --- | --- |
| a declaration | `var D : Double := …` | **refused** | no |
| an assignment | `D := …` | **refused** | no |
| a field | `D := …` inside a method | **refused** | no |
| a **parameter** | `Show (…)` | **accepted** | **yes** — selection |
| a **declared return type** | `Exit …` | **accepted** | no |

So an untyped value may already travel into a written `Double` — by being
passed to a subprogram, or by being returned from one — and may not be stored
in a variable of that type. There is no rule behind the split. It is the
contexts the checker reaches through `Assignable` refusing what the contexts
it reaches through selection accept.

⚠️ **A declared `Any` is refused in the same three**, with
`Expected Integer, found Any.`, which is the sharper form of the same
inconsistency: `Any` is the written spelling of "no promise", and a parameter
takes it where a declaration will not.

### What the parameter context does that the other three do not

`alg_param_of` is the guard, and its acceptance rule is already the one a
declaration wants:

In the order it asks:

| | |
| --- | --- |
| the declared type is absent, or `Any` | pass |
| it is a subrange | through `alg_widen`, which raises outside the bounds |
| the value is `nil` | pass [VAR-005] |
| the value's type is `Any` | pass |
| the types are equal | pass |
| the value widens to it — Integer to Double, Char to String | **convert**, through `alg_widen` |
| the value is an instance of a declared class | pass |
| anything else | `no_match` |

Measured against what a declaration accepts today, that rule is the same rule:
`var D : Double := 5;` answers `5.0`, `var S : String := 'a';` answers a
String, and `var N : Integer := nil;` answers nil. So this is not a new
semantics for the three contexts — it is the semantics they already have,
extended to the one case they currently refuse outright.

### A declared return type is enforced by nothing

Row five of that table deserves its own sentence, because it is a defect in
its own right and it was found by reviewing the library's proposal rather than
by any gate.

```algol24
function Untyped (X);
begin Exit X; end

function Lie () : Integer;
begin Exit Untyped ('a string'); end

begin
    var N : Integer := Lie ();
    WriteLn (N);
    WriteLn (N is Integer);
end
```

prints `a string` and then `false`, under the interpreter, the machine and
compiled C alike. The static half accepts an untyped `Exit` against a written
return type, and the dynamic half does not exist: `alg_widen` widens or
returns its argument untouched, and only a subrange violation raises there.

⚠️ **So a written return type is a comment.** It is believed by every caller
and checked by nobody, which is why `var N : Integer` can hold a String
without any processor objecting. [VAL-001] makes it an assignment context; it
is the one context enforced by neither half.

---

## What is proposed

**1. The three strict contexts accept an untyped expression.** A declaration,
an assignment and a field take a right-hand side whose type the checker does
not know, exactly as a parameter and a return already do. `Assignable` answers
true where the actual type is `''` or `Any`.

**2. Those three emit the guard.** Where the checker could not settle the
type, the processor checks it — the acceptance rule above, reported in the
shape a declaration wants rather than as a selection failure. `alg_param_of`
answers `No matching signature for <Name>.` because at a parameter that is the
fault; at a declaration the fault is
`Expected Double, found String.`, so this wants a sibling of that function
rather than that function.

**3. A declared return type gets the same guard**, which closes the section
above. One acceptance rule in one place, reached from four of the five
contexts; the parameter keeps selection, which already asks it.

**4. Where the checker DOES know the type, nothing changes** — not the static
answer, not the emitted code. `BoundValue` already elides `alg_widen` where the
declared type is absent or `Any` and where `Elidable` proves the call the
identity, which is the same question asked once more: a guard is emitted only
where the static answer was unknown.

### What this is worth

- **The 101 casts go**, and `prism` writes `var D : Double := Min (A, B);`
- **`Abs`, `Sqr`, `Min` and `Max` stay untyped and stop costing the caller
  anything.** `CLAUDE.md` in the library has carried *"a type-preserving
  routine must be written untyped, and that costs the caller something"* since
  those four were written; this is what retires that sentence, without the
  library editing a signature.
- **`REFERENCE.md`'s ten positional examples stop needing a cast**, which
  matters more than the count suggests: they stand as the recommended usage.
- **DEF-35's symptom dissolves.** A module-level `var` or `const` declared
  below a body that reads it has no type there, so a correct program is
  refused as `Expected Integer, found an untyped expression.` It reaches this
  compiler's own sources: `ObjFunction.a24` declares `EXACT` below `Select`,
  which reads it, so writing `for var Pass : Integer := EXACT;` makes `algc`
  refuse the file it was built from. Under this rule it compiles and the guard
  passes, because the value really is an Integer. The invisibility behind
  DEF-35 remains and stops having a consequence.
- **It costs `prism` nothing at run time.** They pay `as Double` today, which
  is a check that raises; they would pay a widen-or-check instead. The same
  work, less text.

### What it does not do

- **No existing program changes meaning.** On the static side this is a pure
  loosening, so the only programs it reaches are ones that do not compile
  today; where a type is known it is still compared exactly as now. The one
  behavior change is to row five, where a declared return type begins being
  enforced — see the open questions, because that half has a migration and the
  rest does not.
- **It does not make an untyped expression typed.** `var D : Double := Min (A, B);`
  then `D` is a Double because `D` is declared one, which is what a written type
  is for. The *expression* stays untyped, so
  `WriteLn (Min (A, B) * 2.0)` is unaffected either way.
- **It does not touch overload selection**, nor the rule that no static rule
  may read argument types in order to choose between signatures [EXP-013].
- **It does not add a built-in, a keyword, a token or a spelling.**

---

## Why not the type variable

The library's ask would work, and it is the better shape for one thing this is
not: it makes the result *statically* known, so
`var S : String := Min (A, B)` with Double arguments is refused at compile time
where this proposal refuses it at run time. That is a real advantage and it is
smaller than it looks, because the error is caught either way.

Against it:

- **It manufactures a promise nothing checks.** With the body compiled as
  untyped code — the document's own cheapest answer to its open question 2 —
  `function Bogus (A : T) : T; begin Exit 'surprise'; end` binds `T` to
  `Double` at the call and hands back a String. The three strict contexts are
  the only place that promise would be enforced, and they would be enforcing
  it by believing it. Given the section above, a written return type is
  already believed rather than checked; a type variable makes the believed
  thing vary per call site.
- **`T` has to be erased at run time or every call fails selection.** The
  library's own probe is that failure: `function Min (A : T, B : T) : T` parses
  today and answers `No matching signature for Min.`, because `alg_param_of`
  compares a declared type by name and there is no type called `T`. Three
  sites would have to learn it — the runtime's parameter guard, the machine's
  `Fits`/`EnterFrame`, and `ObjFunction.FitsAt`.
- **Two of its open questions have answers it did not expect**, below.
- **It is a type system's first rung** and says so honestly. This proposal is
  not one, which is the whole of why it is preferred: the demand measured is
  for assignability, and assignability is what it changes.

⚠️ **The two are not alternatives in the long run.** If this lands and a later
project measures a demand for a statically known result type — generic
containers would be the obvious source, not `math` — `of T` is still available
and this will not have made it harder. Nothing here spends the design space.

### Three corrections to that document, which stand whether or not it proceeds

**Its open question 1 has the conservative direction backwards.** It offers
refusing a mismatched unification as "defensible and the conservative start".
It is not conservative: `Min (2.5, 7)` answers `2.5` today and
`Min ('b', 'a')` answers `'a'`, so refusing where `T` cannot unify would break
working programs — against the document's own promise that nothing already
written changes meaning. `T` must degrade to `Any`, never refuse.

**Its open question 2 costs half the benefit, measured against the real
bodies.** `Min` and `Max` only compare their arguments and return one of them,
so a strict check against an opaque `T` passes. `Abs` is `Exit 0 - X` and
`Sqr` is `Exit X * X` — arithmetic on `T`, which a check with no constraints
must refuse. So "check the body" retypes two of the four routines the proposal
exists to retype.

**Its spelling needs declaring, and `of` is sitting there.**
`function Min of T (A : T, B : T) : T;` needs no new token and makes `T`
unmistakable from a class of that name, which the document correctly lists as
a risk. Not angle brackets: `<<` already has to be matched before the
comparison rule or it colours as two `<`s.

---

## Implementation, as far as it can be seen

**The checker.** `Assignable` answers true where the actual type is unknown or
`Any`. That is the whole static change, and it is one function — every check
goes through it.

**The emitter and the two other processors.** Where `Assignable` answered true
on an unknown actual type, emit the guard rather than nothing:

| | |
| --- | --- |
| `CEmitter` | `BoundValue` already decides whether to emit `alg_widen`; the guard is the same decision with a different callee |
| `VmEmitter` | `OP_WIDEN` already has five contexts [0140]; this is the same five, with the handler checking as well as converting |
| `Interpreter` | the tree walker's own declaration and assignment paths |

**The runtime.** One new function beside `alg_param_of`, same acceptance rule,
a declaration-shaped message. `alg_param_of` keeps its own wording and its
`called` argument, which exists because a lone subprogram binds its parameters
one at a time and has no candidate list to report.

⚠️ **Three processors must agree on the message**, and the located-line rule
applies: the tree walker and the machine name the file and line, compiled
Algol-24 does not [ERR-003], and both `render()`s drop that line.

### The migration row five has and the rest does not

Enforcing a declared return type will refuse programs that are wrong today and
compile. This repository has met that exact class before and recorded the
lesson: *"An unchecked parameter is where a WRONG ANNOTATION lives, and the
compiler's own source had one"* — `compiler/Expr.a24` declared
`LiteralExpr.Value : Expr` for a field holding a literal's value, and the note
ends *"Fix the mis-declaration before making the check strict, or the change
bricks the bootstrap."*

So the order is the same one that worked then: emit the guard as a `[WARN]`
first, count what it fires on across this repository, the library,
`shroom-slots` and `prism`, fix the annotations, then make it raise.

### What that measurement found

Taken early, with a checker instrumented to report every `Exit` of an untyped
expression against a written return type, and an interpreter instrumented to
report every returned value that does not satisfy one. The coverage column is
part of the result rather than a footnote:

| | unchecked sites | suites that ran | violations |
| --- | --- | --- | --- |
| the core | **59** — 22 under `compiler/Main.a24`, 37 under `vm/run.a24` | 255, 140 and 40 tests | **0** |
| `algol24-library` | 43 | 13 units, none failed to load | **0** |
| `shroom-slots` | 43 | 28 units, 2 could not load | **0** |
| `prism` | 8 | partial | **0** so far |

131 sites, mostly `Integer` and `String`. **No wrong annotation anywhere.** The
only dynamic reports at all were `OpShape` in `vm/Vm.a24` answering a `Char`
where it declares `String`, 81 times — a widening [VAL-001] that the guard
accepts, so a false positive of the probe rather than a finding.

⚠️ **THE FIRST RUN OF THAT MEASUREMENT WAS WORTHLESS AND LOOKED EXACTLY LIKE
THIS.** The probe was built in a scratch directory, so it had no library beside
it and no libffi: `prism` could not load a single unit, the library's own
`math.a24` failed 42 of its 78 tests, and `shroom-slots`' `inn.a24` died at its
first foreign call. It reported zero violations everywhere. A violation count
without the set it walked is the same silently green gate
`PROPOSAL-SHADOWED-LIBRARY.md` is about — and that proposal's diagnostic would
have said so on the first run instead of after four numbers had been believed.

So row five has **no migration to speak of**, which answers open question 1
below: it belongs in this increment rather than one of its own. The `[WARN]`
step stays in the plan anyway, because this measurement covers four
repositories and the population is everyone's.

### Conformance cases this would add

| | |
| --- | --- |
| an untyped expression meets a written type in all five contexts | the rule |
| the guard refuses a real mismatch, in each of the three new contexts | the other half of it |
| `var D : Double := 5;` and `var S : String := 'a';` still widen | what did not change |
| `var N : Integer := nil;` still passes | [VAR-005] |
| a declared return type refuses a value of another type | row five, once it raises |
| a known type still compares exactly, and emits no guard | the elision |

The first and the last are what would go red if `Assignable` were loosened
without the guard, which is the failure this proposal would otherwise be.

---

## Open questions

1. **Does row five belong here? — ANSWERED: yes.** It was the only part with a
   migration, and the measurement above found no wrong annotation in four
   repositories across 131 unchecked sites. So it is one increment, not two.
   A declared return type being unenforced remains a defect against [VAL-001]
   independent of everything else here, and `spec/DEFECTS.md` should record it
   as one whether or not this proceeds.
2. **What does a declaration's run-time refusal say?**
   `Expected Double, found String.` matches the checker's wording, which is
   the argument for it; it is also the wording of a *compile-time* message, and
   a reader seeing it at run time may look for a compile error that does not
   exist. The parameter context's answer to the same question was to name the
   subprogram.
3. **Is the guard elided under a switch?** Every program pays it where a type
   is unknown, which is where a cast was being paid before — so the measurement
   is likely a wash, and should be taken rather than assumed.
4. **Does this want a `[WARN]` of its own?** An untyped expression meeting a
   written type is now legal and carries a run-time check. That is the shape
   [ERR-010]'s warnings exist for — and it would fire on `prism`'s 101 sites
   the moment they delete the casts, which is the "scalpel rather than a
   migration" test failed. Probably not, and the question is worth writing
   down.

---

## Appendix: how the evidence was gathered

Every figure came from running the installed `algc` and `algvm` **0.5.7** and
the C back end on macOS/arm64, with stdout and stderr separated. The three
counts in the demand table are `algol24-library`'s, from its own document.

The programs: an untyped `Min` whose result is assigned to a `Double` in each
of the five contexts [VAL-001] names; the same with the parameter declared
`Any`; an untyped value passed to a `Double` parameter and then a String
passed the same way, to find the parameter context's guard; a function with a
declared `Integer` return answering a String, read back through `is`; a
declaration widening an Integer and a Char, and taking nil; `Min (2.5, 7)` and
`Min ('b', 'a')` for what a mixed call answers today; `5 as Double` for what a
cast does, which is refuse; and `function Min (A : T, B : T) : T` for what a
type variable does today.

`bootstrap/algol.c` was read for `alg_widen`, `widens_to` and `alg_param_of`,
and `algol24-library/math.a24` for the four routines' bodies.
