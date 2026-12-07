import F4Episode

/-! A proposed tree is public before a round begins. The verifier prices and
checks every branch, including stale-payload and erasure branches. Its risk
calculation keeps one compatible world fixed down a path and tracks the
original per-instrument guarantee of a first success in E+1 attempts. -/
namespace F4Grounding.Adaptive
open F4Grounding

inductive Tree (A Q R : Type) where
  | act (a : A)
  | ask (q : Q) (next : Option R → Tree A Q R)

variable {W A S G : Type} (m : Model W A S G)
abbrev Plan := Tree A (Fin m.queryCount) (Fin (m.replyCount + 1))
abbrev Credits := Fin m.queryCount → Option Nat

def update {α β : Type} [DecidableEq α] (f : α → β) (q : α) (v : β) : α → β :=
  fun k => if k = q then v else f k

def remaining : Option Nat → Option Nat := Option.map (· - 1)
def canErase (k : Option Nat) : Bool := k != some 0

def branches (n : Nat) : List (Option (Fin (n+1))) :=
  none :: List.ofFn some

theorem branch_mem (b : Option (Fin (n+1))) : b ∈ branches n := by
  cases b with
  | none => exact List.mem_cons_self
  | some v => exact List.mem_cons_of_mem _ (List.mem_ofFn.mpr ⟨v, rfl⟩)

variable [DecidableEq S] [DecidableEq A]
def safe (p : Packet S G) : Plan m → Nat → Nat → Bool
  | .act a, _, _ => (actions m).contains a
  | .ask q next, budget, fuel =>
    (legalQueries m p).contains q && decide (m.queryPrice q ≤ budget) && decide (0 < fuel) &&
    (branches m.replyCount).all (fun r => safe p (next r) (budget - m.queryPrice q) (fuel - 1))

def worldCost (p : Packet S G) (w : W) : Plan m → Credits m → Nat
  | .act a, _ => m.regret w p.goal a
  | .ask q next, credit =>
    let delivered := worldCost p w (next (some (m.reply w q))) (update credit q none)
    m.queryPrice q + if canErase (credit q) then
      max delivered (worldCost p w (next none) (update credit q (remaining (credit q))))
    else delivered

def treeRisk (p : Packet S G) (t : Plan m) : Nat :=
  (candidates m p).foldl (fun n w => max n (worldCost m p w t (fun _ => some p.eraseCap))) 0

def accepted (p : Packet S G) (budget : Nat) (t : Plan m) : Bool :=
  safe m p t budget (p.eraseCap + 1) && decide (treeRisk m p t ≤ offerRisk m p (choose m p budget))

def observed (tape : Channel m) (q : Fin m.queryCount) : Option (Fin (m.replyCount + 1)) :=
  if (tape q).1.headD false then some (tape q).2 else none

def consume (tape : Channel m) (q : Fin m.queryCount) : Channel m :=
  update tape q ((tape q).1.tail, (tape q).2)

/-- An explicit false is a paid erasure. The end of a finite tape supplies no
attempt: it follows the missing branch at zero charge, as in original runStep. -/
def charge (q : Fin m.queryCount) (flags : List Bool) (s : Step A) : Step A :=
  ⟨s.action, (if flags.isEmpty then 0 else 1) + s.attempts,
    (if flags.isEmpty then 0 else m.queryPrice q) + s.spend⟩

def execute : Plan m → Channel m → Step A
  | .act a, _ => ⟨a, 0, 0⟩
  | .ask q next, tape => charge m q (tape q).1 (execute (next (observed m tape q)) (consume m tape q))

/-- Explicit check log for auditing legality on arbitrary channels. -/
def queries : Plan m → Channel m → List (Fin m.queryCount)
  | .act _, _ => []
  | .ask q next, tape => q :: queries (next (observed m tape q)) (consume m tape q)

omit [DecidableEq S] in
theorem safe_sound (p : Packet S G) (t : Plan m) (b f : Nat) (tape : Channel m)
    (h : safe m p t b f = true) :
    (execute m t tape).spend ≤ b ∧ (execute m t tape).attempts ≤ f ∧
    (execute m t tape).action ∈ actions m ∧ ∀ q ∈ queries m t tape, q ∈ legalQueries m p := by
  induction t generalizing b f tape with
  | act a =>
    simp [safe] at h
    simp [execute, queries, h]
  | ask q next ih =>
    simp only [safe, Bool.and_eq_true, List.contains_iff_mem, decide_eq_true_eq, List.all_eq_true] at h
    let r := observed m tape q
    obtain ⟨hs, hn, ha, hq⟩ := ih r (b - m.queryPrice q) (f - 1) (consume m tape q)
      (h.2 r (branch_mem r))
    dsimp only [r] at hs hn
    have _ := h.1.1.2
    have _ := h.1.2
    change (if (tape q).1.isEmpty then 0 else m.queryPrice q) + _ ≤ b ∧
      (if (tape q).1.isEmpty then 0 else 1) + _ ≤ f ∧ _ ∈ actions m ∧ _
    refine ⟨by split <;> omega, by split <;> omega, ha, ?_⟩
    intro k hk
    rcases List.mem_cons.mp hk with rfl | hk
    · exact h.1.1.1
    · exact hq _ hk

/-- Remaining local delivery obligation. A successful first read discharges
this query's contract, even if later reads erase. -/
def Trusted (p : Packet S G) (w : W) (tape : Channel m) (credit : Credits m) : Prop :=
  ∀ q ∈ legalQueries m p, (tape q).2 = m.reply w q ∧
    ∀ k, credit q = some k → true ∈ (tape q).1.take (k+1)

private theorem erasure_peel (xs : List Bool) (h : xs.headD false = false)
    (ht : true ∈ xs.take (k+1)) : 0 < k ∧ true ∈ xs.tail.take k := by
  cases xs with
  | nil => simp at ht
  | cons x xs =>
    simp at h
    subst x
    simp at ht
    refine ⟨?_, ht⟩
    cases k with
    | zero => simp at ht
    | succ => omega

omit [DecidableEq S] [DecidableEq A] in
theorem advanced_trust (p : Packet S G) (w : W) (tape : Channel m) (credit : Credits m)
    (q : Fin m.queryCount) (legal : q ∈ legalQueries m p) (h : Trusted m p w tape credit) :
    let ready := (tape q).1.headD false
    ((ready = false) → canErase (credit q) = true) ∧
    Trusted m p w (consume m tape q) (update credit q (if ready then none else remaining (credit q))) := by
  dsimp only
  have current := h q legal
  constructor
  · intro hf
    cases hc : credit q with
    | none => rfl
    | some k =>
      have pos := (erasure_peel _ hf (current.2 k hc)).1
      cases k with
      | zero => omega
      | succ => rfl
  · intro j hj
    by_cases eq : j = q
    · subst j
      simp only [consume, update, ↓reduceIte]
      refine ⟨current.1, ?_⟩
      cases hf : (tape q).1.headD false with
      | true => simp
      | false =>
        simp only [Bool.false_eq_true, ↓reduceIte]
        cases hc : credit q with
        | none => simp [remaining]
        | some n =>
          obtain ⟨pos, ht⟩ := erasure_peel _ hf (current.2 n hc)
          cases n with
          | zero => omega
          | succ n => simpa [remaining] using ht
    · simpa [consume, update, eq] using h j hj

omit [DecidableEq S] in
theorem worldCost_sound (p : Packet S G) (w : W) (t : Plan m) (b f : Nat)
    (tape : Channel m) (credit : Credits m) (safeTree : safe m p t b f = true)
    (h : Trusted m p w tape credit) :
    m.regret w p.goal (execute m t tape).action + (execute m t tape).spend ≤ worldCost m p w t credit := by
  induction t generalizing b f tape credit with
  | act a => simp [execute, worldCost]
  | ask q next ih =>
    simp only [safe, Bool.and_eq_true, List.contains_iff_mem, decide_eq_true_eq, List.all_eq_true] at safeTree
    have legal := safeTree.1.1.1
    obtain ⟨allowed, ht⟩ := advanced_trust m p w tape credit q legal h
    cases hd : (tape q).1.headD false with
    | false =>
      have he := allowed hd
      simp only [hd, Bool.false_eq_true, ↓reduceIte] at ht
      have bound := ih none (b - m.queryPrice q) (f-1) (consume m tape q) _ (safeTree.2 _ (branch_mem _)) ht
      simp only [execute, charge, observed, hd, Bool.false_eq_true, ↓reduceIte, worldCost, he]
      split <;> omega
    | true =>
      have good := (h q legal).1
      simp only [hd, ↓reduceIte] at ht
      let r := some (m.reply w q)
      have bound := ih r (b - m.queryPrice q) (f-1) (consume m tape q) _ (safeTree.2 _ (branch_mem _)) ht
      simp only [execute, charge, observed, hd, ↓reduceIte, good, worldCost]
      dsimp only [r] at bound
      split <;> split <;> omega

/-- The public selector has no channel or world parameter. The fallback calls
the original executable definition directly. -/
def run (p : Packet S G) (b : Nat) (t : Plan m) (tape : Channel m) : Step A :=
  if accepted m p b t then execute m t tape else runStep m p b tape

theorem resources (p : Packet S G) (b : Nat) (t : Plan m) (tape : Channel m) :
    let o := run m p b t tape
    o.spend ≤ b ∧ o.attempts ≤ p.eraseCap+1 ∧ o.action ∈ actions m := by
  unfold run
  split
  next h =>
    simp only [accepted, Bool.and_eq_true, decide_eq_true_eq] at h
    obtain ⟨hs, hn, ha, _⟩ := safe_sound m p t b _ tape h.1
    exact ⟨hs, hn, ha⟩
  next => exact stepResources m p b tape

theorem certified (p : Packet S G) (b : Nat) (t : Plan m) (w : W) (tape : Channel m)
    (hc : InContract m p w tape) :
    let o := run m p b t tape
    m.regret w p.goal o.action + o.spend ≤ offerRisk m p (choose m p b) := by
  unfold run
  split
  next h =>
    simp only [accepted, Bool.and_eq_true, decide_eq_true_eq] at h
    obtain ⟨hs, hr⟩ := h
    have ht : Trusted m p w tape (fun _ => some p.eraseCap) := by
      intro q hq
      obtain ⟨delivered, payload⟩ := hc.2.2 q hq
      exact ⟨payload, by intro k hk; cases hk; exact delivered⟩
    have member := (candidateExact m p w).2 ⟨hc.1, hc.2.1⟩
    exact Nat.le_trans (worldCost_sound m p w t b _ tape _ hs ht)
      (Nat.le_trans ((maxFoldBounds (fun v => worldCost m p v t (fun _ => some p.eraseCap)) (candidates m p) 0).2 w member) hr)
  next => exact (stepCertified m p b w tape hc).2.2.2

/-- The original plan as a public wire tree for a channel servicing each paid
attempt. Erased attempts advance to the next retry. -/
def retries (q : Fin m.queryCount) (fallback : A) (after : Fin (m.replyCount+1) → A) :
    Nat → Plan m
  | 0 => .act fallback
  | k+1 => .ask q (fun r => match r with
    | none => retries q fallback after k
    | some v => .act (after v))

def legacy (p : Packet S G) (b : Nat) : Plan m :=
  let ws := candidates m p
  let fallback := bestAction m p.goal ws
  match choose m p b with
  | none => .act fallback
  | some q => retries m q fallback (fun r => bestAction m p.goal (answerCell m ws q r)) (p.eraseCap+1)

/- All queries in the selected public program are legal even if the sensor or
delivery contract fails. -/
omit [DecidableEq S] [DecidableEq A] in
theorem retry_queries (q : Fin m.queryCount) (a : A) (after) (f : Nat) (tape : Channel m) :
    ∀ j ∈ queries m (retries m q a after f) tape, j = q := by
  induction f generalizing tape with
  | zero => simp [retries, queries]
  | succ f ih =>
    intro j hj
    rcases List.mem_cons.mp hj with rfl | hj
    · rfl
    · cases h : observed m tape q with
      | none => exact ih (consume m tape q) j (by simpa [h] using hj)
      | some r => simp [h, queries] at hj

/- Exact accounting/public action of retries, even with a truncated tape. -/
omit [DecidableEq S] [DecidableEq A] in
theorem retry_execution (q : Fin m.queryCount) (a : A) (after) (f : Nat) (tape : Channel m) :
    execute m (retries m q a after f) tape =
      match firstDelivery (tape q).1 f with
      | none => ⟨a, min (tape q).1.length f, min (tape q).1.length f * m.queryPrice q⟩
      | some k => ⟨after (tape q).2, k, k * m.queryPrice q⟩ := by
  induction f generalizing tape with
  | zero => simp [retries, execute, firstDelivery]
  | succ f ih =>
    have sub := ih (consume m tape q)
    simp only [consume, update, ↓reduceIte] at sub
    cases hs : (tape q).1 with
    | nil =>
      have fd : firstDelivery [] f = none := by cases f <;> rfl
      have st : execute m (retries m q a after f) (consume m tape q) = ⟨a, 0, 0⟩ := by
        simpa [consume, update, hs, fd] using sub
      simp [retries, execute, observed, charge, hs, firstDelivery, st]
    | cons flag xs =>
      cases flag with
      | true => simp [retries, execute, observed, charge, hs, firstDelivery]
      | false =>
        have sub' := ih (consume m tape q)
        simp only [consume, update, ↓reduceIte, hs, List.tail_cons] at sub'
        cases hd : firstDelivery xs f with
        | none =>
          simp [retries, execute, observed, hs, charge, firstDelivery, hd, consume,
            sub', Nat.succ_mul, Nat.add_comm]
        | some k =>
          simp [retries, execute, observed, hs, charge, firstDelivery, hd, consume,
            sub', Nat.succ_mul, Nat.add_comm]

omit [DecidableEq A] in
theorem legacy_exact (p : Packet S G) (b : Nat) (tape : Channel m) :
    execute m (legacy m p b) tape = runStep m p b tape := by
  cases h : choose m p b with
  | none => simp [legacy, runStep, h, execute]
  | some q =>
    have eq := retry_execution m q (bestAction m p.goal (candidates m p))
      (fun r => bestAction m p.goal (answerCell m (candidates m p) q r)) (p.eraseCap+1) tape
    cases hd : firstDelivery (tape q).1 (p.eraseCap+1) <;>
      simpa [legacy, runStep, h, hd] using eq

/-- Exactly the public branch program serialized by the native adapter. -/
def selected (p : Packet S G) (b : Nat) (t : Plan m) : Plan m :=
  if accepted m p b t then t else legacy m p b

theorem selected_exact (p : Packet S G) (b : Nat) (t : Plan m) (tape : Channel m) :
    execute m (selected m p b t) tape = run m p b t tape := by
  unfold selected run
  split <;> first | rfl | exact legacy_exact m p b tape

theorem legal_audit (p : Packet S G) (b : Nat) (t : Plan m) (tape : Channel m) :
    ∀ q ∈ queries m (selected m p b t) tape, q ∈ legalQueries m p := by
  unfold selected
  split
  next h =>
    simp only [accepted, Bool.and_eq_true, decide_eq_true_eq] at h
    exact (safe_sound m p t b _ tape h.1).2.2.2
  next =>
    cases h : choose m p b with
    | none => simp [legacy, h, queries]
    | some q =>
      intro j hj
      have eq := retry_queries m q _ _ _ tape j (by simpa [legacy, h] using hj)
      exact eq ▸ ((offerOptimal m p b).1 q h).1

/-- A round may use a new public world/loss/price table. The proposal is a
function of the realized remaining budget. It is committed before delivery. -/
structure Opportunity (W A S G : Type) where
  model : Model W A S G
  packet : Packet S G
  world : W
  tape : Channel model
  propose : Nat → Plan model

namespace Opportunity
variable (r : Opportunity W A S G)

def go (b : Nat) := run r.model r.packet b (r.propose b) r.tape
def debit (b : Nat) := (r.go b).spend
def regret (b : Nat) := r.model.regret r.world r.packet.goal (r.go b).action
def certificate (b : Nat) := offerRisk r.model r.packet (choose r.model r.packet b)
def passive := passiveRisk r.model r.packet
def contract := InContract r.model r.packet r.world r.tape
def capped (L : Nat) := ∀ a ∈ actions r.model, r.model.regret r.world r.packet.goal a ≤ L

theorem funded (b : Nat) : r.debit b ≤ b :=
  (resources r.model r.packet b (r.propose b) r.tape).1
theorem bounded (b : Nat) (h : r.contract) : r.regret b + r.debit b ≤ r.certificate b :=
  certified r.model r.packet b (r.propose b) r.world r.tape h
omit [DecidableEq A] in
theorem noninferior (b : Nat) : r.certificate b ≤ r.passive :=
  (offerOptimal r.model r.packet b).2.1
theorem capped_go (b L : Nat) (h : r.capped L) : r.regret b ≤ L :=
  h _ (resources r.model r.packet b (r.propose b) r.tape).2.2
end Opportunity

structure Totals where
  loss : Nat
  spend : Nat
  regret : Nat
  certificate : Nat

def episode : Nat → List (Opportunity W A S G) → Totals
  | _, [] => ⟨0, 0, 0, 0⟩
  | b, r :: rs =>
    let t := episode (b - r.debit b) rs
    ⟨r.regret b + r.debit b + t.loss, r.debit b + t.spend, r.regret b + t.regret,
      r.certificate b + t.certificate⟩

theorem episode_certified (b : Nat) (rs : List (Opportunity W A S G))
    (h : ∀ r ∈ rs, r.contract) :
    let t := episode b rs
    t.spend ≤ b ∧ t.loss ≤ t.certificate ∧ t.certificate ≤ (rs.map Opportunity.passive).sum := by
  induction rs generalizing b with
  | nil => simp [episode]
  | cons r rs ih =>
    have hs := r.funded b
    have hc := r.bounded b (h r List.mem_cons_self)
    have hp := r.noninferior b
    obtain ⟨ts, tc, tp⟩ := ih (b-r.debit b) (fun x hx => h x (List.mem_cons_of_mem _ hx))
    simp only [episode, List.map_cons, List.sum_cons] at *
    exact ⟨by omega, by omega, by omega⟩

theorem mixed_episode (b : Nat) (rs : List (Opportunity W A S G))
    (flag : Opportunity W A S G → Bool) (L : Nat)
    (h : ∀ r ∈ rs, flag r = false → r.contract) (cap : ∀ r ∈ rs, r.capped L) :
    let t := episode b rs
    t.spend ≤ b ∧ t.loss = t.regret + t.spend ∧
      t.loss ≤ (rs.map (fun r => if flag r then L else r.passive)).sum + b := by
  induction rs generalizing b with
  | nil => simp [episode]
  | cons r rs ih =>
    have hs := r.funded b
    have hr : r.regret b ≤ (if flag r then L else r.passive) := by
      cases hf : flag r with
      | true => exact r.capped_go b L (cap _ List.mem_cons_self)
      | false =>
        have hc := r.bounded b (h r List.mem_cons_self hf)
        have hp := r.noninferior b
        simp
        omega
    obtain ⟨ts, td, tc⟩ := ih (b-r.debit b)
      (fun x hx => h x (List.mem_cons_of_mem _ hx))
      (fun x hx => cap x (List.mem_cons_of_mem _ hx))
    simp only [episode, List.map_cons, List.sum_cons] at *
    exact ⟨by omega, by omega, by omega⟩

/-- First check splits low/high pairs for free. On the low pair, resolving a
four-unit ambiguity can be worth one paid check within the eight-unit original
certificate. On the high pair the proposal stops. -/
def switchModel : Model Nat Nat Nat Unit where
  worlds := [0,1,2,3]
  defaultAction := 0
  actions := [1,2,3]
  expected _ _ _ := 0
  regret w _ a := if w = a then 0 else if w/2 != a/2 then 12 else if w < 2 then 4 else 8
  queryCount := 2
  queryPrice q := q.val
  replyCount := 1
  reply w q := if q.val = 0 then (if w < 2 then 0 else 1) else (if w % 2 = 0 then 0 else 1)

def switchPacket : Packet Nat Unit := ⟨0, (), [], 0, 1, [0,1]⟩

def switchTree : Plan switchModel :=
  let originalReply := fun r : Option (Fin 2) => Tree.act (if r = some 1 then 2 else 0)
  .ask (0 : Fin 2) (fun r => match r with
    | none => .ask (0 : Fin 2) originalReply
    | some v => if v = 0 then
        .ask (1 : Fin 2) (fun s => .act (if s = some 1 then 1 else 0))
      else .act 2)

def switchTape : Channel switchModel := fun q => ([true,true], switchModel.reply 1 q)

theorem switch_witness :
    accepted switchModel switchPacket 1 switchTree = true ∧
    treeRisk switchModel switchPacket switchTree = 8 ∧
    offerRisk switchModel switchPacket (choose switchModel switchPacket 1) = 8 ∧
    (queries switchModel (selected switchModel switchPacket 1 switchTree) switchTape).map Fin.val = [0,1] ∧
    (run switchModel switchPacket 1 switchTree switchTape).spend = 1 ∧
    (run switchModel switchPacket 1 switchTree switchTape).action = 1 ∧
    (runStep switchModel switchPacket 1 switchTape).action = 0 ∧
    switchModel.regret 1 () 1 + 1 < switchModel.regret 1 () 0 := by decide

def prepend (tape : Channel m) (q : Fin m.queryCount) (v : Bool) : Channel m :=
  update tape q (v :: (tape q).1, (tape q).2)

omit [DecidableEq S] [DecidableEq A] in
theorem consume_prepend (tape : Channel m) (q : Fin m.queryCount) (v : Bool) :
    consume m (prepend m tape q v) q = tape := by
  funext k
  by_cases h : k = q <;> simp [consume, prepend, update, h]

omit [DecidableEq S] [DecidableEq A] in
theorem prepend_trust (p : Packet S G) (w : W) (tape : Channel m) (credit : Credits m)
    (q : Fin m.queryCount) (v : Bool) (allowed : v = false → canErase (credit q) = true)
    (ht : Trusted m p w tape (update credit q (if v then none else remaining (credit q)))) :
    Trusted m p w (prepend m tape q v) credit := by
  intro j hj
  have sub := ht j hj
  by_cases eq : j = q
  · subst j
    simp only [prepend, update, ↓reduceIte]
    refine ⟨sub.1, ?_⟩
    intro k hk
    cases v with
    | true => simp
    | false =>
      have positive := allowed rfl
      cases k with
      | zero => simp [canErase, hk] at positive
      | succ k =>
        have tail := sub.2 k (by simp [update, remaining, hk])
        simp [tail]
  · simpa [prepend, update, eq] using sub

/- The per-world score is *attained*, not an independent maximization of
price and regret. The construction prepends the maximizing observation on the
chosen instrument only. The resulting finite tapes satisfy the original local
availability requirement, allowing repeats or switches along the tree. -/
omit [DecidableEq S] in
theorem worldCost_attained (p : Packet S G) (w : W) (t : Plan m) (b f : Nat)
    (credit : Credits m) (h : safe m p t b f = true) :
    ∃ tape, Trusted m p w tape credit ∧
      m.regret w p.goal (execute m t tape).action + (execute m t tape).spend = worldCost m p w t credit := by
  induction t generalizing b f credit with
  | act a =>
    refine ⟨fun q => ([true], m.reply w q), ?_, by simp [execute, worldCost]⟩
    intro q hq
    exact ⟨rfl, by intro k hk; simp⟩
  | ask q next ih =>
    simp only [safe, Bool.and_eq_true, List.contains_iff_mem, decide_eq_true_eq, List.all_eq_true] at h
    let branch := fun (v : Bool) => if v then some (m.reply w q) else none
    let stepCredit := fun (v : Bool) => update credit q (if v then none else remaining (credit q))
    let value := fun v => worldCost m p w (next (branch v)) (stepCredit v)
    have make (v : Bool) (allowed : v = false → canErase (credit q) = true) :
        ∃ tape, Trusted m p w tape credit ∧
          m.regret w p.goal (execute m (.ask q next) tape).action +
            (execute m (.ask q next) tape).spend = m.queryPrice q + value v := by
      obtain ⟨suffix, good, bound⟩ := ih (branch v) (b - m.queryPrice q) (f-1) (stepCredit v)
        (h.2 _ (branch_mem _))
      refine ⟨prepend m suffix q v, prepend_trust m p w suffix credit q v allowed good, ?_⟩
      have honest := (good q h.1.1.1).1
      have obs : observed m (prepend m suffix q v) q = branch v := by
        simp [observed, prepend, update, branch, honest]
      simp only [execute, charge, obs, consume_prepend]
      simp only [prepend, update, ↓reduceIte, List.isEmpty_cons, Bool.false_eq_true] 
      change _ = m.queryPrice q + worldCost m p w (next (branch v)) (stepCredit v)
      omega
    cases er : canErase (credit q) with
    | false => simpa [worldCost, er, value, branch, stepCredit] using
        (make true (by simp))
    | true =>
      by_cases cmp : value false ≤ value true
      · have mx := Nat.max_eq_left cmp
        simpa [worldCost, er, value, branch, stepCredit] using
          (show ∃ tape, Trusted m p w tape credit ∧
            m.regret w p.goal (execute m (.ask q next) tape).action + (execute m (.ask q next) tape).spend =
              m.queryPrice q + max (value true) (value false) from by rw [mx]; exact make true (by simp))
      · have mx := Nat.max_eq_right (Nat.le_of_lt (Nat.lt_of_not_ge cmp))
        simpa [worldCost, er, value, branch, stepCredit] using
          (show ∃ tape, Trusted m p w tape credit ∧
            m.regret w p.goal (execute m (.ask q next) tape).action + (execute m (.ask q next) tape).spend =
              m.queryPrice q + max (value true) (value false) from by rw [mx]; exact make false (by simp [er]))

private theorem fold_upper {α : Type} (cost : α → Nat) (xs : List α) (L acc : Nat)
    (start : acc ≤ L) (bound : ∀ x ∈ xs, cost x ≤ L) :
    xs.foldl (fun z x => max z (cost x)) acc ≤ L := by
  induction xs generalizing acc with
  | nil => exact start
  | cons x xs ih =>
    exact ih (max acc (cost x)) (Nat.max_le.mpr ⟨start, bound _ List.mem_cons_self⟩)
      (fun y hy => bound _ (List.mem_cons_of_mem _ hy))

/-- Exact public risk: the original contract admits precisely the worst-case
value tested by the verifier. Empty compatible sets use the natural zero. -/
theorem exact_risk (p : Packet S G) (t : Plan m) (b f L : Nat) (safeTree : safe m p t b f = true) :
    treeRisk m p t ≤ L ↔
    ∀ w tape, InContract m p w tape →
      m.regret w p.goal (execute m t tape).action + (execute m t tape).spend ≤ L := by
  constructor
  · intro hr w tape hc
    have good : Trusted m p w tape (fun _ => some p.eraseCap) := by
      intro q hq
      obtain ⟨delivered, correct⟩ := hc.2.2 q hq
      exact ⟨correct, by intro k hk; cases hk; exact delivered⟩
    have mem := (candidateExact m p w).2 ⟨hc.1, hc.2.1⟩
    have dom := (maxFoldBounds (fun v => worldCost m p v t (fun _ => some p.eraseCap))
      (candidates m p) 0).2 w mem
    exact Nat.le_trans (worldCost_sound m p w t b f tape _ safeTree good) (Nat.le_trans dom hr)
  · intro universal
    apply fold_upper _ _ _ _ (Nat.zero_le _)
    intro w hw
    have member := (candidateExact m p w).1 hw
    obtain ⟨tape, valid, eq⟩ := worldCost_attained m p w t b f (fun _ => some p.eraseCap) safeTree
    have hc : InContract m p w tape := by
      refine ⟨member.1, member.2, ?_⟩
      intro q hq
      exact ⟨(valid q hq).2 _ rfl, (valid q hq).1⟩
    rw [← eq]
    exact universal w tape hc

/-- Root statement is about the actual selected public program. -/
theorem method_verified (p : Packet S G) (b : Nat) (proposed : Plan m) (w : W) (tape : Channel m) :
    let t := selected m p b proposed
    let o := execute m t tape
    (∀ q ∈ queries m t tape, q ∈ legalQueries m p) ∧
    o.spend ≤ b ∧ o.attempts ≤ p.eraseCap+1 ∧ o.action ∈ actions m ∧
    (InContract m p w tape → m.regret w p.goal o.action + o.spend ≤ offerRisk m p (choose m p b)) ∧
    offerRisk m p (choose m p b) ≤ passiveRisk m p := by
  dsimp only
  rw [selected_exact]
  obtain ⟨paid, attempts, action⟩ := resources m p b proposed tape
  exact ⟨legal_audit m p b proposed tape, paid, attempts, action,
    certified m p b proposed w tape, (offerOptimal m p b).2.1⟩

end F4Grounding.Adaptive
