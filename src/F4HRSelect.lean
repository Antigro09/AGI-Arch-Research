import F4HRStatements

/-!
# H2 · `select_spec` — LEAF, PROPOSED (Strategy A; awaiting falsifier and verifier)

Statement: `F4HiddenRule.SelectTarget` (frozen in `F4HRStatements`).
Assumptions: none on the family; candidate lists are arbitrary.
Depends on: nothing.

Strategy A. Unfold and simplify: `mem_cands` by `List.mem_filter`,
`Bool.and_eq_true`, `List.all_eq_true`, `decide_eq_true_eq`; `cands_reply` by
`List.filter_filter` and `List.filter_congr`; `shrink` from `cands_reply`,
`useful_spec` and a strict `length_filter` lemma (one of the two separated
candidates fails the reply test); `pick_some` / `pick_none` by a `foldl`
invariant "the accumulator is `none` or a member of the filtered menu";
`consensus_*` by cases on the list.
Strategy B. Replace each fold by an explicit recursive specification first
(`pickProbe` as argmin over the filtered menu by list induction; `useful` as a
nested `∃`), prove the recursive forms equal to the folds once, and derive all
fields from the recursive forms.

Refuted by: a menu and candidate list where `pickProbe` returns a probe that
is off the menu or not useful, or returns `none` although a legal probe is
useful; a candidate list with two different required actions on which
`consensus` returns an action.

Proof (Strategy A). Helpers live in `F4HiddenRule.H2`.
* `length_filter_lt`: a filter that rejects a member is strictly shorter.
* `exists_of_all_ne_true`: if `all q` is not `true`, `q` rejects a member.
* `step` names the function folded by `pickProbe`; `pickProbe_eq` is `rfl`.
* `foldl_step_some`: started at `some q`, the fold returns `some p` with
  `p = q` or `p` a member of the list. `foldl_step_none_some` and
  `foldl_step_none_none` are the two consequences for a start at `none`.
* One lemma per field of `SelectFacts`, with the field's own statement.
-/

namespace F4HiddenRule

namespace H2

/-- A filter that rejects a member is strictly shorter. -/
theorem length_filter_lt {α : Type} (q : α → Bool) :
    ∀ (l : List α) (a : α), a ∈ l → q a = false → (l.filter q).length < l.length
  | [], a, h, _ => by cases h
  | b :: l, a, h, hq => by
    rcases List.mem_cons.mp h with rfl | h'
    · have hle := List.length_filter_le q l
      simp only [List.filter_cons, hq, List.length_cons]
      exact Nat.lt_succ_of_le hle
    · have ih := length_filter_lt q l a h' hq
      cases hb : q b
      · have hle := List.length_filter_le q l
        simp only [List.filter_cons, hb, List.length_cons]
        exact Nat.lt_succ_of_le hle
      · simp only [List.filter_cons, hb, List.length_cons]
        exact Nat.succ_lt_succ ih

/-- A list on which `all q` is not `true` has a member that `q` rejects. -/
theorem exists_of_all_ne_true {α : Type} (q : α → Bool) :
    ∀ (l : List α), ¬ l.all q = true → ∃ a ∈ l, q a = false
  | [], h => absurd rfl h
  | b :: l, h => by
    cases hb : q b
    · exact ⟨b, List.mem_cons_self .., hb⟩
    · have hl : ¬ l.all q = true := fun hl =>
        h (by simp only [List.all_cons, hb, hl, Bool.and_self])
      obtain ⟨a, ha, hqa⟩ := exists_of_all_ne_true q l hl
      exact ⟨a, List.mem_cons_of_mem _ ha, hqa⟩

/-- The function folded by `pickProbe`, for an arbitrary score. -/
def step {α : Type} (score : α → Nat) (best : Option α) (p : α) : Option α :=
  match best with
  | none => some p
  | some q => if score p < score q then some p else some q

/-- Started at `some q`, the fold returns `q` or a member of the list. -/
theorem foldl_step_some {α : Type} (score : α → Nat) :
    ∀ (l : List α) (q : α), ∃ p, l.foldl (step score) (some q) = some p ∧ (p = q ∨ p ∈ l)
  | [], q => ⟨q, rfl, Or.inl rfl⟩
  | a :: l, q => by
    simp only [List.foldl_cons, step]
    split
    · obtain ⟨p, hp, hmem⟩ := foldl_step_some score l a
      refine ⟨p, hp, ?_⟩
      rcases hmem with rfl | h
      · exact Or.inr (List.mem_cons_self ..)
      · exact Or.inr (List.mem_cons_of_mem _ h)
    · obtain ⟨p, hp, hmem⟩ := foldl_step_some score l q
      refine ⟨p, hp, ?_⟩
      rcases hmem with rfl | h
      · exact Or.inl rfl
      · exact Or.inr (List.mem_cons_of_mem _ h)

/-- Started at `none`, a result `some p` is a member of the list. -/
theorem foldl_step_none_some {α : Type} (score : α → Nat) (l : List α) (p : α)
    (h : l.foldl (step score) none = some p) : p ∈ l := by
  cases l with
  | nil => cases h
  | cons a l =>
    simp only [List.foldl_cons, step] at h
    obtain ⟨p', hp', hmem⟩ := foldl_step_some score l a
    rw [hp'] at h
    cases h
    rcases hmem with rfl | h'
    · exact List.mem_cons_self ..
    · exact List.mem_cons_of_mem _ h'

/-- Started at `none`, the result is `none` only on the empty list. -/
theorem foldl_step_none_none {α : Type} (score : α → Nat) (l : List α)
    (h : l.foldl (step score) none = none) : l = [] := by
  cases l with
  | nil => rfl
  | cons a l =>
    simp only [List.foldl_cons, step] at h
    obtain ⟨p', hp', _⟩ := foldl_step_some score l a
    rw [hp'] at h
    cases h

/-- `pickProbe` is the fold of `step` over the useful part of the menu. -/
theorem pickProbe_eq {R X A P O : Type} [DecidableEq A] [DecidableEq O]
    (fam : Fam R X A P O) (cs : List R) (legal : List P) :
    pickProbe fam cs legal =
      (legal.filter (useful fam cs)).foldl (step (worstCell fam cs)) none := rfl

theorem mem_cands {R X A P O : Type} [DecidableEq O]
    (fam : Fam R X A P O) (f : Nat) (ev : Ev P O) (r : R) :
    r ∈ cands fam f ev ↔ Supported fam f ev r := by
  simp only [cands, candsBy, Supported, agrees, List.mem_filter, Bool.and_eq_true,
    List.all_eq_true, decide_eq_true_eq]

theorem cands_reply {R X A P O : Type} [DecidableEq O]
    (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (reports : List (Report P O)) (p : P) (o : O) :
    cands fam f ⟨(p, o) :: replies, reports⟩ =
      (cands fam f ⟨replies, reports⟩).filter fun r => decide (fam.resp r p = o) := by
  simp only [cands, candsBy, agrees, List.filter_filter, List.all_cons]
  apply List.filter_congr
  intro r _
  simp only [Bool.and_assoc]

theorem useful_spec {R X A P O : Type} [DecidableEq A] [DecidableEq O]
    (fam : Fam R X A P O) (cs : List R) (p : P) :
    useful fam cs p = true ↔
      ∃ r₁ ∈ cs, ∃ r₂ ∈ cs, fam.resp r₁ p ≠ fam.resp r₂ p ∧
        ∃ x ∈ fam.ctxs, fam.act r₁ x ≠ fam.act r₂ x := by
  simp only [useful, actSplit, List.any_eq_true, Bool.and_eq_true, decide_eq_true_eq]

theorem shrink {R X A P O : Type} [DecidableEq A] [DecidableEq O]
    (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (reports : List (Report P O)) (p : P) (o : O)
    (h : useful fam (cands fam f ⟨replies, reports⟩) p = true) :
    (cands fam f ⟨(p, o) :: replies, reports⟩).length <
      (cands fam f ⟨replies, reports⟩).length := by
  rw [cands_reply]
  obtain ⟨r₁, h₁, r₂, h₂, hne, _⟩ := (useful_spec fam _ p).mp h
  by_cases h1 : fam.resp r₁ p = o
  · have h2 : fam.resp r₂ p ≠ o := fun h2 => hne (h1.trans h2.symm)
    exact length_filter_lt _ _ r₂ h₂ (decide_eq_false h2)
  · exact length_filter_lt _ _ r₁ h₁ (decide_eq_false h1)

theorem pick_some {R X A P O : Type} [DecidableEq A] [DecidableEq O]
    (fam : Fam R X A P O) (cs : List R) (legal : List P) (p : P)
    (h : pickProbe fam cs legal = some p) : p ∈ legal ∧ useful fam cs p = true := by
  rw [pickProbe_eq] at h
  exact List.mem_filter.mp (foldl_step_none_some _ _ _ h)

theorem pick_none {R X A P O : Type} [DecidableEq A] [DecidableEq O]
    (fam : Fam R X A P O) (cs : List R) (legal : List P)
    (h : pickProbe fam cs legal = none) : ∀ p ∈ legal, useful fam cs p = false := by
  rw [pickProbe_eq] at h
  have hnil := foldl_step_none_none _ _ h
  intro p hp
  cases hu : useful fam cs p
  · rfl
  · have hmem : p ∈ legal.filter (useful fam cs) := List.mem_filter.mpr ⟨hp, hu⟩
    rw [hnil] at hmem
    cases hmem

theorem consensus_some {R X A P O : Type} [DecidableEq A]
    (fam : Fam R X A P O) (cs : List R) (x : X) (a : A)
    (h : consensus fam cs x = some a) : ∀ r ∈ cs, fam.act r x = a := by
  cases cs with
  | nil => cases h
  | cons r₀ rest =>
    simp only [consensus] at h
    split at h
    · rename_i hall
      cases h
      intro r hr
      rcases List.mem_cons.mp hr with rfl | hr'
      · rfl
      · exact of_decide_eq_true (List.all_eq_true.mp hall r hr')
    · cases h

theorem consensus_none {R X A P O : Type} [DecidableEq A]
    (fam : Fam R X A P O) (cs : List R) (x : X)
    (h : consensus fam cs x = none) :
    cs = [] ∨ ∃ r₁ ∈ cs, ∃ r₂ ∈ cs, fam.act r₁ x ≠ fam.act r₂ x := by
  cases cs with
  | nil => exact Or.inl rfl
  | cons r₀ rest =>
    simp only [consensus] at h
    split at h
    · cases h
    · rename_i hall
      obtain ⟨r', hr', hne⟩ := exists_of_all_ne_true _ _ hall
      exact Or.inr ⟨r', List.mem_cons_of_mem _ hr', r₀, List.mem_cons_self ..,
        of_decide_eq_false hne⟩

end H2

theorem select_spec : SelectTarget := by
  intro R X A P O _ _ _
  exact
    { mem_cands := H2.mem_cands
      cands_reply := H2.cands_reply
      shrink := H2.shrink
      useful_spec := H2.useful_spec
      pick_some := H2.pick_some
      pick_none := H2.pick_none
      consensus_some := H2.consensus_some
      consensus_none := H2.consensus_none }

end F4HiddenRule
