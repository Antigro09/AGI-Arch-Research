import F2WordCode

namespace FullFrontier

open FrontierBlueprint

private abbrev ParityTree (n : Nat) :=
  ProbeTree (MechanismWord n) Bool Unit (MechanismWord n)

/-- The possible decisions reached by the available fuel. Repeated decisions
at different leaves are allowed. An unfinished probe contributes no decision. -/
private def terminalWords {n : Nat} : Nat → ParityTree n → List (MechanismWord n)
  | _, .commit decision => [decision ()]
  | 0, .probe _ _ => []
  | fuel + 1, .probe _ next =>
    terminalWords fuel (next false) ++ terminalWords fuel (next true)

private theorem terminalCount {n : Nat} (fuel : Nat) (tree : ParityTree n) :
    (terminalWords fuel tree).length ≤ 2 ^ fuel := by
  induction fuel generalizing tree with
  | zero => cases tree <;> simp [terminalWords]
  | succ fuel ih =>
    cases tree with
    | commit decision => exact Nat.two_pow_pos (fuel + 1)
    | probe q next =>
      simp only [terminalWords, List.length_append, Nat.pow_succ]
      have left := ih (next false)
      have right := ih (next true)
      omega

private theorem exactAtTerminal {n : Nat} (w : MechanismWord n) (fuel : Nat) (tree : ParityTree n)
    (succeeds : runProbe (parityMechanismProblem n) w () fuel tree = some 0) :
    w ∈ terminalWords fuel tree := by
  have atCommit (d : Unit → MechanismWord n)
      (correct : (parityMechanismProblem n).regret w () (d ()) = 0) : w = d () := by
    change (if List.ofFn w = List.ofFn (d ()) then 0 else 1) = 0 at correct
    split at correct
    · rename_i equal
      funext i
      simpa [List.getElem?_ofFn, i.isLt] using congrArg (fun l : List Bool => l[i.val]?) equal
    · contradiction
  induction fuel generalizing tree with
  | zero =>
    cases tree with
    | commit d => exact List.mem_singleton.mpr (atCommit d (Option.some.inj succeeds))
    | probe q next => contradiction
  | succ fuel ih =>
    cases tree with
    | commit d => exact List.mem_singleton.mpr (atCommit d (Option.some.inj succeeds))
    | probe q next =>
      cases ans : mechanismParity w q
      · apply List.mem_append_left
        apply ih
        simpa [runProbe, ans, parityMechanismProblem] using succeeds
      · apply List.mem_append_right
        apply ih
        simpa [runProbe, ans, parityMechanismProblem] using succeeds

/-- Every distinct word in an indexed family that the tree recovers exactly
must occur among its at most 2^budget terminal decisions. -/
theorem binaryTreeExactBound {n count : Nat} (budget : Nat)
    (tree : ProbeTree (MechanismWord n) Bool Unit (MechanismWord n))
    (worlds : Fin count → MechanismWord n) (distinct : Function.Injective worlds)
    (allExact : ∀ i, runProbe (parityMechanismProblem n) (worlds i) () budget tree = some 0) :
    count ≤ 2 ^ budget := by
  have nodup := nodup_map_of_injective distinct (List.nodup_finRange count)
  have covered := nodup.length_le_of_subset (l₂ := terminalWords budget tree) (by
    intro w mem
    obtain ⟨i, _, rfl⟩ := List.mem_map.mp mem
    exact exactAtTerminal _ _ _ (allExact i))
  simpa using Nat.le_trans covered (terminalCount budget tree)

theorem f3SparseCold (n budget : Nat) (short : budget < n)
    (cold : ProbeTree (MechanismWord n) Bool Unit (MechanismWord n)) :
    ∃ w : MechanismWord n, runProbe (parityMechanismProblem n) w () budget cold ≠ some 0 := by
  apply Classical.byContradiction
  intro noFailure
  have allExact (i : Fin (2 ^ n)) :
      runProbe (parityMechanismProblem n) (unpackWord i) () budget cold = some 0 :=
    Classical.byContradiction fun h => noFailure ⟨_, h⟩
  have bound := binaryTreeExactBound budget cold unpackWord unpackWord_injective allExact
  exact (Nat.not_le_of_gt (Nat.pow_lt_pow_right (by decide : 1 < 2) short)) bound

end FullFrontier
