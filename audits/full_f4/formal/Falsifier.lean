import F4Target

/-! F4 falsifier. Inputs and expected receipts are authored independently of
the proofs. Check the actual target implementation, without importing proof
modules or relying on any leaf to show the cases pass. -/

namespace F4Falsifier
open F4Grounding

def worlds := doorModel.worlds

abbrev m (price : Nat := 2) : Model (Bool × Bool) Bool Bool Unit where
  worlds := worlds
  defaultAction := false
  actions := [true]
  expected w epoch id := if id < 2 then (w.1 != (epoch % 2 == 1)) else w.2
  regret w _ a := if a == w.1 then 0 else 9
  queryCount := 3
  queryPrice _ := price
  replyCount := 2
  reply w q := if q.val == 0 then (if w.2 then 1 else 0) else (if w.1 then 1 else 0)

def pkt (epoch cap erasures : Nat) (legal : List Nat)
    (groups : List (List (Nat × Option Bool))) : Packet Bool Unit :=
  ⟨epoch, (), groups, cap, erasures, legal⟩

def sourceTests : List Bool :=
  let p := pkt 0 1 1 [1] [[(0, some false), (1, some false)], [(2, none)]]
  let dup := {p with groups := [[(0, some false),(0, some false),(1, some false)], [(2, none)]]}
  let two := {p with groups := [[(0, some false),(1, some false)],[(2, some false)]]}
  let strict := {p with faultCap := 0}
  let swapped := {strict with epoch := 1}
  let empty := {strict with groups := [[(0, some true), (0, some false)]]}
  let absent := {strict with groups := [[], [(1, none), (2, none)]]}
  [ candidates (m 2) p == worlds,
    candidates (m 2) dup == worlds,
    badGroups (m 2) dup (true,true) == 1,
    badGroups (m 2) two (true,true) == 2,
    candidates (m 2) two == [(false,false),(false,true),(true,false)],
    candidates (m 2) strict == [(false,false),(false,true)],
    candidates (m 2) swapped == [(true,false),(true,true)],
    candidates (m 2) empty == [],
    candidates (m 2) absent == worlds,
    bestAction (m 2) () [] == false, passiveRisk (m 2) empty == 0,
    choose (m 2) empty 20 == none, bestAction (m 2) () worlds == false,
    robustRisk (m 2) () worlds false == 9, robustRisk (m 2) () worlds true == 9 ]

def offers : List Bool :=
  let p := pkt 0 0 1 [999,0,2,1,1] []
  let ids := fun b => (choose (m 2) p b).map Fin.val
  [ (legalQueries (m 2) p |>.map Fin.val) == [0,1,2],
    (legalQueries (m 2) {p with legalIds := [99]}).isEmpty,
    choose (m 2) {p with legalIds := []} 20 == none,
    ids 3 == none, ids 4 == some 1, ids 20 == some 1,
    postRisk (m 2) p 0 == 9, postRisk (m 2) p 1 == 0,
    answerCell (m 2) worlds 0 0 == [(false,false),(true,false)],
    answerCell (m 2) worlds 1 2 == [], answerCell (m 2) worlds 1 1 == [(true,false),(true,true)],
    choose (m 2) {p with legalIds := [0]} 20 == none,
    choose (m 0) {p with legalIds := [0]} 0 == none,
    (choose (m 0) p 0 |>.map Fin.val) == some 1,
    choose (m 9) {p with eraseCap := 0} 9 == none ]

def receipts : List Bool :=
  let step := fun e b availability payload =>
    let o := runStep (m 2) (pkt 0 0 e [1] []) b (fun _ => (availability,payload))
    (o.action,o.attempts,o.spend)
  [ firstDelivery [true] 0 == none, firstDelivery [] 2 == none,
    firstDelivery [false,true] 1 == none, firstDelivery [false,false,true] 3 == some 3,
    step 0 2 [true] 1 == (true,1,2), step 0 2 [false,true] 1 == (false,1,2),
    step 2 6 [false,false,true] 1 == (true,3,6), step 2 6 [] 1 == (false,0,0),
    step 2 6 [false] 1 == (false,1,2), step 2 6 [false,false,false,true] 1 == (false,3,6),
    step 2 5 [true] 1 == (false,0,0), step 1 4 [true,false] 0 == (false,1,2),
    step 1 4 [true,false] 1 == (true,1,2),
    doorModel.regret (true,false) () (step 1 4 [true,false] 0).1 + 2 >
        offerRisk (m 2) (pkt 0 0 1 [1] []) (some 1) ]

/- Each marker specifies the public input tape and the world privately scored.
0 is correctly identified, 1 violates the group cap, 2 is correctly delivered,
3 is a stale delivered reply, 4 exhausts retries, 5 is a *false positive* flag
on a correctly identified context. Packet epochs provide distinct round IDs. -/
def markers : List Nat := [0,1,2,3,4,5]

def flagged (k : Nat) : Bool := k == 1 || k == 3 || k == 4 || k == 5

def item (k : Nat) : Round doorModel :=
  let sparse := k == 0 || k == 1 || k == 5
  let group := if sparse then [[(0, some false), (1, some false)]] else []
  let p : Packet Bool Unit := ⟨k, (), group, 0, 1, [0]⟩
  let lock := k != 0 && k != 5
  let ready := if k == 4 then [false,false,true] else [true]
  let value : Fin 2 := if k == 3 || !lock then 0 else 1
  (p,(lock,false),fun _ => (ready,value))

/-- Independent small ledger on the six specified contexts. -/
def expected : Nat → List Nat → Nat × Nat × Nat × Nat
  | _, [] => (0,0,0,0)
  | b, k :: rest =>
    let ambiguous := k == 2 || k == 3 || k == 4
    let buy := ambiguous && b >= 4
    let spend := if buy then (if k == 4 then 4 else 2) else 0
    let regret := if k == 1 || (ambiguous && !(buy && k == 2)) then 9 else 0
    let certificate := if buy then 4 else if ambiguous then 9 else 0
    let cap := if flagged k || ambiguous then 9 else 0
    let (r,s,c,l) := expected (b-spend) rest
    (regret+r,spend+s,certificate+c,cap+l)

def episodeCase (b : Nat) (ks : List Nat) : Bool :=
  let rs := ks.map item
  let got := runEpisode doorModel b rs
  let (regret,spend,cert,cap) := expected b ks
  let flag := fun (r : Round doorModel) => flagged r.1.epoch
  let actualFlagged := (rs.map fun r => if flag r then 9 else passiveRisk doorModel r.1).sum
  got == (regret+spend,spend) && runRegret doorModel b rs == regret &&
    episodeCertificate doorModel b rs == cert && actualFlagged == cap &&
    spend <= b && regret + spend <= cap + b &&
    (ks.any flagged || regret + spend <= cert)

def episodes := (List.range 10).flatMap fun b => markers.flatMap fun i =>
  markers.flatMap fun j => markers.map fun k => episodeCase b [i,j,k]

def passiveCases : List Bool :=
  let loss := doorModel.regret
  let witness := fun a => max (loss (false,false) () a) (loss (true,false) () a)
  let paid := fun w =>
    runStep doorModel aliasPacket 4 (fun q => ([false,true],doorModel.reply w q))
  [witness false == 9, witness true == 9, passiveRisk doorModel aliasPacket == 9,
    doorModel.reply (true,false) ⟨0,by decide⟩ == doorModel.reply (true,true) ⟨0,by decide⟩,
    (paid (true,false)).action != (paid (false,false)).action,
    (paid (false,true)).spend == 4,
    -- A verification can lose pointwise to a lucky passive action.
    (paid (false,true)).spend + loss (false,true) () (paid (false,true)).action >
        loss (false,true) () false]

#guard passiveCases.all id
#guard sourceTests.all id
#guard offers.all id
#guard receipts.all id
#guard episodes.length == 2160 && episodes.all id
#guard runEpisode doorModel 4 [item 0,item 3] == (11,2)
#guard episodeCertificate doorModel 4 [item 0,item 3] == 4
#guard runEpisode doorModel 4 [item 0,item 1] == (9,0)
#guard episodeCertificate doorModel 4 [item 0,item 1] == 0
#eval (sourceTests.length, offers.length, receipts.length, passiveCases.length, episodes.length, episodes.count false)

end F4Falsifier
