import F4HRStatements

/-!
# H1 · `distinct_spec` — LEAF, PROPOSED (Strategy A; awaiting falsifier and verifier)

Statement: `F4HiddenRule.DistinctTarget` (frozen in `F4HRStatements`).
Assumptions: decidable equality only.
Depends on: nothing.

Strategy A. Induction on the list for `mem` and `nodup` (unfold `distinct`,
`insertNew`, split on membership). For `mono` use the core lemma
`List.Nodup.length_le_of_subset` on the two `distinct` lists, with `mem` to
transport the subset premise.
Strategy B. Avoid `Nodup`: prove `(distinct l).length = (distinct (l.erase a)).length + 1`
for `a ∈ l` and do `mono` by induction on `l₁` generalising `l₂`, erasing the
head from both sides.

Strategy used: A. Strategy B was not needed.

Refuted by: a list on which `distinct` keeps a repeated value or drops a value.
-/

namespace F4HiddenRule

namespace H1

/-- Membership in `insertNew a l`: the new head or an old member. -/
theorem mem_insertNew {α : Type} [DecidableEq α] (a b : α) (l : List α) :
    b ∈ insertNew a l ↔ b = a ∨ b ∈ l := by
  unfold insertNew
  split
  · rename_i h
    constructor
    · intro hb
      exact Or.inr hb
    · intro hb
      cases hb with
      | inl e => exact e ▸ h
      | inr hb => exact hb
  · exact List.mem_cons

/-- `distinct` keeps exactly the values of the list. -/
theorem mem_distinct {α : Type} [DecidableEq α] (l : List α) (a : α) :
    a ∈ distinct l ↔ a ∈ l := by
  induction l with
  | nil => exact Iff.rfl
  | cons b l ih =>
    show a ∈ insertNew b (distinct l) ↔ a ∈ b :: l
    rw [mem_insertNew, List.mem_cons, ih]

/-- `insertNew` preserves the absence of repeats. -/
theorem nodup_insertNew {α : Type} [DecidableEq α] (a : α) (l : List α)
    (h : l.Nodup) : (insertNew a l).Nodup := by
  unfold insertNew
  split
  · exact h
  · rename_i hn
    exact List.nodup_cons.mpr ⟨hn, h⟩

/-- `distinct` has no repeated value. -/
theorem nodup_distinct {α : Type} [DecidableEq α] (l : List α) :
    (distinct l).Nodup := by
  induction l with
  | nil => exact List.nodup_nil
  | cons b l ih => exact nodup_insertNew b (distinct l) ih

/-- The number of distinct values is monotone in the set of values. -/
theorem length_distinct_mono {α : Type} [DecidableEq α] (l₁ l₂ : List α)
    (h : ∀ a ∈ l₁, a ∈ l₂) : (distinct l₁).length ≤ (distinct l₂).length := by
  apply List.Nodup.length_le_of_subset (nodup_distinct l₁)
  intro a ha
  exact (mem_distinct l₂ a).mpr (h a ((mem_distinct l₁ a).mp ha))

end H1

theorem distinct_spec : DistinctTarget := by
  intro α _
  exact ⟨H1.mem_distinct, H1.nodup_distinct, H1.length_distinct_mono⟩

end F4HiddenRule
