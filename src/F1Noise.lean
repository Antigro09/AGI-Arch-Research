import Target

namespace FullFrontier

/-- Each prediction disagrees with exactly one of the two constant truth streams. -/
theorem f1_indistinguishableFeedbackLower : F1IndistinguishableFeedbackLowerTarget := by
  intro predict n
  induction n with
  | zero => rfl
  | succ n ih =>
    rw [List.range_succ]
    simp only [List.filter_append, List.length_append]
    cases h : predict n <;> simp [h] at * <;> omega

private theorem snoc_induction {α : Type} {motive : List α → Prop}
    (nil : motive []) (append_singleton : ∀ xs x, motive xs → motive (xs ++ [x]))
    (xs : List α) : motive xs := by
  suffices h : ∀ ys : List α, motive ys.reverse by simpa using h xs.reverse
  intro ys
  induction ys with
  | nil => exact nil
  | cons a as ih => simpa using append_singleton as.reverse a ih

private theorem eventMass_false {X : Type} (law : List (X × Nat)) :
    eventMass law (fun _ => False) = 0 := by
  induction law using snoc_induction with
  | nil => rfl
  | append_singleton law point ih =>
    simpa [eventMass, List.foldl_append] using ih

/-- Each point in a union pays its weight once, even when both events contain it. -/
private theorem eventMass_union_le {X : Type} (law : List (X × Nat)) (p q : X → Prop) :
    eventMass law (fun x => p x ∨ q x) ≤ eventMass law p + eventMass law q := by
  classical
  induction law using snoc_induction with
  | nil => exact Nat.le_refl 0
  | append_singleton law point ih =>
    obtain ⟨x, w⟩ := point
    by_cases hp : p x <;> by_cases hq : q x <;>
      simp [eventMass, List.foldl_append, hp, hq] at * <;> omega

theorem f1_finiteNoiseLift : F1FiniteNoiseLiftTarget := by
  intro X law events
  induction events using snoc_induction with
  | nil => simp [eventMass_false]
  | append_singleton events p ih =>
    have union : (fun x => ∃ bad ∈ events ++ [p], bad x) =
        (fun x => (∃ bad ∈ events, bad x) ∨ p x) := by
      funext x
      apply propext
      simp [List.mem_append, or_and_right, exists_or]
    rw [union, List.foldl_append]
    exact Nat.le_trans (eventMass_union_le law _ _) (Nat.add_le_add_right ih _)

end FullFrontier
