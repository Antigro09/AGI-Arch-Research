import F3SparseUpper
import F3Source

namespace FullFrontier

open FrontierBlueprint

private def fingerprint {a c : Nat} (pub : PublicSource a c) (x : Fin a) : List Bool :=
  List.ofFn (pub.responses x)

/-- Distinct public response rows numbered from 1 in order of first appearance. -/
def f3Rank {a c : Nat} (pub : PublicSource a c) : Fin a → Nat :=
  let classes := (List.ofFn (fingerprint pub)).eraseDups
  fun x => classes.idxOf (fingerprint pub x) + 1

/-- Only the first action exhibiting each public fingerprint enters the parity masks. -/
def f3Representative {a c : Nat} (pub : PublicSource a c) : MechanismWord a :=
  let rows := List.ofFn (fingerprint pub)
  fun x => decide (rows.idxOf (fingerprint pub x) = x.val)

def f3Learner {a c : Nat} (budget : Nat) (pub : PublicSource a c) :
    ProbeTree (MechanismWord a) Bool Unit (MechanismWord a) :=
  f3SyndromeTree budget pub.oldResponse (f3Rank pub) (f3Representative pub)

private theorem distinctRows (rows : List (List Bool)) : rows.eraseDups.Nodup := by
  cases rows with
  | nil => simp
  | cons row rest =>
    rw [List.eraseDups_cons, List.nodup_cons]
    refine ⟨by simp, distinctRows _⟩
termination_by rows.length
decreasing_by
  have bound := List.length_filter_le (fun x => !(x == row)) rest
  simp only [List.length_cons]
  omega

private theorem rowMem {a c : Nat} (p : PublicSource a c) (x : Fin a) :
    fingerprint p x ∈ List.ofFn (fingerprint p) :=
  List.mem_ofFn.mpr ⟨x, rfl⟩

private theorem rankBound {a k c : Nat} (s : LatentSource a k c) (x : Fin a) :
    f3Rank (publicOf s) x ≤ k := by
  let rows := List.ofFn (fingerprint (publicOf s))
  have count := (distinctRows rows).length_le_of_subset
      (l₂ := List.ofFn (fun factor : Fin k => List.ofFn (s.signature factor))) (by
    intro row member
    obtain ⟨action, h⟩ := List.mem_ofFn.mp (List.mem_eraseDups.mp member)
    exact List.mem_ofFn.mpr ⟨s.group action, h⟩)
  have present : fingerprint (publicOf s) x ∈ rows.eraseDups := List.mem_eraseDups.mpr (rowMem _ x)
  have index := List.idxOf_lt_length_of_mem present
  change rows.eraseDups.idxOf _ + 1 ≤ k
  simp only [List.length_ofFn] at count
  omega

private theorem rankEq {a k c : Nat} (s : LatentSource a k c) (x y : Fin a) :
    f3Rank (publicOf s) x = f3Rank (publicOf s) y ↔ s.group x = s.group y := by
  let p := publicOf s
  let classes := (List.ofFn (fingerprint p)).eraseDups
  have entry (i : Fin a) : classes[classes.idxOf (fingerprint p i)]? = some (fingerprint p i) := by
    have bound := List.idxOf_lt_length_of_mem (List.mem_eraseDups.mpr (rowMem p i))
    rw [List.getElem?_eq_getElem bound, List.getElem_idxOf]
  have discovery : fingerprint p x = fingerprint p y ↔ s.group x = s.group y :=
    f3SourceDiscovery a k c s x y
  constructor
  · intro equal
    have sameIndex : classes.idxOf (fingerprint p x) = classes.idxOf (fingerprint p y) :=
      Nat.add_right_cancel equal
    apply discovery.mp
    exact Option.some.inj ((entry x).symm.trans ((congrArg (fun i => classes[i]?) sameIndex).trans (entry y)))
  · intro equal
    change classes.idxOf (fingerprint p x) + 1 = classes.idxOf (fingerprint p y) + 1
    rw [discovery.mpr equal]

private def firstAction {a c : Nat} (p : PublicSource a c) (x : Fin a) : Fin a :=
  ⟨(List.ofFn (fingerprint p)).idxOf (fingerprint p x), by
    simpa using List.idxOf_lt_length_of_mem (rowMem p x)⟩

private theorem firstRow {a c : Nat} (p : PublicSource a c) (x : Fin a) :
    fingerprint p (firstAction p x) = fingerprint p x := by
  have index := List.idxOf_lt_length_of_mem (rowMem p x)
  unfold firstAction
  simpa only [List.getElem_ofFn] using List.getElem_idxOf index

private theorem firstSelected {a c : Nat} (p : PublicSource a c) (x : Fin a) :
    f3Representative p (firstAction p x) = true := by
  simp only [f3Representative, firstRow, decide_eq_true_eq]
  rfl

private theorem selectedUnique {a c : Nat} (p : PublicSource a c) {x y : Fin a}
    (xrep : f3Representative p x = true) (yrep : f3Representative p y = true)
    (same : fingerprint p x = fingerprint p y) : x = y := by
  simp only [f3Representative, decide_eq_true_eq] at xrep yrep
  exact Fin.ext (xrep.symm.trans ((congrArg (List.ofFn (fingerprint p)).idxOf same).trans yrep))

/-- In a changed class, precisely its representative can contribute a changed
bit to the physical action mask, even when many actions exhibit the effect. -/
private theorem classResponse {a k c : Nat} (s : LatentSource a k c) (w : MechanismWord k)
    (changed : Fin k) (rep : Fin a) (groupRep : s.group rep = changed)
    (selected : f3Representative (publicOf s) rep = true)
    (flip : ∀ i, w i = if i = changed then !s.oldEffect i else s.oldEffect i) (h : Nat) :
    let p := publicOf s
    let mask := f3Mask (f3Rank p) (f3Representative p) h
    (mechanismParity (actionEffects s w) mask ^^ mechanismParity p.oldResponse mask) =
      (f3Rank p rep).testBit h := by
  let p := publicOf s
  let mask := f3Mask (f3Rank p) (f3Representative p) h
  have away (x : Fin a) (other : x ≠ rep) :
      (actionEffects s w x && mask x) = (p.oldResponse x && mask x) := by
    by_cases changedX : s.group x = changed
    · have sameRow : fingerprint p x = fingerprint p rep :=
        (f3SourceDiscovery a k c s x rep).mpr (changedX.trans groupRep.symm)
      have inactive : f3Representative p x = false := by
        cases sel : f3Representative p x with
        | false => rfl
        | true => exact False.elim (other (selectedUnique p sel selected sameRow))
      simp [mask, f3Mask, inactive]
    · have unchanged : actionEffects s w x = p.oldResponse x := by
        simpa [actionEffects, p, publicOf, changedX] using flip (s.group x)
      rw [unchanged]
  have changedHere : actionEffects s w rep = !p.oldResponse rep := by
    simpa [actionEffects, p, publicOf, groupRep] using flip (s.group rep)
  change (mechanismParity (actionEffects s w) mask ^^ mechanismParity p.oldResponse mask) = _
  rw [f3ParityDifference _ _ _ rep away, changedHere]
  change ((!p.oldResponse rep && (f3Representative p rep && (f3Rank p rep).testBit h)) ^^
    (p.oldResponse rep && (f3Representative p rep && (f3Rank p rep).testBit h))) = _
  rw [selected, Bool.true_and]
  cases p.oldResponse rep <;> cases (f3Rank p rep).testBit h <;> rfl

theorem f3WarmTransfer : F3WarmTransferTarget := by
  intro a k c budget capacity
  refine ⟨f3Learner budget, ?_⟩
  intro s w promise
  let p := publicOf s
  have bounded (x : Fin a) : f3Rank p x < 2 ^ budget :=
    Nat.lt_of_lt_of_le (Nat.lt_succ_of_le (rankBound s x)) capacity
  rcases promise with rfl | ⟨changed, flip⟩
  · apply f3SyndromeCorrect _ _ _ _ 0 bounded (Nat.two_pow_pos _)
    · intro x
      simp [f3Rank, actionEffects, publicOf]
    · intro h
      change (mechanismParity p.oldResponse _ ^^ mechanismParity p.oldResponse _) = (0 : Nat).testBit h
      simp
  · obtain ⟨action, hit⟩ := s.onto changed
    let rep := firstAction p action
    have groupRep : s.group rep = changed :=
      ((f3SourceDiscovery a k c s rep action).mp (firstRow p action)).trans hit
    apply f3SyndromeCorrect _ _ _ _ (f3Rank p rep) bounded (bounded rep)
    · intro x
      change w (s.group x) = if f3Rank (publicOf s) x = f3Rank (publicOf s) rep
        then !s.oldEffect (s.group x) else s.oldEffect (s.group x)
      simpa only [rankEq, groupRep] using flip (s.group x)
    · exact classResponse s w changed rep groupRep (firstSelected p action) flip

end FullFrontier
