import F4HRSound

/-!
# L11b · `class_member` — LEAF, OPEN (blueprint placeholder, not a proof)

Statement: `F4HiddenRule.ClassMemberOf groundFam` (frozen in `F4HRStatements`).
Assumptions: NONE. For every family, caps and public record `ground` is in the
comparator class, so the class of the regret statement is not empty and the
regret statement compares `ground` with policies of its own kind.
Depends on: L2 `ground_sound`, L1 `runner_legal`.

Strategy A. Fix an in-class rule within the cap on `reportsUpTo rounds t`. The
world cut after round `t` is within `Contract`, so L2 gives zero mistakes
there; L1 `prefixRun` identifies its log at `t` with the log of the full run;
convert `mistakes = 0` to the flag at `t`.
Strategy B. Use L8 `blame` instead of L2: a mistake at `t` would need the
ledger not to support the persistent rule, which H4 `keeps` on the cut world
excludes.

Refuted by: a record, an in-class rule within the cap through round `t`, and a
wrong action of `ground` at `t` under that rule.
-/

namespace F4HiddenRule

theorem class_member : ClassMemberOf groundFam := by
  sorry

end F4HiddenRule
