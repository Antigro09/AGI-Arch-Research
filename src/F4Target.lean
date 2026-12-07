import Target

/-!
# F4 concrete target: decision-stable grounding with shared sensor faults

World is a finite catalog of decision contexts, not a raw observation. A public
packet contains an epoch, a goal, and groups of sensor readings sharing one
failure source. Missing data is not a vote. Every group containing any observed
mismatch counts once; jointly stale agreement can be wrong. No independence
assumptions. The caller registers provenance, aliases, and the legal query menu;
learning these or certifying catalog coverage is outside the Lean guarantee.

The policy enumerates compatible worlds, minimizes worst excess loss without a
check, then considers one priced check type, retried at most E+1 times. It buys
only if the worst reply-conditioned risk plus the worst retry charge strictly
improves the passive bound and the remaining episode budget covers the reserve.
Only successful checks reveal a modeled partition of the catalog, not the
hidden world by fiat. Actual spend (including erased attempts) is debited.
An oracle sees the world at the same decision opportunity. The horizon theorem
is for a stream of such opportunities, not a closed-loop planning theorem.

Proof strategy: B1 sound set membership; B2 certificate minimization; B3 checked
partition bounds; B4 retry accounting; B5 compose per-step correctness and
noninferiority; C1 sum with budget conservation; C2 indistinguishability;
C3 a concrete separation in which the paid reply changes the action.
-/

namespace F4Grounding

structure Model (W A S G : Type) where
  worlds : List W
  defaultAction : A
  actions : List A
  expected : W → Nat → Nat → S
  regret : W → G → A → Nat
  queryCount : Nat
  queryPrice : Fin queryCount → Nat
  replyCount : Nat
  reply : W → Fin queryCount → Fin (replyCount + 1)

structure Packet (S G : Type) where
  epoch : Nat
  goal : G
  /-- Each slot is one registered failure group; each reading carries its public
      sensor index. Missing values are inert, not an agreement or disagreement. -/
  groups : List (List (Nat × Option S))
  faultCap : Nat
  eraseCap : Nat
  /-- Public, context-specific legal query IDs. No implicit legal oracle. -/
  legalIds : List Nat

variable {W A S G : Type} [DecidableEq S]

def mismatch (m : Model W A S G) (epoch : Nat) (w : W)
    (rs : List (Nat × Option S)) : Bool :=
  rs.any fun (id, v) => match v with
    | none => false
    | some s => decide (s ≠ m.expected w epoch id)

def badGroups (m : Model W A S G) (p : Packet S G) (w : W) : Nat :=
  (p.groups.filter (mismatch m p.epoch w)).length

def candidates (m : Model W A S G) (p : Packet S G) : List W :=
  m.worlds.filter fun w => decide (badGroups m p w ≤ p.faultCap)

def actions (m : Model W A S G) : List A := m.defaultAction :: m.actions

def robustRisk (m : Model W A S G) (g : G) (ws : List W) (a : A) : Nat :=
  ws.foldl (fun c w => max c (m.regret w g a)) 0

def bestAction (m : Model W A S G) (g : G) (ws : List W) : A :=
  m.actions.foldl (fun a b =>
    if robustRisk m g ws b < robustRisk m g ws a then b else a) m.defaultAction

def passiveRisk (m : Model W A S G) (p : Packet S G) : Nat :=
  robustRisk m p.goal (candidates m p) (bestAction m p.goal (candidates m p))

def answerCell (m : Model W A S G) (ws : List W) (q : Fin m.queryCount)
    (r : Fin (m.replyCount + 1)) : List W :=
  ws.filter fun w => decide (m.reply w q = r)

def postRisk (m : Model W A S G) (p : Packet S G) (q : Fin m.queryCount) : Nat :=
  (List.ofFn fun r : Fin (m.replyCount + 1) =>
    let ws := answerCell m (candidates m p) q r
    robustRisk m p.goal ws (bestAction m p.goal ws)).foldl max 0

def reserve (m : Model W A S G) (p : Packet S G) (q : Fin m.queryCount) : Nat :=
  (p.eraseCap + 1) * m.queryPrice q

def legalQueries (m : Model W A S G) (p : Packet S G) : List (Fin m.queryCount) :=
  (List.ofFn fun q : Fin m.queryCount => q).filter fun q =>
    p.legalIds.contains q.val

def admissibleChecks (m : Model W A S G) (p : Packet S G) (budget : Nat) :
    List (Fin m.queryCount) :=
  (legalQueries m p).filter fun q => decide (reserve m p q ≤ budget)

def checkRisk (m : Model W A S G) (p : Packet S G) (q : Fin m.queryCount) : Nat :=
  reserve m p q + postRisk m p q

def offerRisk (m : Model W A S G) (p : Packet S G) : Option (Fin m.queryCount) → Nat
  | none => passiveRisk m p
  | some q => checkRisk m p q

def choose (m : Model W A S G) (p : Packet S G) (budget : Nat) :
    Option (Fin m.queryCount) :=
  (admissibleChecks m p budget).foldl (fun a q =>
    if checkRisk m p q < offerRisk m p a then some q else a) none

/-- Ordered availability flags for repetitions of one check type. The policy
    sees neither future availability nor reply values before purchase. -/
def firstDelivery : List Bool → Nat → Option Nat
  | _, 0 => none
  | [], _ + 1 => none
  | true :: _, _ + 1 => some 1
  | false :: xs, k + 1 => (firstDelivery xs k).map (· + 1)

/-- For each query, a prospective availability tape and the actual first
    delivered payload. A stale payload can be represented independently. -/
abbrev Channel {W A S G : Type} (m : Model W A S G) :=
  Fin m.queryCount → List Bool × Fin (m.replyCount + 1)

/-- A legal world/tape pair with at most E erasures before the first success
    for every registered check. Empty check menus are allowed. -/
def InContract (m : Model W A S G) (p : Packet S G) (w : W)
    (tape : Channel m) : Prop :=
  w ∈ m.worlds ∧ badGroups m p w ≤ p.faultCap ∧
    ∀ q ∈ legalQueries m p,
      true ∈ (tape q).1.take (p.eraseCap + 1) ∧ (tape q).2 = m.reply w q

structure Step (A : Type) where
  action : A
  attempts : Nat
  spend : Nat

def runStep (m : Model W A S G) (p : Packet S G) (budget : Nat)
    (tape : Channel m) : Step A :=
  let ws := candidates m p
  let fallback := bestAction m p.goal ws
  match choose m p budget with
  | none => ⟨fallback, 0, 0⟩
  | some q =>
    match firstDelivery (tape q).1 (p.eraseCap + 1) with
    | none =>
      let n := min (tape q).1.length (p.eraseCap + 1)
      ⟨fallback, n, n * m.queryPrice q⟩
    | some n => ⟨bestAction m p.goal (answerCell m ws q (tape q).2),
        n, n * m.queryPrice q⟩

abbrev Round (m : Model W A S G) := Packet S G × W × Channel m

/-- The second component is spend; the first is excess decision loss plus spend. -/
def runEpisode (m : Model W A S G) : Nat → List (Round m) → Nat × Nat
  | _, [] => (0, 0)
  | budget, (p, w, tape) :: xs =>
    let o := runStep m p budget tape
    let rest := runEpisode m (budget - o.spend) xs
    (m.regret w p.goal o.action + o.spend + rest.1, o.spend + rest.2)

/-- Audit-only *public* score. This is at the realized remaining budgets with
    no use of truth in the certificate at each step; budget debits are observed. -/
def episodeCertificate (m : Model W A S G) : Nat → List (Round m) → Nat
  | _, [] => 0
  | budget, (p, _, tape) :: xs =>
    let o := runStep m p budget tape
    offerRisk m p (choose m p budget) + episodeCertificate m (budget - o.spend) xs

def F4CandidateTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) (p : Packet S G) (w : W),
    w ∈ candidates m p ↔ w ∈ m.worlds ∧ badGroups m p w ≤ p.faultCap

def F4MinimaxActionTarget : Prop :=
  ∀ {W A S G : Type} (m : Model W A S G) g ws,
    bestAction m g ws ∈ actions m ∧
    (∀ w ∈ ws, m.regret w g (bestAction m g ws) ≤ robustRisk m g ws (bestAction m g ws)) ∧
    ∀ a ∈ actions m, robustRisk m g ws (bestAction m g ws) ≤ robustRisk m g ws a

def F4OfferTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) (p : Packet S G) b,
    (∀ q, choose m p b = some q →
      q ∈ legalQueries m p ∧ reserve m p q ≤ b ∧ checkRisk m p q < passiveRisk m p) ∧
    offerRisk m p (choose m p b) ≤ passiveRisk m p ∧
    ∀ q ∈ admissibleChecks m p b, offerRisk m p (choose m p b) ≤ checkRisk m p q

def F4ReplyCellTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) (p : Packet S G)
    (q : Fin m.queryCount) (w : W), w ∈ candidates m p →
    let ws := answerCell m (candidates m p) q (m.reply w q)
    w ∈ ws ∧ m.regret w p.goal (bestAction m p.goal ws) ≤ postRisk m p q

def F4DeliveryTarget : Prop :=
  ∀ tape fuel, (∀ n, firstDelivery tape fuel = some n → 1 ≤ n ∧ n ≤ fuel) ∧
    (true ∈ tape.take fuel → ∃ n, firstDelivery tape fuel = some n)

def F4StepTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) (p : Packet S G) b w tape,
    InContract m p w tape →
    let o := runStep m p b tape
    o.spend ≤ b ∧ o.attempts ≤ p.eraseCap + 1 ∧ o.action ∈ actions m ∧
    m.regret w p.goal o.action + o.spend ≤ offerRisk m p (choose m p b)

def F4EpisodeTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) b (rs : List (Round m)),
    (∀ r ∈ rs, InContract m r.1 r.2.1 r.2.2) →
    let (loss, spend) := runEpisode m b rs
    spend ≤ b ∧ loss ≤ episodeCertificate m b rs ∧
    episodeCertificate m b rs ≤ (rs.map fun r => passiveRisk m r.1).sum

/-- A single public packet is compatible with both latent worlds. This
    assumption specifies an ambiguity witness, not a property of the policy. -/
def F4PassiveLowerTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) (p : Packet S G)
    (u v : W) (gap : Nat),
    u ∈ candidates m p → v ∈ candidates m p →
    (∀ a ∈ actions m, gap ≤ m.regret u p.goal a ∨ gap ≤ m.regret v p.goal a) →
    ∀ policy : Packet S G → A, policy p ∈ actions m →
      ∃ w ∈ candidates m p, gap ≤ m.regret w p.goal (policy p)

/-- Concrete witness: world = lock state × independent nuisance. A camera
    plus its stale caption can agree while the lock differs. A local sensor
    reads the lock state only; it never returns the nuisance. -/
def doorModel : Model (Bool × Bool) Bool Bool Unit where
  worlds := [(false, false), (false, true), (true, false), (true, true)]
  defaultAction := false
  actions := [true]
  expected w _ id := if id < 2 then w.1 else w.2
  regret w _ a := if a = w.1 then 0 else 9
  queryCount := 1
  queryPrice _ := 2
  replyCount := 1
  reply w _ := if w.1 then 1 else 0

def aliasPacket : Packet Bool Unit :=
  ⟨0, (), [[(0, some false), (1, some false)], [(2, none)]], 1, 1, [0]⟩

def F4StrictWitnessTarget : Prop :=
  let m := doorModel
  let p := aliasPacket
  let tape (w : Bool × Bool) : Channel m := fun q => ([false, true], m.reply w q)
  (∀ w ∈ m.worlds, InContract m p w (tape w) ∧
    (runStep m p 4 (tape w)).action = w.1 ∧ (runStep m p 4 (tape w)).spend = 4) ∧
  passiveRisk m p = 9 ∧ offerRisk m p (choose m p 4) = 4 ∧
  (runStep m p 4 (tape (false, false))).action ≠
    (runStep m p 4 (tape (true, false))).action

/-- Resending the exact same report under the same registered failure group
    cannot spend more of the shared-fault budget. -/
def F4DuplicateTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) epoch w reading rs,
    mismatch m epoch w (reading :: reading :: rs) =
      mismatch m epoch w (reading :: rs)

/-- No promise on the sensor envelope or delivery tape is needed for safe
    accounting. This is the unit used to charge out-of-contract rounds. -/
def F4UnconditionalResourceTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) (p : Packet S G) b tape,
    let o := runStep m p b tape
    o.spend ≤ b ∧ o.attempts ≤ p.eraseCap + 1 ∧ o.action ∈ actions m

/-- Separate decision loss and sensing spend so an out-of-contract round
    cannot silently borrow the favorable decision certificate. -/
def runRegret (m : Model W A S G) : Nat → List (Round m) → Nat
  | _, [] => 0
  | b, (p, w, tape) :: xs =>
    let o := runStep m p b tape
    m.regret w p.goal o.action + runRegret m (b - o.spend) xs

def F4ViolationBoundTarget : Prop :=
  ∀ {W A S G : Type} [DecidableEq S] (m : Model W A S G) b (rs : List (Round m))
    (flag : Round m → Bool) L,
    (∀ r ∈ rs, flag r = false → InContract m r.1 r.2.1 r.2.2) →
    (∀ r ∈ rs, ∀ a ∈ actions m, m.regret r.2.1 r.1.goal a ≤ L) →
    let (loss, spend) := runEpisode m b rs
    spend ≤ b ∧ loss = runRegret m b rs + spend ∧
    loss ≤
      (rs.map fun r => if flag r then L else passiveRisk m r.1).sum + b

def F4FullModelTarget : Prop :=
  F4CandidateTarget ∧ F4MinimaxActionTarget ∧ F4OfferTarget ∧
  F4ReplyCellTarget ∧ F4DeliveryTarget ∧ F4StepTarget ∧ F4EpisodeTarget ∧
  F4PassiveLowerTarget ∧ F4StrictWitnessTarget ∧ F4DuplicateTarget ∧
  F4UnconditionalResourceTarget ∧ F4ViolationBoundTarget

end F4Grounding
