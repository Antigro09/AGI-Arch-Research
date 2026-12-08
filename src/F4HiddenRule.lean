import F4HRRunner
import F4HRSound
import F4HRChecks
import F4HRWaits
import F4HRIndist
import F4HRPair
import F4HRTwoRule
import F4HRLocal
import F4HRReuse
import F4HRRevise
import F4HRDedup
import F4HRForced
import F4HRCharge
import F4HRClass
import F4HRInstanceProof

/-!
# F4 hidden-rule grounding · root

`hidden_rule_grounding : HiddenRuleTarget` is assembled here from the named
leaves and from nothing else. This module has no placeholder of its own; the
four assembly steps below (`cost_bound_of`, `regret_of`, `open_regret_of`,
`instance_limits`; statements frozen in `F4HRStatements`) are proved from leaf
STATEMENTS, so they check that the decomposition composes.

BLUEPRINT PHASE. Every leaf is an open placeholder, so the root is not yet
proved. A successful build of this module is not a proof and not a completion
receipt. The target is solved only when every leaf module is free of
placeholders and the dependency trace of `F4HiddenRule.hidden_rule_grounding`
lists nothing beyond `propext`, `Classical.choice` and `Quot.sound`.

A Lean proof of this target is a statement about the model in `F4HRModel`. It
is not an F4 superiority, quality or coverage result.
-/

namespace F4HiddenRule

/-- Cost bound from L2, L3 and L4: within contract, with covered contexts and
caps of at least `rules.length − 1`, the cost is at most
`c * (rules.length − 1) + w * ambCount`. -/
theorem cost_bound_of : CostBoundStep := by
  intro π hs hc hw R X A P O _ _ _ fam f B k W r hC hcov hB hk m w c
  have h0 := hs R X A P O fam f B k W r hC
  have h1 := hc R X A P O fam f B k W r hC
  have h2 := hw R X A P O fam f B k W r hC hcov hB hk
  have a := Nat.mul_le_mul_left w h2
  have b := Nat.mul_le_mul_left c h1
  unfold cost
  rw [h0]
  omega

/-- Regret from L2, L3, L4 and L11a: against every policy of the comparator
class, under any caps of its own, the excess cost is at most
`c * (rules.length − 1)`. -/
theorem regret_of : RegretStep := by
  intro π hs hc hw hf R X A P O _ _ _ fam f B k W r hC hcov hB hk π' B' k' hcls m w c
  have h0 := hs R X A P O fam f B k W r hC
  have h1 := hc R X A P O fam f B k W r hC
  have h2 := hw R X A P O fam f B k W r hC hcov hB hk
  have h3 := hf R X A P O fam f B' k' π' W r hC hcls
  have a := Nat.mul_le_mul_left w (Nat.le_trans h2 h3)
  have b := Nat.mul_le_mul_left c h1
  unfold cost
  rw [h0]
  omega

/-- Regret against any policy from L2, L3, L4 and L11c. -/
theorem open_regret_of : OpenRegretStep := by
  intro π hs hc hw hg R X A P O _ _ _ fam f B k W r hC hcov hB hk π' B' k' m w c
  have h0 := hs R X A P O fam f B k W r hC
  have h1 := hc R X A P O fam f B k W r hC
  have h2 := hw R X A P O fam f B k W r hC hcov hB hk
  have h3 := hg R X A P O fam f B' k' π' W r hC
  have a := Nat.mul_le_mul_left w (Nat.le_trans h2 h3)
  have b := Nat.mul_le_mul_left c h1
  unfold cost
  rw [h0]
  omega

/-- The limits of L6 and L7 with the instance counts of L10 substituted. -/
theorem instance_limits : InstanceLimitsStep := by
  intro π hp hl hi
  refine ⟨?_, ?_, ?_⟩
  · intro π' B' k' m w c
    have h := (hp Inst.Law Nat Nat Inst.Probe Nat).lower Inst.fam B' k' π'
      Inst.benchRounds (fun _ => ⟨2, 0⟩) (fun _ => ⟨2, 1⟩) m w c hi.pair.1
    rw [hi.pair.2.1] at h
    exact h
  · intro π' B' k' m w c
    have h := hl Inst.Law Nat Nat Inst.Probe Nat Inst.fam B' k' π'
      Inst.mainRounds (fun _ => ⟨2, 0⟩) (fun _ => ⟨1, 0⟩) m w c
    rw [hi.segments] at h
    exact h
  · intro π' B' k' m w c
    have h := hl Inst.Law Nat Nat Inst.Probe Nat Inst.famPair B' k' π'
      Inst.tailRounds (fun _ => ⟨2, 0⟩) (fun _ => ⟨1, 0⟩) m w c
    rw [hi.reuse.2.2] at h
    exact h

/-- Root. The witness is `groundFam` with ledger `groundLedger`. -/
theorem hidden_rule_grounding : HiddenRuleTarget :=
  ⟨{ runner := runner_legal
     indist := indistinguishable
     pairLower := pair_lower_bound
     localLower := local_lower_bound
     forcedWaits := forced_waits
     charge := ambiguity_charge
     dedup := dedup
     onInstance :=
       instance_limits groundFam pair_lower_bound local_lower_bound instance_facts },
   groundFam, groundLedger,
   { sound := ground_sound
     checks := ground_checks
     waits := ground_waits
     costBound := cost_bound_of groundFam ground_sound ground_checks ground_waits
     classMember := class_member
     regret := regret_of groundFam ground_sound ground_checks ground_waits forced_waits
     openRegret :=
       open_regret_of groundFam ground_sound ground_checks ground_waits ambiguity_charge
     twoRule := two_rule_optimal
     reuse := ground_reuse
     revise := revise
     onInstance := instance_facts }⟩

end F4HiddenRule
