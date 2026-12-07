import F3SparseUpper
import F3TreeLower

namespace FullFrontier

open FrontierBlueprint

theorem f3SparseParityTransfer : F3SparseParityTransferTarget :=
  ⟨f3SparseWarm, f3SparseCold⟩

/-- For n = 2^(m+3)−1 coordinates, the warm learner succeeds in m+3
queries, and a cold learner can still fail when given one additional query. -/
theorem f3SparseGrowingGap (m : Nat) :
    let n := 2 ^ (m + 3) - 1
    m + 4 < n ∧
    (∃ warm : MechanismWord n → ProbeTree (MechanismWord n) Bool Unit (MechanismWord n),
      ∀ source target, withinOneChange source target →
        runProbe (parityMechanismProblem n) target () (m + 3) (warm source) = some 0) ∧
    (∀ cold : ProbeTree (MechanismWord n) Bool Unit (MechanismWord n),
      ∃ w, runProbe (parityMechanismProblem n) w () (m + 4) cold ≠ some 0) := by
  have grows : m + 6 ≤ 2 ^ (m + 3) := by
    induction m with
    | zero => decide
    | succ m ih =>
      change m + 1 + 6 ≤ 2 ^ ((m + 3) + 1)
      rw [Nat.pow_succ]
      omega
  exact ⟨by omega, f3SparseParityTransfer.1 _ _ (by omega),
    f3SparseParityTransfer.2 _ _ (by omega)⟩

end FullFrontier
