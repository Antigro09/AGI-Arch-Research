import F4HRStatements

/-!
# L5 · `indistinguishable` — LEAF, PROPOSED (Strategy A; awaiting falsifier and verifier)

Statement: `F4HiddenRule.IndistTarget` (frozen in `F4HRStatements`).
Assumptions: NONE on the policy or the caps. The two worlds share their public
rounds; their truthful replies agree on every legal probe through round `t`.
This is the limitation: it binds `ground` as much as any other policy.
Depends on: nothing.

Strategy A. `roundLoop` consults `answer` only at probes on the menu, so
`roundLoop π a₁ legal = roundLoop π a₂ legal` whenever `a₁` and `a₂` agree on
`legal` (induction on fuel). Then induction on the round list of `runFrom`
generalising index, budget and history, with `agreeFrom` peeled one round at a
time, gives `same`. `forced` follows from `same` at index `t` and a case split
on the common decision; `rules` and `switch` are `forced` after proving their
agreement premise by induction on the round list.
Strategy B. Prove `same` as a corollary of a stronger congruence: the run is a
function of the list of restricted reply tables `fun p => if p ∈ legal then
resp (ρ t) p else default`, by rewriting `runFrom` to take those tables.

Refuted by: one policy, two rule sequences that agree on every legal probe
through round `t`, and different public records at some round `≤ t`.

Proof (Strategy A), helpers in `namespace F4HiddenRule.L5`:
* `roundLoop_congr` — one round is the same under two reply tables that agree
  on the menu (induction on fuel).
* `runFrom_length` — one log per public round.
* `runFrom_take` — the first `n` logs are the same when `agreeFrom` holds on the
  first `n` rounds (induction on the round list; index, budget, history free).
* `agreeFrom_of_forall` — `agreeFrom` from its pointwise meaning.
* `same_core`, `forced_core` — the fields `same` and `forced`.
`rules` and `switch` are `forced_core` after `agreeFrom_of_forall`.
-/

namespace F4HiddenRule

namespace L5

variable {R X A P O : Type}

/-- `roundLoop` consults `answer` only at probes on the menu. -/
theorem roundLoop_congr [DecidableEq P] (π : Policy X A P O) (a₁ a₂ : P → O)
    (legal : List P) (hag : ∀ p ∈ legal, a₁ p = a₂ p) :
    ∀ (fuel budget : Nat) (h : History X P O) (asked : List (P × O)),
      roundLoop π a₁ legal fuel budget h asked =
        roundLoop π a₂ legal fuel budget h asked := by
  intro fuel
  induction fuel with
  | zero => intro budget h asked; rfl
  | succ fuel ih =>
    intro budget h asked
    unfold roundLoop
    cases π h with
    | probe p =>
      by_cases hc : p ∈ legal ∧ 0 < budget
      · simp only [ite_eq_left hc]
        rw [hag p hc.1]
        exact ih _ _ _
      · simp only [ite_eq_right hc]
    | act a => rfl
    | wait => rfl

/-- One round per public round, whatever the policy. -/
theorem runFrom_length [DecidableEq P] (fam : Fam R X A P O) (k : Nat)
    (π : Policy X A P O) (ρ : Nat → R) :
    ∀ (rounds : List (Round X P O)) (t b : Nat) (h : History X P O),
      (runFrom fam k π ρ rounds t b h).length = rounds.length := by
  intro rounds
  induction rounds with
  | nil => intro t b h; rfl
  | cons rd rest ih =>
    intro t b h
    simp only [runFrom, List.length_cons, ih]

/-- The record of the first `n` rounds is the same under two rule sequences
whose truthful replies agree on every legal probe of those rounds. -/
theorem runFrom_take [DecidableEq P] [DecidableEq O] (fam : Fam R X A P O)
    (k : Nat) (π : Policy X A P O) (ρ₁ ρ₂ : Nat → R) :
    ∀ (rounds : List (Round X P O)) (n t b : Nat) (h : History X P O),
      agreeFrom fam ρ₁ ρ₂ t (rounds.take n) = true →
      (runFrom fam k π ρ₁ rounds t b h).take n =
        (runFrom fam k π ρ₂ rounds t b h).take n := by
  intro rounds
  induction rounds with
  | nil => intro n t b h _; rfl
  | cons rd rest ih =>
    intro n t b h hag
    cases n with
    | zero => rfl
    | succ n =>
      simp only [List.take_succ_cons, agreeFrom, Bool.and_eq_true, List.all_eq_true,
        decide_eq_true_eq] at hag
      have hl := roundLoop_congr π (fam.resp (ρ₁ t)) (fam.resp (ρ₂ t)) rd.legal hag.1
        k b (.start rd.layout rd.ctx rd.legal rd.reports :: h) []
      simp only [runFrom, List.take_succ_cons, hl]
      rw [ih n (t + 1) _ _ hag.2]

/-- `agreeFrom` from its pointwise meaning. -/
theorem agreeFrom_of_forall [DecidableEq O] (fam : Fam R X A P O) (ρ₁ ρ₂ : Nat → R) :
    ∀ (l : List (Round X P O)) (s : Nat),
      (∀ (i : Nat) (rd : Round X P O), l[i]? = some rd →
        ∀ p ∈ rd.legal, fam.resp (ρ₁ (s + i)) p = fam.resp (ρ₂ (s + i)) p) →
      agreeFrom fam ρ₁ ρ₂ s l = true := by
  intro l
  induction l with
  | nil => intro s _; rfl
  | cons rd rest ih =>
    intro s hall
    simp only [agreeFrom, Bool.and_eq_true, List.all_eq_true, decide_eq_true_eq]
    refine ⟨fun p hp => ?_, ih (s + 1) fun i rd' hi p hp => ?_⟩
    · exact hall 0 rd rfl p hp
    · have := hall (i + 1) rd' (by simpa using hi) p hp
      rwa [show s + (i + 1) = s + 1 + i by omega] at this

/-- Field `same`. -/
theorem same_core [DecidableEq P] [DecidableEq O] (fam : Fam R X A P O) (B k : Nat)
    (π : Policy X A P O) (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (t : Nat)
    (hag : agreeFrom fam ρ₁ ρ₂ 0 (rounds.take (t + 1)) = true) :
    (run fam B k π ⟨rounds, ρ₁⟩).take (t + 1) =
      (run fam B k π ⟨rounds, ρ₂⟩).take (t + 1) :=
  runFrom_take fam k π ρ₁ ρ₂ rounds (t + 1) 0 B [] hag

/-- Field `forced`. -/
theorem forced_core [DecidableEq A] [DecidableEq P] [DecidableEq O]
    (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (t : Nat) (rd : Round X P O)
    (hag : agreeFrom fam ρ₁ ρ₂ 0 (rounds.take (t + 1)) = true)
    (hrd : rounds[t]? = some rd)
    (hne : fam.act (ρ₁ t) rd.ctx ≠ fam.act (ρ₂ t) rd.ctx) :
    Forced fam B k π rounds ρ₁ ρ₂ t := by
  have hsame := same_core fam B k π rounds ρ₁ ρ₂ t hag
  have heq : (run fam B k π ⟨rounds, ρ₁⟩)[t]? = (run fam B k π ⟨rounds, ρ₂⟩)[t]? := by
    have h₁ : ((run fam B k π ⟨rounds, ρ₁⟩).take (t + 1))[t]? =
        (run fam B k π ⟨rounds, ρ₁⟩)[t]? := List.getElem?_take_of_lt (Nat.lt_succ_self t)
    have h₂ : ((run fam B k π ⟨rounds, ρ₂⟩).take (t + 1))[t]? =
        (run fam B k π ⟨rounds, ρ₂⟩)[t]? := List.getElem?_take_of_lt (Nat.lt_succ_self t)
    rw [← h₁, ← h₂, hsame]
  have hlt : t < rounds.length := (List.getElem?_eq_some_iff.mp hrd).1
  have hlen : (run fam B k π ⟨rounds, ρ₁⟩).length = rounds.length :=
    runFrom_length fam k π ρ₁ rounds 0 B []
  obtain ⟨lg, hlg⟩ : ∃ lg, (run fam B k π ⟨rounds, ρ₁⟩)[t]? = some lg :=
    ⟨_, List.getElem?_eq_getElem (by omega)⟩
  refine ⟨heq, ?_⟩
  simp only [waitIn, mistakeIn, hrd, ← heq, hlg]
  cases lg.decision with
  | wait => exact Or.inl ⟨rfl, rfl⟩
  | act a =>
    refine Or.inr ?_
    simp only [mistakeAt, decide_eq_true_eq]
    by_cases h1 : a = fam.act (ρ₁ t) rd.ctx
    · exact Or.inr fun h2 => hne (h1.symm.trans h2)
    · exact Or.inl h1

end L5

theorem indistinguishable : IndistTarget := by
  intro R X A P O _ _ _
  refine ⟨?_, ?_, ?_, ?_⟩
  · intro fam B k π rounds ρ₁ ρ₂ t hag
    exact L5.same_core fam B k π rounds ρ₁ ρ₂ t hag
  · intro fam B k π rounds ρ₁ ρ₂ t rd hag hrd hne
    exact L5.forced_core fam B k π rounds ρ₁ ρ₂ t rd hag hrd hne
  · intro fam B k π rounds r₁ r₂ t rd hrd hall hne
    refine L5.forced_core fam B k π rounds _ _ t rd ?_ hrd hne
    refine L5.agreeFrom_of_forall fam _ _ _ 0 fun i rd' hi p hp => ?_
    exact hall p (List.mem_flatMap.mpr ⟨rd', List.mem_of_getElem? hi, hp⟩)
  · intro fam B k π rounds r r' t rd hrd hall hne
    refine L5.forced_core fam B k π rounds _ _ t rd ?_ hrd ?_
    · refine L5.agreeFrom_of_forall fam _ _ _ 0 fun i rd' hi p hp => ?_
      have hi' : i < t + 1 ∧ rounds[i]? = some rd' := by
        simpa [List.getElem?_take] using hi
      simp only [Nat.zero_add]
      by_cases hlt : i < t
      · simp only [ite_eq_left hlt]
      · have hit : i = t := by omega
        subst hit
        have hrd' : rd' = rd := Option.some.inj (hi'.2.symm.trans hrd)
        subst hrd'
        simp only [ite_eq_right hlt]
        exact hall p hp
    · simpa using hne

end F4HiddenRule
