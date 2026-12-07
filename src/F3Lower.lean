import F3TreeLower

namespace FullFrontier

open FrontierBlueprint

/-- Every factor is represented by at least one action, so equality of all
action effects recovers the complete factor assignment. -/
theorem f3ActionEffectsInjective {a k c : Nat} (s : LatentSource a k c) :
    Function.Injective (actionEffects s) := by
  intro u v same
  funext i
  obtain ⟨x, hx⟩ := s.onto i
  simpa [actionEffects, hx] using congrFun same x

private def flipped {k : Nat} (old : MechanismWord k) (change : Fin k) : MechanismWord k :=
  fun i => if i = change then !old i else old i

private theorem flipped_ne_old {k : Nat} (old : MechanismWord k) (i : Fin k) :
    flipped old i ≠ old := by
  intro eq
  have h := congrFun eq i
  cases value : old i <;> simp [flipped, value] at h

private theorem flipped_injective {k : Nat} (old : MechanismWord k) :
    Function.Injective (flipped old) := by
  intro i j eq
  by_cases same : i = j
  · exact same
  · have h := congrFun eq i
    cases value : old i <;> simp [flipped, same, value] at h

/-- Index zero means no change. The successor of i means changing factor i. -/
private def sparseFamily {k : Nat} (old : MechanismWord k) :
    Fin (k+1) → MechanismWord k := Fin.cases old (flipped old)

private theorem sparseMember {k : Nat} (old : MechanismWord k) (i : Fin (k+1)) :
    withinOneChange old (sparseFamily old i) := by
  refine Fin.cases (Or.inl rfl) (fun j => ?_) i
  exact Or.inr ⟨j, fun _ => rfl⟩

private theorem sparseDistinct {k : Nat} (old : MechanismWord k) :
    Function.Injective (sparseFamily old) := by
  intro i
  refine Fin.cases ?_ (fun i => ?_) i
  · intro j
    refine Fin.cases (fun _ => rfl) (fun j h => ?_) j
    exact False.elim (flipped_ne_old old j h.symm)
  · intro j
    refine Fin.cases (fun h => ?_) (fun j h => ?_) j
    · exact False.elim (flipped_ne_old old i h)
    · exact congrArg Fin.succ (flipped_injective old h)

theorem f3WarmLower : F3WarmLowerTarget := by
  intro a k c budget s short tree
  apply Classical.byContradiction
  intro noFailure
  have allExact (i : Fin (k+1)) :
      runProbe (parityMechanismProblem a) (actionEffects s (sparseFamily s.oldEffect i))
        () budget tree = some 0 :=
    Classical.byContradiction fun fail => noFailure ⟨_, sparseMember _ i, fail⟩
  exact (Nat.not_le_of_gt short) (binaryTreeExactBound budget tree _
    ((f3ActionEffectsInjective s).comp (sparseDistinct _)) allExact)

theorem f3ColdLower : F3ColdLowerTarget := by
  intro a k c budget s short tree
  apply Classical.byContradiction
  intro noFailure
  have allExact (i : Fin (2^k)) :
      runProbe (parityMechanismProblem a) (actionEffects s (unpackWord i))
        () budget tree = some 0 :=
    Classical.byContradiction fun fail => noFailure ⟨_, fail⟩
  have bound := binaryTreeExactBound budget tree _
    ((f3ActionEffectsInjective s).comp unpackWord_injective) allExact
  exact (Nat.not_le_of_gt (Nat.pow_lt_pow_right (by decide : 1 < 2) short)) bound

end FullFrontier
