import F4HREpoch

/-!
# L8 · `revise` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.ReviseOf groundFam groundLedger` (frozen in
`F4HRStatements`).
Assumptions: `abstain`, `fresh`, `blame`, `provenance` have NONE (any world,
any rule sequence, any reports). `recover` assumes `FreshAt` and
`SuffixContract`. `stale` assumes the active rule is in the class and within
the fault cap on the retained reports.
Depends on: H4 `epoch_invariant`, L1 `runner_legal`, H2 `select_spec`.

Strategy A. `abstain`: unfold `ground`; with no candidate `useful` is false on
every probe and `consensus` is `none`. `fresh`: `gstate` of `es ++ e :: h` is
`es.foldr gstep (gstep e (gstate h))` (`List.foldr_append`); the first step
yields the same `ev`, `cur` and `roundChecks` on both sides and the later
steps read nothing else from the state (induction on `es`). `recover`: H4
`keeps` with H2 `consensus_some`. `blame`: L1 `decision`, H4 `sync`, H2
`mem_cands` and `consensus_some`, contrapositive. `provenance`: L1 `replay`
and `legal`, by induction on the history. `stale`: `blame` and `provenance`.
Strategy B. Prove one simulation lemma: after a fresh round `t₀` the run
coincides, round by round, with the run of `ground` under budget `B − spend`
on the world shifted by `t₀`. `recover` is then L2 on the shifted world and
`fresh` its ledger-level shadow; the remaining fields as in A.

Refuted by: a history with no supported rule at which `ground` acts; evidence
from before a new epoch that changes a later ledger; a mistake of `ground`
while the ledger supports the active rule.
-/

namespace F4HiddenRule

theorem revise : ReviseOf groundFam groundLedger := by
  sorry

end F4HiddenRule
