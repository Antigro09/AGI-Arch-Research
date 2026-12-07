import Target

namespace FrontierBlueprint

/-- The exact worst-case loss for each of the three checkpoint sizes. -/
theorem archiveParityFrontier : F2ArchiveParityFrontierTarget := by
  intro price penalty
  refine ⟨⟨archiveZeroBits_upper price penalty, archiveZeroBits_lower price penalty⟩,
    ⟨archiveOneBit_upper price penalty, archiveOneBit_lower price penalty⟩,
    ⟨archiveTwoBits_upper price penalty, ?_⟩⟩
  intro encode decode
  exact ⟨(false, false), false, Nat.zero_le _⟩

end FrontierBlueprint
