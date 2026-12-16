# Report: five defects in 0.8.5, four of them between carriers

> **FIXED in v0.8.6, 2026-12-16.** All five were confirmed on 0.8.5: 1, 4 and 5
> reproduced, 2 measured, 3 by reading. The patch was not applied verbatim. For
> defect 5 it guarded the rendering of a raised value, where the release does
> not render one until it is reported. Defect 1 is reached past 256 **constants**
> in one body; globals have long forms of their own.
>
> `prism` found a sixth fault while checking 0.8.6, a collection reading a
> departed carrier's freed storage, fixed in v0.8.7. Nothing here remains open.
> The body below is as it was written; this header is the only thing added.

From `prism`, 2026-12-15, found while vendoring v0.8.5. All five are in the
released `algvm` or runtime, and all were measured on it (Apple M2 Pro).
`REPORT-CARRIERS.patch`, beside this file, fixes all five in source. It applies
to `main` at `bb927b2`.

| | Defect | What a program sees |
| --- | --- | --- |
| 1 | `Wide`, `PENDING_VALUE` and six more are shared by all carriers | crashes; one carrier catches another's raise |
| 2 | One lock for every String literal | four carriers slower than two |
| 3 | `variadic_element` writes a static buffer | a race; no wrong answer seen |
| 4 | Without `-DALG_CARRIERS`, a `carrier var` is not a root | live values freed |
| 5 | A raised value whose `ToString` raises is lost | the wrong handler runs; needs no carriers |

Defect 1 comes first: it stops any sizeable program from using `Offload` on the
machine. The programs below that say `uses threads` need `algol24-library`
0.5.0 beside them.

## 1. Eight of the machine's variables are not `carrier var`

`vm/Vm.a24` still declares these with plain `var`: `Wide`, `PENDING_VALUE`,
`PENDING_SET`, `SITE_FILE`, `SITE_LINE`, `SITE_SET`, `Tick`, `OUT_OF_ROOM`.

**`Wide`.** `OP_LONG` sets it and the next index read clears it. If another
carrier reads an index in between, it takes two bytes where its instruction has
one, and carries on from the middle of an instruction. Any chunk with more than
256 constants or globals is exposed. This writes such a program:

```sh
{ echo 'uses threads;'
  for i in $(seq 0 299); do echo "var G$i := $i;"; done
  echo 'procedure Work (); begin for var R := 0; R < 3000; R := R + 1 do begin var T := 0;'
  for i in $(seq 0 299); do echo "T := T + G$i;"; done
  cat <<'END'
if T <> 44850 then raise 'wrong total ' + Str (T); end end
var Jobs := [];
for var N := 0; N < 8; N := N + 1 do Jobs.Add (Offload (Work));
for var J in Jobs do begin J.WaitFor (60000); if J.Failure () <> nil then WriteLn (J.Failure ()); end
WriteLn ('done');
END
} > wide.a24
```

Expected `done`. On 0.8.5, three runs of three ended with
`Uncaught: Index -198 out of range 0..255.`

**`PENDING_VALUE` and `PENDING_SET`.** A raise that leaves a nested run, such as
a `ToString` called by `Str`, travels in these.

```algol24
uses threads;

class Trouble;
var Who : Integer;
begin
    constructor Init (AWho : Integer); begin Who := AWho; end
end

class Thrower;
var Who : Integer;
begin
    constructor Init (AWho : Integer); begin Who := AWho; end
    function ToString () : String; begin raise Trouble (Who); end
end

class Task;
var Who : Integer; Theirs : Integer; Lost : Integer;
begin
    constructor Init (AWho : Integer); begin Who := AWho; Theirs := 0; Lost := 0; end

    procedure Run ();
    begin
        for var I := 0; I < 20000; I := I + 1 do
            try
                Str (Thrower (Who));
            except
                on E : Trouble do if E.Who <> Who then Theirs := Theirs + 1;
                on E : String do Lost := Lost + 1;
            end
    end
end

var Tasks := [];
var Jobs := [];
for var N := 0; N < 8; N := N + 1 do begin var T := Task (N); Tasks.Add (T); Jobs.Add (Offload (T.Run)); end
for var J in Jobs do J.WaitFor (60000);
for var T in Tasks do WriteLn (Str (T.Who) + ': caught another''s ' + Str (T.Theirs) + ', lost ' + Str (T.Lost));
```

Expected all zeros. One run on 0.8.5:

```
0: caught another's 61, lost 95
1: caught another's 146, lost 199
2: caught another's 563, lost 653
...
```

"Lost" means the value arrived as a bare String. Every carrier was wrong in
each of three runs.

The other five were found by reading. They misreport where a raise happened,
count collections across carriers, or let one carrier's stack overflow make
another's raise uncatchable. None was reproduced separately.

**Fix.** `carrier var` on all eight, with their first values set in `RunHandoff`
beside `OwnStacks ()`, because an initializer runs on one carrier only
[VAR-019]. `vm/dispatch.c` then needs regenerating, and `dispatch.sh --check`
says so.

## 2. Every String literal takes one process-wide lock

`text_interned` in `bootstrap/algol.c` locks `literal_lock` for the whole
lookup, on every literal evaluated. Its comment gives the reason as a literal's
first encounter, but later ones take the lock too, and the machine's own
handlers evaluate literals constantly.

Sixteen jobs of mixed work (arithmetic, calls, Maps, Strings, raises), in
seconds:

| carriers at once | 1 | 2 | 4 | 8 |
| --- | --- | --- | --- | --- |
| 0.8.5 | 8.05 | 4.30 | 5.00 | 6.76 |
| with the patch | 7.96 | 4.07 | 2.09 | 1.27 |

The program is prism's `vmc/carriers/mix.a24`, run as `mix.a24 CARRIERS 16 12000`.

**Fix.** A 2,048-entry table for each carrier, asked before the lock. An
interned payload is permanent, so an entry never goes stale.

## 3. `variadic_element` writes a static buffer

It declares `static char base[64]`, which every carrier writes when it
constructs an object or selects an overload. ThreadSanitizer gave 799 reports in
one run of the program above. A wrong selection is possible but was not seen.

**Fix.** Drop `static`. The answer points into the signature, not the buffer.

The patch also makes `text_live_bytes` per carrier. It is only a printed
statistic, so that race is harmless, but it filled the sanitizer's output with
hundreds of reports.

## 4. Without `-DALG_CARRIERS`, a `carrier var` is not a root

`alg_carrier_roots` does nothing in that build. Its comment says the variables
are then "ordinary globals already in `alg_roots`". They are not: the emitter
leaves them out of the unit's table, so the collector frees what they hold.

```algol24
carrier var Held := [1, 2, 3];
procedure Churn (); begin for var I := 0; I < 3000000; I := I + 1 do begin var X := [I, I, I]; end end
Churn ();
WriteLn (Held);
```

Compiled with `algc --compile`, this prints `[1, 2, 3]` with the flag and
`[, 1.0E-323, ]` without it. A machine built without the flag loses its own
value stack the same way. The released binaries set the flag and are not
affected.

**Fix.** Call `alg_roots (table, count)` in the `#else` branch.

## 5. A raised value whose `ToString` raises is lost

This one needs no carriers. A raise declined at a nested run's floor sets
`PENDING_VALUE` and then runs `raise Str (Value)`. `Str` runs the value's own
`ToString`, and a raise out of that overwrites `PENDING_VALUE`.

```algol24
class Trouble; begin function ToString () : String; begin raise 'no text'; end end
class Holder; begin function ToString () : String; begin raise Trouble (); end end
try Str (Holder ());
except
    on E : Trouble do WriteLn ('caught the Trouble');
    on E : String do WriteLn ('caught a String: ' + E);
end
```

`algc` prints `caught the Trouble`. `algvm` prints `caught a String: no text`.
Where a `ToString` raises `this`, `algvm` ends with
`The call stack overflowed.`, and `algc` and compiled code both catch it.

**Fix.** Render first, under a guard against rendering inside rendering, and set
`PENDING_VALUE` afterwards. If rendering fails, the text becomes
`a value whose ToString raised`. Both that wording and the case where the
machine runs out of room while rendering are yours to judge: I did not test the
second.

## How the patch was checked

On a machine built from the patched source:

- Defects 1, 4 and 5's programs give the expected answers, defect 1's in three
  runs of three.
- `vm/conform.sh`'s corpora: 328 identical to expected, 5 identical to the FFI
  interpreter, 0 diverged.
- ThreadSanitizer: 0 races in defect 1's two programs and in the mixed-work one.
- The library's `threads.a24` suite: 58 of 58.
- All six configurations of `bootstrap/algol.c` compile. The four without
  carriers give three unused-name warnings under `-Wall -Wextra`, and 0.8.5 as
  released gives the same three.

Not run: the rest of this repository's gates, self-compilation, Linux, Windows.
`carriers.sh` was inconclusive in my scratch copy: the same three checks failed
with and without the patch, because that copy's `algc` and `algvm` did not offer
`Handoff` or the foreign symbols.

prism runs a hand-edited machine that already carries fixes 1 to 4, so it is not
waiting on a release. It would drop those edits once one has them.

The library has a related fault of its own, in `CriticalSection`; see
`REPORT-CARRIERS.md` there. It needs nothing from the core.
