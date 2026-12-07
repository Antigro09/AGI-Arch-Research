import Target

/-!
Line-oriented audit entry point for the fixed F1 adapter. Each invocation
starts with no learner. No clocks, truth labels, pending-report queue, or
random tape are arguments to the transition. A forward-only request can
supply the three checkpoint weight bits with no learning windows.

L width bits window0 window1    load a full checkpoint
S input0 input1                 advance each scope once
F bits                          evaluate a weight-only checkpoint

Bits are three characters in left/right/protected order. Windows use E01 in
chronological order, with '-' representing an empty list. A step additionally
accepts N for no new slot. Each reply is flushed before reading the next line.
-/
namespace F1Audit

open FrontierBlueprint FullFrontier

structure Bits where
  left : Bool
  right : Bool
  protectedBit : Bool

structure State where
  width : Nat
  bits : Bits
  leftVotes : List (Option Bool)
  rightVotes : List (Option Bool)

def bitChar (value : Bool) : Char := if value then '1' else '0'

def Bits.encode (b : Bits) : String :=
  String.ofList [bitChar b.left, bitChar b.right, bitChar b.protectedBit]

def bit? : Char → Option Bool
  | '0' => some false
  | '1' => some true
  | _ => none

def bits? (s : String) : Option Bits := do
  let [a,b,c] := s.toList | none
  return ⟨← bit? a, ← bit? b, ← bit? c⟩

def Bits.word (b : Bits) (k : Fin 3) : Bool :=
  match k.val with
  | 0 => b.left
  | 1 => b.right
  | _ => b.protectedBit

def signs (b : Bits) : String :=
  String.intercalate " " (([0, 1, 2] : List (Fin 3)).map
    (fun i => toString (signedWeight (b.word i))))

def vote? : Char → Option (Option Bool)
  | 'E' => some none
  | c => (bit? c).map some

def votes? (width : Nat) (s : String) : Option (List (Option Bool)) := do
  if s == "-" then return []
  if s.isEmpty then none else
    let xs ← s.toList.mapM vote?
    if xs.length ≤ width then some xs else none

def votesText (xs : List (Option Bool)) : String :=
  if xs.isEmpty then "-" else
    String.ofList (xs.map fun x => x.elim 'E' bitChar)

def input? (s : String) : Option (Option (Option Bool)) :=
  if s == "N" then some none else do
    let [c] := s.toList | none
    return some (← vote? c)

/-- Only a newly arrived full window proposes a signed-coordinate write.
    The scope window and proposed bit come from the actual proved adapter. -/
private def commit (width : Nat) (k : Fin 3) (w : MechanismWord 3)
    (arrived : Option (Option Bool)) (next : WindowAdapter) : MechanismWord 3 :=
  if arrived.isSome && next.votes.length == width then writeWeight w k next.weight else w

def State.step (s : State) (a b : Option (Option Bool)) : State :=
  let left := adapterStep s.width ⟨s.leftVotes, s.bits.left⟩ a
  let right := adapterStep s.width ⟨s.rightVotes, s.bits.right⟩ b
  let w := commit s.width 0 s.bits.word a left
  let w := commit s.width 1 w b right
  ⟨s.width, ⟨w 0, w 1, w 2⟩, left.votes, right.votes⟩

def State.reply (s : State) : String :=
  String.intercalate " " ["STATE", s.bits.encode, votesText s.leftVotes,
    votesText s.rightVotes, signs s.bits]

def command (state : Option State) (line : String) : Option (Option State × String) := do
  match line.splitOn " " with
  | ["L", widthText, weights, left, right] =>
    let width ← widthText.toNat?
    if width == 0 then none else
      let s : State := ⟨width, ← bits? weights, ← votes? width left, ← votes? width right⟩
      return (some s, s.reply)
  | ["S", left, right] =>
    let s ← state
    let newState := s.step (← input? left) (← input? right)
    return (some newState, newState.reply)
  | ["F", weights] =>
    return (state, "FORWARD " ++ signs (← bits? weights))
  | _ => none

end F1Audit

def main : IO UInt32 := do
  let stdin ← IO.getStdin
  let stdout ← IO.getStdout
  let mut state : Option F1Audit.State := none
  repeat
    let line ← stdin.getLine
    if line.isEmpty then return 0
    match F1Audit.command state line.trimAscii.toString with
    | none =>
      (← IO.getStderr).putStrLn "invalid F1 audit command or checkpoint"
      return 2
    | some (s, reply) =>
      state := s
      stdout.putStrLn reply
      stdout.flush
  return 0
