# Packaging

`algol24.rb` is the Homebrew formula, kept here so it is versioned with the
thing it packages. The **tap** that serves it is a separate repository —
`github.com/schildawg/homebrew-algol24` — because that is the layout Homebrew
requires: a repo named `homebrew-<tap>`, with formulae in `Formula/`.

```sh
brew tap schildawg/algol24
brew trust schildawg/algol24
brew install algol24
```

⚠️ **`brew trust` is not optional and the install fails without it.** Homebrew
refuses to load a formula from an untrusted third-party tap —
`Refusing to load formula schildawg/algol24/algol24 from untrusted tap` — so a
reader who copies two lines instead of three gets an error rather than a
compiler. The gate is on the tap, not the formula, so it is answered once.

To take a new release:

```sh
brew update
brew upgrade algol24
```

⚠️ **`brew upgrade` ALONE MAY REPORT THE OLD VERSION AS CURRENT.** Homebrew
updates its taps automatically before an upgrade, but skips that if it updated
recently, so a tap fetched shortly before a release is published still lists the
previous one. `algol24-library` met it on 0.8.5 — *0.8.4 already installed* —
the first time it upgraded after being told the release was out. `brew update`
first is what makes the upgrade see it.

## Why a tap rather than homebrew-core

`homebrew-core` gates on **notability**, judged by the maintainers with a rough
heuristic around 75 stars, 30 forks and 30 watchers. A tap has no gate: you own
it, you release when you like, and the install experience is the same but for
one `brew tap`.

## Bottles — the executable, not the source

A **bottle** is a pre-built binary package: a tarball of the installed files,
built once by CI and downloaded by everyone else. With one, `brew install`
unpacks a binary in seconds; without one, every user compiles from source.

Bottles are per macOS version and per architecture, so `arm64_tahoe` and
`arm64_sequoia` would be two builds, and each needs a runner of its own OS. The formula gains a `bottle do` block of SHAs
that CI writes for you.

⚠️ **THERE IS NO `arm64_sonoma` BOTTLE AND THERE CANNOT BE.** Homebrew tags a
bottle for the macOS that built it, and the `macos-14` runner image is **gone**
rather than failing — its last publish was 2026-09-01 where `macos-15` and
`macos-26` publish weekly. So the bottled set is `arm64_tahoe` and
`x86_64_linux`, and that is exactly what `tests.yml`'s matrix builds — as of
0.8.5, when `arm64_sequoia` went the same way.

⚠️ **AND `arm64_sequoia` WENT AT 0.8.5, which this paragraph predicted a release
earlier.** `macos-15` is in its own deprecation — from August 2, fully
unsupported by 2027-11-29 on the runner-images issue, with **brownouts** along
the way — and those became the release's blocker: starved twice on 0.8.4 and
again on 0.8.5, `"steps": []` every time, while `macos-26` and `ubuntu-24.04`
got runners in zero minutes in the same runs. So it left the matrix, and Sequoia
installs from source exactly as Sonoma does. 0.8.4's `arm64_sequoia` bottle
stays published.

**Nobody developing here lost anything by it**, which was checked: this project
and `algol24-library` are both developed on Sonoma, whose `arm64_sonoma` bottle
already went when `macos-14` was retired — 0.1.6 shipped one beside
`arm64_sequoia`. The cost is an outside Sequoia user's two-second build.

⚠️ **IT WAS NOT A FREE-TIER THROTTLE, which is the natural guess and was made
here.** An account-level limit cannot spare two labels of three in the same run
on the same plan; only one macOS job was outstanding on the reruns; and clones
and downloads are an unrelated system with no evidence of throttling. The
unavailability is deliberate and aimed at the **image**, which is why the answer
was to change the matrix rather than to retry or to pay.

**The rule this leaves**: when a runner image starts starving with no steps
while its siblings get runners at once, check whether it is being retired
before rerunning it — and if it is, drop it, because retrying a deliberate
brownout only spends the release's afternoon.

**A Sonoma user therefore compiles from source, and that works.** Verified on
macOS 14.3.1 arm64 at v0.2.4: `brew install algol24` built in **8 seconds** and
answered `algc 0.2.4`. Homebrew calls it a *Tier 3 configuration* and says so
loudly, which reads like a warning and is only a statement that nobody bottles
for it. The language needs a C compiler and nothing else, which is why building
from source is cheap enough not to matter.

⚠️ **Algol-24 bottles unusually well.** A `--ffi` build links against
`/usr/lib/libffi.dylib` — the *system* libffi — and nothing else:

```
/usr/lib/libffi.dylib
/usr/lib/libSystem.B.dylib
```

So the bottle has no dependencies beyond the operating system, and the formula
needs no `depends_on` on macOS. A Linux formula would need `depends_on "libffi"`.

⚠️ **And it barely needs one.** A source build takes about 2.4 seconds, so a
bottle saves a user almost nothing. It is worth having because you asked for the
executable rather than the source, not because compiling is slow.

## What goes on the tap, and what does not

**The tap carries milestones.** A tap release means a capability somebody would
upgrade *for* — v0.7.0 was *an execution of its own*, and carriers will be
another. Everything between two milestones is a **staged build**, and never a
release.

⚠️ **THIS IS A CORRECTION RATHER THAN A POLICY, AND v0.8.1 TO v0.8.4 ARE WHY.**
Four releases went on the tap in two days: a lost `leave`, a refusal, three
shared statics, a roster slot. Each was a handshake between this project and
`algol24-library` wearing a release number. No user would have wanted any of
them, and no user took one — the library did, **because the tap was the only
way to get a build**. The mechanism was the packaging, not the judgment, so the
fix is in the packaging.

It also made the notes worse: four entries each describing one defect, where
the honest artifact is one entry describing a capability.

### Who decides what, and why the library is held at arm's length

`algol24-library` **is part of the language** — a library written in Algol-24
is the whole of what *alpha* means here — and it is nonetheless addressed as a
**user** of the language on purpose. That framing is what keeps it from
reaching into the core for changes, and `PLAN-THREADS.md` already states the
rule it serves: *a language change is the core's; something the core itself
uses is the core's; anything else that can be done in the library should be.*

⚠️ **EVIDENCE IS THEIRS; AUTHORITY IS NOT — AND CONFLATING THE TWO IS THE EASY
MISTAKE.** This project's policy is that the language changes on measured
demand from a project using it, so a consumer's measurement is what a change
rests on and a consumer's suite going green is what says a capability works.
None of that makes the consumer the one who decides. Proposing the milestone
test *in terms of* their surface is right; saying the milestone is theirs to
call is not, and it was said once in a message before being corrected here.

So, explicitly:

| theirs | the core's |
| --- | --- |
| how they consume a staged build | what the language is, and every rule in it |
| what their own surface is called and how it reads | the runtime contract, `algol.h`, and the version sites |
| what they measure, and what they report | whether a report is a defect, and what the fix is |
| the order they build their own work in | whether a release happens, and what goes in it |

A report is a sample of its class and not a verdict on the cause: three times in
recent memory a report named the wrong processor, the wrong feature or the wrong
mechanism while its data was sound. Reading one as a diagnosis rather than as
evidence is the same boundary failure pointed inward.

### A staged build

Built binaries handed to a consumer directly, one directory per ref, never
overwritten:

```
<staging>/<ref>/algc   algvm   algol.c   algol.h   MANIFEST
```

No formula, no bottle, no checksum, no pull request, no `pr-pull` — nothing to
un-publish and nothing `brew upgrade` can move. A consumer runs one in place and
takes **all four from the one directory**. `--compile` works from there
unchanged, because `RuntimeFolder` looks beside the binary first.

⚠️ **`algc` MUST BE BUILT `--ffi`, which the first staged build was not.**
`./bootstrap/build.sh` with no argument produces a compiler with no foreign
calls — the default configuration [INI-008] — and `algol24-library` has eleven
of fourteen units that call C, so such a compiler cannot run its suite at all.
The formula ships `./bootstrap/build.sh --ffi` for exactly this reason and says
so; the staged artifact has to match it. `algvm` always has them, so only
`algc` is at risk.

⚠️ **AND THE CHECK HAS TO MAKE A FOREIGN CALL, because nothing else notices.**
Staging was verified with `--version`, a program interpreted, and `--compile`
plus `cc` — **none of which touches an `external`**, so all three passed a
compiler that could not make one, and the consumer found it at the first test
of its first unit. The check is now a bare `external 'atan'` answering
3.141592653589793 for `atan (1.0) * 4`, which is the narrowest program that can
tell the two builds apart.

⚠️ **A STAGED `algc` THEREFORE FAILS THREE CONFORMANCE CASES, by design.**
0174, 0210 and 0225 record a build WITHOUT libffi, so an `--ffi` compiler
answers them differently — which CLAUDE.md already says about `--ffi` builds
generally. Do not run `./conform.sh` against a staged binary and read those
three as a regression.

⚠️ **AND STAGE THE REAL BINARY, NOT THE INSTALLED WRAPPER.** `bin/algc` in a
keg is a shell wrapper that exec's `libexec/algc` so that `argv[0]` stays in
`libexec`, which is what lets the compiler find `libexec/lib` beside it
[MOD-002]. Copying that wrapper somewhere else under another name breaks both,
and the failure does not say so.

⚠️ **AND IT IS A DIRECTORY RATHER THAN A `--HEAD` INSTALL OR A REF TO BUILD,
WHICH THE CONSUMER DECIDED AND NOT THIS PROJECT.** `brew install --HEAD` moves
the installed keg, so the tap version and the build under test cannot sit side
by side — and comparing them is half of what a consumer does. Building from a
ref is worse than inconvenient: `algol24-library`'s own instructions make it a
*user* of this language, with `algc` a tool on `PATH`, and say that needing to
build the language means the arrangement has gone wrong. Staging is what keeps
that true.

⚠️ **NEVER OVERWRITE ONE, AND DO NOT DELETE THEM TO SAVE SPACE.** A keg is gone
the moment it is upgraded: the 0.8.2 keg went with no bottle cached, and two
separate findings are recorded as *one sitting, cannot be re-reddened here*
because of it. A directory that stays is the difference between a measurement
and a memory, at about 10 MB a ref.

### The version sites in flight

The three places still have to move, because `ALG_RUNTIME_VERSION`'s assertion
is what turns a mismatched runtime pair into one line instead of twenty
`call to undeclared function` errors. A staged build gets a number **no release
can hold**: the milestone's number followed by the dev count, as
`<release> * 1000 + N`, so `0.8.5-dev.1` is **805001** where every release to
date is three digits. `VERSION` reads `0.8.5-dev.1` to match.

⚠️ **AND THE MILESTONE IS NOT THE VERSION, which is how the first staged build
came to be numbered `0.9.0-dev.1` by mistake.** A tap release being reserved for
a capability says nothing about which NUMBER that release carries: every minor
bump this project has made moved for a **language change** and said so in its own
words — `finally`, a keyword (0.6.0); what `for … in` means (0.7.0); `carrier var`
and `Handoff` (0.8.0); a comparison that was false becoming true (0.3.0). Even
language *surface* below that is a patch: v0.5.7 added an [ERR-010] warning and
was one, as v0.8.4 was for the same reason.

Carriers moved the minor at **0.8.0**, when the keyword and the built-in landed.
Finishing them adds C primitives reached by `external` and a library's own
`Offload` — no keyword, no built-in, no rule — so the milestone is **0.8.5**.
The two axes were merged in a proposal, nobody questioned it, and it stood until
Joel asked what had decided it. **Pick the number from what the language gained;
pick the release from what a user would upgrade for.**

⚠️ **THE ASSERTION IS THE SECOND GUARD AND NOT THE FIRST.** What makes a mixed
pair impossible to *construct* is taking all four files from one directory; the
assertion catches the remaining case, which is being wrong about **which**
directory. That is the case a consumer actually hits — a stale
`libthreadsffi.so` beside a compiled binary cost `algol24-library` six failing
tests and a false `No foreign symbol`, and a stale bundled snapshot did it
twice before. Pairing two things from two places is the characteristic error,
so the guard has to be structural first.

`spec/spec.sh` holds the three to each other; it learns to read the `-dev.N`
suffix against the number when the first staged build is cut, and not before.

⚠️ **AND THE ENCODING IS THE CORE'S, taken from a consumer's requirement rather
than handed to them.** What the library asked for was a property — that a number
tell you which build and never silently match a different one — which is the
right thing for a consumer to ask. Choosing `<release> * 1000 + N` to satisfy
it is this project's, because `ALG_RUNTIME_VERSION` is part of the runtime
contract. Asking *them* to pick between that and a colliding bump, as one
message did, was the boundary slipping.

## Releasing

1. Tag and push: `git tag -a vX.Y.Z && git push origin vX.Y.Z`
2. Take the tarball's checksum:
   `curl -sL https://github.com/schildawg/algol24/archive/refs/tags/vX.Y.Z.tar.gz | shasum -a 256`
3. Copy `algol24.rb` into the tap's `Formula/`, with the new `url` and `sha256`.
4. Bump the release **before** tagging, in all three of its places:
   `VERSION` in `compiler/Release.a24`, `ALG_RUNTIME_VERSION` in
   `bootstrap/algol.h`, and the `_Static_assert` in `bootstrap/algol.c`.
   `spec/spec.sh` holds the three to each other and to `RELEASES.md`, so
   getting one wrong goes red rather than shipping.
5. Open a pull request against the tap. `tests.yml` builds and tests it, and
   keeps the bottles as artifacts.
6. **Do not press merge.** Run the `brew pr-pull` workflow instead, giving it
   the pull request number. It pulls those bottles, writes the `bottle do`
   block into the formula, and pushes to `main` — which lands the pull request
   as a side effect. Merging by hand takes the formula *without* its bottles,
   and the block then needs a second pull request to add.

⚠️ **The branch must contain no merge commit.** `pr-pull` replays a pull
request by **cherry-picking** each of its commits onto `main`, and a cherry-pick
cannot replay a merge: it stops at `is a merge but no -m option was given` after
having already committed the ones before it. So bring a branch up to date by
rebasing it, never by merging `main` into it. One commit per formula change is
the convention and avoids the question entirely.

⚠️ **`VERSION` and the tag USED to drift with nothing to catch it**, which is
what the check in `spec/spec.sh` now exists for: the three places that carry
the release must agree, and the newest entry in `RELEASES.md` must name the
same one. It was seen red in all three directions before being trusted. The
tag itself is still outside it — a tag is pushed by hand and `spec.sh` runs
before there is one.

## The two workflows

Both go in the **tap** repository, not here. They are the standard Homebrew
ones; `brew test-bot` does the work.

`.github/workflows/tests.yml` — build and test every formula a pull request
touches, on each platform you intend to bottle for.

`.github/workflows/publish.yml` — dispatched by hand with a pull request
number, pulls that request's bottles, writes the `bottle do` block into the
formula and pushes it to `main`.

Copies of both are in this directory as `tests.yml` and `publish.yml`.

⚠️ **Both are generated by `brew tap-new` and then narrowed**, and regenerating
them is the way to update them. Homebrew withdraws actions: the first pair
written here referenced `cache-homebrew-bundler-gems` and
`publish-commit-bottles`, and both were gone by the first release — the second
of which would only have failed at publish time, after a green pull request.

## Moving the library pin without moving the version

The bundle is a pairing of two releases, and the library's number is its own.
When only the LIBRARY moves — a fix of theirs that the core's own sources did
not need — there is nothing to bump in `compiler/Release.a24`, and bumping it
anyway would claim a change this repository did not make.

`revision` is Homebrew's answer and the one used here. A bottle is keyed on
version **and** revision, so raising it is what makes an installed keg upgrade
when the pinned library is the only thing that changed. The release then reads
`algol24 0.7.2_1`, which still names the pairing exactly — the core's version on
one side and the revision standing in for the library's move on the other.

⚠️ **RESET IT TO NOTHING WHEN THE VERSION NEXT MOVES.** A stale `revision 1`
beside a new version is not wrong in Homebrew's eyes — it simply orders after
the un-revisioned build — but it says a second pairing exists where none does.
Delete the line in the same commit that bumps the url.

⚠️ **AND `spec/spec.sh` HOLDS THE LIBRARY PIN IN ITS THREE PLACES**: both
formulae and `.github/workflows/windows.yml`'s `ref:`. The Windows package
fetches the library separately, and in v0.7.1 it shipped with a different
version from the two formulae because nothing held them together. A pin move is
a three-file change or the gate goes red.
