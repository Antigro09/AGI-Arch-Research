import F2OnlineSketch

namespace F2OnlineSketch

private def digits (width value : Nat) : List UInt8 :=
  List.ofFn fun i : Fin width => (value >>> (8 * i.val)).toUInt8

private theorem digits_succ (width value : Nat) :
    digits (width + 1) value = value.toUInt8 :: digits width (value / 256) := by
  unfold digits
  rw [List.ofFn_succ]
  congr 1
  apply congrArg List.ofFn
  funext i
  have offset : 8 * i.succ.val = 8 + 8 * i.val := by simp [Nat.mul_succ, Nat.add_comm]
  rw [offset, Nat.shiftRight_add, Nat.shiftRight_eq_div_pow value 8]

private theorem payload_digits (width value : Nat) (fits : value < 256 ^ width) :
    payloadValue (digits width value) = value := by
  induction width generalizing value with
  | zero =>
    have : value = 0 := by simpa using fits
    subst value
    rfl
  | succ width ih =>
    rw [digits_succ]
    change value % 256 + 256 * payloadValue (digits width (value / 256)) = value
    rw [ih _ ((Nat.div_lt_iff_lt_mul (by decide)).2 (by simpa [Nat.pow_succ] using fits))]
    exact Nat.mod_add_div _ _

private theorem digits_payload (bytes : List UInt8) :
    digits bytes.length (payloadValue bytes) = bytes := by
  induction bytes with
  | nil => rfl
  | cons byte tail ih =>
    rw [List.length_cons, digits_succ]
    change (byte.toNat + 256 * payloadValue tail).toUInt8 ::
      digits tail.length ((byte.toNat + 256 * payloadValue tail) / 256) = byte :: tail
    have bound : byte.toNat < 256 := byte.toNat_lt
    congr 1
    · apply UInt8.toNat_inj.mp
      change (byte.toNat + 256 * payloadValue tail) % 256 = byte.toNat
      rw [Nat.add_mul_mod_self_left, Nat.mod_eq_of_lt bound]
    · simpa [Nat.add_mul_div_left _ _ (by decide : 0 < 256), Nat.div_eq_of_lt bound] using ih

private theorem payload_serialize (bits : Nat) (state : State bits) :
    payloadValue (serialize bits state) = state.val := by
  apply payload_digits
  apply Nat.lt_of_lt_of_le state.isLt
  change 2 ^ bits ≤ (2 ^ 8) ^ byteWidth bits
  rw [← Nat.pow_mul]
  apply Nat.pow_le_pow_right (by decide)
  unfold byteWidth
  omega

private theorem parse_serialize (bits : Nat) (state : State bits) :
    parse bits (serialize bits state) = some state := by
  have width : (serialize bits state).length = byteWidth bits := List.length_ofFn
  simp [parse, width, payload_serialize, state.isLt]

theorem nativeCodec : NativeCodecTarget := by
  intro bits
  refine ⟨fun state => ⟨List.length_ofFn, parse_serialize bits state⟩, ?_, ?_⟩
  · intro bytes state
    constructor
    · intro accepted
      by_cases length_ok : bytes.length = byteWidth bits
      · by_cases bound : payloadValue bytes < 2 ^ bits
        · have eq_state : (⟨payloadValue bytes, bound⟩ : State bits) = state := by
            simpa [parse, length_ok, bound] using accepted
          subst state
          change bytes = digits (byteWidth bits) (payloadValue bytes)
          rw [← length_ok, digits_payload]
        · simp [parse, length_ok, bound] at accepted
      · simp [parse, length_ok] at accepted
    · rintro rfl
      exact parse_serialize bits state
  · intro bytes
    by_cases length_ok : bytes.length = byteWidth bits <;>
      by_cases bound : payloadValue bytes < 2 ^ bits <;> simp_all [parse]

end F2OnlineSketch
