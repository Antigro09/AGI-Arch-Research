import F4HRPolicy

/-!
# F4 hidden-rule grounding · environment contract and comparators (definitions only)

Everything here is a premise about the ENVIRONMENT or a quantity computed from
the public record and the disclosed family. Nothing here mentions a policy's
success, and no premise is about the policy.

* `Contract` — a persistent in-class rule and at most `f` distinct bad sources.
* `Covered` — every context asked belongs to the public universe.
* `ambAt` / `ambCount` — the ambiguous rounds: some other in-class rule
  requires a different action, gives the same reply to every probe that has
  been legal so far, and is itself within the fault cap on the reports so far.
* `agreeFrom` — two rule sequences answer every legal probe identically.
* `validMistakes` — a policy's mistakes under an in-class rule, counted while
  that rule is within the fault cap on the public record.
* `ClassSound` — the comparator class of the regret statement: policies that
  never err on any rule that is within the fault cap so far.
* `segDisagree` — layout segments containing a round where two rule sequences
  require different actions (the count for the wiped-memory comparator).
-/

namespace F4HiddenRule

section Spec

variable {R X A P O : Type}

/-- Every free report of the episode. -/
def allReports (rounds : List (Round X P O)) : List (Report P O) :=
  rounds.flatMap (·.reports)

/-- Free reports of rounds `0 … t`. -/
def reportsUpTo (rounds : List (Round X P O)) (t : Nat) : List (Report P O) :=
  (rounds.take (t + 1)).flatMap (·.reports)

/-- Free reports of rounds `t₀ … t`. -/
def reportsBetween (rounds : List (Round X P O)) (t₀ t : Nat) : List (Report P O) :=
  ((rounds.take (t + 1)).drop t₀).flatMap (·.reports)

/-- Every probe that has been legal in some round `0 … t`. -/
def legalUpTo (rounds : List (Round X P O)) (t : Nat) : List P :=
  (rounds.take (t + 1)).flatMap (·.legal)

/-- Paid replies recorded in rounds `t₀ … t`. -/
def askedBetween (logs : List (RoundLog X A P O)) (t₀ t : Nat) : List (P × O) :=
  ((logs.take (t + 1)).drop t₀).flatMap (·.asked)

/-- Every context asked belongs to the public universe of the family. -/
def Covered (fam : Fam R X A P O) (rounds : List (Round X P O)) : Prop :=
  ∀ rd ∈ rounds, rd.ctx ∈ fam.ctxs

instance [DecidableEq X] (fam : Fam R X A P O) (rounds : List (Round X P O)) :
    Decidable (Covered fam rounds) := by
  unfold Covered; infer_instance

variable [DecidableEq O]

/-- The environment contract for a persistent rule `r`: it is in the disclosed
class, it is active in every round, and at most `f` distinct sources ever
report anything that contradicts it. -/
def Contract (fam : Fam R X A P O) (f : Nat) (W : World R X P O) (r : R) : Prop :=
  r ∈ fam.rules ∧ (∀ t, t < W.rounds.length → W.rule t = r) ∧
    bad fam r (allReports W.rounds) ≤ f

instance [DecidableEq R] (fam : Fam R X A P O) (f : Nat) (W : World R X P O) (r : R) :
    Decidable (Contract fam f W r) := by
  unfold Contract; infer_instance

/-- The contract from round `t₀` on: what the environment owes a new epoch. -/
def SuffixContract (fam : Fam R X A P O) (f : Nat) (W : World R X P O) (r : R)
    (t₀ : Nat) : Prop :=
  r ∈ fam.rules ∧ (∀ t, t₀ ≤ t → t < W.rounds.length → W.rule t = r) ∧
    bad fam r ((W.rounds.drop t₀).flatMap (·.reports)) ≤ f

/-- A ledger supports rule `r`: `r` is in the class, reproduces every retained
paid reply, and at most `f` distinct retained sources contradict it. -/
def Supported (fam : Fam R X A P O) (f : Nat) (ev : Ev P O) (r : R) : Prop :=
  r ∈ fam.rules ∧ (∀ po ∈ ev.replies, fam.resp r po.1 = po.2) ∧
    bad fam r ev.reports ≤ f

/-- Two rule sequences give the same truthful reply to every probe that is
legal in its round, from round index `t` on. -/
def agreeFrom (fam : Fam R X A P O) (ρ₁ ρ₂ : Nat → R) :
    Nat → List (Round X P O) → Bool
  | _, [] => true
  | t, rd :: rest =>
    rd.legal.all (fun p => decide (fam.resp (ρ₁ t) p = fam.resp (ρ₂ t) p)) &&
      agreeFrom fam ρ₁ ρ₂ (t + 1) rest

variable [DecidableEq A]

/-- Round `t` is ambiguous for rule `r`: some in-class rule requires a different
action here, replies like `r` to every probe legal so far, and is within the
fault cap on the reports so far. Computed from the public record, `r` and `f`. -/
def ambAt (fam : Fam R X A P O) (f : Nat) (rounds : List (Round X P O)) (r : R)
    (t : Nat) (rd : Round X P O) : Bool :=
  fam.rules.any fun r' =>
    decide (fam.act r' rd.ctx ≠ fam.act r rd.ctx) &&
      (legalUpTo rounds t).all (fun p => decide (fam.resp r' p = fam.resp r p)) &&
      decide (bad fam r' (reportsUpTo rounds t) ≤ f)

/-- The number of ambiguous rounds. -/
def ambCount (fam : Fam R X A P O) (f : Nat) (rounds : List (Round X P O)) (r : R) :
    Nat :=
  countFrom (ambAt fam f rounds r) 0 rounds

/-- Do the two rule sequences require different actions in round `t`? -/
def disagreeAt (fam : Fam R X A P O) (ρ₁ ρ₂ : Nat → R) (t : Nat)
    (rd : Round X P O) : Bool :=
  decide (fam.act (ρ₁ t) rd.ctx ≠ fam.act (ρ₂ t) rd.ctx)

/-- The number of rounds in which the two rule sequences require different
actions. -/
def disagreeCount (fam : Fam R X A P O) (ρ₁ ρ₂ : Nat → R)
    (rounds : List (Round X P O)) : Nat :=
  countFrom (disagreeAt fam ρ₁ ρ₂) 0 rounds

/-- The number of layout segments (maximal runs of consecutive rounds with one
layout id) that contain a round satisfying `d`. `prev` is the previous layout
and `seen` records that the current segment has already been counted. -/
def segDisagree (d : Nat → Round X P O → Bool) :
    Nat → Option Nat → Bool → List (Round X P O) → Nat
  | _, _, _, [] => 0
  | t, prev, seen, rd :: rest =>
    let seen' := if prev = some rd.layout then seen else false
    if d t rd && !seen' then 1 + segDisagree d (t + 1) (some rd.layout) true rest
    else segDisagree d (t + 1) (some rd.layout) seen' rest

variable [DecidableEq P]

/-- The comparator class of the regret statement. `π` is an arbitrary function
of the public history run under its own caps `B k`. It belongs to the class for
a public record when it makes no mistake at any round `t` under any in-class
persistent rule that is within the fault cap on the reports of rounds `0 … t`.
The class is defined without reference to which rule is active. -/
def ClassSound (fam : Fam R X A P O) (f B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) : Prop :=
  ∀ r ∈ fam.rules, ∀ t, bad fam r (reportsUpTo rounds t) ≤ f →
    mistakeIn fam ⟨rounds, fun _ => r⟩ (run fam B k π ⟨rounds, fun _ => r⟩) t = false

/-- Mistakes of `π` under the persistent in-class rule `r`, counted only in
rounds through which `r` is within the fault cap on the public record. These
are the mistakes no policy can excuse by the fault cap. `ClassSound` says this
count is zero for every in-class rule. -/
def validMistakes (fam : Fam R X A P O) (f B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (r : R) : Nat :=
  countFrom
    (fun t _ => decide (bad fam r (reportsUpTo rounds t) ≤ f) &&
      mistakeIn fam ⟨rounds, fun _ => r⟩ (run fam B k π ⟨rounds, fun _ => r⟩) t)
    0 rounds

/-- Round `t₀` opens with no retained evidence: it is the first round, or the
ledger `led` supported no rule when round `t₀ − 1` closed. -/
def FreshAt (fam : Fam R X A P O) (f B k : Nat) (π : Policy X A P O)
    (led : History X P O → Ev P O) (W : World R X P O) (t₀ : Nat) : Prop :=
  t₀ = 0 ∨ ∃ s lg, t₀ = s + 1 ∧ (run fam B k π W)[s]? = some lg ∧
    cands fam f (led lg.hist) = []

/-- In round `t` the policy's public record is the same under both rule
sequences, and it waits under both or errs under one of them. -/
def Forced (fam : Fam R X A P O) (B k : Nat) (π : Policy X A P O)
    (rounds : List (Round X P O)) (ρ₁ ρ₂ : Nat → R) (t : Nat) : Prop :=
  (run fam B k π ⟨rounds, ρ₁⟩)[t]? = (run fam B k π ⟨rounds, ρ₂⟩)[t]? ∧
    ((waitIn (run fam B k π ⟨rounds, ρ₁⟩) t = true ∧
        waitIn (run fam B k π ⟨rounds, ρ₂⟩) t = true) ∨
      mistakeIn fam ⟨rounds, ρ₁⟩ (run fam B k π ⟨rounds, ρ₁⟩) t = true ∨
      mistakeIn fam ⟨rounds, ρ₂⟩ (run fam B k π ⟨rounds, ρ₂⟩) t = true)

end Spec

end F4HiddenRule
