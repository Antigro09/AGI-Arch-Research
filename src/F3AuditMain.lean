import F3Warm

open FrontierBlueprint FullFrontier

namespace F3AuditMain

private def natural (text : String) : IO Nat := do
  let some value := text.toNat? | throw (IO.userError "expected an unsigned decimal integer")
  return value

/-- Each row contains only the replies to the charged public source queries. -/
private def readSource (a c : Nat) (input : IO.FS.Stream) : IO (PublicSource a c) := do
  let mut rows : Array (Bool × Nat) := #[]
  for _ in [:a] do
    let row ← input.getLine
    match row.trimAscii.toString.splitOn " " with
    | [old, sig] =>
      let bit ← natural old
      let signature ← natural sig
      unless bit ≤ 1 && signature < 2^c do throw (IO.userError "invalid public source row")
      rows := rows.push (bit == 1, signature)
    | _ => throw (IO.userError "expected OLD SIGNATURE")
  return ⟨fun x j => rows[x.val]!.2.testBit j.val, fun x => rows[x.val]!.1⟩

private def emit (output : IO.FS.Stream) (line : String) : IO Unit := do
  output.putStrLn line
  output.flush

private def bits {a : Nat} (word : MechanismWord a) : Nat :=
  (List.finRange a).foldl (fun acc i => if word i then acc + 2^i.val else acc) 0

private def serve {a : Nat} (input output : IO.FS.Stream) :
    Nat → ProbeTree (MechanismWord a) Bool Unit (MechanismWord a) → IO Unit
  | _, .commit d => emit output s!"COMMIT {bits (d ())}"
  | 0, .probe _ _ => throw (IO.userError "candidate exceeded target intervention budget")
  | fuel+1, .probe mask next => do
    emit output s!"PROBE {bits mask}"
    let answer ← input.getLine
    match answer.trimAscii.toString with
    | "0" => serve input output fuel (next false)
    | "1" => serve input output fuel (next true)
    | _ => throw (IO.userError "expected one binary intervention result")

def run (args : List String) : IO Unit := do
  let [actions, factors, contexts, depth] := args | throw (IO.userError "expected a k c budget")
  let a ← natural actions
  let _ ← natural factors
  let c ← natural contexts
  let budget ← natural depth
  let input ← IO.getStdin
  let output ← IO.getStdout
  let source ← readSource a c input
  serve input output budget (f3Learner budget source)

end F3AuditMain

def main := F3AuditMain.run
