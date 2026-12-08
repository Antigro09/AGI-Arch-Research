import F4HRPair
import F4HREpoch

/-!
# L6b · `two_rule_optimal` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.TwoRuleOf groundFam` (frozen in `F4HRStatements`).
Assumptions: the class is exactly `[r₁, r₂]`; both rules are within the fault
cap on the whole public record; no legal probe separates them. For `optimal`
additionally `2 * w ≤ m`. Without that premise `optimal` is FALSE (guessing
alternately is cheaper than waiting; see ROADMAP.md).
Depends on: L6 `pair_lower_bound`, H4 `epoch_invariant`, H2 `select_spec`,
L9 `dedup`, L1 `runner_legal`.

Strategy A. Invariant: the candidate list is `[r₁, r₂]` at every query (both
agree with every reply because replies coincide; both stay within the cap by
L9 `mono`). Then no probe is useful (H2 `useful_spec`), so there is no check,
and `consensus` acts exactly when the two actions coincide. Read the tally off
by induction. `optimal` is `exact` plus L6 `worst`.
Strategy B. Direct simulation: show by induction on the round list that
`runFrom` under `ground` equals the explicit log list
`rounds.map (fun rd => ⟨[], if act r₁ = act r₂ then act … else wait, …⟩)`
and compute the tally of that list.

Refuted by: such a family where `ground` pays a check or errs, or a policy
whose worst case over the two worlds is below `K * w` although `2 * w ≤ m`.
-/

namespace F4HiddenRule

theorem two_rule_optimal : TwoRuleOf groundFam := by
  sorry

end F4HiddenRule
