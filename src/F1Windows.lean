import Target

namespace FullFrontier

/-- Schedule indices up to and including `n` are consecutive multiples of the stride. -/
theorem scheduledPrefix_eq (stride n : Nat) (_hs : 0 < stride) :
    ((List.range (n + 1)).filter fun i => i % stride == 0) =
      (List.range (n / stride + 1)).map (fun j => stride * j) := by
  induction n with
  | zero => simp
  | succ n ih =>
    rw [List.range_succ (n := n + 1), List.filter_append, ih]
    by_cases hit : (n + 1) % stride = 0
    · have div := Nat.succ_div_of_mod_eq_zero hit
      have last : stride * ((n + 1) / stride) = n + 1 := by
        simpa [hit] using Nat.mod_add_div (n + 1) stride
      rw [List.range_succ (n := (n + 1) / stride), List.map_append, List.map_singleton, last, div]
      simp [hit]
    · simp [hit, Nat.succ_div_of_mod_ne_zero hit]

/-- After warmup the chronological suffix always contains exactly `width` reports. -/
theorem reportSlots_full {stride delay width t : Nat} (hs : 0 < stride)
    (late : delay + stride * width < t) :
    (reportSlots stride delay width t).length = width := by
  obtain ⟨n, hn⟩ : ∃ n, t - delay = n + 1 := ⟨t - delay - 1, by omega⟩
  have hq : width ≤ n / stride := (Nat.le_div_iff_mul_le hs).2 (by
    rw [Nat.mul_comm]; omega)
  simp [reportSlots, hn, scheduledPrefix_eq stride n hs, List.length_take,
    Nat.min_eq_left (show width ≤ n / stride + 1 by omega)]


/-- A retained slot is precisely a scheduled multiple in the last `width` quotient indices. -/
theorem mem_reportSlots_succ_iff {stride delay width t n i : Nat} (hs : 0 < stride)
    (hn : t - delay = n + 1) :
    i ∈ reportSlots stride delay width t ↔ ∃ k,
      n / stride + 1 - width ≤ k ∧ k ≤ n / stride ∧ stride * k = i := by
  simp only [reportSlots, hn, scheduledPrefix_eq stride n hs, List.reverse_take,
    List.reverse_reverse, List.length_reverse, List.length_map, List.length_range,
    List.mem_drop_iff_getElem, List.getElem_map, List.getElem_range]
  constructor
  · rintro ⟨j, hj, rfl⟩
    exact ⟨_, by omega, by omega, rfl⟩
  · rintro ⟨k, hlo, hhi, rfl⟩
    refine ⟨k - (n / stride + 1 - width), by omega, ?_⟩
    congr 1
    omega

theorem f1_windowFresh : F1WindowFreshTarget := by
  intro stride delay width t i hs _hw late mem
  obtain ⟨n, hn⟩ : ∃ n, t - delay = n + 1 := ⟨t - delay - 1, by omega⟩
  obtain ⟨k, lo, hi, rfl⟩ := (mem_reportSlots_succ_iff hs hn).mp mem
  have decomp := Nat.mod_add_div n stride
  have rem := Nat.mod_lt n hs
  have before := Nat.mul_le_mul_left stride hi
  have after := Nat.mul_le_mul_left stride
    (show n / stride + 1 ≤ k + width by omega)
  simp only [Nat.mul_add, Nat.mul_one] at after
  constructor <;> omega

/-- Strictly fewer than half wrong or missing reports determine the strict-majority decoder. -/
private theorem majority_of_few_bad (votes : List (Option Bool)) (b : Bool)
    (few : 2 * (votes.filter (· != some b)).length < votes.length) : majority votes = b := by
  have counts :
      (votes.filter (· == some true)).length + (votes.filter (· != some true)).length =
        votes.length ∧
      (votes.filter (· == some true)).length ≤ (votes.filter (· != some false)).length := by
    clear few
    induction votes with
    | nil => simp
    | cons v vs ih =>
      cases v with
      | none => simp at *; omega
      | some a => cases a <;> simp at * <;> omega
  cases b <;> unfold majority <;> simp only [decide_eq_false_iff_not, decide_eq_true_eq] <;> omega

theorem f1_stableWindow : F1StableWindowTarget := by
  intro s stride delay width t _hw honest before slots full stable
  have few := honest t before full
  have agree :
      slots.filter (fun i => s.report i != some (s.truth.getD i false)) =
      slots.filter (fun i => s.report i != some (s.truth.getD t false)) := by
    apply List.filter_congr
    intro i hi
    rw [stable i hi]
  change 2 * (slots.filter (fun i => s.report i != some (s.truth.getD i false))).length < width at few
  rw [agree] at few
  change (if slots.length = width then majority (slots.map s.report) else false) = _
  simp only [full, ite_true]
  apply majority_of_few_bad
  simpa [List.filter_map, Function.comp_def, full] using few

end FullFrontier
