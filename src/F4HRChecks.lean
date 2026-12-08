import F4HREpoch

/-!
# L3 · `ground_checks` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.ChecksOf groundFam` (frozen in `F4HRStatements`).
Assumptions: `Contract fam f W r` only. Any caps, any number of rounds and
layouts. This is the reuse statement: nothing is paid for twice.
Depends on: H4 `epoch_invariant`, L1 `runner_legal`.

Strategy A. Apply H4 `keeps` at `t₀ = 0` to the last round: checks so far plus
the candidate count is at most `rules.length`, and the candidate list contains
the true rule, so it has length at least one. Identify `askedBetween … 0 last`
with `tally.checks` by induction (L1 `length`). The empty episode is separate.
Strategy B. Potential argument without the last-round detour: prove by
induction over `runFrom`, with the potential `(cands).length` generalised over
the state, that the checks of the remaining rounds are at most
`(cands).length − 1`.

Refuted by: a world within contract where `ground` pays `rules.length` checks.
-/

namespace F4HiddenRule

theorem ground_checks : ChecksOf groundFam := by
  sorry

end F4HiddenRule
