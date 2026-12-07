import F2OnlineSketch

namespace F2OnlineSketch

theorem causalFold : CausalFoldTarget := by
  intro n bits history left right
  simp [run, resume, List.foldl_append]

end F2OnlineSketch
