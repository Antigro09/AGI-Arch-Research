import F4HRIndist
import F4HRDedup
import F4HRRunner

/-!
# L11a · `forced_waits` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.ForcedWaitsTarget` (frozen in `F4HRStatements`).
Assumptions: `Contract fam f W r` and `ClassSound fam f B' k' π' W.rounds`.
NONE on the caps `B' k'` of the comparator.
Depends on: L5 `indistinguishable`, L9 `dedup`, L1 `runner_legal`.

Strategy A. Per round: `ambAt … t` gives an in-class `r'` that replies like
`r` on `legalUpTo` and is within the cap on `reportsUpTo`. L5 `rules` says
`π'` waits at `t` under both rules or errs under one. `ClassSound` excludes a
mistake under `r'` directly and under `r` because `r` is within the cap on
every prefix (L9 `mono` from `Contract`). The run under `W.rule` equals the run
under `fun _ => r` (L5 `same` with identical replies). Compare the counts by
induction on the round list.
Strategy B. Derive it from L11c `ambiguity_charge`: `ClassSound` makes every
`validMistakes` term zero (induction on `countFrom`), so the sum vanishes.
This adds a dependency on L11c and removes the direct use of L5.

Refuted by: a class-sound policy that acts in an ambiguous round.
-/

namespace F4HiddenRule

theorem forced_waits : ForcedWaitsTarget := by
  sorry

end F4HiddenRule
