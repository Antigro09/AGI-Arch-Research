import F2StreamReach
import F2Lower

namespace F2OnlineSketch

open FrontierBlueprint FullFrontier

private def fixedWordStream {n : Nat} (ticks : Nat) (w : MechanismWord n) : FixedStream n ticks :=
  ⟨wordFacts ticks w, by simp [wordFacts]⟩

private theorem replay_fixedWordStream {n ticks : Nat} (enough : n ≤ ticks) (w : MechanismWord n) :
    replay (fixedWordStream ticks w).val = w :=
  (reachableWords n ticks enough w).2

/-- Restrict any offline compressor to the equal-clock canonical streams. A
collision supplies a single late coordinate where a shared guess cannot fit both words. -/
theorem commonGoalCollision : CommonGoalCollisionTarget := by
  intro n ticks bits enough short compress
  obtain ⟨u, v, same, distinct⟩ := word_collision short (fun w => compress (fixedWordStream ticks w))
  have different : ∃ g, u g ≠ v g := by
    apply Classical.byContradiction
    intro none
    exact distinct (funext fun g => Classical.byContradiction fun h => none ⟨g, h⟩)
  obtain ⟨g, disagree⟩ := different
  refine ⟨fixedWordStream ticks u, fixedWordStream ticks v, g, same, ?_⟩
  rw [replay_fixedWordStream enough, replay_fixedWordStream enough]
  refine ⟨disagree, ?_⟩
  intro guess
  by_cases hu : guess (compress (fixedWordStream ticks u)) g = u g
  · right
    rw [← same]
    exact fun hv => disagree (hu.symm.trans hv)
  · exact Or.inl hu

/-- A stream cap below the frontier would also cover every encoded word. The
word lower bound supplies a legal schedule against the same adaptive decoder. -/
theorem frontierLower : FrontierLowerTarget := by
  intro n ticks bits q e price penalty cap positive enough cheap compress decode
  obtain ⟨w, g, schedule, legal, fails⟩ :=
    f2LowerBound n bits q e price penalty cap positive cheap
      (fun w => compress (fixedWordStream ticks w)) decode
  refine ⟨fixedWordStream ticks w, g, schedule, legal, ?_⟩
  rw [replay_fixedWordStream enough]
  exact fails

end F2OnlineSketch
