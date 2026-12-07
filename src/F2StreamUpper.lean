import F2StreamCodec
import F2StreamInvariant

namespace F2OnlineSketch

open FrontierBlueprint FullFrontier

private theorem fullDecoder {n bits : Nat} (world : MechanismWord n) (full : n ≤ bits)
    (q e price penalty : Nat) (g : Fin n) :
    f2Decode bits q e price penalty (f2Encode bits world) g = .commit (world g) := by
  simp only [f2Decode, ite_eq_left full, f2Encode, dite_eq_left full]
  have recover : (⟨(packWord world).val % 2 ^ n, Nat.mod_lt _ (Nat.pow_pos (by decide))⟩ :
      Fin (2 ^ n)) = packWord world := Fin.ext (Nat.mod_eq_of_lt (packWord world).isLt)
  change RetryPlan.commit (unpackWord ⟨(packWord world).val % 2 ^ n, _⟩ g) = .commit (world g)
  rw [recover, unpack_packWord]

private theorem shortParity {n bits : Nat} (world : MechanismWord n) (short : ¬ n ≤ bits)
    (nonempty : bits ≠ 0) : ((f2Encode bits world).val == 1) = f2Parity world := by
  cases parity : f2Parity world <;> simp [f2Encode, short, nonempty, parity]

/-- The first surviving reply fixes the same read count at every price and penalty.
Each prior erasure adds exactly one paid attempt. -/
private theorem readsToSurvivor {n : Nat} (world : MechanismWord n) (g : Fin n)
    (schedule : List Bool) (e : Nat) (erasures : (schedule.filter id).length ≤ e)
    (survivor : e < schedule.length) :
    ∃ reads, reads ≤ e + 1 ∧ ∀ price penalty,
      runRetry world g price penalty schedule (f2PaidRetry (f2Parity world) (e + 1)) =
        some (reads * price) := by
  induction schedule generalizing e with
  | nil => simp at survivor
  | cons erased rest ih =>
    cases erased with
    | false =>
      refine ⟨1, by omega, ?_⟩
      intro price penalty
      simp [f2PaidRetry, runRetry, f2Parity_recover]
    | true =>
      simp at erasures survivor
      cases e with
      | zero => omega
      | succ e =>
        obtain ⟨reads, bound, exactCost⟩ := ih e (by omega) (by omega)
        refine ⟨reads + 1, by omega, ?_⟩
        intro price penalty
        change (runRetry world g price penalty rest (f2PaidRetry (f2Parity world) (e + 1))).map
          (· + price) = some ((reads + 1) * price)
        rw [exactCost, Nat.succ_mul]
        rfl

private theorem concreteUpper {n : Nat} (bits q e price penalty : Nat)
    (world : MechanismWord n) (g : Fin n) (schedule : List Bool)
    (allowed : allowedErasures q e schedule) :
    retryMeets world g price penalty (frontierValue n bits q e price penalty) schedule
      (f2Decode bits q e price penalty (f2Encode bits world) g) := by
  by_cases full : n ≤ bits
  · rw [fullDecoder world full]
    exact ⟨0, by simp [runRetry], Nat.zero_le _⟩
  have blind : retryMeets world g price penalty penalty schedule (.commit false) := by
    refine ⟨if false = world g then 0 else penalty, by simp [runRetry], ?_⟩
    split <;> omega
  by_cases unavailable : bits = 0 ∨ q ≤ e
  · simpa [f2Decode, full, unavailable, frontierValue] using blind
  by_cases expensive : penalty ≤ (e + 1) * price
  · simpa [f2Decode, full, unavailable, expensive, frontierValue, Nat.min_eq_left] using blind
  have nonempty : bits ≠ 0 := fun h => unavailable (.inl h)
  have survivor : e < schedule.length := by rw [allowed.1]; omega
  obtain ⟨reads, bound, exactCost⟩ := readsToSurvivor world g schedule e allowed.2 survivor
  simp only [f2Decode, ite_eq_right full, ite_eq_right unavailable, ite_eq_right expensive, shortParity world full nonempty,
    frontierValue, Nat.min_eq_right (Nat.le_of_lt (Nat.lt_of_not_ge expensive))]
  exact ⟨_, exactCost price penalty, Nat.mul_le_mul_right price bound⟩

private theorem concreteRecovery {n : Nat} (bits q e : Nat)
    (world : MechanismWord n) (g : Fin n) (schedule : List Bool)
    (regime : n ≤ bits ∨ (0 < bits ∧ e < q)) (allowed : allowedErasures q e schedule) :
    let plan := exactPlan bits q e (f2Encode bits world) g
    runRetry world g 0 1 schedule plan = some 0 ∧
      ∃ reads, runRetry world g 1 0 schedule plan = some reads ∧
        reads ≤ (if n ≤ bits then 0 else e + 1) := by
  by_cases full : n ≤ bits
  · simp [exactPlan, full, fullDecoder world full, runRetry]
  · obtain ⟨nonempty, enough⟩ := regime.resolve_left full
    have survivor : e < schedule.length := by simpa [allowed.1] using enough
    obtain ⟨reads, bound, exactCost⟩ := readsToSurvivor world g schedule e allowed.2 survivor
    simp only [exactPlan, ite_eq_right full, shortParity world full (Nat.ne_of_gt nonempty)]
    exact ⟨by simpa using exactCost 0 1, reads, by simpa using exactCost 1 0, bound⟩

theorem frontierUpper : FrontierUpperTarget := by
  intro n ticks bits q e price penalty facts g schedule allowed
  refine ⟨run bits facts.val, ((nativeCodec bits).1 _).2, ?_⟩
  rw [streamingCode n bits facts.val]
  exact concreteUpper bits q e price penalty (replay facts.val) g schedule allowed

theorem exactRecovery : ExactRecoveryTarget := by
  intro n ticks bits q e facts regime g schedule allowed
  refine ⟨run bits facts.val, ((nativeCodec bits).1 _).2, ?_⟩
  rw [streamingCode n bits facts.val]
  exact concreteRecovery bits q e (replay facts.val) g schedule regime allowed

end F2OnlineSketch
