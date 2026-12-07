import Target

namespace FullFrontier

open FrontierBlueprint

/-- Suffix in chronological order. -/
private def recent (width : Nat) (xs : List α) : List α :=
  (xs.reverse.take width).reverse

private theorem recent_push (width : Nat) (xs : List α) (x : α) :
    recent width (recent width xs ++ [x]) = recent width (xs ++ [x]) := by
  cases width <;> simp [recent, List.take_take]

private theorem recent_length (width : Nat) (xs : List α) :
    (recent width xs).length = min width xs.length := by simp [recent]

private def canonical (width : Nat) (xs : List (Option Bool)) : WindowAdapter :=
  let votes := recent width xs
  ⟨votes, if votes.length = width then majority votes else false⟩

private theorem canonical_push (width : Nat) (xs : List (Option Bool)) (x : Option Bool) :
    adapterStep width (canonical width xs) (some x) = canonical width (xs ++ [x]) := by
  change WindowAdapter.mk (recent width (recent width xs ++ [x]))
    (if (recent width (recent width xs ++ [x])).length = width then
      majority (recent width (recent width xs ++ [x])) else (canonical width xs).weight) = _
  rw [recent_push]
  by_cases full : (recent width (xs ++ [x])).length = width
  · simp [canonical, full]
  · have prior : (recent width xs).length ≠ width := by
      simp only [recent_length, List.length_append, List.length_cons, List.length_nil] at *
      omega
    simp [canonical, full, prior]

private def elapsed (stride delay t : Nat) (report : Nat → Option Bool) :
    List (Option Bool) :=
  ((List.range (t - delay)).filter fun i => i % stride == 0).map report

private theorem stream_succ (stride delay width t : Nat) (report : Nat → Option Bool) :
    streamAdapter stride delay width (t+1) report =
      adapterStep width (streamAdapter stride delay width t report)
        (arrivedAt stride delay report (t+1)) := by
  unfold streamAdapter
  rw [List.range_succ (n := t+1)]
  simp

/-- Canonicalize against every publicly elapsed report, including an offered
    packet whose recorded value is missing. Closed slots append no packet. -/
private theorem stream_canonical (stride delay width : Nat) (hw : 0 < width)
    (report : Nat → Option Bool) (t : Nat) :
    streamAdapter stride delay width t report = canonical width (elapsed stride delay t report) := by
  induction t with
  | zero => simp [streamAdapter, elapsed, arrivedAt, adapterStep, adapterZero, canonical, recent,
                    (Nat.ne_of_gt hw).symm]
  | succ t ih =>
    rw [stream_succ, ih]
    by_cases tick : delay < t + 1
    · have next : t + 1 - delay = (t - delay) + 1 := by omega
      by_cases paid : (t - delay) % stride = 0
      · simp [arrivedAt, tick, paid, elapsed, next, List.range_succ (n := t - delay),
            canonical_push]
      · simp [arrivedAt, tick, paid, elapsed, next, List.range_succ (n := t - delay),
            adapterStep]
    · have unchanged : t + 1 - delay = t - delay := by omega
      simp [arrivedAt, tick, adapterStep, elapsed, unchanged]

theorem f1CausalStreaming : F1CausalStreamingTarget := by
  intro stride delay width t report _ hw
  dsimp only
  rw [stream_canonical stride delay width hw report t]
  have hv : recent width (elapsed stride delay t report) =
      (reportSlots stride delay width t).map report := by
    simp [elapsed, reportSlots, recent]
  have bound : (recent width (elapsed stride delay t report)).length ≤ width := by
    rw [recent_length]
    exact Nat.min_le_left _ _
  refine ⟨hv, bound, ?_⟩
  simp [canonical, inferredBit, hv]

theorem f1StreamCheckpoint : F1StreamCheckpointTarget := by
  intro width before after
  simp

private theorem write_log_untouched {n : Nat} (k : Fin n) (log : List (Fin n × Bool))
    (w : MechanismWord n) (h : ∀ e ∈ log, k ≠ e.1) :
    applyWriteLog w log k = w k := by
  induction log generalizing w with
  | nil => rfl
  | cons head tail ih =>
    have miss := h head (by simp)
    have remains : ∀ e ∈ tail, k ≠ e.1 := fun e he => h e (by simp [he])
    change applyWriteLog (writeWeight w head.1 head.2) tail k = w k
    rw [ih _ remains]
    simp [writeWeight, miss]

theorem f1CheckpointRetention : F1CheckpointRetentionTarget := by
  intro n w before after
  have joined : applyWriteLog (applyWriteLog w before) after =
      applyWriteLog w (before ++ after) := by simp [applyWriteLog]
  refine ⟨congrArg List.ofFn joined, ?_, ?_⟩
  · intro k untouched
    rw [joined, write_log_untouched k _ _ untouched]
  · intro k b different
    simp only [applyWriteLog, List.foldl_cons, List.foldl_nil, writeWeight]
    cases b <;> cases h : w k <;> simp_all [signedWeight]

theorem f1ActualLearning : F1ActualLearningTarget := by
  have inferred : inferredBit 1 0 1 1 (fun _ => some true) = true := by decide
  refine ⟨inferred, ?_⟩
  intro w h
  dsimp only
  rw [inferred]
  simp [writeWeight, h, signedWeight]

end FullFrontier
