import F4Target
import Lean.Data.Json

open Lean F4Grounding

namespace F4PolicyMain

/-- All rows describe public hypotheses. The evaluator keeps the realized world,
    delivery tape, and local instrument reading outside this request. -/
structure Request where
  expected : Array (Array Nat)
  losses : Array (Array Nat)
  replies : Array (Array Nat)
  prices : Array Nat
  groups : List (List (Nat × Option Nat))
  legal : List Nat
  cap : Nat
  erase : Nat
  budget : Nat
  deriving FromJson

structure Answer where
  choice : Option Nat
  passive : Nat
  certificate : Nat
  fallback : Nat
  afterReply : List Nat
  candidates : List Nat
  deriving ToJson

def evaluate (x : Request) : Except String Answer := do
  let n := x.expected.size
  let actions := (x.losses[0]?.getD #[]).size
  if n == 0 || actions == 0 || x.losses.size != n || x.replies.size != n then
    throw "invalid world/action dimensions"
  let sensors := x.expected[0]!.size
  if x.expected.any (·.size != sensors) || x.losses.any (·.size != actions) ||
     x.replies.any (fun row => row.size != x.prices.size || row.any (· > 1)) ||
     x.groups.any (fun group => group.any fun entry => entry.1 ≥ sensors) then
    throw "invalid public observation or query table"
  let m : Model Nat Nat Nat Unit := {
    worlds := List.range n
    defaultAction := 0
    actions := (List.range (actions - 1)).map Nat.succ
    expected := fun w _ i => x.expected[w]![i]!
    regret := fun w _ a => x.losses[w]![a]!
    queryCount := x.prices.size
    queryPrice := fun q => x.prices[q]
    replyCount := 1
    reply := fun w q => if x.replies[w]![q.val]! = 0 then 0 else 1
  }
  let p : Packet Nat Unit := ⟨0, (), x.groups, x.cap, x.erase, x.legal⟩
  let ws := candidates m p
  let chosen := choose m p x.budget
  let responses := match chosen with
    | none => []
    | some q => List.ofFn fun r : Fin 2 => bestAction m () (answerCell m ws q r)
  return ⟨chosen.map Fin.val, passiveRisk m p, offerRisk m p chosen,
    bestAction m () ws, responses, ws⟩

def run : IO Unit := do
  let input ← IO.getStdin
  let output ← IO.getStdout
  repeat
    let line ← input.getLine
    if line.isEmpty then break
    let result := do
      let json ← Json.parse line
      let request : Request ← fromJson? json
      return toJson (← evaluate request)
    match result with
    | .error message => throw (IO.userError message)
    | .ok answer =>
      output.putStrLn answer.compress
      output.flush

end F4PolicyMain

def main := F4PolicyMain.run
