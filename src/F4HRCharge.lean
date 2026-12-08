import F4HRIndist
import F4HRDedup
import F4HRRunner

/-!
# L11c · `ambiguity_charge` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.ChargeTarget` (frozen in `F4HRStatements`).
Assumptions: `Contract fam f W r` only. NONE on the comparator `π'` or its
caps: it is an arbitrary function of the public history.
Depends on: L5 `indistinguishable`, L9 `dedup`, L1 `runner_legal`.

Strategy A. Per round, as an inequality between 0/1 flags: if `ambAt … t`
holds with witness `r'`, L5 `rules` gives a wait at `t` in this world, or a
mistake at `t` under `r`, or a mistake at `t` under `r'`. The first is a unit
of `waits`; the second is a unit of `validMistakes … r` because `r` is in the
class and within the cap on every prefix (L9 `mono` from `Contract`); the
third is a unit of `validMistakes … r'` because the witness is in the class
and within the cap through `t`. Sum over rounds by induction on the round
list with the index generalised, and exchange the two finite sums.
Strategy B. Induction on the rule list instead: peel one witness rule at a
time, showing that the ambiguous rounds whose first witness is that rule are
covered by the waits and by that rule's `validMistakes`, with a partition of
the ambiguous rounds by first witness.

Refuted by: a policy and a world within contract where the ambiguous rounds
outnumber the policy's waits plus its unexcused mistakes over the class.
-/

namespace F4HiddenRule

theorem ambiguity_charge : ChargeTarget := by
  sorry

end F4HiddenRule
