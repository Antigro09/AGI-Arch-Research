import F2Upper

namespace FullFrontier

open FrontierBlueprint

private theorem foldParity {n : Nat} (word : MechanismWord n) (seed : Bool) :
    (List.ofFn word).foldl (fun a b => a != b) seed = (seed ^^ f2Parity word) := by
  induction n generalizing seed with
  | zero => simp [List.ofFn_zero, f2Parity]
  | succ n ih =>
    rw [List.ofFn_succ, List.foldl_cons, ih, f2Parity, Bool.xor_assoc]

private theorem parityWord {n : Nat} (word mask : MechanismWord n) :
    mechanismParity word mask = f2Parity (fun i => word i && mask i) := by
  simp [mechanismParity, foldParity]

/-- If the selected contributions agree away from one coordinate, the entire
parity discrepancy is exactly the discrepancy at that coordinate. -/
theorem f3ParityDifference {n : Nat} (old current mask : MechanismWord n) (changed : Fin n)
    (away : ∀ i, i ≠ changed → (current i && mask i) = (old i && mask i)) :
    (mechanismParity current mask ^^ mechanismParity old mask) =
      ((current changed && mask changed) ^^ (old changed && mask changed)) := by
  let left : MechanismWord n := fun i => current i && mask i
  let right : MechanismWord n := fun i => old i && mask i
  have same : maskedSurvivors left changed = maskedSurvivors right changed := by
    funext i
    by_cases h : i = changed <;> simp [maskedSurvivors, h, left, right, away]
  have one := f2Parity_recover left changed
  have two := f2Parity_recover right changed
  rw [same] at one
  simp only [parityWord]
  change (f2Parity left ^^ f2Parity right) = (left changed ^^ right changed)
  rw [← one, ← two]
  cases f2Parity left <;> cases f2Parity right <;> cases f2Parity (maskedSurvivors right changed) <;> rfl

theorem f3ParityFlip {n : Nat} (old current mask : MechanismWord n) (changed : Fin n)
    (flip : ∀ i, current i = if i = changed then !old i else old i) :
    (mechanismParity current mask ^^ mechanismParity old mask) = mask changed := by
  rw [f3ParityDifference old current mask changed (fun i hi => by rw [flip, ite_eq_right hi])]
  rw [flip, ite_eq_left rfl]
  cases old changed <;> cases mask changed <;> rfl

end FullFrontier
