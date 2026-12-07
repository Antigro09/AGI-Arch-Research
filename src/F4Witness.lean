import F4Target

namespace F4Grounding

theorem passiveLower : F4PassiveLowerTarget := by
  intro W A S G inst m p u v gap hu hv separated policy allowed
  rcases separated (policy p) allowed with costly | costly
  · exact ⟨u, hu, costly⟩
  · exact ⟨v, hv, costly⟩

theorem strictWitness : F4StrictWitnessTarget := by
  constructor
  · intro ⟨lock, nuisance⟩ _
    constructor
    · refine ⟨?_, ?_, fun q _ => ⟨?_, rfl⟩⟩
      · cases lock <;> cases nuisance <;> decide
      · cases lock <;> cases nuisance <;> decide
      · simp [aliasPacket]
    · cases lock <;> cases nuisance <;> decide
  · decide

end F4Grounding
