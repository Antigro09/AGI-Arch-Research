import F2WordCode

namespace FullFrontier

open FrontierBlueprint

/-- Every consumed read is charged, including a read whose reply was erased. -/
private theorem invertRead {n price penalty cap : Nat} {w : MechanismWord n} {g : Fin n}
    {erased : Bool} {rest : List Bool} {k : Option (MechanismWord n) → RetryPlan n}
    (h : retryMeets w g price penalty cap (erased :: rest) (.read k)) :
    price ≤ cap ∧ retryMeets w g price penalty (cap - price) rest
      (k (if erased then none else some (maskedSurvivors w g))) := by
  obtain ⟨total, hrun, hcap⟩ := h
  cases branch : runRetry w g price penalty rest
      (k (if erased then none else some (maskedSurvivors w g))) with
  | none => simp [runRetry, branch] at hrun
  | some cost =>
    simp [runRetry, branch] at hrun
    exact ⟨by omega, cost, branch, by omega⟩

private theorem commitCorrect {n price penalty cap : Nat} {w : MechanismWord n}
    {g : Fin n} {s : List Bool} {b : Bool} (hlt : cap < penalty)
    (h : retryMeets w g price penalty cap s (.commit b)) : b = w g := by
  by_cases hb : b = w g
  · exact hb
  · obtain ⟨cost, run, bound⟩ := h
    simp [runRetry, hb] at run
    omega

/-- When the schedule exposes identical replies, every adaptive read follows
    a common continuation. A commit cannot be correct in both worlds. -/
private theorem incompatibleReplies {n price penalty : Nat} {u v : MechanismWord n}
    {g : Fin n} (different : u g ≠ v g) (s : List Bool)
    (aligned : ∀ erased ∈ s, erased = true ∨ maskedSurvivors u g = maskedSurvivors v g)
    (p : RetryPlan n) {cap : Nat} (hlt : cap < penalty)
    (hu : retryMeets u g price penalty cap s p)
    (hv : retryMeets v g price penalty cap s p) : False := by
  induction s generalizing p cap with
  | nil =>
    cases p with
    | commit b => exact different ((commitCorrect hlt hu).symm.trans (commitCorrect hlt hv))
    | read k => simp [retryMeets, runRetry] at hu
  | cons erased rest ih =>
    cases p with
    | commit b => exact different ((commitCorrect hlt hu).symm.trans (commitCorrect hlt hv))
    | read k =>
      have a := (invertRead hu).2
      have b := (invertRead hv).2
      have same : (if erased then none else some (maskedSurvivors u g)) =
          (if erased then none else some (maskedSurvivors v g)) := by
        rcases aligned erased (by simp) with h | h <;> simp [h]
      rw [← same] at b
      exact ih (fun flag mem => aligned flag (List.mem_cons_of_mem _ mem)) _ (by omega) a b

/-- On a common prefix of m erasures, a low-penalty policy that succeeds in
    both worlds must pay for all m erasures and at least one more read. -/
private theorem mustPayAfterErasures {n price penalty : Nat} {u v : MechanismWord n}
    {g : Fin n} (different : u g ≠ v g) (m : Nat) (tail : List Bool) (p : RetryPlan n)
    {cap : Nat} (hlt : cap < penalty)
    (hu : retryMeets u g price penalty cap (List.replicate m true ++ tail) p)
    (hv : retryMeets v g price penalty cap (List.replicate m true ++ tail) p) :
    (m + 1) * price ≤ cap := by
  induction m generalizing p cap with
  | zero =>
    simp only [List.replicate_zero, List.nil_append] at hu hv
    cases p with
    | commit b => exact False.elim (different ((commitCorrect hlt hu).symm.trans (commitCorrect hlt hv)))
    | read k =>
      cases tail with
      | nil => simp [retryMeets, runRetry] at hu
      | cons flag rest => simpa using (invertRead hu).1
  | succ m ih =>
    simp only [List.replicate_succ, List.cons_append] at hu hv
    cases p with
    | commit b => exact False.elim (different ((commitCorrect hlt hu).symm.trans (commitCorrect hlt hv)))
    | read k =>
      have ⟨paid, a⟩ := invertRead hu
      have b := (invertRead hv).2
      simp only [ite_true] at a b
      have lower := ih (k none) (by omega) a b
      rw [Nat.succ_mul]
      omega

/-- Every cap strictly below the frozen frontier fails for some legal schedule,
    world, and goal, including for contingent decoders that can stop early. -/
theorem f2LowerBound : F2LowerBoundTarget := by
  intro n bits q e price penalty cap hn hcap encode decode
  by_cases fits : n ≤ bits
  · simp [frontierValue, fits] at hcap
  have short : bits < n := by omega
  apply Classical.byContradiction
  intro hnone
  have meets (w : MechanismWord n) (g : Fin n) (s : List Bool) (leg : allowedErasures q e s) :
      retryMeets w g price penalty cap s (decode (encode w) g) :=
    Classical.byContradiction fun h => hnone ⟨w, g, s, leg, h⟩
  by_cases emptyCode : bits = 0
  · subst bits
    simp [frontierValue, fits] at hcap
    let g : Fin n := ⟨0, hn⟩
    let u : MechanismWord n := fun _ => false
    let v : MechanismWord n := fun i => decide (i = g)
    have diff : u g ≠ v g := by simp [u, v]
    have code : encode u = encode v := by
      apply Fin.ext
      have hu : (encode u).val < 1 := (encode u).isLt
      have hv : (encode v).val < 1 := (encode v).isLt
      omega
    have masked : maskedSurvivors u g = maskedSurvivors v g := by
      funext i
      by_cases eq : i = g <;> simp [maskedSurvivors, u, v, eq]
    have legal : allowedErasures q e (List.replicate q false) := by simp [allowedErasures]
    have hv := meets v g _ legal
    rw [← code] at hv
    exact incompatibleReplies diff _ (fun _ _ => Or.inr masked) _ hcap (meets u g _ legal) hv
  · obtain ⟨u, v, code, distinct⟩ := word_collision short encode
    have coord : ∃ g, u g ≠ v g := by
      apply Classical.byContradiction
      intro none
      exact distinct (funext fun g => Classical.byContradiction fun h => none ⟨g, h⟩)
    obtain ⟨g, diff⟩ := coord
    by_cases allErase : q ≤ e
    · simp [frontierValue, fits, allErase] at hcap
      have legal : allowedErasures q e (List.replicate q true) := by simp [allowedErasures, allErase]
      have hv := meets v g _ legal
      rw [← code] at hv
      exact incompatibleReplies diff _ (fun _ mem => Or.inl (List.eq_of_mem_replicate mem))
        _ hcap (meets u g _ legal) hv
    · simp [frontierValue, fits, allErase, emptyCode] at hcap
      let tail := List.replicate (q - e) false
      have legal : allowedErasures q e (List.replicate e true ++ tail) := by
        simp [allowedErasures, tail]
        omega
      have hv := meets v g _ legal
      rw [← code] at hv
      have low := Nat.lt_of_lt_of_le hcap (Nat.min_le_left _ _)
      have cheap := Nat.lt_of_lt_of_le hcap (Nat.min_le_right _ _)
      exact (Nat.not_le_of_gt cheap) (mustPayAfterErasures diff e tail _ low (meets u g _ legal) hv)

end FullFrontier
