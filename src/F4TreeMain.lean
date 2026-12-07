import F4Tree
import Lean.Data.Json

/-! Public wire adapter. A request is the modeled table and a proposed policy;
the returned program can be followed interactively using only purchased replies.
No realized world or prospective tape is a request field. -/
open Lean F4Grounding F4Grounding.Adaptive

namespace F4TreeMain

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
  replyCount : Nat := 1
  plan : Json
  deriving FromJson

def readRequest (j : Json) : Except String Request := do
  let allowed := ["expected", "losses", "replies", "prices", "groups", "legal", "cap",
    "erase", "budget", "replyCount", "plan"]
  if (← j.getObj?).toList.any (fun (key, _) => !allowed.contains key) then
    throw "unknown public request field"
  fromJson? ((Json.mkObj [("replyCount", toJson (1 : Nat))]).mergeObj j)

def readTree (m : Model Nat Nat Nat Unit) : Nat → Json → Except String (Plan m)
  | fuel, j => do
    if let .ok a := j.getObjValAs? Nat "act" then
      if (← j.getObj?).size != 1 then throw "unexpected leaf fields"
      if !(actions m).contains a then throw "action outside model"
      return .act a
    else
      let q ← j.getObjValAs? Nat "ask"
      let er ← j.getObjVal? "erased"
      let vs ← j.getObjValAs? (Array Json) "replies"
      if (← j.getObj?).size != 3 || vs.size != m.replyCount+1 then throw "invalid query branches"
      match fuel with
      | 0 => throw "proposal exceeds action depth"
      | k+1 =>
        if h : q < m.queryCount then
          let absent ← readTree m k er
          let paths ← vs.mapM (readTree m k)
          return .ask ⟨q,h⟩ (fun r => match r with
            | none => absent
            | some n => paths[n.val]?.getD (.act m.defaultAction))
        else throw "query ID outside model"

def render {n k : Nat} : Tree Nat (Fin n) (Fin (k+1)) → Json
  | .act a => Json.mkObj [("act", toJson a)]
  | .ask q next => Json.mkObj [("ask", toJson q.val), ("erased", render (next none)),
      ("replies", Json.arr (Array.ofFn fun r => render (next (some r))))]

def model (x : Request) : Model Nat Nat Nat Unit := {
  worlds := List.range x.expected.size, defaultAction := 0
  actions := (List.range ((x.losses[0]?.getD #[]).size - 1)).map Nat.succ
  expected := fun w _ i => x.expected[w]![i]!
  regret := fun w _ a => x.losses[w]![a]!
  queryCount := x.prices.size, queryPrice := fun q => x.prices[q]
  replyCount := x.replyCount
  reply := fun w q => ⟨x.replies[w]![q.val]! % (x.replyCount+1), Nat.mod_lt _ (Nat.zero_lt_succ _)⟩
}

def evaluate (x : Request) : Except String (Plan (model x) × Json) := do
  let n := x.expected.size
  let na := (x.losses[0]?.getD #[]).size
  if n == 0 || na == 0 || x.losses.size != n || x.replies.size != n then
    throw "invalid world/action dimensions"
  let sensors := x.expected[0]!.size
  if x.expected.any (·.size != sensors) || x.losses.any (·.size != na) ||
     x.replies.any (fun row => row.size != x.prices.size || row.any (· > x.replyCount)) ||
     x.groups.any (fun group => group.any fun entry => entry.1 ≥ sensors) then
    throw "invalid public hypotheses"
  let m := model x
  let p : Packet Nat Unit := ⟨0, (), x.groups, x.cap, x.erase, x.legal⟩
  let ws := candidates m p
  let chosen := choose m p x.budget
  let cert := offerRisk m p chosen
  let proposal := readTree m (x.erase+1) x.plan
  let valid := proposal.toOption.any (accepted m p x.budget)
  let output := match proposal with
    | .ok t => selected m p x.budget t
    | .error _ => legacy m p x.budget
  return (output, Json.mkObj [("accepted", toJson valid), ("certificate", toJson cert),
    ("treeRisk", toJson (proposal.toOption.map (treeRisk m p))),
    ("passive", toJson (passiveRisk m p)), ("candidates", toJson ws), ("plan", render output)])

structure Instrument where
  tape : List Bool
  payload : Nat
  deriving FromJson

/-- Only the explicitly selected D1 audit entry point receives a tape. Validate
a public plan first, then run the same program exported to the stream client. -/
def auditLine (j : Json) : Except String Json := do
  let x ← readRequest (← j.getObjVal? "public")
  let (tree, answer) ← evaluate x
  let ch ← j.getObjValAs? (Array Instrument) "channels"
  let m := model x
  if ch.size != x.prices.size || ch.any (·.payload > x.replyCount) then
    throw "invalid audit instrument dimensions"
  let tape : Channel m := fun q =>
    let entry := ch[q.val]?.getD ⟨[], 0⟩
    (entry.tape, ⟨entry.payload % (x.replyCount+1), Nat.mod_lt _ (Nat.zero_lt_succ _)⟩)
  let out := execute m tree tape
  return answer.mergeObj (Json.mkObj [("action", toJson out.action), ("spend", toJson out.spend),
    ("attempts", toJson out.attempts), ("queries", toJson ((queries m tree tape).map Fin.val))])

def service (audit : Bool) : IO Unit := do
  let input ← IO.getStdin
  let output ← IO.getStdout
  repeat
    let line ← input.getLine
    if line.isEmpty then break
    let result := do
      let json ← Json.parse line
      if audit then auditLine json else do
        let req ← readRequest json
        return (← evaluate req).2
    match result with
    | .error msg => throw (IO.userError msg)
    | .ok j =>
      output.putStrLn j.compress
      output.flush

end F4TreeMain

def main (args : List String) : IO Unit := do
  match args with
  | [] => F4TreeMain.service false
  | ["--audit"] => F4TreeMain.service true
  | _ => throw (IO.userError "usage: f4tree [--audit]")
