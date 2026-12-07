import F4Target

namespace F4PublicSmoke
open F4Grounding

def tag (w : Fin 8) : Fin 3 := ⟨w.val % 3, Nat.mod_lt _ (by decide)⟩

def m : Model (Fin 8) (Fin 3) (Fin 3) Unit where
  worlds := List.ofFn id
  defaultAction := 0
  actions := [1, 2]
  expected w epoch sensor :=
    if sensor = 0 ∨ sensor = 1 then
      ⟨(w.val + epoch) % 3, Nat.mod_lt _ (by decide)⟩
    else if sensor = 2 then tag w else 0
  regret w _ a := if tag w = a then 0 else 12
  queryCount := 2
  queryPrice q := if q.val = 0 then 1 else 2
  replyCount := 2
  reply w q := if q.val = 0 then 0 else tag w

def packet (epoch erasures : Nat) (a b : Option (Fin 3)) : Packet (Fin 3) Unit :=
  ⟨epoch, (), [[(0, a), (1, a)], [(2, b)], [(3, none)]], 2, erasures, [0, 1]⟩

def symbols : List (Option (Fin 3)) := [none, some 0, some 1, some 2]

def tapes : List (List Bool) :=
  [[], [false], [true], [false, true], [false, false], [false, false, true]]

def passes : List Bool :=
  [0, 1].flatMap fun epoch =>
  [0, 1, 2].flatMap fun e =>
  symbols.flatMap fun a =>
  symbols.flatMap fun b =>
  [0, 1, 2, 4, 6].flatMap fun budget =>
  m.worlds.flatMap fun w =>
  tapes.flatMap fun availability =>
  [false, true].map fun stale =>
    let p := packet epoch e a b
    let c : Channel m := fun q => (availability, if stale then 0 else m.reply w q)
    let o := runStep m p budget c
    let certified := offerRisk m p (choose m p budget)
    let inEnvelope := !stale && (availability.take (e+1)).contains true
    decide (o.spend ≤ budget) && decide (o.attempts ≤ e+1) &&
      (!inEnvelope || decide (m.regret w () o.action + o.spend ≤ certified))

#eval (passes.length, passes.count false)
#eval
  let p := packet 1 1 (some 0) (some 0)
  let w : Fin 8 := 2
  let o := runStep m p 4 (fun q => ([false, true], m.reply w q))
  (choose m p 4 |>.map Fin.val, o.action.val, o.attempts, o.spend)

end F4PublicSmoke
