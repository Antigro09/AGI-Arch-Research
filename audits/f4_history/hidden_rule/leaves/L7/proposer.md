# L7 · `local_lower_bound` — proposer report

- Status: PROVED by the proposer (no placeholder left). Not yet reviewed by the
  falsifier or the verifier; the node is NOT marked solved here.
- File changed (the only one): `src/F4HRLocal.lean`
- Statement discharged: `theorem local_lower_bound : LocalTarget` (theorem line
  unchanged, now line 264). `LocalAt` / `LocalTarget` are in
  `src/F4HRStatements.lean`; `roundLoop`, `runResetFrom`, `runReset`, `score`,
  `tallyFrom`, `tallyReset`, `cost`, `mistakeAt` in `src/F4HRModel.lean`;
  `segDisagree`, `disagreeAt` in `src/F4HRSpec.lean`. None of these files was
  edited (`shasum -a 256 -c audits/f4_history/hidden_rule/frozen.sha256`: all OK).
- Toolchain: Lean 4.34.0 (commit 293d5d0c), Lake 5.0.0, core library only.
- Assumptions used: none beyond the statement. No premise on the policy, the
  caps, the family or the two rule sequences. `[DecidableEq O]` is not used.
- The file header was changed from "LEAF, OPEN (blueprint placeholder, not a
  proof)" to "LEAF, PROPOSED (Strategy A; awaiting falsifier and verifier)",
  the same convention as `src/F4HRDistinct.lean`.

## Strategy

Strategy A. Strategy B was not needed and was not attempted.

Write `μ` for any number with `μ ≤ 2c`, `μ ≤ 2w`, `μ ≤ m` (instantiated at the
end with `min (2c) (min (2w) m)`), and `S t prev seen rounds` for
`segDisagree (disagreeAt fam ρ₁ ρ₂) t prev seen rounds`.

`L7.main` is one induction on the round list, for both runs at once,
generalised over the index `t`, the two remaining budgets `b₁ b₂`, the previous
layout `prev`, the two histories `h₁ h₂` and the flag `seen`:

    (seen = true ∨ h₁ = h₂) →
      S t prev seen rounds * μ ≤
        cost (tallyFrom ρ₁ rounds t (runResetFrom ρ₁ rounds t b₁ prev h₁)) +
        cost (tallyFrom ρ₂ rounds t (runResetFrom ρ₂ rounds t b₂ prev h₂))

The two budgets are universally quantified and never compared, so the fact
that `runReset` does not restore the budget costs nothing.

Step `rd :: rest`. Let `seen'`, `g₁`, `g₂` be the flag and the two histories
after the layout test of `segDisagree` / `runResetFrom`. The invariant
survives the test: if `prev = some rd.layout` nothing changes; otherwise
`seen' = false` and `g₁ = g₂ = []`.

1. `seen' = true`. The round is not counted. Induction hypothesis with
   `seen = true`; this round's cost is dropped.
2. `seen' = false`, so `g₁ = g₂`. `L7.round_dich` (no induction: one unfolding
   of `roundLoop` at the common history) gives `L7.Dich lg₁ lg₂`:
   - (E) same closing history and same decision: the policy closed the round at
     the common history, or asked a probe that was refused in both worlds;
   - (CC) a paid check in both worlds: the probe was answered in both;
   - (CW) / (WC) a paid check in one world, and the other world refused the
     same request (budget exhausted there) and waits.
   `L7.round_cost` turns this into: (E') the closing histories are equal, and
   if the required actions differ in this round the round costs at least `μ`
   (a common wait costs `2w`; a common action is wrong in at least one world
   and costs `m`); or (P) the round costs at least `μ` outright (`2c`, or
   `c + w ≥ μ` because `2μ ≤ 2c + 2w`).
   - Required actions differ at `t`: the segment is counted here
     (`S = 1 + S' true`), the round costs at least `μ` in both (E') and (P),
     induction hypothesis with `seen = true`.
   - They do not differ, (E'): induction hypothesis with `seen = false` and the
     equal closing histories.
   - They do not differ, (P): the histories may have parted. The round has
     paid `μ`; `L7.seg_le` gives `S' false ≤ 1 + S' true`, and the induction
     hypothesis with `seen = true` covers `S' true`. This is the banked credit
     of the blueprint, encoded by setting the flag instead of carrying a number.

Root: `L7.main` at `t = 0`, `b₁ = b₂ = B`, `prev = none`, `h₁ = h₂ = []`,
`seen = false`, invariant by `Or.inr rfl`. `runReset` and `tallyReset` unfold
to this by definitional unfolding (`exact`).

## Helper declarations (all in `namespace F4HiddenRule.L7`)

| Name | Kind | Statement | Axioms |
| --- | --- | --- | --- |
| `cost_add` | theorem | `cost m w c (a.add b) = cost m w c a + cost m w c b` | `propext`, `Quot.sound` |
| `seg_le` | theorem | `segDisagree d t prev seen rounds ≤ 1 + segDisagree d t prev true rounds` | `propext`, `Quot.sound` |
| `asked_le` | theorem | `asked.length ≤ (roundLoop π answer legal fuel budget h asked).asked.length` | `propext`, `Quot.sound` |
| `Dich` | def (a `Prop`) | the four-way disjunction (E) / (CC) / (CW) / (WC) on two round logs | — |
| `round_dich` | theorem | `Dich (roundLoop π ans₁ legal fuel b₁ h []) (roundLoop π ans₂ legal fuel b₂ h [])` | `propext`, `Quot.sound` |
| `round_cost` | theorem | `Dich lg₁ lg₂ →` (E') `∨` (P), under `μ ≤ 2c`, `μ ≤ 2w`, `μ ≤ m` | `propext`, `Quot.sound` |
| `main` | theorem | the generalised statement above | `propext`, `Quot.sound` |

`Dich` is a transparent definition of a proposition, used only to name the
disjunction; it is not part of the statement of `local_lower_bound`.
Tactics used: `simp`, `simp only`, `simpa`, `omega`, `induction`, `cases`,
`rcases`, `by_cases`, `generalize`, `subst`, `rw`, `refine`, `exact`,
`unfold`, `left`, `right`, `intro`, `have`. No `decide`, no `grind`, no
options set, no attributes.

## Commands and exact output

Run from the repository root. `lake build` was not run.

Command 1:

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRLocal.lean
```

Output: (empty). Exit code: 0.

Command 2:

```
(cat src/F4HRLocal.lean; echo '#print axioms F4HiddenRule.local_lower_bound') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

Output:

```
'F4HiddenRule.local_lower_bound' depends on axioms: [propext, Quot.sound]
```

Exit code: 0. `Classical.choice` is not used.

Command 3 (forbidden tokens):

```
grep -nE "sorry|admit|native_decide|decide \+native|bv_decide|axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option|debug\.|skipKernel" src/F4HRLocal.lean
```

Output: (empty). Exit code: 1 (no match).

Command 4:

```
shasum -a 256 src/F4HRLocal.lean
```

Output:

```
a81aaaae3b79b9ca7e8f53335e6d59e8a0980e6742b52505cabe532f9d4a4ae9  src/F4HRLocal.lean
```

(The skeleton with the placeholder was
`4f3cfa77abd8de4637beb5e2bbe7dea1123c5bc0bddaecf76cce48ab18b2be13`, as recorded
in `audits/f4_history/hidden_rule/skeleton_leaves.sha256`.)

## Checks made outside the leaf file (not part of the proof)

Appended to the file on stdin, same command as Command 2; all accepted with
exit code 0 and no output other than the axiom traces above.

- `example : LocalTarget := local_lower_bound` — the theorem has the frozen type.
- Non-vacuity. With `famT : Fam Bool Unit Bool Unit Bool := ⟨[true, false], fun r _ => r, fun r _ => r, [()]⟩`
  and `rdsT := [⟨0, (), [()], []⟩, ⟨0, (), [()], []⟩, ⟨1, (), [()], []⟩]`:
  `segDisagree (disagreeAt famT (fun _ => true) (fun _ => false)) 0 none false rdsT = 2`
  by `decide`, so the left-hand side is not identically zero.
- Tightness at `2c`. The policy

  ```
  def polT : Policy Unit Bool Unit Bool
    | .reply _ o :: _ => .act o
    | [.start _ _ _ _] => .probe ()
    | .start _ _ _ _ :: .reply _ o :: _ => .act o
    | _ => .wait
  ```

  has `tallyReset famT 5 5 polT ⟨rdsT, fun _ => true⟩ = ⟨0, 0, 2⟩` and the same
  in the other world (both by `decide`): total cost `4c = 2 * (2c)`, equal to
  the bound whenever `2c ≤ min (2w) m`. With `B = 1` the tally is `⟨0, 1, 1⟩`
  (the second segment cannot be bought and the policy waits there).

## What a reviewer should look at

- The invariant of `L7.main` is `seen = true ∨ h₁ = h₂`, and the root instance
  discharges it with `h₁ = h₂ = []`; it is not a premise on the policy or the
  world.
- `L7.round_dich` starts both runs with the SAME fuel `k` and the SAME history
  but DIFFERENT budgets and answers; branch (CW)/(WC) is exactly the
  "answered in one world, refused in the other" case of the task note.
- In case (E) the two logs may have different `asked` lists only in the sense
  that both are `[]`; nothing in the proof relies on the `asked` lists or the
  remaining budgets being equal.
- Non-terminal `simp` calls are followed by `omega`; they compile under
  `-DwarningAsError=true` on this toolchain but are not pinned with
  `simp only`.

## Remaining blockers

None for this leaf. The root build (`lake build`) was not run, by instruction.
