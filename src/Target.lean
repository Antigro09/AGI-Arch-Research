import Std

/-!
# Phase 1: checkpointed scoped online adaptation

Mathematical blueprint:
* A parameter state is a map from scoped keys to exact integer coordinates. A
  trusted feedback stream can supply explicit, ordered coordinate edits while
  inference continues. Generation itself is not a learning event.
* Execute the edit at its keyed coordinate, prove the frame rule elsewhere,
  then sum the contributions by induction on the committed edit stream.
* Exact checkpoints preserve the state at a split. The replay append law lets
  us compare resumption with uninterrupted execution, without retaining the
  dialogue or rerunning the prefix.
* A protected coordinate cannot be touched by any edit in the stream. A taught
  readout differs precisely when its accumulated edit is nonzero. The simple
  readout here is the coordinate itself, not an arbitrary network prediction.
* This contract assumes admitted edits and lossless serialization; it does
  not construct the lesson proposer or validate real I/O, persistence under
  hardware faults, neural generalization, or physically infinite storage.
-/

namespace ArchitectureBlueprint

abbrev Weights (Key : Type) := Key → Int

structure Edit (Key : Type) where
  key : Key
  amount : Int

def applyEdit {Key : Type} [DecidableEq Key] (w : Weights Key) (e : Edit Key) :
    Weights Key :=
  fun k => if k = e.key then w k + e.amount else w k

def applyAll {Key : Type} [DecidableEq Key] (w : Weights Key) :
    List (Edit Key) → Weights Key
  | [] => w
  | e :: es => applyAll (applyEdit w e) es

def netEdit {Key : Type} [DecidableEq Key] (k : Key) : List (Edit Key) → Int
  | [] => 0
  | e :: es => (if k = e.key then e.amount else 0) + netEdit k es

theorem applyEdit_hit {Key : Type} [DecidableEq Key]
    (w : Weights Key) (e : Edit Key) :
    applyEdit w e e.key = w e.key + e.amount := by
  simp [applyEdit]

theorem applyEdit_miss {Key : Type} [DecidableEq Key]
    (w : Weights Key) (e : Edit Key) (k : Key) (hne : k ≠ e.key) :
    applyEdit w e k = w k := by
  unfold applyEdit
  exact ite_eq_right hne

theorem replay_coordinate {Key : Type} [DecidableEq Key]
    (w : Weights Key) (edits : List (Edit Key)) (k : Key) :
    applyAll w edits k = w k + netEdit k edits := by
  induction edits generalizing w with
  | nil => simp [applyAll, netEdit]
  | cons e es ih =>
    rw [applyAll, ih (applyEdit w e), netEdit]
    by_cases h : k = e.key
    · subst k
      simp [applyEdit_hit, Int.add_assoc]
    · simp [h, applyEdit_miss w e k h]

theorem netEdit_zero_of_untouched {Key : Type} [DecidableEq Key]
    (edits : List (Edit Key)) (k : Key)
    (h : ∀ e ∈ edits, k ≠ e.key) :
    netEdit k edits = 0 := by
  induction edits with
  | nil => rfl
  | cons e es ih =>
    have hhead : k ≠ e.key := h e (by simp)
    have htail : ∀ x ∈ es, k ≠ x.key :=
      fun x hx => h x (List.mem_cons.mpr (Or.inr hx))
    simp [netEdit, hhead, ih htail]

theorem replay_append {Key : Type} [DecidableEq Key]
    (w : Weights Key) (before after : List (Edit Key)) :
    applyAll (applyAll w before) after = applyAll w (before ++ after) := by
  induction before generalizing w with
  | nil => rfl
  | cons e es ih => exact ih (applyEdit w e)

theorem checkpoint_replay {Key Snapshot : Type} [DecidableEq Key]
    (save : Weights Key → Snapshot) (restore : Snapshot → Weights Key)
    (roundtrip : ∀ v, restore (save v) = v)
    (w : Weights Key) (before after : List (Edit Key)) :
    applyAll (restore (save (applyAll w before))) after =
      applyAll w (before ++ after) := by
  rw [roundtrip]
  exact replay_append w before after

theorem readout_changed_iff {Key : Type} [DecidableEq Key]
    (w : Weights Key) (edits : List (Edit Key)) (k : Key) :
    (applyAll w edits k ≠ w k) ↔ netEdit k edits ≠ 0 := by
  rw [replay_coordinate w edits k]
  omega

/-- Any exact checkpoint split preserves replay and the protected readouts;
    the taught readout changes exactly when its total committed edit is nonzero. -/
theorem checkpointed_scoped_online_adaptation
    {Key Snapshot : Type} [DecidableEq Key]
    (save : Weights Key → Snapshot) (restore : Snapshot → Weights Key)
    (roundtrip : ∀ v, restore (save v) = v)
    (w : Weights Key) (before after : List (Edit Key))
    (isProtected : Key → Prop)
    (noTouch : ∀ k, isProtected k → ∀ e ∈ before ++ after, k ≠ e.key)
    (taught : Key) :
    let resumed := applyAll (restore (save (applyAll w before))) after
    resumed = applyAll w (before ++ after) ∧
      (∀ k, isProtected k → resumed k = w k) ∧
      ((resumed taught ≠ w taught) ↔ netEdit taught (before ++ after) ≠ 0) := by
  dsimp only
  have hr := checkpoint_replay save restore roundtrip w before after
  refine ⟨hr, ?_, ?_⟩
  · intro k hk
    rw [hr, replay_coordinate, netEdit_zero_of_untouched (before ++ after) k (noTouch k hk)]
    exact Int.add_zero _
  · rw [hr]
    exact readout_changed_iff w (before ++ after) taught

#print axioms checkpointed_scoped_online_adaptation

end ArchitectureBlueprint

/-!
## F1–F6: independent frontier research targets, in roadmap order

These are named propositions, not assumed theorems. Each models a deterministic
finite first milestone; stochastic rates, concrete environment classes, and
nonvacuous separation witnesses must be established in the relevant proof phase.
No frontier declaration is a dependency of R0.
-/
namespace FrontierBlueprint

structure OnlineRound (Action Feedback : Type) where
  loss : Action → Nat
  feedback : Action → Feedback
  price : Action → Nat

structure OnlineController (Action Feedback : Type) (bits coordinates : Nat) where
  initial : Fin (2 ^ bits)
  weights : Fin (2 ^ bits) → Fin coordinates → Int
  choose : Fin (2 ^ bits) → Action
  learn : Fin (2 ^ bits) → Action → Feedback → Fin (2 ^ bits)

def runOnline {Action Feedback : Type} {bits coordinates : Nat}
    (c : OnlineController Action Feedback bits coordinates)
    (state : Fin (2 ^ bits)) :
    List (OnlineRound Action Feedback) → Nat × Fin (2 ^ bits)
  | [] => (0, state)
  | r :: rs =>
    let a := c.choose state
    let (later, final) := runOnline c (c.learn state a (r.feedback a)) rs
    (r.loss a + r.price a + later, final)

def scheduleCost {Action Feedback : Type}
    (rs : List (OnlineRound Action Feedback)) (as : List Action) : Nat :=
  (rs.zip as).foldl (fun total (r, a) => total + r.loss a + r.price a) 0

def switches {Action : Type} [DecidableEq Action] : List Action → Nat
  | [] => 0
  | [_] => 0
  | a :: b :: rest => (if a = b then 0 else 1) + switches (b :: rest)

/-- F1: one finite-state controller must meet the same bound at every tested
    prefix, compete with a switching comparator, preserve the declared tests,
    and actually change a weight on a designated informative stream. -/
def F1OnlineRetentionTarget {Action Feedback : Type} [DecidableEq Action]
    (bits coordinates maxSwitches : Nat)
    (admissible : List (OnlineRound Action Feedback) → Prop)
    (informative : List (OnlineRound Action Feedback))
    (retention : (Fin coordinates → Int) → (Fin coordinates → Int) → Nat)
    (regretBound retentionBound : Nat → Nat) : Prop :=
  ∃ c : OnlineController Action Feedback bits coordinates,
    admissible informative ∧
    c.weights (runOnline c c.initial informative).2 ≠ c.weights c.initial ∧
    ∀ rs, admissible rs → ∀ n, n ≤ rs.length →
      let segment := rs.take n
      let result := runOnline c c.initial segment
      retention (c.weights c.initial) (c.weights result.2) ≤ retentionBound n ∧
      ∀ as : List Action, as.length = n → switches as ≤ maxSwitches →
        result.1 ≤ scheduleCost segment as + regretBound n

/-- Probing is a contingent tree. A goal may be known before selecting the tree
    or passed only to its terminal decision. The evaluator, not the policy, sees the world. -/
inductive ProbeTree (Query Reply Goal Decision : Type) where
  | commit : (Goal → Decision) → ProbeTree Query Reply Goal Decision
  | probe : Query → (Reply → ProbeTree Query Reply Goal Decision) →
      ProbeTree Query Reply Goal Decision

structure ProbeProblem (World Query Reply Goal Decision : Type) where
  answer : World → Query → Reply
  price : Query → Nat
  regret : World → Goal → Decision → Nat

def runProbe {World Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (w : World) (g : Goal) :
    Nat → ProbeTree Query Reply Goal Decision → Option Nat
  | _, .commit d => some (p.regret w g (d g))
  | 0, .probe _ _ => none
  | n + 1, .probe q k =>
    (runProbe p w g n (k (p.answer w q))).map (· + p.price q)

def probeMeets {World Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (w : World) (g : Goal) (fuel limit : Nat)
    (tree : ProbeTree Query Reply Goal Decision) : Prop :=
  ∃ cost, runProbe p w g fuel tree = some cost ∧ cost ≤ limit

/-- F2: the risk level is attainable and no B-bit encoder with the same
    retrieval cap can meet any smaller uniform loss-plus-price level.
    The encoder does not see the new goal or the hidden world. -/
def F2MemoryFrontierTarget {World History Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (publicHistory : World → History) (bits probeBudget frontier : Nat) : Prop :=
  (∃ encode : History → Fin (2 ^ bits),
    ∃ recover : Fin (2 ^ bits) → Goal → ProbeTree Query Reply Goal Decision,
      ∀ w g, probeMeets p w g probeBudget frontier (recover (encode (publicHistory w)) g)) ∧
  ∀ k, k < frontier →
    ∀ encode : History → Fin (2 ^ bits),
    ∀ recover : Fin (2 ^ bits) → Goal → ProbeTree Query Reply Goal Decision,
      ∃ w g, ¬ probeMeets p w g probeBudget k (recover (encode (publicHistory w)) g)

/-- F3: a transfer procedure using only public source evidence meets a common
    loss cap on an explicitly held-out mechanism class, while every cold learner
    fails at a strictly larger probe budget. The family must be instantiated
    independently; this definition supplies no oracle factor labels. -/
def F3CausalTransferTarget {World Source Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (sourceEvidence : World → Source) (heldOut : World → Prop)
    (warmBudget coldBudget lossCap : Nat) : Prop :=
  warmBudget < coldBudget ∧
  (∃ warm : Source → Goal → ProbeTree Query Reply Goal Decision,
    ∀ w, heldOut w → ∀ g,
      probeMeets p w g warmBudget lossCap (warm (sourceEvidence w) g)) ∧
  ∀ cold : Goal → ProbeTree Query Reply Goal Decision,
    ∃ w g, heldOut w ∧ ¬ probeMeets p w g coldBudget lossCap (cold g)

/-- F4: a controlled intervention plus public multimodal evidence suffices
    at a priced bound, while no passive decoder of the same views can match it.
    Dependence, aliasing, and legal anchors belong to the problem instance. -/
def F4GroundingTarget {World ViewA ViewB Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (viewA : World → ViewA) (viewB : World → ViewB)
    (anchorBudget lossCap : Nat) : Prop :=
  (∃ active : ViewA → ViewB → Goal → ProbeTree Query Reply Goal Decision,
    ∀ w g, probeMeets p w g anchorBudget lossCap (active (viewA w) (viewB w) g)) ∧
  ∀ passive : ViewA → ViewB → Goal → Decision,
    ∃ w g, lossCap < p.regret w g (passive (viewA w) (viewB w) g)

inductive Move (Action Probe Recall Revision : Type) where
  | act : Action → Move Action Probe Recall Revision
  | sense : Probe → Move Action Probe Recall Revision
  | recall : Recall → Move Action Probe Recall Revision
  | revise : Revision → Move Action Probe Recall Revision

structure HorizonProblem (State Command Observation : Type) where
  observe : State → Observation
  transition : State → Command → State × Nat
  legal : State → Command → Prop

abbrev HorizonPolicy (Command Observation : Type) :=
  Observation → List (Command × Observation) → Command

def runHorizon {State Command Observation : Type}
    (p : HorizonProblem State Command Observation)
    (policy : HorizonPolicy Command Observation) :
    Nat → State → List (Command × Observation) → Nat
  | 0, _, _ => 0
  | n + 1, s, hist =>
    let cmd := policy (p.observe s) hist
    let (next, cost) := p.transition s cmd
    cost + runHorizon p policy n next ((cmd, p.observe next) :: hist)

def horizonLegal {State Command Observation : Type}
    (p : HorizonProblem State Command Observation)
    (policy : HorizonPolicy Command Observation) :
    Nat → State → List (Command × Observation) → Prop
  | 0, _, _ => True
  | n + 1, s, hist =>
    let cmd := policy (p.observe s) hist
    let next := (p.transition s cmd).1
    p.legal s cmd ∧ horizonLegal p policy n next ((cmd, p.observe next) :: hist)

/-- F5: the same legal policy acts, senses, recalls, or revises across all
    tested prefixes. State transitions include time, resource, and goal effects;
    the cost is actual transition cost, not a proposal score. -/
def F5BudgetedHorizonTarget {State Observation Action Probe Recall Revision : Type}
    (p : HorizonProblem State (Move Action Probe Recall Revision) Observation)
    (initial : State → Prop)
    (reference : HorizonPolicy (Move Action Probe Recall Revision) Observation)
    (slack : Nat → Nat) : Prop :=
  (∃ s, initial s) ∧
  (∀ s, initial s → ∀ n, horizonLegal p reference n s []) ∧
  ∃ policy : HorizonPolicy (Move Action Probe Recall Revision) Observation,
    ∀ s, initial s → ∀ n,
      horizonLegal p policy n s [] ∧
      runHorizon p policy n s [] ≤ runHorizon p reference n s [] + slack n

/-- F6: specify an executable cost model before proving a separation. All three
    fields must be measured under the same task distribution and permissions. -/
structure ResourceOutcome where
  regret : Nat
  otherResources : Nat
  principalCost : Nat

/-- F6: on a growing family, an integrated algorithm has a widening factor
    advantage in the principal resource at the same regret and secondary cap.
    A feasible nonempty restricted baseline class and positive integrated cost
    rule out trivial universal comparisons and multiplication by zero. -/
def F6IntegratedSeparationTarget {Algorithm : Type}
    (measure : Nat → Algorithm → ResourceOutcome)
    (integratedClass restrictedClass : Algorithm → Prop)
    (regretCap otherCap factor : Nat → Nat) (start : Nat) : Prop :=
  (∀ bound, ∃ threshold, start ≤ threshold ∧ ∀ n, threshold ≤ n → bound < factor n) ∧
  ∃ integrated, integratedClass integrated ∧ ∀ n, start ≤ n →
    let v := measure n integrated
    1 < factor n ∧ 0 < v.principalCost ∧
    v.regret ≤ regretCap n ∧ v.otherResources ≤ otherCap n ∧
    (∃ base, restrictedClass base ∧
      (measure n base).regret ≤ regretCap n ∧ (measure n base).otherResources ≤ otherCap n) ∧
    ∀ base, restrictedClass base →
      (measure n base).regret ≤ regretCap n →
      (measure n base).otherResources ≤ otherCap n →
      factor n * v.principalCost ≤ (measure n base).principalCost

end FrontierBlueprint

namespace FrontierBlueprint

/-! F1 activation slice: one drifting binary skill with delayed exact feedback.
The prediction function sees only the clock and arrived labels, never the
simulated pending queue. This is the audit model for the first bound, not yet
the finite-state implementation or a guarantee for stochastic feedback. -/
abbrev BinaryPredictor := Nat → List Bool → Bool

def lastArrived : BinaryPredictor := fun _ arrived => arrived.getLastD false

def delayedMistakesFrom (predict : BinaryPredictor) (delay : Nat) :
    List Bool → List Bool → Nat
  | _, [] => 0
  | past, current :: rest =>
      let arrived := past.take (past.length - delay)
      let guess := predict past.length arrived
      (if guess = current then 0 else 1) +
        delayedMistakesFrom predict delay (past ++ [current]) rest

def delayedMistakes (predict : BinaryPredictor) (delay : Nat)
    (labels : List Bool) : Nat :=
  delayedMistakesFrom predict delay [] labels

/-- F1.1: last-arrived is bounded on each prefix; immediate feedback has a
    matching deterministic minimax lower bound. No proof is assumed here. -/
def F1DelayedSwitchBenchmarkTarget : Prop :=
  (∀ (delay : Nat) (labels : List Bool) (n : Nat), n ≤ labels.length →
    delayedMistakes lastArrived delay (labels.take n) ≤
      min n ((delay + 1) * (switches (labels.take n) + 1))) ∧
  (∀ (predict : BinaryPredictor) (horizon changes : Nat),
    ∃ labels : List Bool, labels.length = horizon ∧ switches labels ≤ changes ∧
      min horizon (changes + 1) ≤ delayedMistakes predict 0 labels)

end FrontierBlueprint

namespace FrontierBlueprint

/-- One prediction sees the clock and precisely the prefix surviving the delay. -/
theorem delayedMistakesFrom_cons (predict : BinaryPredictor) (delay : Nat)
    (past : List Bool) (current : Bool) (rest : List Bool) :
    delayedMistakesFrom predict delay past (current :: rest) =
      (if predict past.length (past.take (past.length - delay)) = current then 0 else 1) +
        delayedMistakesFrom predict delay (past ++ [current]) rest := rfl

/-- At clock `t` of a fixed stream, the evaluator gives the predictor
    exactly the first `t - delay` labels. -/
theorem delayedMistakesFrom_at_round (predict : BinaryPredictor) (delay t : Nat)
    (labels : List Bool) (current : Bool) (rest : List Bool)
    (ht : t ≤ labels.length) (hrest : labels.drop t = current :: rest) :
    delayedMistakesFrom predict delay (labels.take t) (labels.drop t) =
      (if predict t (labels.take (t - delay)) = current then 0 else 1) +
        delayedMistakesFrom predict delay (labels.take t ++ [current]) rest := by
  rw [hrest, delayedMistakesFrom_cons]
  simp [List.length_take, List.take_take, Nat.min_eq_left ht,
    Nat.min_eq_left (Nat.sub_le t delay)]

/-- Each remaining label contributes at most one mistake, for any prior history. -/
theorem delayedMistakesFrom_le_length (predict : BinaryPredictor) (delay : Nat)
    (past rest : List Bool) : delayedMistakesFrom predict delay past rest ≤ rest.length := by
  induction rest generalizing past with
  | nil => simp [delayedMistakesFrom]
  | cons current rest ih =>
    rw [delayedMistakesFrom_cons, List.length_cons]
    have htail := ih (past ++ [current])
    split <;> omega

theorem delayedMistakes_le_length (predict : BinaryPredictor) (delay : Nat)
    (labels : List Bool) : delayedMistakes predict delay labels ≤ labels.length :=
  delayedMistakesFrom_le_length predict delay [] labels

end FrontierBlueprint

namespace FrontierBlueprint

/-- If adjacent labels agree everywhere in an interval, its endpoints agree. -/
theorem eq_of_no_adjacent_switch (label : Nat → Bool) (lo hi : Nat) (hle : lo ≤ hi)
    (h : ∀ s, lo < s → s ≤ hi → label (s - 1) = label s) :
    label lo = label hi := by
  induction hi with
  | zero =>
    have hlo : lo = 0 := by omega
    rw [hlo]
  | succ k ih =>
    by_cases hlast : lo = k + 1
    · rw [hlast]
    · have hprev := ih (by omega) (fun s hs hsk => h s hs (by omega))
      exact hprev.trans (by simpa using h (k + 1) (by omega) (by omega))

/-- Past the default window, the last delivered label has index `t - (delay + 1)`. -/
theorem lastArrived_at_round (delay t : Nat) (labels : List Bool)
    (ht : t < labels.length) (hdel : delay < t) :
    lastArrived t (labels.take (t - delay)) = (labels[t - (delay + 1)]?).getD false := by
  have hlen : t - delay ≤ labels.length := by omega
  have hidx : t - (delay + 1) < t - delay := by omega
  simp only [lastArrived, List.getLastD_eq_getLast?, List.getLast?_eq_getElem?,
    List.length_take, Nat.min_eq_left hlen, Nat.sub_sub, List.getElem?_take_of_lt hidx]

/-- A mistake after feedback begins has an actual adjacent switch with right endpoint
    strictly after the delivered index and no later than the current round. -/
theorem lastArrived_mistake_has_switch (delay t : Nat) (labels : List Bool)
    (ht : t < labels.length) (hdel : delay < t)
    (hm : lastArrived t (labels.take (t - delay)) ≠ (labels[t]?).getD false) :
    ∃ s, t - (delay + 1) < s ∧ s ≤ t ∧ (labels[s - 1]?).getD false ≠ (labels[s]?).getD false := by
  rw [lastArrived_at_round delay t labels ht hdel] at hm
  apply Classical.byContradiction
  intro hnone
  apply hm
  apply eq_of_no_adjacent_switch (fun i => (labels[i]?).getD false) _ _ (by omega)
  intro s hs hst
  exact Classical.byContradiction (fun hne => hnone ⟨s, hs, hst, hne⟩)

end FrontierBlueprint

namespace FrontierBlueprint.F1Window

/-- Sum the weights of the zero-based rounds strictly before `n`. -/
def sumBefore : Nat → (Nat → Nat) → Nat
  | 0, _ => 0
  | n + 1, f => sumBefore n f + f n

private theorem sum_zero (n : Nat) : sumBefore n (fun _ => 0) = 0 := by
  induction n with
  | zero => rfl
  | succ n ih => simp [sumBefore, ih]

private theorem sum_mono (n : Nat) (f g : Nat → Nat) (h : ∀ i, i < n → f i ≤ g i) :
    sumBefore n f ≤ sumBefore n g := by
  induction n with
  | zero => exact Nat.le_refl _
  | succ n ih =>
    exact Nat.add_le_add (ih (fun i hi => h i (by omega))) (h n (by omega))

private theorem term_le_sum (n s : Nat) (f : Nat → Nat) (hs : s < n) :
    f s ≤ sumBefore n f := by
  induction n with
  | zero => omega
  | succ n ih =>
    change f s ≤ sumBefore n f + f n
    by_cases h : s = n
    · subst s; omega
    · have := ih (by omega)
      omega

private theorem sum_add (n : Nat) (f g : Nat → Nat) :
    sumBefore n (fun i => f i + g i) = sumBefore n f + sumBefore n g := by
  induction n with
  | zero => rfl
  | succ n ih => simp only [sumBefore, ih]; omega

private theorem sum_mul (n k : Nat) (f : Nat → Nat) :
    sumBefore n (fun i => f i * k) = sumBefore n f * k := by
  induction n with
  | zero => simp [sumBefore]
  | succ n ih => simp [sumBefore, ih, Nat.add_mul]

private theorem sum_swap (n m : Nat) (f : Nat → Nat → Nat) :
    sumBefore n (fun i => sumBefore m (f i)) =
    sumBefore m (fun j => sumBefore n (fun i => f i j)) := by
  induction n with
  | zero => simp [sumBefore, sum_zero]
  | succ n ih =>
    simp only [sumBefore, ih, sum_add]

/-- A switch at `s` can be charged only at rounds in `[s, s+w)`. -/
def inWindow (s w t : Nat) : Nat := if s ≤ t ∧ t < s + w then 1 else 0

theorem count_window (n s w : Nat) :
    sumBefore n (inWindow s w) = min (n - s) w := by
  induction n with
  | zero => simp [sumBefore]
  | succ n ih =>
    simp only [sumBefore, ih, inWindow]
    split <;> omega

/-- Double count the round/switch incidences. Window zero covers the default
    predictions, and each switch contributes at most `w` further incidences. -/
theorem bound (n w : Nat) (err sw : Nat → Nat)
    (one : ∀ t, t < n → err t ≤ 1)
    (cover : ∀ t, t < n → w ≤ t → err t ≠ 0 →
      ∃ s, s ≤ t ∧ t < s + w ∧ sw s ≠ 0) :
    sumBefore n err ≤ w * (sumBefore n sw + 1) := by
  let charge := fun t s => inWindow s w t * sw s
  have pointwise (t : Nat) (ht : t < n) :
      err t ≤ inWindow 0 w t + sumBefore n (charge t) := by
    have he := one t ht
    by_cases early : t < w
    · simp [inWindow, early]
      omega
    · by_cases miss : err t = 0
      · simp [miss]
      · obtain ⟨s, hst, htw, hsw⟩ := cover t ht (by omega) miss
        have term := term_le_sum n s (charge t) (by omega)
        have hcharge : charge t s = sw s := by simp [charge, inWindow, hst, htw]
        rw [hcharge] at term
        omega
  have perSwitch (s : Nat) :
      sumBefore n (fun t => charge t s) ≤ w * sw s := by
    change sumBefore n (fun t => inWindow s w t * sw s) ≤ _
    rw [sum_mul, count_window]
    exact Nat.mul_le_mul_right _ (Nat.min_le_right _ _)
  calc
    sumBefore n err ≤ sumBefore n (fun t => inWindow 0 w t + sumBefore n (charge t)) :=
      sum_mono _ _ _ pointwise
    _ = sumBefore n (inWindow 0 w) + sumBefore n (fun s => sumBefore n (fun t => charge t s)) := by
      rw [sum_add, sum_swap]
    _ ≤ w + sumBefore n (fun s => w * sw s) := by
      apply Nat.add_le_add
      · rw [count_window]; exact Nat.min_le_right _ _
      · exact sum_mono _ _ _ (fun s _ => perSwitch s)
    _ = w * (sumBefore n sw + 1) := by
      simp only [Nat.mul_comm w, sum_mul, Nat.add_mul, Nat.one_mul]
      omega

end FrontierBlueprint.F1Window

namespace FrontierBlueprint

namespace F1Window

private def errorAt (predict : BinaryPredictor) (delay : Nat) (labels : List Bool)
    (t : Nat) : Nat :=
  if predict t (labels.take (t - delay)) = (labels[t]?).getD false then 0 else 1

/-- Splitting the evaluator at any clock expresses its cost as a sum of round errors. -/
private theorem sum_errors (predict : BinaryPredictor) (delay : Nat) (labels : List Bool) :
    sumBefore labels.length (errorAt predict delay labels) = delayedMistakes predict delay labels := by
  have splitAtClock (t : Nat) (ht : t ≤ labels.length) :
      sumBefore t (errorAt predict delay labels) +
        delayedMistakesFrom predict delay (labels.take t) (labels.drop t) =
        delayedMistakes predict delay labels := by
    induction t with
    | zero => simp [sumBefore, delayedMistakes]
    | succ t ih =>
      have hlt : t < labels.length := by omega
      have step := delayedMistakesFrom_at_round predict delay t labels labels[t]
        (labels.drop (t + 1)) (by omega) (List.drop_eq_getElem_cons hlt)
      rw [← List.take_succ_eq_append_getElem hlt] at step
      rw [← ih (by omega), step, sumBefore, errorAt]
      simp [List.getElem?_eq_getElem hlt, Nat.add_assoc]
  simpa [delayedMistakesFrom] using splitAtClock labels.length (Nat.le_refl _)

/-- Right endpoints index switches. Round zero has no predecessor. -/
private def switchAt (labels : List Bool) : Nat → Nat
  | 0 => 0
  | i + 1 => if (labels[i]?).getD false = (labels[i + 1]?).getD false then 0 else 1

private theorem sum_shift (n : Nat) (f : Nat → Nat) :
    sumBefore (n + 1) f = f 0 + sumBefore n (fun i => f (i + 1)) := by
  induction n with
  | zero => simp [sumBefore]
  | succ n ih => simp only [sumBefore] at ih ⊢; omega

private theorem sum_adjacent (a : Bool) (xs : List Bool) :
    sumBefore xs.length (fun i => switchAt (a :: xs) (i + 1)) = switches (a :: xs) := by
  induction xs generalizing a with
  | nil => rfl
  | cons b xs ih =>
    rw [List.length_cons, sum_shift, switches]
    change (if a = b then 0 else 1) + sumBefore xs.length
      (fun i => switchAt (b :: xs) (i + 1)) = _
    rw [ih]

private theorem sum_switches (labels : List Bool) :
    sumBefore labels.length (switchAt labels) = switches labels := by
  cases labels with
  | nil => rfl
  | cons a xs =>
    rw [List.length_cons, sum_shift, switchAt, Nat.zero_add, sum_adjacent]

end F1Window

/-- F1.1c. The default rounds have capacity `delay + 1`. Every later error is
    covered by the window starting at an actual adjacent switch of this prefix. -/
theorem lastArrived_prefix_upper_bound (delay : Nat) (labels : List Bool) (n : Nat)
    (hn : n ≤ labels.length) :
    delayedMistakes lastArrived delay (labels.take n) ≤
      min n ((delay + 1) * (switches (labels.take n) + 1)) := by
  let segment := labels.take n
  have hlen : segment.length = n := by simp [segment, List.length_take, Nat.min_eq_left hn]
  apply Nat.le_min.mpr
  constructor
  · change delayedMistakes lastArrived delay segment ≤ n
    exact hlen ▸ delayedMistakes_le_length lastArrived delay segment
  · change delayedMistakes lastArrived delay segment ≤ _
    rw [← F1Window.sum_errors lastArrived delay segment, ← F1Window.sum_switches segment]
    apply F1Window.bound
    · intro t _
      unfold F1Window.errorAt
      split <;> omega
    · intro t ht hdel herr
      have hm : lastArrived t (segment.take (t - delay)) ≠ (segment[t]?).getD false := by
        intro heq
        simp [F1Window.errorAt, heq] at herr
      obtain ⟨s, hs, hst, hflip⟩ := lastArrived_mistake_has_switch delay t segment ht (by omega) hm
      refine ⟨s, hst, by omega, ?_⟩
      cases s with
      | zero => omega
      | succ i =>
        simpa [F1Window.switchAt] using hflip

/-- Once the forced rounds run out, repeat the most recent label. -/
private def opposedTail (predict : BinaryPredictor) (padding : Nat) :
    Nat → List Bool → Bool → List Bool
  | 0, _, previous => List.replicate padding previous
  | forced + 1, past, _ =>
    let next := !(predict past.length past)
    next :: opposedTail predict padding forced (past ++ [next]) next

private theorem switches_constant (bit : Bool) (padding : Nat) :
    switches (bit :: List.replicate padding bit) = 0 := by
  induction padding with
  | zero => rfl
  | succ n ih => simp [List.replicate_succ, switches, ih]

/-- The previous label includes the boundary switch in the budget. -/
private theorem opposedTail_spec (predict : BinaryPredictor) (padding forced : Nat)
    (past : List Bool) (previous : Bool) :
    let tail := opposedTail predict padding forced past previous
    tail.length = forced + padding ∧ switches (previous :: tail) ≤ forced ∧
      forced ≤ delayedMistakesFrom predict 0 past tail := by
  induction forced generalizing past previous with
  | zero => simp [opposedTail, switches_constant]
  | succ n ih =>
    let next := !(predict past.length past)
    let tail := opposedTail predict padding n (past ++ [next]) next
    obtain ⟨hlen, hsw, herr⟩ := ih (past ++ [next]) next
    change (next :: tail).length = n + 1 + padding ∧
      switches (previous :: next :: tail) ≤ n + 1 ∧
      n + 1 ≤ delayedMistakesFrom predict 0 past (next :: tail)
    refine ⟨?_, ?_, ?_⟩
    · change tail.length = n + padding at hlen
      rw [List.length_cons, hlen]
      omega
    · change switches (next :: tail) ≤ n at hsw
      rw [switches]
      split <;> omega
    · change n ≤ delayedMistakesFrom predict 0 (past ++ [next]) tail at herr
      have hmiss : predict past.length past ≠ next := by simp [next]
      rw [delayedMistakesFrom_cons]
      simp only [Nat.sub_zero, List.take_length, ite_eq_right hmiss]
      omega

/-- F1.1d. Against any deterministic zero-delay predictor, the first label
    forces a mistake for free and each further forced round costs at most one switch. -/
theorem zeroDelay_adversarial_lower_bound (predict : BinaryPredictor) (horizon changes : Nat) :
    ∃ labels : List Bool, labels.length = horizon ∧ switches labels ≤ changes ∧
      min horizon (changes + 1) ≤ delayedMistakes predict 0 labels := by
  cases horizon with
  | zero => exact ⟨[], rfl, Nat.zero_le _, by simp⟩
  | succ t =>
    let n := min t changes
    let first := !(predict 0 [])
    let tail := opposedTail predict (t - n) n [first] first
    obtain ⟨hlen, hsw, herr⟩ := opposedTail_spec predict (t - n) n [first] first
    change tail.length = n + (t - n) at hlen
    change switches (first :: tail) ≤ n at hsw
    change n ≤ delayedMistakesFrom predict 0 [first] tail at herr
    have hn : n ≤ t := Nat.min_le_left _ _
    refine ⟨first :: tail, ?_, Nat.le_trans hsw (Nat.min_le_right _ _), ?_⟩
    · rw [List.length_cons, hlen]
      omega
    · have hmiss : predict 0 [] ≠ first := by simp [first]
      change min (t + 1) (changes + 1) ≤ delayedMistakesFrom predict 0 [] (first :: tail)
      rw [delayedMistakesFrom_cons]
      simp only [List.length_nil, Nat.sub_zero, List.take_nil, ite_eq_right hmiss, List.nil_append]
      dsimp [n] at herr
      omega

/-- F1.1. Last-arrived satisfies the prefix bound, which is tight at zero delay. -/
theorem delayedSwitchBenchmark : F1DelayedSwitchBenchmarkTarget :=
  ⟨lastArrived_prefix_upper_bound, zeroDelay_adversarial_lower_bound⟩

end FrontierBlueprint

namespace FrontierBlueprint

/-! Optional finite proof lanes after F1.1. These are open propositions.
They are not dependencies of R0 or F1.1 and do not settle the full F2/F3 program. -/

abbrev ArchiveWorld := Bool × Bool
abbrev ArchiveGoal := Bool

def requestedBit (w : ArchiveWorld) (g : ArchiveGoal) : Bool :=
  if g then w.2 else w.1

inductive ArchivePlan where
  | commit : Bool → ArchivePlan
  | readOther : (Bool → Bool) → ArchivePlan

/-- A read returns only the other bit and is charged even if the guess fails. -/
def archiveCost (price penalty : Nat) (w : ArchiveWorld) (g : ArchiveGoal) :
    ArchivePlan → Nat
  | .commit guess => if guess = requestedBit w g then 0 else penalty
  | .readOther choose =>
    price + (if choose (requestedBit w (!g)) = requestedBit w g then 0 else penalty)

def ExactArchiveFrontier (bits price penalty risk : Nat) : Prop :=
  (∃ encode : ArchiveWorld → Fin (2 ^ bits),
    ∃ decode : Fin (2 ^ bits) → ArchiveGoal → ArchivePlan,
      ∀ w g, archiveCost price penalty w g (decode (encode w) g) ≤ risk) ∧
  ∀ (encode : ArchiveWorld → Fin (2 ^ bits))
    (decode : Fin (2 ^ bits) → ArchiveGoal → ArchivePlan),
      ∃ w g, risk ≤ archiveCost price penalty w g (decode (encode w) g)

/-- F2.1: minimax loss with zero, one, or two checkpoint bits. The goal is
    revealed only after encoding; worst-case loss, not an average-goal claim. -/
def F2ArchiveParityFrontierTarget : Prop :=
  ∀ price penalty : Nat,
    ExactArchiveFrontier 0 price penalty penalty ∧
    ExactArchiveFrontier 1 price penalty (min price penalty) ∧
    ExactArchiveFrontier 2 price penalty 0

abbrev MechanismWord (n : Nat) := Fin n → Bool

def mechanismParity {n : Nat} (target mask : MechanismWord n) : Bool :=
  (List.ofFn fun i => target i && mask i).foldl (fun acc b => acc != b) false

def withinOneChange {n : Nat} (source target : MechanismWord n) : Prop :=
  target = source ∨ ∃ changed : Fin n,
    ∀ i, target i = if i = changed then !source i else source i

/-- A parity intervention is available identically to warm and cold learners.
    The terminal action has zero loss only when it recovers the whole word. -/
def parityMechanismProblem (n : Nat) :
    ProbeProblem (MechanismWord n) (MechanismWord n) Bool Unit (MechanismWord n) :=
  { answer := mechanismParity
    price := fun _ => 0
    regret := fun w _ prediction => if List.ofFn w = List.ofFn prediction then 0 else 1 }

/-- F3.1: a warm learner gets a source law and a promise of at most one target
    change. A cold learner gets no source evidence and must work uniformly
    over all target words. Both use the same parity interventions. -/
def F3SparseParityTransferTarget : Prop :=
  (∀ n budget : Nat, n + 1 ≤ 2 ^ budget →
    ∃ warm : MechanismWord n → ProbeTree (MechanismWord n) Bool Unit (MechanismWord n),
      ∀ source target, withinOneChange source target →
        runProbe (parityMechanismProblem n) target () budget (warm source) = some 0) ∧
  (∀ n budget : Nat, budget < n →
    ∀ cold : ProbeTree (MechanismWord n) Bool Unit (MechanismWord n),
      ∃ target : MechanismWord n,
        runProbe (parityMechanismProblem n) target () budget cold ≠ some 0)

end FrontierBlueprint

namespace FrontierBlueprint

/-- A checkpoint encoder and a post-goal decoder with uniformly bounded loss. -/
abbrev ArchiveUpperBound (bits price penalty risk : Nat) : Prop :=
  ∃ encode : ArchiveWorld → Fin (2 ^ bits),
    ∃ decode : Fin (2 ^ bits) → ArchiveGoal → ArchivePlan,
      ∀ w g, archiveCost price penalty w g (decode (encode w) g) ≤ risk

private theorem archiveCommitFalse_le (price penalty : Nat) (w : ArchiveWorld)
    (g : ArchiveGoal) : archiveCost price penalty w g (.commit false) ≤ penalty := by
  simp only [archiveCost]
  split <;> omega

theorem archiveZeroBits_upper (price penalty : Nat) :
    ArchiveUpperBound 0 price penalty penalty := by
  exact ⟨fun _ => 0, fun _ _ => .commit false, archiveCommitFalse_le price penalty⟩

def archiveParityCode (w : ArchiveWorld) : Fin 2 :=
  if w.1 != w.2 then 1 else 0

def archiveParityDecode (code : Fin 2) (other : Bool) : Bool :=
  decide (code = 1) != other

theorem archiveParity_recovers (w : ArchiveWorld) (g : ArchiveGoal) :
    archiveParityDecode (archiveParityCode w) (requestedBit w (!g)) = requestedBit w g := by
  rcases w with ⟨a, b⟩
  cases a <;> cases b <;> cases g <;> rfl

theorem archiveOneBit_upper (price penalty : Nat) :
    ArchiveUpperBound 1 price penalty (min price penalty) := by
  by_cases h : price ≤ penalty
  · rw [Nat.min_eq_left h]
    refine ⟨archiveParityCode, fun code _ => .readOther (archiveParityDecode code), ?_⟩
    intro w g
    simp [archiveCost, archiveParity_recovers]
  · rw [Nat.min_eq_right (by omega : penalty ≤ price)]
    exact ⟨fun _ => 0, fun _ _ => .commit false, archiveCommitFalse_le price penalty⟩

def archiveBothCode : ArchiveWorld → Fin 4
  | (false, false) => 0
  | (false, true) => 1
  | (true, false) => 2
  | (true, true) => 3

def archiveBothDecode (code : Fin 4) (g : ArchiveGoal) : Bool :=
  if g then decide (code.val % 2 = 1) else decide (2 ≤ code.val)

theorem archiveBoth_recovers (w : ArchiveWorld) (g : ArchiveGoal) :
    archiveBothDecode (archiveBothCode w) g = requestedBit w g := by
  rcases w with ⟨a, b⟩
  cases a <;> cases b <;> cases g <;> rfl

theorem archiveTwoBits_upper (price penalty : Nat) :
    ArchiveUpperBound 2 price penalty 0 := by
  refine ⟨archiveBothCode, fun code g => .commit (archiveBothDecode code g), ?_⟩
  intro w g
  simp [archiveCost, archiveBoth_recovers]

end FrontierBlueprint

namespace FrontierBlueprint

/-- Every checkpoint policy has a world and a post-checkpoint goal at this loss or worse. -/
abbrev ArchiveLowerBound (bits price penalty risk : Nat) : Prop :=
  ∀ (encode : ArchiveWorld → Fin (2 ^ bits))
    (decode : Fin (2 ^ bits) → ArchiveGoal → ArchivePlan),
      ∃ w g, risk ≤ archiveCost price penalty w g (decode (encode w) g)

theorem archiveZeroBits_lower (price penalty : Nat) :
    ArchiveLowerBound 0 price penalty penalty := by
  intro encode decode
  have uniqueCode (w : ArchiveWorld) : encode w = 0 := by
    apply Fin.ext
    have h : (encode w).val < 1 := (encode w).isLt
    change (encode w).val = 0
    omega
  -- With the second coordinate fixed at false, both possible first coordinates
  -- have the same checkpoint and return the same answer to a read.
  cases planEq : decode 0 false with
  | commit guess =>
    refine ⟨(!guess, false), false, ?_⟩
    rw [uniqueCode, planEq]
    cases guess <;> simp [archiveCost, requestedBit]
  | readOther choose =>
    refine ⟨(!(choose false), false), false, ?_⟩
    rw [uniqueCode, planEq]
    cases h : choose false <;> simp [archiveCost, requestedBit, h]

end FrontierBlueprint

namespace FrontierBlueprint

private theorem archiveThreeCodes_collide :
    ∀ a b c : Fin 2, a = b ∨ a = c ∨ b = c := by decide

theorem archiveOneBit_lower (price penalty : Nat) :
    ArchiveLowerBound 1 price penalty (min price penalty) := by
  intro encode decode
  have atCollision (u v : ArchiveWorld) (g : ArchiveGoal) (same : encode u = encode v)
      (different : requestedBit u g ≠ requestedBit v g) :
      ∃ w g, min price penalty ≤ archiveCost price penalty w g (decode (encode w) g) := by
    cases planEq : decode (encode u) g with
    | readOther choose =>
      refine ⟨u, g, ?_⟩
      rw [planEq]
      exact Nat.le_trans (Nat.min_le_left price penalty) (Nat.le_add_right _ _)
    | commit guess =>
      by_cases hit : guess = requestedBit u g
      · have miss : guess ≠ requestedBit v g := hit ▸ different
        refine ⟨v, g, ?_⟩
        rw [← same, planEq]
        simpa [archiveCost, miss] using Nat.min_le_right price penalty
      · refine ⟨u, g, ?_⟩
        rw [planEq]
        simpa [archiveCost, hit] using Nat.min_le_right price penalty
  rcases archiveThreeCodes_collide (encode (false, false)) (encode (false, true))
      (encode (true, false)) with h | h | h
  · exact atCollision (false, false) (false, true) true h (by decide)
  · exact atCollision (false, false) (true, false) false h (by decide)
  · exact atCollision (false, true) (true, false) false h (by decide)

end FrontierBlueprint

/-! Fixed full-track proof agenda. These propositions introduce no axioms.
The models are deliberately specified here so a proposer cannot change the game
when a proof is hard. The roadmap maps every proposition to the proof DAG.
-/
namespace FullFrontier

open FrontierBlueprint

/-! F1: costly scheduled feedback, delay, corrupted/missing reports,
coordinate-scoped online weight writes, and prefix-uniform guarantees. -/
structure BitStream where
  truth : List Bool
  report : Nat → Option Bool

def reportSlots (stride delay width t : Nat) : List Nat :=
  (((List.range (t - delay)).filter fun i => i % stride == 0).reverse.take width).reverse

def honestMajority (s : BitStream) (stride delay width : Nat) : Prop :=
  ∀ t, t < s.truth.length →
    let slots := reportSlots stride delay width t
    slots.length = width →
    2 * (slots.filter fun i => s.report i != some (s.truth.getD i false)).length < width

def majority (votes : List (Option Bool)) : Bool :=
  decide (votes.length < 2 * (votes.filter (· == some true)).length)

def inferredBit (stride delay width t : Nat) (report : Nat → Option Bool) : Bool :=
  let slots := reportSlots stride delay width t
  if slots.length = width then majority (slots.map report) else false

def errors (s : BitStream) (stride delay width t : Nat) : Nat :=
  ((List.range t).filter fun i =>
    inferredBit stride delay width i s.report != s.truth.getD i false).length

def purchases (stride t : Nat) : Nat :=
  ((List.range t).filter fun i => i % stride == 0).length

def F1WindowFreshTarget : Prop :=
  ∀ stride delay width t i, 0 < stride → 0 < width →
    delay + stride * width < t →
    i ∈ reportSlots stride delay width t →
      i < t - delay ∧ t ≤ i + (delay + stride * width + 1)

def F1StableWindowTarget : Prop :=
  ∀ (s : BitStream) stride delay width t, 0 < width →
    honestMajority s stride delay width →
    t < s.truth.length →
    let slots := reportSlots stride delay width t
    slots.length = width →
    (∀ i ∈ slots, s.truth.getD i false = s.truth.getD t false) →
    inferredBit stride delay width t s.report = s.truth.getD t false

def F1PaidRegretTarget : Prop :=
  ∀ (s : BitStream) stride delay width t price, 0 < stride → 0 < width →
    t ≤ s.truth.length → honestMajority s stride delay width →
    errors s stride delay width t + price * purchases stride t ≤
      (delay + stride * width + 1) * (switches (s.truth.take t) + 1) +
        price * (t / stride + 1)

/-- Actual signed integer weights are represented losslessly by one bit per
    coordinate. Forward inference uses the sign of the restored weight. -/
def signedWeight (b : Bool) : Int := if b then 1 else -1

def writeWeight {n : Nat} (w : MechanismWord n) (k : Fin n) (b : Bool) :
    MechanismWord n :=
  fun j => if j = k then b else w j

def applyWriteLog {n : Nat} (w : MechanismWord n) (log : List (Fin n × Bool)) :
    MechanismWord n := log.foldl (fun v (k, b) => writeWeight v k b) w

/-- The checkpoint carries only the readout weights. The observation window
    used to propose edits is a separately metered learning-state input. -/
def F1CheckpointRetentionTarget : Prop :=
  ∀ (n : Nat) (w : MechanismWord n) (before after : List (Fin n × Bool)),
    List.ofFn (applyWriteLog (applyWriteLog w before) after) =
      List.ofFn (applyWriteLog w (before ++ after)) ∧
    (∀ k, (∀ e ∈ before ++ after, k ≠ e.1) →
      signedWeight (applyWriteLog (applyWriteLog w before) after k) = signedWeight (w k)) ∧
    ∀ k b, b ≠ w k → signedWeight (applyWriteLog w [(k,b)] k) ≠ signedWeight (w k)

def F1ActualLearningTarget : Prop :=
  let s : BitStream := ⟨[true,true], fun _ => some true⟩
  inferredBit 1 0 1 1 s.report = true ∧
  ∀ (w : MechanismWord 2), w 0 = false →
    signedWeight (writeWeight w 0 (inferredBit 1 0 1 1 s.report) 0) ≠ signedWeight (w 0) ∧
    signedWeight (writeWeight w 0 (inferredBit 1 0 1 1 s.report) 1) = signedWeight (w 1)

/-- This lower bound does not use the clean-window assumption: it states
    precisely why an assumption excluding observational aliasing is needed. -/
def F1IndistinguishableFeedbackLowerTarget : Prop :=
  ∀ (predict : Nat → Bool) (n : Nat),
    ((List.range n).filter fun i => predict i != false).length +
      ((List.range n).filter fun i => predict i != true).length = n

structure WindowAdapter where
  votes : List (Option Bool)
  weight : Bool

def adapterZero : WindowAdapter := ⟨[], false⟩

def adapterStep (width : Nat) (st : WindowAdapter)
    (arrived : Option (Option Bool)) : WindowAdapter :=
  match arrived with
  | none => st
  | some report =>
    let votes := ((st.votes ++ [report]).reverse.take width).reverse
    ⟨votes, if votes.length = width then majority votes else st.weight⟩

def arrivedAt (stride delay : Nat) (report : Nat → Option Bool)
    (clock : Nat) : Option (Option Bool) :=
  if delay < clock then
    let i := clock - delay - 1
    if i % stride = 0 then some (report i) else none
  else none

def streamAdapter (stride delay width t : Nat) (report : Nat → Option Bool) :
    WindowAdapter :=
  (List.range (t + 1)).foldl
    (fun st clock => adapterStep width st (arrivedAt stride delay report clock)) adapterZero

def F1CausalStreamingTarget : Prop :=
  ∀ stride delay width t (report : Nat → Option Bool), 0 < stride → 0 < width →
    let st := streamAdapter stride delay width t report
    st.votes = (reportSlots stride delay width t).map report ∧
    st.votes.length ≤ width ∧
    st.weight = inferredBit stride delay width t report

def F1StreamCheckpointTarget : Prop :=
  ∀ width (before after : List (Option (Option Bool))),
    after.foldl (adapterStep width) (before.foldl (adapterStep width) adapterZero) =
      (before ++ after).foldl (adapterStep width) adapterZero

/-- A finite weighted law can be dependent. Bound the mass on which any
    calibrated window fails by the sum of its audited window masses. -/
noncomputable def eventMass {X : Type} (law : List (X × Nat)) (event : X → Prop) : Nat := by
  classical
  exact law.foldl (fun acc (x, mass) => if event x then acc + mass else acc) 0

def F1FiniteNoiseLiftTarget : Prop :=
  ∀ {X : Type} (law : List (X × Nat)) (events : List (X → Prop)),
    eventMass law (fun x => ∃ bad ∈ events, bad x) ≤
      events.foldl (fun acc bad => acc + eventMass law bad) 0

/-- A nontrivial sublinear regime: n=m² and a stride of m. Keep the window,
    delay, switch count, and price fixed while m increases. -/
def F1SquareRootRegimeTarget : Prop :=
  ∀ (s : BitStream) m delay width price, 0 < m → 0 < width →
    m * m ≤ s.truth.length → honestMajority s m delay width →
    errors s m delay width (m * m) + price * purchases m (m * m) ≤
      ((delay + width + 1) * (switches (s.truth.take (m * m)) + 1) + price) * (m + 1)

def F1FullModelTarget : Prop :=
  F1WindowFreshTarget ∧ F1StableWindowTarget ∧ F1PaidRegretTarget ∧
  F1CheckpointRetentionTarget ∧ F1ActualLearningTarget ∧
  F1IndistinguishableFeedbackLowerTarget ∧ F1CausalStreamingTarget ∧
  F1StreamCheckpointTarget ∧ F1FiniteNoiseLiftTarget ∧ F1SquareRootRegimeTarget

/-! F2: n-bit growing goal family; an adaptive decoder can retry a priced
noisy link. The channel returns all surviving coordinates except the goal,
with adversarial erasures bounded by E. An erased attempt is charged. -/
def maskedSurvivors {n : Nat} (w : MechanismWord n) (g : Fin n) : MechanismWord n :=
  fun i => if i = g then false else w i

inductive RetryPlan (n : Nat) where
  | commit : Bool → RetryPlan n
  | read : (Option (MechanismWord n) → RetryPlan n) → RetryPlan n

def runRetry {n : Nat} (w : MechanismWord n) (g : Fin n) (price penalty : Nat) :
    List Bool → RetryPlan n → Option Nat
  | _, .commit guess => some (if guess = w g then 0 else penalty)
  | [], .read _ => none
  | erased :: rest, .read k =>
    (runRetry w g price penalty rest (k (if erased then none else some (maskedSurvivors w g))))
      |>.map (· + price)

def allowedErasures (q e : Nat) (schedule : List Bool) : Prop :=
  schedule.length = q ∧ (schedule.filter id).length ≤ e

def retryMeets {n : Nat} (w : MechanismWord n) (g : Fin n)
    (price penalty cap : Nat) (schedule : List Bool) (plan : RetryPlan n) : Prop :=
  ∃ cost, runRetry w g price penalty schedule plan = some cost ∧ cost ≤ cap

def frontierValue (n bits q e price penalty : Nat) : Nat :=
  if n ≤ bits then 0 else
  if bits = 0 ∨ q ≤ e then penalty else min penalty ((e + 1) * price)

def F2AchievabilityTarget : Prop :=
  ∀ n bits q e price penalty, 0 < n →
    ∃ encode : MechanismWord n → Fin (2 ^ bits),
    ∃ decode : Fin (2 ^ bits) → Fin n → RetryPlan n,
      ∀ w g schedule, allowedErasures q e schedule →
        retryMeets w g price penalty (frontierValue n bits q e price penalty) schedule
          (decode (encode w) g)

def F2LowerBoundTarget : Prop :=
  ∀ n bits q e price penalty cap, 0 < n →
    cap < frontierValue n bits q e price penalty →
    ∀ (encode : MechanismWord n → Fin (2 ^ bits))
      (decode : Fin (2 ^ bits) → Fin n → RetryPlan n),
      ∃ w g schedule, allowedErasures q e schedule ∧
        ¬ retryMeets w g price penalty cap schedule (decode (encode w) g)

def F2NoTargetLeakTarget : Prop :=
  ∀ n (w v : MechanismWord n) (g : Fin n),
    (∀ i, i ≠ g → w i = v i) → maskedSurvivors w g = maskedSurvivors v g

def F2FullModelTarget : Prop :=
  F2NoTargetLeakTarget ∧ F2AchievabilityTarget ∧ F2LowerBoundTarget

/-! F3: source interactions expose output fingerprints and old effect bits,
not the latent action grouping. The learner must recover grouping up to
renaming. Target macros are legal parity interventions over public actions.
The fresh target changes at most one latent factor. -/
structure LatentSource (actions factors contexts : Nat) where
  group : Fin actions → Fin factors
  signature : Fin factors → Fin contexts → Bool
  oldEffect : MechanismWord factors
  onto : ∀ k, ∃ a, group a = k
  separates : ∀ i j, signature i = signature j → i = j

structure PublicSource (actions contexts : Nat) where
  responses : Fin actions → Fin contexts → Bool
  oldResponse : MechanismWord actions

def publicOf {a k c : Nat} (s : LatentSource a k c) : PublicSource a c :=
  ⟨fun x => s.signature (s.group x), fun x => s.oldEffect (s.group x)⟩

def actionEffects {a k c : Nat} (s : LatentSource a k c) (w : MechanismWord k) :
    MechanismWord a := fun x => w (s.group x)

def F3SourceDiscoveryTarget : Prop :=
  ∀ a k c (s : LatentSource a k c) x y,
    List.ofFn ((publicOf s).responses x) = List.ofFn ((publicOf s).responses y) ↔
      s.group x = s.group y

def F3WarmTransferTarget : Prop :=
  ∀ a k c budget, k + 1 ≤ 2 ^ budget →
    ∃ learn : PublicSource a c → ProbeTree (MechanismWord a) Bool Unit (MechanismWord a),
      ∀ (s : LatentSource a k c) w, withinOneChange s.oldEffect w →
        runProbe (parityMechanismProblem a) (actionEffects s w) () budget
          (learn (publicOf s)) = some 0

/-- Lower bound even for an equally informed learner with a fixed source;
    it must handle no change and all single-factor flips. -/
def F3WarmLowerTarget : Prop :=
  ∀ a k c budget (s : LatentSource a k c), 2 ^ budget < k + 1 →
    ∀ tree : ProbeTree (MechanismWord a) Bool Unit (MechanismWord a),
      ∃ w : MechanismWord k, withinOneChange s.oldEffect w ∧
        runProbe (parityMechanismProblem a) (actionEffects s w) () budget tree ≠ some 0

/-- Without the old effect information, even a learner given the grouping
    must distinguish all 2^k possible current factor assignments. -/
def F3ColdLowerTarget : Prop :=
  ∀ a k c budget (s : LatentSource a k c), budget < k →
    ∀ tree : ProbeTree (MechanismWord a) Bool Unit (MechanismWord a),
      ∃ w : MechanismWord k,
        runProbe (parityMechanismProblem a) (actionEffects s w) () budget tree ≠ some 0

/-- Count source experiments separately: one public response for each
    action/context pair and one old effect response per action. -/
def sourceSchedule (a c : Nat) : List (Fin a × Option (Fin c)) :=
  (List.ofFn fun x : Fin a =>
    (x, none) :: List.ofFn (fun j : Fin c => (x, some j))).flatten

def F3SourceBudgetTarget : Prop :=
  ∀ a c, (sourceSchedule a c).length = a * (c + 1)

def F3FullModelTarget : Prop :=
  F3SourceBudgetTarget ∧ F3SourceDiscoveryTarget ∧ F3WarmTransferTarget ∧
  F3WarmLowerTarget ∧ F3ColdLowerTarget

end FullFrontier
