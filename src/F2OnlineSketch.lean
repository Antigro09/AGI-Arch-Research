import F2Upper

/-!
Proposed online extension to F2. The public parameters (including the checkpoint
clock T) are fixed before the facts arrive. The learner sees one coordinate flip
or one no-op per tick. Only its B-bit state crosses a reset. The scorer replays the
facts independently. After the checkpoint is fixed, a goal g : Fin n selects the
single answer bit. Each paid read returns either an erasure or the final world
with coordinate g masked to false. A deterministic decoder may buy another read
after seeing its reply. The schedule has Q slots and at most E erasures.

The scorer assigns 0 to a correct bit and 1 to a wrong bit. Total cost is the
number of reads times their price, plus this binary error times its penalty.
Every read is charged, including erasures. A plan still asking for a read after
the last slot fails to meet any cap. Both criteria use the worst case over all
streams of length T, late goals, and admissible schedules.

All targets below are open declarations of propositions. The existing frontier's
root and dependency graph remain in FullFrontier, independent of this module.
-/

namespace F2OnlineSketch

open FrontierBlueprint FullFrontier

abbrev Fact (n : Nat) := Option (Fin n)
abbrev State (bits : Nat) := Fin (2 ^ bits)

/-- Every archive presented to an offline competitor has exactly the public length. -/
abbrev FixedStream (n ticks : Nat) := { facts : List (Fact n) // facts.length = ticks }

/-- Evaluator's chronological reference, starting with all coordinates false. -/
def replay {n : Nat} (facts : List (Fact n)) : MechanismWord n :=
  facts.foldl (fun world fact =>
    match fact with
    | none => world
    | some i => fun j => if j = i then !(world j) else world j) (fun _ => false)

/-- One transition. A full state toggles the indexed bit. A short, nonempty
state uses the low bit for parity alone. No past fact or future query is an input. -/
def step {n : Nat} (bits : Nat) (state : State bits) (fact : Fact n) : State bits :=
  match fact with
  | none => state
  | some coordinate =>
    if n ≤ bits then
      (BitVec.ofNat bits (state.val ^^^ (1 <<< coordinate.val))).toFin
    else if bits = 0 then 0
    else (BitVec.ofNat bits (state.val ^^^ 1)).toFin

def resume {n : Nat} (bits : Nat) (state : State bits) (facts : List (Fact n)) : State bits :=
  facts.foldl (step bits) state

def run {n : Nat} (bits : Nat) (facts : List (Fact n)) : State bits :=
  resume bits 0 facts

def byteWidth (bits : Nat) : Nat := (bits + 7) / 8

/-- Fixed-width unsigned little-endian wire format. bit 0 is the low bit of byte 0. -/
def serialize (bits : Nat) (state : State bits) : List UInt8 :=
  List.ofFn fun j : Fin (byteWidth bits) => (state.val >>> (8 * j.val)).toUInt8

def payloadValue (bytes : List UInt8) : Nat :=
  bytes.foldr (fun byte higher => byte.toNat + 256 * higher) 0

/-- Reject wrong lengths before interpreting the payload. The range check
rejects nonzero unused high bits, including when B is not a multiple of eight. -/
def parse (bits : Nat) (bytes : List UInt8) : Option (State bits) :=
  if bytes.length != byteWidth bits then none else
    let value := payloadValue bytes
    if h : value < 2 ^ bits then some ⟨value, h⟩ else none

def checkpoint {n : Nat} (bits : Nat) (facts : List (Fact n)) : List UInt8 :=
  serialize bits (run bits facts)

/-- Recovery-only policy. Full checkpoints answer locally. Short nonempty
checkpoints buy until a reply survives or the fixed E+1 attempts are used.
This policy's decision to buy does not depend on the price or mistake penalty. -/
def exactPlan {n : Nat} (bits q e : Nat) (state : State bits) (g : Fin n) : RetryPlan n :=
  if n ≤ bits then f2Decode bits q e 0 1 state g else f2PaidRetry (state.val == 1) (e + 1)

/-- Public, fixed-clock section for the lower-bound reduction. At tick i<n,
flip i iff word i is true. Later ticks are no-ops. No query is used. -/
def wordFacts {n : Nat} (ticks : Nat) (word : MechanismWord n) : List (Fact n) :=
  List.ofFn fun j : Fin ticks =>
    if h : j.val < n then
      let i : Fin n := ⟨j.val, h⟩
      if word i then some i else none
    else none

/-- A1. Exact causal prefix and fold composition, including empty prefixes and suffixes. -/
def CausalFoldTarget : Prop :=
  ∀ n bits (history left right : List (Fact n)),
    run bits ((history ++ left).take history.length) = run bits history ∧
    run bits ((history ++ right).take history.length) = run bits history ∧
    run bits (history ++ left) = resume bits (run bits history) left

/-- A2. Native encoder/decoder inverse in both directions, exact physical width,
and explicit rejection of every noncanonical byte sequence. -/
def NativeCodecTarget : Prop :=
  ∀ bits,
    (∀ state : State bits,
      (serialize bits state).length = byteWidth bits ∧ parse bits (serialize bits state) = some state) ∧
    (∀ bytes state, parse bits bytes = some state ↔ bytes = serialize bits state) ∧
    (∀ bytes, parse bits bytes = none ↔ bytes.length ≠ byteWidth bits ∨ 2 ^ bits ≤ payloadValue bytes)

/-- A3. A reset passes exactly these bytes to a fresh state before the first
suffix fact. The resumed checkpoint includes all later updates. -/
def ContinuedLearningTarget : Prop :=
  ∀ n bits (history suffix : List (Fact n)),
    (parse bits (checkpoint bits history)).map (fun state => resume bits state suffix) =
      some (run bits (history ++ suffix))

/-- B1. Ground truth comes from the independent world replay. Equality is with
the established F2 encoder, including zeros in unused full-state positions. -/
def StreamingCodeTarget : Prop :=
  ∀ n bits (facts : List (Fact n)), run bits facts = f2Encode bits (replay facts)

/-- B2. Worst cost for the actual price-sensitive F2 decoder. Encoding finishes
before the chosen goal and schedule; only the parsed checkpoint reaches that decoder. -/
def FrontierUpperTarget : Prop :=
  ∀ n ticks bits q e price penalty (facts : FixedStream n ticks),
    ∀ (g : Fin n) (schedule : List Bool), allowedErasures q e schedule →
      ∃ state, parse bits (checkpoint bits facts.val) = some state ∧
        retryMeets (replay facts.val) g price penalty (frontierValue n bits q e price penalty)
          schedule (f2Decode bits q e price penalty state g)

/-- B3. Error-free reconstruction is a separate promise from optimal cost.
Running the same plan with (price=0, penalty=1) measures binary error; (1,0)
counts all reads, including erasures. A full checkpoint consumes zero reads. -/
def ExactRecoveryTarget : Prop :=
  ∀ n ticks bits q e (facts : FixedStream n ticks),
    (n ≤ bits ∨ (0 < bits ∧ e < q)) →
    ∀ (g : Fin n) (schedule : List Bool), allowedErasures q e schedule →
      ∃ state, parse bits (checkpoint bits facts.val) = some state ∧
        let plan := exactPlan bits q e state g
        let world := replay facts.val
        runRetry world g 0 1 schedule plan = some 0 ∧
          ∃ reads, runRetry world g 1 0 schedule plan = some reads ∧
            reads ≤ (if n ≤ bits then 0 else e + 1)

/-- C1. The input family includes all worlds at the same public clock whenever n≤T. -/
def ReachableWordsTarget : Prop :=
  ∀ n ticks, n ≤ ticks → ∀ word : MechanismWord n,
    (wordFacts ticks word).length = ticks ∧ replay (wordFacts ticks word) = word

/-- C2. For every deterministic B-bit compressor, including one that sees the
entire tape at once, two equal-clock streams share a checkpoint and disagree
on a single common late goal. Every checkpoint-only guess errs on this pair
in at least one stream. There are 2^n worlds and n coordinate goals.
The stronger cardinality regime 2^B < n puts the number of goals above the
number of checkpoint states; neither this interpretation nor the claim assumes
a probability distribution. The collision already applies whenever B<n. -/
def CommonGoalCollisionTarget : Prop :=
  ∀ n ticks bits, n ≤ ticks → bits < n →
    ∀ compress : FixedStream n ticks → State bits,
      ∃ (u v : FixedStream n ticks) (g : Fin n),
        compress u = compress v ∧ replay u.val g ≠ replay v.val g ∧
          ∀ guess : State bits → Fin n → Bool,
            guess (compress u) g ≠ replay u.val g ∨ guess (compress v) g ≠ replay v.val g

/-- C3. A cheaper claimed cap fails on a concrete admissible stream, goal and
erasure schedule, for every offline compressor and every adaptive decoder.
retryMeets treats an unfinished read as failure and charges erased attempts. -/
def FrontierLowerTarget : Prop :=
  ∀ n ticks bits q e price penalty cap, 0 < n → n ≤ ticks →
    cap < frontierValue n bits q e price penalty →
    ∀ (compress : FixedStream n ticks → State bits) (decode : State bits → Fin n → RetryPlan n),
      ∃ (facts : FixedStream n ticks) (g : Fin n) (schedule : List Bool),
        allowedErasures q e schedule ∧
          ¬ retryMeets (replay facts.val) g price penalty cap schedule (decode (compress facts) g)

/-- Proposed streaming overlay only; no existing root depends on it. -/
def OnlineSketchTarget : Prop :=
  CausalFoldTarget ∧ NativeCodecTarget ∧ ContinuedLearningTarget ∧
  StreamingCodeTarget ∧ FrontierUpperTarget ∧ ExactRecoveryTarget ∧
  ReachableWordsTarget ∧ CommonGoalCollisionTarget ∧ FrontierLowerTarget

end F2OnlineSketch
