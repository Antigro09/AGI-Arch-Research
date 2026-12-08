# H1 · `distinct_spec` — proposer report

- Status: PROVED by the proposer (no placeholder left). Not yet reviewed by the
  falsifier or the verifier; the node is NOT marked solved here.
- File changed (the only one): `src/F4HRDistinct.lean`
- Statement discharged: `theorem distinct_spec : DistinctTarget` (theorem line
  unchanged). `DistinctTarget` / `DistinctFacts` are in `src/F4HRStatements.lean`;
  `insertNew`, `distinct` are in `src/F4HRPolicy.lean`. Neither file was edited
  (their sha256 still match `audits/f4_history/hidden_rule/frozen.sha256`).
- Toolchain: Lean 4.34.0, core library only.

## Strategy

Strategy A. Strategy B was not needed and was not attempted.

- `mem`: induction on the list; the step rewrites with `mem_insertNew`
  (`b ∈ insertNew a l ↔ b = a ∨ b ∈ l`, by splitting the `if a ∈ l`).
- `nodup`: induction on the list; the step is `nodup_insertNew` (split the `if`;
  the new head is added only when it is not a member, so `List.nodup_cons` applies).
- `mono`: core lemma `List.Nodup.length_le_of_subset` applied to
  `distinct l₁ ⊆ distinct l₂`, with `nodup` for `distinct l₁` and `mem` used in
  both directions to transport the premise `∀ a ∈ l₁, a ∈ l₂`.

## Helper lemmas (all in `namespace F4HiddenRule.H1`)

| Name | Statement | Axioms |
| --- | --- | --- |
| `mem_insertNew` | `b ∈ insertNew a l ↔ b = a ∨ b ∈ l` | `propext` |
| `mem_distinct` | `a ∈ distinct l ↔ a ∈ l` | `propext` |
| `nodup_insertNew` | `l.Nodup → (insertNew a l).Nodup` | `propext` |
| `nodup_distinct` | `(distinct l).Nodup` | `propext` |
| `length_distinct_mono` | `(∀ a ∈ l₁, a ∈ l₂) → (distinct l₁).length ≤ (distinct l₂).length` | `propext`, `Classical.choice`, `Quot.sound` |

`Classical.choice` and `Quot.sound` enter only through the core lemma
`List.Nodup.length_le_of_subset`. Tactics used: `unfold`, `split`, `rename_i`,
`constructor`, `intro`, `cases`, `exact`, `induction`, `show`, `rw`, `apply`.
No `simp`, `decide`, `omega` or `grind`; no options are set.

## Commands and exact output

Run from the repository root. `lake build` was not run.

Command 1:

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRDistinct.lean
```

Output: (empty). Exit code: 0.

Command 2:

```
(cat src/F4HRDistinct.lean; echo '#print axioms F4HiddenRule.distinct_spec') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

Output:

```
'F4HiddenRule.distinct_spec' depends on axioms: [propext, Classical.choice, Quot.sound]
```

Exit code: 0.

## Additional checks

- Forbidden-token scan, exit code 1 (no match):
  `grep -nE "sorry|admit|native_decide|decide \+native|bv_decide|axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option" src/F4HRDistinct.lean`
- Type ascription appended on stdin, accepted:
  `#check (F4HiddenRule.distinct_spec : F4HiddenRule.DistinctTarget)`
- Concrete sanity evaluations appended on stdin, both accepted by `decide`:
  `distinct [1, 2, 1, 3, 2] = [1, 3, 2]` and `(distinct [1, 2, 1, 3, 2]).length = 3`.

## Checksum

```
shasum -a 256 src/F4HRDistinct.lean
3f7dbcdfed6f3c910fed2122848d91efe42fcb1d7b42d7c7dc9406ff7e77e2f7  src/F4HRDistinct.lean
```

(Skeleton value in `audits/f4_history/hidden_rule/skeleton_leaves.sha256` was
`b81b85c10360bb86d931604881929bb37415579cb7204d5166d0c9f1557e24c0`; the change is expected.)

## Notes for the reviewer

- The module docstring's status line was changed from "LEAF, OPEN (blueprint
  placeholder, not a proof)" to "LEAF, PROPOSED (Strategy A; awaiting falsifier
  and verifier)" and one line "Strategy used: A." was added. Nothing else in
  the header changed.
- The helper lemmas are public inside `F4HiddenRule.H1`; any other leaf module
  that wants them must import `F4HRDistinct`.
- Remaining blockers: none known. The full `lake build` of the root and the
  verifier's independent axiom trace are still outstanding.
