import F2OnlineSketch

open FrontierBlueprint FullFrontier F2OnlineSketch

namespace F2OnlineMain

private def natField (label raw : String) : IO Nat := do
  let some value := raw.toNat? | throw (IO.userError s!"expected decimal {label}")
  return value

private def coordinate (n : Nat) (raw : String) : IO (Fin n) := do
  let value ← natField "coordinate" raw
  if h : value < n then return ⟨value, h⟩
  else throw (IO.userError "coordinate outside the public dimension")

private def dimensions (width budget : String) : IO (Nat × Nat) := do
  let n ← natField "N" width
  let bits ← natField "B" budget
  unless 0 < n && n ≤ 4096 && bits ≤ 4096 do
    throw (IO.userError "require N in [1,4096] and B in [0,4096]")
  return (n, bits)

private def load (bits : Nat) (path : System.FilePath) : IO (Fin (2 ^ bits)) := do
  let file ← IO.FS.Handle.mk path .read
  let expected := byteWidth bits
  let mut bytes := ByteArray.empty
  -- One extra byte distinguishes a valid checkpoint from one with a trailer.
  while bytes.size ≤ expected do
    let block ← file.read (expected + 1 - bytes.size).toUSize
    if block.isEmpty then break
    bytes := bytes ++ block
  let some state := F2OnlineSketch.parse bits bytes.data.toList
    | throw (IO.userError "unexpected checkpoint length or nonzero padding")
  return state

private def store (bits : Nat) (state : Fin (2 ^ bits)) (path : System.FilePath) : IO Unit := do
  let payload := ByteArray.mk (serialize bits state).toArray
  let stage := path.addExtension s!"{← IO.Process.getPID}.{← IO.monoNanosNow}.tmp"
  let file ← IO.FS.Handle.mk stage .writeNew
  try
    file.write payload
    file.flush
    IO.FS.rename stage path
  catch err =>
    IO.FS.removeFile stage
    throw err

/-- Ingest one public event at a time. The terminal checkpoint contains only the
    serialized sketch. The caller keeps the public split round and segment count. -/
private def ingest (n bits count : Nat) (source dest : String) : IO Unit := do
  let mut state : Fin (2 ^ bits) ← if source == "-" then pure 0 else load bits source
  let input ← IO.getStdin
  for _ in [:count] do
    let line ← input.getLine
    if line.isEmpty then throw (IO.userError "event stream ended before COUNT")
    let token := line.trimAscii.toString
    let fact : Fact n ← if token == "-" then pure none else some <$> coordinate n token
    state := step bits state fact
  unless (← input.getLine).isEmpty do
    throw (IO.userError "event stream longer than COUNT")
  store bits state dest

private def emit (out : IO.FS.Stream) (message : String) : IO Unit := do
  out.putStrLn message
  out.flush

/-- The external channel knows the backing word and schedule. A successful
    reply contains the public n-coordinate field with the goal forced to zero. -/
private def readReply {n : Nat} (input : IO.FS.Stream) (goal : Fin n) :
    IO (Option (MechanismWord n)) := do
  let line ← input.getLine
  if line.isEmpty then throw (IO.userError "missing reply to READ")
  match line.trimAscii.toString.splitOn " " with
  | ["ERASE"] => return none
  | ["SURVIVORS", word] =>
    let field ← natField "survivors field" word
    if field ≥ 2 ^ n || field.testBit goal.val then
      throw (IO.userError "survivors field exceeds N bits or exposes the goal")
    return some (fun i => field.testBit i.val)
  | _ => throw (IO.userError "expected ERASE or SURVIVORS <decimal>")

private def serve {n : Nat} (input out : IO.FS.Stream) (goal : Fin n) :
    Nat → Nat → RetryPlan n → IO Unit
  | _, _, .commit guess => emit out s!"COMMIT {guess.toNat}"
  | 0, _, .read _ => throw (IO.userError "plan exceeded public read budget")
  | reads + 1, erasures, .read cont => do
    emit out "READ"
    match ← readReply input goal with
    | some field => serve input out goal reads erasures (cont (some field))
    | none =>
      if erasures = 0 then throw (IO.userError "channel exceeded public erasure budget")
      serve input out goal reads (erasures - 1) (cont none)

private def query (width budget maxReads maxErasures unitPrice wrongPenalty path : String)
    (goalArg : Option String) : IO Unit := do
  let (n, bits) ← dimensions width budget
  let q ← natField "Q" maxReads
  if q > 4096 then throw (IO.userError "require Q in [0,4096]")
  let e ← natField "E" maxErasures
  let price ← natField "price" unitPrice
  let penalty ← natField "penalty" wrongPenalty
  let state ← load bits path
  let input ← IO.getStdin
  let out ← IO.getStdout
  let runGoal := fun (text : String) => do
    let goal ← coordinate n text
    serve input out goal q e (f2Decode bits q e price penalty state goal)
  match goalArg with
  | some goal => runGoal goal
  | none =>
    repeat
      let line ← input.getLine
      if line.isEmpty then break
      match line.trimAscii.toString.splitOn " " with
      | ["GOAL", value] => runGoal value
      | _ => throw (IO.userError "expected GOAL <decimal>")

end F2OnlineMain

def main (args : List String) : IO Unit := do
  match args with
  | ["ingest", width, budget, count, source, dest] =>
    let (n, bits) ← F2OnlineMain.dimensions width budget
    F2OnlineMain.ingest n bits (← F2OnlineMain.natField "COUNT" count) source dest
  | ["query", n, b, q, e, price, penalty, goal, path] =>
    F2OnlineMain.query n b q e price penalty path (some goal)
  | ["batch", n, b, q, e, price, penalty, path] =>
    F2OnlineMain.query n b q e price penalty path none
  | _ => throw (IO.userError ("expected ingest N B COUNT INPUT|- OUTPUT, " ++
      "query N B Q E PRICE PENALTY GOAL CHECKPOINT, or batch N B Q E PRICE PENALTY CHECKPOINT"))
