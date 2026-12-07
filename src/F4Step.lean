import F4Candidates
import F4Minimax
import F4Delivery

namespace F4Grounding

theorem replyCellSound : F4ReplyCellTarget := by
  intro W A S G inst m p q w hw
  let risk := fun r =>
    let cell := answerCell m (candidates m p) q r
    robustRisk m p.goal cell (bestAction m p.goal cell)
  have member : w ∈ answerCell m (candidates m p) q (m.reply w q) := by
    simp [answerCell, hw]
  refine ⟨member, Nat.le_trans ((minimaxAction m p.goal _).2.1 w member) ?_⟩
  have inTable : risk (m.reply w q) ∈ List.ofFn risk := List.mem_ofFn.mpr ⟨_, rfl⟩
  exact (maxFoldBounds id (List.ofFn risk) 0).2 _ inTable

theorem stepResources : F4UnconditionalResourceTarget := by
  intro W A S G inst m p b tape
  cases hc : choose m p b with
  | none =>
    simp only [runStep, hc]
    exact ⟨Nat.zero_le _, Nat.zero_le _, (minimaxAction m p.goal _).1⟩
  | some q =>
    have funded := ((offerOptimal m p b).1 q hc).2.1
    have priceBound (n : Nat) (hn : n ≤ p.eraseCap + 1) : n * m.queryPrice q ≤ b :=
      Nat.le_trans (Nat.mul_le_mul_right _ hn) funded
    cases hd : firstDelivery (tape q).1 (p.eraseCap + 1) with
    | none =>
      have hn := Nat.min_le_right (tape q).1.length (p.eraseCap + 1)
      simp only [runStep, hc, hd]
      exact ⟨priceBound _ hn, hn, (minimaxAction m p.goal _).1⟩
    | some n =>
      have hn := ((retryDelivery _ _).1 n hd).2
      simp only [runStep, hc, hd]
      exact ⟨priceBound _ hn, hn, (minimaxAction m p.goal _).1⟩

theorem stepCertified : F4StepTarget := by
  intro W A S G inst m p b w tape contract
  obtain ⟨inWorlds, cap, reliable⟩ := contract
  have member := (candidateExact m p w).2 ⟨inWorlds, cap⟩
  obtain ⟨budget, attempts, action⟩ := stepResources m p b tape
  refine ⟨budget, attempts, action, ?_⟩
  cases hc : choose m p b with
  | none =>
    simp only [runStep, hc, offerRisk, Nat.add_zero]
    exact (minimaxAction m p.goal _).2.1 w member
  | some q =>
    obtain ⟨available, correct⟩ := reliable q ((offerOptimal m p b).1 q hc).1
    obtain ⟨n, hd⟩ := (retryDelivery _ _).2 available
    have charged : n * m.queryPrice q ≤ reserve m p q :=
      Nat.mul_le_mul_right _ (((retryDelivery _ _).1 n hd).2)
    have certified := (replyCellSound m p q w member).2
    simp only [runStep, hc, hd, correct, offerRisk, checkRisk]
    rw [Nat.add_comm (reserve m p q)]
    exact Nat.add_le_add certified charged

end F4Grounding
