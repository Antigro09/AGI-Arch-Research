import F4HRRunner
import F4HRSelect
import F4HRDedup

/-!
# H4 · `epoch_invariant` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.EpochTarget` (frozen in `F4HRStatements`).
Assumptions: `sync` and `quiet` have none. `keeps` assumes a fresh round `t₀`
(`FreshAt`) and the environment contract from `t₀` on (`SuffixContract`).
Depends on: L1 `runner_legal`, H2 `select_spec`, L9 `dedup`.

Strategy A. Loop invariant on `roundLoop` run with `ground`, generalised over
fuel, budget, history and accumulator:
`(gstate h).spend + budget = B`, `(gstate h).roundChecks + fuel = k`,
`(gstate h).cur = some (ctx, legal)`, the true rule is a candidate, and
`spend since t₀ + (cands).length ≤ rules.length`. Each answered probe is
useful (H2 `pick_some`), so H2 `shrink` pays for the unit of spend; a truthful
reply keeps the true rule (H2 `mem_cands`). Then induction over `runFrom`;
at a round start the report set grows, candidates only shrink (L9 `mono`) and
the true rule survives because its fault count is bounded on a superset.
Strategy B. Work on histories instead of the runner. Define the histories
reachable by `ground` with the inductive predicate "empty; or a start event on
a reachable history; or `reply p o` on a reachable `h` with `ground h = probe p`".
Prove the invariants by induction on reachability, then use L1 `replay` to
show every recorded history is reachable and L1 `legal` for truthfulness.

Refuted by: a world within the suffix contract in which the true rule leaves
the candidate list, or in which `ground` pays for a probe that removes no
candidate, or a request of `ground` that the runner refuses.
-/

namespace F4HiddenRule

theorem epoch_invariant : EpochTarget := by
  sorry

end F4HiddenRule
