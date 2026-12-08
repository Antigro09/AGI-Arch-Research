import F4HREpoch

/-!
# L4 · `ground_waits` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.WaitsOf groundFam` (frozen in `F4HRStatements`).
Assumptions: `Contract fam f W r`, `Covered fam W.rounds`,
`rules.length − 1 ≤ B`, `rules.length − 1 ≤ k`. All four are needed (see
ROADMAP.md for the counterexample to each omission).
Depends on: H4 `epoch_invariant`, L1 `runner_legal`, H2 `select_spec`,
L9 `dedup`.

Strategy A. Per-round implication "wait at `t` ⇒ `ambAt … t`", then compare
the two counts by induction on the round list. For the implication: the
closing move is not a refused probe (H4 `quiet`, `sync`), the candidates are
not empty (H4 `keeps`), so H2 `consensus_none` yields a candidate `r'` whose
action differs from the true rule's. Both are candidates at every earlier
round (H4 `keeps` characterises the ledger; L9 `mono`), two candidates mean
`spend ≤ rules.length − 2`, so the caps did not bind and H4 `quiet` says no
probe legal in any round `≤ t` separates them (`Covered` makes the pair
action-splitting). L9 `ext` turns the retained reports into `reportsUpTo`.
Strategy B. Contrapositive per round: if round `t` is not ambiguous, every
candidate at the close of round `t` requires the true rule's action, so H2
`consensus_none` is impossible and `ground` acts.

Refuted by: a covered world within contract, with caps at least
`rules.length − 1`, in which `ground` waits in a round that is not ambiguous.
-/

namespace F4HiddenRule

theorem ground_waits : WaitsOf groundFam := by
  sorry

end F4HiddenRule
