import F2StreamCausal
import F2StreamCodec

namespace F2OnlineSketch

theorem continuedLearning : ContinuedLearningTarget := by
  intro n bits history suffix
  unfold checkpoint
  rw [((nativeCodec bits).1 (run bits history)).2,
    (causalFold n bits history suffix []).2.2]
  rfl

end F2OnlineSketch
