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

## Why a tap rather than homebrew-core

`homebrew-core` gates on **notability**, judged by the maintainers with a rough
heuristic around 75 stars, 30 forks and 30 watchers. A tap has no gate: you own
it, you release when you like, and the install experience is the same but for
one `brew tap`.

## Bottles — the executable, not the source

A **bottle** is a pre-built binary package: a tarball of the installed files,
built once by CI and downloaded by everyone else. With one, `brew install`
unpacks a binary in seconds; without one, every user compiles from source.

Bottles are per macOS version and per architecture, so `arm64_sequoia` and
`arm64_tahoe` are two builds. The formula gains a `bottle do` block of SHAs
that CI writes for you.

⚠️ **THERE IS NO `arm64_sonoma` BOTTLE AND THERE CANNOT BE.** Homebrew tags a
bottle for the macOS that built it, and the `macos-14` runner image is **gone**
rather than failing — its last publish was 2026-09-01 where `macos-15` and
`macos-26` publish weekly. So the bottled set is `arm64_sequoia`,
`arm64_tahoe` and `x86_64_linux`, and that is exactly what `tests.yml`'s matrix
builds.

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
