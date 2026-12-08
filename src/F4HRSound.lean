import F4HREpoch

/-!
# L2 · `ground_sound` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.SoundOf groundFam` (frozen in `F4HRStatements`).
Assumptions: `Contract fam f W r` only. Any caps `B k`; contexts need not be in
the public universe.
Depends on: H4 `epoch_invariant`, L1 `runner_legal`, H2 `select_spec`.

Strategy A. `Contract` gives `SuffixContract … 0` and `FreshAt … 0`. For each
round, L1 `decision` reduces the closing decision to `ground lg.hist`; H4
`sync` identifies the context, H4 `keeps` puts the true rule among the
candidates, and H2 `consensus_some` makes any action the true rule's. Sum the
zero per-round mistake flags by induction on `tallyFrom`.
Strategy B. Obtain it from L8 `recover` at `t₀ = 0` (per-round statement) and
convert `mistakeIn … = false` for all rounds into `mistakes = 0`.

Refuted by: a world within contract with one wrong action of `ground`.
-/

namespace F4HiddenRule

theorem ground_sound : SoundOf groundFam := by
  sorry

end F4HiddenRule
