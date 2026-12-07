import Target

/-!
Full F1's finite problem class. Each epoch has two independently specified
binary action effects. The goal in each scope is outcome false. A subscription
takes effect only during a public acquisition slot. Its price is charged even
if the channel erases both responses. The replies report the outcomes of
calibration interventions (input false) performed on the INITIAL round:
they arrive strictly later, after the current decision has been scored.
-/
namespace FullF1

open FrontierBlueprint

structure Heads where
  left : Bool
  right : Bool
  deriving Repr, DecidableEq, Inhabited

structure Action where
  inputs : Heads
  subscribe : Bool
  deriving Repr, DecidableEq, Inhabited

structure Feedback where
  left : Option Bool
  right : Option Bool
  deriving Repr, DecidableEq, Inhabited

abbrev Weight := Fin 8
abbrev Readout := Fin 3 → Int
abbrev Round := OnlineRound Action Feedback

def effect (input mechanism : Bool) : Bool := input.xor mechanism

def oneError (outcome : Bool) : Nat := if outcome then 1 else 0

def loss (truth : Heads) (a : Action) : Nat :=
  oneError (effect a.inputs.left truth.left) +
    oneError (effect a.inputs.right truth.right)

def silent : Feedback := ⟨none, none⟩

def closed (truth : Heads) : Round :=
  ⟨loss truth, fun _ => silent, fun _ => 0⟩

def calibration (arrived mechanism : Bool) : Option Bool :=
  if arrived then some (effect false mechanism) else none

def offer (p : Nat) (truth : Heads) (l r : Bool) : Round where
  loss := loss truth
  feedback a := if a.subscribe then
    ⟨calibration l truth.left, calibration r truth.right⟩ else silent
  price a := if a.subscribe then p else 0

abbrev MaskPair := List Bool × List Bool

def shaped (r : Nat) (m : MaskPair) : Prop :=
  m.1.length = r ∧ m.2.length = r

def covered (m : MaskPair) : Prop := true ∈ m.1 ∧ true ∈ m.2

structure Epoch where
  truth : Heads
  masks : MaskPair
  deriving Repr, DecidableEq, Inhabited

def offers (p : Nat) (truth : Heads) (m : MaskPair) : List Round :=
  List.zipWith (offer p truth) m.1 m.2

def epochRounds (p L : Nat) (e : Epoch) : List Round :=
  closed e.truth :: (offers p e.truth e.masks ++ List.replicate L (closed e.truth))

def rounds (p L : Nat) (es : List Epoch) : List Round :=
  es.flatMap (epochRounds p L)

/-- A class of actual streams defined entirely by exogenous parameters and masks. -/
def admissible (p r L : Nat) (rs : List Round) : Prop :=
  ∃ es : List Epoch, (∀ e ∈ es, shaped r e.masks ∧ covered e.masks) ∧
    rs = rounds p L es

/-- Bit 0 stores the left effect, bit 1 the right effect, bit 2 the
    learned protected effect. The same three-bit object can resume a run. -/
def pack : Heads → Bool → Weight
  | ⟨false, false⟩, false => 0
  | ⟨true,  false⟩, false => 1
  | ⟨false, true⟩,  false => 2
  | ⟨true,  true⟩,  false => 3
  | ⟨false, false⟩, true  => 4
  | ⟨true,  false⟩, true  => 5
  | ⟨false, true⟩,  true  => 6
  | ⟨true,  true⟩,  true  => 7

def unpack (w : Weight) : Heads × Bool :=
  match w.val with
  | 0 => (⟨false, false⟩, false)
  | 1 => (⟨true,  false⟩, false)
  | 2 => (⟨false, true⟩,  false)
  | 3 => (⟨true,  true⟩,  false)
  | 4 => (⟨false, false⟩, true)
  | 5 => (⟨true,  false⟩, true)
  | 6 => (⟨false, true⟩,  true)
  | _ => (⟨true,  true⟩,  true)

def intBit (b : Bool) : Int := if b then 1 else 0

def weights (w : Weight) (i : Fin 3) : Int :=
  match i.val with
  | 0 => intBit (unpack w).1.left
  | 1 => intBit (unpack w).1.right
  | _ => intBit (unpack w).2

def pretrained : Weight := pack ⟨false, false⟩ true

def choose (w : Weight) : Action := ⟨(unpack w).1, true⟩

def learn (w : Weight) (a : Action) (f : Feedback) : Weight :=
  if a.subscribe then
    pack ⟨f.left.getD (unpack w).1.left, f.right.getD (unpack w).1.right⟩
      (unpack w).2
  else w

def controller : OnlineController Action Feedback 3 3 :=
  ⟨pretrained, weights, choose, learn⟩

def save (w : Weight) : Nat := w.val

def restore (n : Nat) : Option Weight :=
  if h : n < 8 then some ⟨n, h⟩ else none

/-- Fixed, equally likely protected intervention contexts false and true. -/
def protectedOutput (w : Readout) (input : Bool) : Bool :=
  effect input (w 2 == 1)

def protectedRiskTwice (w : Readout) : Nat :=
  oneError ((protectedOutput w false).xor (effect false true)) +
    oneError ((protectedOutput w true).xor (effect true true))

/-- Twice the probability of a functional change on the stated two-point law. -/
def retention (u v : Readout) : Nat :=
  oneError ((protectedOutput u false).xor (protectedOutput v false)) +
    oneError ((protectedOutput u true).xor (protectedOutput v true))

def width (r L : Nat) : Nat := 1 + r + L

def started (d n : Nat) : Nat := if n = 0 then 0 else (n - 1) / d + 1

def epochCharge (p r : Nat) : Nat := 2 * (r + 1) + p * r

def cap (p r L n : Nat) : Nat := started (width r L) n * epochCharge p r

def oracleAction (truth : Heads) : Action := ⟨truth, false⟩

def oracleSchedule (p L : Nat) (es : List Epoch) : List Action :=
  es.flatMap fun e => List.replicate (epochRounds p L e).length (oracleAction e.truth)

def homogeneous (truth : Heads) (n : Nat) (arrived : Bool) : Epoch :=
  ⟨truth, List.replicate n arrived, List.replicate n arrived⟩

def witness (p r L : Nat) : List Round :=
  rounds p L [homogeneous ⟨true, false⟩ r true]

def resetExample : Option Action :=
  (restore (save (runOnline controller pretrained (witness 1 1 2)).2)).map choose

def InterfaceTarget : Prop :=
  ∀ p r L S, 0 < p → 0 < r →
    F1OnlineRetentionTarget 3 3 S (admissible p r L) (witness p r L)
      retention (cap p r L) (fun _ => 0)

/-- Absolute cost dominates regret to any switching schedule, including
    the zero-cost oracle. Prefixes may end inside any epoch or phase. -/
def PrefixTarget : Prop :=
  ∀ p r L rs, admissible p r L rs → ∀ n, n ≤ rs.length →
    let result := runOnline controller pretrained (rs.take n)
    result.1 ≤ cap p r L n ∧ retention (weights pretrained) (weights result.2) = 0 ∧
      protectedRiskTwice (weights result.2) = 0

def CheckpointTarget : Prop :=
  (∀ w : Weight, restore (save w) = some w) ∧
  (∀ (w : Weight) (xs ys : List Round),
    let firstRun := runOnline controller w xs
    let suffix := runOnline controller firstRun.2 ys
    runOnline controller w (xs ++ ys) = (firstRun.1 + suffix.1, suffix.2)) ∧
  (∀ p r L, 0 < r →
    let w := (runOnline controller pretrained (witness p r L)).2
    weights w ≠ weights pretrained ∧
      (restore (save w)).map choose ≠ some (choose pretrained))

def OracleTarget : Prop :=
  ∀ p L es, scheduleCost (rounds p L es) (oracleSchedule p L es) = 0 ∧
    switches (oracleSchedule p L es) ≤ es.length - 1

/-- On fully erased traces with opposite homogeneous mechanisms, paid requests
    cannot distinguish the worlds. At least one costs an arbitrary controller
    one unit per round on average or more, versus the zero-cost oracle. -/
def ErasureLowerTarget : Prop :=
  ∀ p r L bits coords, ∀ c : OnlineController Action Feedback bits coords,
    ∃ b : Bool,
      let rs := epochRounds p L (homogeneous ⟨b, b⟩ r false)
      width r L ≤ (runOnline c c.initial rs).1 ∧
        scheduleCost rs (List.replicate rs.length (oracleAction ⟨b, b⟩)) = 0

/-- B = r = m and L = m², with fixed positive p. Every prefix at least
    one epoch long has vanishing relative charge; in particular this covers
    the full growing horizon. The last inequality drives the IID tail to zero. -/
def GrowingTarget : Prop :=
  ∀ p k : Nat, 0 < p → ∃ M, ∀ m, M ≤ m →
    (∀ n, width m (m*m) ≤ n → n ≤ m * width m (m*m) →
      k * cap p m (m*m) n ≤ n) ∧ k * (2*m) ≤ 2^m

/-- Coupled streams can differ in losses, prices, and hidden mechanisms.
    The state update sees just the response to its chosen action. -/
def sameResponses : List Round → List Round → Prop
  | [], [] => True
  | x :: xs, y :: ys => (∀ a, x.feedback a = y.feedback a) ∧ sameResponses xs ys
  | _, _ => False

def NoLeakageTarget : Prop :=
  (∀ bits coords (c : OnlineController Action Feedback bits coords)
    (w : Fin (2^bits)) xs ys, sameResponses xs ys → ∀ n,
      (runOnline c w (xs.take n)).2 = (runOnline c w (ys.take n)).2) ∧
    (∀ u v : Weight, save u = save v → choose u = choose v)

/-- These equiprobable four-coin outcomes both cover both scopes.
    Outcome A reveals the left effect one tick earlier than outcome B. -/
def timingA : MaskPair := ([true, false], [false, true])
def timingB : MaskPair := ([false, true], [false, true])

def TimingTarget : Prop :=
  let truth : Heads := ⟨true, true⟩
  let a := epochRounds 1 1 ⟨truth, timingA⟩
  let b := epochRounds 1 1 ⟨truth, timingB⟩
  let wa := (runOnline controller pretrained (a.take 2)).2
  let wb := (runOnline controller pretrained (b.take 2)).2
  shaped 2 timingA ∧ covered timingA ∧ shaped 2 timingB ∧ covered timingB ∧
    choose wa ≠ choose wb ∧ loss truth (choose wa) = 1 ∧ loss truth (choose wb) = 2 ∧
    (runOnline controller pretrained a).2 = pack truth true ∧
    (runOnline controller pretrained b).2 = pack truth true

end FullF1
