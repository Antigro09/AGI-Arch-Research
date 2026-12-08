# H2 · `select_spec` — proposer report

- Status: PROVED by the proposer (no placeholder left). Not yet reviewed by the
  falsifier or the verifier; the node is NOT marked solved here.
- File changed (the only one): `src/F4HRSelect.lean`
- Statement discharged: `theorem select_spec : SelectTarget` (theorem line
  unchanged). `SelectTarget` / `SelectFacts` are in `src/F4HRStatements.lean`;
  `agrees`, `candsBy`, `cands`, `actSplit`, `useful`, `cell`, `worstCell`,
  `pickProbe`, `consensus` are in `src/F4HRPolicy.lean`; `Supported` is in
  `src/F4HRSpec.lean`. None of these files was edited (their sha256 still match
  `audits/f4_history/hidden_rule/frozen.sha256`, checked with `shasum -a 256 -c`).
- Toolchain: Lean 4.34.0, core library only.
- No field was found false. No counterexample is reported.

## Strategy

Strategy A. Strategy B was not needed and was not attempted.

- `mem_cands`: `simp only` with `cands`, `candsBy`, `Supported`, `agrees`,
  `List.mem_filter`, `Bool.and_eq_true`, `List.all_eq_true`, `decide_eq_true_eq`.
- `cands_reply`: `List.filter_filter`, `List.all_cons`, then `List.filter_congr`
  and `Bool.and_assoc`.
- `useful_spec`: `simp only` with `useful`, `actSplit`, `List.any_eq_true`,
  `Bool.and_eq_true`, `decide_eq_true_eq`.
- `shrink`: rewrite with `cands_reply`; `useful_spec` gives two candidates with
  different replies to `p`; case split on whether the first replies `o`; the one
  that does not is a member rejected by the filter, so `length_filter_lt` applies.
- `pick_some` / `pick_none`: `pickProbe_eq` (by `rfl`) exposes the fold of
  `step`; `foldl_step_none_some` gives membership in the filtered menu
  (`List.mem_filter` then gives both conjuncts); `foldl_step_none_none` gives
  that the filtered menu is empty, so no legal probe is useful.
- `consensus_some`: cases on the list; `split` on the `if`; the head is `rfl`,
  a tail member by `List.all_eq_true`.
- `consensus_none`: cases on the list; `split` on the `if`;
  `exists_of_all_ne_true` gives a tail member whose action differs from the head's.

## Helper declarations (all in `namespace F4HiddenRule.H2`)

| Name | Statement | Axioms |
| --- | --- | --- |
| `length_filter_lt` | `a ∈ l → q a = false → (l.filter q).length < l.length` | `propext` |
| `exists_of_all_ne_true` | `¬ l.all q = true → ∃ a ∈ l, q a = false` | `propext` |
| `step` (a `def`) | the function folded by `pickProbe`, for an arbitrary score `α → Nat` | none |
| `foldl_step_some` | `∃ p, l.foldl (step score) (some q) = some p ∧ (p = q ∨ p ∈ l)` | `Quot.sound` |
| `foldl_step_none_some` | `l.foldl (step score) none = some p → p ∈ l` | `Quot.sound` |
| `foldl_step_none_none` | `l.foldl (step score) none = none → l = []` | `Quot.sound` |
| `pickProbe_eq` | `pickProbe fam cs legal = (legal.filter (useful fam cs)).foldl (step (worstCell fam cs)) none` | none (`rfl`) |
| `mem_cands` | field `mem_cands` | `propext`, `Quot.sound` |
| `cands_reply` | field `cands_reply` | `propext` |
| `useful_spec` | field `useful_spec` | `propext`, `Quot.sound` |
| `shrink` | field `shrink` | `propext`, `Quot.sound` |
| `pick_some` | field `pick_some` | `propext`, `Quot.sound` |
| `pick_none` | field `pick_none` | `propext`, `Quot.sound` |
| `consensus_some` | field `consensus_some` | `propext`, `Quot.sound` |
| `consensus_none` | field `consensus_none` | `propext` |

`step` is the only new definition. It is tied to the frozen `pickProbe` by
`pickProbe_eq`, whose proof is `rfl`. The per-field lemmas take only the
decidable-equality instances their definitions need (`[DecidableEq O]` for the
candidate lemmas, `[DecidableEq A]` for the consensus lemmas, both for the rest);
`select_spec` introduces the three instances of `SelectTarget` and fills the
structure with them. No options are set. `Classical.choice` is not used.

## Commands and exact output

Run from the repository root. `lake build` was not run.

Command 1:

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRSelect.lean
```

Output: (empty). Exit code: 0.

Command 2:

```
(cat src/F4HRSelect.lean; echo '#print axioms F4HiddenRule.select_spec') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

Output:

```
'F4HiddenRule.select_spec' depends on axioms: [propext, Quot.sound]
```

Exit code: 0.

## Additional checks

- Forbidden-token scan of `src/F4HRSelect.lean` (the list in the leaf rules,
  plus `set_option`), with `grep -n -E`: no match.
- `grep -n "select_spec" src/F4HRSelect.lean`: the theorem line is
  `theorem select_spec : SelectTarget := by`, at line 212.
- No other `src/F4HR*.lean` module or `src/F4HiddenRule.lean` declares or uses a
  name in `F4HiddenRule.H2` (grep: no match).
- Scratch file (outside the repository): `example : F4HiddenRule.SelectTarget :=
  F4HiddenRule.select_spec` elaborates; on the fixtures of `F4HRInstance`,
  `pickProbe fam fam.rules [Probe.tint, Probe.mass, Probe.drag] ≠ none`,
  `pickProbe fam fam.rules [Probe.tint] = none` and
  `(cands fam 1 ⟨[], []⟩).length = 6` hold by `decide`, so both branches of the
  pick lemmas and the candidate lemmas are exercised by non-empty data.

## File hash

```
shasum -a 256 src/F4HRSelect.lean
ad51cd5047b8d481f6b07b7136afa326182f554ca2c4b6066f6fa71fb2394581  src/F4HRSelect.lean
```

## For the reviewer

- `pickProbe_eq` is by `rfl` between the anonymous `match` in `pickProbe` and
  the `match` in `H2.step`. It is kernel-checked; if a future edit of `pickProbe`
  changes the folded function, this is the lemma that will stop compiling.
- An earlier draft of `consensus_none` used `simp` with `List.all_eq_false`,
  which brought in `Classical.choice`. It was replaced by the inductive helper
  `exists_of_all_ne_true`, so the final trace is `[propext, Quot.sound]`.
- Remaining blockers: none known. The root build and the node status are for the
  verifier and the orchestrator.
