import F4Target

namespace F4Grounding

theorem candidateExact : F4CandidateTarget := by
  intro W A S G inst m p w
  simp [candidates]

theorem duplicateInvariant : F4DuplicateTarget := by
  intro W A S G inst m epoch w reading rs
  simp [mismatch]

end F4Grounding
