import F4HRStatements

/-!
# L7 · `local_lower_bound` — LEAF, PROPOSED (Strategy A; awaiting falsifier and verifier)

Statement: `F4HiddenRule.LocalTarget` (frozen in `F4HRStatements`).
Assumptions: NONE on the policy, the caps or the two rule sequences; the two
worlds share their public rounds. The comparator is any function of the public
history, run by `runReset`, which wipes the history at every layout boundary
and does not restore the budget.
Depends on: nothing (it is independent of L5 because the remaining budgets of
the two runs may differ).

Strategy A. One induction on the round list for both runs at once,
generalised over index, the two remaining budgets, previous layout, the two
histories and the `seen` flag, with a banked credit: "the histories are equal,
or this segment has already cost at least `μ = min (2c) (min (2w) m)` over the
two worlds". The two runs can leave the equal-history state only by a probe
answered differently (both pay `c`) or answered in one world and refused in
the other (`c` there, a wait `w` here), and `c + w ≥ min (2c) (2w)`. If they
are still equal at the first round of the segment where the actions differ,
the common decision costs `2w` or at least `m`.
Strategy B. Cut the round list into layout segments explicitly, prove the
single-segment lemma "from empty histories and arbitrary budgets `b₁ b₂`, a
segment containing a differing round costs at least `μ` over the two worlds"
by the same case analysis, and add the segments with a lemma that
`runResetFrom` and `tallyFrom` distribute over the cut.

Strategy used: A. Strategy B was not needed.

How the banked credit is encoded. `L7.main` carries the invariant
`seen = true ∨ h₁ = h₂`. When a round costs at least `μ` before the segment has
been counted, the proof continues with the flag set to `true` and pays for the
segment it may thereby stop counting with `L7.seg_le`
(`segDisagree … seen … ≤ 1 + segDisagree … true …`). The two budgets are
universally quantified and never compared.

Refuted by: a policy that, with its history wiped at every layout boundary,
pays less than `μ` over the two worlds in some segment with a differing round.
-/

namespace F4HiddenRule

namespace L7

/-- The cost is additive over `Tally.add`. -/
theorem cost_add (m w c : Nat) (a b : Tally) :
    cost m w c (a.add b) = cost m w c a + cost m w c b := by
  simp only [cost, Tally.add, Nat.mul_add]
  omega

/-- Marking the current segment as already counted loses at most one counted
segment. -/
theorem seg_le {X P O : Type} (d : Nat → Round X P O → Bool) :
    ∀ (rounds : List (Round X P O)) (t : Nat) (prev : Option Nat) (seen : Bool),
      segDisagree d t prev seen rounds ≤ 1 + segDisagree d t prev true rounds := by
  intro rounds
  induction rounds with
  | nil => intro t prev seen; simp [segDisagree]
  | cons rd rest ih =>
    intro t prev seen
    have h := ih (t + 1) (some rd.layout) false
    simp only [segDisagree]
    by_cases hp : prev = some rd.layout
    · cases seen <;> cases hd : d t rd <;> simp [hp] <;> omega
    · cases seen <;> cases hd : d t rd <;> simp [hp] <;> omega

/-- The runner never drops an answered probe from the record of a round. -/
theorem asked_le {X A P O : Type} [DecidableEq P] (π : Policy X A P O)
    (answer : P → O) (legal : List P) :
    ∀ (fuel budget : Nat) (h : History X P O) (asked : List (P × O)),
      asked.length ≤ (roundLoop π answer legal fuel budget h asked).asked.length := by
  intro fuel
  induction fuel with
  | zero => intro budget h asked; simp [roundLoop]
  | succ n ih =>
    intro budget h asked
    simp only [roundLoop]
    cases hπ : π h with
    | act a => exact Nat.le_refl _
    | wait => exact Nat.le_refl _
    | probe p =>
      simp only
      by_cases hp : p ∈ legal ∧ 0 < budget
      · rw [ite_eq_left hp]
        have := ih (budget - 1) (.reply p (answer p) :: h) ((p, answer p) :: asked)
        simp only [List.length_cons] at this
        omega
      · rw [ite_eq_right hp]
        exact Nat.le_refl _

/-- The four ways one round can end in two worlds that entered it with the same
history: same closing history and same decision; a paid check in both; a paid
check in the first and a wait in the second; or the reverse. -/
def Dich {X A P O : Type} (lg₁ lg₂ : RoundLog X A P O) : Prop :=
  (lg₁.hist = lg₂.hist ∧ lg₁.decision = lg₂.decision) ∨
    (1 ≤ lg₁.asked.length ∧ 1 ≤ lg₂.asked.length) ∨
    (1 ≤ lg₁.asked.length ∧ lg₂.decision = .wait) ∨
    (lg₁.decision = .wait ∧ 1 ≤ lg₂.asked.length)

/-- One round started from the SAME history in two worlds, with arbitrary
answers `ans₁ ans₂` and arbitrary remaining budgets `b₁ b₂`. -/
theorem round_dich {X A P O : Type} [DecidableEq P] (π : Policy X A P O)
    (ans₁ ans₂ : P → O) (legal : List P) (fuel b₁ b₂ : Nat) (h : History X P O) :
    Dich (roundLoop π ans₁ legal fuel b₁ h []) (roundLoop π ans₂ legal fuel b₂ h []) := by
  unfold Dich
  cases fuel with
  | zero => left; simp [roundLoop]
  | succ n =>
    simp only [roundLoop]
    cases hπ : π h with
    | act a => left; simp
    | wait => left; simp
    | probe p =>
      simp only
      have e₁ := asked_le π ans₁ legal n (b₁ - 1) (.reply p (ans₁ p) :: h) [(p, ans₁ p)]
      have e₂ := asked_le π ans₂ legal n (b₂ - 1) (.reply p (ans₂ p) :: h) [(p, ans₂ p)]
      by_cases h₁ : p ∈ legal ∧ 0 < b₁ <;> by_cases h₂ : p ∈ legal ∧ 0 < b₂
      · -- answered in both worlds: a paid check in both
        rw [ite_eq_left h₁, ite_eq_left h₂]
        exact Or.inr (Or.inl ⟨e₁, e₂⟩)
      · -- answered in the first, refused in the second
        rw [ite_eq_left h₁, ite_eq_right h₂]
        exact Or.inr (Or.inr (Or.inl ⟨e₁, rfl⟩))
      · -- refused in the first, answered in the second
        rw [ite_eq_right h₁, ite_eq_left h₂]
        exact Or.inr (Or.inr (Or.inr ⟨rfl, e₂⟩))
      · -- refused in both: the same wait at the same history
        rw [ite_eq_right h₁, ite_eq_right h₂]
        exact Or.inl ⟨rfl, rfl⟩

/-- What one round costs over the two worlds, given `Dich`: the logs close on
the same history and, if the required actions differ in this round, the round
costs at least `μ`; or the round costs at least `μ` outright. -/
theorem round_cost {R X A P O : Type} [DecidableEq A] (fam : Fam R X A P O)
    (ρ₁ ρ₂ : Nat → R) (m w c μ : Nat)
    (hc : μ ≤ 2 * c) (hw : μ ≤ 2 * w) (hm : μ ≤ m)
    (t : Nat) (rd : Round X P O) (lg₁ lg₂ : RoundLog X A P O) (hd : Dich lg₁ lg₂) :
    (lg₁.hist = lg₂.hist ∧
        (disagreeAt fam ρ₁ ρ₂ t rd = true →
          μ ≤ cost m w c (score fam (ρ₁ t) rd lg₁) +
            cost m w c (score fam (ρ₂ t) rd lg₂))) ∨
      μ ≤ cost m w c (score fam (ρ₁ t) rd lg₁) +
        cost m w c (score fam (ρ₂ t) rd lg₂) := by
  rcases hd with ⟨hh, hdec⟩ | ⟨l₁, l₂⟩ | ⟨l₁, w₂⟩ | ⟨w₁, l₂⟩
  · left
    refine ⟨hh, ?_⟩
    intro hdis
    simp only [disagreeAt, decide_eq_true_eq] at hdis
    simp only [cost, score, ← hdec]
    cases hdc : lg₁.decision with
    | wait =>
      -- the same wait in both worlds: `2 * w`
      simp [Decision.isWait]
      omega
    | act a =>
      -- the same action in both worlds: wrong in at least one of them
      by_cases ha : a = fam.act (ρ₁ t) rd.ctx
      · have ha' : a ≠ fam.act (ρ₂ t) rd.ctx := fun e => hdis (ha.symm.trans e)
        simp [mistakeAt, Decision.isWait, ha']
        omega
      · simp [mistakeAt, Decision.isWait, ha]
        omega
  · right
    have e₁ := Nat.mul_le_mul_left c l₁
    have e₂ := Nat.mul_le_mul_left c l₂
    simp only [cost, score]
    omega
  · right
    have e₁ := Nat.mul_le_mul_left c l₁
    simp only [cost, score, w₂, Decision.isWait]
    simp
    omega
  · right
    have e₂ := Nat.mul_le_mul_left c l₂
    simp only [cost, score, w₁, Decision.isWait]
    simp
    omega

/-- Strategy A. Both runs at once, generalised over the round index, the two
remaining budgets, the previous layout, the two histories and the `seen` flag.
Invariant: the current segment is already counted, or the two histories are
equal. `μ` is any amount below `2c`, `2w` and `m`. -/
theorem main {R X A P O : Type} [DecidableEq A] [DecidableEq P]
    (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O) (ρ₁ ρ₂ : Nat → R)
    (m w c μ : Nat) (hc : μ ≤ 2 * c) (hw : μ ≤ 2 * w) (hm : μ ≤ m) :
    ∀ (rounds : List (Round X P O)) (t b₁ b₂ : Nat) (prev : Option Nat)
      (h₁ h₂ : History X P O) (seen : Bool), (seen = true ∨ h₁ = h₂) →
      segDisagree (disagreeAt fam ρ₁ ρ₂) t prev seen rounds * μ ≤
        cost m w c (tallyFrom fam ρ₁ rounds t
            (runResetFrom fam k π ρ₁ rounds t b₁ prev h₁)) +
          cost m w c (tallyFrom fam ρ₂ rounds t
            (runResetFrom fam k π ρ₂ rounds t b₂ prev h₂)) := by
  intro rounds
  induction rounds with
  | nil => intro t b₁ b₂ prev h₁ h₂ seen _; simp [segDisagree]
  | cons rd rest ih =>
    intro t b₁ b₂ prev h₁ h₂ seen hinv
    simp only [runResetFrom, tallyFrom, cost_add, segDisagree]
    -- the flag and the two (possibly wiped) histories at the start of this round
    have hinv' : (if prev = some rd.layout then seen else false) = true ∨
        (if prev = some rd.layout then h₁ else []) =
          (if prev = some rd.layout then h₂ else []) := by
      by_cases hp : prev = some rd.layout
      · simpa [hp] using hinv
      · right; simp [hp]
    generalize (if prev = some rd.layout then seen else false) = seen' at hinv' ⊢
    generalize (if prev = some rd.layout then h₁ else []) = g₁ at hinv' ⊢
    generalize (if prev = some rd.layout then h₂ else []) = g₂ at hinv' ⊢
    -- this round: nothing owed, or the dichotomy on the two logs
    have hrc : seen' = true ∨ Dich
        (roundLoop π (fam.resp (ρ₁ t)) rd.legal k b₁
          (.start rd.layout rd.ctx rd.legal rd.reports :: g₁) [])
        (roundLoop π (fam.resp (ρ₂ t)) rd.legal k b₂
          (.start rd.layout rd.ctx rd.legal rd.reports :: g₂) []) := by
      rcases hinv' with hs | hg
      · exact Or.inl hs
      · subst hg
        exact Or.inr (round_dich π _ _ rd.legal k b₁ b₂ _)
    generalize roundLoop π (fam.resp (ρ₁ t)) rd.legal k b₁
      (.start rd.layout rd.ctx rd.legal rd.reports :: g₁) [] = lg₁ at hrc ⊢
    generalize roundLoop π (fam.resp (ρ₂ t)) rd.legal k b₂
      (.start rd.layout rd.ctx rd.legal rd.reports :: g₂) [] = lg₂ at hrc ⊢
    -- the rest of the episode with the current segment counted
    have ihT := ih (t + 1) (b₁ - lg₁.asked.length) (b₂ - lg₂.asked.length)
      (some rd.layout) lg₁.hist lg₂.hist true (Or.inl rfl)
    rcases hrc with hs | hd
    · -- the segment is already counted: this round owes nothing
      subst hs
      simp
      omega
    · have hrc := round_cost fam ρ₁ ρ₂ m w c μ hc hw hm t rd lg₁ lg₂ hd
      cases seen' with
      | true => simp; omega
      | false =>
        cases hdis : disagreeAt fam ρ₁ ρ₂ t rd with
        | true =>
          -- first differing round of the segment: it is counted here, and the
          -- round costs at least `μ` either way
          have hμ : μ ≤ cost m w c (score fam (ρ₁ t) rd lg₁) +
              cost m w c (score fam (ρ₂ t) rd lg₂) := by
            rcases hrc with ⟨_, hh⟩ | hh
            · exact hh hdis
            · exact hh
          simp [Nat.add_mul]
          omega
        | false =>
          rcases hrc with ⟨hh, _⟩ | hh
          · -- nothing owed and the histories are still equal
            have ihF := ih (t + 1) (b₁ - lg₁.asked.length) (b₂ - lg₂.asked.length)
              (some rd.layout) lg₁.hist lg₂.hist false (Or.inr hh)
            simp
            omega
          · -- the histories may have parted, but the round has paid `μ`:
            -- bank it against the one segment `seg_le` gives up
            have hle := seg_le (disagreeAt fam ρ₁ ρ₂) rest (t + 1) (some rd.layout) false
            have hmul := Nat.mul_le_mul_right μ hle
            rw [Nat.add_mul] at hmul
            simp
            omega

end L7

theorem local_lower_bound : LocalTarget := by
  intro R X A P O _ _ _ fam B k π rounds ρ₁ ρ₂ m w c
  exact L7.main fam k π ρ₁ ρ₂ m w c (min (2 * c) (min (2 * w) m))
    (by omega) (by omega) (by omega) rounds 0 B B none [] [] false (Or.inr rfl)

end F4HiddenRule
