# Proposal: `Single`, a binary32 precision of Double

> **BUILT, 2026-12-05. The FORMAT was accepted and the TYPE declined.**
> `Buffer.PutSingle` and `GetSingle` are two new rows of [RT-022], and `Single`
> may be written in an `external`'s parameter or return type and nowhere else,
> where it means a C `float` [FUN-014]. `var S : Single`, `is Single`, `as
> Single`, binary32 arithmetic and `Array of Single` are refused by name.
> [TYP-014]'s "There is no `Single`" paragraph is rewritten, since it was the
> claim this changed. The body below is as it was written; this header and the
> closing section are the only things added.
>
> **The 17× came back exactly.** `PutSingle` measures **62 ns a value** against
> the hand-assembled **1052**, and against `PutDouble`'s 63 — which is what
> this document predicted a native one would cost. `conformance/0227`,
> `conformance/0228` and `refusals/0201` are the cases; all fifteen harnesses
> pass, the corpus at 290 under both processors with nothing diverging on the
> machine, and the seed is a fixed point in one generation.
>
> **What decided it was `Address`.** The measured case is a vertex buffer, and
> that path never meets a declared type: a Buffer is filled with `PutSingle`
> and handed to C as `Mesh.Address`, which [FUN-014] already provides. So the
> 17× measured here is answered in full by this document's own §3, and §1 is
> not on the way to it.
>
> ⚠️ **§4's example cannot work, and SDL 3 replaces it.** `glUniform1f` is not
> a linkable symbol on GL ES — `prism/spikes/spikeffi.c` resolves its entry
> points through `SDL_GL_GetProcAddress` and says so in its own header comment
> — so no foreign type makes it declarable, and that shim stays whatever the
> language does. What a foreign `float` genuinely unblocks is **SDL 3**, which
> is linked directly and made every pointer coordinate a float.
>
> **What remains open:** whether `var S : Single` ever earns its place, which
> wants a program that *holds* binary32 in a variable rather than passing it
> through to C. `Half` would be `PutHalf` and `GetHalf` on the same terms,
> which is a point in this answer's favor — a format generalizes once, where a
> precision in the type system would have to be generalized through widening,
> `is`, selection and three emitters again.

**Status:** open. Written 2026-12-05 out of the `prism` port (schildawg's voxel
engine, from Java over LWJGL to Algol-24 over SDL 3 and OpenGL ES 3).

[TYP-014] says **there is no `Single`**, and gives the reason: values are tagged
and one size, so a 32-bit float "would cost a reader '32-bit IEEE, less
precision' and buy nothing". Inside the language that is still true. This
proposal is about the one place it is not: **the boundary with C**, where
binary32 is the format of every GPU vertex, every GL uniform, and every SDL 3
coordinate. That boundary currently has no way to write one.

It proposes `Single` on the model [TYP-015] already uses for `Byte`: **not a
type of its own, but a constraint named where a type is written**. A value is
never *a Single*. It is a Double, rounded to binary32 where it meets the name.

---

## The demand, measured

**Three projects have met it independently.**

- **`shroom-slots`** decodes SDL 2's four-byte gesture floats by hand.
  `FloatAt` (`sdl.a24`) masks the word, takes out the exponent and fraction with
  shifts, and rebuilds the value as fixed-point millionths, because "the
  language reads whole words and eight-byte floats and nothing between".
- **`shroom-slots` again, the other direction.** Its `DEFECTS.md` H-9 records
  that `SDL_RenderGeometry` "reads an array of C floats, and there is no
  `PutFloat` on `Buffer`, so the IEEE-754 single has to be assembled and written
  as an Integer". The 3D spike that met this was reverted, and the game draws 3D
  with a software rasteriser instead.
- **`algol24-library`'s `mathffi.c`** exports `alg_float_mantissa` and
  `alg_float_exponent` for exactly this kind of bit work.

**The new demand is SDL 3 and OpenGL ES, and it is not occasional.**

- **SDL 3 made every pointer coordinate a float.** `SDL_MouseMotionEvent.x`,
  `.xrel`, the touch-finger positions and the pen axes are all `float`. A
  library `sdl3` unit cannot report where the mouse is without one.
- **OpenGL ES has no double vertex attributes at all.** `GL_DOUBLE` and
  `glVertexAttribLPointer` are desktop-only, so on Android and iOS a vertex
  buffer *must* be binary32.
- **Uniforms take binary32.** `glUniform1f`, `glUniform3f` and
  `glUniformMatrix4fv` take `GLfloat`. Today an `external` passes a Double as a
  C `double` [FUN-014], so declaring `glUniform1f` directly is undefined
  behaviour. Every such call needs a C wrapper whose only job is a cast.

**The cost of doing it by hand, measured.** `prism/spikes/single-bench.a24`
writes a million values into a Buffer, compiled with `algc --compile` and
`cc -O2` on an Apple M2 Pro:

| | per value | ratio |
| --- | --- | --- |
| binary32 assembled by hand (`PutDouble`, two `GetWord`s, round to nearest even, `PutWord`) | 1067 ns | 17× |
| `PutDouble` alone (what a native `PutSingle` would cost) | 62 ns | 1× |
| the same under `algvm`: by hand / `PutDouble` | 7768 / 1191 ns | 6.5× |

A voxel chunk's mesh is around 20,000 vertices of eight floats each. By hand,
that is about **170 ms a chunk**, against about 10 ms. The world streams
chunks while the player moves, so the difference decides whether the engine
can be written in Algol-24 at all, or has to put its mesher in C.

---

## The shape

### 1. A precision, named where a type is written

```
var S : Single := 0.1;
WriteLn (S);              // 0.10000000149011612
WriteLn (S is Double);    // true -- TYP-001 is unchanged
WriteLn (S * 2);          // a Double; arithmetic is never binary32
```

- **`Single` is predefined beside `Byte`, `Word` and `Short`** [TYP-015], and
  appears only where a type is written. `TypeOf` and [TYP-001] still answer
  `Double`.
- **At the six assignment contexts [VAR-017] a Double is rounded to the nearest
  binary32, ties to even**, and an Integer widens to Double first and is then
  rounded. Nothing is stored differently: the value stays a 16-byte tagged
  Double that happens to be exactly representable in binary32.
- **Arithmetic is never binary32.** `S * 2` is a Double, as `B + 1` on a `Byte`
  is an Integer. A program that wants the result single-precision assigns it to
  something declared `Single`.

**This is where the analogy with [TYP-015] bends, and it should be said.** A
subrange *refuses* a value outside its bounds. A `Single` *rounds* one that is
not exactly representable. Refusing would make `var S : Single := 0.1` an
error, and nearly every decimal literal would be one. Rounding is what
widening [VAR-017] already does: it "converts and refuses nothing".

**What it still refuses: a finite Double beyond binary32's range.**
`var S : Single := 1e39` is `1e39 is out of range for Single.`, in the voice of
`PutInt`'s narrowing diagnostic. Infinity and NaN pass through as themselves.
The alternative, rounding to Infinity as C does, turns a mistake into a value,
and this language does not do that elsewhere.

### 2. `is Single` is a representability test

```
WriteLn (0.5 is Single);      // true
WriteLn (0.1 is Single);      // false: 0.1 is not exact in binary32
WriteLn (1e39 is Single);     // false
WriteLn (1 is Single);        // false: only a Double is ever within one
```

This is the same reasoning as `X is Byte`: a program may **ask** about a
value. Selection still ignores the precision [FUN-013], so
`Take (S : Single)` and `Take (D : Double)` are one signature and a duplicate.

### 3. `Buffer.PutSingle` and `GetSingle`

| | |
| --- | --- |
| `PutSingle (At, X)` | four bytes, little-endian IEEE 754 binary32, rounded as in §1; refuses out-of-range as in §1 |
| `GetSingle (At)` | those four bytes, as a Double, exactly |

These sit beside `PutWord` and `PutDouble` [RT-022] and follow their offset and
bounds rules. `GetSingle` is exact, because every binary32 is a Double.

### 4. A foreign parameter or result declared `Single` is a C `float`

```
procedure Uniform1f (Location : Integer, X : Single);  external 'glUniform1f';
function  Ldexpf (X : Single, E : Integer) : Single;   external 'ldexpf' in 'libm';
```

`foreign_type` answers `ffi_type_float` for `Single`, as it answers
`ffi_type_double` for `Double` today. An argument is rounded on the way out by
§1's rule, because a parameter is one of the six contexts. A result is widened
on the way back, exactly. This is the half that lets a binding declare GL's
`float` entry points as what they are, rather than putting a cast in C.

---

## What it does not do

- **No storage change.** An `Array of Single` holds tagged Doubles, as an
  `Array of Byte` holds tagged Integers. A program that wants packed binary32
  uses a Buffer, which is what this makes possible.
- **No binary32 arithmetic**, and so no second set of numeric rules. [EXP-006]
  is untouched.
- **No literal syntax.** `0.1` is a Double, and becomes a Single where it is
  assigned to one.
- **`Real` is unchanged.** It stays a spelling of `Double` [TYP-014]. The
  sentence "There is no `Single`" is replaced, along with the argument after it.

---

## Implementation, as far as it can be seen

- **Front end:** `Single` joins the predefined subranges in `Token.a24` and the
  list in `TypeChecker.a24` beside `'Byte', 'Word', 'Short'`. It is a
  *precision* rather than bounds, so the table grows a kind.
- **Widening:** the runtime's declared-type widening (`algol.c`, beside the
  existing Integer-to-Double arm) gains a Single arm: widen an Integer, round
  through `(double)(float)x`, and refuse finite overflow. All three processors
  share it.
- **`is`:** canonicalised at its two use sites, as [TYP-014] describes for
  `Real`. The test is `x == (double)(float)x` and within range.
- **Buffer:** `PutSingle` and `GetSingle` in the runtime's Buffer methods, the
  VM's, and the interpreter's host Buffer. Then the `Has (...)` lines in
  [RT-021]'s surface case.
- **FFI:** one line in `foreign_type`, plus the float arms in the argument
  and result marshalling.
- **Seed generations:** the interpreter only *reads* the declared type and
  calls a Buffer method, so this should not need two generations of the seed,
  unlike a new built-in name. This is still to be confirmed by
  `fixedpoint.sh`.
- **Editors:** `Single` is a type name, not a keyword, so the VS Code grammar
  changes only if it highlights the predefined type names.

### Conformance cases this would add

1. `a-single-rounds`: assignment in all six contexts; `0.1` becomes
   `0.10000000149011612`; an Integer widens; arithmetic stays Double.
2. `a-single-is-a-question`: the `is Single` table above.
3. `a-buffers-singles`: round trips of `1.0` (`00 00 80 3F`) and `-0.1`
   (`CD CC CC BD`), offsets, and the bounds diagnostic.
4. `a-foreign-single`: `ldexpf` from libm, under a build with foreign calls.
5. Refusal: `1e39` assigned to a `Single`, and `PutSingle` of it.
6. Refusal: `Take (S : Single)` beside `Take (D : Double)` is a duplicate.

---

## Open questions

- **Rounding or refusing an inexact value.** This proposal rounds, for the
  reason in §1. A stricter language would refuse and make the program write
  `Round32 (X)`. That is uniform with [TYP-015], and unusable with decimal
  literals.
- **Overflow to Infinity or refusal.** This proposes refusal. GL never wants an
  infinite vertex; a C programmer would expect `inf`.
- **`1 is Single`.** False here, matching `1.5 is Byte`. The argument for true
  is that `var S : Single := 1` is accepted. The argument for false is that
  `is` asks about the value, and the value is an Integer until it is widened.
- **`Str` of a rounded value prints the Double's shortest form**
  (`0.10000000149011612`), not binary32's (`0.1`). That is honest, because the
  value *is* that Double, but it will surprise someone. Printing binary32's
  shortest form would need the value to remember that it came through `Single`,
  and it cannot: values are not retagged.
- **Whether `Half` (binary16) follows.** GL ES uses it for compact vertex
  attributes. No project has asked, so this proposal does not include it.

---

# The answer

Written 2026-12-05, against the document above.

## The measurement reproduces, and the spike is sound

`prism/spikes/single-bench.a24` was re-run here rather than taken on trust:

| | as proposed | re-run |
| --- | --- | --- |
| compiled, by hand / `PutDouble` | 1067 / 62 ns | **1087 / 65 ns** |
| `algvm`, by hand / `PutDouble` | 7768 / 1191 ns | **7885 / 1212 ns** |

Within noise both ways, and both of the spike's own assertions pass —
`SingleBits (1.0) = 0x3F800000` and `SingleBits (-0.1) = 0xBDCCCCCD` — so the
hand-rolled round-to-nearest-even is correct as well as slow. The gap is real
and the number is the right number to have measured.

## Two of the three demands point the other way

`FloatAt` in `shroom-slots/sdl.a24` is quoted accurately, down to the
fixed-point millionths.

The H-9 citation is not. The sentence quoted exists at
`shroom-slots/DEFECTS.md:1662`, but H-9 is titled **"`PutInt` cannot write a
word with its top bit set"** and is about a color at full alpha. The float
sentence sits under a heading reading *"Not the same as the float question,
which turned out to be nothing"*, and that paragraph ends **"It is not recorded
here."** It then names `algol24-library`'s `mathffi.c` as **the answer** —
where this proposal cites that same file as a third independent demand.

⚠️ **A report withdrawn is weaker evidence than a report filed, and the policy
asks for the latter.** Two of three demands are one project deciding the gap
was not worth recording, plus the workaround it was content with. That is not
nothing — a project that reverted a 3D spike is evidence of something — but it
has to be presented as what it is. `prism` is the first-party demand here and
it carries the proposal on its own.

## §4's example is the one case a foreign float cannot serve

```
procedure Uniform1f (Location : Integer, X : Single);  external 'glUniform1f';
```

This does not work, with or without `Single`. `prism/spikes/spikeffi.c` says
why in its own header comment: GL entry points "are loaded through
`SDL_GL_GetProcAddress` rather than linked", and `alg_spike_gl_load` resolves
them into a dispatch table at run time. A bare `external` has no symbol to
find, on any platform.

The 393-line shim this proposal says `Single` would end is also not a float
shim. It exists for proc-address loading, for its `READY` guards, and for
unpacking SDL 3 event structs into a Buffer;
`alg_spike_gl_clear_color (double r, …)` casting to `GLfloat` is one line
inside a file with thirty other reasons to exist.

**What a foreign `float` does unblock is SDL 3, which this proposal's own first
bullet names and its example does not.** SDL 3 is linked directly, and
`SDL_RenderPoint`, `SDL_SetRenderScale` and the rest take `float` by value —
which today cannot be declared **at all**. `foreign_type` answers
`ffi_type_double` for `Double`, so an eight-byte double meets a four-byte
`float` and the ABI mismatch is garbage; anything else falls through to that
function's `ffi_type_sint64` default, silently. That is a hard gap and one line
of runtime closes it.

## [VAR-018] is the rule §1 has to argue with

§1 defends the rounding against [TYP-015] and against widening converting and
refusing nothing. It does not cite the rule that says no:

> **[VAR-018]** Narrowing is refused in every one of those contexts.
> `var X : Integer := 1.5;` is a mismatch: the value does not fit, and
> **choosing how to lose the fraction is not a decision a declaration should
> make silently.**

`var S : Single := 0.1` is that sentence verbatim. The *letter* of [VAR-018] is
about types, and Double-to-Double is not a type mismatch — so it does not
literally forbid this. Its stated *reason* forbids it exactly.

⚠️ **A rule can be the defect, and amending one is allowed — but it has to be
done out loud.** The case for §1 is that [VAR-018]'s reason should not extend
to precision within a type, and that is an argument worth making. This document
does not make it, because it does not know the rule is there.

## What the type would cost

The implementation sketch reads as one arm per processor. It is more, and two
of the sites fail as wrong answers rather than as refusals:

- **`SUBRANGE_NAMES` is three parallel lists of `(name, low, high)`**
  (`compiler/Token.a24`), filled by the resolver and read by the checker, the
  interpreter and both emitters. A program adds to it as well
  (`type Digit = 0 .. 9`, [TYP-016]). "The table grows a kind" is a structural
  change to a table five passes and every program share.
- ⚠️ **`VmEmitter` erases a subrange to `Integer` when recording parameter
  types for selection.** Add `Single` to that table naively and a `Single`
  parameter records `Integer`, so selection matches the wrong thing. Not a
  diagnostic.
- ⚠️ **Widening is three implementations, not one shared arm.** `alg_widen` in
  `bootstrap/algol.c` for the C back end, `Interpreter.a24`'s own `Widen`
  written in Algol-24, and `OP_WIDEN` against `OP_SUBRANGE`'s three-element
  payload for the machine. All three test `IsSubrange` first, so all three
  would run a bounds check over a Double.
- **`is` is not canonicalizable the way `Real` is**, which is what [TYP-014]
  means by no part of the implementation past the front end knowing the alias
  exists. `Real` folds to `Double` and everything downstream runs unchanged; a
  representability test is a new question, so it needs `ALG_KIND_*` and
  `alg_is_kind`, `VmEmitter`'s `TESTABLE_TYPES` chain, and
  `Interpreter.SatisfiesType`. That chain has already cost this project
  `is Pointer` once, as a silently wrong answer.
- **`Str` cannot be repaired**, which §"Open questions" records and undersells.
  A `Single` holding `0.1` prints `0.10000000149011612`, in a program where
  that is every coordinate and every uniform, forever. §"What it does not do"
  explains why it can never be fixed: values are not retagged. A precision that
  cannot print in its own precision is unpleasant to read, which is the test
  this language applies.

That last point is also the argument for where the rounding belongs. **It only
prints badly because the rounded value goes on to live in a variable.** Round
at the boundary — the four bytes in a Buffer, the `float` on the C stack — and
there is no value in an unlabeled precision to print.

## What is built instead

Two Buffer members, and one type name legal in one position.

| | |
| --- | --- |
| `PutSingle (At, X)` | four bytes, little-endian IEEE 754 binary32 |
| `GetSingle (At)` | those four bytes, as a Double, exactly |
| `Single` in an `external` | `foreign_type` answers `ffi_type_float` |

The rules, which are mostly rules this language already has:

- **Rounds to nearest, ties to even** on the way in. Exact on the way out,
  because every binary32 is a Double.
- **Overflow refuses, in a sentence that already exists.** A finite Double past
  binary32's largest finite is `Double 1.0E39 is too large to use here.` —
  which is the sentence `PutInt` already prints for an out-of-range Integer,
  verified against the binary rather than drafted. §1's
  `1e39 is out of range for Single.` invents a second voice for one rule.
- **Infinity and NaN pass through as themselves**, being exactly representable
  in binary32 rather than out of range.
- ⚠️ **Underflow rounds silently to zero, and this document does not mention
  it.** The asymmetry is deliberate: a value too small to represent is
  precision loss, which rounding does anyway, where a finite number becoming
  `Infinity` is a change of kind. Gradual underflow through binary32's
  subnormals comes free from the hardware.
- **Offsets and bounds follow `PutWord`'s**, so an offset outside the buffer is
  `Offset I out of range 0..N.` with `N` being `Length - 4`.

**One name, one meaning: `Single` is IEEE binary32, four bytes** — in
`PutSingle`, in `GetSingle`, and in an `external`. The precedent is exact
rather than analogical: `PutWord` already uses a subrange name to mean "four
bytes unsigned" while `Word` is not a type either. `shroom-slots` called it
`PutFloat`; `Float` is a word this language uses nowhere, `Double` and `Real`
being the spellings, so `Single` is the name that introduces no second
vocabulary.

**And it is refused everywhere else, by name:** `Single names a C float and may
be written only in an external declaration.` The precedent is `extension`,
which is permission rather than a kind of declaration and is refused on a
method, a constructor, a property and a nested subprogram — a spelling legal in
one position only is a shape this language already has. It keeps [TYP-014]'s
sentence true where it was always true, and it is the reversible direction:
`var S : Single` can be added later if something measures a need for it, and
cannot be taken back once programs depend on the rounding.

### Conformance cases

1. `a-buffers-singles`: round trips of `1.0` (`00 00 80 3F`) and `-0.1`
   (`CD CC CC BD`), an offset at the end of the buffer, the offset diagnostic,
   Infinity and NaN through, and a value underflowing to zero.
2. Refusal: `PutSingle` of `1.0E39`.
3. `a-foreign-single`: `ldexpf` from libm, under a build with foreign calls —
   this document's own good example, and the one needing no GL.
4. Refusal: `var S : Single` outside an external declaration.

### What it does not touch

No `SUBRANGE_NAMES` kind, no `OP_SUBRANGE` payload change, no third widening
arm, no `ALG_KIND_*` or `TESTABLE_TYPES` entry, and no value printing in a
precision it is not labeled with. The Buffer half is the shape v0.5.0's
`Load`, `Save` and `GetText` already took: the member in `buffer_method`, its
arity in `member_of`'s Buffer table, `compiler/ObjBuffer.a24`'s `Get` and
`Invoke`, and `vm/Vm.a24`'s `HOST_METHODS`, `HostHasMember` and arity arms.
One seed generation, because the interpreter reaches a Buffer member by name
rather than needing a built-in the seed does not know.

## Where that leaves `prism`

The measured 17× in full, its mesher in Algol-24, and SDL 3's float API
declarable without a cast in C. What it does not get is `var S : Single`, which
nothing it showed needs — the GL shim stays either way, because those entry
points were never declarable.
