import F3Parity

namespace FullFrontier

open FrontierBlueprint

/-- The coordinate label is positive; zero is reserved for the unchanged world. -/
def f3Signature (budget label : Nat) : List Bool :=
  (List.range budget).map (fun h => label.testBit h)

private theorem sameSignature {budget a b : Nat} (ha : a < 2 ^ budget) (hb : b < 2 ^ budget) :
    f3Signature budget a = f3Signature budget b ↔ a = b := by
  constructor
  · intro equal
    apply Nat.eq_of_testBit_eq
    intro i
    by_cases hi : i < budget
    · exact List.map_inj_left.mp equal i (List.mem_range.mpr hi)
    · have bigger : 2 ^ budget ≤ 2 ^ i := Nat.pow_le_pow_right (by decide) (by omega)
      rw [Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le ha bigger),
        Nat.testBit_lt_two_pow (Nat.lt_of_lt_of_le hb bigger)]
  · rintro rfl
    rfl

def f3Mask {n : Nat} (label : Fin n → Nat) (representative : MechanismWord n) (h : Nat) :
    MechanismWord n := fun x => representative x && (label x).testBit h

private def askBits {n : Nat} (old : MechanismWord n) (mask : Nat → MechanismWord n) :
    List Nat → (List Bool → MechanismWord n) → ProbeTree (MechanismWord n) Bool Unit (MechanismWord n)
  | [], finish => .commit (fun _ => finish [])
  | h :: rest, finish => .probe (mask h) fun reply =>
      askBits old mask rest (fun tail => finish ((reply ^^ mechanismParity old (mask h)) :: tail))

private theorem runAsk {n : Nat} (old target : MechanismWord n) (mask : Nat → MechanismWord n)
    (slots : List Nat) (finish : List Bool → MechanismWord n) :
    runProbe (parityMechanismProblem n) target () slots.length (askBits old mask slots finish) =
      some ((parityMechanismProblem n).regret target ()
        (finish (slots.map fun h => mechanismParity target (mask h) ^^ mechanismParity old (mask h)))) := by
  induction slots generalizing finish with
  | nil => rfl
  | cons h rest ih =>
    simp only [List.length_cons, askBits, runProbe, List.map_cons]
    rw [ih]
    rfl

/-- Ask one parity per binary digit, then invert exactly the public coordinates
whose label matches the discrepancy transcript. Only representatives enter masks. -/
def f3SyndromeTree {n : Nat} (budget : Nat) (old : MechanismWord n)
    (label : Fin n → Nat) (representative : MechanismWord n) :
    ProbeTree (MechanismWord n) Bool Unit (MechanismWord n) :=
  askBits old (f3Mask label representative) (List.range budget) (fun transcript x =>
    if f3Signature budget (label x) = transcript then !old x else old x)

theorem f3SyndromeCorrect {n budget : Nat} (old target : MechanismWord n)
    (label : Fin n → Nat) (representative : MechanismWord n) (changed : Nat)
    (hlabel : ∀ x, label x < 2 ^ budget) (hchanged : changed < 2 ^ budget)
    (effects : ∀ x, target x = if label x = changed then !old x else old x)
    (response : ∀ h, (mechanismParity target (f3Mask label representative h) ^^
      mechanismParity old (f3Mask label representative h)) = changed.testBit h) :
    runProbe (parityMechanismProblem n) target () budget
      (f3SyndromeTree budget old label representative) = some 0 := by
  have answers := List.map_congr_left (l := List.range budget) (fun h _ => response h)
  have recovered : (fun x => if f3Signature budget (label x) = f3Signature budget changed
      then !old x else old x) = target := by
    funext x
    simpa only [sameSignature (hlabel x) hchanged] using (effects x).symm
  unfold f3SyndromeTree
  conv => lhs; arg 4; rw [← List.length_range (n := budget)]
  rw [runAsk, answers]
  change some ((parityMechanismProblem n).regret target () _) = some 0
  change some (if List.ofFn target = List.ofFn (fun x =>
    if f3Signature budget (label x) = f3Signature budget changed then !old x else old x) then 0 else 1) = some 0
  simp [recovered]

def f3SparseLearner {n : Nat} (budget : Nat) (old : MechanismWord n) :
    ProbeTree (MechanismWord n) Bool Unit (MechanismWord n) :=
  f3SyndromeTree budget old (fun x => x.val + 1) (fun _ => true)

theorem f3SparseWarm :
    ∀ n budget : Nat, n + 1 ≤ 2 ^ budget →
      ∃ warm : MechanismWord n → ProbeTree (MechanismWord n) Bool Unit (MechanismWord n),
        ∀ source target, withinOneChange source target →
          runProbe (parityMechanismProblem n) target () budget (warm source) = some 0 := by
  intro n budget capacity
  refine ⟨f3SparseLearner budget, ?_⟩
  intro source target sparse
  have bounded (i : Fin n) : i.val + 1 < 2 ^ budget := by have := i.isLt; omega
  rcases sparse with rfl | ⟨i, flip⟩
  · apply f3SyndromeCorrect _ _ _ _ 0 bounded (Nat.two_pow_pos _)
    · simp
    · simp
  · apply f3SyndromeCorrect _ _ _ _ (i.val + 1) bounded (bounded i)
    · intro x
      simpa [Fin.ext_iff] using flip x
    · intro h
      rw [f3ParityFlip _ _ _ i flip]
      simp [f3Mask]

end FullFrontier
