import F1Windows

namespace FullFrontier

open FrontierBlueprint F1Window

private theorem sum_indicator (n : Nat) (p : Nat → Bool) :
    sumBefore n (fun i => if p i then 1 else 0) = ((List.range n).filter p).length := by
  induction n with
  | zero => rfl
  | succ n ih =>
    rw [sumBefore, ih, List.range_succ, List.filter_append, List.length_append]
    cases h : p n <;> simp [h]

private def edge (labels : List Bool) : Nat → Nat
  | 0 => 0
  | i + 1 => if labels.getD i false = labels.getD (i + 1) false then 0 else 1

private theorem shift_sum (n : Nat) (f : Nat → Nat) :
    sumBefore (n + 1) f = f 0 + sumBefore n (fun i => f (i + 1)) := by
  induction n with
  | zero => simp [sumBefore]
  | succ n ih => simp only [sumBefore] at ih ⊢; omega

private theorem sum_edges_tail (a : Bool) (xs : List Bool) :
    sumBefore xs.length (fun i => edge (a :: xs) (i + 1)) = switches (a :: xs) := by
  induction xs generalizing a with
  | nil => rfl
  | cons b xs ih =>
    rw [List.length_cons, shift_sum, switches]
    change (if a = b then 0 else 1) + sumBefore xs.length (fun i => edge (b :: xs) (i+1)) = _
    rw [ih]

private theorem sum_edges (labels : List Bool) :
    sumBefore labels.length (edge labels) = switches labels := by
  cases labels with
  | nil => rfl
  | cons a xs => rw [List.length_cons, shift_sum, edge, Nat.zero_add, sum_edges_tail]

private theorem purchases_le (stride t : Nat) (hs : 0 < stride) :
    purchases stride t ≤ t / stride + 1 := by
  cases t with
  | zero => simp [purchases]
  | succ n =>
    simp only [purchases, scheduledPrefix_eq stride n hs, List.length_map, List.length_range]
    exact Nat.add_le_add_right (Nat.div_le_div_right (by omega)) _

/-- Each unstable, incorrect round after warmup lies in the forward window of a real switch. -/
theorem paidRegret_of_windows (fresh : F1WindowFreshTarget) (stable : F1StableWindowTarget) :
    F1PaidRegretTarget := by
  intro s stride delay width t price hs hw ht honest
  let span := delay + stride * width + 1
  let err := fun i => inferredBit stride delay width i s.report != s.truth.getD i false
  let segment := s.truth.take t
  have plen : segment.length = t := by simp [segment, Nat.min_eq_left ht]
  have agrees (i : Nat) (hi : i < t) : segment.getD i false = s.truth.getD i false := by
    simp [segment, List.getD_eq_getElem?_getD, List.getElem?_take_of_lt hi]
  have cover (i : Nat) (hit : i < t) (late : span ≤ i)
      (bad : (if err i then 1 else 0 : Nat) ≠ 0) :
      ∃ j, j ≤ i ∧ i < j + span ∧ edge segment j ≠ 0 := by
    have hlate : delay + stride * width < i := by dsimp [span] at late; omega
    have full := reportSlots_full (width := width) hs hlate
    have wrong : inferredBit stride delay width i s.report ≠ s.truth.getD i false := by
      intro eqn
      simp [err, eqn] at bad
    apply Classical.byContradiction
    intro none
    apply wrong
    apply stable s stride delay width i hw honest (by omega) full
    intro k hk
    have limits := fresh stride delay width i k hs hw hlate hk
    apply eq_of_no_adjacent_switch (fun j => s.truth.getD j false) k i (by omega)
    intro j hkj hji
    by_cases eqn : s.truth.getD (j-1) false = s.truth.getD j false
    · exact eqn
    · exfalso
      apply none
      refine ⟨j, hji, ?_, ?_⟩
      · dsimp [span]; omega
      · cases j with
        | zero => omega
        | succ j =>
          simp only [Nat.add_one_sub_one] at eqn
          simp only [edge, agrees j (by omega), agrees (j+1) (by omega), ite_eq_right eqn]
          decide
  have h := F1Window.bound t span (fun i => if err i then 1 else 0) (edge segment)
    (fun _ _ => by split <;> omega) cover
  rw [sum_indicator, ← plen, sum_edges, plen] at h
  exact Nat.add_le_add h (Nat.mul_le_mul_left price (purchases_le stride t hs))

theorem squareRoot_of_paid (paid : F1PaidRegretTarget) : F1SquareRootRegimeTarget := by
  intro s m delay width price hm hw hlen honest
  have h := paid s m delay width (m*m) price hm hw hlen honest
  rw [Nat.mul_div_cancel_left m hm] at h
  let a := switches (s.truth.take (m*m)) + 1
  have factor : delay + m * width + 1 ≤ (delay + width + 1) * (m + 1) := by
    simp [Nat.add_mul, Nat.mul_add, Nat.mul_comm m width]
    omega
  apply Nat.le_trans h
  calc
    _ ≤ ((delay + width + 1) * (m + 1)) * a + price * (m + 1) :=
      Nat.add_le_add_right (Nat.mul_le_mul_right _ factor) _
    _ = _ := by dsimp only [a]; simp only [Nat.add_mul]; ac_rfl

theorem f1_paidRegret : F1PaidRegretTarget := paidRegret_of_windows f1_windowFresh f1_stableWindow

theorem f1_squareRootRegime : F1SquareRootRegimeTarget := squareRoot_of_paid f1_paidRegret

end FullFrontier
