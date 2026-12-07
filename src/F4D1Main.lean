import F4Target

/-! Native audit adapter. Each input line contains one finite model and one or
more rounds. The truth and packed channel enter evaluation and scoring only;
the actual policy, retry loop, and episode functions come from F4Target. -/
namespace F4D1
open F4Grounding

def digit (n base i : Nat) : Nat := (n / base ^ i) % base

def model (size : Nat) : Model Nat Nat Nat Nat where
  worlds := List.range size
  defaultAction := 0
  actions := [1, 2, 3]
  expected w e i :=
    let bit := if i < 2 then digit w 2 0 else if i = 2 then digit w 2 1
      else if i = 3 then digit w 2 2 else digit w 2 0 + digit w 2 1
    (bit + e) % 2
  regret w g a := if a = (w + 2 * g) % 4 then 0 else 12
  queryCount := 4
  queryPrice q := [0, 1, 1, 3][q.val]!
  replyCount := 3
  reply w q := ⟨(if q.val = 0 then 0 else if q.val = 1 then digit w 2 0
    else if q.val = 2 then digit w 2 1 else w) % 4, Nat.mod_lt _ (by decide)⟩

def sym (v : Nat) : Option Nat := if v = 0 then none else some (v - 1)

def parseRound (n : Nat) (v : List Nat) : Except String (Round (model n)) := do
  let [g, epoch, goal, fault, erase, menu, clone, a, b, c, d, f, w, tape, payload] := v
    | throw "expected fifteen round fields"
  let first := [(0, sym a), (1, sym b)] ++ List.replicate clone (0, sym a)
  let groups := [first, [(2, sym c)], [(3, sym d)], [(4, sym f)]].take g
  let p : Packet Nat Nat :=
    ⟨epoch, goal, groups, fault, erase, (List.range 8).filter fun i => digit menu 2 i = 1⟩
  let ch : Channel (model n) := fun q =>
    ((List.range (erase + 1)).map (fun t => digit tape 2 (3 * q.val + t) = 1),
     ⟨digit payload 4 q.val, Nat.mod_lt _ (by decide)⟩)
  return (p, w, ch)

def parseRounds (n : Nat) : Nat → List Nat → Except String (List (Round (model n)))
  | 0, [] => pure []
  | 0, _ => throw "extra round fields"
  | k+1, xs => do
    let r ← parseRound n (xs.take 15)
    let rs ← parseRounds n k (xs.drop 15)
    return r :: rs

def mask (ws : List Nat) := (ws.map (2 ^ ·)).sum

def audit (n b : Nat) (rs : List (Round (model n))) : List Nat := Id.run do
  let m := model n
  let (loss, spend) := runEpisode m b rs
  let mut out := [loss, spend, runRegret m b rs, episodeCertificate m b rs]
  let mut budget := b
  for (p, w, tape) in rs do
    let c := candidates m p
    let q := choose m p budget
    let step := runStep m p budget tape
    let received := match q with
      | some k => if (firstDelivery (tape k).1 (p.eraseCap + 1)).isSome then
          (tape k).2.val + 1 else 0
      | none => 0
    let offered := List.ofFn fun k : Fin m.queryCount => checkRisk m p k
    out := out ++ [budget, mask c, bestAction m p.goal c, passiveRisk m p,
      mask ((admissibleChecks m p budget).map Fin.val), q.elim 0 (fun k => k.val+1),
      offerRisk m p q, received, step.attempts, step.spend, step.action,
      m.regret w p.goal step.action] ++ offered
    budget := budget - step.spend
  return out

def line (s : String) : Except String String := do
  let vals ← (s.trimAscii.toString.splitOn " ").mapM fun t =>
    match t.toNat? with
    | some v => pure v
    | none => throw ("invalid integer: " ++ t)
  let n :: b :: k :: v := vals | throw "missing header"
  let rs ← parseRounds n k v
  return String.intercalate " " ((audit n b rs).map toString)

end F4D1

def main : IO Unit := do
  let stdin ← IO.getStdin
  let stdout ← IO.getStdout
  repeat
    let s ← stdin.getLine
    if s.isEmpty then break
    match F4D1.line s with
    | .error msg => throw (IO.userError msg)
    | .ok v => stdout.putStrLn v
