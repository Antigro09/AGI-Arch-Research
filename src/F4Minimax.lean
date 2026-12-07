import F4Target

namespace F4Grounding

/-- Upper bound for the initial accumulator and every observed value. -/
theorem maxFoldBounds {α : Type} (value : α → Nat) (xs : List α) (initial : Nat) :
    let result := xs.foldl (fun acc x => max acc (value x)) initial
    initial ≤ result ∧ ∀ x ∈ xs, value x ≤ result := by
  induction xs generalizing initial with
  | nil => simp
  | cons x xs ih =>
    obtain ⟨start, tail⟩ := ih (max initial (value x))
    refine ⟨Nat.le_trans (Nat.le_max_left ..) start, ?_⟩
    intro y hy
    rcases List.mem_cons.mp hy with rfl | hy
    · exact Nat.le_trans (Nat.le_max_right ..) start
    · exact tail y hy

/-- A strict-improvement scan retains the incumbent on ties. Any replacement
comes from the input and strictly improves the original incumbent. -/
private theorem scanMinimum {α β : Type} (lift : β → α) (score : α → Nat)
    (xs : List β) (initial : α) :
    let result := xs.foldl (fun a x => if score (lift x) < score a then lift x else a) initial
    (result = initial ∨ ∃ x ∈ xs, result = lift x ∧ score result < score initial) ∧
    score result ≤ score initial ∧ ∀ x ∈ xs, score result ≤ score (lift x) := by
  induction xs generalizing initial with
  | nil => simp
  | cons x xs ih =>
    dsimp only [List.foldl_cons]
    by_cases h : score (lift x) < score initial
    · simp only [h, ↓reduceIte]
      obtain ⟨origin, bound, minimal⟩ := ih (lift x)
      constructor
      · right
        rcases origin with same | ⟨y, hy, same, _⟩
        · exact ⟨x, List.mem_cons_self, same, Nat.lt_of_le_of_lt bound h⟩
        · exact ⟨y, List.mem_cons_of_mem _ hy, same, Nat.lt_of_le_of_lt bound h⟩
      · exact ⟨Nat.le_trans bound (Nat.le_of_lt h), fun y hy =>
          (List.mem_cons.mp hy).elim (fun e => e ▸ bound) (minimal y)⟩
    · simp only [h, ↓reduceIte]
      obtain ⟨origin, bound, minimal⟩ := ih initial
      constructor
      · rcases origin with same | ⟨y, hy, facts⟩
        · exact Or.inl same
        · exact Or.inr ⟨y, List.mem_cons_of_mem _ hy, facts⟩
      · refine ⟨bound, fun y hy => ?_⟩
        rcases List.mem_cons.mp hy with rfl | hy
        · exact Nat.le_trans bound (Nat.le_of_not_gt h)
        · exact minimal y hy

theorem minimaxAction : F4MinimaxActionTarget := by
  intro W A S G m g ws
  let risk := robustRisk m g ws
  obtain ⟨origin, bound, minimal⟩ := scanMinimum id risk m.actions m.defaultAction
  refine ⟨?_, (maxFoldBounds (fun w => m.regret w g (bestAction m g ws)) ws 0).2, ?_⟩
  · rcases origin with same | ⟨a, ha, same, _⟩
    · exact List.mem_cons.mpr (Or.inl same)
    · change bestAction m g ws = a at same
      exact List.mem_cons.mpr (Or.inr (same.symm ▸ ha))
  · intro a ha
    rcases List.mem_cons.mp ha with rfl | ha
    · exact bound
    · exact minimal a ha

theorem offerOptimal : F4OfferTarget := by
  intro W A S G inst m p b
  obtain ⟨origin, bound, minimal⟩ :=
    scanMinimum some (offerRisk m p) (admissibleChecks m p b) none
  refine ⟨?_, bound, minimal⟩
  intro q selected
  change choose m p b = none ∨ ∃ x ∈ admissibleChecks m p b,
    choose m p b = some x ∧ offerRisk m p (choose m p b) < passiveRisk m p at origin
  rw [selected] at origin
  rcases origin with impossible | ⟨x, hx, same, better⟩
  · contradiction
  · cases same
    have eligible := List.mem_filter.mp hx
    exact ⟨eligible.1, of_decide_eq_true eligible.2, better⟩

end F4Grounding
