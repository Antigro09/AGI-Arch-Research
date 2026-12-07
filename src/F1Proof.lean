import F1Regret
import F1Stream
import F1Noise

namespace FullFrontier

/-- The scheduled streaming learner satisfies the full F1 contract. The paid
    bound uses honest arrived windows; the finite-law statement accounts for
    the mass of traces on which that assumption fails. -/
theorem f1FullModel : F1FullModelTarget :=
  ⟨f1_windowFresh, f1_stableWindow, f1_paidRegret, f1CheckpointRetention,
   f1ActualLearning, f1_indistinguishableFeedbackLower, f1CausalStreaming,
   f1StreamCheckpoint, f1_finiteNoiseLift, f1_squareRootRegime⟩

end FullFrontier
