import F4HRModel

/-!
# F4 hidden-rule grounding · evidence, candidates and the policy (definitions only)

`ground` folds the public history into a ledger of retained evidence (paid
replies and free reports of the current epoch) and three counters. From the
ledger it computes the candidate rules: those that agree with every retained
paid reply and that at most `f` DISTINCT sources contradict.

1. No candidate left: wait. The next round opens a new epoch that keeps the
   cumulative spend and the epoch counter and nothing else.
2. Otherwise, if the episode budget and the round cap allow it and some legal
   probe is useful (it separates two candidates that require different actions
   somewhere in the public context universe), buy the useful legal probe whose
   largest surviving reply class is smallest, ties by menu order.
3. Otherwise act if every candidate requires the same action here, else wait.

`naive` is the same program with one change: it counts contradicting reports
instead of distinct contradicting sources.

The policy takes the disclosed family and the public caps `f B k`. It takes no
world and no rule. Nothing in this module is a theorem.
-/

namespace F4HiddenRule

/-! ## Distinct values -/

def insertNew {α : Type} [DecidableEq α] (a : α) (l : List α) : List α :=
  if a ∈ l then l else a :: l

/-- The distinct values of a list. Only its length is used. -/
def distinct {α : Type} [DecidableEq α] : List α → List α
  | [] => []
  | a :: l => insertNew a (distinct l)

/-- Retained evidence of the current epoch, newest first. -/
structure Ev (P O : Type) where
  replies : List (P × O)
  reports : List (Report P O)
deriving DecidableEq, Repr

section Evidence

variable {R X A P O : Type} [DecidableEq O]

/-- A report contradicts rule `r` when its value is not `r`'s truthful reply. -/
def contradicts (fam : Fam R X A P O) (r : R) (rep : Report P O) : Bool :=
  decide (rep.val ≠ fam.resp r rep.probe)

/-- The distinct sources with at least one report contradicting `r`. -/
def badSources (fam : Fam R X A P O) (r : R) (reps : List (Report P O)) : List Nat :=
  distinct ((reps.filter (contradicts fam r)).map (·.src))

/-- Dependence-aware fault count: distinct contradicting sources. -/
def bad (fam : Fam R X A P O) (r : R) (reps : List (Report P O)) : Nat :=
  (badSources fam r reps).length

/-- Duplicate-blind fault count: contradicting reports. Used only by `naive`. -/
def rawBad (fam : Fam R X A P O) (r : R) (reps : List (Report P O)) : Nat :=
  (reps.filter (contradicts fam r)).length

/-- Does `r` reproduce every retained paid reply? -/
def agrees (fam : Fam R X A P O) (r : R) (replies : List (P × O)) : Bool :=
  replies.all fun po => decide (fam.resp r po.1 = po.2)

/-- Candidate rules under fault counter `cnt` and public fault cap `f`. -/
def candsBy (cnt : R → List (Report P O) → Nat) (fam : Fam R X A P O) (f : Nat)
    (ev : Ev P O) : List R :=
  fam.rules.filter fun r => agrees fam r ev.replies && decide (cnt r ev.reports ≤ f)

/-- Dependence-aware candidates. -/
def cands (fam : Fam R X A P O) (f : Nat) (ev : Ev P O) : List R :=
  candsBy (bad fam) fam f ev

end Evidence

section Selection

variable {R X A P O : Type} [DecidableEq A] [DecidableEq O]

/-- Do two rules require different actions somewhere in the public universe? -/
def actSplit (fam : Fam R X A P O) (r₁ r₂ : R) : Bool :=
  fam.ctxs.any fun x => decide (fam.act r₁ x ≠ fam.act r₂ x)

/-- A probe is useful for `cs` when it separates two members of `cs` that
require different actions somewhere in the public universe. -/
def useful (fam : Fam R X A P O) (cs : List R) (p : P) : Bool :=
  cs.any fun r₁ => cs.any fun r₂ =>
    decide (fam.resp r₁ p ≠ fam.resp r₂ p) && actSplit fam r₁ r₂

/-- The members of `cs` that would survive reply `o` to probe `p`. -/
def cell (fam : Fam R X A P O) (cs : List R) (p : P) (o : O) : List R :=
  cs.filter fun r => decide (fam.resp r p = o)

/-- Size of the largest reply class of `p` on `cs`. -/
def worstCell (fam : Fam R X A P O) (cs : List R) (p : P) : Nat :=
  cs.foldl (fun n r => max n (cell fam cs p (fam.resp r p)).length) 0

/-- The useful legal probe with the smallest largest reply class, first on the
menu among ties. `none` iff no legal probe is useful. -/
def pickProbe (fam : Fam R X A P O) (cs : List R) (legal : List P) : Option P :=
  (legal.filter (useful fam cs)).foldl
    (fun best p =>
      match best with
      | none => some p
      | some q => if worstCell fam cs p < worstCell fam cs q then some p else some q)
    none

/-- The action every member of `cs` requires in `x`, if there is exactly one. -/
def consensus (fam : Fam R X A P O) (cs : List R) (x : X) : Option A :=
  match cs with
  | [] => none
  | r :: rest =>
    if rest.all (fun r' => decide (fam.act r' x = fam.act r x)) then some (fam.act r x)
    else none

end Selection

/-- What the policy remembers. All of it is a function of the public history. -/
structure GState (X P O : Type) where
  /-- Number of epochs opened after the evidence stopped supporting any rule. -/
  epoch : Nat
  /-- Paid checks answered so far in the episode. Survives a new epoch. -/
  spend : Nat
  /-- Paid checks answered so far in the current round. -/
  roundChecks : Nat
  /-- Context and legal menu of the current round. -/
  cur : Option (X × List P)
  /-- Retained evidence of the current epoch. -/
  ev : Ev P O

def GState.init {X P O : Type} : GState X P O :=
  ⟨0, 0, 0, none, ⟨[], []⟩⟩

section Policy

variable {R X A P O : Type} [DecidableEq A] [DecidableEq O]

/-- One public event. A round start after the candidates ran out opens a new
epoch: every retained reply and report is dropped and only the new round's
reports are kept. -/
def gstep (cnt : R → List (Report P O) → Nat) (fam : Fam R X A P O) (f : Nat) :
    Event X P O → GState X P O → GState X P O
  | .start _ x legal reps, s =>
    if (candsBy cnt fam f s.ev).isEmpty then
      { epoch := s.epoch + 1, spend := s.spend, roundChecks := 0,
        cur := some (x, legal), ev := ⟨[], reps⟩ }
    else
      { epoch := s.epoch, spend := s.spend, roundChecks := 0,
        cur := some (x, legal), ev := ⟨s.ev.replies, reps ++ s.ev.reports⟩ }
  | .reply p o, s =>
    { epoch := s.epoch, spend := s.spend + 1, roundChecks := s.roundChecks + 1,
      cur := s.cur, ev := ⟨(p, o) :: s.ev.replies, s.ev.reports⟩ }

/-- The state after a public history (newest first). -/
def gstate (cnt : R → List (Report P O) → Nat) (fam : Fam R X A P O) (f : Nat)
    (h : History X P O) : GState X P O :=
  h.foldr (gstep cnt fam f) GState.init

/-- The policy, parametric in the fault counter only. -/
def groundBy (cnt : R → List (Report P O) → Nat) (fam : Fam R X A P O)
    (f B k : Nat) : Policy X A P O := fun h =>
  let s := gstate cnt fam f h
  match s.cur with
  | none => .wait
  | some (x, legal) =>
    let cs := candsBy cnt fam f s.ev
    match (if s.spend < B ∧ s.roundChecks < k then pickProbe fam cs legal else none) with
    | some p => .probe p
    | none =>
      match consensus fam cs x with
      | some a => .act a
      | none => .wait

/-- The grounding policy: faults are counted per distinct source. -/
def ground (fam : Fam R X A P O) (f B k : Nat) : Policy X A P O :=
  groundBy (bad fam) fam f B k

/-- The duplicate-blind comparator: identical, but every report is a vote. -/
def naive (fam : Fam R X A P O) (f B k : Nat) : Policy X A P O :=
  groundBy (rawBad fam) fam f B k

/-- The evidence `ground` retains after a public history. -/
def ledger (fam : Fam R X A P O) (f : Nat) (h : History X P O) : Ev P O :=
  (gstate (bad fam) fam f h).ev

end Policy

/-- A policy for every disclosed family and public caps `f B k`. The type has
no argument for a world or a rule. -/
abbrev PolicyFamily : Type 1 :=
  ∀ {R X A P O : Type} [DecidableEq A] [DecidableEq P] [DecidableEq O],
    Fam R X A P O → Nat → Nat → Nat → Policy X A P O

/-- A public evidence ledger for every disclosed family and fault cap `f`. -/
abbrev LedgerFamily : Type 1 :=
  ∀ {R X A P O : Type} [DecidableEq A] [DecidableEq P] [DecidableEq O],
    Fam R X A P O → Nat → History X P O → Ev P O

/-- The witness of the root existence statement. -/
def groundFam : PolicyFamily := fun fam f B k => ground fam f B k

def groundLedger : LedgerFamily := fun fam f h => ledger fam f h

end F4HiddenRule
