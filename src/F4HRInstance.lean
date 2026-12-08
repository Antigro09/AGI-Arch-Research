import F4HRPolicy

/-!
# F4 hidden-rule grounding · explicit fixtures (definitions and evaluation checks)

The main fixture follows `a = F/m − b` with forces that are multiples of four,
so every quotient is exact. A rule is a hidden pair (mass, drag). The context is
the public force `F`; the required action is the acceleration `F / mass − drag`.

* Six rules: mass in {1, 2, 4}, drag in {0, 1}.
* Three paid probes: `tint` is uninformative (every rule replies 0), `mass` and
  `drag` reveal one coordinate each.
* Two layouts with different menus: layout 0 (bench) offers `tint, mass`;
  layout 1 (track) offers `tint, drag`. No layout offers both coordinates.
* Free reports about mass: source 1 says 2 once, source 7 says 1 three times in
  the first round and once more later. With fault cap `f = 1` the same public
  record is within contract for the four rules with mass 1 or 2 (under mass 2
  source 7 is the bad source, under mass 1 source 1 is) and outside it for the
  two rules with mass 4.

The `example`s at the end are evaluation checks that the definitions compute
and that `ground` both waits and acts here. They are not leaf proofs.
-/

namespace F4HiddenRule.Inst

structure Law where
  mass : Nat
  drag : Nat
deriving DecidableEq, Repr

inductive Probe where
  | tint
  | mass
  | drag
deriving DecidableEq, Repr

def answer (r : Law) : Probe → Nat
  | .tint => 0
  | .mass => r.mass
  | .drag => r.drag

/-- The six-rule family. Contexts are forces, actions are accelerations. -/
def fam : Fam Law Nat Nat Probe Nat where
  rules := [⟨1, 0⟩, ⟨1, 1⟩, ⟨2, 0⟩, ⟨2, 1⟩, ⟨4, 0⟩, ⟨4, 1⟩]
  act := fun r F => F / r.mass - r.drag
  resp := answer
  ctxs := [4, 8, 12]

/-- The two-rule sub-family used for the exact pair statement. -/
def fam2 : Fam Law Nat Nat Probe Nat :=
  { fam with rules := [⟨2, 0⟩, ⟨2, 1⟩] }

def bench : List Probe := [.tint, .mass]
def track : List Probe := [.tint, .drag]

/-- First packet: one reading from source 1, three copies of one reading from
source 7. -/
def packet : List (Report Probe Nat) :=
  [⟨1, .mass, 2⟩, ⟨7, .mass, 1⟩, ⟨7, .mass, 1⟩, ⟨7, .mass, 1⟩]

/-- The same packet with source 7 reporting once. -/
def packetOnce : List (Report Probe Nat) :=
  [⟨1, .mass, 2⟩, ⟨7, .mass, 1⟩]

/-- Six rounds alternating track and bench. -/
def mainRounds : List (Round Nat Probe Nat) :=
  [⟨1, 8, track, packet⟩,
   ⟨0, 4, bench, []⟩,
   ⟨1, 12, track, [⟨7, .mass, 1⟩]⟩,
   ⟨0, 8, bench, []⟩,
   ⟨1, 4, track, []⟩,
   ⟨0, 12, bench, []⟩]

/-- Three bench rounds: `drag` is never legal, so rules that differ only in drag
are indistinguishable under the allowed probes. -/
def benchRounds : List (Round Nat Probe Nat) :=
  [⟨0, 4, bench, packetOnce⟩,
   ⟨0, 8, bench, []⟩,
   ⟨0, 12, bench, []⟩]

/-- Eight rounds for the unannounced switch. Two fresh sources report the new
mass in round 4, one round after the rule has changed. -/
def switchRounds : List (Round Nat Probe Nat) :=
  [⟨1, 8, track, packet⟩,
   ⟨0, 4, bench, []⟩,
   ⟨1, 12, track, []⟩,
   ⟨0, 8, bench, []⟩,
   ⟨1, 4, track, [⟨1, .mass, 4⟩, ⟨2, .mass, 4⟩]⟩,
   ⟨0, 12, bench, []⟩,
   ⟨1, 8, track, []⟩,
   ⟨0, 4, bench, []⟩]

/-- The hidden rule changes from (2, 0) to (4, 0) at round 3 without notice. -/
def switchRule (t : Nat) : Law :=
  if t < 3 then ⟨2, 0⟩ else ⟨4, 0⟩

def world (rounds : List (Round Nat Probe Nat)) (r : Law) : World Law Nat Probe Nat :=
  ⟨rounds, fun _ => r⟩

/-- The two-rule sub-family (2,0), (1,0): the rules differ in mass only. -/
def famPair : Fam Law Nat Nat Probe Nat :=
  { fam with rules := [⟨2, 0⟩, ⟨1, 0⟩] }

/-- `mainRounds` without its first round: five rounds that open on the bench,
where `mass` is legal. -/
def tailRounds : List (Round Nat Probe Nat) := mainRounds.drop 1

/-- The four rules for which `mainRounds` is within contract at `f = 1`. -/
def inContract : List Law := [⟨1, 0⟩, ⟨1, 1⟩, ⟨2, 0⟩, ⟨2, 1⟩]

/-! ### Needle fixture: the check bound `rules.length − 1` is attained

Four rules; probe `p` asks "is the rule `p`?". Each answer removes one rule. -/

def needleFam : Fam Nat Nat Nat Nat Nat where
  rules := [0, 1, 2, 3]
  act := fun r _ => r
  resp := fun r p => if r = p then 1 else 0
  ctxs := [0]

def needleRounds : List (Round Nat Nat Nat) :=
  [⟨0, 0, [1, 2, 3], []⟩, ⟨0, 0, [1, 2, 3], []⟩]

/-! ### Evaluation checks (not leaf proofs) -/

/-- The first packet removes the two mass-4 rules for free and keeps the
other four: one source counts once however often it repeats itself. -/
example : cands fam 1 ⟨[], packet⟩ = [⟨1, 0⟩, ⟨1, 1⟩, ⟨2, 0⟩, ⟨2, 1⟩] := by decide

/-- `ground` waits in the first round and acts, correctly, in the other five. -/
example :
    (run fam 5 5 (ground fam 1 5 5) (world mainRounds ⟨2, 0⟩)).map (·.decision)
      = [.wait, .act 2, .act 6, .act 4, .act 2, .act 6] := by decide

/-- It pays for `drag` on the track, for `mass` on the bench, and for nothing
after that. -/
example :
    (run fam 5 5 (ground fam 1 5 5) (world mainRounds ⟨2, 0⟩)).map (·.asked)
      = [[(.drag, 0)], [(.mass, 2)], [], [], [], []] := by decide

/-- The first move of the duplicate-blind comparator is the same purchase, but
it has already discarded the true rule. -/
example : candsBy (rawBad fam) fam 1 ⟨[], packet⟩ = [⟨1, 0⟩, ⟨1, 1⟩] := by decide

end F4HiddenRule.Inst
