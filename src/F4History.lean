import F4Tree
import Lean.Data.Json

namespace F4Grounding.History
open F4Grounding Adaptive

abbrev World := Fin 8
def catalog : List World := List.ofFn id
theorem in_catalog (w : World) : w ∈ catalog := List.mem_ofFn.mpr ⟨w,rfl⟩

inductive Family where | fork | compound | inspection deriving DecidableEq
inductive Rule where | familiar | inversion | doubleInversion | crossLock | crossKey deriving DecidableEq

def bit (w : World) (i : Nat) : Bool := w.val.testBit i
def contact (w : World) (q : Nat) : Nat := if q < 3 then (bit w q).toNat else 1
def strike (r : Rule) (w : World) : Bool := match r with
  | .familiar => bit w 0
  | .inversion | .doubleInversion => !(bit w 0)
  | .crossLock | .crossKey => xor (bit w 0) (bit w 1)
def keyForRule (r : Rule) (w : World) : Bool := match r with
  | .crossKey | .doubleInversion => !(bit w 2)
  | _ => bit w 2

def moved (f : Family) (r : Rule) (a : Nat) (w : World) : Bool :=
  let x := strike r w
  let y := bit w 1
  let k := keyForRule r w
  match f, a with
  | .fork, 1 => !x
  | .fork, 2 => !y || k
  | .fork, 3 => true
  | .compound, 1 => !x || k
  | .compound, 2 => !y && (x || k)
  | .compound, 3 => !y || !k
  | .inspection, 1 => !x && !k
  | .inspection, 2 => !y
  | .inspection, 3 => (x == y) || k
  | _, _ => false

def carry (f : Family) (a : Nat) (w : World) : Bool :=
  bit w 2 && !(decide (f = .compound) && decide (a = 1) && bit w 0)

def pack (x y k : Bool) : World :=
  ⟨x.toNat + 2 * y.toNat + 4 * k.toNat, by cases x <;> cases y <;> cases k <;> decide⟩

@[simp] theorem pack_key (x y k : Bool) : bit (pack x y k) 2 = k := by
  cases x <;> cases y <;> cases k <;> decide

/-- Hidden inputs are the two locks at the arrived station and the presence of
an adjacent dispenser. The recorded movement signal is public after acting. -/
def arrive (f : Family) (r : Rule) (a : Nat) (w : World) (x y refill : Bool) : World :=
  if moved f r a w then pack x y (carry f a w || refill) else w

def possible (f : Family) (r : Rule) (a : Nat) (didMove : Bool) (w v : World) : Bool :=
  (moved f r a w == didMove) &&
    (if didMove then !carry f a w || bit v 2 else decide (w = v))

theorem movement_sound (f : Family) (r : Rule) (a : Nat) (w : World) (x y refill : Bool) :
    possible f r a (moved f r a w) w (arrive f r a w x y refill) = true := by
  cases h : moved f r a w <;> simp [possible, arrive, h]
  cases carry f a w <;> simp

abbrev Reading := Nat × Option Nat

def consistent (w : World) (rs : List Reading) : Bool := rs.all fun (q,answer) =>
  match answer with
  | none => true
  | some value => decide (contact w q = value)

def Honest (w : World) (rs : List Reading) : Prop :=
  ∀ q v, (q,some v) ∈ rs → contact w q = v

theorem consistent_of_honest {w : World} {rs : List Reading} (ok : Honest w rs) :
    consistent w rs = true := by
  apply List.all_eq_true.mpr
  intro ⟨q, answer⟩ mem
  cases answer with
  | none => rfl
  | some v => exact decide_eq_true (ok q v mem)

structure Observation where
  family : Family
  rule : Rule
  action : Nat
  displacement : Bool
  receipts : List Reading

/-- The previous set already includes the then-current fault-group filtering.
The fresh packet contributes only its independently recomputed candidates. -/
def updateSupport (prev : List World) (o : Observation) (current : List World) : List World :=
  catalog.filter fun v => current.contains v && prev.any fun w =>
    consistent w o.receipts && possible o.family o.rule o.action o.displacement w v

theorem update_subset (prev) (o) (current) : ∀ v ∈ updateSupport prev o current, v ∈ current := by
  intro v hv
  exact List.contains_iff_mem.mp (Bool.and_eq_true_iff.mp (List.mem_filter.mp hv).2).1

theorem update_sound {w : World} {prev current : List World} (o : Observation)
    (x y refill : Bool) (old : w ∈ prev) (paid : Honest w o.receipts)
    (disp : o.displacement = moved o.family o.rule o.action w)
    (newPacket : arrive o.family o.rule o.action w x y refill ∈ current) :
    arrive o.family o.rule o.action w x y refill ∈ updateSupport prev o current := by
  apply List.mem_filter.mpr
  refine ⟨in_catalog _, Bool.and_eq_true_iff.mpr ⟨List.contains_iff_mem.mpr newPacket, ?_⟩⟩
  exact List.any_eq_true.mpr ⟨w, old, Bool.and_eq_true_iff.mpr ⟨consistent_of_honest paid,
    disp ▸ movement_sound _ _ _ _ _ _ _⟩⟩

/-- The receipt projection is public. Only a paid answer to an actually
visited query can enter the nonempty-payload branch. -/
def receipts {W A S G} (m : Model W A S G) : Plan m → Channel m → List Reading
  | .act _, _ => []
  | .ask q next, tape =>
    let answer := observed m tape q
    (q.val, answer.map Fin.val) :: receipts m (next answer) (consume m tape q)

theorem honest_receipts {W A S G} (m : Model W A S G) (i : W) (w : World)
    (t : Plan m) (tape : Channel m) (menu : List (Fin m.queryCount))
    (legal : ∀ q ∈ queries m t tape, q ∈ menu)
    (good : ∀ q ∈ menu, (tape q).2 = m.reply i q)
    (physical : ∀ q ∈ menu, (m.reply i q).val = contact w q.val) :
    Honest w (receipts m t tape) := by
  induction t generalizing tape with
  | act a => simp [receipts, Honest]
  | ask q next ih =>
    have hq := legal q List.mem_cons_self
    intro k v hv
    rcases List.mem_cons.mp hv with head | tail
    · cases h : (tape q).1.headD false with
      | false =>
        simp only [observed, h, Bool.false_eq_true, ↓reduceIte, Option.map_none, Prod.mk.injEq] at head
        cases head.2
      | true =>
        simp only [observed, h, ↓reduceIte, Option.map_some, Prod.mk.injEq, Option.some.injEq] at head
        obtain ⟨rfl,rfl⟩ := head
        rw [good _ hq, physical _ hq]
    · apply ih (observed m tape q) (consume m tape q)
          (fun j hj => legal j (List.mem_cons_of_mem _ hj)) _ k v tail
      intro j hj
      by_cases same : j = q
      · subst j
        simpa [consume, Adaptive.update] using good q hj
      · simpa [consume, Adaptive.update, same] using good j hj

variable {A S G : Type} [DecidableEq S]
def restrict (m : Model World A S G) (ws : List World) : Model World A S G := { m with worlds := ws }

private theorem max_upper {α : Type} (f : α → Nat) (xs : List α) (acc L : Nat)
    (base : acc ≤ L) (bound : ∀ x ∈ xs, f x ≤ L) :
    xs.foldl (fun z x => max z (f x)) acc ≤ L := by
  induction xs generalizing acc with
  | nil => exact base
  | cons x xs ih =>
    exact ih _ (Nat.max_le.mpr ⟨base,bound _ List.mem_cons_self⟩)
      (fun y hy => bound _ (List.mem_cons_of_mem _ hy))

omit [DecidableEq S] in
private theorem minimax_subset (m : Model World A S G) (g : G) (a b : List World)
    (h : ∀ w ∈ a, w ∈ b) :
    robustRisk m g a (bestAction m g a) ≤ robustRisk m g b (bestAction m g b) := by
  apply Nat.le_trans ((minimaxAction m g a).2.2 _ (minimaxAction m g b).1)
  exact max_upper _ a 0 _ (Nat.zero_le _) (fun w hw => (minimaxAction m g b).2.1 _ (h w hw))

theorem restricted_candidates (m : Model World A S G) (ws : List World) (p : Packet S G)
    (sub : ∀ w ∈ ws, w ∈ m.worlds) :
    ∀ w ∈ candidates (restrict m ws) p, w ∈ candidates m p := by
  intro w hw
  obtain ⟨hm,hb⟩ := (candidateExact (restrict m ws) p w).1 hw
  exact (candidateExact m p w).2 ⟨sub _ hm,hb⟩

theorem restricted_offer (m : Model World A S G) (ws : List World) (p : Packet S G)
    (b : Nat) (sub : ∀ w ∈ ws, w ∈ m.worlds) :
    offerRisk (restrict m ws) p (choose (restrict m ws) p b) ≤ offerRisk m p (choose m p b) := by
  have included := restricted_candidates m ws p sub
  generalize chosen : choose m p b = c
  cases c with
  | none =>
    exact Nat.le_trans (offerOptimal (restrict m ws) p b).2.1
      (minimax_subset m p.goal _ _ included)
  | some q =>
    have admiss := (offerOptimal m p b).1 _ chosen
    have ha : q ∈ admissibleChecks (restrict m ws) p b :=
      List.mem_filter.mpr ⟨admiss.1,decide_eq_true admiss.2.1⟩
    apply Nat.le_trans ((offerOptimal (restrict m ws) p b).2.2 q ha)
    apply Nat.add_le_add_left
    unfold postRisk
    apply max_upper (fun n : Nat => n) _ 0 _ (Nat.zero_le _)
    intro n hn
    obtain ⟨r,rfl⟩ := List.mem_ofFn.mp hn
    apply Nat.le_trans (minimax_subset m p.goal _ _ (fun w hw => List.mem_filter.mpr
        ⟨included _ (List.mem_filter.mp hw).1,(List.mem_filter.mp hw).2⟩))
    exact (maxFoldBounds id _ 0).2 _ (List.mem_ofFn.mpr ⟨r,rfl⟩)

open Lean in
structure Request where
  prior : List Nat
  receipts : List Reading
  family : String
  rule : String
  action : Nat
  moved : Bool
  current : List Nat
  deriving FromJson

def readFamily : String → Except String Family
  | "fork" => pure .fork | "compound" => pure .compound | "inspection" => pure .inspection
  | _ => .error "invalid family"
def readRule : String → Except String Rule
  | "familiar" => pure .familiar | "changed" => pure .inversion | "double" => pure .doubleInversion
  | "cross_lock" => pure .crossLock | "cross_lock_key_reversal" => pure .crossKey
  | _ => .error "invalid rule"
def readWorld (x : Nat) : Except String World :=
  if h : x < 8 then pure ⟨x,h⟩ else .error "world outside public catalog"

open Lean in
def evaluate (j : Json) : Except String Json := do
  let keys := ["family","rule","action","moved","prior","receipts","current"]
  if (← j.getObj?).toList.any (fun (k,_) => !keys.contains k) then throw "unknown public field"
  let x : Request ← fromJson? j
  if x.action > 3 || x.receipts.any (fun (q,r) => q > 3 || r.any (· > 1)) then
    throw "invalid action, contact or payload"
  let o : Observation := ⟨← readFamily x.family, ← readRule x.rule, x.action, x.moved, x.receipts⟩
  let ws := updateSupport (← x.prior.mapM readWorld) o (← x.current.mapM readWorld)
  return Json.mkObj [("support", toJson (ws.map Fin.val))]

structure Frame (A S G : Type) where
  observation : Observation
  model : Model World A S G
  packet : Packet S G

structure Latent where
  firstLock : Bool
  secondLock : Bool
  dispenser : Bool

structure Monitor where
  raw : List World
  saved : List World

def advance (h : Monitor) (frame : Frame A S G) : Monitor :=
  let current := candidates frame.model frame.packet
  let ws := updateSupport h.saved frame.observation current
  ⟨ws, if ws.isEmpty then current else ws⟩

def scan (initial : Monitor) (fs : List (Frame A S G)) : Monitor :=
  fs.foldl advance initial

/-- The trace premise states physical observations and catalog/sensor validity
at each tick. It does not presuppose membership in the inferred sets. -/
def PhysicalTrace (w : World) : List (Frame A S G) → List Latent → World → Prop
  | [], [], final => final = w
  | fr :: fs, z :: zs, final =>
    let o := fr.observation
    let next := arrive o.family o.rule o.action w z.firstLock z.secondLock z.dispenser
    o.displacement = moved o.family o.rule o.action w ∧ Honest w o.receipts ∧
      next ∈ fr.model.worlds ∧ badGroups fr.model fr.packet next ≤ fr.packet.faultCap ∧
      PhysicalTrace next fs zs final
  | _, _, _ => False

theorem trace_sound (fs : List (Frame A S G)) (initial : Monitor) (w final : World)
    (zs : List Latent) (start : w ∈ initial.raw ∧ w ∈ initial.saved)
    (actual : PhysicalTrace w fs zs final) :
    final ∈ (scan initial fs).raw ∧ final ∈ (scan initial fs).saved := by
  induction fs generalizing zs initial w with
  | nil =>
    cases zs with
    | nil => exact actual ▸ start
    | cons => contradiction
  | cons fr fs ih =>
    cases zs with
    | nil => contradiction
    | cons z zs =>
      obtain ⟨movement, receiptsOK, worldMem, senseOK, later⟩ := actual
      have belongs := update_sound fr.observation z.firstLock z.secondLock z.dispenser start.2 receiptsOK
        movement ((candidateExact fr.model fr.packet _).2 ⟨worldMem,senseOK⟩)
      have present : (advance initial fr).raw.isEmpty = false := by
        apply List.isEmpty_eq_false_iff.mpr
        exact List.ne_nil_of_mem belongs
      apply ih (advance initial fr) _ zs ⟨belongs, ?_⟩ later
      change (updateSupport initial.saved fr.observation (candidates fr.model fr.packet)).isEmpty = false at present
      simpa only [advance, present, Bool.false_eq_true, ↓reduceIte] using belongs

/-- The current packet is rechecked even for externally supplied history. -/
def active (m : Model World A S G) (p : Packet S G) (h : Monitor) : List World :=
  h.raw.filter (candidates m p).contains

theorem active_subset (m : Model World A S G) (p : Packet S G) (h : Monitor) :
    ∀ w ∈ active m p h, w ∈ m.worlds := by
  intro w hw
  exact ((candidateExact m p w).1 (List.contains_iff_mem.mp (List.mem_filter.mp hw).2)).1

variable [DecidableEq A]

/-- The empty branch uses the unmodified original retry method. -/
def solve (m : Model World A S G) (p : Packet S G) (ws : List World) (b : Nat)
    (t : Plan m) (tape : Channel m) : Step A :=
  if ws.isEmpty then runStep m p b tape else run (restrict m ws) p b t tape

def checks (m : Model World A S G) (p : Packet S G) (ws : List World) (b : Nat)
    (t : Plan m) (tape : Channel m) : List (Fin m.queryCount) :=
  if ws.isEmpty then queries m (legacy m p b) tape
  else queries (restrict m ws) (selected (restrict m ws) p b t) tape

theorem solve_resources (m : Model World A S G) (p : Packet S G) (ws : List World)
    (b : Nat) (t : Plan m) (tape : Channel m) :
    let o := solve m p ws b t tape
    o.spend ≤ b ∧ o.attempts ≤ p.eraseCap+1 ∧ o.action ∈ actions m ∧
      ∀ q ∈ checks m p ws b t tape, q ∈ legalQueries m p := by
  cases h : ws.isEmpty with
  | false =>
    have res := resources (restrict m ws) p b t tape
    simp only [solve,checks,h,Bool.false_eq_true,↓reduceIte]
    exact ⟨res.1, res.2.1, res.2.2, legal_audit (restrict m ws) p b t tape⟩
  | true =>
    obtain ⟨debit,tries,legal⟩ := stepResources m p b tape
    simp only [solve, checks, h, ↓reduceIte]
    refine ⟨debit,tries,legal,?_⟩
    cases eq : choose m p b with
    | none => simp [legacy,eq,queries]
    | some q =>
      intro j hj
      have id := retry_queries m q _ _ _ tape j (by simpa [legacy,eq] using hj)
      exact id ▸ ((offerOptimal m p b).1 _ eq).1

theorem solve_certified (m : Model World A S G) (p : Packet S G) (ws : List World)
    (b : Nat) (t : Plan m) (tape : Channel m) (w : World) (contract : InContract m p w tape)
    (sub : ∀ v ∈ ws, v ∈ m.worlds) (stored : w ∈ ws) :
    let o := solve m p ws b t tape
    m.regret w p.goal o.action + o.spend ≤ offerRisk (restrict m ws) p (choose (restrict m ws) p b) ∧
      offerRisk (restrict m ws) p (choose (restrict m ws) p b) ≤ offerRisk m p (choose m p b) := by
  have nonempty : ws.isEmpty = false := List.isEmpty_eq_false_iff.mpr (List.ne_nil_of_mem stored)
  have good : InContract (restrict m ws) p w tape := ⟨stored,contract.2⟩
  simp only [solve,nonempty,Bool.false_eq_true,↓reduceIte]
  exact ⟨certified (restrict m ws) p b t w tape good, restricted_offer m ws p b sub⟩

structure HistoryRound (A S G : Type) where
  initialModel : Model World A S G
  initialPacket : Packet S G
  initialWorld : World
  past : List (Frame A S G)
  latent : List Latent
  model : Model World A S G
  packet : Packet S G
  world : World
  tape : Channel model
  propose : Nat → Plan model

namespace HistoryRound
variable (r : HistoryRound A S G)

def initialSet := candidates r.initialModel r.initialPacket
def current := active r.model r.packet (scan ⟨r.initialSet,r.initialSet⟩ r.past)
def clean :=
  r.initialWorld ∈ r.initialModel.worlds ∧
  badGroups r.initialModel r.initialPacket r.initialWorld ≤ r.initialPacket.faultCap ∧
  PhysicalTrace r.initialWorld r.past r.latent r.world ∧ InContract r.model r.packet r.world r.tape

omit [DecidableEq A] in
theorem current_sound (h : r.clean) : r.world ∈ r.current := by
  have mem := (candidateExact r.initialModel r.initialPacket _).2 ⟨h.1,h.2.1⟩
  have trace := trace_sound r.past ⟨r.initialSet,r.initialSet⟩ r.initialWorld r.world r.latent ⟨mem,mem⟩ h.2.2.1
  exact List.mem_filter.mpr ⟨trace.1,List.contains_iff_mem.mpr
    ((candidateExact r.model r.packet _).2 ⟨h.2.2.2.1,h.2.2.2.2.1⟩)⟩

def go (b : Nat) := solve r.model r.packet r.current b (r.propose b) r.tape
def debit (b : Nat) := (r.go b).spend
def regret (b : Nat) := r.model.regret r.world r.packet.goal (r.go b).action
def certificate (b : Nat) := offerRisk r.model r.packet (choose r.model r.packet b)
def passive := passiveRisk r.model r.packet
def cap (L : Nat) := ∀ a ∈ actions r.model, r.model.regret r.world r.packet.goal a ≤ L

theorem round_verified (b : Nat) :
    let o := r.go b
    o.spend ≤ b ∧ o.attempts ≤ r.packet.eraseCap+1 ∧ o.action ∈ actions r.model ∧
    (∀ q ∈ checks r.model r.packet r.current b (r.propose b) r.tape, q ∈ legalQueries r.model r.packet) ∧
    (r.clean → r.regret b + r.debit b ≤ r.certificate b) := by
  have safeStep := solve_resources r.model r.packet r.current b (r.propose b) r.tape
  refine ⟨safeStep.1,safeStep.2.1,safeStep.2.2.1,safeStep.2.2.2,?_⟩
  intro h
  have bound := solve_certified r.model r.packet r.current b (r.propose b) r.tape r.world h.2.2.2
    (active_subset r.model r.packet _) (r.current_sound h)
  exact Nat.le_trans bound.1 bound.2
end HistoryRound

def episode : Nat → List (HistoryRound A S G) → Totals
  | _, [] => ⟨0,0,0,0⟩
  | b, r :: rs =>
    let later := episode (b-r.debit b) rs
    ⟨r.regret b+r.debit b+later.loss,r.debit b+later.spend,r.regret b+later.regret,
      r.certificate b+later.certificate⟩

/-- A bad prefix can compromise future rounds. Coverage resumes once the
history since a valid reset again satisfies the physical observation contract. -/
theorem prefix_episode (b L : Nat) (rs : List (HistoryRound A S G))
    (flag : HistoryRound A S G → Bool)
    (unflagged : ∀ r ∈ rs, flag r = false → r.clean)
    (capped : ∀ r ∈ rs, r.cap L) :
    let o := episode b rs
    o.spend ≤ b ∧ o.loss = o.regret + o.spend ∧
      o.loss ≤ (rs.map (fun r => if flag r then L else r.passive)).sum+b := by
  induction rs generalizing b with
  | nil => simp [episode]
  | cons r rs ih =>
    have step := r.round_verified b
    have hb := step.1
    have regret : r.regret b ≤ (if flag r then L else r.passive) := by
      cases hf : flag r with
      | true => exact capped r List.mem_cons_self _ step.2.2.1
      | false =>
        have hc := step.2.2.2.2 (unflagged r List.mem_cons_self hf)
        have hp := (offerOptimal r.model r.packet b).2.1
        change r.regret b ≤ passiveRisk r.model r.packet
        dsimp [HistoryRound.certificate] at hc
        omega
    obtain ⟨budget,accounted,lo⟩ := ih (b-r.debit b)
      (fun x hx => unflagged x (List.mem_cons_of_mem _ hx))
      (fun x hx => capped x (List.mem_cons_of_mem _ hx))
    change r.debit b ≤ b at hb
    simp only [episode,List.map_cons,List.sum_cons] at *
    exact ⟨by omega,by omega,by omega⟩

/-- Literal public ordinal used by the native solver on a row-compressed table.
Only ordinals in the range of this table enter the finite model. -/
def rowWorld (ws : List World) (i : Nat) : World := ws[i]?.getD 0

def rowModel (m : Model World A S G) (ws : List World) : Model Nat A S G :=
  {worlds := List.range ws.length, defaultAction := m.defaultAction, actions := m.actions
   expected := fun i => m.expected (rowWorld ws i), regret := fun i => m.regret (rowWorld ws i)
   queryCount := m.queryCount, queryPrice := m.queryPrice
   replyCount := m.replyCount, reply := fun i => m.reply (rowWorld ws i)}

omit [DecidableEq S] [DecidableEq A] in
private theorem row_minimax (m : Model World A S G) (ws : List World) (g : G)
    (ns : List Nat) (vs : List World) (sub : ∀ i ∈ ns, rowWorld ws i ∈ vs) :
    robustRisk (rowModel m ws) g ns (bestAction (rowModel m ws) g ns) ≤
    robustRisk m g vs (bestAction m g vs) := by
  apply Nat.le_trans ((minimaxAction (rowModel m ws) g ns).2.2 _ (minimaxAction m g vs).1)
  exact max_upper _ ns 0 _ (Nat.zero_le _) (fun i hi => (minimaxAction m g vs).2.1 _ (sub i hi))

omit [DecidableEq A] in
theorem row_offer (m : Model World A S G) (ws : List World) (p : Packet S G) (b : Nat)
    (subset : ∀ v ∈ ws, v ∈ m.worlds) :
    offerRisk (rowModel m ws) p (choose (rowModel m ws) p b) ≤ offerRisk m p (choose m p b) := by
  have included : ∀ n ∈ candidates (rowModel m ws) p, rowWorld ws n ∈ candidates m p := by
    intro n hn
    obtain ⟨inside,ok⟩ := (candidateExact (rowModel m ws) p n).1 hn
    have lt : n < ws.length := List.mem_range.mp inside
    apply (candidateExact m p _).2
    exact ⟨subset _ (by simp [rowWorld, List.getElem?_eq_getElem lt]),ok⟩
  generalize eq : choose m p b = c
  cases c with
  | none =>
    exact Nat.le_trans (offerOptimal (rowModel m ws) p b).2.1 (row_minimax m ws _ _ _ included)
  | some q =>
    have hq := (offerOptimal m p b).1 q eq
    have ok : q ∈ admissibleChecks (rowModel m ws) p b := List.mem_filter.mpr ⟨hq.1,decide_eq_true hq.2.1⟩
    apply Nat.le_trans ((offerOptimal (rowModel m ws) p b).2.2 q ok)
    apply Nat.add_le_add_left
    unfold postRisk
    apply max_upper id _ 0 _ (Nat.zero_le _)
    intro bound hb
    obtain ⟨r,rfl⟩ := List.mem_ofFn.mp hb
    apply Nat.le_trans (row_minimax m ws p.goal _ (answerCell m (candidates m p) q r)
      (fun i hi => List.mem_filter.mpr ⟨included _ (List.mem_filter.mp hi).1,(List.mem_filter.mp hi).2⟩))
    exact (maxFoldBounds id _ 0).2 _ (List.mem_ofFn.mpr ⟨r,rfl⟩)

theorem native_refinement (r : HistoryRound A S G) (b : Nat) (h : r.clean) :
    let n := rowModel r.model r.current
    let o := execute n (selected n r.packet b (r.propose b)) r.tape
    o.spend ≤ b ∧ o.attempts ≤ r.packet.eraseCap+1 ∧ o.action ∈ actions r.model ∧
      (∀ q ∈ queries n (selected n r.packet b (r.propose b)) r.tape, q ∈ legalQueries r.model r.packet) ∧
      r.model.regret r.world r.packet.goal o.action + o.spend ≤ r.certificate b := by
  obtain ⟨i, iw⟩ := List.mem_iff_getElem.mp (r.current_sound h)
  obtain ⟨lt,eq⟩ := iw
  have same : rowWorld r.current i = r.world := by simp [rowWorld,List.getElem?_eq_getElem lt,eq]
  have chan : InContract (rowModel r.model r.current) r.packet i r.tape := by
    refine ⟨List.mem_range.mpr lt, ?_, ?_⟩
    · change badGroups r.model r.packet (rowWorld r.current i) ≤ _
      rw [same]
      exact h.2.2.2.2.1
    · intro q legal
      change _ ∧ _ = r.model.reply (rowWorld r.current i) q
      rw [same]
      exact h.2.2.2.2.2 q legal
  have info := method_verified (rowModel r.model r.current) r.packet b (r.propose b) i r.tape
  have bound := info.2.2.2.2.1 chan
  change r.model.regret (rowWorld r.current i) _ _ + _ ≤ _ at bound
  rw [same] at bound
  exact ⟨info.2.1,info.2.2.1,info.2.2.2.1,info.1,Nat.le_trans bound
      (row_offer r.model r.current r.packet b (active_subset r.model r.packet _))⟩

def nativeStep (r : HistoryRound A S G) (b : Nat) : Step A :=
  if r.current.isEmpty then runStep r.model r.packet b r.tape
  else let m := rowModel r.model r.current
       execute m (selected m r.packet b (r.propose b)) r.tape

theorem native_safe (r : HistoryRound A S G) (b : Nat) :
    let o := nativeStep r b
    o.spend ≤ b ∧ o.attempts ≤ r.packet.eraseCap+1 ∧ o.action ∈ actions r.model := by
  cases empty : r.current.isEmpty with
  | true => simpa [nativeStep,empty] using stepResources r.model r.packet b r.tape
  | false =>
    let m := rowModel r.model r.current
    simp only [nativeStep,empty,Bool.false_eq_true,↓reduceIte]
    have eq := selected_exact m r.packet b (r.propose b) r.tape
    have res := resources m r.packet b (r.propose b) r.tape
    rw [← eq] at res
    exact res

theorem native_bounded (r : HistoryRound A S G) (b : Nat) (h : r.clean) :
    r.model.regret r.world r.packet.goal (nativeStep r b).action + (nativeStep r b).spend ≤ r.certificate b := by
  have ne : r.current.isEmpty = false := List.isEmpty_eq_false_iff.mpr (List.ne_nil_of_mem (r.current_sound h))
  simp only [nativeStep,ne,Bool.false_eq_true,↓reduceIte]
  exact (native_refinement r b h).2.2.2.2

def nativeEpisode : Nat → List (HistoryRound A S G) → Totals
  | _, [] => ⟨0,0,0,0⟩
  | b, r :: rs =>
    let o := nativeStep r b
    let loss := r.model.regret r.world r.packet.goal o.action
    let next := nativeEpisode (b-o.spend) rs
    ⟨loss+o.spend+next.loss,o.spend+next.spend,loss+next.regret,r.certificate b+next.certificate⟩

theorem native_prefix_episode (b L : Nat) (rs : List (HistoryRound A S G))
    (flag : HistoryRound A S G → Bool) (ok : ∀ r ∈ rs, flag r = false → r.clean)
    (cap : ∀ r ∈ rs, r.cap L) :
    let o := nativeEpisode b rs
    o.spend ≤ b ∧ o.loss = o.regret+o.spend ∧
      o.loss ≤ (rs.map (fun r => if flag r then L else r.passive)).sum+b := by
  induction rs generalizing b with
  | nil => simp [nativeEpisode]
  | cons r rs ih =>
    have op := native_safe r b
    have debit := op.1
    have regret : r.model.regret r.world r.packet.goal (nativeStep r b).action ≤
        (if flag r then L else r.passive) := by
      cases hf : flag r with
      | true => exact cap r List.mem_cons_self _ op.2.2
      | false =>
        have hb := native_bounded r b (ok r List.mem_cons_self hf)
        have hp := (offerOptimal r.model r.packet b).2.1
        change _ ≤ passiveRisk r.model r.packet
        dsimp [HistoryRound.certificate] at hb
        omega
    obtain ⟨budget,account,loss⟩ := ih (b-(nativeStep r b).spend)
      (fun x hx => ok x (List.mem_cons_of_mem _ hx)) (fun x hx => cap x (List.mem_cons_of_mem _ hx))
    simp only [nativeEpisode,List.map_cons,List.sum_cons] at *
    exact ⟨by omega,by omega,by omega⟩

theorem native_clean_episode (b : Nat) (rs : List (HistoryRound A S G))
    (ok : ∀ r ∈ rs, r.clean) :
    let o := nativeEpisode b rs
    o.spend ≤ b ∧ o.loss ≤ o.certificate ∧ o.certificate ≤ (rs.map HistoryRound.passive).sum := by
  induction rs generalizing b with
  | nil => simp [nativeEpisode]
  | cons r rs ih =>
    have debit := (native_safe r b).1
    have loss := native_bounded r b (ok _ List.mem_cons_self)
    have hp := (offerOptimal r.model r.packet b).2.1
    obtain ⟨money,good,pass⟩ := ih (b-(nativeStep r b).spend) (fun x hx => ok x (List.mem_cons_of_mem _ hx))
    simp only [nativeEpisode,List.map_cons,List.sum_cons] at *
    change r.certificate b ≤ r.passive at hp
    exact ⟨by omega,by omega,by omega⟩

def small : Model World Bool Nat Unit where
  worlds := catalog
  defaultAction := false
  actions := [true]
  expected w _ i := contact w i
  regret w _ a := if a == bit w 0 then 0 else 9
  queryCount := 4
  queryPrice _ := 1
  replyCount := 1
  reply w q := if contact w q.val == 1 then 1 else 0

def blank : Packet Nat Unit := ⟨0,(),[],0,0,[0,1,2,3]⟩
def stationaryLocked : Observation := ⟨.fork,.familiar,1,false,[]⟩

/-- A blocked attempt to traverse the first fork door implies the first lock is
engaged. With the same fully missing fresh packet and no money, this changes
the selected action and reduces its honest loss from nine to zero. -/
theorem strict_history_witness :
    let ws := updateSupport catalog stationaryLocked (candidates small blank)
    let m := rowModel small ws
    let tape : Channel small := fun q => ([true],small.reply 1 q)
    ws = [1,3,5,7] ∧ (runStep small blank 0 tape).action = false ∧
    (execute m (selected m blank 0 (.act true)) tape).action = true ∧
    small.regret 1 () (runStep small blank 0 tape).action = 9 ∧
    offerRisk m blank (choose m blank 0) = 0 := by decide

/-- One stale previously delivered contact can silently exclude the truth on a
later good packet. Empty-set recovery alone cannot certify this round. -/
theorem stale_prefix_witness :
    let o : Observation := ⟨.fork,.familiar,0,false,[(0,some 0)]⟩
    let ws := updateSupport catalog o (candidates small blank)
    let m := rowModel small ws
    let tape : Channel small := fun q => ([true],small.reply 1 q)
    ws = [0,2,4,6] ∧ (1 : World) ∈ candidates small blank ∧ (1 : World) ∉ ws ∧
    (execute m (selected m blank 0 (.act false)) tape).action = false ∧
    small.regret 1 () false = 9 ∧ offerRisk m blank (choose m blank 0) = 0 := by decide

theorem pack_bits : ∀ v : World, pack (bit v 0) (bit v 1) (bit v 2) = v := by decide

theorem possible_exact (f : Family) (r : Rule) (a : Nat) (signal : Bool) (w v : World) :
    possible f r a signal w v = true ↔
      signal = moved f r a w ∧ ∃ x y refill, arrive f r a w x y refill = v := by
  constructor
  · intro h
    obtain ⟨agree,rest⟩ := Bool.and_eq_true_iff.mp h
    have eq : moved f r a w = signal := beq_iff_eq.mp agree
    refine ⟨eq.symm, ?_⟩
    cases signal with
    | false =>
      change decide (w = v) = true at rest
      exact ⟨false,false,false,by simpa [arrive, eq] using of_decide_eq_true rest⟩
    | true =>
      change (!carry f a w || bit v 2) = true at rest
      refine ⟨bit v 0,bit v 1,bit v 2,?_⟩
      have key : (carry f a w || bit v 2) = bit v 2 := by
        cases hh : carry f a w <;> cases kk : bit v 2 <;> simp_all
      simp [arrive,eq,key,pack_bits]
  · rintro ⟨rfl,x,y,k,rfl⟩
    exact movement_sound .. 

theorem native_paid_observations (r : HistoryRound A S G) (b : Nat) (h : r.clean)
    (physical : ∀ q ∈ legalQueries r.model r.packet, (r.model.reply r.world q).val = contact r.world q.val) :
    let m := rowModel r.model r.current
    Honest r.world (receipts m (selected m r.packet b (r.propose b)) r.tape) := by
  let m := rowModel r.model r.current
  obtain ⟨i,lt,eq⟩ := List.mem_iff_getElem.mp (r.current_sound h)
  have same : rowWorld r.current i = r.world := by simp [rowWorld,List.getElem?_eq_getElem lt,eq]
  apply honest_receipts m i r.world _ _ (legalQueries r.model r.packet) (legal_audit m r.packet b (r.propose b) r.tape)
  · intro q hq
    change _ = r.model.reply (rowWorld r.current i) q
    rw [same]
    exact (h.2.2.2.2.2 q hq).2
  · intro q hq
    change (r.model.reply (rowWorld r.current i) q).val = _
    rw [same]
    exact physical q hq

def nativeChecks (r : HistoryRound A S G) (b : Nat) : List (Fin r.model.queryCount) :=
  if r.current.isEmpty then queries r.model (legacy r.model r.packet b) r.tape
  else let m := rowModel r.model r.current
       queries m (selected m r.packet b (r.propose b)) r.tape

theorem native_legal (r : HistoryRound A S G) (b : Nat) :
    ∀ q ∈ nativeChecks r b, q ∈ legalQueries r.model r.packet := by
  cases h : r.current.isEmpty with
  | false =>
    simp only [nativeChecks,h,Bool.false_eq_true,↓reduceIte]
    exact legal_audit (rowModel r.model r.current) r.packet b (r.propose b) r.tape
  | true =>
    have old := (solve_resources r.model r.packet [] b (r.propose b) r.tape).2.2.2
    simpa only [nativeChecks,h,↓reduceIte,checks,List.isEmpty_nil] using old

theorem history_verified (r : HistoryRound A S G) (b : Nat) :
    let o := nativeStep r b
    o.spend ≤ b ∧ o.attempts ≤ r.packet.eraseCap+1 ∧ o.action ∈ actions r.model ∧
      (∀ q ∈ nativeChecks r b, q ∈ legalQueries r.model r.packet) ∧
      (r.clean → r.model.regret r.world r.packet.goal o.action + o.spend ≤ r.certificate b) := by
  have hs := native_safe r b
  exact ⟨hs.1,hs.2.1,hs.2.2,native_legal r b,native_bounded r b⟩

omit [DecidableEq A] in
theorem recover_empty (m : Monitor) (frame : Frame A S G) (h : (advance m frame).raw = []) :
    (advance m frame).saved = candidates frame.model frame.packet := by
  change updateSupport m.saved frame.observation (candidates frame.model frame.packet) = [] at h
  simp [advance,h]

theorem native_empty (r : HistoryRound A S G) (b : Nat) (h : r.current = []) :
    nativeStep r b = runStep r.model r.packet b r.tape := by simp [nativeStep,h]

end F4Grounding.History

def main : IO Unit := do
  let input ← IO.getStdin
  let output ← IO.getStdout
  repeat
    let line ← input.getLine
    if line.isEmpty then break
    match Lean.Json.parse line >>= F4Grounding.History.evaluate with
    | .error e => throw (IO.userError e)
    | .ok j => output.putStrLn j.compress; output.flush

