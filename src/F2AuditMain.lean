import F2Upper

open FrontierBlueprint FullFrontier

namespace ArchiveAudit

/-- Replay the decoder's public observations to expose its terminal decision
    and number of paid reads alongside the independent formal cost. -/
def tracePlan {n : Nat} (reply : MechanismWord n) :
    List Bool → RetryPlan n → Option (Bool × Nat)
  | _, .commit guess => some (guess, 0)
  | [], .read _ => none
  | erased :: slots, .read cont =>
    (tracePlan reply slots (cont (if erased then none else some reply))).map
      (fun (guess, reads) => (guess, reads + 1))

def maskBits (q bits : Nat) : List Bool :=
  List.ofFn fun i : Fin q => bits.testBit i.val

def costField : Option Nat → String
  | none => "-1"
  | some cost => toString cost

def grid (out : IO.FS.Stream) (n bits q e price penalty stale : Nat) : IO Unit := do
  if n = 0 || n > 16 || q > 10 || bits > 32 || stale > 1 then
    throw (IO.userError "invalid archive audit grid")
  let schedules := (List.range (2^q)).map (maskBits q)
    |>.filter (fun tape => (tape.filter id).length ≤ e)
  for id in [:2^n] do
    let w : MechanismWord n := fun i => id.testBit i.val
    let code := f2Encode bits w
    for g in List.finRange n do
      let plan := f2Decode bits q e price penalty code g
      -- On the explicit stale control the external storage changes one
      -- non-goal bit. The encoder and the goal truth stay as they were.
      let stored : MechanismWord n := fun i =>
        if stale = 1 ∧ i ≠ g ∧ i.val = (if g.val = 0 then 1 else 0)
        then !(w i) else w i
      let reply := maskedSurvivors stored g
      for schedule in schedules do
        let cost := runRetry stored g price penalty schedule plan
        match tracePlan reply schedule plan with
        | none => out.putStrLn s!"{code.val} -1 -1 {costField cost}"
        | some (guess, reads) =>
          out.putStrLn s!"{code.val} {guess.toNat} {reads} {costField cost}"

def chain (n : Nat) : Nat → RetryPlan n
  | 0 => .commit false
  | k + 1 => .read (fun _ => chain n k)

def controls (out : IO.FS.Stream) : IO Unit := do
  for q in [:4] do
    for p in [0, 2] do
      for mask in [:2^q] do
        for depth in [:q+2] do
          let cost := runRetry (fun _ : Fin 2 => false) 0 p 7 (maskBits q mask) (chain 2 depth)
          out.putStrLn s!"{q} {p} {mask} {depth} {costField cost}"

end ArchiveAudit

def main (args : List String) : IO Unit := do
  let out ← IO.getStdout
  if args == ["--controls"] then return ← ArchiveAudit.controls out
  if !args.isEmpty then throw (IO.userError "unknown arguments")
  let input ← IO.getStdin
  repeat
    let line ← input.getLine
    if line.isEmpty then break
    match (line.splitOn " ").mapM (fun field => field.trimAscii.toString.toNat?) with
    | some [n,b,q,e,p,penalty,stale] => ArchiveAudit.grid out n b q e p penalty stale
    | _ => throw (IO.userError "expected n B Q E price penalty stale")
