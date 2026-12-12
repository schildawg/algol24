# Proposal: a word when a foreign library is resolved past one beside the program

**Status:** open. Written 2026-12-11, reviewing
`algol24-library`'s `PROPOSAL-SHIM-RESOLUTION.md` of the same day.

**From:** `algol24-library`, as a user of the language, after finding that its
own suite had stopped testing its own C and said nothing about it. That
document asks for an environment variable, which is **declined** here for a
reason it did not reach; what is proposed is its own open question 2, which is
the better ask and which this agrees with.

**Concerns:** one diagnostic at the bare-name foreign search. No reordering, no
variable, no new syntax, and nothing about which file any program resolves.

---

## Summary

`algol24-library`'s `./test.sh` builds its eight shims and then tests the
**installed** ones. The library measured it by rebuilding `libmathffi.so` with
`alg_libmath_round` returning `999999`: all 78 tests covering `Round` passed,
under both processors, because neither reached the file `build.sh` had just
written.

⚠️ **That is a silently green gate, and the report is right that this is the
worst failure shape there is.** It does not warn, skip or slow down. It reports
success about code it did not execute.

**The behavior is specified.** [FUN-017] gives the order — beside the running
binary, then an installed library if there is one, then the working directory,
and only then wherever the operating system looks, the installed library being
two of the runtime's four places — and it names this exact consequence, *"a
unit taken from the working directory may therefore pair with a shim taken
from an install"*, with a sound reason for the ordering: last place can only
turn a failure into a success, where second place would change which file an
existing program opens. The library has recorded it as a hazard rather than a
defect, which is the right classification and is not disputed here.

**What the rule did not price is the magnitude for the compiler's own
library**, and that part of the report is worth acting on. "A name duplicated
in both places" reads like a corner. For the one repository whose source *is*
what the formula ships, it is every shim on every run — and no line of code
anywhere changed to bring it about. The `algol24` formula gained eight shared
objects, and a gate that had been sound became decorative in silence.

**What is proposed is the silence, not the ordering.** When a bare library name
resolves from somewhere other than the working directory and a file of that
name is sitting in the working directory, say so on stderr. Once per library.
Nothing else changes.

---

## The report reproduces, in a controlled layout

Built here rather than taken on trust, because the library's document says
plainly that it read no compiler source and that the cause may not be where it
guesses. A shim exporting one function, built twice with different answers —
`111` into `lib` beside a copy of the installed `algc`, `222` into a working
directory — and a program reaching it by bare name:

| the binary that ran | answered |
| --- | --- |
| the one beside `lib/libprobeffi.so` | **111** — the install side |
| a **copy** of that same binary, placed in the working directory | **222** — the local one |
| a **symlink** to it in the working directory | **111** — the link is resolved |

So the order is as [FUN-017] states it, and the place that decides is where the
binary *is*. Then with the name the formulae actually ship — a local
`libmathffi.so` exporting `alg_libmath_probe`, a symbol neither bundle carries:

| | |
| --- | --- |
| `algc` from the `PATH` | fails — the installed copy answered |
| `algvm` from the `PATH` | fails — the same |
| a copy of either, placed in the library's own directory | **resolves**, `777` |

Which is the library's finding exactly, plus the thing its document says does
not exist. See *What the reporting project can do today*.

---

## The ask as framed is declined

The document asks that `ALGOL24_LIB`, or some variable, be searched for a bare
library name ahead of the installed library, and argues that this satisfies
[FUN-017]'s stated objection: a variable nobody sets changes which file no
program opens. **That argument is correct and it answers the wrong
objection.**

⚠️ **The objection on record is not about ordering.** It sits in
`bootstrap/algol.c` beside the search itself, and `finished/PROPOSAL-LIBRARY-PATH.md`
carries it in its header:

> NO ENVIRONMENT VARIABLE, which the proposal offered as ALGOL24_PATH and this
> declines. The language cannot read one — there is no GetEnv built-in — so a
> variable the runtime honored here would be unreachable from the module loader
> in compiler/Parser.a24, and one spelling meaning two different things for the
> two kinds of file is the trap, not the convenience.

A variable honoured for shared objects and unreachable for units is precisely
that trap, and the proposal's argument does not touch it. Honouring it for
both would mean a new always-available built-in, which is a language change
several sizes larger than the problem.

⚠️ **And the premise that the boundary has already been crossed is false.**
The document's second supporting reason is *"It is already the half-answer.
`ALGOL24_LIB` reaches `.a24` units."* It does not. The runtime honours four
environment variables — `ALG_COLLECT_EVERY`, `ALG_MEM_REPORT`, `ALG_POISON`
and `ALG_TEXT_CHECK`, all diagnostics — and the module loader honours none.
`ALGOL24_LIB` is the **library's own** variable: `graph.a24` declares
`LIB_VARIABLE := 'ALGOL24_LIB'` and reads it through `graph`'s own C to find a
glyph file, and the library's `test.sh` exports it. That is why
`finished/PROPOSAL-LIBRARY-PATH.md` says *"`ALGOL24_LIB` stays, because `graph`
reads its glyph files itself rather than through a processor"* — it survived
that refusal by not being the language's.

So there is no existing door to widen, and the weaker form the document offers
— a variable read only under `--test` — does not help: the objection is to one
spelling meaning two things, which a mode flag does not change.

---

## What is proposed instead

The library's own open question 2, which it offers as *"that may be the better
ask than the redirect"*. It is, and this proposal is that it be taken.

**The condition.** A bare library name resolved from one of our directories,
and a file of that name exists in the working directory, and that is not where
it came from. Narrow on purpose: it is exactly the pairing [FUN-017] names, so
it fires on the ambiguity the rule already says is worth knowing about and on
nothing else.

**What it says.** Shapes, not paths:

```
'libmathffi.so' was resolved from an installed library; a file of that name is in the working directory.
```

⚠️ **Naming paths would break `vm/conform.sh`.** That script compares an
`--ffi` `algc` it builds in a work directory against the checked-in `algvm`,
so two honest messages naming two binaries' own locations read as a
divergence. The existing diagnostic names shapes for that reason, and the note
recording it is already in `CLAUDE.md`.

**Where it is raised.** `foreign_resolve` in `bootstrap/algol.c`, where the
search already walks `library_folders[]`. The places are already built and
already tested in order, so the condition is one `file_exists` on the working
directory after a successful resolution from elsewhere — once per `dlopen`,
never per call.

⚠️ **That gets all three processors at once**, which is the strongest thing
about this site: the interpreter, the machine and a compiled binary all reach
foreign calls through the same runtime, so the library's open question 3 —
does the compiled back end want the same? — is answered by construction rather
than by three implementations held in agreement.

**Who hears it.** A consumer with the library installed and no copy beside
their program hears nothing, because there is no duplicated name. A project
developing the library hears it on every run until it is fixed. That is the
*"scalpel rather than a migration"* standard the library's other document
quotes, met here rather than argued about.

### What it does not do

- **It does not reorder anything.** [FUN-017] stands exactly as written, and
  every program resolves today's file.
- **It does not fix the gate.** A project that hears the word still has to act
  on it. The report is clear that the ordering is defensible and the sharpness
  is the library's to defend against; this makes the sharp edge visible, which
  is the part the language can do.
- **It adds no variable, no built-in and no syntax.**

### The vocabulary question, which needs deciding before it is written

⚠️ **This must not casually become a seventh `[WARN]`.** `CLAUDE.md` claims
*"There are six `[WARN]`s, all in `ERR-010`"*, and `spec/spec.sh` compares
what two fixtures raise against the rule's quoted list, in order. A
runtime-only warning would never appear in those fixtures — so the gate would
not notice it, and the claim would quietly stop being true. Worse, no
conformance or spec run *can* produce the condition: every one of them is a
build without libffi [INI-008], where no library is opened at all.

Two ways, and the first is preferred:

1. **It is a `[WARN]` and [ERR-010] grows a seventh row**, which says in the
   rule that this one is raised by the runtime at a foreign-name resolution and
   is therefore held by `./installed.sh` rather than by `spec/spec.sh`. The
   vocabulary stays one word, the rule stays the single list of warnings, and
   the sentence about the comparison gets the qualification it already needs.
2. **It is not a `[WARN]`** and takes some other prefix, which leaves
   [ERR-010] and `CLAUDE.md` untouched and puts a second diagnostic vocabulary
   in the language for one line.

---

## What the reporting project can do today

⚠️ **The document says "So there is no library-side fix", and there is one.**
It tried three environment variables and an absolute path, and not the first
place in the order it quotes. The place that decides is where the binary is:

```sh
cp "$(brew --prefix algol24)/libexec/algc" ./.algc-under-test
./.algc-under-test --test math.a24
```

Measured: the suite run that way resolves the **local** `libmathffi.so`, with
`uses` and `--test` both working, on `algc` and `algvm` alike — and the same
test that passes through the copy **fails** through the `PATH` binary, which is
what makes the gate discriminating rather than merely loud. It is the same
binary, byte for byte, so nothing about what is being tested changes; it needs
no compiler build tree, which is the objection the library raised against
pointing the suite at a source-built `algvm`.

Two caveats worth passing on. A **symlink does not work** — it is resolved, so
the search starts from the real location. And `--compile` through such a copy
will not find `algol.c`/`algol.h`, since `RuntimeFolder` looks beside the
binary, then `bin/../share/algol24`, then `bootstrap/` — so either use the copy
for the suite alone, or copy the runtime pair beside it.

This does not retire the proposal. The copy is a thing a project must know to
do, and knowing to do it requires having already discovered the problem; the
diagnostic is what makes the discovery cost one run instead of a deliberate
probe.

---

## Two facts for the record

**The bundled shims are built from `algol24-library` v0.3.1.** The formula
pins that tag as a resource and builds `lib*ffi.so` from it into
`libexec/lib`. So the C that silently wins is not merely older than the
library's working tree — it is a pinned release behind it, and stays there
until the pin moves. Both formulae ship eight.

**The bundling is deliberate and should stay.** `packaging/algol24.rb` ships
the library so that `uses math;` works on a machine that installed a compiler,
and [FUN-017] exists to make a library's units and its shims one install. The
duplication the report is about is the cost of that, paid by exactly one
directory in the world: the library's own. Unbundling would trade one
project's gate for every user's first run, which is the wrong direction.

⚠️ **This is the second time a packaging decision has reached the language
through a side door.** The first was the `DYLD_LIBRARY_PATH` wrapper
[FUN-017] replaced. Neither showed up as a code change in any repository, and
neither had a harness that would have noticed. `./installed.sh` is the one
place that could, which is another argument for putting this diagnostic's gate
there.

---

## Implementation, as far as it can be seen

**`bootstrap/algol.c`.** `foreign_resolve` already walks `library_folders[]`
in order and knows which entry answered. The condition is: it answered from an
index other than the working directory's, and the name exists in the working
directory. Then one line to stderr, flushing stdout first so that a diagnostic
cannot appear ahead of the output it follows [RT-030].

⚠️ **It must NOT go through `alg_stderr_line`, and that is the trap in this
whole proposal.** That function returns early under `in_tests` — deliberately,
so a test body's output does not interleave with the report, which is the same
reason `DoPrint` swallows a print under `TESTING` and what `conformance/0103`
needs. But `--test` is precisely the run this diagnostic exists to speak
during: the gate it is meant to save is a test suite. Routed through the
ordinary path it would be silent in the one mode that matters, and would look
like a feature that does not work.

**Once per library, not once per symbol.** A handle is opened once and cached;
the message belongs with the open.

⚠️ **Both binaries link this file, so both must be rebuilt** — and
`defects.sh` is the gate that catches a stale machine, where neither corpus
can.

### What would hold it

| | |
| --- | --- |
| `./installed.sh` | the condition fires: a shim in an install layout and a file of that name in the working directory |
| `./installed.sh` | and does **not** fire when only one copy exists — the half that keeps it a scalpel |
| `./installed.sh` | the message names shapes and no path |
| `./installed.sh` | it is heard under `--test`, which `alg_stderr_line` would have swallowed |
| `spec/spec.sh` | [ERR-010]'s rows still match what the two fixtures raise, if row seven is taken |

The corpus cannot hold any of it, for [INI-008]'s reason. That is the same
division `finished/PROPOSAL-LIBRARY-PATH.md` already recorded for the search
itself, and both of its checks were seen red before being trusted; these
should be too.

---

## Open questions

1. **Is the working directory the only place worth comparing?** The narrow
   condition is the pairing [FUN-017] names. A general one — the name exists in
   *any* later place — would also catch an install shadowing a copy beside the
   binary, which nobody has reported. Narrow is the cheaper claim and the
   easier one to widen later.
2. **`[WARN]` with a seventh [ERR-010] row, or a different prefix?** See
   above. This is the only part of the proposal that touches the
   specification's own vocabulary.
3. **Does a `.a24` unit want the mirror of it?** A unit resolves the working
   directory *first*, so the symmetric hazard is an installed unit being
   shadowed by a local copy — which is [MOD-002] working as intended and is
   how this repository tests itself. Probably not, and it should be written
   down that it was considered.
4. **Should the message name the release it found?** An installed shim carries
   no version, so the honest answer is no — but the fact that the bundle is a
   pinned release behind is the thing a reader most needs, and nothing can tell
   them.

---

## Appendix: how the evidence was gathered

Everything came from running the installed `algc` and `algvm` **0.5.7** on
macOS/arm64, and from `ls` against the two Cellar directories.

The probes: a one-function shim built twice with different answers, one into
`lib` beside a copy of the installed `algc` and one into a working directory,
reached by a bare name from that directory — then the same through a copy of
the binary placed in the working directory, and through a symlink to it; a
local `libmathffi.so` exporting `alg_libmath_probe`, a symbol neither bundle
carries, reached by `algc` and `algvm` from the `PATH` and then by a renamed
copy of each placed beside it, with a `uses` of a local unit and a `--test`
block in the program; and `ls .../libexec/lib/*.so | wc -l` against both
formulae.

`bootstrap/algol.c` was read for the recorded refusal, the search's folder
list and the `getenv` names the runtime honours; `packaging/algol24.rb` for
the pinned resource; and `algol24-library`'s `graph.a24` and `test.sh` for
where `ALGOL24_LIB` is actually read.
