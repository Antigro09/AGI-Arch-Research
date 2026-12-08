/-!
# F4 hidden-rule grounding · model, runner and cost (definitions only)

A *family* discloses a finite rule class, the action each rule requires in each
context, and the truthful reply of each rule to each paid probe. The active rule
is hidden. A *round* is public: a layout id, a context, the menu of paid probes
that are legal in that layout, and free reports. Reports that share `src` are
copies of one reading. A *world* is the public rounds plus the hidden rule that
is active at each round index (constant = persistent, a change = unannounced
switch).

A policy is an arbitrary function from the public history to a move. It never
receives the world, the rule, or any correctness feedback. Legality is enforced
by the runner, the same for every policy: `B` paid checks in total, `k` per
round, only probes on the current menu are answered, and every other probe
request ends the round as a wait without charge.

Everything here is structurally recursive and kernel-evaluable. Nothing in this
module is a theorem.
-/

namespace F4HiddenRule

/-- The disclosed rule class. `rules` is public; which rule is active is not. -/
structure Fam (R X A P O : Type) where
  /-- The rule class the active rule is promised to belong to. -/
  rules : List R
  /-- The action rule `r` requires in context `x`. -/
  act : R → X → A
  /-- The truthful reply of rule `r` to paid probe `p`. -/
  resp : R → P → O
  /-- The public universe of contexts that can be asked. -/
  ctxs : List X

/-- A free observation. Reports with the same `src` are perfectly dependent
copies and must count once. A missing report is not a vote. -/
structure Report (P O : Type) where
  src : Nat
  probe : P
  val : O
deriving DecidableEq, Repr

/-- One public round. `legal` is the paid-probe menu of this layout. -/
structure Round (X P O : Type) where
  layout : Nat
  ctx : X
  legal : List P
  reports : List (Report P O)
deriving DecidableEq, Repr

/-- Public rounds plus the hidden active rule per round index. -/
structure World (R X P O : Type) where
  rounds : List (Round X P O)
  rule : Nat → R

inductive Move (A P : Type) where
  | probe (p : P)
  | act (a : A)
  | wait
deriving DecidableEq, Repr

/-- Public events. There is no event that reveals whether an action was right. -/
inductive Event (X P O : Type) where
  | start (layout : Nat) (ctx : X) (legal : List P) (reports : List (Report P O))
  | reply (p : P) (o : O)
deriving DecidableEq, Repr

/-- The public history, NEWEST EVENT FIRST. -/
abbrev History (X P O : Type) := List (Event X P O)

/-- A policy sees the public history and nothing else. -/
abbrev Policy (X A P O : Type) := History X P O → Move A P

/-- The one decision that closes a round. -/
inductive Decision (A : Type) where
  | act (a : A)
  | wait
deriving DecidableEq, Repr

/-- A probe request that the runner does not answer closes the round as a wait. -/
def Move.toDecision {A P : Type} : Move A P → Decision A
  | .act a => .act a
  | _ => .wait

def Decision.isWait {A : Type} : Decision A → Bool
  | .wait => true
  | .act _ => false

/-- The public record of one round: the paid probes that were answered (newest
first), the closing decision, and the history at the closing decision. -/
structure RoundLog (X A P O : Type) where
  asked : List (P × O)
  decision : Decision A
  hist : History X P O
deriving DecidableEq, Repr

section Runner

variable {R X A P O : Type} [DecidableEq P]

/-- One round. `fuel` is the number of paid checks still allowed in this round
and `budget` the number still allowed in the episode. A probe is answered only
when it is on the menu and both counters are positive; it is then charged one
unit of each. -/
def roundLoop (π : Policy X A P O) (answer : P → O) (legal : List P) :
    Nat → Nat → History X P O → List (P × O) → RoundLog X A P O
  | 0, _, h, asked => ⟨asked, (π h).toDecision, h⟩
  | fuel + 1, budget, h, asked =>
    match π h with
    | .probe p =>
      if p ∈ legal ∧ 0 < budget then
        roundLoop π answer legal fuel (budget - 1)
          (.reply p (answer p) :: h) ((p, answer p) :: asked)
      else ⟨asked, .wait, h⟩
    | .act a => ⟨asked, .act a, h⟩
    | .wait => ⟨asked, .wait, h⟩

/-- The episode from round index `t` on, with `budget` paid checks left and
public history `h`. The history is never cleared. -/
def runFrom (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O) (rule : Nat → R) :
    List (Round X P O) → Nat → Nat → History X P O → List (RoundLog X A P O)
  | [], _, _, _ => []
  | rd :: rest, t, budget, h =>
    let lg := roundLoop π (fam.resp (rule t)) rd.legal k budget
      (.start rd.layout rd.ctx rd.legal rd.reports :: h) []
    lg :: runFrom fam k π rule rest (t + 1) (budget - lg.asked.length) lg.hist

/-- The runner. `B` is the hard episode budget of paid checks, `k` the hard cap
per round. The output is public: it does not depend on `fam.act`. -/
def run (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O) (W : World R X P O) :
    List (RoundLog X A P O) :=
  runFrom fam k π W.rule W.rounds 0 B []

/-- The comparator runner for policies whose memory is wiped at every layout
boundary: when the layout id differs from the previous round's, the history
shown to the policy restarts from empty. The budget is not restored. -/
def runResetFrom (fam : Fam R X A P O) (k : Nat) (π : Policy X A P O) (rule : Nat → R) :
    List (Round X P O) → Nat → Nat → Option Nat → History X P O →
      List (RoundLog X A P O)
  | [], _, _, _, _ => []
  | rd :: rest, t, budget, prev, h =>
    let h₀ : History X P O := if prev = some rd.layout then h else []
    let lg := roundLoop π (fam.resp (rule t)) rd.legal k budget
      (.start rd.layout rd.ctx rd.legal rd.reports :: h₀) []
    lg :: runResetFrom fam k π rule rest (t + 1) (budget - lg.asked.length)
      (some rd.layout) lg.hist

def runReset (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O) : List (RoundLog X A P O) :=
  runResetFrom fam k π W.rule W.rounds 0 B none []

end Runner

/-! ## Scoring -/

structure Tally where
  mistakes : Nat
  waits : Nat
  checks : Nat
deriving DecidableEq, Repr

def Tally.add (a b : Tally) : Tally :=
  ⟨a.mistakes + b.mistakes, a.waits + b.waits, a.checks + b.checks⟩

/-- Cost in natural numbers: `m` per mistake, `w` per wait, `c` per paid check. -/
def cost (m w c : Nat) (T : Tally) : Nat :=
  m * T.mistakes + w * T.waits + c * T.checks

section Scoring

variable {R X A P O : Type} [DecidableEq A]

/-- An action is a mistake iff it differs from the action the active rule
requires. A wait is never a mistake. -/
def mistakeAt (fam : Fam R X A P O) (r : R) (x : X) : Decision A → Bool
  | .act a => decide (a ≠ fam.act r x)
  | .wait => false

def score (fam : Fam R X A P O) (r : R) (rd : Round X P O)
    (lg : RoundLog X A P O) : Tally :=
  ⟨if mistakeAt fam r rd.ctx lg.decision then 1 else 0,
   if lg.decision.isWait then 1 else 0,
   lg.asked.length⟩

/-- Scores a list of logs against the rounds and the hidden rule sequence. The
scorer, not the policy, reads the rule. -/
def tallyFrom (fam : Fam R X A P O) (rule : Nat → R) :
    List (Round X P O) → Nat → List (RoundLog X A P O) → Tally
  | rd :: rest, t, lg :: logs =>
    (score fam (rule t) rd lg).add (tallyFrom fam rule rest (t + 1) logs)
  | _, _, _ => ⟨0, 0, 0⟩

/-- Is round `t` of `logs` a mistake in world `W`? -/
def mistakeIn (fam : Fam R X A P O) (W : World R X P O)
    (logs : List (RoundLog X A P O)) (t : Nat) : Bool :=
  match W.rounds[t]?, logs[t]? with
  | some rd, some lg => mistakeAt fam (W.rule t) rd.ctx lg.decision
  | _, _ => false

/-- Does round `t` of `logs` close with a wait? -/
def waitIn (logs : List (RoundLog X A P O)) (t : Nat) : Bool :=
  match logs[t]? with
  | some lg => lg.decision.isWait
  | none => false

variable [DecidableEq P]

def tally (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O) : Tally :=
  tallyFrom fam W.rule W.rounds 0 (run fam B k π W)

def tallyReset (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (W : World R X P O) : Tally :=
  tallyFrom fam W.rule W.rounds 0 (runReset fam B k π W)

end Scoring

/-- Counts the rounds whose index and content satisfy `pred`, with the same
index-carrying recursion as the runner. -/
def countFrom {X P O : Type} (pred : Nat → Round X P O → Bool) :
    Nat → List (Round X P O) → Nat
  | _, [] => 0
  | t, rd :: rest => (if pred t rd then 1 else 0) + countFrom pred (t + 1) rest

end F4HiddenRule
