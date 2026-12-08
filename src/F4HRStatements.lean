import F4HRSpec
import F4HRInstance

/-!
# F4 hidden-rule grounding · frozen statements

Every proposition that a proof module may claim is named here and nowhere else.
This module contains no proof and no placeholder. Proof modules import it and
may not restate, weaken or re-parameterise anything in it.

Naming. `…Facts` / `…At` is a statement for one tuple of types; `…Target` /
`…Of` is its closure over all types. Statements that are about the policy take
it as a parameter `π : PolicyFamily`, so the root can be an existence statement
and no statement can assume the policy it is about. Statements for EVERY policy
quantify over an arbitrary `π : Policy X A P O`, that is, over an arbitrary
function of the public history.

Node ids (ROADMAP.md, section "F4 hidden-rule grounding"):
H1 distinct · H2 select · H4 epoch · L1 runner · L2 sound · L3 checks ·
L4 waits · L5 indistinguishable · L6 pair lower bound · L6b two-rule ·
L7 local lower bound · L7b reuse · L8 revise · L9 dedup · L10 instance ·
L11a forced waits · L11b class member · L11c ambiguity charge · Root.
-/

namespace F4HiddenRule

/-! ## H1 · distinct values -/

structure DistinctFacts (α : Type) [DecidableEq α] : Prop where
  mem : ∀ (l : List α) (a : α), a ∈ distinct l ↔ a ∈ l
  nodup : ∀ (l : List α), (distinct l).Nodup
  /-- The count depends on the set of values only, and is monotone in it. -/
  mono : ∀ (l₁ l₂ : List α), (∀ a ∈ l₁, a ∈ l₂) →
    (distinct l₁).length ≤ (distinct l₂).length

def DistinctTarget : Prop :=
  ∀ (α : Type) [DecidableEq α], DistinctFacts α

section General

variable (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O]

/-! ## L1 · the runner enforces legality for every policy -/

/-- Unconditional: no premise on the policy, the family or the world. -/
structure RunnerFacts : Prop where
  /-- Every round is closed by exactly one decision. -/
  length : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O), (run fam B k π W).length = W.rounds.length
  /-- The episode budget is never exceeded. -/
  budget : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O), (tally fam B k π W).checks ≤ B
  /-- The round cap is never exceeded. -/
  perRound : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O), ∀ lg ∈ run fam B k π W, lg.asked.length ≤ k
  /-- Only probes on the current menu are answered, and truthfully. -/
  legal : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O) (t : Nat) (rd : Round X P O) (lg : RoundLog X A P O),
    W.rounds[t]? = some rd → (run fam B k π W)[t]? = some lg →
    ∀ po ∈ lg.asked, po.1 ∈ rd.legal ∧ po.2 = fam.resp (W.rule t) po.1
  /-- The closing decision is the policy's move at the recorded history; an
  unanswered probe request is a wait. -/
  decision : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O), ∀ lg ∈ run fam B k π W,
    lg.decision = (π lg.hist).toDecision
  /-- A round is at most one mistake or one wait. -/
  oneVerdict : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O),
    (tally fam B k π W).mistakes + (tally fam B k π W).waits ≤ W.rounds.length
  /-- Every reply in a recorded history answers a probe the policy asked for
  at exactly that point. -/
  replay : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O), ∀ lg ∈ run fam B k π W, ∀ (p : P) (o : O)
    (h' : History X P O), (Event.reply p o :: h') <:+ lg.hist → π h' = .probe p
  /-- The record of the first `n` rounds does not depend on later rounds. -/
  prefixRun : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ : Nat → R) (n : Nat),
    run fam B k π ⟨rounds.take n, ρ⟩ = (run fam B k π ⟨rounds, ρ⟩).take n

/-! ## H2 · candidate set and selection rules -/

structure SelectFacts : Prop where
  mem_cands : ∀ (fam : Fam R X A P O) (f : Nat) (ev : Ev P O) (r : R),
    r ∈ cands fam f ev ↔ Supported fam f ev r
  cands_reply : ∀ (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (reports : List (Report P O)) (p : P) (o : O),
    cands fam f ⟨(p, o) :: replies, reports⟩ =
      (cands fam f ⟨replies, reports⟩).filter fun r => decide (fam.resp r p = o)
  /-- Any reply to a useful probe removes at least one candidate. -/
  shrink : ∀ (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (reports : List (Report P O)) (p : P) (o : O),
    useful fam (cands fam f ⟨replies, reports⟩) p = true →
    (cands fam f ⟨(p, o) :: replies, reports⟩).length <
      (cands fam f ⟨replies, reports⟩).length
  useful_spec : ∀ (fam : Fam R X A P O) (cs : List R) (p : P),
    useful fam cs p = true ↔
      ∃ r₁ ∈ cs, ∃ r₂ ∈ cs, fam.resp r₁ p ≠ fam.resp r₂ p ∧
        ∃ x ∈ fam.ctxs, fam.act r₁ x ≠ fam.act r₂ x
  pick_some : ∀ (fam : Fam R X A P O) (cs : List R) (legal : List P) (p : P),
    pickProbe fam cs legal = some p → p ∈ legal ∧ useful fam cs p = true
  pick_none : ∀ (fam : Fam R X A P O) (cs : List R) (legal : List P),
    pickProbe fam cs legal = none → ∀ p ∈ legal, useful fam cs p = false
  consensus_some : ∀ (fam : Fam R X A P O) (cs : List R) (x : X) (a : A),
    consensus fam cs x = some a → ∀ r ∈ cs, fam.act r x = a
  consensus_none : ∀ (fam : Fam R X A P O) (cs : List R) (x : X),
    consensus fam cs x = none →
      cs = [] ∨ ∃ r₁ ∈ cs, ∃ r₂ ∈ cs, fam.act r₁ x ≠ fam.act r₂ x

/-! ## L9 · correlated reports count once -/

structure DedupFacts : Prop where
  /-- The candidates depend on the SET of retained reports only. -/
  ext : ∀ (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (reps₁ reps₂ : List (Report P O)), (∀ x, x ∈ reps₁ ↔ x ∈ reps₂) →
    cands fam f ⟨replies, reps₁⟩ = cands fam f ⟨replies, reps₂⟩
  /-- Duplicating a report changes nothing. -/
  duplicate : ∀ (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (rep : Report P O) (reps : List (Report P O)), rep ∈ reps →
    cands fam f ⟨replies, rep :: reps⟩ = cands fam f ⟨replies, reps⟩
  /-- Reordering reports changes nothing. -/
  perm : ∀ (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (reps₁ reps₂ : List (Report P O)), reps₁.Perm reps₂ →
    cands fam f ⟨replies, reps₁⟩ = cands fam f ⟨replies, reps₂⟩
  /-- A further report from a source that already contradicts every rule the
  new report contradicts changes nothing, even if its content is new. -/
  absorb : ∀ (fam : Fam R X A P O) (f : Nat) (replies : List (P × O))
    (rep : Report P O) (reps : List (Report P O)),
    (∀ r ∈ fam.rules, contradicts fam r rep = true →
      ∃ rep' ∈ reps, rep'.src = rep.src ∧ contradicts fam r rep' = true) →
    cands fam f ⟨replies, rep :: reps⟩ = cands fam f ⟨replies, reps⟩
  /-- No rule has more bad sources than there are sources. -/
  capped : ∀ (fam : Fam R X A P O) (r : R) (reps : List (Report P O)),
    bad fam r reps ≤ (distinct (reps.map (·.src))).length
  /-- More reports never reduce the fault count. -/
  mono : ∀ (fam : Fam R X A P O) (r : R) (reps₁ reps₂ : List (Report P O)),
    (∀ x ∈ reps₁, x ∈ reps₂) → bad fam r reps₁ ≤ bad fam r reps₂
  /-- The duplicate-blind count is never smaller, so `naive` keeps a subset
  of the candidates `ground` keeps. -/
  raw_ge : ∀ (fam : Fam R X A P O) (r : R) (reps : List (Report P O)),
    bad fam r reps ≤ rawBad fam r reps

/-! ## H4 · what `ground` holds when a round closes

A helper about the witness itself, used by L2, L3, L4, L6b, L7b, L8. It is not
part of the root statement. -/

structure EpochFacts : Prop where
  /-- The policy's counters are the runner's, in every world. -/
  sync : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (t : Nat)
    (rd : Round X P O) (lg : RoundLog X A P O),
    W.rounds[t]? = some rd → (run fam B k (ground fam f B k) W)[t]? = some lg →
    (gstate (bad fam) fam f lg.hist).cur = some (rd.ctx, rd.legal) ∧
    (gstate (bad fam) fam f lg.hist).roundChecks = lg.asked.length ∧
    (gstate (bad fam) fam f lg.hist).spend =
      (askedBetween (run fam B k (ground fam f B k) W) 0 t).length
  /-- If a round closes with budget and round cap to spare, no legal probe was
  useful any more. In particular no request of `ground` is ever refused. -/
  quiet : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (t : Nat)
    (rd : Round X P O) (lg : RoundLog X A P O),
    W.rounds[t]? = some rd → (run fam B k (ground fam f B k) W)[t]? = some lg →
    (gstate (bad fam) fam f lg.hist).spend < B →
    (gstate (bad fam) fam f lg.hist).roundChecks < k →
    ∀ p ∈ rd.legal, useful fam (cands fam f (ledger fam f lg.hist)) p = false
  /-- From a fresh round on, under the suffix contract: the true rule stays a
  candidate, the ledger is exactly the evidence since the fresh round, and
  every check paid since then has removed a candidate. -/
  keeps : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R)
    (t₀ : Nat),
    FreshAt fam f B k (ground fam f B k) (ledger fam f) W t₀ →
    SuffixContract fam f W r t₀ →
    ∀ (t : Nat) (lg : RoundLog X A P O), t₀ ≤ t →
    (run fam B k (ground fam f B k) W)[t]? = some lg →
    r ∈ cands fam f (ledger fam f lg.hist) ∧
    (∀ x, x ∈ (ledger fam f lg.hist).reports ↔ x ∈ reportsBetween W.rounds t₀ t) ∧
    (∀ po, po ∈ (ledger fam f lg.hist).replies ↔
      po ∈ askedBetween (run fam B k (ground fam f B k) W) t₀ t) ∧
    (askedBetween (run fam B k (ground fam f B k) W) t₀ t).length +
      (cands fam f (ledger fam f lg.hist)).length ≤ fam.rules.length

/-! ## L5 · the limitation: what no legal probe separates, no policy separates -/

/-- For EVERY policy and every pair of caps. -/
structure IndistFacts : Prop where
  /-- Same public rounds, same truthful replies to every legal probe through
  round `t`: the whole public record through round `t` is the same. -/
  same : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (t : Nat),
    agreeFrom fam ρ₁ ρ₂ 0 (rounds.take (t + 1)) = true →
    (run fam B k π ⟨rounds, ρ₁⟩).take (t + 1) =
      (run fam B k π ⟨rounds, ρ₂⟩).take (t + 1)
  /-- If moreover the required actions differ at `t`, the policy waits in both
  worlds or errs in one. -/
  forced : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (t : Nat) (rd : Round X P O),
    agreeFrom fam ρ₁ ρ₂ 0 (rounds.take (t + 1)) = true → rounds[t]? = some rd →
    fam.act (ρ₁ t) rd.ctx ≠ fam.act (ρ₂ t) rd.ctx →
    Forced fam B k π rounds ρ₁ ρ₂ t
  /-- (a) Two persistent rules that no probe legal so far separates. -/
  rules : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (r₁ r₂ : R) (t : Nat) (rd : Round X P O),
    rounds[t]? = some rd →
    (∀ p ∈ legalUpTo rounds t, fam.resp r₁ p = fam.resp r₂ p) →
    fam.act r₁ rd.ctx ≠ fam.act r₂ rd.ctx →
    Forced fam B k π rounds (fun _ => r₁) (fun _ => r₂) t
  /-- (b) A switch at round `t` that no probe legal at `t` reveals. -/
  switch : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (r r' : R) (t : Nat) (rd : Round X P O),
    rounds[t]? = some rd →
    (∀ p ∈ rd.legal, fam.resp r p = fam.resp r' p) →
    fam.act r rd.ctx ≠ fam.act r' rd.ctx →
    Forced fam B k π rounds (fun _ => r) (fun s => if s < t then r else r') t

/-! ## L6 · lower bound against any legal policy -/

structure PairFacts : Prop where
  /-- Two worlds with the same public rounds whose truthful replies agree on
  every legal probe. Every policy, under any caps, pays at least
  `min (2w) m` per round in which the required actions differ, summed over
  the two worlds. -/
  lower : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (m w c : Nat),
    agreeFrom fam ρ₁ ρ₂ 0 rounds = true →
    disagreeCount fam ρ₁ ρ₂ rounds * min (2 * w) m ≤
      cost m w c (tally fam B k π ⟨rounds, ρ₁⟩) +
        cost m w c (tally fam B k π ⟨rounds, ρ₂⟩)
  /-- Hence, when a wait costs at most half a mistake, the worse of the two
  worlds costs at least `w` per such round. -/
  worst : ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (m w c : Nat),
    agreeFrom fam ρ₁ ρ₂ 0 rounds = true → 2 * w ≤ m →
    disagreeCount fam ρ₁ ρ₂ rounds * w ≤
      max (cost m w c (tally fam B k π ⟨rounds, ρ₁⟩))
        (cost m w c (tally fam B k π ⟨rounds, ρ₂⟩))

/-! ## L7 · lower bound against policies that forget at layout boundaries -/

/-- Any policy run with its history wiped at every layout boundary pays, over
two worlds with the same public rounds, at least `min (2c) (min (2w) m)` per
layout segment that contains a round in which the required actions differ.
No agreement premise: the two rule sequences are arbitrary. -/
def LocalAt : Prop :=
  ∀ (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (m w c : Nat),
    segDisagree (disagreeAt fam ρ₁ ρ₂) 0 none false rounds *
        min (2 * c) (min (2 * w) m) ≤
      cost m w c (tallyReset fam B k π ⟨rounds, ρ₁⟩) +
        cost m w c (tallyReset fam B k π ⟨rounds, ρ₂⟩)

/-! ## L11a · every policy that is sound on the class waits when it is ambiguous -/

/-- For every policy `π'` under any caps: if it never errs on a rule that is
within the fault cap so far, it waits in every ambiguous round. -/
def ForcedWaitsAt : Prop :=
  ∀ (fam : Fam R X A P O) (f B' k' : Nat) (π' : Policy X A P O)
    (W : World R X P O) (r : R),
    Contract fam f W r → ClassSound fam f B' k' π' W.rounds →
    ambCount fam f W.rounds r ≤ (tally fam B' k' π' W).waits

/-! ## L11c · every ambiguous round is paid for by every policy -/

/-- For EVERY policy `π'` under any caps, within contract: each ambiguous round
is a wait of `π'` in this world, or a mistake of `π'` under some in-class rule
that the public record had not excluded when it was made. No premise on `π'`. -/
def ChargeAt : Prop :=
  ∀ (fam : Fam R X A P O) (f B' k' : Nat) (π' : Policy X A P O)
    (W : World R X P O) (r : R),
    Contract fam f W r →
    ambCount fam f W.rounds r ≤
      (tally fam B' k' π' W).waits +
        (fam.rules.map fun r' => validMistakes fam f B' k' π' W.rounds r').sum

/-! ## Statements about the policy `π` -/

/-- L2. Within contract, under any caps: no mistake. -/
def SoundAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → (tally fam B k (π fam f B k) W).mistakes = 0

/-- L3. Within contract, under any caps and for any number of rounds and
layouts: at most `rules.length − 1` paid checks in the whole episode. -/
def ChecksAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r →
    (tally fam B k (π fam f B k) W).checks ≤ fam.rules.length - 1

/-- L4. Within contract, with covered contexts and caps that do not bind: it
waits only in ambiguous rounds. -/
def WaitsAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → Covered fam W.rounds →
    fam.rules.length - 1 ≤ B → fam.rules.length - 1 ≤ k →
    (tally fam B k (π fam f B k) W).waits ≤ ambCount fam f W.rounds r

/-- The cost bound. Derived at the root from L2, L3 and L4. -/
def CostBoundAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → Covered fam W.rounds →
    fam.rules.length - 1 ≤ B → fam.rules.length - 1 ≤ k →
    ∀ (m w c : Nat),
      cost m w c (tally fam B k (π fam f B k) W) ≤
        c * (fam.rules.length - 1) + w * ambCount fam f W.rounds r

/-- L11b. The comparator class is not empty: `π` belongs to it for every
public record and every caps. -/
def ClassMemberAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (rounds : List (Round X P O)),
    ClassSound fam f B k (π fam f B k) rounds

/-- Regret against the comparator class. Derived at the root from L2, L3, L4
and L11a. The comparator runs under its own caps `B' k'`, however large. -/
def RegretAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → Covered fam W.rounds →
    fam.rules.length - 1 ≤ B → fam.rules.length - 1 ≤ k →
    ∀ (π' : Policy X A P O) (B' k' : Nat), ClassSound fam f B' k' π' W.rounds →
    ∀ (m w c : Nat),
      cost m w c (tally fam B k (π fam f B k) W) ≤
        cost m w c (tally fam B' k' π' W) + c * (fam.rules.length - 1)

/-- Regret against ANY policy. Derived at the root from L2, L3, L4 and L11c.
The cost of `π` is at most `c * (rules.length − 1)` plus `w` times the
comparator's waits in this world and its unexcused mistakes over the class. -/
def OpenRegretAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R),
    Contract fam f W r → Covered fam W.rounds →
    fam.rules.length - 1 ≤ B → fam.rules.length - 1 ≤ k →
    ∀ (π' : Policy X A P O) (B' k' m w c : Nat),
      cost m w c (tally fam B k (π fam f B k) W) ≤
        c * (fam.rules.length - 1) +
          w * ((tally fam B' k' π' W).waits +
            (fam.rules.map fun r' => validMistakes fam f B' k' π' W.rounds r').sum)

/-- L6b. The two-rule family whose rules no legal probe separates. -/
structure TwoRuleFacts (π : PolicyFamily) : Prop where
  /-- `π` pays nothing but one wait per round in which the actions differ,
  in both worlds and under any caps. -/
  exact : ∀ (fam : Fam R X A P O) (f B k : Nat) (rounds : List (Round X P O))
    (r₁ r₂ : R), fam.rules = [r₁, r₂] →
    bad fam r₁ (allReports rounds) ≤ f → bad fam r₂ (allReports rounds) ≤ f →
    agreeFrom fam (fun _ => r₁) (fun _ => r₂) 0 rounds = true →
    tally fam B k (π fam f B k) ⟨rounds, fun _ => r₁⟩ =
        ⟨0, disagreeCount fam (fun _ => r₁) (fun _ => r₂) rounds, 0⟩ ∧
      tally fam B k (π fam f B k) ⟨rounds, fun _ => r₂⟩ =
        ⟨0, disagreeCount fam (fun _ => r₁) (fun _ => r₂) rounds, 0⟩
  /-- When a wait costs at most half a mistake, no policy under any caps has a
  smaller worst case over the two worlds. -/
  optimal : ∀ (fam : Fam R X A P O) (f B k : Nat) (rounds : List (Round X P O))
    (r₁ r₂ : R) (m w c : Nat), fam.rules = [r₁, r₂] →
    bad fam r₁ (allReports rounds) ≤ f → bad fam r₂ (allReports rounds) ≤ f →
    agreeFrom fam (fun _ => r₁) (fun _ => r₂) 0 rounds = true → 2 * w ≤ m →
    ∀ (π' : Policy X A P O) (B' k' : Nat),
      max (cost m w c (tally fam B k (π fam f B k) ⟨rounds, fun _ => r₁⟩))
          (cost m w c (tally fam B k (π fam f B k) ⟨rounds, fun _ => r₂⟩)) ≤
        max (cost m w c (tally fam B' k' π' ⟨rounds, fun _ => r₁⟩))
          (cost m w c (tally fam B' k' π' ⟨rounds, fun _ => r₂⟩))

/-- L7b. Reuse, stated next to L7: on a two-rule family whose rules a probe
legal in the FIRST round separates, `π` pays exactly one check in each world,
whatever the number of rounds and layouts that follow. -/
def ReuseAt (π : PolicyFamily) : Prop :=
  ∀ (fam : Fam R X A P O) (f B k : Nat) (rd : Round X P O)
    (rest : List (Round X P O)) (r₁ r₂ : R), fam.rules = [r₁, r₂] →
    bad fam r₁ (allReports (rd :: rest)) ≤ f →
    bad fam r₂ (allReports (rd :: rest)) ≤ f →
    1 ≤ B → 1 ≤ k →
    (∃ p ∈ rd.legal, fam.resp r₁ p ≠ fam.resp r₂ p) → actSplit fam r₁ r₂ = true →
    tally fam B k (π fam f B k) ⟨rd :: rest, fun _ => r₁⟩ = ⟨0, 0, 1⟩ ∧
      tally fam B k (π fam f B k) ⟨rd :: rest, fun _ => r₂⟩ = ⟨0, 0, 1⟩

/-- L8. Revision and abstention, in terms of the public ledger `led`. No
premise restricts the world except where one is written. -/
structure ReviseFacts (π : PolicyFamily) (led : LedgerFamily) : Prop where
  /-- (a) When the ledger supports no rule, the policy does not act. -/
  abstain : ∀ (fam : Fam R X A P O) (f B k : Nat) (h : History X P O),
    cands fam f (led fam f h) = [] → π fam f B k h = .wait
  /-- (a) No revival: after the ledger has supported no rule, the ledger is
  what a policy starting at the next round would hold. Earlier evidence
  never re-enters, whatever events `es` follow. -/
  fresh : ∀ (fam : Fam R X A P O) (f : Nat) (h es : History X P O) (l : Nat)
    (x : X) (legal : List P) (reps : List (Report P O)),
    cands fam f (led fam f h) = [] →
    led fam f (es ++ Event.start l x legal reps :: h) =
      led fam f (es ++ [Event.start l x legal reps])
  /-- (b) If the environment keeps the contract from a fresh round on, there
  is no mistake from that round on, whatever happened before it. -/
  recover : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (r : R)
    (t₀ : Nat),
    FreshAt fam f B k (π fam f B k) (led fam f) W t₀ →
    SuffixContract fam f W r t₀ →
    ∀ t, t₀ ≤ t → mistakeIn fam W (run fam B k (π fam f B k) W) t = false
  /-- (c) A mistake at round `t` implies that the ledger did not support the
  rule active at `t`: the epoch contract was already violated. -/
  blame : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (t : Nat)
    (lg : RoundLog X A P O),
    (run fam B k (π fam f B k) W)[t]? = some lg →
    mistakeIn fam W (run fam B k (π fam f B k) W) t = true →
    ¬ Supported fam f (led fam f lg.hist) (W.rule t)
  /-- (c) Every retained paid reply was truthful when it was bought. -/
  provenance : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (t : Nat)
    (lg : RoundLog X A P O),
    (run fam B k (π fam f B k) W)[t]? = some lg →
    ∀ po ∈ (led fam f lg.hist).replies, ∃ s, s ≤ t ∧ po.2 = fam.resp (W.rule s) po.1
  /-- (c) Hence a mistake under an in-class rule that is within the fault cap
  on the retained reports means the rule changed earlier in the episode and
  a reply bought before the change was still retained. -/
  stale : ∀ (fam : Fam R X A P O) (f B k : Nat) (W : World R X P O) (t : Nat)
    (lg : RoundLog X A P O),
    (run fam B k (π fam f B k) W)[t]? = some lg →
    mistakeIn fam W (run fam B k (π fam f B k) W) t = true →
    W.rule t ∈ fam.rules → bad fam (W.rule t) (led fam f lg.hist).reports ≤ f →
    ∃ s, s < t ∧ W.rule s ≠ W.rule t

end General

/-! ## Closures over all types -/

def RunnerTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    RunnerFacts R X A P O

def SelectTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    SelectFacts R X A P O

def DedupTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    DedupFacts R X A P O

def EpochTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    EpochFacts R X A P O

def IndistTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    IndistFacts R X A P O

def PairTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    PairFacts R X A P O

def LocalTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    LocalAt R X A P O

def ForcedWaitsTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    ForcedWaitsAt R X A P O

def ChargeTarget : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    ChargeAt R X A P O

def OpenRegretOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    OpenRegretAt R X A P O π

def SoundOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    SoundAt R X A P O π

def ChecksOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    ChecksAt R X A P O π

def WaitsOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    WaitsAt R X A P O π

def CostBoundOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    CostBoundAt R X A P O π

def ClassMemberOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    ClassMemberAt R X A P O π

def RegretOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    RegretAt R X A P O π

def TwoRuleOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    TwoRuleFacts R X A P O π

def ReuseOf (π : PolicyFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    ReuseAt R X A P O π

def ReviseOf (π : PolicyFamily) (led : LedgerFamily) : Prop :=
  ∀ (R X A P O : Type) [DecidableEq A] [DecidableEq P] [DecidableEq O],
    ReviseFacts R X A P O π led

/-! ## L10 · the explicit instance

Every field is a closed decidable proposition about the fixtures of
`F4HRInstance`. Caps of the main runs: `f = 1`, `B = k = 5 = rules.length − 1`. -/

section Instance

open Inst

structure InstanceOf (π : PolicyFamily) : Prop where
  /-- Six rules; two layouts with different menus. -/
  shape : fam.rules.length = 6 ∧ bench ≠ track
  /-- `tint` is uninformative; `mass` and `drag` are informative. -/
  probes : (∀ r ∈ fam.rules, fam.resp r Probe.tint = 0) ∧
    useful fam fam.rules Probe.tint = false ∧
    useful fam fam.rules Probe.mass = true ∧
    useful fam fam.rules Probe.drag = true
  /-- One bad source, three copies: one fault, not three. -/
  duplicated : bad fam ⟨2, 0⟩ packet = 1 ∧ rawBad fam ⟨2, 0⟩ packet = 3
  /-- The contract holds for the four rules with mass 1 or 2. -/
  contract : ∀ r ∈ inContract, Contract fam 1 (world mainRounds r) r
  covered : Covered fam mainRounds
  /-- It fails for the two rules with mass 4: two bad sources. -/
  offContract : ∀ r ∈ [(⟨4, 0⟩ : Law), ⟨4, 1⟩],
    ¬ Contract fam 1 (world mainRounds r) r
  /-- Exact tallies within contract: no mistake, one wait, two checks. -/
  tallies : ∀ r ∈ inContract,
    tally fam 5 5 (π fam 1 5 5) (world mainRounds r) = ⟨0, 1, 2⟩
  /-- One ambiguous round, so the wait bound of L4 holds with equality. -/
  ambiguous : ∀ r ∈ inContract, ambCount fam 1 mainRounds r = 1
  /-- Outside the contract the policy abstains, opens a new epoch and
  relearns: no mistake, three waits, four checks. -/
  offTallies : ∀ r ∈ [(⟨4, 0⟩ : Law), ⟨4, 1⟩],
    tally fam 5 5 (π fam 1 5 5) (world mainRounds r) = ⟨0, 3, 4⟩
  /-- A budget of one check binds: it waits in all six rounds. -/
  budgetBinds : tally fam 1 5 (π fam 1 1 5) (world mainRounds ⟨2, 0⟩) = ⟨0, 6, 1⟩
  /-- The duplicate-blind comparator errs in all six rounds. -/
  naiveErrs : tally fam 5 5 (naive fam 1 5 5) (world mainRounds ⟨2, 0⟩) = ⟨6, 0, 1⟩
  /-- Its candidates change when a report is repeated; `cands` does not. -/
  naiveDup : candsBy (rawBad fam) fam 1 ⟨[], packet⟩ ≠
      candsBy (rawBad fam) fam 1 ⟨[], packetOnce⟩ ∧
    cands fam 1 ⟨[], packet⟩ = cands fam 1 ⟨[], packetOnce⟩
  /-- Unannounced switch at round 3: one mistake, in round 3 only, before the
  free reports of round 4 expose it; then abstain, new epoch, relearn. -/
  switch : tally fam 5 5 (π fam 1 5 5) ⟨switchRounds, switchRule⟩ = ⟨1, 3, 4⟩ ∧
    (List.range 8).filter
        (mistakeIn fam ⟨switchRounds, switchRule⟩
          (run fam 5 5 (π fam 1 5 5) ⟨switchRounds, switchRule⟩)) = [3]
  /-- The same switch with a budget of two: nothing left to relearn with, so
  it abstains to the end. -/
  switchBinds : tally fam 2 5 (π fam 1 2 5) ⟨switchRounds, switchRule⟩ = ⟨1, 5, 2⟩
  /-- The indistinguishable pair: on the bench, (2,0) and (2,1) answer every
  legal probe alike and require different actions in all three rounds. Both
  worlds are within contract. -/
  pair : agreeFrom fam (fun _ => ⟨2, 0⟩) (fun _ => ⟨2, 1⟩) 0 benchRounds = true ∧
    disagreeCount fam (fun _ => ⟨2, 0⟩) (fun _ => ⟨2, 1⟩) benchRounds = 3 ∧
    Contract fam 1 (world benchRounds ⟨2, 0⟩) ⟨2, 0⟩ ∧
    Contract fam 1 (world benchRounds ⟨2, 1⟩) ⟨2, 1⟩ ∧
    ambCount fam 1 benchRounds ⟨2, 0⟩ = 3 ∧ ambCount fam 1 benchRounds ⟨2, 1⟩ = 3
  /-- There the policy buys `mass` once and waits three times, in both. -/
  pairTallies : tally fam 5 5 (π fam 1 5 5) (world benchRounds ⟨2, 0⟩) = ⟨0, 3, 1⟩ ∧
    tally fam 5 5 (π fam 1 5 5) (world benchRounds ⟨2, 1⟩) = ⟨0, 3, 1⟩
  /-- On the two-rule sub-family it pays the three waits and nothing else. -/
  pairTwoRule : tally fam2 5 5 (π fam2 1 5 5) (world benchRounds ⟨2, 0⟩) = ⟨0, 3, 0⟩ ∧
    tally fam2 5 5 (π fam2 1 5 5) (world benchRounds ⟨2, 1⟩) = ⟨0, 3, 0⟩
  /-- Six layout segments in which (2,0) and (1,0) require different actions. -/
  segments : segDisagree (disagreeAt fam (fun _ => ⟨2, 0⟩) (fun _ => ⟨1, 0⟩))
    0 none false mainRounds = 6
  /-- The same policy with its history wiped at every layout boundary: six
  waits and five checks instead of one wait and two checks. -/
  wiped : tallyReset fam 5 5 (π fam 1 5 5) (world mainRounds ⟨2, 0⟩) = ⟨0, 6, 5⟩ ∧
    tallyReset fam 5 5 (π fam 1 5 5) (world mainRounds ⟨1, 0⟩) = ⟨0, 6, 5⟩
  /-- Reuse next to the wiped-memory bound: on the two-rule sub-family and
  the five rounds that open on the bench, with a budget of ONE check, the
  policy pays one check and nothing else in both worlds; the five layout
  segments each contain a round in which the two rules differ. -/
  reuse : tally famPair 1 1 (π famPair 1 1 1) (world tailRounds ⟨2, 0⟩) = ⟨0, 0, 1⟩ ∧
    tally famPair 1 1 (π famPair 1 1 1) (world tailRounds ⟨1, 0⟩) = ⟨0, 0, 1⟩ ∧
    segDisagree (disagreeAt famPair (fun _ => ⟨2, 0⟩) (fun _ => ⟨1, 0⟩))
      0 none false tailRounds = 5
  /-- Needle family: the check bound `rules.length − 1 = 3` is attained. -/
  needle : needleFam.rules.length = 4 ∧
    Contract needleFam 0 ⟨needleRounds, fun _ => 0⟩ 0 ∧
    tally needleFam 3 3 (π needleFam 0 3 3) ⟨needleRounds, fun _ => 0⟩ = ⟨0, 0, 3⟩

/-- The limits of L6 and L7 at the instance, for every policy and every caps.
Derived at the root from L6, L7 and L10. -/
structure InstanceLimits : Prop where
  pair : ∀ (π' : Policy Nat Nat Probe Nat) (B' k' m w c : Nat),
    3 * min (2 * w) m ≤
      cost m w c (tally fam B' k' π' (world benchRounds ⟨2, 0⟩)) +
        cost m w c (tally fam B' k' π' (world benchRounds ⟨2, 1⟩))
  wiped : ∀ (π' : Policy Nat Nat Probe Nat) (B' k' m w c : Nat),
    6 * min (2 * c) (min (2 * w) m) ≤
      cost m w c (tallyReset fam B' k' π' (world mainRounds ⟨2, 0⟩)) +
        cost m w c (tallyReset fam B' k' π' (world mainRounds ⟨1, 0⟩))
  /-- Where `InstanceOf.reuse` shows the policy paying `2 * c` over the two
  worlds, every wiped-memory policy pays at least five times the unit. -/
  reuse : ∀ (π' : Policy Nat Nat Probe Nat) (B' k' m w c : Nat),
    5 * min (2 * c) (min (2 * w) m) ≤
      cost m w c (tallyReset famPair B' k' π' (world tailRounds ⟨2, 0⟩)) +
        cost m w c (tallyReset famPair B' k' π' (world tailRounds ⟨1, 0⟩))

end Instance

/-! ## Assembly steps

Implications between the statements above. They are proved in the root module
and are not leaves: each only combines leaf statements. -/

/-- L2, L3 and L4 give the cost bound. -/
def CostBoundStep : Prop :=
  ∀ (π : PolicyFamily), SoundOf π → ChecksOf π → WaitsOf π → CostBoundOf π

/-- L2, L3, L4 and L11a give the regret against the comparator class. -/
def RegretStep : Prop :=
  ∀ (π : PolicyFamily), SoundOf π → ChecksOf π → WaitsOf π → ForcedWaitsTarget →
    RegretOf π

/-- L2, L3, L4 and L11c give the regret against any policy. -/
def OpenRegretStep : Prop :=
  ∀ (π : PolicyFamily), SoundOf π → ChecksOf π → WaitsOf π → ChargeTarget →
    OpenRegretOf π

/-- L6, L7 and the counts of L10 give the limits at the instance. -/
def InstanceLimitsStep : Prop :=
  ∀ (π : PolicyFamily), PairTarget → LocalTarget → InstanceOf π → InstanceLimits

/-! ## Root -/

/-- What binds every policy, including the witness. -/
structure Limits : Prop where
  runner : RunnerTarget
  indist : IndistTarget
  pairLower : PairTarget
  localLower : LocalTarget
  forcedWaits : ForcedWaitsTarget
  charge : ChargeTarget
  dedup : DedupTarget
  onInstance : InstanceLimits

/-- What the policy `π` with public ledger `led` delivers. -/
structure Grounded (π : PolicyFamily) (led : LedgerFamily) : Prop where
  sound : SoundOf π
  checks : ChecksOf π
  waits : WaitsOf π
  costBound : CostBoundOf π
  classMember : ClassMemberOf π
  regret : RegretOf π
  openRegret : OpenRegretOf π
  twoRule : TwoRuleOf π
  reuse : ReuseOf π
  revise : ReviseOf π led
  onInstance : InstanceOf π

/-- The target. There is a policy and a ledger, both functions of the public
history only, with the guarantees of `Grounded`; and the limits of `Limits`
bind every policy. No hypothesis: the policy, the bound and the rule are not
assumed. -/
def HiddenRuleTarget : Prop :=
  Limits ∧ ∃ (π : PolicyFamily) (led : LedgerFamily), Grounded π led

end F4HiddenRule
