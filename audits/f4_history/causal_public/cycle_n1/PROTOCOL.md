# N1: does a standard planner that fits the matched allowance close the shortlisted gaps?

Declared before execution, 2026-12-07. Public development only. **F4 OPEN; F5
gated; holdout sealed.** No candidate, no superiority run, no threshold change.

## Why

N0 compared the exact optimum with four simple acquisition rules that carry no
work cap. The falsifier then found environments near the N0 grid where all four
rules are more than 0.05 above the optimum, and ranked as its first open risk
that nothing measured whether a deeper standard planner fits the matched work
and memory allowance. The handoff asks for the strongest matched planner's cost
minus a valid bound. N1 measures that for the shortlisted environments.

## Environments (fixed now)

The four counterexamples in
`falsifier_m1/n0_counterexamples.json`
(SHA-256 `fedda06d8d8a6799dbd7391d36f95f63931eb5466526bc9856cde225d4d434a0`).
Bits `a,b | c,d` are two independent two-bit blocks, uniform prior; erasure
.15, charged; four attempts shared across the episode, at most two per tick;
check then act; loss 10 per wrong action; score `(loss + charges)/(10 T)`.

| Case | Targets, in order | T | Price | Reliability | Passive stream | Optimum `V*` (falsifier, two independent programs) | Best simple rule |
|---|---|---:|---:|---:|---|---:|---:|
| A | `a&d`, `b^c^d` alternating | 8 | 1 | .95 | none | 0.197276052148 | 0.252746650391 |
| B | same | 8 | 2 | .95 | none | 0.241004958398 | 0.295242249805 |
| C | `a^c`, `b^d`, `a^b^c`, `a^b^c^d` | 4 | 2 | .95 | L/M stream | 0.425101019719 | 0.496065684209 |
| D | same | 4 | 2 | .95 | none | 0.431576242891 | 0.500000000000 |

## The control: a depth-limited exact planner

A textbook finite-horizon planner, nothing new. Once per tick, from its current
block posteriors, it solves the model **without future passive evidence** for
up to `D` further paid attempts by memoised expectimax over net outcome counts,
using per-block posterior tables. The first two attempts of a plan fall in the
current tick and the next two in the following tick (buying later is weakly
dominated when no evidence arrives by itself). It buys the first check of the
plan if that is strictly better than stopping, reads its table for the second
slot, then takes the Bayes action. It replans from scratch every tick. `D` is
the largest depth, at most the attempts it holds (at most two on the last
tick), whose work fits the planning limit; the work of a solve does not depend
on the belief, so the depth table is a constant of the control.

## Allowance and prices (fixed now, taken from the archived control)

Per-tick work meter, reset each tick, as in the archived `Agent`
(`planner_scaled.hpp`): planning limit `295,000 x multiplier` work units, 5,000
reserved for the action, multiplier 1, 2 or 4 as in the M sweep. Memory
allowance 32,768 bytes (`run_1x/resource.txt`).

Every operation is charged at the archive's price for the same kind of work:

| Operation | Charge | Archive source |
|---|---:|---|
| Build one block posterior from its parent by one outcome | 160 | `branch` |
| Three local moments of one block posterior | 300 | `moment`, 100 per changed block |
| Read or write one table entry | 30 | `projection` probe |
| One target at one joint state | 24 + 32 per moment + 30 per block factor read + 12 + 32 | `margin`, `moment`, `risk`, accumulate as in `one` |
| Wrapper per joint state, plus two writes | 20 + 60 | `risks` |
| Per plan node (probe, store, compare) | 92 | probe prices, 32 arithmetic |
| Per candidate check at a node | 80 + 62 + 3 x 62 | `choose` loop; one read and one arithmetic step for the outcome law and for each of three children |

A parity uses one moment and a conjunction three. Candidate checks are the four
bits of the two blocks. Memory is reported as table entries used times entry
size (the program stores them in dense arrays for convenience).

This list is deliberately not tuned. It is written before any work count on
any environment has been seen, and it is not changed afterwards.

## Evaluation

- No passive stream (A, B, D): the control's expected cost is computed exactly
  by enumerating every outcome sequence, at multipliers 1, 2, 4 and unlimited.
- Passive stream (C): Monte Carlo with 4,000,000 episodes per multiplier under
  the stream's law as N0 states it (a group with probability .75 per tick on a
  uniform bit of eight; 12% unusable; children agree with probability .745 and
  then carry likelihood ratio 219:79; delay 0, 1, 2 ticks with probability
  .70, .15, .15), base seed `20261207001`, using the posterior expected loss at
  each decision instead of the sampled loss.

## Checks that must pass, or no decision is taken

1. Unlimited allowance reproduces `V*` to 1e-9 in A, B and D.
2. Before the declared run, the same program reproduces the N0 optimum to 1e-9
   on three N0 grid environments that are not shortlisted:
   `L_persistent_4|price2|rel85|nopassive|uniform` (0.355838703125),
   `L_persistent_4|price2|rel85|nopassive|corr` (0.254779277373),
   `mixed_4|price1|rel95|nopassive|corr` (0.118205008134). Only these three
   are used to debug.
3. The Monte Carlo of the unlimited control reproduces N0's exact
   certainty-equivalent value within three standard errors on
   `L_persistent_4|price2|rel85|passive|corr` (0.246927457605) and
   `mixed_4|price2|rel85|passive|uniform` (0.339763229535), and on C the
   falsifier's value 0.425104732212; the never-buy policy reproduces
   0.324917981916, 0.372507727171 and 0.499863993033.

## Decision (fixed now)

`H(case, multiplier) = control cost - V*`; for C the one-sided 97.5% limits.

- If `H <= 0.05` at multiplier 1 in a case, that environment is not room at the
  archived allowance: a standard planner that fits it is within 0.05 of the
  best any policy can do. If this holds in all four, the shortlist is closed
  and no candidate is written.
- If `H > 0.05` at multiplier 1 in some case, that case stays shortlisted at
  multiplier 1 and `H` at 2 and 4 is reported beside it. It is still not CG1:
  that needs persistent, transfer and unannounced-switch families, dependent,
  conflicting, missing and stale observations, other standard capped planners,
  and a lower limit above 0.05 in every family. No candidate is written in
  this cycle either way.
- This control is one standard planner. A better one can only lower `H`.

Nothing here changes a threshold, opens a holdout or advances F5.

## Amendment 1 (2026-12-07, before any declared environment was run)

The text above is unchanged and had SHA-256
`43577fb0e8f2a04c0058440495808c113b6c57a83b9751c6962420a70f87f6d0`.
Cases A to D had not been run when this was written; only the five N0 grid
environments named in checks 2 and 3 had.

Calibration showed check 3 was mis-specified. The control as declared buys at
the first opportunity whenever buying beats stopping. N0's certainty-equivalent
reference instead waits when buying now and buying next tick are exactly tied
in the model without passive evidence. With a passive stream waiting is
slightly better, so the declared control's simulated cost is 0.0004 to 0.0005
above N0's reference on the two calibration environments (8 and 12 standard
errors). The never-buy policy and all three exact no-passive checks matched.

Change, fixed now:

- The control is **not** changed. It stays the early-buying planner declared
  above, with the same prices and depth rule.
- A sixth run, "unlimited, wait on ties", is added for environments with a
  passive stream. It is a reference only, never the metered control: it makes
  the same plan and then declines to buy when the plan's value is not strictly
  below the value of not buying this tick, computed by a second unmetered
  solve. Check 3 is applied to this reference instead of to the control. On
  the two calibration environments it gives z = +1.33 and z = -0.79 against
  N0's exact values (2,000,000 episodes each), so the simulated stream and the
  planner agree with N0.
- For case C the declared control's own unlimited cost is still reported, with
  its z against the falsifier's certainty-equivalent value shown but not gated.

The decision rule, the prices, the environments and the seeds are unchanged.

## Amendment 2 (2026-12-07, after the declared run, before any run on the wider shortlist)

The protocol through Amendment 1 had SHA-256
`2fe04df48df8c0193be67aab791ae945314b580afcb0e71292645184eb5ead06`, and the
declared run on A to D was made under it (result in `run1/declared.json`).

A to D are four examples. The falsifier's scans contain many more environments
whose headroom against the four simple rules exceeds 0.05. To avoid resting
the conclusion on four hand-listed cases, the same control is now run on
**every** one of them.

- **Environments.** Every distinct environment with headroom above 0.05 in
  `falsifier_m1/n0_probe_runs/*.jsonl[.gz]`, extracted by
  `extract_shortlist.py` into `shortlist.tsv` (1,526 environments: 1,501
  without a passive stream, 25 with; horizons 4, 8 and 12; all four attempts,
  uniform prior). A to D are among them. Only the composition of this list has
  been looked at; the control has not been run on any of them except A to D.
- **Control, prices, depth rule:** unchanged.
- **Evaluation.** Without a passive stream: exact, at never, multipliers 1 and
  2, and unlimited. With one: Monte Carlo, 1,000,000 episodes at multipliers 1
  and 2, seed `20261207001 + 7000000 + 10 x row + {1, 2}`.
- **Reference optimum.** The scan's own `optimum` (the falsifier's
  parameterised copy of the N0 solver, printed to 12 significant digits).
- **Checks.** For every environment without a passive stream the unlimited
  control must reproduce the scan's optimum, and never-buy the scan's value,
  to 1e-9. Any failure is reported and that environment is not counted as
  closed.
- **Decision.** As above, per environment: `H <= 0.05` at multiplier 1 means
  not room at the archived allowance (for passive rows, the 97.5% upper
  limit). Reported: how many of the 1,526 exceed 0.05 at multiplier 1, the
  largest `H` at multipliers 1 and 2, and every environment above 0.02 at
  multiplier 1. Environments above 0.05 at multiplier 1, if any, stay
  shortlisted and are listed in full.

## Amendment 3 (2026-12-07, POST HOC: written after the Amendment 2 result was seen)

The protocol through Amendment 2 had SHA-256
`b9e894ad04aca3476b2396369d41faf782acb5c549367280d4625447238cf418`. Under it,
with the control exactly as declared, 31 of the 1,526 environments have
`H > 0.05` at multiplier 1 (largest 0.1169) and none at multiplier 2 (largest
0.0114). That result stands in `run2/shortlist_result.json` and is not
replaced by anything below. One departure from the declared order is recorded
in the results note: the first attempt at the Amendment 2 run aborted without
output because five schedules use conjunctions of one, three or four bits,
which the program did not support.

Reading the 31: in 30 of them (two alternating two-bit parities on disjoint
bits, no erasure) the depth-3 plan has two exactly tied first checks, one
serving the current tick's target and one serving the next tick's, and the
declared control takes the lower-numbered bit. In the 31st (eight distinct
targets) the depth-3 solve does not fit and the control plans at depth 2.

Added, as a second control, labelled post hoc everywhere it is reported:

- **Tie-break control.** Identical to the declared control except that among
  candidate checks whose plan values are within 1e-12 it prefers the one whose
  plan has the lower expected loss at the current tick's decision. Buying
  still requires a strict improvement over stopping. It is charged one extra
  step (62) per child at current-tick nodes for carrying the second number.
- It is run on A to D and on the same 1,526 environments, same seeds.

Why this is allowed: the question is whether any standard planner that fits
the allowance is within 0.05 of the optimum, and the protocol already says a
better control can only lower `H`. Strengthening the control after seeing a
result can only remove apparent room; it cannot create a win. It is still
post hoc, and the declared control's numbers are reported first.
