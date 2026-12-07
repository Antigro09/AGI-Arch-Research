import Target

namespace FullFrontier

open FrontierBlueprint

/-- Public coordinate zero is the least significant checkpoint bit. -/
def packWord {n : Nat} (w : MechanismWord n) : Fin (2^n) :=
  ((BitVec.ofBoolListLE (List.ofFn w)).cast List.length_ofFn).toFin

def unpackWord {n : Nat} (c : Fin (2^n)) : MechanismWord n :=
  fun i => (BitVec.ofFin c).getLsbD i.val

@[simp] theorem unpack_packWord {n : Nat} (w : MechanismWord n) :
    unpackWord (packWord w) = w := by
  funext i
  change (BitVec.ofBoolListLE (List.ofFn w)).getLsbD i.val = w i
  rw [BitVec.getLsbD_ofBoolListLE, List.getD_eq_getElem?_getD,
    List.getElem?_eq_getElem (by simp [i.isLt])]
  simp

theorem unpackWord_injective {n : Nat} : Function.Injective (@unpackWord n) := by
  intro c d h
  have same : BitVec.ofFin c = BitVec.ofFin d :=
    BitVec.eq_of_getLsbD_eq fun i hi => congrFun h ⟨i, hi⟩
  exact congrArg BitVec.toFin same

theorem nodup_map_of_injective {α β : Type} {f : α → β} (inj : Function.Injective f)
    {xs : List α} (h : xs.Nodup) : (xs.map f).Nodup := by
  rw [List.Nodup, List.pairwise_map]
  exact h.imp (fun hne heq => hne (inj heq))

/-- Distinct possible archives cannot all have distinct shorter checkpoints. -/
theorem word_collision {n bits : Nat} (h : bits < n) (encode : MechanismWord n → Fin (2^bits)) :
    ∃ u v, encode u = encode v ∧ u ≠ v := by
  apply Classical.byContradiction
  intro none
  have inj : Function.Injective (fun c : Fin (2^n) => encode (unpackWord c)) := by
    intro c d eqn
    by_cases eqc : c = d
    · exact eqc
    · exact False.elim (none ⟨_, _, eqn, fun z => eqc (unpackWord_injective z)⟩)
  have nd := nodup_map_of_injective inj (List.nodup_finRange (2^n))
  have bound := nd.length_le_of_subset (l₂ := List.finRange (2^bits)) (fun {_} _ => List.mem_finRange _)
  simp only [List.length_map, List.length_finRange] at bound
  exact (Nat.not_le_of_gt (Nat.pow_lt_pow_right (by decide : 1 < 2) h)) bound

end FullFrontier
