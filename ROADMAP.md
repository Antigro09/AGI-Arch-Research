# AGI Architecture Research Roadmap

## Root Goal: R0 (SOLVED)

`ArchitectureBlueprint.checkpointed_scoped_online_adaptation` in
[`src/Target.lean`](src/Target.lean). **ITERATION_COUNT: 0.**

```lean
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
      ((resumed taught ≠ w taught) ↔ netEdit taught (before ++ after) ≠ 0)
```


The theorem concerns admitted integer parameter edits and exact replay across a
lossless checkpoint. It preserves all designated protected readouts and predicts
exactly when a designated readout will change. The theorem deliberately does not
assume that an edit improves a task; nor does it prove that the system can find
a valid lesson, persist bytes safely on hardware, or generalize. All seven
helper proofs are verified.

**AND closure:** R0 directly calls L3, L4, L6, and L7, and depends transitively on
all seven helpers.

**Root verification.** All 13 falsifier checks passed, including cancellation
across a checkpoint and a taught key that was also protected. `lake build`
exited 0 with zero warnings, and a fresh compile of `src/Target.lean` with
warnings treated as errors also exited 0. The source-wide
`grep -rnE '\b(sorry|admit)\b' src/` returned no matches (exit 1).
Lean reported the following axiom dependencies after importing the built target.

```text
'ArchitectureBlueprint.checkpointed_scoped_online_adaptation' depends on axioms: [propext, Classical.choice, Quot.sound]
```

## AND Nodes (Sub-Lemmas) and OR Nodes (Strategy Branches)

### L1 · `ArchitectureBlueprint.applyEdit_hit`

- **Dependencies:** none
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem applyEdit_hit {Key : Type} [DecidableEq Key]
    (w : Weights Key) (e : Edit Key) :
    applyEdit w e e.key = w e.key + e.amount
```

- **Strategy A (SOLVED):** `simp [applyEdit]` closes the matching-key conditional.
- **Verification:** `lake build` exited 0 on the first attempt. Lean reported
  `[propext]` as the only axiom of `ArchitectureBlueprint.applyEdit_hit`.
- **Strategy B (OPEN):** Use `if_pos rfl` after changing the goal to the explicit conditional.

### L2 · `ArchitectureBlueprint.applyEdit_miss`

- **Dependencies:** none
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem applyEdit_miss {Key : Type} [DecidableEq Key]
    (w : Weights Key) (e : Edit Key) (k : Key) (hne : k ≠ e.key) :
    applyEdit w e k = w k
```

- **Strategy A (SOLVED):** Unfold `applyEdit` and apply `ite_eq_right hne` to
  select the branch returning `w k`.
- **Verification:** All seven falsifier checks passed. The final `lake build`
  exited 0, and Lean reported that `ArchitectureBlueprint.applyEdit_miss`
  depends on no axioms.
- **Strategy B (OPEN):** Split on key equality. Eliminate the equal branch using `hne`, and reduce the other branch.

### L3 · `ArchitectureBlueprint.replay_coordinate`

- **Dependencies:** L1, L2
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem replay_coordinate {Key : Type} [DecidableEq Key]
    (w : Weights Key) (edits : List (Edit Key)) (k : Key) :
    applyAll w edits k = w k + netEdit k edits
```

- **Strategy A (SOLVED):** Induct on the edit list with `w` generalized. Apply
  the induction hypothesis to the updated weights, then use L1 and
  `Int.add_assoc` for a matching key or L2 for a different key.
- **Verification:** All 12 falsifier checks passed, including empty logs and
  interleaved cancelling edits. `lake build` exited 0 on the first attempt.
  Lean reported `[propext]` as the only axiom of `ArchitectureBlueprint.replay_coordinate`.
- **Strategy B (OPEN):** Prove a stronger accumulator invariant for arbitrary initial coordinate value, then specialize. In the inductive step, prove separately that applying the head adds its pointwise contribution.

### L4 · `ArchitectureBlueprint.netEdit_zero_of_untouched`

- **Dependencies:** none
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem netEdit_zero_of_untouched {Key : Type} [DecidableEq Key]
    (edits : List (Edit Key)) (k : Key)
    (h : ∀ e ∈ edits, k ≠ e.key) :
    netEdit k edits = 0
```

- **Strategy A (SOLVED):** The empty log contributes zero by definition. For a
  nonempty log, apply `h` to the head and restrict it to the tail. The head
  contributes zero by key inequality and the tail by induction.
- **Verification:** All ten falsifier checks passed, including empty logs and
  repeated edits to other keys. `lake build` exited 0 on the first attempt.
  Lean reported `[propext]` as the only axiom of `ArchitectureBlueprint.netEdit_zero_of_untouched`.
- **Strategy B (OPEN):** Assume a touched key has no occurrence via a mapped-key nonmembership fact, then prove its fold contribution vanishes by explicit List cases.

### L5 · `ArchitectureBlueprint.replay_append`

- **Dependencies:** none
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem replay_append {Key : Type} [DecidableEq Key]
    (w : Weights Key) (before after : List (Edit Key)) :
    applyAll (applyAll w before) after = applyAll w (before ++ after)
```

- **Strategy A (SOLVED):** Induct on `before` with `w` generalized. Apply the induction hypothesis to the weights after the first edit.
- **Verification:** All ten falsifier checks passed, including empty prefixes and suffixes. `lake build` exited 0, and Lean reported no axiom dependencies for L5.
- **Strategy B (OPEN):** Bridge the recursive definition to `List.foldl applyEdit` and use the standard fold/append law.

### L6 · `ArchitectureBlueprint.checkpoint_replay`

- **Dependencies:** L5
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem checkpoint_replay {Key Snapshot : Type} [DecidableEq Key]
    (save : Weights Key → Snapshot) (restore : Snapshot → Weights Key)
    (roundtrip : ∀ v, restore (save v) = v)
    (w : Weights Key) (before after : List (Edit Key)) :
    applyAll (restore (save (applyAll w before))) after =
      applyAll w (before ++ after)
```

- **Strategy A (SOLVED):** Rewrite the restored prefix weights with `roundtrip`, then apply L5.
- **Verification:** All ten falsifier checks passed, including a decoder that loses a coordinate and violates `roundtrip`. `lake build` exited 0, and Lean reported no axiom dependencies for L6.
- **Strategy B (OPEN):** Transport L5 along the equality of loaded and saved weights using congruence under `fun v => applyAll v after`.

### L7 · `ArchitectureBlueprint.readout_changed_iff`

- **Dependencies:** L3
- **Status:** SOLVED
- **ITERATION_COUNT: 0**

```lean
theorem readout_changed_iff {Key : Type} [DecidableEq Key]
    (w : Weights Key) (edits : List (Edit Key)) (k : Key) :
    (applyAll w edits k ≠ w k) ↔ netEdit k edits ≠ 0
```

- **Strategy A (OPEN):** Rewrite with L3, split the iff, and use zero-addition plus cancellation explicitly.
- **Strategy B (SOLVED):** Rewrite with L3 and apply `omega` to the resulting integer equivalence.
- **Verification:** All 12 falsifier checks passed, including both implications for signed net edits and cancellation. `lake build` exited 0 with zero warnings. Lean reported `[propext, Classical.choice, Quot.sound]` for L7.

## Proof State Machine

1. `proposer` selects the next eligible leaf (all dependencies SOLVED),
   marks it IN_PROGRESS and attempts Strategy A. Pass only the exact lemma,
   local hypotheses, dependent signatures and immediate diagnostics.
2. `falsifier` checks boundary cases and circular assumptions before the
   verifier runs. Try a different key, empty log, a zero increment, cancelling
   increments, and an incorrect restore. Keep assumptions explicit.
3. `verifier` runs `lake build` and verifies the changed declaration and its
   transitive proof dependencies do not rely on `sorryAx`. Other open leaves
   may still warn in blueprint-phase builds. Mark only the checked leaf
   SOLVED and propagate readiness to its dependents.
4. Increment the iteration counter after each unsuccessful verification cycle
   and record the failing branch and exact diagnostic. At three failures try
   the alternative strategy. At five failures on one branch mark it DEAD_END,
   add it below, and work from an alternative or revisit the decomposition.
5. R0 is SOLVED only when all seven helpers are SOLVED, `lake build` succeeds,
   `grep -rnE '\b(sorry|admit)\b' src/` finds no placeholders, and
   `#print axioms` for R0 has no placeholder or unreviewed custom axiom.
   The root completion gate is separate from empirical capability gates.

## Broader Architecture Gates (Not Consequences of R0)

| Capability | Proof or experiment needed next |
|---|---|
| Continuous learning during interaction | Learn a scoped parameter edit from feedback while the session is active. Test actual weight changes across a fresh process with context and retrieval cleared, compare same-information cache/adapters, and check rejected edits and retention. A local parameter update is learning, even without a separate fine-tuning job. |
| Expandable long-term memory | Bound working storage and retrieval cost while allowing durable storage to grow with resources. Prove recovery under declared goal/version assumptions; test stale evidence, unavailable sources, and quota exhaustion. No claim of literal infinite memory on a finite machine. |
| Generalization | On untouched task families, instrument identical observations under alternate actions. Compare calibrated action contrasts, actual decision value and same-information strong controls. Treat similarity by itself as inconclusive. |
| Long-horizon planning and active experiments | Account for a probe's time, changed state, and price. Require measured net gain after all costs over the best no-probe and same-information control. |
| Multimodal grounding | Use episodes with conflicting and shared-source observations. Test whether better grounding changes a later action or payoff rather than just improving a label. |
| Integrated system and originality | Lock an end-to-end test combining held-out effects, evidence selection, replan, durable update and reset. Compare a strong modular stack, ablate components, and document prior art and counterexamples. This is a research gate, not a definition or proof of AGI. |

## Dead-End Log

## Frontier Theorem Program (Additive; Does Not Replace R0)

R0 is the verified bootstrapping contract. The
tracks below are research-level theorem **targets**, not established claims or
new Lean declarations. Each needs a formal model, a constructive upper bound
and an adversarial lower bound or counterexample. A proof that hides the task
solution inside an assumption does not count. Record known ingredients and
claim originality only for a verified difference from the closest prior work.

| ID | Target | Dependencies | Status | ITERATION_COUNT |
|---|---|---|---|---|
| F1 | Learning online without accumulating destructive edits | R0 | SOLVED for the frozen FullFrontier model | 0 |
| F2 | Optimal memory and retrieval when the goal is not yet known | None | SOLVED for the frozen FullFrontier model | 0 |
| F3 | Discover and transfer mechanisms to a new composition | None | SOLVED for the frozen FullFrontier model; architecture advantage OPEN | 0 |
| F4 | Ground action-relevant facts from dependent or conflicting modalities | F3 | **OPEN** · adaptive formal and audits PASS · fresh superiority UNMET | 0 |
| F5 | Allocate action, sensing, recall and revision over a long horizon | F1, F2, F3 | OPEN | 0 |
| F6 | A provable separation for an integrated architecture | F1, F2, F3, F4, F5 | OPEN | 0 |

### F1 — Anytime online learning with a forgetting bound

**Target.** Construct a learner that changes actual finite-precision parameters
during interaction, publishes a checkpoint, and continues learning across resets
without replaying the full transcript. The feedback is delayed and selectively
revealed; the environment can switch among mechanisms. For a specified class
with bounded delay, a declared feedback/identifiability condition, and a bound
on drift, give an explicit high-probability bound, valid at every stopping time,
on the sum of dynamic decision regret and priced feedback relative to a
defined switching comparator. Bound retention loss on a **distribution of
protected tasks**, not merely unchanged weight coordinates. Seek a regime where
regret plus feedback cost is sublinear in the number of rounds and maintenance
does not grow with the total history. If protected and new objectives conflict,
prove a tradeoff or allow abstention; do not assume their compatibility.

- **AND:** Feedback observability and delayed attribution → candidate edit
  generation → anytime retention/admission certificate → durable replay → regret
  and impossibility bounds. The update must be generated by the learner, not
  handed to it by the theorem's hypotheses.
- **OR A:** Change-point tests plus localized parameter updates with sequential
  confidence bounds; couple admitted and baseline policies.
- **OR B:** An adaptive mixture of revision policies with affordable exploration;
  quantify the cost of converting the mixture into durable parameter updates.
- **Falsifier:** Two streams give identical legal feedback until commitment but
  require opposite edits. Measure what this forces a learner to pay or give up.

### F2 — Memory frontier with future goals and costly, unreliable recall

**Target.** Characterize the minimax loss
`inf_scheme sup_environment E[decision regret + acquisition cost]`
for B durable bits, a bounded working set, at most Q adaptive retrieval/probe
calls, and a goal revealed **after** encoding. Each legal retrieval has its own
correlated noise, availability and cost. For an explicitly specified compositional
goal family, derive scaling upper and lower bounds in B, Q, goal complexity and
retrieval reliability. Find a regime where an evidence representation can beat
both raw history reservoirs and fixed goal summaries, or prove why it cannot.
Charge metadata and backing-store growth separately. Arbitrarily long operation
with expandable storage is a target; literal unlimited information in finite
hardware is not.

- **AND:** Construct a goal-dependent loss → characterize which histories may
  share a code → bound the resulting adaptive query tree → construct an encoder
  and recovery policy → prove a lower bound against all encoders, including
  nonlinear and randomized ones.
- **OR A:** Reduce to an encoding or communication problem with side information;
  use indistinguishable history pairs and packing lower bounds.
- **OR B:** Construct an interactive rate–distortion scheme that keeps witnesses
  for goals whose best actions can diverge; bound the cost of reopening a merge.
- **Falsifier:** Two signals useless individually but decisive jointly, or a
  future goal that asks for the one bit the checkpoint erased.

### F3 — Compositional causal transfer under unseen rules, not unseen names

**Target.** Learn a library of action mechanisms from legal source interactions,
then adapt to held-out targets that change both the composition of the
mechanisms and a sparse subset of their effects. Action names may also be
permuted. Under explicit structural and intervention-coverage assumptions, bound
the target experience needed for ε-optimal behavior with probability 1−δ.
Seek upper and lower bounds that distinguish the complexity of the new or changed
mechanisms from learning the entire target from scratch. Measure the cost of
discovering reusable factors; an oracle-supplied decomposition is a separate
baseline, not the result.

- **AND:** Discover candidate factors without target labels → identify which
  effects transport from same-state action interventions → isolate exceptions →
  prove target sample complexity and a decision bound → construct an equally
  observable pair that establishes a lower bound.
- **OR A:** Hierarchical causal model and active experiments that separate
  decision-changing rival laws; derive effective dimension for the changed scope.
- **OR B:** Construct a compositional hypothesis language and analyze elimination
  or minimum description length, charging the search that discovers new factors.
- **Falsifier:** All source histories and unlabeled target states match, while a
  hidden target effect reverses the best action. Also try high-alignment
  representations whose action meanings are swapped.

### F4 — Grounding that can tell corroboration from duplication

**Target.** Recover action-relevant latent distinctions from multiple sensors
with unknown but restricted shared error, mutable aliases and missing data. The
learner may choose a calibrated intervention at a price. Give identification
conditions up to decision equivalence, a finite-sample decision-risk bound, and
an explicit lower bound against any passive method when shared-source artifacts
are observationally indistinguishable from genuine corroboration. Require a
case where the correction changes a later action, not merely a label. Include
at least one minimally specified intervention or independent anchor; arbitrary
dependence plus arbitrary label drift is not identifiable.

- **AND:** Define shared-source and alias model → identify an anchor or
  distinguishing causal intervention → propagate uncertainty to action value →
  prove fallback for non-identifiable cases.
- **OR A:** Multi-view spectrum or tensor identifiability under stated rank and
  anchor conditions; add calibrated dependency correction.
- **OR B:** Joint likelihood with latent source identity and a minimax testing
  lower bound; compare dependence-aware fusion and the best single modality.
- **Falsifier:** A caption merely repeats a frame, and two different objects
  share a token. Doubling confidence or picking either object must not pass.

### F5 — Long-horizon planning where the agent can pay to change what it knows

**Target.** For a partially observable class with drifting mechanisms, delayed
payoff, and goal changes revealed on a declared schedule, design one policy
that chooses among acting, sensing, recalling, and updating. Each choice spends
time and can change the next physical state and available actions. Prove an
explicit horizon-dependent bound on decision loss plus costs against a declared
constrained comparator. In a nontrivial regime seek a bound that scales with
actual decision-affecting changes or information acquired, not a uniform
one-step model error counted at every future tick. Charge planning computation
and test whether one integrated policy outperforms the strongest decomposed
baseline at the same budgets. If an adversary can silently change outcomes at
every decisive choice, prove the limitation rather than assert sublinear regret.

- **AND:** Define joint transitions for all intervention types → construct
  goal-conditioned belief and memory interfaces → derive a sequential bound
  → identify the time/compute cost of an implementation → prove a lower bound.
- **OR A:** Joint belief/control dynamic program followed by a certified
  approximation; charge value errors only on reachable, disputed choices.
- **OR B:** Couple an optimistic world model to a fallback policy and use a
  regret decomposition with costed information and change detection.
- **Falsifier:** A diagnostic distinguishes the worlds but consumes the last
  resource needed to use the answer. Compare best overall policy to best
  no-diagnostic policy, not just a chosen diagnostic with its reply hidden.

### F6 — Prove the architecture earns its complexity

**Target.** Find a specified growing family of interactive tasks combining
novel effects, correlated sensors, delayed feedback, and goal changes across
resets. Construct one integrated algorithm and prove a scalable separation in
at least one resource (interactions, total compute, or durable bytes) at equal
decision loss and comparable other resources, versus a **precisely restricted
and defensible** reference class. Separately require empirical improvement over
strong practical baselines. Equal information and unlimited computation make
strict dominance over an optimal oracle impossible. State exactly what resource
restriction gives the theorem a foothold; count pretraining, indexes and search.

- **AND:** Assemble F1–F5 interfaces → rule out equivalence under a change of
  posterior coordinates → prove one upper/lower scaling separation → replicate
  on unopened families and remove each mechanism in a matched ablation.
- **OR A:** Prove a restricted information-flow or communication lower bound for
  independently updated subsystem interfaces, then construct a joint scheme.
- **OR B:** Prove a computational separation for an explicit class of planners
  under stated complexity assumptions, separating native runtime from setup.
- **Falsifier:** Give ordinary joint Bayesian planning, strong modular induction,
  or a simple sufficient statistic the same evidence and resources. If it
  reproduces the purported gain, narrow or retire the claim.

**Start after the current proof lane:** F3 gives the clearest scientific test.
First formalize a pair of unseen target mechanisms that are identical under all
source experiments and diverge under exactly one allowed target intervention.
Then demand a constructive sample-complexity separation on a growing family,
with a strong adaptive control. The small pair is a falsifier, not the success
condition. Before starting each frontier proof, promote its precise quantified
statement to a new Lean file with its own AND–OR DAG. Keep proof completion,
empirical evidence, and originality review as three separate gates.

Prior-art starting points, not novelty verification:
[Value Equivalence](https://proceedings.neurips.cc/paper_files/paper/2020/hash/3bb585ea00014b0e3ebe4c6dd165a358-Abstract.html),
[Approximate Value Equivalence](https://proceedings.neurips.cc/paper_files/paper/2022/hash/d53538ba21c05fa361d2b21704172753-Abstract-Conference.html),
and [Bandit Algorithms](https://sites.ualberta.ca/~szepesva/pubs.html) for
sequential information lower bounds.


## Frontier Lean Statements (Append-Only; R0 First)

The declarations below are appended to [`src/Target.lean`](src/Target.lean)
under `FrontierBlueprint`. Each is a Lean proposition specifying the type
that a future theorem must inhabit, not an axiom, proof, or solved milestone.
This keeps the existing R0 checker clean: no new proof placeholders or edges
from R0 into F1–F6. Leave the active proof states untouched. After R0, open
F1, then F2, F3, F4, F5 and F6 in order; the earlier dependency table records
scientific prerequisites, not extra dependencies of the R0 proof.

These are finite, deterministic first milestones. Choose each concrete
problem family and bounds before proving it and test for vacuity, especially
empty classes, privileged inputs, trivial regret caps, and zero-cost models.
The stochastic, anytime-rate, and empirical generalization claims in the
frontier program are follow-on gates; these declarations do not prove them.

### Lean F1 · Online learning and retention

**Status: OPEN.** Future theorem conclusion: `FrontierBlueprint.F1OnlineRetentionTarget …`.

```lean
def F1OnlineRetentionTarget {Action Feedback : Type} [DecidableEq Action]
    (bits coordinates maxSwitches : Nat)
    (admissible : List (OnlineRound Action Feedback) → Prop)
    (informative : List (OnlineRound Action Feedback))
    (retention : (Fin coordinates → Int) → (Fin coordinates → Int) → Nat)
    (regretBound retentionBound : Nat → Nat) : Prop
```

### Lean F2 · Memory and retrieval frontier

**Status: OPEN.** Future theorem conclusion: `FrontierBlueprint.F2MemoryFrontierTarget …`.

```lean
def F2MemoryFrontierTarget {World History Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (publicHistory : World → History) (bits probeBudget frontier : Nat) : Prop
```

### Lean F3 · Causal transfer to a held-out mechanism

**Status: OPEN.** Future theorem conclusion: `FrontierBlueprint.F3CausalTransferTarget …`.

```lean
def F3CausalTransferTarget {World Source Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (sourceEvidence : World → Source) (heldOut : World → Prop)
    (warmBudget coldBudget lossCap : Nat) : Prop
```

### Lean F4 · Active multimodal grounding

**Status: OPEN.** Future theorem conclusion: `FrontierBlueprint.F4GroundingTarget …`.

```lean
def F4GroundingTarget {World ViewA ViewB Query Reply Goal Decision : Type}
    (p : ProbeProblem World Query Reply Goal Decision)
    (viewA : World → ViewA) (viewB : World → ViewB)
    (anchorBudget lossCap : Nat) : Prop
```

### Lean F5 · Budgeted long-horizon control

**Status: OPEN.** Future theorem conclusion: `FrontierBlueprint.F5BudgetedHorizonTarget …`.

```lean
def F5BudgetedHorizonTarget {State Observation Action Probe Recall Revision : Type}
    (p : HorizonProblem State (Move Action Probe Recall Revision) Observation)
    (initial : State → Prop)
    (reference : HorizonPolicy (Move Action Probe Recall Revision) Observation)
    (slack : Nat → Nat) : Prop
```

### Lean F6 · Integrated resource separation

**Status: OPEN.** Future theorem conclusion: `FrontierBlueprint.F6IntegratedSeparationTarget …`.

```lean
def F6IntegratedSeparationTarget {Algorithm : Type}
    (measure : Nat → Algorithm → ResourceOutcome)
    (integratedClass restrictedClass : Algorithm → Prop)
    (regretCap otherCap factor : Nat → Nat) (start : Nat) : Prop
```

At activation, instantiate the target and make its proof DAG explicit. For
example, the F3 theorem will take the shape
`theorem causalTransfer : FrontierBlueprint.F3CausalTransferTarget problem sourceEvidence heldOut warmBudget coldBudget lossCap`,
with those objects supplied by the independently specified instance. Do not add
that proof declaration until F3 is active.

### Exact Lean proposition bodies

```lean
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
```

```lean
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
```

```lean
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
```

```lean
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
```

```lean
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
```

```lean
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
```


## F1 Kickoff: First Concrete Proof Lane (F1.1 SOLVED)

R0 is recorded as SOLVED. Keep it unchanged. Start F1 with
`FrontierBlueprint.F1DelayedSwitchBenchmarkTarget` in
[`src/Target.lean`](src/Target.lean). The named theorem
`FrontierBlueprint.delayedSwitchBenchmark` proves the stated benchmark.

### Protocol and exact target

One hidden Boolean skill can switch over time. At round `t`, the learner
receives the clock and only outcomes from rounds strictly before `t - D`;
indices here start at zero, and subtraction saturates. After the delay they
arrive exactly, in order. The observer can report the truth but no pending
event is available to the policy. Predict the latest delivered outcome, or
`false` before any delivery. The switching comparator knows the outcome
sequence in hindsight and pays zero mistakes on a prefix with at most its
allowed number of switches.

1. **Upper bound at every prefix:** mistakes on the first `n` rounds are at
   most `min n ((D + 1) * (S_prefix + 1))`, where `S_prefix` is the actual
   number of switches in those rounds. This is an upper bound, not a
   tightness claim for positive delay.
2. **Tightness for D = 0:** every deterministic causal predictor has a
   length-`T` stream with at most `S` switches that causes at least
   `min T (S + 1)` mistakes. Here a hard stream may depend on the fixed
   predictor in the lower-bound construction, not on secret future data
   supplied to the learner.

### F1.1 proof DAG

| Node | Dependencies | Statement | Strategy A | Strategy B | ITERATION_COUNT | Status |
|---|---|---|---|---|---|---|
| F1.1a | None | The evaluator calls the policy with exactly the available prefix and makes at most one error per round. | Induct on the remaining labels. | Rewrite the recursion as a fold and prove an accumulator invariant. | 0 | SOLVED |
| F1.1b | F1.1a | After the default window, each error has a switch within the last `D + 1` adjacent pairs. | Prove an interval with no adjacent changes is constant. | Choose the first differing index between the delivered label and the current label. | 0 | SOLVED |
| F1.1c | F1.1b | Every switch is chargeable on at most `D + 1` rounds. The default window contributes at most `D + 1` errors. | Sum over the union of switch windows. | Charge each mistake to its latest eligible switch and bound each preimage. | 0 | SOLVED |
| F1.1d | F1.1a | At zero delay, oppose the predictor for `min T (S+1)` rounds and extend constantly. | Recurse on a growing history and prove length and mistake invariants. | Induct on the forced prefix, then prove a separate constant-padding lemma. | 0 | SOLVED |

**F1.1a.** `delayedMistakesFrom_at_round` gives the public prefix `labels.take (t - D)`. `delayedMistakesFrom_le_length` bounds the mistake count by the remaining rounds. All 20 falsifier checks and the warning-free build passed.

**F1.1b.** `lastArrived_mistake_has_switch` locates a switch with right endpoint `s` in `t − (D + 1) < s ≤ t`. The interval proof and its axiom check passed. The falsifier checked all streams through length six at delays 0–8, including both endpoints.

**F1.1c.** `F1Window.count_window` counts the rounds of a switch window inside a prefix as `min (n − s) (D + 1)`. `lastArrived_prefix_upper_bound` sums these windows and also applies the length bound. A separate simulator matched all 25,344 checked cases, and the build and axiom audit passed.

**F1.1d.** `zeroDelay_adversarial_lower_bound` constructs the opposed prefix from the actual public history and repeats the last bit for padding. Independent replay verified 3,765 witnesses. Lean accepted the universal theorem, including `T = 0`, with axioms `[propext, Quot.sound]`.

**F1.1 verification.** The build and fresh warnings-as-errors compilation both
exited 0. The source-wide placeholder scan found no matches. The original
target statement and the R0 proof and roadmap were byte-verified. All four
leaves passed on Strategy A with zero failed verifier cycles or pruned branches.

```text
'FrontierBlueprint.delayedSwitchBenchmark' depends on axioms: [propext, Classical.choice, Quot.sound]
```

**What makes the next stage hard:** After F1.1, replace the full-history
audit policy with an executable finite-state online adapter; bound its
checkpoint bytes, make edits change a real readout and leave protected-task
predictions invariant. Then add separately priced/missing or noisy feedback
and competing scopes, and compare with a strongest same-information adapter
and an impossibility case. A one-bit last-label controller proves neither
high-probability continual-learning regret nor protection of a general neural
model. Keep F1 OPEN until the broader claims are proved on a concrete class
with a justified comparator and retention metric.

## Overnight Queue: F1.1 → F2.1 → F3.1

This is the queue of concrete proof milestones, not a claim that the full
frontier tracks are solved. Keep R0 and in-progress edits intact. Pass each
phase's Lean and axiom gates before promoting it. If a phase is still open
after its allowed branches, checkpoint the exact blocker without marking
it solved or skipping ahead under a false success report. Do not start F4–F6.

### F2.1 — An exact checkpoint-memory / reacquisition frontier (SOLVED)

Target: `FrontierBlueprint.F2ArchiveParityFrontierTarget` (appended to
`src/Target.lean`). Two bits are visible to the encoder; one bit is
requested only after restart. A decoder can commit immediately or pay once
to read **the other** bit, then commit. The target is exact worst-case
loss (read price plus wrong-answer penalty), not average accuracy:

| Durable bits | Exact frontier | Upper witness |
|---|---|---|
| 0 | Wrong-answer penalty | Guess without buying. |
| 1 | Minimum of read price and wrong-answer penalty | Choose parity plus one read, or the cheapest no-read plan. |
| 2 | Zero | Store the two bits directly. |

**F2.1 proof DAG.** F2.1a–d SOLVED. ITERATION_COUNT: 0. After the full F1
audit, the resumed composition proved `FrontierBlueprint.archiveParityFrontier`.
The clean build, placeholder scan and imported axiom check passed.
Lean reported `[propext, Quot.sound]`. No branch was pruned.

1. **F2.1a:** Encode/decode witnesses for all three caps; prove that parity with the other bit reconstructs the requested bit. **A:** cases on the two bits and goal. **B:** factor out a Boolean XOR cancellation lemma and rewrite.
2. **F2.1b** (after a): Zero-cap lower bound. Compare two worlds with the same other bit and different requested bits. The checkpoint is unique. **A:** split on the decoder's plan. **B:** prove both worlds share the full available transcript and one commitment must fail.
3. **F2.1c** (after a): One-bit lower bound. If a decoder reads on any reachable code/goal pair, that execution pays at least the price. If not, a collision among the four worlds forces the same guess on a differing requested bit. **A:** finite pigeonhole and cases. **B:** derive distinct codes if all no-read guesses succeed, then contradict cardinality.
4. **F2.1d** (after a–c): Combine bounds and the nonnegative two-bit lower bound. **A:** compose the exact-frontier conjuncts. **B:** write monotone upper and lower refinements before bundling.

**Falsify first:** price zero, penalty zero, equality of price and penalty,
goal ordering, and a read that accidentally exposes the requested bit.
Keep full F2 OPEN: this does not cover noisy recall or large goal classes.

### F3.1 — Exact sparse-change transfer with active parity probes (SOLVED)

Target: `FrontierBlueprint.F3SparseParityTransferTarget` (appended to
`src/Target.lean`). The unknown target has `n` Boolean action-effect
coordinates. A warm learner receives a source word and is promised at most
one flipped coordinate. A cold learner has no source word. Both choose from
the same binary parity probes. The terminal decision must recover **the
whole target word**, not predict just a chosen coordinate.

Goal: construct a warm learner with at most B probes whenever `n + 1 ≤ 2^B`,
and show every cold learner needs at least n probes for uniform exact
recovery. Thus on growing instances the one-flip transfer budget is
logarithmic versus linear in this stated model. This is an information
separation over starting cold; it does not prove superiority to another
strong warm method or discovery of unknown factors.

**F3.1a–d SOLVED.** The calibration root and growing-family witness are in [F3Calibration.lean](src/F3Calibration.lean). [Strict compiler and axiom trace](audits/full_f3/FORMAL_TRACE.txt).

1. **F3.1a:** Prove parity of a mask after one bit flips differs from source
   parity exactly when the mask contains that coordinate. **A:** induct on a
   list of coordinate contributions. **B:** prove a fold-XOR update law and
   isolate the index.
2. **F3.1b** (after a): Encode no-change as 0 and assign every possible change
   a distinct nonzero B-bit code. Use its bit positions as probe masks and
   prove decoding is exact after B probes. **A:** bounded natural digits
   `i+1` and their uniqueness. **B:** explicit finite injection into Boolean
   words, then use the inverse on its image.
3. **F3.1c:** Prove any binary contingent tree of depth B has at most
   `2^B` reachable terminal transcripts; if it succeeded uniformly, distinct
   target words would reach distinct committed answers. **A:** count leaves
   by induction on fuel and use finite injections. **B:** pad short transcripts
   with a canonical suffix and prove injectivity via the first divergence.
4. **F3.1d** (after b and c): Compose upper and lower targets; establish the
   strict gap on a nontrivial growing instance. **A:** explicit power-of-two
   family. **B:** logarithmic code-size bound with arithmetic certificate.

**Falsify first:** no-change/one-change code collision, n=0 and n=1,
early-stopping leaves, failure to exclude an over-budget run, or masking
that reveals a world identifier. Keep F3 OPEN after this proof: the
usual warm syndrome decoder is an equally informed control, and the
promise of a reusable factorization is part of the model, not learned.

## Full-Track Execution Gate: F1 → F2 → F3

**This supersedes the earlier overnight queue as a scheduling instruction.**
F1.1, F2.1, and F3.1 are baselines and calibration theorems, not completion
gates for F1, F2, and F3. Preserve all completed and in-progress proof edits,
including any early F2.1 work. Finish full F1 before doing more F2 work, and
finish full F2 before doing F3 work. R0 and its DAG stay unchanged. F4–F6 are
not in this run.

When activating a full track, freeze one explicit nontrivial problem class,
state the quantified upper and lower targets in Lean, and instantiate all
evaluation functions independently of the candidate algorithm. Write a new
proof DAG whose leaves point to those declarations. The existing
`FrontierBlueprint` propositions are interfaces, not proofs that any
interesting class inhabits them. Add new definitions in scoped research
namespaces as needed; don't change existing compiled statements to make a
proof easier. Finite distributions, finite streams, and rational arithmetic
can be formalized locally if useful; a reduction to a vacuous deterministic
special case does not satisfy the stochastic goals below.

### Full F1 · Online learning, retention, and a regret/feedback bound — SOLVED for the frozen model

#### Preserved design draft before the exact FullFrontier roots

This earlier model and its proposed DAG are retained as research notes. The active
F1 proof and audit use the supplied `FullFrontier` declarations and the formal
dependencies below. The draft's claims and audit do not certify that root.

The class has two independently drifting binary action effects and a stored protected
weight. In an epoch the latent effects are fixed. Each can change at the next epoch,
independently of the other. The calendar of possible changes is public. The learner
receives no change flag. Applying action bit `a` to an effect bit `θ` gives `a XOR θ`;
the desired outcome is zero. The evaluator counts the two realized action losses.
The policy sees only the weights and legally delivered calibration observations.

Offset zero scores the first decision and takes a hidden calibration snapshot.
During the next `r` rounds the market offers a read of that snapshot after scoring.
Each subscribed attempt costs `p`, including an entirely erased reply. Each head's
delivery bit is an independent fair coin on each attempt. There are `L` subsequent
closed rounds. The environment supplies no current loss, truth bits, or timing of
actual drift to the updater. A standing subscription can use the same three stored
weight bits after any reset. The hindsight switching comparator may decline all reads.

| Leaf | Frozen obligation | Primary proof | Alternative | Status |
|---|---|---|---|---|
| F1.A | Finite live weights, causal update, reset equivalence, changed decision, protected-task risk | Compute the codec and prove transition invariants | Induct on a public message trace | OPEN |
| F1.B | Exact IID erasure law and simultaneous coverage for every prefix of a declared horizon | Enumerate uniform tapes and count coverage in the product | Count the union of per-scope failure events | OPEN |
| F1.C1 | Conditional on exogenous coverage, upper-bound paid cost and regret at every prefix and instantiate the original interface | Bound acquisition and prove the weights are correct for exploitation | Amortize loss over epochs and partial epochs | OPEN |
| F1.C2 | Exhibit a growing sublinear regime and an indistinguishability failure regime | Bound the ratio explicitly and pair two hidden worlds | Induct on the common observation history | OPEN |
| F1.D | Independently score held-out streams, actual fresh-process resets, and frozen and matched ordinary estimators | Run the frozen comparison protocol on identical tapes | Diagnose protocol or implementation failure before promotion | OPEN |

The `2B / 2^r` failure bound concerns `B` epochs simultaneously. Erasures
hide feedback and can change decisions. They do not corrupt the independent
ground-truth loss. The upper theorem charges every paid attempt. The domain
includes independently chosen effect words and all finite erasure outcomes.
The proof, source review and held-out audit have separate completion gates.

- **F1-A: Executable learner.** Complete or verify F1.1 first. Lift to multiple
  independently changing action-effect scopes with finite mutable checkpoint
  state. Implement both the update and resumed forward decision. The learner
  itself must propose its updates from legally arrived feedback, persist real
  finite-precision weight changes, and demonstrate a reset case whose prediction
  differs from the frozen pretrained checkpoint. Prove it cannot read pending
  feedback, future switch times, or the original full history after reset.
- **F1-B: Nonvacuous feedback model.** Include feedback that is noisy or missing
  and separately priced under a stated identifiable stochastic mechanism,
  as well as delay and drift. Include both a genuinely changed and a genuinely
  protected scope. Separate irreducible noise from learner mistakes.
- **F1-C: Upper and lower guarantees.** Prove an explicit prefix-uniform bound
  on decision regret **plus feedback prices** against a defined switching
  comparator, and a retention-loss bound on an independently declared class of
  protected tasks. The regret bound must be sublinear in at least one growing,
  nontrivial regime. Prove a lower bound or identifiable failure regime for
  conflicting feedback, hidden drift, or no observable distinction. An exact
  R0 checkpoint guarantee alone is not evidence that weights learned anything.
- **F1-D: Held-out audit.** Compare with a frozen learner and a strong matched
  ordinary updating/statistical model. Separate actual weight changes from
  retrieval and prompt history. If a required empirical audit is not done,
  label it pending rather than claiming full-track completion.

**OR:** Analyze fixed-share/change detection with a scoped update, or design a
certificate-based policy with a simple independently analyzed fallback.
**Falsifiers:** huge allowance making the regret inequality tautological,
protected class chosen after updates, weights irrelevant to inference, free
feedback supplied only to the candidate, or vacuous admissible streams.

### Full F2 · A scaling memory/retrieval frontier under goal shift — SOLVED for the frozen model

- **F2-A:** First finish or verify F2.1 as a finite calibration result.
- **F2-B: Growing class.** Choose and declare a growing compositional goal class
  before evaluation, with the encoder unaware of the later goal. Explicitly
  meter B durable bits, working storage, metadata, and at most Q adaptive paid
  retrievals. Include availability failures or noisy/correlated recall, not
  only reliable recovery. Use a fixed law or worst-case class known to all
  methods, and require a nontrivial case where a goal shift changes what
  information matters.
- **F2-C: Frontier and accounting.** Give a constructive scheme and a matching
  lower bound up to stated constants or a justified gap on the same model.
  Bound decision loss plus recall price as a function of B, Q, goal family
  size and recall reliability. Lower bound must range over the allowed
  encoders, including non-linear or randomized ones if the model permits
  them, and not silently disallow adaptive recall. Identify two parameter
  regimes with genuinely different resource tradeoffs.
- **F2-D: Matched audit.** Compare to ordinary sufficient statistics, raw
  reservoirs and goal-aware recovery under the same complete budget. Report
  unavailable recall and stale evidence. Do not count shared decoder constants
  as learned memory or hide the per-world record in indexing/metadata.

**OR:** Use an interactive communication/packing argument and constructive
coding, or a witness encoder plus adaptive decision-tree lower bound.
**Falsifiers:** uncharged side channels, goals that always request the same
fact, unrecoverable distinctions quietly made free, or claiming infinite
capacity from a finite checkpoint.

### Full F3 · Discover and transfer action mechanisms — SOLVED for the frozen model

- **F3-A:** First finish or verify F3.1 as a conditional transfer baseline.
- **F3-B: Learned source structure.** Choose a growing family with observable
  source actions/replies, not a supplied complete effect table or a supplied
  true grouping of causal factors. Define an independently frozen held-out
  composition/mechanism class where some effects genuinely change. Allow
  limited legal target interventions and explicitly define which observation
  patterns distinguish candidate laws. Hold out entire mechanisms, not just
  action names or positions.
- **F3-C: Upper and lower guarantees.** Construct the learner and prove a
  nontrivial target intervention/sample-complexity and decision-loss bound
  that scales with changed pieces under explicit identifiability conditions.
  Prove a lower bound against target-null indistinguishable mechanisms.
  Include an equally informed warm comparator given the same source outcomes,
  actions and budget; a separation only from a cold learner is not a full
  architecture advantage. If a strongest warm method matches, report the
  equivalence and narrow or leave the architecture claim OPEN.
- **F3-D: Independent stress test.** Score unseen rules and actual decisions,
  not alignment alone. Include a different-action/same-observation control,
  erroneous transfer and a credible structural or belief learner at matched
  data, intervention cost and computation. No held-out tuning or toy result
  promoted as broad generalization.

**OR:** Identify changes by legal discriminating interventions and prove
coverage bounds, or induce a reusable grammar and charge the full proposal
search before proving compositional prediction.
**Falsifiers:** privileged mechanism labels, exact source-world oracle,
observable task identifier that gives the answer, and increasing target
examples only for the favored architecture.

### Promotion and overnight stop behavior

Each full track needs a named Lean proof of its frozen quantified targets,
verified axiom dependencies, a clean build with no placeholders, and the
relevant independent audits above. A small milestone, failed experiment,
unproved proposition, or blocked validation never marks a full track solved.
If time, tooling or proof limits prevent completion, save the active leaf and
exact blocker. Do not skip ahead or rewrite the gate. Stop after full F3 or
a documented blocker; no automatic F4 work.

## Full-Track Formal Roots and Proof Dependencies

The new `FullFrontier` namespace at the end of `src/Target.lean` freezes
concrete typed models, helper propositions, and three root propositions. Each
row is OPEN with iteration count 0. These are statements for Codex to prove,
not assumed results. The earlier **Full-Track Execution Gate** still governs
promotion and independent audits. Do not confuse this scoped program with a
general AGI theorem: bounds rely on stated feedback, erasure, and identifiability
conditions. If an assumption is too strong for the intended claim, document
the limitation rather than rewriting a theorem to pass. Preserve R0, F1.1,
and any existing F2.1/F3.1 proofs.

### F1: `FullFrontier.F1FullModelTarget` (SOLVED)

**Active freeze.** The exact F1 model and target block in `src/Target.lean` has
SHA-256 `db90d5d4b18cd287680f68dfc1a04dab410c302d08c2f07d911cf476ca12a02f`
from `namespace FullFrontier` through the end of `F1FullModelTarget`.
The held-out primary comparison uses 128 local rounds, stride 4, delay 2,
window 3 and unit purchase price per scope. Conditional on a scheduled query,
each report is correct with probability 62/64, erased with probability 1/64
and flipped with probability 1/64, independently. The evaluator owns label
truth, pending arrivals and drift. Reset comparisons use the actual signed
weight and the separately metered window. The fixed controls are frozen,
last-delivered, and ordinary window majority. Proof and independent audit
results are recorded separately.

**Concrete model.** Scheduled, priced feedback with local delay, erased or
corrupted labels, drifting binary effects, finite signed weights, and scope-local
writes. A learner stores the last W scheduled reports once they arrive. The
arrival source, not the learner, holds pending feedback. The report window is
charged separately from the durable per-scope weight bits. Do not use truth in
the policy. The guarantee is conditional on strict honest majority in full
arrived windows; the finite noise lift turns independently justified
bad-window mass bounds into a simultaneous guarantee. An unrestricted noise
law has no unconditional guarantee.

| Open proposition in `FullFrontier` | Depends on | Proof path A / fallback B |
|---|---|---|
| `F1WindowFreshTarget` | F1.1a | Bound the oldest sampled index by stride arithmetic / characterize the filtered range explicitly. |
| `F1StableWindowTarget` | Window semantics | Count strict majorities with missing reports counted as errors / pair correct votes against corrupt votes. |
| `F1CausalStreamingTarget` | Arrival and window lemmas | Induct on the clock with a bounded queue invariant / prove append-and-truncate and fold the public event stream. |
| `F1StreamCheckpointTarget` | R0 fold reasoning | Fold append from the exact checkpoint / induction on the resumed suffix. |
| `F1CheckpointRetentionTarget` | R0 frame reasoning | Use append and unchanged coordinates / pointwise induction on writes. |
| `F1ActualLearningTarget` | Streaming/write semantics | Evaluate the supplied informative stream and protect the other readout / expand the singleton update and split on coordinates. |
| `F1PaidRegretTarget` | Freshness, stable window, F1.1 charging | Bound warm-up, charge each nonstable window to one switch, count purchases / count a union of intervals around switches. |
| `F1SquareRootRegimeTarget` | Paid regret | Set horizon m², stride m and bound the arithmetic / derive the inequality from the separate mistake and purchase bounds. |
| `F1IndistinguishableFeedbackLowerTarget` | None | Partition times by the predictor's Boolean output / induct over indices. |
| `F1FiniteNoiseLiftTarget` | None | Sum pointwise indicators with finite weights / induct on the bad-event list using a union bound. |
| `F1FullModelTarget` | All F1 rows | Compose proofs / bundle them via a separate certificate theorem. |

**F1 proof disposition.** All ten helper propositions and their conjunction passed
the proposer, falsifier and verifier checks. Import `F1Proof` for the named
witness `FullFrontier.f1FullModel : FullFrontier.F1FullModelTarget`.
The official build and fresh warnings-as-errors checks passed, the source
placeholder scan returned no matches, and the falsifier checked 10,368
stream, schedule and prefix combinations. No proof branch was pruned.

```text
'FullFrontier.f1FullModel' depends on axioms: [propext, Classical.choice, Quot.sound]
```

**Growing stochastic regime.** As a mathematical consequence of the conditional
bounds, take two scopes with a fixed switch budget per scope, fixed price and
delay, horizon `n = m²`, stride `m = 2^k`, and width `W = 2k + 1`. Under the
stated independent probability `1/32` of an erased or wrong report, any fixed
full window fails honesty with probability at most `2^W (1/32)^(k+1) = 1/(16m³)`.
There are at most `m` distinct full windows per scope. With probability at
least `1 − 1/(8m²)`, every prefix of this horizon satisfies the paid bound.
Its full-horizon value is `O(m log m)` against the zero-cost hindsight
comparator. This calculated IID corollary uses the union inequality; the
compiled root accepts arbitrary finite weighted laws and leaves their event
masses explicit.

**F1-D: PASS.** An independent reconstruction verified the 12 locked
inputs, four seed openings, all 72 stream/condition pairs, all 9,933 qualifying
prefix checks and all 24 held-out process resets. On 2,048 primary decisions,
the learner made 361 errors and paid 512, for a total of 873. Frozen/no-buy
scored 1,051, ordinary window majority tied at 873, and last-nonmissing scored
709. Protected-task scoring found zero errors in 18,432 checks. The verified
result concerns the supplied scoped model and the stated observation law.
[Full results and reproduction](audits/full_f1/WINDOW_RESULTS.md) ·
[Fresh-process reset receipts](audits/full_f1/heldout_v1/reset_receipts.json).

For the full-track audit, compare actual streaming and restored predictions
against frozen weights and a matched ordinary last-delivered/majority learner.
A gain over ordinary updating is an empirical question, not a consequence of
these proofs. A user-specified regime with independently validated bad-window
mass is needed before giving a numerical probability guarantee.

### F2: `FullFrontier.F2FullModelTarget` (SOLVED)

**Active freeze.** The supplied F2 declaration block has SHA-256
`9d3579881bcbace759117c9c61991f915b5a758c4d2f22ce81ca548cc50361c2`.
The comparisons use the same post-encoding goal, masked reply, paid attempts,
and erasure schedule. Raw coordinate retention and a goal-aware parity decoder
are the matched baselines. Durable bits, working storage and reply traffic are
reported separately.

**Concrete model.** All n-bit words and n future goals, with a B-bit
checkpoint, Q charged retries, and up to E adversarial erasures. A successful
read returns every bit except the requested one; this strong, explicitly
stated side-information model is not general random access or arbitrary noise.
Worst-case regret plus recall cost is exactly zero if B≥n, the full wrong-bit
penalty if B=0 or Q≤E (and B<n), and the minimum of the penalty and
(E+1) times the read price otherwise. Intermediate checkpoints can encode
parity; no extra bits can improve the worst-case value in this model.

| Verified proposition in `FullFrontier` | Depends on | Proof path A / fallback B |
|---|---|---|
| `F2NoTargetLeakTarget` | None | Use function extensionality and split on the goal / rewrite the masked coordinate. |
| `F2AchievabilityTarget` | No leak, F2.1 parity lemma | Encode the full word, parity, or constant according to the cap, and retry after erasures / recursive plan with success by the (E+1)th attempt. |
| `F2LowerBoundTarget` | No leak | Find a checkpoint collision; follow the same erased prefix until commitment or charged read. For B=0 even the successful reply can be matched / use indistinguishable transcripts and injection into checkpoint codes. |
| `F2FullModelTarget` | All F2 rows | Compose the witnesses and lower bounds / prove each resource regime independently and combine. |

Falsifier cases: B=0, Q=0, E≥Q, zero cost, and a decoder that attempts an
illegal extra retry. Audit parity against raw retention and a strong
goal-aware decoder under the identical side-information model. Do not
extrapolate to storage with unrelated side channels.

**Existing F2 gate.** `FullFrontier.f2FullModel : FullFrontier.F2FullModelTarget`
passed the clean build, source scan and fresh axiom audit. Its three conjuncts
above are verified. The independent paid-retrieval audit checked 95,500 in-class
cases, all deterministic encoder partitions through three bits, and real priced
erasures. The matched parity decoder attained the same costs. The separately
named streaming extension below does not participate in this gate.
[Proof](src/F2Proof.lean) · [Independent comparison](audits/full_f2/RESULTS.md).

```text
'FullFrontier.f2FullModel' depends on axioms: [propext, Classical.choice, Quot.sound]
```

### F3: `FullFrontier.F3FullModelTarget` (SOLVED)

**Execution freeze.** The exact declaration block from `structure LatentSource` up to `end FullFrontier` hashes to `fef60f0c8402399c5b7bd6dcb8accaa2d67b118d221cefadad79babd29d28e0d`. The calibration block from `abbrev MechanismWord` up to its namespace end hashes to `38301634f4d4568d4b6025bf88e5da6ee2044fe891702893a401d1f3bbb725de`. Before proof attempts the [held-out protocol](audits/full_f3/PROTOCOL.md) was frozen at SHA-256 `a336e7519a3cea2e05fa148684fc28208de05262771b722ed97245642900ed1a`. It charges source acquisition separately, compares matched syndrome and adaptive belief learners, and scores complete decisions on fresh mechanisms. F2.D passed before F3 began.

**Concrete model.** The learner receives source intervention replies at public
contexts. Fingerprints separate unknown groups, but the learner is not given
their identifiers or membership. All latent factors are represented. A new
target retains that grouping and may change at most one factor sign. Same legal
parity macro-actions for all learners; evaluator-only access to target bits.
The terminal choice must be correct for the whole action-effect word. The
transfer theorem is for a novel factor effect under an inferred shared
factorization, not for altered target topology or arbitrary unforeseen rules.

| Verified proposition in `FullFrontier` | Depends on | Proof path A / fallback B |
|---|---|---|
| `F3SourceBudgetTarget` | None | Count the public schedule / sum fixed-length rows. |
| `F3SourceDiscoveryTarget` | None | Recover fingerprint equivalence from separating responses / reduce list equality to indexed equality. |
| `F3WarmTransferTarget` | Source discovery and F3.1 parity | Choose representatives using the observed equivalence and lift masks / learn an ordered quotient by repeated elimination and reuse the single-flip code. |
| `F3WarmLowerTarget` | F3.1 tree bound | Count the k+1 distinguishable target words for one source / inject each into its terminal transcript. |
| `F3ColdLowerTarget` | F3.1 tree bound | Lift all 2^k assignments to distinct action-effect words using surjectivity / restrict to representative actions and prove injectivity. |
| `F3FullModelTarget` | All F3 rows | Compose discovery, warm optimality bound, and cold separation / bundle independently proven bounds. |

The warm lower bound applies to competitors with the same source evidence:
a matched syndrome decoder may attain it, so do not claim it was beaten.
Report source probes separately from target probes; one fresh composition
stress test must guard against leaking the factor IDs through annotations.
A broader claim about genuinely new factorization needs its own later target.

**Full F3 formal gate — SOLVED.** [`FullFrontier.f3FullModel`](src/F3Proof.lean) composes `f3SourceBudget`, `f3SourceDiscovery`, `f3WarmTransfer`, `f3WarmLower` and `f3ColdLower`. With k represented factors and a preserved, initially unobserved grouping, a(c+1) source queries identify the equivalence classes and old responses. One legal parity bit per target intervention suffices in ⌈log₂(k+1)⌉ rounds for any zero-or-one-sign change. The arbitrary adaptive tree lower bounds count k+1 distinguishable assignments for a fixed known source and 2^k for a cold learner given the grouping. A one-probe-short guarantee fails in the corresponding regime. The sparse calibration, growing-family witness and five full helpers passed the proposer, falsifier and strict compiler checks. The falsifier checked early commits, duplicate leaves, empty dimensions, 4,096 arbitrary depth-one trees on a registered public instance, and repeated-action cancellation. No proof branch reached its pruning threshold. Reproduce the [typed compiler and axiom trace](audits/full_f3/FORMAL_TRACE.txt) with `python3 -B audits/check_proofs.py F3`.

**Full F3-D held-out gate — PASS.** Twelve untouched sources produced 12 distinct action partitions. Across 52 valid no-change/single-flip episodes the native learner and ordinary syndrome baseline both recovered all 52 whole words, with identical transcripts and 128 target probes each. A matched belief learner also recovered all 52 using 116 target probes. Source-only made 40 errors. Each warm arm incurred 2,132 source queries under per-deployment accounting. The official evaluator acquired 428 source replies once per distinct source and reused those deterministic transcripts. After release, the [independent per-episode replay](audits/full_f3/heldout_v1/source_replay.json) reacquired all 2,560 scheduled replies over 52 primary plus 12 stress episodes and reproduced the inputs supplied to all 256 warm deployments. In the separate cold panel the supplied-grouping control recovered 176/176 whole words with 768 target probes. With the warm target budget it missed 112/176. All four warm methods failed on all 12 two-flip stress targets. That panel deliberately violates the sparsity assumption. The architectural-superiority claim remains OPEN.

The [results and native replay commands](audits/full_f3/RESULTS.md) link to the matched comparisons and source/target accounting. The [raw wire and intervention receipts](audits/full_f3/heldout_v1/evidence.jsonl.gz), [summary](audits/full_f3/heldout_v1/summary.json) and [independent replay](audits/full_f3/heldout_v1/independent_review.json) cover 608 deployments and 528 separately metered control probes. The [source lock](audits/full_f3/SOURCE_LOCK.json) covers 22 inputs and the final oracle-free learner binary. Before any learner outcomes, a [Darwin resource amendment](audits/full_f3/DARWIN_RESOURCE_AMENDMENT.md) replaced an unsupported virtual address ceiling with a measured 256 MiB peak-RSS criterion for every arm, alongside the same five-second CPU and wall limits. The held-out opening ran once.

```sh
lake --wfail build
lake -f lakefile.proofs.toml --wfail build
python3 -B audits/full_f3/audit.py --heldout .lake/f3-custody/seed.bin --commitment audits/full_f3/COMMITMENT.json --lock audits/full_f3/SOURCE_LOCK.json --output audits/full_f3/heldout_v1 --confirm-after-proof
python3 -B audits/full_f3/review.py audits/full_f3/heldout_v1
```

Use the released seed bytes and a new directory to reproduce the native run. The review command uses the archived opening and needs no new learner executions. The exact final root axiom traces are:

```text
'FullFrontier.f2FullModel' depends on axioms: [propext, Classical.choice, Quot.sound]
'F2OnlineSketch.onlineSketch' depends on axioms: [propext, Classical.choice, Quot.sound]
'FullFrontier.f3FullModel' depends on axioms: [propext, Classical.choice, Quot.sound]
```

## F2 streaming-sketch extension — formal root SOLVED, F2.D PASS

The F2 completion gate remains `FullFrontier.F2FullModelTarget` and its existing no-leak, achievability and lower-bound DAG above. The streaming question adds chronological ingestion and byte-level restart to that channel. Its separate formal root is `F2OnlineSketch.OnlineSketchTarget`. The nine declarations in [the Lean model](src/F2OnlineSketch.lean) are proof obligations. The executable has a separate empirical gate, F2.D.

### Query family, access and score

Start an external word of dimension n at zero. Each of T ticks delivers a no-op or a flip at one public coordinate. Ingestion receives just the current event and its previous B-bit state. Its type is `Fin (2^B)`; the public horizon, dimension and split clock carry no input-dependent information. Freeze the checkpoint before revealing a single adversarial coordinate g in `Fin n`. Ground truth is the bit at g in an independent replay of the entire event stream. A fresh decoder gets the checkpoint and g. Only a paid read can supply archive information. On success it sees the final word with g forced to zero. On erasure it sees only that the attempt failed. It can buy at most Q times, and at most E attempts are erased. Both outcomes cost p. The scorer owns the backing word and tape.

For a deterministic encoder/decoder, report the worst binary mistake over streams, goals and legal tapes. For the priced optimum, minimize the worst value of `p × attempts + L × mistake`, with wrong-answer penalty L. A plan that overruns Q fails even when p=0. No query distribution enters either objective. A uniform goal would have log₂ n bits of entropy, exceeding B when n>2^B. The collision argument below counts the 2^n distinct answer vectors; it already applies for B<n and n≤T. One explicit growing regime is n=2^(B+1), T=n². Reservoir averages over frozen public seeds are a separate empirical statistic.

### Upper and lower claims

The streaming candidate toggles a packed coordinate if B≥n, keeps the total parity if 0<B<n, and has one possible state if B=0. A full checkpoint answers locally. One parity bit and a successful masked reply determine the goal bit. If Q>E the recovery policy can guarantee zero error with at most E+1 paid attempts. The price-sensitive policy may instead commit immediately. The proposed worst-cost frontier is 0 for B≥n, L for B<n with B=0 or Q≤E, and min(L,(E+1)p) otherwise. The upper bound covers every horizon. Matching optimality is proposed for n>0 and T≥n.

At T≥n every word has a canonical stream of the same length. At slot i<n it flips i exactly when the chosen word has a one at i, then pads with no-ops. Two distinct words must collide under any deterministic B-bit compressor when B<n, even one that reads the entire stream offline. Choosing a coordinate where the two words differ forces a mistake on one history before successful retrieval. For the priced lower bound, transport the established paid-erasure lower bound through this canonical stream map. The proof must cover what a decoder can distinguish *after* a successful read and charge every preceding erasure. Reachability, collisions and reconstruction each have their own conclusion to prove.

### AND/OR proof DAG

All nine formal leaves below now have named proofs in `F2OnlineSketch`. The table preserves the frozen proof branches. Each leaf passed the independent compiler gate on its first submitted proof. During implementation, B1 needed two local elaboration corrections; these occurred before the independent verifier received the proposal. No branch reached the pruning threshold.

| Leaf | Frozen Lean proposition | Depends on | Strategy A / alternative B |
|---|---|---|---|
| F2.A1 | `CausalFoldTarget` | — | Apply prefix-take and fold-append laws / induct over the prefix with arbitrary initial state. |
| F2.A2 | `NativeCodecTarget` | — | Decompose little-endian digits in base 256 and use the `Fin` bound / prove bit extensionality byte by byte. Include exact length and rejection in both directions. |
| F2.A3 | `ContinuedLearningTarget` | A1, A2 | Rewrite parse-after-serialize then compose the suffix fold / induct over suffix updates on the parsed state. |
| F2.B1 | `StreamingCodeTarget` | Online transition and reference replay | Prove one flip preserves the packed-word/parity invariant and lift by induction / split the three capacity regimes and prove coordinate identities. |
| F2.B2 | `FrontierUpperTarget` | A2, B1, existing F2 upper construction | Identify the restored state with the established encoder, then unfold its concrete decoder bound / split the capacity and price regimes and bound retries directly. |
| F2.B3 | `ExactRecoveryTarget` | A2, B1, existing parity recovery | Induct through erasures to the first success, measuring the same plan once for mistakes and once for reads / index the first surviving slot. |
| F2.C1 | `ReachableWordsTarget` | — | Prove fixed length and evaluate replay at an arbitrary coordinate / maintain a processed-prefix invariant over the public slots. |
| F2.C2 | `CommonGoalCollisionTarget` | C1, existing word collision lemma | Find a common checkpoint and a differing coordinate. A deterministic checkpoint-only guess on that goal errs on at least one of the two histories / derive an impossible injection of all answer vectors. |
| F2.C3 | `FrontierLowerTarget` | C1, existing F2 paid-erasure lower bound | Lift its witness through the canonical stream / use C2 and an erased reply prefix, with a separate matched-survivor pair at B=0. |
| Streaming formal root | `OnlineSketchTarget` | All nine formal leaves | Assemble named proofs / group them by A, B and C. |
| F2.D | Held-out executable audit | Formal root, frozen benchmark and source lock | Replay native checkpoints and score all arms under identical legal tapes; independently reconstruct truth, costs and durable footprints. Preserve a failed receipt if any criterion fails. |

Falsifier cases include T=0, empty prefix or suffix, repeated flips, B=0, partial and full storage, non-byte-aligned checkpoints, invalid lengths or padding, terminal goal flips, Q=0, E≥Q, exactly E erasures before success, and zero or tied prices. Exercise T<n separately from the lower-bound regime. Check that committing to zero can incur one error even when the mistake penalty is zero.

### F2.D executable gate

The [frozen protocol](audits/online_f2/PROTOCOL.md) specifies the held-out rows, generation law, equal-budget arms, denominators, reset checks and passing criteria. FIFO and uniform reservoir retain uncompressed events including no-ops. Each slot costs ⌈log₂(n+1)⌉ bits. Ordinary goal-aware recovery is an independent parity/full-word updater with the same B, Q, E, p, L, post-checkpoint goal and masked replies as the candidate. **Privileged hindsight oracle** receives g before ingestion and builds a goal-specific checkpoint. Report its scores separately. Report mistakes, successful and erased reads, read spend, wrong-answer penalties and durable and wire sizes. For the reservoir, record public seed and clock costs separately.

The [native executable](src/F2OnlineMain.lean) ingests events and answers via an interactive channel. The [benchmark driver](audits/online_f2/benchmark.py) compares uninterrupted ingestion to prefix-save/exit and fresh-process restore/continue, then queries the terminal bytes in another process. The two checks have separate receipts below.

**Formal execution.** A1 `causalFold`, A2 `nativeCodec`, A3 `continuedLearning`, B1 `streamingCode`, B2 `frontierUpper`, B3 `exactRecovery`, C1 `reachableWords`, C2 `commonGoalCollision` and C3 `frontierLower` are SOLVED. The [extension root](src/F2StreamProof.lean) composes all nine. C3 transports the adaptive lower bound through fixed-clock reachability with the original decoder, budget and paid erasure tape. B3 counts the same plan’s mistakes and paid attempts under separate prices. The [compiler and axiom trace](audits/online_f2/FORMAL_TRACE.txt) covers the nine leaves, both roots, and the three original F2 helpers. Reproduce with `python3 -B audits/check_proofs.py F2`. The additional Lake configuration builds the proof modules while retaining the benchmark’s frozen package files. All 11 lock entries matched before the F2.D opening. The [independent procedural custody commitment](audits/online_f2/COMMITMENT.json) was recorded before the opening; it binds one 32-byte seed on the shared host.

The falsifier exercised 55,566 prefix/suffix cases, 99,203 state round trips, 460,558 candidate byte payloads, 1,878 process-model cuts, and 510 independent packing/parity checks. Its decoder checks covered 162,432 priced settings and 4,200 exact-recovery settings. For the lower bound it checked an explicit equal-checkpoint pair whose replies can differ after purchase, a missing final slot when T<n, exhaustion with free reads, and the cost of an erasure followed by success. These checks preceded the independent strict build of the nine-leaf conjunction.

**Blueprint verification.** `lake build` exited 0 (26 jobs). Both streaming modules elaborated with warnings treated as errors, and the source-wide placeholder scan returned no matches. The [source lock](audits/online_f2/SOURCE_LOCK.json) pins the formal model, executable and comparison protocol.

**Historical public rehearsal (before the formal and held-out gates).** The [canonical public replay receipt](audits/online_f2/PUBLIC_SMOKE_V2.json) records 46 distinct native processes, all exiting 0. Direct ingestion and prefix-save/exit/restore/suffix produced identical bytes at B=0, 1 and 10. One one-bit checkpoint answered correctly after one erased and one successful read at price 2, spending 4. On a separate public stream at n=7 and B=6, each of the seven late goals was tested on all three legal erasure tapes. Every cold decoder got only the terminal bytes, its goal and paid replies. Across those 21 cases the native and ordinary arms each made zero errors and bought 28 reads (7 erased). FIFO made 9 errors; the four reservoir seeds made 6, 9, 12 and 9. The privileged early-goal oracle had zero errors and zero reads. These are public fixture measurements from the blueprint stage.

**Subsequent F2.D held-out execution — PASS.** One official opening ran all 11 frozen rows. Independent replay checked 20 panels, 217 stream instances, 4,994 single-query cold resets and 5,862 native process receipts, with zero discrepancies on 39,952 scored arm outcomes. Read [results and per-panel comparisons](audits/online_f2/RESULTS.md), [machine summaries](audits/online_f2/heldout_v1/summary.json) and [raw episode and reset receipts](audits/online_f2/heldout_v1/traces.jsonl.gz). The precommitted maxima were attained. Across this particular mixture the native and matched ordinary arms each made 310 mistakes, bought 4,430 reads and cost 10,242. FIFO made 1,444 mistakes and cost 10,020 with zero reads. All four reservoir repetitions also spent less in aggregate than the native arm. The privileged early-goal control cost 168. The minimax and empirical gates pass; the matched comparison is a tie.

Official invocation from this root (the output directory is exclusive):

```sh
python3 -B audits/online_f2/benchmark.py --heldout .lake/f2-custody/seed.bin --commitment b404d350ddfc3fd51c0c41221f532b9de2ea19cfc26124c36db1d052d5eb4cbd --lock audits/online_f2/SOURCE_LOCK.json --output audits/online_f2/heldout_v1 --confirm-after-proof
python3 -B audits/online_f2/review.py audits/online_f2/heldout_v1
```

The released seed is in [the opening receipt](audits/online_f2/heldout_v1/opening.json); its hexadecimal field decodes to the 32 raw bytes used by the invocation. For native reproduction use those bytes and a fresh output directory. The standalone checker accepts the original receipts directly. Its initial offline run needed a Python 3.9 population-count compatibility fix. The frozen benchmark and its single official run were unchanged.

## F4 execution blueprint · learned observations, verified decisions

**Formal root SOLVED.** Lean checked `F4Grounding.f4FullModel : F4Grounding.F4FullModelTarget`. Its statement and
all 12 leaf signatures are in [src/F4Target.lean](src/F4Target.lean), a companion to
`Target.lean` that imports it. This is a concrete successor to the generic
`FrontierBlueprint.F4GroundingTarget`, not a claim that every instance of that
interface is solvable. `Target.lean`, the old Lake configurations, and original
audit locks remain byte-for-byte intact. This section activates **F4 only**.

**Design.** Neuro-symbolic abstraction is judged by which actions and losses
it preserves, not by pixel reconstruction or global symbol accuracy. A public
epoch and stable sensor IDs allow registered alias changes. A group is a
registered shared failure source; one group may contain camera and caption
copies, either or both may be stale, and missing is not a vote. Joint corruption
is adversarial within the group cap, not IID. A reset or wrong epoch/provenance
map is a contract violation unless modeled explicitly. The trusted check is a
specific partition of the candidate catalog, not automatic full-state access.
A successful check must return the current modeled reply; at most E missed
attempts precede the first delivery. Unreliable check payloads are outside the
formal envelope and are tested separately. The finite catalog, loss table,
source map, check menu and budgets are declared rather than learned in Lean.

Let **P** be minimum over actions of maximum excess decision loss over compatible
worlds. For each legal check q, **V(q)** is maximum over reply cells of the
minimum worst decision loss in that cell. Buy q only if `(E+1)*price(q)+V(q) < P`
and the episode can cover the reserve. Charge actual attempts including erasures;
choose the lowest certified offer with deterministic ties favoring no check.
The upper bound is relative to a world-aware oracle **on the same decision
opportunities**. It is not a global optimal sensing schedule, a closed-loop
policy-value guarantee, or a pointwise win over passive on every true world.
Out-of-contract rounds are charged separately by a worst per-round loss cap.

### AND/OR proof DAG

All signatures below are exact named Lean propositions in namespace
`F4Grounding`. Each listed theorem must inhabit its given proposition without
changing the statement or hiding a solution in assumptions. All 12 leaves and their composition are **SOLVED**. Each passed the proposer,
falsifier and strict compiler gates. Failed verification cycles: **0**. Each
row retains the strategies frozen before the proof work.

| Node / expected proof signature | Depends on | Strategy A | Strategy B |
|---|---|---|---|
| F4.A1 `candidateExact : F4CandidateTarget` | — | Simplify membership in filter and decide | Prove the two directions by list induction |
| F4.A2 `duplicateInvariant : F4DuplicateTarget` | — | Boolean absorption for repeated predicates | Cases on missing/present and mismatch equality |
| F4.B1 `minimaxAction : F4MinimaxActionTarget` | — | Generalized fold invariant for argmin and max membership | Reduce fold to recursive minima and maxima, use cons induction |
| F4.B2 `offerOptimal : F4OfferTarget` | — | Maintain selected-membership, strict improvement and min-score prefix invariants | Prove a reusable left-biased argmin lemma, then specialize |
| F4.B3 `replyCellSound : F4ReplyCellTarget` | A1, B1 | Use true reply cell membership and max-fold bound | Build cell membership explicitly and index the maximum at the real reply |
| F4.B4 `retryDelivery : F4DeliveryTarget` | — | Fuel induction generalizing tape | Characterize first true index and its equality to attempt count |
| F4.B5 `stepResources : F4UnconditionalResourceTarget` | B1, B2, B4 | Split choose and delivery, bound actual spend by reserve | Prove a standalone cap on each runStep branch and lift multiplication |
| F4.B6 `stepCertified : F4StepTarget` | A1, B1–B5 | Split passive/active, exclude none by the tape contract | Derive reply regret and spend independently and add |
| F4.C1 `episodeCertified : F4EpisodeTarget` | B2, B6 | List induction, generalizing initial budget | Telescope a prefix budget ledger and bound the mapped sum |
| F4.C2 `passiveLower : F4PassiveLowerTarget` | — | Evaluate one action and eliminate the given disjunction | Contrapositive: one passive action cannot beat gap in both worlds |
| F4.C3 `strictWitness : F4StrictWitnessTarget` | — | Enumerate four catalog members; simplify decidable evaluations | Explicitly prove candidate membership, cost arithmetic and different output actions |
| F4.C4 `violationBound : F4ViolationBoundTarget` | B2, B5, B6 | Simultaneous loss decomposition, spend and regret induction | Prove budget and the flagged-regret inequality separately, then combine |
| Root `f4FullModel : F4FullModelTarget` | A1–C4 | Assemble named proofs in definition order | Compose proof bundles by branch |
| F4.D1 executable exhaustive audit | Root, frozen audit | Compare native traces with independent minimax enumeration | Enumerate reply cells and all finite plans independently |
| F4.D2 executable rendered holdout | Root, D1, frozen audit | Frozen encoder + recorded legal check adapter + strong controls | Reconstruct all per-episode traces with independent scorer |

The two executable audits use separate gates. The [original audit design](audits/full_f4/PROTOCOL_DRAFT.md), [exhaustive grid](audits/full_f4/d1/PROTOCOL.md), and [rendered holdout protocol](audits/full_f4/d2/PROTOCOL.md) preserve the pre-execution specifications.

### Build / falsifier gates

Default historical builds are preserved. **Use** `lake -f lakefile.f4.toml --wfail build`
for F4; add F4-only proof and executable roots to that config as they land. The
workspace's default `lake build` alone does not compile F4. For final verification
typecheck and print axioms of every named leaf and the root; reject unfinished
proofs and new proof-bypassing axioms. Verify old locks without changing them.

Minimum edge checks: 0 worlds in an out-of-contract packet, 0 legal checks,
E=0, all erased, exactly E erasures then success, cap=0, wrong legal IDs,
zero/tied prices, budget exactly reserve and just below it, multiple shared
failure groups, equal reply on conflicting actions, duplicated corroboration,
missing fields, co-consistent but false readings, and alias swaps across epochs.
Guard against assuming that every query separates, or that a map tuned with
target simulator labels was learned from allowable evidence.

### Verified public rehearsal (not D1 or D2)

Run `lake -f lakefile.f4.toml env lean -DwarningAsError=true audits/full_f4/PublicSmoke.lean`.
On the public eight-world fixture (three actions, three failure groups, two
available check types), Lean evaluated 46,080 packet/world/channel/budget
combinations with zero failures of the executable predicates checked. A paired
check selected the separating query, returned action 2, and charged 4 for two
attempts. This is a smoke check using the candidate implementation, not a proof,
independent scoreboard, frozen benchmark, or learned-perception result.

### Formal verification and exhaustive execution

Run `python3 -B audits/full_f4/verify_formal.py` from the project root. The script runs `lake -f lakefile.f4.toml --wfail build`, the placeholder scan, the independent Lean falsifier and an exact type and axiom check for each row. The compiler exited 0. The scan found zero matches. All 11 F2 and 22 F3 historical lock entries matched. The falsifier exercised 51 step/episode boundary checks and 2,160 three-round cases with zero failures. [Full compiler and axiom trace](audits/full_f4/formal/VERIFICATION.txt) · [Independent falsifier](audits/full_f4/formal/Falsifier.lean) · [Root proof](src/F4Proof.lean)

```text
'F4Grounding.f4FullModel' depends on axioms: [propext, Classical.choice, Quot.sound]
```

**F4.D1 execution PASS.** The native Lean policy and independent enumeration agreed on all 70,626 episodes and 72,126 decisions. They checked charged erasures, action legality, unconditional budget caps and the separate violation bound. A stale successful check changed the action incorrectly in a recorded witness. The ordinary certificate was exceeded on 13,237 flagged episodes. Each satisfied its separate bound. [Examples, counts and scope](audits/full_f4/d1/RESULTS.md) · [Source lock](audits/full_f4/d1/SOURCE_LOCK.json) · [Raw decisions](audits/full_f4/d1/official/raw.jsonl.gz) · [Independent replay](audits/full_f4/d1/official/replay.json)

```sh
lake -f lakefile.f4.toml --wfail build f4D1
python3 -B audits/full_f4/d1/run.py official
python3 -B audits/full_f4/d1/run.py replay
```

### F4.D2 held-out execution and performance

**AUDIT EXECUTION PASS.** Independent replay reproduced all 120,000 decisions, 3,748 distinct rendered frames, 27,555 check attempts and 4,754 charged erasures. All 300 layouts passed the split checks. The independent statistical verifier reproduced 45 simultaneous primary components, 5,832 cell-specific intervals and 648 pooled-mode intervals. The encoder, ten policies, budgets, effect thresholds, generator and released opening matched the pre-opening lock. [Commands, hashes, scope and results](audits/full_f4/d2/RESULTS.md) · [Decision replay](audits/full_f4/d2/official/replay.json) · [Statistical replay](audits/full_f4/d2/official/statistical_replay.json)

**SUPERIORITY UNMET.** Zero of 15 family/control comparisons met the loss, error and coverage criteria jointly. Against the dependence-aware planner, mean normalized benefit (planner minus native) was −0.111 [−0.128, −0.093] in compound rooms, −0.092 [−0.108, −0.075] in forks and −0.096 [−0.115, −0.077] in inspection rooms. Those are simultaneous 95% intervals. Native also incurred higher closed-loop cost in all three families. Against passive sensing it achieved positive mean improvements of 0.045, 0.019 and 0.020 respectively. All three lower limits fell below the required 0.05. Exact displayed-symbol substitution reproduced native actions on all 12,000 paired records. [All matched primary intervals](audits/full_f4/d2/official/ANALYSIS.md) · [Factorial and closed-loop results](audits/full_f4/d2/official/FINDINGS.md) · [Ablation comparisons](audits/full_f4/d2/official/paired_trace_differences.json)

### Dead-End Log

No F4 proof branch reached the retry or pruning threshold.

## F4 completion gate amendment · superiority required

This supersedes any earlier instruction to close the F4 Goal after formal
verification and audit execution alone. The historical results and frozen
specifications stand unchanged. Current project status:

| Gate | Status |
|---|---|
| Baseline Lean verification | PASS |
| Baseline D1 and D2 audit execution | PASS |
| Amended adaptive-tree Lean verification | PASS |
| Amended D1 and single fresh D2 execution with independent replay | PASS |
| D2 practical superiority | UNMET on original and amended evaluations |
| Overall F4 / unlock F5 | OPEN |

F4 passes only when the candidate that clears superiority is also covered by
verified safety/accounting and decision guarantees, and its required D1 and
D2 executions independently replay. Do not claim old proof coverage for a
changed policy. Preserve the originally verified policy and proofs. A new
method is authorized: designs may change how the system weighs evidence,
allocates inspection spend over an episode, switches among check types, or
uses a learned proposal with a verified gate and fallback. An unchanged
certificate can be reused only via a verified refinement for the new behavior;
otherwise add separate method-specific proofs and rerun D1 for that variant.
Require at least the existing safety/resource guarantees and explicitly state
any differences in the decision guarantee or its premises; no weaker
assumptions about fairness, extra private information, or oracle shortcuts.

Diagnose the old gaps through the released traces (check selection, budget
allocation, and decisions on identical replies). Treat those traces as
development data only. Compare new methods on public/development data; keep
the existing dependence-aware adaptive planner and all five original matched
controls, with the same legal evidence, budgets, accounting, protocol weighting
and all primary strata. Add stronger equally informed controls when the new
method warrants them. Freeze one contender, split, source, hypotheses, metrics,
thresholds, and analysis before opening a fresh independently generated holdout.
Keep the original D2 gate: simultaneous 95% lower bounds must exceed **+0.05**
on normalized cost benefit, **−0.01** on decision-quality benefit, and **−0.01**
on coverage benefit, for **each** matched control in **each** primary family.
Archive receipts for all attempts. Do not test variants repeatedly on a
confirmatory set or open replacement holdouts until one passes. A failed run
leaves F4 OPEN, with a documented miss; any future confirmatory sequence needs
a prospectively declared error-control plan. No F5 work before overall PASS.

### Amended method and verification DAG

The reopened goal uses one additional confirmatory evaluation. The [development diagnosis](audits/f4_amend/DIAGNOSIS.md) reconstructs decisions after identical purchased replies, swaps terminal rules on the recorded transcripts, and accounts for every tick's spending. The [frozen selection](audits/f4_amend/SELECTION.json) chooses posterior-weighted adaptive trees constrained by the original public offer. The learner receives a public hypothesis table, the original four observations and legal contacts. The realized world and future tapes reside with the channel and scorer.

| Obligation | Dependency | Primary proof or test | Alternative |
|---|---|---|---|
| Safe tree execution | Public syntax, prices, budget, attempt limit | Structural induction across every reply and erasure branch | Enumerate well-formed paths |
| Per-world regret plus cost | Original first-delivery and payload premises | Track each queried port’s remaining erasures and bound a realized path by maximum cost | Enumerate honest finite tapes |
| Accepted tree and fallback | Resource and loss bounds, original offer | Compare public worst-case price plus regret with the original certificate, prove retry-tree execution agrees with the original on arbitrary tapes | Prove each wire branch agrees separately |
| Whole episode and flagged rounds | Verified step, original pointwise caps | Induct on actual remaining budget and telescope prices | Separate spend and regret recurrences |
| Native D1 and fresh D2 | Formal verifier, development freeze | Compare the selected native program and independent execution on D1, then reproduce every D2 trace and both families of simultaneous intervals | Preserve a failed gate and its evidence |

The [single-opening protocol](audits/f4_amend/PROTOCOL.md) retains the original five matched controls, adds unrestricted episode-budget-aware search, and keeps the original policy as a separate comparison. It includes a separate preregistered statistical check across all six matched controls.


**Amended formal gate PASS.** The selected executable tree agrees with the protected Lean runner on arbitrary tapes. The proposed tree's worst-case risk is exact on safe trees: a finite admissible tape attains its worst-case value. Per-world regret plus charged price respects the original offer under the original contract. Budgets, attempt limits and legality apply unconditionally; mixed episodes use the separate per-round loss cap. The native adapter has a public decision mode and a separate instrumented D1 mode. In the formal finite-tape representation a supplied false flag is a charged erasure and an exhausted tape supplies no attempt. The D2 adapter supplies a flag for every offered attempt. Strict build exit 0, zero source placeholders, all 15 named declaration checks passed. [Lean source](src/F4Tree.lean) · [Full axiom trace](audits/f4_amend/FORMAL.txt)

```text
'F4Grounding.Adaptive.method_verified' depends on axioms: [propext, Classical.choice, Quot.sound]
```

The executable D1 gate reproduced 70,626 episodes and 72,126 decisions, of which 41,822 were flagged. The selected program differed from the legacy tree on 10,506 rounds. The native audit logged 32,457 paid requests, including 12,632 erasures and 5,534 stale payload deliveries. Independent execution found no mismatched action, illegal purchase, overspend or violation of an applicable step or mixed-episode bound. Separate hostile submissions exercised the fallback. [D1 raw and replay digests](audits/f4_amend/d1/replay.json) · [Adversarial gate tests](audits/f4_amend/adversarial.json)

The supplementary D1 replay verified that all 1,458 duplicated-observation pairs produced the same tree, charges and action. In a separating case, a paid check with cost 3 reduced worst-case loss from 12 to 3 and selected different actions for compatible worlds with the same initial observations. The contender attained the minimax value on the 144 small tree panels under the shared total-attempt limit. A stronger comparator allowed a fresh retry allowance per check type and improved on 26 panels. [D1 witnesses and enumeration](audits/f4_amend/d1/supplement.json)

The single fresh opening used the SHA-256 commitment `31d91dd7858e22486e4a52aa535fdcbdce42eca9cd26682eed5f621e8d3d9286`. Its 108-entry SHA-256 source and evidence lock is `f5b5edb86654ff441590a474ccc389c0e4774f37e2d66c5f2a9a02bb64abea0f`. Independent public replay covered all 7,776 rehearsal decisions, and the final native executable reproduced all 28,800 development policy records byte-for-byte. [Source and evidence lock](audits/f4_amend/LOCK.json) · [Public independent replay](audits/f4_amend/pilot/independent.json) · [Final-binary development replay](audits/f4_amend/development_final_replay/replay.json)


### Fresh confirmatory verdict · overall F4 OPEN

**Formal PASS · D1 PASS · D2 execution and independent replay PASS · practical superiority UNMET.** The one committed opening produced 144,000 decisions across 36,000 four-tick arm episodes on 300 fresh layouts. Independent replay regenerated 3,655 RGB frames, reoptimized 60,000 public tree proposals and reproduced all 34,600 paid attempts and 64,217 cost units. It verified the full roster, both bootstrap calculations and the individual component decisions. The selected program passed its native certificate on all 12,000 contender opportunities.

Zero of the 15 original family/control comparisons cleared all three lower limits. Including the additional budget-aware control, zero of 18 cleared. The cost lower limit missed +0.05 for every comparison. Against the dependence-aware planner, the contender’s normalized cost benefit and simultaneous 95% interval were −0.1013 [−0.1163, −0.0864] for compound, −0.0762 [−0.0930, −0.0594] for fork and −0.0917 [−0.1094, −0.0740] for inspection. The planner also had lower suboptimal-decision rates and higher coverage in every family. [All cost, quality and coverage intervals, commands and receipts](audits/f4_amend/RESULTS.md) · [Independent reconstruction](audits/f4_amend/official/independent.json)

The contender's normalized point cost improved on the original policy in all three families. Yet the joint planner's total cost was only 0.0374 in compound and 0.0412 in inspection. On these fixed opportunities even zero-priced perfect information could not deliver a +0.05 point benefit in those two families. This is a sample ceiling. The public development comparisons provide no support for another confirmatory opening. The frozen miss, original candidate and all original evidence are retained. Overall F4 stays **OPEN** and F5 stays gated.

### Development bound for the inherited decision certificate

An exhaustive calculation on the first released D2 traces measured the best possible performance of the entire class of two-attempt trees covered by the original step certificate. A retrospective selector could use the four future true worlds and contact outcomes to pick among legal, certified programs while carrying the actual remaining budget. Its normalized cost floors were 0.14964 (compound), 0.13417 (fork), and 0.13291 (inspection). The dependence-aware planner scored 0.04065, 0.04892 and 0.04173 respectively. Accordingly, even this privileged selector's best possible mean benefits were −0.10899, −0.08525 and −0.09119 on the released fixed routes. The selected contender came within 0.00221 of the floor in every family. Independent forward and backward enumerations agreed on every one of 1,200 episodes, and the frozen Lean executable accepted and executed all 4,800 attaining trees. This is a development bound for the inherited per-packet guarantee and these recorded contexts. The single confirmatory verdict and overall **OPEN** status still apply. [Definition, evidence and reproduction](audits/f4_amend/development_bound/RESULTS.md)


### F4 development continuation · persistent physical support (exploratory)

**Overall F4 remains OPEN; F5 remains gated.** New full-prefix support preserves station lock pairs, observed common physical-door bits and fixed dispenser constraints. The exploratory Python method and replay are in [persistent.py](audits/f4_history/method/persistent.py); the explicit AND/OR proof DAG, experimental scope and receipt hashes are in [PERSISTENT_RESULTS.md](audits/f4_history/method/PERSISTENT_RESULTS.md). Formal obligations P1–P6 and confirmatory obligation P7 are OPEN. The separate development replay verified 14,400 decisions, including 9,600 independently enumerated prefix supports and 4,800 constrained tree-risk checks, with zero constrained truth exclusions on the primary released sample. Against seven matched controls, only 2/21 constrained and 7/21 unrestricted family/control comparisons cleared all three development limits. No formal pass is asserted for this new behavior.

The original frozen +0.05 gate is blocked by nonnegative cost: the amended fixed-opportunity compound and inspection joint means (0.0373947730 and 0.0411581043) are already below the required margin. The archived public headroom and admission statistics were independently rechecked arithmetically against locked sources; the admission-adjusted 95% upper bound is 0.04459026239889649 under the original generator assumptions. No further holdout was opened, no thresholds or weights were changed, and the existing proof and audit locks remain intact. A different task distribution would require a prospectively justified new benchmark and error-control design rather than reinterpretation of the failed frozen gate.

### Prospective F4 continuation · persistent causal grounding

**F4 OPEN; F5 gated.** The [causal-grounding handoff](audits/f4_history/CAUSAL_GROUNDING_HANDOFF.md) is a separate proposed development lane, not a revision of the frozen case or a pass. It tests undisclosed action-relevant rules, costed probes, reuse across new contexts, and sensitivity to stale evidence against equally informed memory-aware planners.

| AND node | Depends on | Strategy A | Strategy B | Status |
|---|---|---|---|---|
| CG1: public decision reversal and admissible cost headroom | — | Exact small fixture | Runnable simulator with a scoped oracle floor | OPEN |
| CG2: actual public gain from one matched candidate | CG1 | Persistent causal hypotheses | Learned proposal with a verified gate | OPEN |
| CG3: method-specific Lean guarantee | CG2 | Inductive support and budget bounds | Verified refinement where applicable | OPEN |
| CG4: native D1 and independent replay | CG3 | Exhaustive small cases | Independent trace reconstruction | OPEN |
| CG5: prospectively frozen D2 and superiority | CG2–CG4 | Paired locked family comparisons | Public redesign if qualification fails | OPEN |

Start with **CG1 on public development data**. Run the contradiction/reset regression before trusting any recovered history certificate. Do not open a holdout before qualification and freeze. The historical miss and all three superiority thresholds are unchanged.


### CG1/CG2 public development execution · causal-grounding branch

**F4 OPEN; F5 gated.** See [execution status, protocols, exact sources and public receipts](audits/f4_history/causal_public/EXECUTION_STATUS.md). Five public pilots A–E produced 185,856 scored decision records, including identical matched sensor-control copies and excluding repeated reanalysis. They test binary and compositional mechanisms, delayed-feedback network calibration, adaptive scheduling, and open-class numeric mechanisms. The decision-reversal and 192-case contradiction/reset regressions were executed; no candidate clears matched public superiority.

| AND node | Status | Evidence |
|---|---|---|
| CG1 | PUBLIC WITNESSES / SCREENING; qualification OPEN | Small exact model reference; public C/D timing-aware bound; open-class E oracle floor. No new confirmatory design selected. |
| CG2 | UNMET | Strongest memory-aware control comparisons fail in every tested candidate family roster. |
| CG3 | GATED | Architecture-specific proof work awaits a qualifying candidate; native Lean/Lake runtime unavailable here. No historical proof altered or new placeholder introduced. |
| CG4 | GATED | Public accounting and separate numerical checks are not native D1. |
| CG5 | GATED | No candidate selection, new commitment or fresh D2 holdout opening. |

C/D are retired as proposed superiority designs: [timing-aware optimistic Bellman bound](audits/f4_history/causal_public/timing_bound_summary.json) gives descriptive simultaneous 95% **upper** expected headroom ceilings of 0.04569872, 0.04663440 and 0.04669795 against the matched schedule beam, below +0.05. This is model-scoped, not a universal impossibility theorem or a pointwise guarantee. E's [corrected original-metric summary](audits/f4_history/causal_public/open_class_corrected_summary.json) reproduces all 41,472 raw decisions exactly, restores binary suboptimal-action quality, and shows no practical gain against strongest matched controls (2/27 descriptive comparisons clear, both passive). Preserve the original and corrected E records.

No threshold, historical objective, frozen evidence lock or prior failure is changed. The next viable direction must qualify on public data under genuinely matched evidence and resources before Lean/D1 and before one prospectively locked D2. F5 is not started.

### CG1/CG2 native replication and source-trained causal composition

**F4 OPEN; F5 gated.** Independently executable C++17 network pilot C replication and source-trained F-native public screen add 101,376 decision records (46,080 + 55,296), with independent Python accounting and separate mathematical checks. These are distinct public data, not D1/D2 or holdout openings.

- [Network results](audits/f4_history/causal_public/NETWORK_RESULTS.md), [checkpoint](audits/f4_history/causal_public/NETWORK_CPP_CHECKPOINT.json): the native target-union contender loses to beam in all families. Exact stationary finite-horizon Bayesian planning and independently replayed beam erasure trees bound the **mean expected** maximum improvement on the 128 stationary public layouts to 0.03037898 (persistent) and 0.03649877 (transfer), below +0.05. This is scoped to the modeled stationary fixture and those layouts, not a universal F4 impossibility claim. No exact switch optimum claimed.
- [Shared source-training native protocol](audits/f4_history/causal_public/PUBLIC_PROTOCOL_F_NATIVE.md), [native checkpoint](audits/f4_history/causal_public/F_NATIVE_CHECKPOINT.md): common 5,760 noisy source measurements, 112 learned response hypotheses, undisclosed continuous target compositions. All 55,296 decisions independently replay. Best-control point benefits −0.00182292, 0, −0.01380208; corresponding simultaneous public cost lower bounds −0.04151326, 0, −0.04711814. Only 3/30 comparisons clear the three margins, none against the strongest control. Conventional deferred control receives at least candidate measured proposal/update/marginal counts. This rejects F-native as a candidate, not the entire model class.

CG1 qualification still OPEN; CG2 UNMET. CG3–CG5 remain gated. Preserve original failures, cost and quality/coverage definitions, resource accounting, proof obligations and all frozen locks. No new native Lean toolchain available in this environment, and no qualifying method to prove. Do not open a fresh D2 or start F5.


### CG1/CG2 continuous-mechanism completion and sparse calibration

**CG1 qualification OPEN; CG2 UNMET; CG3–CG5 gated; F4 OPEN; F5 gated.** [G/H/H2 checkpoint and reproducible sources](audits/f4_history/causal_public/GH_PUBLIC_CHECKPOINT.md). This continuation generated 49,152 additional scored public records (18,432 completing G; 30,720 new H/H2), not independent samples and not D1/D2.

- G now has all 36,864 decision records across 12 public cells, with replayed accounting. Candidate benefits against strongest tested controls are −.02604167, −.00651042 and +.00377604; simultaneous cost lower limits −.06715035, −.04640670 and −.03207570. Only 6/60 descriptive comparisons clear all three strict margins; none against strongest controls. No qualified gain.
- H/H2 tests hidden sparse signed actuator mechanisms and priced noisy interventions. All 30,720 decisions on 96 public layouts independently replayed for observations, trajectories, accounting and scoring. Stronger matched acquisition controls reach costs .040625 and .03828125 on persistent and transfer; even zero contender cost cannot achieve +.05 on these fixed opportunities. H/H2 retired as superiority designs. Small exact posterior reversal verified; no full-class optimality or fully matched compute claim.
- Original historical evidence, objectives, thresholds and locks unchanged. No new holdout, Lean root, or F5 work. Do not advance CG1 solely on decision reversal or loose oracle headroom.

### CG1/CG2 continuation · nonlinear rules and restored native verification

**CG1 qualification OPEN; CG2 UNMET; CG3–CG5 gated; F4 OPEN; F5 gated.**
The [I public screen](audits/f4_history/causal_public/pilot_i/RESULTS.md) tests a
uniform three-parent Boolean mechanism with the same full prior and immediate
acquisition for both incremental conflict search and exact memory-aware inference.
The corrected run generated 6,144 decisions in 384 arm episodes; the earlier
3,072-row execution and its interface/censoring corrections are preserved
separately. These are public records on shared seed clusters, not independent
samples or D1/D2.

| AND sub-obligation | Observation | Status |
|---|---|---|
| I.1 exact small posterior and decision reversal | All 5,120 complete models; 100 histories, 64 targets; both methods match | Public regression PASS |
| I.2 contradiction/reset and charging | Empty full-prefix support stays empty; spend and violation survive trusted reset | Public regression PASS |
| I.3 actual cost advantage | Benefits 0, 0 and +0.01171875 in persistent, transfer and switch | UNMET; design rejected |
| I.4 independent replay | All 6,144 rows; 3,052 complete posteriors; max discrepancy 1.11e-16 | Public replay PASS, not native D1 |

The small switch difference comes from 20 operation-cap waits in one seed
cluster, not a different complete posterior. A separate vectorized exact
reference is fast enough to be another strong counterstrategy. Full resource
matching, original control portability and physical probe dynamics are not
established. Do not scale I or promote these checks to CG1/CG2 qualification.

The pinned native Lean 4.34.0 runtime is now available and all three historical
F4 proof libraries pass strict builds, with 59 named declaration/type/axiom
checks and zero source placeholders. The [runtime receipt and complete
reproducer](audits/f4_history/causal_public/runtime_20261207/README.md) distinguish
these successful source checks from frozen executable identity: rebuilt Linux
binaries do not match old native hashes, so the unmodified complete historical
verifiers correctly reject those artifact identities. All available nonbinary
entries in the original/amended immutable locks match. No lock is weakened and
no historical proof is claimed for a new candidate.

The separately declared [J noisy-posterior necessary screen](audits/f4_history/causal_public/PUBLIC_PROTOCOL_J_POSTERIOR.md)
is the next public inference experiment. It cannot close CG1/CG2 without the
full grounding/control/resource requirements, and it authorizes no holdout.
