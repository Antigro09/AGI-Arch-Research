# HRG-1 · checkpoint 1 · exact Lean target, proof obligations, learner interface

**Written 2026-12-07. HRG-1 OPEN: no gate passed. Nothing in this file is a
result.** The original F4 evaluation is closed as a recorded failure (see
`ROADMAP.md`); the grounding objective stays OPEN; F5 is gated and not started.
No evaluation data has been generated or scored for HRG-1.

Branch `research/f4-cg-public-qualification`, base revision
`b442c41b97921e0f0475ff720de48136da35f8b7`, everything uncommitted.
Lean 4.34.0, core library only (no Mathlib), configuration
`lakefile.f4hidden.toml`, build directory `.lake/f4hidden`.

## 1. Exact target

File `src/F4HRStatements.lean` (SHA-256
`76326cc8a79f5e541dede99756cd08e133e529cbbe6bc7e147d441df06509975`; all frozen
files are listed in `audits/f4_history/hidden_rule/frozen.sha256`). Root
theorem, in `src/F4HiddenRule.lean`:

```lean
theorem hidden_rule_grounding : HiddenRuleTarget

def HiddenRuleTarget : Prop :=
  Limits ∧ ∃ (π : PolicyFamily) (led : LedgerFamily), Grounded π led

structure Limits : Prop where        -- binds EVERY policy, the witness included
  runner : RunnerTarget              -- L1
  indist : IndistTarget              -- L5
  pairLower : PairTarget             -- L6
  localLower : LocalTarget           -- L7
  forcedWaits : ForcedWaitsTarget    -- L11a
  charge : ChargeTarget              -- L11c
  dedup : DedupTarget                -- L9
  onInstance : InstanceLimits

structure Grounded (π : PolicyFamily) (led : LedgerFamily) : Prop where
  sound : SoundOf π                  -- L2
  checks : ChecksOf π                -- L3
  waits : WaitsOf π                  -- L4
  costBound : CostBoundOf π
  classMember : ClassMemberOf π      -- L11b
  regret : RegretOf π
  openRegret : OpenRegretOf π
  twoRule : TwoRuleOf π              -- L6b
  reuse : ReuseOf π                  -- L7b
  revise : ReviseOf π led            -- L8
  onInstance : InstanceOf π          -- L10
```

The statement has no hypothesis. The witness is `groundFam` (the policy
`ground` of `src/F4HRPolicy.lean`) with ledger `groundLedger`.

The loss bound and its comparator, verbatim:

```lean
def cost (m w c : Nat) (T : Tally) : Nat := m * T.mistakes + w * T.waits + c * T.checks

def CostBoundAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → Covered fam W.rounds →
    fam.rules.length - 1 ≤ B → fam.rules.length - 1 ≤ k →
    ∀ (m w c : Nat),
      cost m w c (tally fam B k (π fam f B k) W) ≤
        c * (fam.rules.length - 1) + w * ambCount fam f W.rounds r

def RegretAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → Covered fam W.rounds →
    fam.rules.length - 1 ≤ B → fam.rules.length - 1 ≤ k →
    ∀ (π' : Policy X A P O) (B' k' : Nat), ClassSound fam f B' k' π' W.rounds →
    ∀ (m w c : Nat),
      cost m w c (tally fam B k (π fam f B k) W) ≤
        cost m w c (tally fam B' k' π' W) + c * (fam.rules.length - 1)
```

The lower bound for opposite rules with indistinguishable legal histories,
verbatim (for every policy `π`, every caps):

```lean
-- IndistFacts.rules
∀ (fam) (B k : Nat) (π : Policy X A P O) (rounds) (r₁ r₂ : R) (t : Nat) (rd),
  rounds[t]? = some rd →
  (∀ p ∈ legalUpTo rounds t, fam.resp r₁ p = fam.resp r₂ p) →
  fam.act r₁ rd.ctx ≠ fam.act r₂ rd.ctx →
  Forced fam B k π rounds (fun _ => r₁) (fun _ => r₂) t
-- PairFacts.lower
∀ (fam) (B k : Nat) (π : Policy X A P O) (rounds) (ρ₁ ρ₂ : Nat → R) (m w c : Nat),
  agreeFrom fam ρ₁ ρ₂ 0 rounds = true →
  disagreeCount fam ρ₁ ρ₂ rounds * min (2 * w) m ≤
    cost m w c (tally fam B k π ⟨rounds, ρ₁⟩) + cost m w c (tally fam B k π ⟨rounds, ρ₂⟩)
```

`Forced` says the policy's public record at round `t` is identical under the
two rules and it waits under both or errs under one.

### How each required clause is delivered

| Clause of the directive | Statement | Sense in which it is delivered |
|---|---|---|
| Executable policy, exhibited, not assumed | Root `∃ π led`, witness `groundFam` | `ground` is a structurally recursive Lean function; its type has no argument for a world or a rule |
| Infers a hidden rule from legal observations and interventions only (nothing is trained; see `LEARNER_AND_PRIOR_ART.md`) | L1 `RunnerFacts` (every policy), L2 `SoundOf`, L3 `ChecksOf` | The runner answers only menu probes within budget `B` and round cap `k`, truthfully, and gives no correctness feedback. **The rule class and its two tables are disclosed; only which rule is active is hidden** |
| Within-episode reuse across a defined change of setting | L7b `ReuseOf`, against L7 `LocalAt` | A setting is a layout (its own probe menu). One check bought in the first layout serves every later layout; any policy whose memory is wiped at layout boundaries pays `min (2c) (min (2w) m)` per segment with a differing round, summed over two worlds |
| Revises or expresses uncertainty when evidence no longer supports the rule | L8 `ReviseFacts` (`abstain`, `fresh`, `recover`, `blame`, `provenance`, `stale`) | With no supported rule it waits, drops the retained evidence at the next round and relearns; no mistake from a fresh round on if the contract holds from there. **It revises only on evidence it receives; see section 4** |
| Explicit bound on episode loss: wrong actions, waits, paid checks | `CostBoundAt`, `RegretAt`, `OpenRegretAt` | Within contract: zero mistakes, at most `rules.length − 1` checks, waits at most the number of ambiguous rounds |
| Stated noise, dependence and resource assumptions | `Contract`, `DedupFacts` (L9), caps `B k` | Noise: at most `f` distinct sources ever contradict the active rule. Dependence: reports sharing a source id count once. Resources: hard episode budget `B`, per-round cap `k`; L3 and L4 need both at least `rules.length − 1` |
| Lower bound for opposite rules with indistinguishable legal histories | L5 `IndistFacts`, L6 `PairFacts`, L6b `TwoRuleFacts` | For every policy and every caps |
| No strict dominance over an optimal planner that can emulate the learner | — | No statement claims it. `TwoRuleFacts.optimal` is a `≤` on the worst case and needs `2w ≤ m` |
| Nontrivial instance | L10 `InstanceOf`, `InstanceLimits` | Six rules `a = F/m − b`, two layouts with different menus, a duplicated bad source; tallies fixed by kernel evaluation |

## 2. Proof obligations

One module per leaf; the statement of each is frozen. Dependency order: H1,
H2, L1, L5, L7, L10; then L9, L6, L11a, L11c; then H4; then L2, L3, L4, L6b,
L7b, L8; then L11b; then the root. Assumptions and refutation conditions per
leaf are in `ROADMAP.md`, section "F4 hidden-rule grounding · blueprint".

| Node | Theorem : statement | Module | Proposer | Falsifier | Verifier |
|---|---|---|---|---|---|
| H1 | `distinct_spec : DistinctTarget` | F4HRDistinct | proof written | running | — |
| H2 | `select_spec : SelectTarget` | F4HRSelect | proof written | running | — |
| L1 | `runner_legal : RunnerTarget` | F4HRRunner | proof written | running | — |
| L5 | `indistinguishable : IndistTarget` | F4HRIndist | proof written | running | — |
| L7 | `local_lower_bound : LocalTarget` | F4HRLocal | proof written | running | — |
| L10 | `instance_facts : InstanceOf groundFam` | F4HRInstanceProof | proof written | running | — |
| L9 | `dedup : DedupTarget` | F4HRDedup | — | — | — |
| L6 | `pair_lower_bound : PairTarget` | F4HRPair | — | — | — |
| L11a | `forced_waits : ForcedWaitsTarget` | F4HRForced | — | — | — |
| L11c | `ambiguity_charge : ChargeTarget` | F4HRCharge | — | — | — |
| H4 | `epoch_invariant : EpochTarget` | F4HREpoch | — | — | — |
| L2 | `ground_sound : SoundOf groundFam` | F4HRSound | — | — | — |
| L3 | `ground_checks : ChecksOf groundFam` | F4HRChecks | — | — | — |
| L4 | `ground_waits : WaitsOf groundFam` | F4HRWaits | — | — | — |
| L6b | `two_rule_optimal : TwoRuleOf groundFam` | F4HRTwoRule | — | — | — |
| L7b | `ground_reuse : ReuseOf groundFam` | F4HRReuse | — | — | — |
| L8 | `revise : ReviseOf groundFam groundLedger` | F4HRRevise | — | — | — |
| L11b | `class_member : ClassMemberOf groundFam` | F4HRClass | — | — | — |
| Root | `hidden_rule_grounding : HiddenRuleTarget` | F4HiddenRule | assembly written | — | — |

"Proof written" means the proposer's file compiles from source with warnings as
errors and its own axiom trace is within `propext`, `Classical.choice`,
`Quot.sound`. It is not a verifier receipt. An adversarial review of the
frozen statements themselves is also running; no dependent leaf is started
before it returns. Receipts: `audits/f4_history/hidden_rule/`.

Root gate (not yet met):

```sh
shasum -a 256 -c audits/f4_history/hidden_rule/frozen.sha256
lake -f lakefile.f4hidden.toml --wfail build
grep -rnE '\b(sorry|admit)\b' src/F4HR*.lean src/F4HiddenRule.lean
printf 'import F4HiddenRule\n#print axioms F4HiddenRule.hidden_rule_grounding\n' \
  | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

## 3. Learner interface

Verbatim from `src/F4HRModel.lean` and `src/F4HRPolicy.lean`:

```lean
structure Fam (R X A P O : Type) where   -- disclosed to every policy
  rules : List R          -- the rule class
  act : R → X → A         -- required action of rule r in context x
  resp : R → P → O        -- truthful reply of rule r to paid probe p
  ctxs : List X           -- public universe of contexts

structure Report (P O : Type) where  src : Nat; probe : P; val : O   -- free; same src = one reading
structure Round (X P O : Type) where layout : Nat; ctx : X; legal : List P; reports : List (Report P O)
structure World (R X P O : Type) where rounds : List (Round X P O); rule : Nat → R   -- rule is hidden

inductive Move (A P : Type) | probe (p : P) | act (a : A) | wait
inductive Event (X P O : Type)
  | start (layout : Nat) (ctx : X) (legal : List P) (reports : List (Report P O))
  | reply (p : P) (o : O)
abbrev History (X P O : Type) := List (Event X P O)          -- newest event first
abbrev Policy (X A P O : Type) := History X P O → Move A P

abbrev PolicyFamily : Type 1 :=
  ∀ {R X A P O : Type} [DecidableEq A] [DecidableEq P] [DecidableEq O],
    Fam R X A P O → Nat → Nat → Nat → Policy X A P O       -- family, fault cap f, budget B, round cap k
abbrev LedgerFamily : Type 1 :=
  ∀ {R X A P O : Type} [DecidableEq A] [DecidableEq P] [DecidableEq O],
    Fam R X A P O → Nat → History X P O → Ev P O

def run (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O) (W : World R X P O) : List (RoundLog X A P O)
```

- **Inputs a learner may read:** the disclosed family, the public caps
  `f B k`, and the public history (round starts with layout, context, menu and
  free reports; replies to its own paid probes).
- **Never available:** the world, the active rule, whether an action was
  right, the remaining rounds.
- **Outputs:** one move per call. The runner charges one check for a menu
  probe while both counters are positive and answers it truthfully; any other
  probe request closes the round as a wait; one decision closes each round.
- **Same harness for every scored policy.** A baseline is another value of
  type `Policy X A P O` run by the same `run`; L1 holds for all of them.
- **Executable.** The scored learner is to be the Lean definition `ground`
  itself, compiled, so no hand translation sits between the proof and the
  program. Compute and memory metering are not defined yet; they belong to the
  preregistration (gate HRG-P).

## 4. What the target does not yet say (known before proving)

1. **Disclosed class.** "Discovers an undisclosed rule" is formalised as
   identifying the active member of a disclosed finite class from legal
   evidence. Nothing is claimed about inventing a rule outside the class.
2. **Detection of a changed rule.** `ground` never buys a probe once one
   candidate is left. A rule change that only a paid probe would reveal is not
   noticed, and no statement bounds the mistakes after it. The goal asks for
   a learner that detects when the rule no longer holds, so the construction
   needs a budgeted re-check and a bound for it. That amendment will be
   declared in `ROADMAP.md` before its proof work, after the statement review
   returns its fixture.
3. **Comparators.** The regret statement compares with policies that never
   err on a rule the public record has not excluded (`ClassSound`), not with
   risk-taking planners. `OpenRegretAt` charges an arbitrary policy for its
   waits here and for its unexcused mistakes over the whole class.
4. **Size of the bound.** The check bound is `rules.length − 1`, linear in the
   class. Binding caps (`B` or `k` below it) leave only L1 and L2.
5. **No superiority claim.** A proved root is a statement about this model.
   It is not evidence for any HRG-1 evaluation gate.
