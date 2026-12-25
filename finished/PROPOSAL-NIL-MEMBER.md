# Proposal: `.?`, a member access that stops at nil

**Status:** built in v0.9.0 as [EXP-025]. Written 2026-12-24 from a question of Joel's
about Groovy's `obj?.method()`. Joel settled the open questions the same day;
the decisions are at the end.

**Built as proposed, with one change in the front end.** `GetExpr` gained no
`Safe` flag: the RECEIVER of a `.?` is wrapped in a `GuardExpr`, and the member
read is an ordinary one. Every pass already takes a parenthesized receiver, so
only the three evaluators had anything to learn. The warning leaves a
comparison with a written `nil` alone. This compiler's own
clean sites use it, thirteen of them. **Still open:** a subscript form, which
was declined.

`A.?B` reads the member `B` of `A` as `A.B` does, except where `A` is nil. Then
the rest of the chain is skipped, its arguments are not evaluated, and the
chain's value is nil:

```
if Was.?Contains (E.X, E.Y) then ...     // false where Was is nil
Grass.?Free ();                          // does nothing where Grass is nil
Here.On.Lot.?RefreshChunks (Meshes, Changed);
```

Plain `.` is unchanged and still raises on nil. That is the point of the
spelling: the program shows **where it expects nil**, and a nil anywhere else
is still reported.

---

## Why not make plain `.` stop at nil

That was the first question asked, and it is answered by the same programs
measured below. Where a guard reads a member and **compares** it or applies
**`not`** to it, a nil in place of the member turns the answer around:

```
// prism/gui.a24:2977
if (FocusedField <> nil) and not FocusedField.Visible then Focus (nil);
```

With a `.` that stops at nil, `not FocusedField.Visible` is `not nil`, which is
true, so `Focus (nil)` would run on every pass where nothing is focused. And:

```
// prism/engine/game.a24:7564
if (Coming <> nil) and (Coming.Entering <> AKind) then GiveUp ();
```

`nil <> AKind` is true, so the game would give up when nothing is coming. **49
of the 223 guards measured below have this shape.** Written as they are today
they are correct. Under an implicit rule each would still compile, run, and do
the opposite, with nothing reported. Three more costs follow from it:

- **A loop can run for ever.** `while not Queue.IsEmpty do` never ends on a nil
  `Queue`.
- **An action can be silently dropped.** `Document.Save ()` on a nil `Document`
  would do nothing and say nothing.
- **A fault is reported far from its cause.** A variable declared `Integer`
  accepts nil, so `var N : Integer := Obj.Count` would succeed, and the nil
  would surface later as `Operands must be numbers.` somewhere else.

So existing programs would change meaning. A spelling the program has to
write changes none of them.

## Why `.?` and not `?.`

`?` is an identifier character [LEX-007], so `Gate?.Open` already means "the
member `Open` of `Gate?`". A name can't **begin** with `?`, though, so `.?` is
an error in every program today and a free spelling:

```
var G := [1]; WriteLn (G.?Length);    // today: Unexpected character: ?
```

**A reader used to Groovy, C#, Kotlin, Swift or JavaScript will write `?.` out
of habit, and that fails loudly rather than silently.** `Obj?.M ()` answers
`Undefined variable 'Obj?'.` unless the program really has a name `Obj?`,
which is the one case where the habit reaches a different, valid meaning.

---

## The demand, measured

Every single-line guard that tests something for nil and then reaches a member
of that same thing, across every project that uses the language. The release
copy of `shroom-slots` and the vendored files are left out.

| project | lines | guards | replaced cleanly by `.?` |
| --- | --- | --- | --- |
| `prism` | 74,070 | 139 | 58 |
| `shroom-slots` | 41,796 | 50 | 20 |
| this compiler and the machine | 45,542 | 33 | 8 |
| `algol24-library` | 30,747 | 1 | 0 |
| `algol24.com` | 2,374 | 0 | 0 |
| **all** | **194,529** | **223** | **86** |

The 223 sort into three groups:

| | sites | what `.?` does with it |
| --- | --- | --- |
| a guarded call as a statement: `if X <> nil then X.M (...);` | 69 | replaces it exactly |
| a guarded truth read in a condition: `(X <> nil) and X.Flag` | 17 | replaces it exactly |
| the member is compared, or `not` is applied to it | 49 | **would change the meaning**, as above |
| an assignment, an `Exit`, an `else`, a block, a loop, or the member as an argument to some other call | 88 | does not apply |

These figures were found by pattern matching, so they are approximate. A
guard written over two lines is not counted at all.

**What this shows is mostly where the gain lies.** It's in teardown (`Free`,
`Close`) and in passing an event to something that may not be there. It isn't
in conditions, where nearly three guards in four compare the member or negate
it. So the case for `.?` is about how the code reads, not about anything a
program can't already do. The language is designed for how its code reads,
which is why that can be enough, and why this is a proposal for Joel rather
than a decision.

### Before and after, from the projects themselves

Teardown, `prism/engine/planet.a24:5228`:

```
if Grass <> nil then Grass.Free ();                     Grass.?Free ();
if SpawnModels <> nil then SpawnModels.Free ();         SpawnModels.?Free ();
if SpawnImpostors <> nil then SpawnImpostors.Free ();   SpawnImpostors.?Free ();
```

The same in `shroom-slots/sdl.a24:1544`:

```
if this.Board <> nil then this.Board.Close ();          this.Board.?Close ();
if this.Lid <> nil then this.Lid.Close ();              this.Lid.?Close ();
if this.Whole <> nil then this.Whole.Close ();          this.Whole.?Close ();
```

A chain, which today is written and evaluated twice,
`prism/engine/game.a24:4802`:

```
if Here.On.Lot <> nil then Here.On.Lot.RefreshChunks (Here.On.Meshes, Changed);
Here.On.Lot.?RefreshChunks (Here.On.Meshes, Changed);
```

A condition, `prism/gui.a24:2635`, `prism/engine/collision.a24:236` and
`shroom-slots/machine.a24:2291`:

```
if (E.Kind = INPUT_RELEASE) and (Was <> nil) and Was.Contains (E.X, E.Y) then
if (E.Kind = INPUT_RELEASE) and Was.?Contains (E.X, E.Y) then

if (D <> nil) and D.Solid then
if D.?Solid then

if Live <> nil and Live.Lit (0, Now) then
if Live.?Lit (0, Now) then
```

And one it can't express, `prism/engine/game.a24:953`:

```
if Lake <> nil then All.Add (Lake.Program);
```

`All.Add (Lake.?Program)` would still add, adding nil. `.?` skips the rest of
**its own** chain, and the call to `Add` belongs to a different one.

---

## The rule

1. **`.?` tests for nil and for nothing else.** `False`, `0` and an enum member
   of ordinal 0 are falsey [VAL-008] and they are not nil, so `0.?ToString ()`
   is `'0'`. The test is identity with nil and goes through no operator.
2. **It skips the rest of the chain.** A chain is a primary followed by any
   run of `.Name`, `.?Name`, `(arguments)` and `[index]`. Where the receiver of
   a `.?` is nil, everything after it in the chain is skipped, its arguments
   included, and the chain answers nil. So `A.?B.C` says *A may be nil; if A
   isn't, B must not be*. Each `.?` marks one nil the program expects, and a
   nil `B` still raises. Parentheses end a chain: `(A.?B).C` raises where `A`
   is nil.
3. **The receiver is evaluated once.** That is the guard's second evaluation
   gone, and with it the chance of it answering something different.
4. **Its value is nil, not False.** In a condition the two behave alike. `Exit
   Root.?Holds (K)` answers nil where `Exit (Root <> nil) and Root.Holds (K)`
   answers False, and `nil = False` is false. Of the 17 condition sites, two
   are `Exit`s of this kind (`prism/engine/world.a24:56` and `:91`), and
   rewriting those would change what callers see.
5. **An extension is not called on a nil receiver.** An extension may accept
   nil today and handle it [FUN-015], and `S.?Trim ()` doesn't give it the
   chance. That is what `.?` means.
6. **It is refused as an assignment target.** `A.?B := V` would drop a write
   without a word, so the Parser answers `A value cannot be assigned through
   '.?'.` C# allows it and JavaScript refuses it. Refusing now leaves the
   decision open. The same goes for `A.?B[I] := V`.
7. **It is refused after a unit qualifier and after `super`**, neither of
   which is a value that can be nil.

### A warning where `.?` turns an answer around

Item 2 makes `.?` safe for a call and for a truth read, and leaves it exactly
as dangerous as the implicit rule wherever its value meets **`not`, `=` or
`<>`**. Those are the 49 sites above, written the other way round. The
ordered comparisons raise on nil already (`nil < 5` is `Operands must be
numbers.`), so they are loud. These three are silent.

Proposed: one more [ERR-010] warning, in the established form of a cost
rather than a fault:

```
[WARN] gui.a24:2977: 'FocusedField.?Visible' is nil where FocusedField is nil, so 'not' answers true there.
```

A program that means it writes the nil test out, as it does today.

---

## What it costs

- **Nothing for a program that doesn't use it.** Plain `.` is untouched on all
  three processors.
- **One token.** The Scanner reads `.` immediately followed by `?` as
  `TOKEN_DOT_QUERY`, with no space between, and only after a check for `..`.
  `vscode/syntaxes/algol24.tmLanguage.json` gets it beside `..`.
- **One flag and one node in the front end.** `GetExpr` gains `Safe`, and the
  Parser wraps a chain that contains a `.?` in a `ChainExpr`, which marks where
  the skip lands. The Resolver and the TypeChecker see through it. The type of
  a chain is what it would be without the `?`, since nil fits every declared
  type.
- **The tree walker:** a safe `GetExpr` whose receiver is nil answers a private
  marker that every postfix visitor passes through untouched and `ChainExpr`
  turns into nil. No raise is involved, so a `try` written around the chain
  sees nothing.
- **The machine: one opcode, `OP_JUMP_IF_NIL`.** It peeks, and where the top is
  nil it jumps to the end of the chain *leaving that nil as the chain's value*,
  so the stack balances with nothing popped or pushed. The arguments are past
  the jump, so they are never evaluated. It needs an `OpStack` entry (`0 0 1`,
  as `OP_JUMP_IF_FALSE` has), a `vm/REFERENCE.md` entry with its example, and
  `vm/dispatch.c` regenerated. The image format doesn't change; the release
  number in the header refuses an old image already.
- **The C back end:** the receiver goes into a held temporary, and the rest of
  the chain is emitted inside the non-nil arm of a conditional:
  `(q_N = <receiver>, alg_is_nil (q_N) ? alg_nil () : <rest of chain on q_N>)`.
  A second `.?` nests a second conditional. The temporary is held because the
  rest of the chain can reach a safe point, as CLAUDE.md's note on temporaries explains.
- **The specification:** a rule after [EXP-017] in §9, a lexical entry for the
  token, the grammar, the warning in [ERR-010] with its fixture, conformance
  cases for each item of the rule, and refusals for items 6 and 7.
- **The version is 0.9.0**, because the language gains syntax.
- **This compiler can't use `.?` in its own sources until the seed reads it**,
  which is the two-commit rule a new operator already follows. Its own 8
  sites can change in the second commit, or never.

---

## Decided, 2026-12-24

1. **`.?` skips the rest of the chain**, as C#, JavaScript and Swift do, not
   one step as Groovy does. Each `.?` stands for one nil the program expects,
   and a nil anywhere else in the chain still raises.
2. **The warning is added**, so a `.?` whose value meets `not`, `=` or `<>`
   is reported.
3. **No subscript form for now.** Nothing measured asks for `A.?[I]`, and Joel
   leans against it. It can be proposed again if a program needs it.
4. **No review by `prism` or `shroom-slots`.** They will hear of `.?` when it
   is released, like any other change.
