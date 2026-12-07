import F4Step

namespace F4Grounding

theorem episodeCertified : F4EpisodeTarget := by
  intro W A S G inst m b rs
  induction rs generalizing b with
  | nil => simp [runEpisode, episodeCertificate]
  | cons r rs ih =>
    rcases r with ⟨p, w, tape⟩
    intro contracts
    let o := runStep m p b tape
    obtain ⟨funded, _, _, headCost⟩ :=
      stepCertified m p b w tape (contracts _ List.mem_cons_self)
    obtain ⟨tailSpend, tailCost, tailPassive⟩ :=
      ih (b - o.spend) (fun r hr => contracts r (List.mem_cons_of_mem _ hr))
    have passive := (offerOptimal m p b).2.1
    change o.spend ≤ b at funded
    change m.regret w p.goal o.action + o.spend ≤ _ at headCost
    change o.spend + (runEpisode m (b - o.spend) rs).2 ≤ b ∧
      m.regret w p.goal o.action + o.spend + (runEpisode m (b - o.spend) rs).1 ≤
        offerRisk m p (choose m p b) + episodeCertificate m (b - o.spend) rs ∧
      offerRisk m p (choose m p b) + episodeCertificate m (b - o.spend) rs ≤
        passiveRisk m p + (rs.map fun r => passiveRisk m r.1).sum
    exact ⟨by omega, Nat.add_le_add headCost tailCost, Nat.add_le_add passive tailPassive⟩

theorem violationBound : F4ViolationBoundTarget := by
  intro W A S G inst m b rs flag L
  induction rs generalizing b with
  | nil => simp [runEpisode, runRegret]
  | cons r rs ih =>
    rcases r with ⟨p, w, tape⟩
    intro contracts bounded
    let o := runStep m p b tape
    let remaining := b - o.spend
    let cap := fun r : Round m => if flag r then L else passiveRisk m r.1
    obtain ⟨funded, _, allowed⟩ := stepResources m p b tape
    change o.spend ≤ b at funded
    change o.action ∈ actions m at allowed
    have headBound : m.regret w p.goal o.action ≤ cap (p, w, tape) := by
      cases flagged : flag (p, w, tape) with
      | true =>
        simpa only [cap, flagged, ↓reduceIte] using bounded _ List.mem_cons_self o.action allowed
      | false =>
        have certified := (stepCertified m p b w tape
          (contracts _ List.mem_cons_self flagged)).2.2.2
        have passive := (offerOptimal m p b).2.1
        change m.regret w p.goal o.action + o.spend ≤ _ at certified
        simp only [cap, flagged, Bool.false_eq_true, ↓reduceIte]
        omega
    obtain ⟨tailSpend, tailDecomp, tailBound⟩ := ih remaining
      (fun r hr => contracts r (List.mem_cons_of_mem _ hr))
      (fun r hr => bounded r (List.mem_cons_of_mem _ hr))
    change (runEpisode m remaining rs).1 ≤ (rs.map cap).sum + remaining at tailBound
    change o.spend + (runEpisode m remaining rs).2 ≤ b ∧
      m.regret w p.goal o.action + o.spend + (runEpisode m remaining rs).1 =
        m.regret w p.goal o.action + runRegret m remaining rs +
        (o.spend + (runEpisode m remaining rs).2) ∧
      m.regret w p.goal o.action + o.spend + (runEpisode m remaining rs).1 ≤
        cap (p, w, tape) + (rs.map cap).sum + b
    dsimp only [remaining] at *
    exact ⟨by omega, by omega, by omega⟩

end F4Grounding
