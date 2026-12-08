import F4HRStatements

/-!
# L1 · `runner_legal` — LEAF, proof by Strategy A

Statement: `F4HiddenRule.RunnerTarget` (frozen in `F4HRStatements`).
Assumptions: NONE. Every field holds for every policy, family, world and caps.
Depends on: nothing.

Strategy A. Two nested inductions. Inner: on the fuel of `roundLoop`,
generalising budget, history and the `asked` accumulator, with the invariant
"`asked.length + fuel ≤ k`, the checks added are at most the budget, every
added pair is `(p, answer p)` with `p ∈ legal`, the returned history extends
the input history by reply events only, each preceded by the request".
Outer: on the round list of `runFrom`, generalising index, budget and history.
Strategy B. Characterise `roundLoop` by an inductive relation
`Steps π answer legal : state → state → Prop` (one constructor per answered
probe, three closing constructors), prove `roundLoop` is the unique
`Steps`-normal form, and read every field off the relation.

Strategy A closed; Strategy B was not needed.

Proof layout (all helpers live in `F4HiddenRule.L1`).
* `Replayed π h` is the history invariant behind the `replay` field: every
  reply event in `h` sits directly on top of a history at which the policy
  requested exactly that probe. It holds for `[]`, is preserved by a `start`
  event unconditionally, and by `reply p o` on top of `h` when `π h = .probe p`.
* `LoopInv` packages the five facts about one `roundLoop` call, relative to
  its input `(fuel, budget, h, asked)`; `roundLoop_inv` proves it by induction
  on the fuel with budget, history and `asked` generalised.
* One lemma per field lifts `LoopInv` through `runFrom` by induction on the
  round list with index, budget and history generalised.

Refuted by: any policy, however adversarial, that obtains `B + 1` answers, more
than `k` answers in a round, or an answer to a probe that is not on the menu.
-/

namespace F4HiddenRule

namespace L1

/-! ## The history invariant behind `replay` -/

section Hist

variable {X A P O : Type}

/-- Every reply event in `h` answers the probe the policy requested at the
history directly below it. -/
def Replayed (π : Policy X A P O) (h : History X P O) : Prop :=
  ∀ (p : P) (o : O) (h' : History X P O),
    (Event.reply p o :: h') <:+ h → π h' = .probe p

theorem replayed_nil (π : Policy X A P O) : Replayed π [] := by
  intro p o h' hs
  obtain ⟨pre, hpre⟩ := hs
  simp at hpre

theorem replayed_start (π : Policy X A P O) (h : History X P O) (layout : Nat)
    (ctx : X) (legal : List P) (reports : List (Report P O))
    (hg : Replayed π h) : Replayed π (.start layout ctx legal reports :: h) := by
  intro p o h' hs
  rcases List.suffix_cons_iff.mp hs with heq | hs'
  · cases heq
  · exact hg p o h' hs'

theorem replayed_reply (π : Policy X A P O) (h : History X P O) (p : P) (o : O)
    (hp : π h = .probe p) (hg : Replayed π h) :
    Replayed π (.reply p o :: h) := by
  intro q o' h' hs
  rcases List.suffix_cons_iff.mp hs with heq | hs'
  · cases heq
    exact hp
  · exact hg q o' h' hs'

end Hist

/-! ## One round: the invariant of `roundLoop` -/

section Loop

variable {X A P O : Type} [DecidableEq P]

/-- What one `roundLoop` call guarantees about its output `lg`, relative to the
call's input `(fuel, budget, h, asked)`. -/
structure LoopInv (π : Policy X A P O) (answer : P → O) (legal : List P)
    (fuel budget : Nat) (h : History X P O) (asked : List (P × O))
    (lg : RoundLog X A P O) : Prop where
  /-- At most `fuel` checks are added. -/
  fuel : lg.asked.length ≤ asked.length + fuel
  /-- At most `budget` checks are added. -/
  budget : lg.asked.length ≤ asked.length + budget
  /-- Every added pair is a truthful answer to a probe on the menu. -/
  mem : ∀ po ∈ lg.asked, po ∈ asked ∨ (po.1 ∈ legal ∧ po.2 = answer po.1)
  /-- The closing decision is the policy's move at the recorded history. -/
  decision : lg.decision = (π lg.hist).toDecision
  /-- The reply events added are each preceded by the matching request. -/
  replay : Replayed π h → Replayed π lg.hist

theorem roundLoop_inv (π : Policy X A P O) (answer : P → O) (legal : List P) :
    ∀ (fuel budget : Nat) (h : History X P O) (asked : List (P × O)),
      LoopInv π answer legal fuel budget h asked
        (roundLoop π answer legal fuel budget h asked) := by
  intro fuel
  induction fuel with
  | zero =>
    intro budget h asked
    exact ⟨Nat.le_add_right _ _, Nat.le_add_right _ _, fun _ hpo => Or.inl hpo,
      rfl, fun hg => hg⟩
  | succ fuel ih =>
    intro budget h asked
    rw [roundLoop]
    split
    · rename_i p hp
      split
      · rename_i hc
        have ih' := ih (budget - 1) (.reply p (answer p) :: h) ((p, answer p) :: asked)
        refine ⟨?_, ?_, ?_, ih'.decision, ?_⟩
        · have h1 := ih'.fuel
          simp only [List.length_cons] at h1
          omega
        · have h1 := ih'.budget
          have h2 := hc.2
          simp only [List.length_cons] at h1
          omega
        · intro po hpo
          rcases ih'.mem po hpo with hm | hm
          · rcases List.mem_cons.mp hm with heq | hm'
            · subst heq
              exact Or.inr ⟨hc.1, rfl⟩
            · exact Or.inl hm'
          · exact Or.inr hm
        · intro hg
          exact ih'.replay (replayed_reply π h p (answer p) hp hg)
      · exact ⟨Nat.le_add_right _ _, Nat.le_add_right _ _, fun _ hpo => Or.inl hpo,
          by rw [hp]; rfl, fun hg => hg⟩
    · rename_i a ha
      exact ⟨Nat.le_add_right _ _, Nat.le_add_right _ _, fun _ hpo => Or.inl hpo,
        by rw [ha]; rfl, fun hg => hg⟩
    · rename_i hw
      exact ⟨Nat.le_add_right _ _, Nat.le_add_right _ _, fun _ hpo => Or.inl hpo,
        by rw [hw]; rfl, fun hg => hg⟩

end Loop

/-! ## The episode: lifting the round invariant through `runFrom` -/

section Episode

variable {R X A P O : Type} [DecidableEq P]

theorem runFrom_length (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O),
      (runFrom fam k π rule rounds t b h).length = rounds.length := by
  intro rounds
  induction rounds with
  | nil => intro t b h; rfl
  | cons rd rest ih =>
    intro t b h
    simp only [runFrom, List.length_cons, ih]

theorem runFrom_perRound (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O),
      ∀ lg ∈ runFrom fam k π rule rounds t b h, lg.asked.length ≤ k := by
  intro rounds
  induction rounds with
  | nil => intro t b h lg hlg; simp [runFrom] at hlg
  | cons rd rest ih =>
    intro t b h lg hlg
    simp only [runFrom, List.mem_cons] at hlg
    rcases hlg with heq | hlg
    · subst heq
      have h1 := (roundLoop_inv π (fam.resp (rule t)) rd.legal k b
        (.start rd.layout rd.ctx rd.legal rd.reports :: h) []).fuel
      simpa using h1
    · exact ih _ _ _ lg hlg

theorem runFrom_legal (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O) (i : Nat)
      (rd : Round X P O) (lg : RoundLog X A P O),
      rounds[i]? = some rd → (runFrom fam k π rule rounds t b h)[i]? = some lg →
      ∀ po ∈ lg.asked, po.1 ∈ rd.legal ∧ po.2 = fam.resp (rule (t + i)) po.1 := by
  intro rounds
  induction rounds with
  | nil => intro t b h i rd lg hrd; simp at hrd
  | cons rd₀ rest ih =>
    intro t b h i rd lg hrd hlg po hpo
    cases i with
    | zero =>
      simp only [List.getElem?_cons_zero, Option.some.injEq] at hrd
      simp only [runFrom, List.getElem?_cons_zero, Option.some.injEq] at hlg
      subst hrd
      subst hlg
      rcases (roundLoop_inv π (fam.resp (rule t)) rd₀.legal k b
        (.start rd₀.layout rd₀.ctx rd₀.legal rd₀.reports :: h) []).mem po hpo with hm | hm
      · simp at hm
      · exact hm
    | succ i =>
      simp only [List.getElem?_cons_succ] at hrd
      simp only [runFrom, List.getElem?_cons_succ] at hlg
      have h1 := ih _ _ _ i rd lg hrd hlg po hpo
      have h2 : t + 1 + i = t + (i + 1) := by omega
      rw [h2] at h1
      exact h1

theorem runFrom_decision (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O),
      ∀ lg ∈ runFrom fam k π rule rounds t b h,
        lg.decision = (π lg.hist).toDecision := by
  intro rounds
  induction rounds with
  | nil => intro t b h lg hlg; simp [runFrom] at hlg
  | cons rd rest ih =>
    intro t b h lg hlg
    simp only [runFrom, List.mem_cons] at hlg
    rcases hlg with heq | hlg
    · subst heq
      exact (roundLoop_inv π (fam.resp (rule t)) rd.legal k b
        (.start rd.layout rd.ctx rd.legal rd.reports :: h) []).decision
    · exact ih _ _ _ lg hlg

theorem runFrom_replay (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O),
      Replayed π h →
      ∀ lg ∈ runFrom fam k π rule rounds t b h, Replayed π lg.hist := by
  intro rounds
  induction rounds with
  | nil => intro t b h _ lg hlg; simp [runFrom] at hlg
  | cons rd rest ih =>
    intro t b h hg lg hlg
    have h1 := (roundLoop_inv π (fam.resp (rule t)) rd.legal k b
      (.start rd.layout rd.ctx rd.legal rd.reports :: h) []).replay
      (replayed_start π h rd.layout rd.ctx rd.legal rd.reports hg)
    simp only [runFrom, List.mem_cons] at hlg
    rcases hlg with heq | hlg
    · subst heq
      exact h1
    · exact ih _ _ _ h1 lg hlg

theorem runFrom_take (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (n t b : Nat) (h : History X P O),
      runFrom fam k π rule (rounds.take n) t b h =
        (runFrom fam k π rule rounds t b h).take n := by
  intro rounds
  induction rounds with
  | nil => intro n t b h; simp [runFrom]
  | cons rd rest ih =>
    intro n t b h
    cases n with
    | zero => simp [runFrom]
    | succ n => simp only [List.take_succ_cons, runFrom, ih]

end Episode

/-! ## Scoring -/

section Scoring

variable {R X A P O : Type} [DecidableEq A]

theorem score_verdict (fam : Fam R X A P O) (r : R) (rd : Round X P O)
    (lg : RoundLog X A P O) :
    (score fam r rd lg).mistakes + (score fam r rd lg).waits ≤ 1 := by
  cases hd : lg.decision with
  | act a =>
    simp only [score, hd, mistakeAt, Decision.isWait]
    split <;> simp
  | wait =>
    simp [score, hd, mistakeAt, Decision.isWait]

theorem tallyFrom_verdict (fam : Fam R X A P O) (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t : Nat) (logs : List (RoundLog X A P O)),
      (tallyFrom fam rule rounds t logs).mistakes +
        (tallyFrom fam rule rounds t logs).waits ≤ rounds.length := by
  intro rounds
  induction rounds with
  | nil => intro t logs; simp [tallyFrom]
  | cons rd rest ih =>
    intro t logs
    cases logs with
    | nil => simp [tallyFrom]
    | cons lg logs =>
      have h1 := score_verdict fam (rule t) rd lg
      have h2 := ih (t + 1) logs
      simp only [tallyFrom, Tally.add, List.length_cons]
      omega

variable [DecidableEq P]

theorem tallyFrom_checks_le (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O)
    (rule : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O),
      (tallyFrom fam rule rounds t (runFrom fam k π rule rounds t b h)).checks ≤ b := by
  intro rounds
  induction rounds with
  | nil => intro t b h; simp [tallyFrom]
  | cons rd rest ih =>
    intro t b h
    have h1 := (roundLoop_inv π (fam.resp (rule t)) rd.legal k b
      (.start rd.layout rd.ctx rd.legal rd.reports :: h) []).budget
    have h2 := ih (t + 1)
      (b - (roundLoop π (fam.resp (rule t)) rd.legal k b
        (.start rd.layout rd.ctx rd.legal rd.reports :: h) []).asked.length)
      (roundLoop π (fam.resp (rule t)) rd.legal k b
        (.start rd.layout rd.ctx rd.legal rd.reports :: h) []).hist
    simp only [List.length_nil, Nat.zero_add] at h1
    simp only [runFrom, tallyFrom, Tally.add, score]
    omega

end Scoring

end L1

theorem runner_legal : RunnerTarget := by
  intro R X A P O _ _ _
  exact
    { length := fun fam B k π W =>
        L1.runFrom_length fam k π W.rule W.rounds 0 B []
      budget := fun fam B k π W =>
        L1.tallyFrom_checks_le fam k π W.rule W.rounds 0 B []
      perRound := fun fam B k π W =>
        L1.runFrom_perRound fam k π W.rule W.rounds 0 B []
      legal := fun fam B k π W t rd lg hrd hlg po hpo => by
        have h1 := L1.runFrom_legal fam k π W.rule W.rounds 0 B [] t rd lg hrd hlg po hpo
        rw [Nat.zero_add] at h1
        exact h1
      decision := fun fam B k π W =>
        L1.runFrom_decision fam k π W.rule W.rounds 0 B []
      oneVerdict := fun fam B k π W =>
        L1.tallyFrom_verdict fam W.rule W.rounds 0 (run fam B k π W)
      replay := fun fam B k π W =>
        L1.runFrom_replay fam k π W.rule W.rounds 0 B [] (L1.replayed_nil π)
      prefixRun := fun fam B k π rounds ρ n =>
        L1.runFrom_take fam k π ρ rounds n 0 B [] }

end F4HiddenRule
