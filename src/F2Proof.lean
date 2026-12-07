import F2Upper
import F2Lower

namespace FullFrontier

/-- The three resource regimes give the exact worst-case price plus loss
    for deterministic checkpoints and adaptive decoders in the masked channel. -/
theorem f2FullModel : F2FullModelTarget :=
  ⟨f2NoTargetLeak, f2Achievability, f2LowerBound⟩

end FullFrontier
