# L10 · `instance_facts` — proposer report

## Status

PROVED (proposer claim; falsifier and verifier have not run; node not marked solved, `ROADMAP.md` untouched).

- Statement discharged: `theorem instance_facts : InstanceOf groundFam` in `src/F4HRInstanceProof.lean`. The theorem line is unchanged.
- No field evaluates to `false`.
- Axioms of the exact theorem: `propext` only.
- Changed path: `src/F4HRInstanceProof.lean` (only file edited). This report is the only other file written in the repository.
- Assumptions: none. `InstanceOf groundFam` is a closed statement; nothing was restated, weakened or re-parameterised.
- Toolchain: Lean 4.34.0 (commit 293d5d0c0c3f3dded4688b3ccd6a33939ac5102b), core only. Repository HEAD `b442c41` (the hidden-rule files are untracked on top of it).

## How each field was closed

Strategy A in its plainest form. The structure is built by name with `exact { field := by decide, … }`; each of the twenty-one fields is closed by one plain `decide`. No `show`, no `simp`, no `decide +kernel`, no `set_option` (default `maxRecDepth`), no helper lemma. `groundFam` unfolds to `ground` by delta reduction, so no `show` was needed. Strategy B was not used.

`decide` produces `of_decide_eq_true (Eq.refl true)`, which the kernel accepts only by reducing the `Decidable` instance to `true`; no compiled evaluation is involved.

| # | field | tactic | value the definitions compute |
|---|---|---|---|
| 1 | `shape` | `decide` | `fam.rules.length = 6`, `bench ≠ track` |
| 2 | `probes` | `decide` | `tint` replies 0 for all six rules; `useful` = false / true / true for `tint` / `mass` / `drag` |
| 3 | `duplicated` | `decide` | `bad = 1`, `rawBad = 3` |
| 4 | `contract` | `decide` | holds for (1,0), (1,1), (2,0), (2,1) |
| 5 | `covered` | `decide` | true |
| 6 | `offContract` | `decide` | `Contract` false for (4,0), (4,1) |
| 7 | `tallies` | `decide` | ⟨0, 1, 2⟩ for all four in-contract rules |
| 8 | `ambiguous` | `decide` | `ambCount = 1` for all four |
| 9 | `offTallies` | `decide` | ⟨0, 3, 4⟩ for (4,0), (4,1) |
| 10 | `budgetBinds` | `decide` | ⟨0, 6, 1⟩ |
| 11 | `naiveErrs` | `decide` | ⟨6, 0, 1⟩ |
| 12 | `naiveDup` | `decide` | raw candidates `[(1,0),(1,1)]` vs four rules; `cands` equal (four rules) on both packets |
| 13 | `switch` | `decide` | ⟨1, 3, 4⟩; mistake rounds `[3]` |
| 14 | `switchBinds` | `decide` | ⟨1, 5, 2⟩ |
| 15 | `pair` | `decide` | `agreeFrom = true`, `disagreeCount = 3`, both contracts hold, `ambCount = 3` and `3` |
| 16 | `pairTallies` | `decide` | ⟨0, 3, 1⟩ twice |
| 17 | `pairTwoRule` | `decide` | ⟨0, 3, 0⟩ twice |
| 18 | `segments` | `decide` | 6 |
| 19 | `wiped` | `decide` | ⟨0, 6, 5⟩ twice |
| 20 | `reuse` | `decide` | ⟨0, 0, 1⟩ twice; `segDisagree = 5` |
| 21 | `needle` | `decide` | length 4; contract holds; ⟨0, 0, 3⟩ |

The values in the last column were first read off with `#eval` in a scratch file as a pre-screen for a false field. That scratch evaluation is not part of the proof and nothing in the leaf file depends on it.

## Commands and exact output

Run from the repository root. `lake build` was not run, as instructed.

Command 1 (leaf check):

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRInstanceProof.lean
```

Output: none. Exit code: 0. Elapsed (`/usr/bin/time -p`): real 0.49 s, user 0.42 s, sys 0.07 s.

Command 2 (axiom trace):

```
(cat src/F4HRInstanceProof.lean; echo '#print axioms F4HiddenRule.instance_facts') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

Output:

```
'F4HiddenRule.instance_facts' depends on axioms: [propext]
```

Exit code: 0.

## File hash

```
shasum -a 256 src/F4HRInstanceProof.lean
b2cdb9de8bb5d95f3e5efbdee84678fc18cc0798ddb390efb2675b05428cffdd  src/F4HRInstanceProof.lean
```

## Additional checks run

- Forbidden-token scan, comments included:
  `grep -nE 'sorry|admit|native_decide|\+native|bv_decide|axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option|skipKernel' src/F4HRInstanceProof.lean`
  printed nothing (grep exit 1).
- Theorem line: `grep -n '^theorem instance_facts : InstanceOf groundFam := by$' src/F4HRInstanceProof.lean` prints line 30.
- Frozen inputs: `shasum -a 256 -c audits/f4_history/hidden_rule/frozen.sha256` reports OK for all seven entries (`lakefile.f4hidden.toml`, `F4HRModel`, `F4HRPolicy`, `F4HRSpec`, `F4HRInstance`, `F4HRStatements`, `F4HiddenRule`).
- Rejection sanity: in a scratch file, `fam.rules.length = 7 ∧ bench ≠ track` and the `tallies` field with `⟨0, 1, 3⟩` are both rejected with "Tactic `decide` proved that the proposition … is false", so the check does fail on a wrong value.
- Negative controls (scratch, not committed): 28 mutated field clauses, each proved false by `example : ¬ (…) := by decide`, exit 0 with no output. They cover every field except `offContract`, whose mutation is the control for `contract` (`¬ ∀ r ∈ fam.rules, Contract fam 1 (world mainRounds r) r`). Mutations used: rule count 5; `tint` useful / `mass` not useful; `bad = 3`, `rawBad = 1`; a context 5 outside `fam.ctxs` for `Covered`; `tallies` with ⟨0,0,2⟩ and ⟨0,1,1⟩; `ambCount = 0`; `offTallies`, `budgetBinds`, `naiveErrs`, `wiped` set to the in-contract tally ⟨0,1,2⟩; equal raw candidate lists; `switch` tally ⟨0,3,4⟩ and empty mistake list; `switchBinds` ⟨1,3,4⟩; `agreeFrom` for (2,0) vs (1,0); `disagreeCount = 2`; bench `ambCount = 2`; `pairTallies` ⟨0,3,0⟩; `pairTwoRule` ⟨0,3,1⟩; `segments = 5`; `reuse` tally ⟨0,1,0⟩ and segment count 6; needle contract for the out-of-class rule 4; needle tally ⟨0,0,2⟩.

## Notes for the reviewer

- The header comment of the leaf file was edited: the title line no longer says "OPEN (blueprint placeholder, not a proof)" and a paragraph describing the proof as written was added. The hash in `audits/f4_history/hidden_rule/skeleton_leaves.sha256` for this file will therefore differ, as expected for a discharged leaf.
- The whole file checks in about half a second. That is the real cost of the kernel evaluation on fixtures of six and eight rounds, not a sign of a skipped check; the rejection sanity test and the negative controls above confirm that wrong values are refuted.
- `propext` enters through the core list-membership instance `List.instDecidableMemOfLawfulBEq` (`#print axioms` on it gives `[propext]`), which the definitions use in `insertNew` (`a ∈ l`), `roundLoop` (`p ∈ legal`) and `Covered` (`rd.ctx ∈ fam.ctxs`). Checked on single clauses in scratch: `shape`, a bounded `∀ r ∈ list` and `segments` have no axioms at all; `duplicated`, `covered` and a tally have `[propext]`. `Classical.choice` and `Quot.sound` are not used.
- Not verified here: the full `lake build` of the library and the root assembly that consumes `instance_facts`. Those belong to the verifier.

## Remaining blockers

None for this leaf.
