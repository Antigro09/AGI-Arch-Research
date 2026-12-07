import F2OnlineSketch

namespace F2OnlineSketch

open FrontierBlueprint FullFrontier

private def flip {n : Nat} (w : MechanismWord n) (i : Fin n) : MechanismWord n :=
  fun j => if j = i then !(w j) else w j

private theorem packedBit {n : Nat} (w : MechanismWord n) (i : Fin n) :
    (packWord w).val.testBit i.val = w i :=
  congrFun (unpack_packWord w) i

private theorem packedHigh {n : Nat} (w : MechanismWord n) {j : Nat} (high : n ≤ j) :
    (packWord w).val.testBit j = false :=
  Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le (packWord w).isLt
    (Nat.pow_le_pow_right (by decide) high))

private theorem packedFlip {n : Nat} (w : MechanismWord n) (i : Fin n) :
    (packWord w).val ^^^ (1 <<< i.val) = (packWord (flip w i)).val := by
  apply Nat.eq_of_testBit_eq
  intro j
  rw [Nat.testBit_xor, Nat.one_shiftLeft, Nat.testBit_two_pow]
  by_cases low : j < n
  · let k : Fin n := ⟨j, low⟩
    rw [packedBit w k, packedBit (flip w i) k]
    by_cases eq : k = i
    · subst i
      simp [flip, k]
    · have ne : i.val ≠ j := fun e => eq (Fin.ext e.symm)
      simp [ne, flip, eq]
  · have high : n ≤ j := by omega
    have ne : i.val ≠ j := by have := i.isLt; omega
    simp [packedHigh w high, packedHigh (flip w i) high, ne]

private theorem parityFlip {n : Nat} (w : MechanismWord n) (i : Fin n) :
    f2Parity (flip w i) = !(f2Parity w) := by
  have masked : maskedSurvivors (flip w i) i = maskedSurvivors w i := by
    funext j
    by_cases h : j = i <;> simp [maskedSurvivors, flip, h]
  have before := f2Parity_recover w i
  have after := f2Parity_recover (flip w i) i
  rw [masked] at after
  simp [flip] at after
  have rule : ∀ a b c d : Bool, (a ^^ c) = d → (b ^^ c) = !d → b = !a := by decide
  exact rule _ _ _ _ before after

private theorem parityZero (n : Nat) : f2Parity (fun _ : Fin n => false) = false := by
  induction n with
  | zero => rfl
  | succ n ih => simp [f2Parity, ih]

private theorem encodeZero (n bits : Nat) : f2Encode bits (fun _ : Fin n => false) = 0 := by
  by_cases full : n ≤ bits
  · apply Fin.ext
    simp only [f2Encode, dite_eq_left full, Fin.val_castLE, Fin.val_zero]
    apply Nat.eq_of_testBit_eq
    intro j
    by_cases low : j < n
    · rw [packedBit (fun _ : Fin n => false) ⟨j,low⟩]
      simp
    · simp [packedHigh _ (Nat.le_of_not_gt low)]
  · simp only [f2Encode, dite_eq_right full, parityZero, Bool.false_eq_true, ↓reduceIte]
    split <;> rfl

private theorem stepEncode {n : Nat} (bits : Nat) (w : MechanismWord n) (i : Fin n) :
    step bits (f2Encode bits w) (some i) = f2Encode bits (flip w i) := by
  by_cases full : n ≤ bits
  · apply Fin.ext
    simp only [step, ite_eq_left full, f2Encode, dite_eq_left full, Fin.val_castLE]
    change ((packWord w).val ^^^ (1 <<< i.val)) % (2 ^ bits) = _
    rw [packedFlip, Nat.mod_eq_of_lt (Nat.lt_of_lt_of_le (packWord (flip w i)).isLt
      (Nat.pow_le_pow_right (by decide) full))]
  · simp only [step, ite_eq_right full, f2Encode, dite_eq_right full]
    by_cases empty : bits = 0
    · rw [ite_eq_left empty, dite_eq_left empty]
    · rw [ite_eq_right empty, dite_eq_right empty, dite_eq_right empty, parityFlip]
      apply Fin.ext
      cases hp : f2Parity w <;> simp [Nat.one_mod_two_pow (Nat.pos_of_ne_zero empty)]

/-- Every update commutes with encoding the scorer's world, including no-ops.
Folding that identity starts both sides at their common zero encoding. -/
theorem streamingCode : StreamingCodeTarget := by
  intro n bits facts
  unfold run resume replay
  rw [← encodeZero n bits]
  apply List.foldl_hom (f2Encode bits)
  intro w fact
  cases fact with
  | none => rfl
  | some i => exact stepEncode bits w i

end F2OnlineSketch
