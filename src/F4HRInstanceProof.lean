import F4HRStatements

/-!
# L10 · `instance_facts` — LEAF, proposer discharge (awaiting falsifier and verifier)

Statement: `F4HiddenRule.InstanceOf groundFam` (frozen in `F4HRStatements`).
Assumptions: none; every field is a closed decidable proposition.
Depends on: nothing. Kernel evaluation only; compiled evaluation is not allowed.

Strategy A. `constructor` and one `decide` per field (`decide +kernel` where
elaborator reduction is slow), after `show` to expose `ground`.
Strategy B. Per field, compute the log list once as a `rfl` lemma
(`run … = [explicit logs]`) and derive the tally and the flags from the
explicit list by `rfl`; the contract fields by `refine ⟨by decide, …⟩`.

Refuted by: any field evaluating to `false`.

Proof as written: Strategy A in its plainest form. The structure is built field
by field, by name, and each of the twenty-one fields is closed by one plain
`decide` under the default options. No `show`, no `+kernel`, no raised
recursion depth and no helper lemma were needed: `groundFam` unfolds to
`ground` by delta reduction, and every `Decidable` instance involved (bounded
quantifiers over explicit lists, `Nat.decidableBallLT` for the persistence
clause of `Contract`, the derived `DecidableEq` of `Tally`, `Law`, `Probe`,
`Report`) reduces to `true` in the kernel. Strategy B was not used.
-/

namespace F4HiddenRule

theorem instance_facts : InstanceOf groundFam := by
  exact
    { shape := by decide
      probes := by decide
      duplicated := by decide
      contract := by decide
      covered := by decide
      offContract := by decide
      tallies := by decide
      ambiguous := by decide
      offTallies := by decide
      budgetBinds := by decide
      naiveErrs := by decide
      naiveDup := by decide
      switch := by decide
      switchBinds := by decide
      pair := by decide
      pairTallies := by decide
      pairTwoRule := by decide
      segments := by decide
      wiped := by decide
      reuse := by decide
      needle := by decide }

end F4HiddenRule
