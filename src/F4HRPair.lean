import F4HRIndist

/-!
# L6 · `pair_lower_bound` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.PairTarget` (frozen in `F4HRStatements`).
Assumptions: same public rounds, replies agree on every legal probe in every
round. NONE on the policy or its caps: the comparator is any function of the
public history. Neither world needs to be within contract (a weaker premise
than the one requested; the within-contract case is an instance).
Depends on: L5 `indistinguishable`.

Strategy A. L5 `same` makes the two log lists equal. Induction on the round
list over `tallyFrom` for both worlds with the SAME logs: a round where the
actions differ contributes `2w` (common wait) or at least `m` (the common
action is wrong for one rule), every other round contributes at least zero;
`Nat.min_le_left/right` and `Nat.mul_succ` close the sum. `worst` is
`a + b ≤ 2 * max a b` and `k * (2 * w) = 2 * (k * w)`.
Strategy B. Use L5 `forced` round by round to get, for every counted round, a
wait flag in both tallies or a mistake flag in one, then sum the per-round
inequalities with a general lemma "pointwise `≤` on flags gives `≤` on
`tallyFrom`".

Refuted by: a policy and such a pair of worlds with total cost below
`K * min (2w) m`.
-/

namespace F4HiddenRule

theorem pair_lower_bound : PairTarget := by
  sorry

end F4HiddenRule
