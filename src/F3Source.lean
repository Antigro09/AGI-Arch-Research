import Target

namespace FullFrontier

theorem f3SourceBudget : F3SourceBudgetTarget := by
  intro a c
  simp only [sourceSchedule, List.length_flatten, List.map_ofFn, Function.comp_def,
    List.length_cons, List.length_ofFn]
  induction a with
  | zero => simp
  | succ a ih => simpa [List.ofFn_succ, Nat.succ_mul, Nat.add_comm] using ih

theorem f3SourceDiscovery : F3SourceDiscoveryTarget := by
  intro a k c s x y
  constructor
  · intro same
    apply s.separates
    funext j
    have response := congrArg (fun row : List Bool => row[j.val]?) same
    simpa [List.getElem?_ofFn, j.isLt, publicOf] using response
  · intro same
    simp [publicOf, same]

end FullFrontier
