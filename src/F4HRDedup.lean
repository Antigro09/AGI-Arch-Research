import F4HRDistinct

/-!
# L9 · `dedup` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.DedupTarget` (frozen in `F4HRStatements`).
Assumptions: none. Purely about `bad`, `rawBad` and `cands`.
Depends on: H1 `distinct_spec`.

Strategy A. Prove `ext` first: equal report sets give equal sets of
contradicting sources (`List.mem_map`, `List.mem_filter`), hence equal `bad`
by H1 `mono` in both directions, hence equal filters by `List.filter_congr`.
`duplicate` and `perm` are instances of `ext` (`List.Perm.mem_iff`); `mono` is
H1 `mono`; `absorb` is a membership argument per rule; `capped` is H1 `mono`
along `filter ⊆`; `raw_ge` is `length (distinct l) ≤ length l` by induction.
Strategy B. Prove `perm` first with `List.Perm.filter`, `List.Perm.map` and a
permutation-invariance lemma for `(distinct ·).length`, prove `duplicate` by
unfolding one `insertNew`, and obtain `ext` by sorting both lists to a common
normal form (`distinct` of the reports themselves).

Refuted by: two report lists with the same members and different candidate
sets; a source counted twice.
-/

namespace F4HiddenRule

theorem dedup : DedupTarget := by
  sorry

end F4HiddenRule
