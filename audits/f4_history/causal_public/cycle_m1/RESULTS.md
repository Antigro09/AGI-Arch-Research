# M1 result: the M benchmark cannot host a +0.05 win in its stationary families

**Public development only. F4 OPEN; F5 gated; holdout sealed. No threshold changed.**
The rejected L cache stays rejected. No candidate, Lean, D1 or D2 work was started.
[Protocol](PROTOCOL.md) (SHA-256 `b77351e9ef32fc24f2d28c8f6b2432c409fcc09a80cf7884ee81424908c949e6`,
written before the runs) · [solver and control harness](m1_bound.cpp)
(`8df32a3ad5e78da083f493055112ac60b4ed75c369eb170db5b4c3888502fb47`) ·
[roster driver](run_roster.py) · receipts in `case_p4/` and `roster_stationary/`,
hashes in `receipts.sha256`.

Inputs are the original M checkpoint and archive under `.local-f4-m/` (hashes in
the protocol). The completed 1×/2×/4× sweep and the two completed M bounds were
read, not rerun; their receipts serve as cross-checks.

## Small case: persistent layout 4

Bound on expected episode cost with the shared four-attempt budget and legal
arrival timing, as the free reveal of the world is made later:

| World revealed at tick | 1 (the M first-tick bound) | 2 | 3 | 4 | 5 | 6 | 7 | never |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Bound | 0.0595 | 0.0795 | 0.1267 | 0.1672 | 0.1821 | 0.2052 | 0.2338 | **0.2469** |

The archived control's expected cost under the same law, from 200,000 fresh
tapes on this schedule, is **0.2808** (standard error 0.0006, upper limit
0.2820). `U − L = 0.0351 ≤ 0.05`: no policy in the class can beat the control by
0.05 in expectation on this schedule. The control's saved replay cost on its one
public tape was 0.05, which says nothing about this.

The policy read off the no-reveal recursion, run on the same 200,000 tapes,
costs 0.2462 (the bound says 0.2469; difference 1.2 standard errors) and beats
the control by 0.0346 (limits 0.0332 to 0.0360). So the bound is attained, and
0.035 is the whole gap between the control and the best possible policy here.

## Family comparison

64 public schedules per family, 20,000 fresh tapes each for the control.

| Family | Bound `L` | Control expectation `B` (s.e.) | Upper limit `U` | `U − L` | Saved replay mean (1×) | Schedules with `B − L > 0.05` |
|---|---:|---:|---:|---:|---:|---:|
| Persistent | 0.2708 | 0.2884 (0.0002) | 0.2888 | **0.0180** | 0.2754 | 2 of 64 (largest 0.0653) |
| Transfer | 0.3050 | 0.3128 (0.0002) | 0.3131 | **0.0082** | 0.3492 | 0 of 64 (largest 0.0247) |

Both families meet the declared exclusion rule. The F4 gate needs a cost
benefit with a lower limit above +0.05 in every primary family against every
matched control; an expected ceiling of 0.018 and 0.008 leaves no route to
that. **The M benchmark is retired as a superiority design.** This is the
headroom exclusion the M checkpoint asked for before any pivot.

Two things the comparison makes plain:

- The saved replay means were poor guides. Transfer's replay mean (0.3492) sat
  0.036 above the control's expectation, persistent's 0.013 below. Subtracting a
  floor from them would have shown room that is not there, or hidden room that is.
- The earlier M bounds (0.039 and 0.056) were loose by a factor of five to
  seven because revealing the world after the first tick removes almost all
  cost. With no reveal the bound sits within 0.02 of the control.

## Cross-checks declared in the protocol

1. Reveal at tick 1 gives 0.0595004625, equal to the archived exact first-tick
   value 4760037/80000000 for this layout.
2. The simulated no-reveal policy matches the bound within sampling error
   (above), on tapes produced by the original generator code.
3. The split of the original generator into schedule and law parts regenerates
   all 192 saved tapes exactly from the original seeds.
4. The control built here reproduces the archived 1× decisions on all 128
   stationary saved tapes: zero mismatches in integer fields and zero difference
   in every floating-point field (52 fields per row, timing excluded).

## Scope and limits

- **Class.** The bound holds for every causal policy on the legal observation
  stream with perfect recall and unlimited compute. That class is larger than
  the arm class (arms must forget a group that is later quarantined), so the
  true ceiling for a legal arm is smaller still. A policy that parses internally
  contradictory packets is outside the class; treating every group as readable
  moves the small-case bound from 0.2469 to 0.2458
  (`build_universal_variant.py`), so the conclusion does not depend on that line.
- **Switch family not solved.** The recursion needs a stationary world. Switch
  is not needed for the decision because the gate requires every family.
- **Truncation.** All 64 transfer and 40 persistent schedules touch four blocks
  and use a passive-count cap of 6 with value zero beyond; this keeps the bound
  valid and can only lower it. On a three-block schedule the cap changes the
  bound by 0.000015.
- **Arithmetic.** IEEE double, not rational; agreement with the archived exact
  value at reveal tick 1 is to all printed digits.
- **Estimand.** Expectations under the declared law, conditional on the frozen
  public schedules, as in the M checkpoint. One schedule's control mean falls
  below its bound in each family, by 0.3 standard errors.
- Two persistent schedules have gaps above 0.05 (layouts 42 and 54). The first
  version of this note read that as room on individual schedules. The falsifier
  showed it is an effect of the control's work cap, not room: with four times
  the allowance the same control's gap falls from 0.0653 to 0.0105 on layout 42
  and from 0.0513 to 0.0061 on layout 54.
- **No loss feedback.** The class assumes the agent is not shown the realised
  loss of its earlier actions within an episode, as in the archived harness. The
  bound does not cover a policy that sees losses.

## Independent checks

**Verifier: replay PASS** ([report](../verifier_m1/REPORT.md); its scripts and
logs are beside it). Reruns in a fresh directory reproduced the small case
(every summary field except timing; `episodes.tsv` byte-identical) and the full
roster (`family_summary.json` byte-identical; 1,722 s, 35.8 GB peak). Its own
arithmetic from the stored episodes agrees to 2.2e-13. A solver it wrote from
the protocol text reproduces all eight reveal-tick bounds to 1.2e-16. The
archived generator regenerates both saved tape files byte for byte, and all
182 archive members match their extracted copies. `receipts.sha256` checks
261 of 261. Not verified by it: that the protocol preceded the runs (the files
are uncommitted; timestamps only), the validity of the bound as mathematics,
the switch family, any holdout, any Lean target. No Lean build was run.

**Falsifier: NO COUNTEREXAMPLE FOUND** (not a verification;
[report](../falsifier_m1/REPORT.md), scripts and outputs in
[`falsifier_m1/`](../falsifier_m1/)). What it tried:

- An independent brute-force enumerator (explicit posteriors, packets
  enumerated flip by flip, all 256 worlds) matches the solver at reveal ticks 2
  and 3 with all eight bits checkable, at ticks 1-8 on the small case to
  1.4e-14, and on ten schedules touching two, three and four blocks to 5.3e-15.
  Multiset and net-count state keys give the same value; allowing checks of
  untouched bits never lowers it.
- Twelve million tapes from the original generator match the declared law
  (hazards, usable views, contradiction, duplicate, conflict, erasure and
  reliability rates), with no malformed or mistimed packets.
- A direct attempt to beat the bound with a policy in the class: the same
  control with four times the work allowance never falls significantly below
  the bound (smallest z = -0.45).

| Family | Bound `L` | Control at 4x minus `L` | Control 1x minus 4x (paired) | Largest schedule gap at 4x |
|---|---:|---:|---:|---:|
| Persistent | 0.2708 | 0.0039 | 0.0136 | 0.0108 |
| Transfer | 0.3050 | 0.0038 | 0.0040 | 0.0124 |

So the bound is nearly attained by an existing arm, and more work allowance
shrinks the gap rather than opening it.

Weakenings it measured (the conclusion is unchanged by each):

- The family standard errors above are conditional on the 64 public schedules.
  Treating the schedules as a sample gives `U - L` of 0.0211 (persistent) and
  0.0094 (transfer) instead of 0.0180 and 0.0082.
- Readable contradictory packets were only shown for the small case in this
  note (0.0011 lower). On three-block schedules the drop is 0.0008-0.0022. On
  four blocks only a passive-count cap of 4 could be run (0.0045-0.0065 lower);
  the smaller cases shrink toward 0.001 as the cap rises, which is an
  extrapolation at four blocks, not a measurement.
- Consecutive seeds near the original seed range draw the (1,1) block state
  with probability 0.35967 against the declared 0.36 (z = -4.7 on 48 million
  draws). The fresh-seed range shows nothing. The effect on the control mean is
  far below the margin.
- Full-horizon solves on four-block schedules (104 of the 128) were not
  independently replicated beyond reveal tick 3. An error making the bound too
  high would have shown against the 4x control; one making it too low would
  only overstate room.

## Deviations from the protocol

- The protocol says transfer is solved only if persistent leaves room. The
  roster driver ran both stationary families regardless. Nothing was selected
  on the outcome; transfer is reported because it was run.
- Before the declared 200,000-tape case, the same case was run once with 2,000
  tapes as a smoke test (bound identical, control 0.2762), and one three-block
  and one four-block schedule were run to time the solver. Those outputs are in
  the session scratch directory, not in the receipts.
- The control was replayed at 1× on the 128 stationary saved tapes only to
  compare with the archived decisions. This is a build-equivalence check, not a
  rerun of the sweep, and no result is taken from it.

## Reproduce

From the repository root, with the archive extracted to
`.local-f4-m/extracted/` (`unzip .local-f4-m/F4_SEARCH_M_public_diagnostics.zip -d .local-f4-m/extracted`).
Every program refuses an existing output path. The roster peaks near 36 GB and
takes about 25 minutes on 16 threads.

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -I .local-f4-m/extracted/f4_search_diagnostic -o /tmp/m1_bound audits/f4_history/causal_public/cycle_m1/m1_bound.cpp
```

```sh
/tmp/m1_bound 0 4 8 200000 16 1 1 audits/f4_history/causal_public/cycle_m1/case_new
```

```sh
python3 -B -I audits/f4_history/causal_public/cycle_m1/run_roster.py /tmp/m1_bound .local-f4-m/extracted/f4_search_diagnostic audits/f4_history/causal_public/cycle_m1/roster_new 16
```
