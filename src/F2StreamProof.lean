import F2StreamContinue
import F2StreamUpper
import F2StreamLower

namespace F2OnlineSketch

/-- All nine streaming obligations for the actual checkpoint and paid decoder. -/
theorem onlineSketch : OnlineSketchTarget :=
  ⟨causalFold, nativeCodec, continuedLearning, streamingCode, frontierUpper, exactRecovery,
   reachableWords, commonGoalCollision, frontierLower⟩

end F2OnlineSketch
