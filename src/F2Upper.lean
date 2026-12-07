import F2WordCode

namespace FullFrontier

open FrontierBlueprint

theorem f2NoTargetLeak : F2NoTargetLeakTarget := by
  intro n w v g h
  funext i
  by_cases hi : i = g <;> simp [maskedSurvivors, hi, h]

/-- One parity bit, taken over all coordinates before the goal is known. -/
def f2Parity : {n : Nat} → MechanismWord n → Bool
  | 0, _ => false
  | _ + 1, w => w 0 ^^ f2Parity (fun i => w i.succ)

private theorem xor_cancel_heads (x a b : Bool) :
    ((x ^^ a) ^^ (x ^^ b)) = (a ^^ b) := by
  cases x <;> cases a <;> cases b <;> rfl

theorem f2Parity_recover {n : Nat} (w : MechanismWord n) (g : Fin n) :
    (f2Parity w ^^ f2Parity (maskedSurvivors w g)) = w g := by
  induction n with
  | zero => exact g.elim0
  | succ n ih =>
    refine Fin.cases ?_ (fun j => ?_) g
    · have tail : (fun i : Fin n => maskedSurvivors w 0 i.succ) = (fun i => w i.succ) := by
        funext i
        simp [maskedSurvivors, Fin.succ_ne_zero]
      rw [f2Parity, f2Parity, tail]
      simp [maskedSurvivors]
    · have tail : (fun i : Fin n => maskedSurvivors w j.succ i.succ) =
            maskedSurvivors (fun i => w i.succ) j := by
        funext i
        simp [maskedSurvivors]
      rw [f2Parity, f2Parity, tail]
      have head : maskedSurvivors w j.succ 0 = w 0 := by
        simp [maskedSurvivors, Ne.symm (Fin.succ_ne_zero j)]
      rw [head, xor_cancel_heads]
      exact ih _ j

/-- Read again only on erasure. The zero-fuel commitment is unreachable
    from the buying regime on any admissible schedule. -/
def f2PaidRetry {n : Nat} (parity : Bool) : Nat → RetryPlan n
  | 0 => .commit false
  | k + 1 => .read fun
    | none => f2PaidRetry parity k
    | some survivors => .commit (parity ^^ f2Parity survivors)

private theorem paidRetry_meets {n : Nat} (w : MechanismWord n) (g : Fin n)
    (price penalty : Nat) (schedule : List Bool) (e : Nat)
    (he : (schedule.filter id).length ≤ e) (hq : e < schedule.length) :
    retryMeets w g price penalty ((e + 1) * price) schedule
      (f2PaidRetry (f2Parity w) (e + 1)) := by
  induction schedule generalizing e with
  | nil => simp at hq
  | cons erased rest ih =>
    cases erased with
    | false =>
      refine ⟨price, ?_, ?_⟩
      · simp [f2PaidRetry, runRetry, f2Parity_recover]
      · rw [Nat.succ_mul]
        omega
    | true =>
      simp at he hq
      cases e with
      | zero => omega
      | succ e =>
        obtain ⟨cost, hcost, hle⟩ := ih e (by omega) (by omega)
        refine ⟨cost + price, ?_, ?_⟩
        · change (runRetry w g price penalty rest (f2PaidRetry (f2Parity w) (e + 1))).map
            (· + price) = some (cost + price)
          rw [hcost]
          rfl
        · rw [Nat.succ_mul]
          omega

/-- The only durable value passed to the decoder. Surplus coordinates in
    a full checkpoint are zero padding; partial checkpoints use one parity bit. -/
def f2Encode {n : Nat} (bits : Nat) (w : MechanismWord n) : Fin (2 ^ bits) :=
  if full : n ≤ bits then
    (packWord w).castLE (Nat.pow_le_pow_right (by decide) full)
  else if empty : bits = 0 then 0
  else if f2Parity w then ⟨1, Nat.one_lt_pow empty (by decide)⟩ else 0

private def lowWordCode {n bits : Nat} (code : Fin (2 ^ bits)) : Fin (2 ^ n) :=
  ⟨code.val % (2 ^ n), Nat.mod_lt _ (Nat.pow_pos (by decide))⟩

private theorem low_full {n bits : Nat} (code : Fin (2 ^ n)) (h : 2 ^ n ≤ 2 ^ bits) :
    lowWordCode (code.castLE h) = code := by
  apply Fin.ext
  exact Nat.mod_eq_of_lt code.isLt

/-- A post-encoding goal can only access the checkpoint and purchased replies.
    On a cost tie, commit immediately. -/
def f2Decode {n : Nat} (bits q e price penalty : Nat) (code : Fin (2 ^ bits))
    (g : Fin n) : RetryPlan n :=
  if n ≤ bits then .commit (unpackWord (lowWordCode code) g)
  else if bits = 0 ∨ q ≤ e then .commit false
  else if penalty ≤ (e + 1) * price then .commit false
  else f2PaidRetry (code.val == 1) (e + 1)

private theorem blind_meets {n : Nat} (w : MechanismWord n) (g : Fin n)
    (price penalty : Nat) (schedule : List Bool) :
    retryMeets w g price penalty penalty schedule (.commit false) := by
  refine ⟨if false = w g then 0 else penalty, by simp [runRetry], ?_⟩
  split <;> omega

private theorem partial_parity {n bits : Nat} (w : MechanismWord n)
    (short : ¬ n ≤ bits) (nonempty : bits ≠ 0) :
    ((f2Encode bits w).val == 1) = f2Parity w := by
  cases hp : f2Parity w <;> simp [f2Encode, short, nonempty, hp]

theorem f2Achievability : F2AchievabilityTarget := by
  intro n bits q e price penalty _
  refine ⟨f2Encode bits, f2Decode bits q e price penalty, ?_⟩
  intro w g schedule allowed
  by_cases full : n ≤ bits
  · simp only [f2Decode, ite_eq_left full, f2Encode, dite_eq_left full, low_full, unpack_packWord,
      frontierValue]
    exact ⟨0, by simp [runRetry], Nat.le_refl 0⟩
  by_cases unavailable : bits = 0 ∨ q ≤ e
  · simp only [f2Decode, ite_eq_right full, ite_eq_left unavailable, frontierValue]
    exact blind_meets w g price penalty schedule
  by_cases cheaper : penalty ≤ (e + 1) * price
  · simp only [f2Decode, ite_eq_right full, ite_eq_right unavailable, ite_eq_left cheaper, frontierValue,
      Nat.min_eq_left cheaper]
    exact blind_meets w g price penalty schedule
  · have nonempty : bits ≠ 0 := fun h => unavailable (Or.inl h)
    have enough : e < q := Nat.lt_of_not_ge (fun h => unavailable (Or.inr h))
    simp only [f2Decode, ite_eq_right full, ite_eq_right unavailable, ite_eq_right cheaper, frontierValue,
      Nat.min_eq_right (Nat.le_of_lt (Nat.lt_of_not_ge cheaper)), partial_parity w full nonempty]
    exact paidRetry_meets w g price penalty schedule e allowed.2 (allowed.1.symm ▸ enough)

end FullFrontier
