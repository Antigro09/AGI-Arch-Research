# L1 · `runner_legal` — proposer report

- Status: PROVED by the proposer (no placeholder left). Not yet reviewed by the
  falsifier or the verifier; the node is NOT marked solved here.
- File changed (the only one): `src/F4HRRunner.lean`
- Statement discharged: `theorem runner_legal : RunnerTarget` (theorem line
  unchanged, now at line 320). `RunnerTarget` / `RunnerFacts` are in
  `src/F4HRStatements.lean`; `roundLoop`, `runFrom`, `run`, `score`,
  `tallyFrom`, `tally`, `Move.toDecision` are in `src/F4HRModel.lean`. Neither
  file was edited: the sha256 of `src/F4HRModel.lean`, `src/F4HRPolicy.lean`,
  `src/F4HRSpec.lean`, `src/F4HRInstance.lean` and `src/F4HRStatements.lean`
  still match `audits/f4_history/hidden_rule/frozen.sha256`, and their `.olean`
  files in `.lake/f4hidden/lib/lean/` are newer than the sources.
- Assumptions used: none. No premise on the policy, the family, the world or
  the caps was added; all eight fields are proved as stated.
- Toolchain: Lean 4.34.0, core library only.

## Strategy

Strategy A. It closed on the first compile. Strategy B was not needed and was
not attempted.

Inner induction (on the fuel of `roundLoop`, with budget, history and `asked`
generalised) proves one packaged invariant, `LoopInv`. Outer inductions (on the
round list of `runFrom`, with index, budget and history generalised) lift each
component to the episode. The history fact behind `replay` is carried as a
predicate on histories, `Replayed`, so it can be threaded through both loops.

Field by field:

| Field | Episode lemma | Round fact used |
| --- | --- | --- |
| `length` | `runFrom_length` | none |
| `budget` | `tallyFrom_checks_le` | `LoopInv.budget` at `asked = []`, then `omega` on `a + c ≤ b` from `a ≤ b`, `c ≤ b - a` |
| `perRound` | `runFrom_perRound` | `LoopInv.fuel` at `asked = []` |
| `legal` | `runFrom_legal` (index `t + i`, instantiated at `t = 0`) | `LoopInv.mem` at `asked = []` |
| `decision` | `runFrom_decision` | `LoopInv.decision` |
| `oneVerdict` | `tallyFrom_verdict` (for ANY log list, not only the runner's) | `score_verdict` |
| `replay` | `runFrom_replay` with `replayed_nil` | `LoopInv.replay`, `replayed_start`, `replayed_reply` |
| `prefixRun` | `runFrom_take` | none |

## Helper lemmas (all in `namespace F4HiddenRule.L1`)

| Name | Statement |
| --- | --- |
| `Replayed π h` (def, `Prop`) | `∀ p o h', (Event.reply p o :: h') <:+ h → π h' = .probe p` |
| `replayed_nil` | `Replayed π []` |
| `replayed_start` | `Replayed π h → Replayed π (.start layout ctx legal reports :: h)` |
| `replayed_reply` | `π h = .probe p → Replayed π h → Replayed π (.reply p o :: h)` |
| `LoopInv π answer legal fuel budget h asked lg` (structure, `Prop`) | fields `fuel : lg.asked.length ≤ asked.length + fuel`, `budget : lg.asked.length ≤ asked.length + budget`, `mem : ∀ po ∈ lg.asked, po ∈ asked ∨ (po.1 ∈ legal ∧ po.2 = answer po.1)`, `decision : lg.decision = (π lg.hist).toDecision`, `replay : Replayed π h → Replayed π lg.hist` |
| `roundLoop_inv` | `LoopInv π answer legal fuel budget h asked (roundLoop π answer legal fuel budget h asked)` for all `fuel budget h asked` |
| `runFrom_length` | `(runFrom fam k π rule rounds t b h).length = rounds.length` |
| `runFrom_perRound` | `∀ lg ∈ runFrom fam k π rule rounds t b h, lg.asked.length ≤ k` |
| `runFrom_legal` | `rounds[i]? = some rd → (runFrom fam k π rule rounds t b h)[i]? = some lg → ∀ po ∈ lg.asked, po.1 ∈ rd.legal ∧ po.2 = fam.resp (rule (t + i)) po.1` |
| `runFrom_decision` | `∀ lg ∈ runFrom fam k π rule rounds t b h, lg.decision = (π lg.hist).toDecision` |
| `runFrom_replay` | `Replayed π h → ∀ lg ∈ runFrom fam k π rule rounds t b h, Replayed π lg.hist` |
| `runFrom_take` | `runFrom fam k π rule (rounds.take n) t b h = (runFrom fam k π rule rounds t b h).take n` |
| `score_verdict` | `(score fam r rd lg).mistakes + (score fam r rd lg).waits ≤ 1` |
| `tallyFrom_verdict` | `(tallyFrom fam rule rounds t logs).mistakes + (tallyFrom fam rule rounds t logs).waits ≤ rounds.length` |
| `tallyFrom_checks_le` | `(tallyFrom fam rule rounds t (runFrom fam k π rule rounds t b h)).checks ≤ b` |

Tactics used: `intro`, `induction`, `cases`, `rcases`, `obtain`, `subst`,
`split`, `rename_i`, `refine`, `exact`, `have`, `rw`, `simp`, `simp only`,
`simpa`, `omega`, `rfl`. No `decide`, no `grind`, no options are set.

## Points a reviewer should look at

1. `mem` in `LoopInv` is a disjunction (`po ∈ asked ∨ …`), so it says something
   only about the pairs the call ADDS. `runFrom` always starts a round with
   `asked = []`, which is where the left disjunct is discharged
   (`runFrom_legal`, case `i = 0`).
2. `budget` needs `0 < budget` from the guard of `roundLoop` to turn
   `(budget - 1) + 1` back into `budget`; the proof takes it from `hc.2`.
   Truncated subtraction also appears in `runFrom` (`budget - lg.asked.length`);
   `tallyFrom_checks_le` uses `LoopInv.budget` to know the subtraction is exact.
3. `oneVerdict` is proved for an arbitrary log list (`tallyFrom_verdict`); it
   does not use the runner at all. It rests on `mistakeAt … .wait = false`.
4. `replay`: `Replayed` is preserved by `start` because a list headed by
   `Event.reply` cannot equal a list headed by `Event.start` (constructor
   clash, closed by `cases`), and the proof uses core
   `List.suffix_cons_iff : l₁ <:+ a :: l₂ ↔ l₁ = a :: l₂ ∨ l₁ <:+ l₂`.
5. The index shift in `legal` is `t + 1 + i = t + (i + 1)` (by `omega`), then
   `Nat.zero_add` at the top level.
6. `run`/`tally` are not unfolded by tactics in `runner_legal`; each field is
   closed by a term whose type matches up to unfolding `run`, `tally` and the
   projections of a `World` literal (definitional).

## Commands and exact output

Run from the repository root. `lake build` was not run.

Command 1:

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRRunner.lean
```

Output: (empty). Exit code: 0.

Command 2:

```
(cat src/F4HRRunner.lean; echo '#print axioms F4HiddenRule.runner_legal') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

Output:

```
'F4HiddenRule.runner_legal' depends on axioms: [propext, Quot.sound]
```

Exit code: 0. `Classical.choice` is not used.

Command 3 (forbidden-token scan; exit code 1 means no match):

```
grep -nE "sorry|admit|native_decide|decide \+native|bv_decide|axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option" src/F4HRRunner.lean
```

Output: (empty). Exit code: 1.

Command 4:

```
shasum -a 256 src/F4HRRunner.lean
```

Output:

```
ff270bc7fe467ba87150e13677d93c43fe361358e53a8f5b41bbf0ffc088cd5f  src/F4HRRunner.lean
```

## Extra checks (scratch, outside the repository; not part of the leaf file)

Appended to a copy of the leaf file on stdin, compiled with the same flags,
exit code 0:

```
open F4HiddenRule in
#check (runner_legal : RunnerTarget)
#print axioms F4HiddenRule.L1.roundLoop_inv

namespace L1Sanity
open F4HiddenRule
def greedy : Policy Unit Unit Nat Nat := fun _ => .probe 0
def fam : Fam Unit Unit Unit Nat Nat := ⟨[()], fun _ _ => (), fun _ p => p + 7, [()]⟩
def W : World Unit Unit Nat Nat :=
  ⟨[⟨0, (), [0], []⟩, ⟨0, (), [0], []⟩, ⟨0, (), [1], []⟩], fun _ => ()⟩
example : (run fam 3 2 greedy W).map (fun lg => lg.asked) =
    [[(0, 7), (0, 7)], [(0, 7)], []] := by decide
example : (tally fam 3 2 greedy W).checks = 3 := by decide
example : (tally fam 100 2 greedy W).checks = 4 := by decide
example : (run fam 3 2 greedy W).map (fun lg => lg.decision) =
    [.wait, .wait, .wait] := by decide
end L1Sanity
```

Output:

```
runner_legal : RunnerTarget
'F4HiddenRule.L1.roundLoop_inv' depends on axioms: [propext, Quot.sound]
```

These show the facts are not vacuous: a policy that requests a probe at every
history is answered, is stopped by the round cap (`k = 2`), by the episode
budget (`B = 3`) and by the menu (round 3 offers only probe `1`), and each
unanswered request closes the round as a wait.

## Remaining blockers

None for this leaf. Open for the pipeline: falsifier review, then the verifier's
`lake build` of the whole library and the axiom trace from the built module.
