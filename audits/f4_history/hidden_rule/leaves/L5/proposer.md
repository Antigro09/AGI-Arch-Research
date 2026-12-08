# L5 · `indistinguishable` — proposer report

## Status

PROVED (proposer claim; not yet reviewed by falsifier or verifier, node not marked solved).

- File changed: `src/F4HRIndist.lean` (the only file edited).
- Theorem line unchanged: `theorem indistinguishable : IndistTarget := by` (line 158).
- Statement not restated: the proof opens with `intro R X A P O _ _ _` and builds
  `IndistFacts R X A P O` field by field from `src/F4HRStatements.lean`.
- No counterexample found; none of the four fields is false.

## Strategy

Strategy A, as written in the leaf header. Strategy B was not needed.

1. `roundLoop` reads `answer p` only inside the branch guarded by `p ∈ legal`, so
   two reply tables that agree on the menu give the same round log (induction on
   fuel; budget, history and asked list universally quantified).
2. Induction on the round list of `runFrom`, with take length, round index,
   budget and history universally quantified. `agreeFrom` on `(rd :: rest).take (n+1)`
   unfolds to agreement on `rd.legal` plus `agreeFrom` on `rest.take n` at index
   `t + 1`. Step 1 makes the head log equal; then the tail call has the same
   budget and history on both sides, so the induction hypothesis applies. This
   gives `same` at index `0`, budget `B`, empty history.
3. `forced`: from `same`, entry `t` of both runs is equal (`List.getElem?_take_of_lt`).
   `rounds[t]? = some rd` gives `t < rounds.length`, and the run has one log per
   round, so entry `t` exists and is one common log `lg`. If `lg.decision` is a
   wait, both `waitIn` are true. If it is `act a`, then `a` cannot equal both
   `fam.act (ρ₁ t) rd.ctx` and `fam.act (ρ₂ t) rd.ctx` because those differ, so
   `mistakeIn` is true in one world.
4. `rules` and `switch` are `forced` once their agreement premise is turned
   into `agreeFrom … 0 (rounds.take (t + 1))` through a pointwise sufficient
   condition for `agreeFrom`.
   - `rules`: every probe of a round in `rounds.take (t + 1)` is in
     `legalUpTo rounds t` (`List.mem_flatMap`).
   - `switch`: at index `i < t` both sequences give `r`; at `i = t` the round is
     `rd` and the premise on `rd.legal` applies. The action premise is the
     hypothesis after reducing `if t < t then r else r'` to `r'`.

## Helper lemmas (all in `namespace F4HiddenRule.L5`)

| name | content |
| --- | --- |
| `roundLoop_congr` | `(∀ p ∈ legal, a₁ p = a₂ p) → roundLoop π a₁ legal fuel budget h asked = roundLoop π a₂ legal fuel budget h asked` |
| `runFrom_length` | `(runFrom fam k π ρ rounds t b h).length = rounds.length` |
| `runFrom_take` | `agreeFrom fam ρ₁ ρ₂ t (rounds.take n) = true → (runFrom fam k π ρ₁ rounds t b h).take n = (runFrom fam k π ρ₂ rounds t b h).take n` |
| `agreeFrom_of_forall` | pointwise agreement at every index `s + i` on `l[i]?` implies `agreeFrom fam ρ₁ ρ₂ s l = true` |
| `same_core` | field `same` for fixed types |
| `forced_core` | field `forced` for fixed types |

No other leaf module is imported. The only import is `F4HRStatements`.
No other file under `src/` contains `namespace L5` or `F4HiddenRule.L5`.

## Commands and exact output

Run from the repository root. `lake build` was not run.

### 1. File check

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRIndist.lean
```

Output: (empty). Exit code: 0.

### 2. Dependency trace

```
(cat src/F4HRIndist.lean; echo '#print axioms F4HiddenRule.indistinguishable') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

Output:

```
'F4HiddenRule.indistinguishable' depends on axioms: [propext, Quot.sound]
```

Exit code: 0. Both are in the accepted set; `Classical.choice` is not used.

### 3. Forbidden-token scan

```
grep -nE 'sorry|admit|native_decide|decide \+native|bv_decide|axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option' src/F4HRIndist.lean
```

Output: (empty). Exit code: 1 (no match), including comments.

### 4. Hash

```
shasum -a 256 src/F4HRIndist.lean
```

Output:

```
0d97e5c4bd821106f1d764f845d3348c18a50f252169083566ae7ae5d87a2d0f  src/F4HRIndist.lean
```

## Notes for the reviewer

- The check in command 1 uses the compiled interfaces already present in
  `.lake/f4hidden/lib/lean`. They were not rebuilt here. At the time of the
  check the compiled files for `F4HRModel`, `F4HRPolicy`, `F4HRSpec`,
  `F4HRInstance` and `F4HRStatements` were all newer than their sources, and the
  five sources matched `audits/f4_history/hidden_rule/frozen.sha256`. A full
  `lake build` by the verifier is still the authoritative check.
- The file header status line was changed from "OPEN (blueprint placeholder,
  not a proof)" to "PROPOSED (Strategy A; awaiting falsifier and verifier)", and
  a short list of the helpers was appended to the header. Nothing else in the
  header was changed.
- `agreeFrom_of_forall` is only a sufficient condition (one direction). The
  converse is not needed and is not proved.
- `forced_core` uses `rounds[t]? = some rd` twice: to get `t < rounds.length`
  (so the log at `t` exists) and to reduce the `match` in `mistakeIn`. Without
  that hypothesis `Forced` would be false for `t ≥ rounds.length`, since both
  `waitIn` and `mistakeIn` would be `false`. The frozen statement carries the
  hypothesis in all three fields that conclude `Forced`.
- Core lemma names used, in case of a toolchain change: `ite_eq_left`,
  `ite_eq_right`, `List.take_succ_cons`, `List.all_eq_true`,
  `List.getElem?_take_of_lt`, `List.getElem?_take`, `List.getElem?_eq_some_iff`,
  `List.getElem?_eq_getElem`, `List.mem_flatMap`, `List.mem_of_getElem?`.

## Remaining blockers

None for this leaf.
