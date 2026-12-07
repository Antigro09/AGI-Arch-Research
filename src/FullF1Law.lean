import FullF1Model

namespace FullF1.FeedbackLaw

/-- Uniform, independent fair delivery bits in attempt order. -/
def words : Nat → List (List Bool)
  | 0 => [[]]
  | n + 1 => (words n).flatMap fun tail => [false :: tail, true :: tail]

/-- A product distribution over the two sensors, independent of the hidden effects. -/
def masks (r : Nat) : List MaskPair :=
  (words r).flatMap fun left => (words r).map fun right => (left, right)

/-- Enumerating this finite product with multiplicity specifies its uniform law. -/
def tapes (r : Nat) : Nat → List (List MaskPair)
  | 0 => [[]]
  | b + 1 => (masks r).flatMap fun mask => (tapes r b).map (mask :: ·)

def coveredTape (tape : List MaskPair) : Bool :=
  tape.all fun mask => mask.1.contains true && mask.2.contains true

/-- Integer counts specify probabilities exactly, without floating-point arithmetic.
    The same event guarantees coverage at all prefixes of the scheduled horizon. -/
def CoverageTarget : Prop :=
  ∀ r b,
    (tapes r b).length = (2 ^ r) ^ (2 * b) ∧
    ((tapes r b).filter coveredTape).length = (2 ^ r - 1) ^ (2 * b) ∧
    2 ^ r * ((tapes r b).length - ((tapes r b).filter coveredTape).length)
      ≤ (2 * b) * (tapes r b).length ∧
    ∀ tape ∈ tapes r b, tape.length = b ∧
      (∀ m ∈ tape, shaped r m) ∧ (coveredTape tape = true ↔ ∀ m ∈ tape, covered m)

/-- The hidden trajectory is fixed before the independent sensor coins.
    One event works simultaneously for every prefix, including stopping times
    bounded by this horizon. Multiplicities give its probability under the product law. -/
def StochasticPrefixTarget : Prop :=
  ∀ (truths : List Heads) (p r L : Nat),
    let samples := tapes r truths.length
    let good := samples.filter coveredTape
    2 ^ r * (samples.length - good.length) ≤ 2 * truths.length * samples.length ∧
    ∀ tape ∈ good,
      let es := List.zipWith Epoch.mk truths tape
      let rs := rounds p L es
      es.length = truths.length ∧
      ∀ n, n ≤ rs.length →
        let result := FrontierBlueprint.runOnline controller pretrained (rs.take n)
        result.1 ≤ cap p r L n ∧ retention (weights pretrained) (weights result.2) = 0 ∧
          protectedRiskTwice (weights result.2) = 0

end FullF1.FeedbackLaw
