import F3Warm
import F3Lower

namespace FullFrontier

/-- Learned public fingerprint classes, their source cost and the matching
warm and cold decision-tree bounds for the frozen mechanism family. -/
theorem f3FullModel : F3FullModelTarget :=
  ⟨f3SourceBudget, f3SourceDiscovery, f3WarmTransfer, f3WarmLower, f3ColdLower⟩

end FullFrontier
