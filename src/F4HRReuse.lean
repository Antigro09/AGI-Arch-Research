import F4HREpoch

/-!
# L7b · `ground_reuse` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.ReuseOf groundFam` (frozen in `F4HRStatements`).
Assumptions: the class is exactly `[r₁, r₂]`; both rules within the fault cap
on the whole record; `1 ≤ B`, `1 ≤ k`; a probe legal in the first round
separates the two rules; they require different actions somewhere in the
public universe.
Depends on: H4 `epoch_invariant`, H2 `select_spec`, L9 `dedup`,
L1 `runner_legal`.

Strategy A. First round by direct computation: the candidates are `[r₁, r₂]`,
the separating probe is useful, `pickProbe` returns a useful legal probe
(H2 `pick_some`), any useful probe separates the only two candidates, the
truthful reply leaves the true rule alone. From then on the invariant
"the candidate list is the singleton true rule" gives no check
(H2 `useful_spec`) and the right action (H2 `consensus_some`).
Strategy B. From L2 and L3: mistakes are zero and checks are at most one;
show checks are at least one from the first round, and waits are zero because
after the first check H4 `keeps` bounds the candidate list by one element.

Refuted by: such a family and record where `ground` pays twice, waits or errs.
-/

namespace F4HiddenRule

theorem ground_reuse : ReuseOf groundFam := by
  sorry

end F4HiddenRule
