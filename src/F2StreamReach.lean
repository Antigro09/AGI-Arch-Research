import F2OnlineSketch

namespace F2OnlineSketch

open FrontierBlueprint FullFrontier

private def wordTick {n : Nat} (word : MechanismWord n) (tick : Nat) : Fact n :=
  if h : tick < n then
    let i : Fin n := ⟨tick, h⟩
    if word i then some i else none
  else none

private theorem wordFacts_succ {n ticks : Nat} (word : MechanismWord n) :
    wordFacts (ticks + 1) word = wordFacts ticks word ++ [wordTick word ticks] := by
  exact List.ofFn_succ_last

private theorem replay_snoc {n : Nat} (xs : List (Fact n)) (x : Fact n) (g : Fin n) :
    replay (xs ++ [x]) g =
      (match x with
       | none => replay xs g
       | some i => if g = i then !(replay xs g) else replay xs g) := by
  cases x <;> simp [replay, List.foldl_append]

/-- At each prefix length, precisely the coordinates with an elapsed clock tick
have been set to the requested word. Later padding does not change them. -/
private theorem replay_wordFacts_coord {n : Nat} (word : MechanismWord n) (g : Fin n)
    (ticks : Nat) :
    replay (wordFacts ticks word) g = if g.val < ticks then word g else false := by
  induction ticks with
  | zero => simp [wordFacts, replay]
  | succ t ih =>
    rw [wordFacts_succ, replay_snoc]
    by_cases ht : t < n
    · let i : Fin n := ⟨t, ht⟩
      have tick : wordTick word t = (if word i then some i else none) := by
        simp [wordTick, ht, i]
      rw [tick]
      by_cases eq : g = i
      · subst g
        cases word i <;> simp [ih, i]
      · have ne : g.val ≠ t := fun h => eq (Fin.ext h)
        have older : g.val < t + 1 ↔ g.val < t := by omega
        cases word i <;> simp [eq, ih, older]
    · have old : g.val < t := Nat.lt_of_lt_of_le g.isLt (by omega)
      have old' : g.val < t + 1 := by omega
      simp [wordTick, ht, ih, old, old']

theorem reachableWords : ReachableWordsTarget := by
  intro n ticks enough word
  refine ⟨by simp [wordFacts], ?_⟩
  funext g
  simpa [Nat.lt_of_lt_of_le g.isLt enough] using replay_wordFacts_coord word g ticks

end F2OnlineSketch
