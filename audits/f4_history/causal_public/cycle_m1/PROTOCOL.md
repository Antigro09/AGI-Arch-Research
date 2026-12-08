# M1: tighter expected episode-cost bound on the actual M benchmark

Declared before execution, 2026-12-07. Public development only. **F4 OPEN; F5
gated; holdout sealed.** No threshold, lock, historical result, L/M source or
receipt is changed. The rejected L cache stays rejected. K0/K0J and the earlier
restart note are preserved unchanged.

## Inputs (read-only)

The original M checkpoint and archive, supplied locally and excluded from Git:

- `.local-f4-m/F4_RESUME.md`, SHA-256 `76d1887381d39974cd5ac7687938ffc5e648919487cd1dd392255550f53153a4`
- `.local-f4-m/F4_SEARCH_M_public_diagnostics.zip`, SHA-256 `c2cfaea84616840460b43d0601b9fe1b204e0c6951b28bae1a7dfbb4a939b1ce`,
  extracted unmodified to `.local-f4-m/extracted/f4_search_diagnostic/`
- control source `planner_scaled.hpp`, SHA-256 `23fad6c732ba4ecf71d0ebf692af6b9fb39d9efd1aa8a9c15db9abc6d25571a3`
  (archived `brdc.cpp` with only the cap constant parameterised; multiplier 1 here)

The completed 1×/2×/4× sweep and the two completed M bounds are not rerun or
reconstructed. Their receipts are used only as cross-checks.

## Law (the L fixture, unchanged)

Eight bits in four independent two-bit blocks with prior (00,10,01,11) =
(.56,.04,.04,.36); eight decisions on a public schedule; loss 10 per wrong
binary action; paid check of one bit at price 2, erasure .15, reliability .85,
at most two attempts per tick and budget 8 (four attempts) per episode, erasures
charged; score `(loss + all paid checks)/80`. Passive group per tick with
probability .75 on a uniform bit, root error .25, two child errors .15, internal
contradiction .12, first delivery delayed one or two ticks with probability .30,
replay .35 and a late conflicting copy .25 one tick after first arrival.
Persistent and transfer are stationary; switch is not covered by this solver.

## Small public case (fixed before any run)

Persistent layout 4: targets parity{2,6}, conjunction{3,7}, parity{2,3,6},
repeated by `t mod 3`. It is the only one of the 192 public schedules that
touches two blocks, so its relaxed episode problem can be solved exactly without
truncation. It was chosen by that structural property, not by any score.

## Estimand and policy class

`V*(s) = inf_pi E[C_pi | s]` under the law above, conditional on the public
schedule `s`, over the class `Pi` of all causal policies that see the legal
observation stream (authenticated stamp and group id, queried bit, canonical
child signs of a valid first arrival, the fact that a group is invalid, their
own paid outcomes) with perfect recall and unlimited compute and memory. `Pi`
contains the archived control and every candidate that respects the evidence
rule. Two things make `Pi` larger than the arm class, so the bound is valid but
can be generous: resource caps are dropped, and a policy in `Pi` may keep using
the content of a group after a late conflict quarantines it (the conflict is
independent of the world, so the content stays informative; the arms must
forget it). Internally contradictory groups give no likelihood, as in the legal
rule and in the first-tick bound.

## Bound

Exact Bellman recursion on a sufficient statistic. For a stationary world the
posterior of each block depends only on, per bit, the net count of informative
passive groups (likelihood ratio 219:79) and of non-erased paid outcomes
(17:3). The state is those counts on bits of touched blocks, the remaining
attempts, the tick, and whether the groups stamped at the previous two ticks
have been seen (delay probabilities .70/.15/.15 give the exact arrival hazard).
Checks of bits in untouched blocks are omitted; they are independent of every
future cost and cost 2. At each tick: arrivals, then up to two adaptive checks
subject to the remaining shared budget, then the Bayes action.

Kept exactly: price, erasure and reliability, two attempts per tick, the shared
four-attempt episode budget, delayed arrival timing, purchase-before-action order.

**Sparser free reveals.** `L_R` grants a free reveal of the whole world at tick
`R` and nothing earlier, so ticks `R..7` cost zero. `L_1` is the completed M
first-tick bound; `L_8` has no reveal and is the exact optimum over `Pi`.
`L_1 <= L_2 <= ... <= L_8 <= V*`-of-the-arm-class. All eight are reported.

Arithmetic is IEEE double, not rational. Cross-checks fixed now:

1. `L_1` must equal the archived exact first-tick value for this layout to 1e-12.
2. The policy read off the `L_8` recursion is simulated on fresh tapes from the
   original generator code; its mean cost must agree with `L_8` within sampling
   error. This checks the model of the law against the original generator.
3. The split of the original `generate()` into schedule and law parts must
   regenerate all 192 saved tapes exactly from the original seeds.
4. The control harness must reproduce the saved 1× decisions for this layout on
   its saved tape (integer fields exactly).

## Control expectation under the same law

The archived posterior control (`persist=false`, original cap) is run on
200,000 fresh tapes for this schedule: the schedule comes from the original
seed, the world, packets and paid-outcome tape from fresh `mt19937_64` seeds
`4000000000000 + 10000000*(64*family + layout) + k` through the unmodified law
code. `B` is the mean normalized cost; `U` its one-sided 97.5% upper limit.
The saved replay mean is not used as `B`.

## Decision

- Case: `U − L_8 <= 0.05` means no policy in `Pi` can beat the control by more
  than 0.05 in expectation on this schedule. Otherwise room is not excluded
  here, and the gap between the control and the simulated `L_8` policy on common
  tapes is reported as the attainable gain in `Pi` (not all of it is legal for
  an arm, because of the forgetting rule).
- One schedule decides nothing about a family. Next, with the same solver and
  the same rule: all 64 persistent schedules (exact for two and three touched
  blocks; for four blocks the passive count is truncated at total 6 with value
  zero beyond, which keeps the bound valid), 20,000 fresh tapes per schedule for
  the control. Family rule: if `U_family − L_family <= 0.05` the benchmark
  cannot meet a +0.05 lower limit in every family and is retired as a
  superiority design. If not, transfer is solved the same way and switch needs
  a separate solver before any statement about room.
- A bound that is too loose is reported as unresolved, not as room and not as
  exclusion. No candidate, Lean, D1 or D2 work starts from this diagnostic
  alone; credible room first has to survive the family-level comparison.
