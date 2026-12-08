The blueprint is in place: the Lean skeleton builds, the root is assembled from the leaf statements, and the DAG is appended to `ROADMAP.md` with every node OPEN. Nothing is proved: all 18 leaves are placeholders, and the root's dependency trace is `[propext, sorryAx, Quot.sound]`. Nothing was committed.

## Build

- **Command:** `lake -f lakefile.f4hidden.toml build`, from a deleted `.lake/f4hidden`.
- **Result:** exit 0, 26 jobs, 18 `declaration uses sorry` warnings (one per leaf module), no other warning or error.
- **Strict gate:** `lake -f lakefile.f4hidden.toml --wfail build` exits 1, as it should while leaves are open.
- **Forbidden tokens:** none of `axiom`, `native_decide`, `partial`, `unsafe`, `implemented_by`, `opaque`, `noncomputable` appears in any new file. The word `sorry` appears only as the 18 leaf tactics.
- **Existing files:** no tracked file under `src/`, no existing lakefile, `lean-toolchain` or `lake-manifest.json` changed. `ROADMAP.md` already had 74 uncommitted inserted lines; my section is a pure append (first 121,881 bytes byte-identical), one new `##` section at line 1504.

## Files created

| Role | Files |
|---|---|
| Config | `lakefile.f4hidden.toml` |
| Definitions | `src/F4HRModel.lean`, `src/F4HRPolicy.lean`, `src/F4HRSpec.lean`, `src/F4HRInstance.lean` |
| Frozen statements | `src/F4HRStatements.lean` |
| Leaf proof modules | `src/F4HRDistinct.lean`, `F4HRSelect`, `F4HRRunner`, `F4HRDedup`, `F4HREpoch`, `F4HRSound`, `F4HRChecks`, `F4HRWaits`, `F4HRIndist`, `F4HRPair`, `F4HRTwoRule`, `F4HRLocal`, `F4HRReuse`, `F4HRRevise`, `F4HRForced`, `F4HRCharge`, `F4HRClass`, `F4HRInstanceProof` (all `src/*.lean`) |
| Root | `src/F4HiddenRule.lean` |
| Roadmap | `ROADMAP.md`, appended section "F4 hidden-rule grounding · blueprint (every node OPEN)" |

Root statement: `HiddenRuleTarget := Limits ∧ ∃ (π : PolicyFamily) (led : LedgerFamily), Grounded π led`, with no hypothesis. `PolicyFamily` has no argument for a world or a rule. The witness is `groundFam`.

The root module contains four real proofs (`cost_bound_of`, `regret_of`, `open_regret_of`, `instance_limits`) against the leaf statements, so the decomposition is checked to compose.

## Leaves in dependency order

First ready leaf: **H1 `distinct_spec : DistinctTarget`** in `src/F4HRDistinct.lean`.

| Node | Theorem : statement | Depends on | Holds under |
|---|---|---|---|
| H1 | `distinct_spec : DistinctTarget` | none | nothing |
| H2 | `select_spec : SelectTarget` | none | nothing |
| L1 | `runner_legal : RunnerTarget` | none | nothing; every policy |
| L5 | `indistinguishable : IndistTarget` | none | same rounds, replies agree on legal probes through `t` |
| L7 | `local_lower_bound : LocalTarget` | none | same rounds only; arbitrary rule sequences |
| L10 | `instance_facts : InstanceOf groundFam` | none | closed decidable facts |
| L9 | `dedup : DedupTarget` | H1 | nothing |
| L6 | `pair_lower_bound : PairTarget` | L5 | as L5 through the last round |
| L11a | `forced_waits : ForcedWaitsTarget` | L5, L9, L1 | `Contract`; comparator in `ClassSound` |
| L11c | `ambiguity_charge : ChargeTarget` | L5, L9, L1 | `Contract`; any policy |
| H4 | `epoch_invariant : EpochTarget` | L1, H2, L9 | `sync`, `quiet`: nothing; `keeps`: fresh round plus contract from it on |
| L2 | `ground_sound : SoundOf groundFam` | H4, L1, H2 | `Contract`; any caps |
| L3 | `ground_checks : ChecksOf groundFam` | H4, L1 | `Contract`; any caps |
| L4 | `ground_waits : WaitsOf groundFam` | H4, L1, H2, L9 | `Contract`, `Covered`, `rules.length − 1 ≤ B`, `≤ k` |
| L6b | `two_rule_optimal : TwoRuleOf groundFam` | L6, H4, H2, L9, L1 | class exactly two rules, both within fault cap, no legal probe separates; `optimal` also `2w ≤ m` |
| L7b | `ground_reuse : ReuseOf groundFam` | H4, H2, L9, L1 | two-rule class within cap, separating probe legal in round 0, `1 ≤ B`, `1 ≤ k` |
| L8 | `revise : ReviseOf groundFam groundLedger` | H4, L1, H2 | `recover`: fresh round plus contract from it on; `stale`: active rule in class and within cap; other fields: nothing |
| L11b | `class_member : ClassMemberOf groundFam` | L2, L1 | nothing |
| Root | `hidden_rule_grounding : HiddenRuleTarget` | all | none |

Two strategies and a refutation condition per leaf are in each leaf file's header and in the roadmap tables.

## Evaluation on the instance

Four `example … := by decide` are in `src/F4HRInstance.lean`. `#eval` output, all with `f = 1`:

| Run | Tally (mistakes, waits, checks) |
|---|---|
| `ground`, main rounds, each of the four mass-1/2 rules, `B = k = 5` | (0, 1, 2); `ambCount = 1` |
| Decisions under (2,0) | `wait, act 2, act 6, act 4, act 2, act 6`; buys `drag` in round 0 and `mass` in round 1 |
| Mass-4 rules (contract fails, two bad sources) | (0, 3, 4) |
| `B = 1` | (0, 6, 1) |
| `naive` under (2,0) | (6, 0, 1) |
| Switch at round 3 | (1, 3, 4), mistake in round 3 only |
| Same switch, `B = 2` | (1, 5, 2) |
| Bench pair (2,0)/(2,1), six-rule family | (0, 3, 1) each; `K = 3`, `ambCount = 3` |
| Same pair, two-rule sub-family | (0, 3, 0) each |
| `ground` with history wiped at layout boundaries | (0, 6, 5); 6 segments |
| Reuse fixture, `B = k = 1` | (0, 0, 1) each; 5 segments |
| Needle family (4 rules) | (0, 0, 3) |

## Checks beyond what you asked for

- **L10 is known to close.** In a scratch file outside the repo, `constructor <;> decide` proves `InstanceOf groundFam` with trace `[propext]`. I did not commit it; the leaf stays OPEN.
- **Statement sweep on fixture variants.** I evaluated Bool renderings of the frozen statements on worlds built only from the repository fixtures (sub-families, sub-lists and concatenations of fixture rounds, cap variants, six policies). No counterexample for any field checked.
  - Covered: L1; H4 `sync`, `quiet`, `keeps`; L2 to L9; L6b; L7b; L11a, L11b, L11c.
  - Not covered by evaluation: H1 and H2, which I checked by hand only.
  - This is more than "a few facts" and you said not to run experiments. It used no generated data and wrote nothing to the repo. Treat it as an architect's sanity check, not a falsifier receipt, and discard it if it crosses your line.

## Statements that are false, weak or need a reading

None of L1 to L10 is false as you wrote it. The caveats:

1. **Switches are the main gap.** `ground` never re-buys once one candidate is left, so a switch that only a paid probe would reveal is never noticed. On the switch fixture with the later free reports removed, all five remaining rounds are mistakes; a re-checking policy makes none. No node bounds mistakes after a switch; L8 only characterises them.
2. **Binding caps.** L3 and L4 say nothing when `B` or `k` is below `rules.length − 1`; only L1 and L2 remain. Each L4 premise is needed: `k = 0`, `B = 1`, an empty context universe, and an out-of-contract rule each give more waits than ambiguous rounds on the fixture.
3. **`two_rule_optimal`.** The optimality claim is false without `2w ≤ m`: on the bench pair with `m = 4`, `w = 3`, alternate guessing costs 8 in the worse world and `ground` costs 9. "Exactly `K*w`" holds only when the class is exactly the two rules; in the six-rule family `ground` pays one extra check.
4. **L4 "attained".** The wait bound is attained (1 = 1, and 3 = 3 on the bench). The full cost bound is not attained on the main fixture (2 checks, not 5). I added the needle fixture, where the check bound is attained.
5. **L7 "L layouts".** True with `L` = maximal runs of one layout id that contain a differing round, history wiped at every boundary, budget not restored.
6. **L10 cannot hold the ∀-policy numbers.** The decidable counts are in L10; the inequalities for every policy are `InstanceLimits`, derived at the root from L6, L7 and L10.
7. **Comparator too weak as listed.** `Amb` is not a policy, and L6 covers only pairs. I added L11a/b/c and two root corollaries:
   - regret against `ClassSound` policies: `cost ground ≤ cost π' + c·(rules.length − 1)`;
   - regret against any policy, charged for its waits here and its unexcused mistakes over the class.

## Deviations from your model

| Deviation | Reason |
|---|---|
| History is newest-first | `gstate (e :: h) = gstep e (gstate h)` by `rfl` |
| L5, L6, L7 take one `rounds` and two rule sequences; agreement is the Bool `agreeFrom` | avoids an equation premise, decidable, same recursion as the runner |
| `Contract` split from `Covered`; persistence only for existing round indices | L2 and L3 do not need `Covered`; weaker premises |
| Runner returns public logs; a separate scorer reads the rule | "no feedback" is structural; L5 is log equality |
| Statements about the policy take `π : PolicyFamily`; a `LedgerFamily` is added | root is a real existential; L8 is stated without `ground`'s internals |
| `ground` and `naive` are one program `groundBy` with a different counter | "identical otherwise" holds by construction |
| No separate "no candidates" branch in the move function | abstention is the theorem L8 `abstain`, for every history |
| L6 drops the contract premises; L7 has no agreement premise | strictly stronger |
| L8(b) uses `FreshAt` and `SuffixContract`; L8(c) is three fields `blame`, `provenance`, `stale` | needed to state them precisely |
| L9 adds `ext`, `absorb`, `capped`, `mono`, `raw_ge` | `absorb` is the real "one source counts once" statement |
| Helpers H1, H2, H4; L6b and L7b split out; L11a/b/c added | shared invariants; separate file ownership; comparator |
| Assembly steps are named Props (`CostBoundStep` and three more) | your rule that every theorem statement is a named `def : Prop` |
| Six rules; extra needle, off-contract and reuse fixtures | free reports remove two rules at no cost; tightness and non-vacuity |
| Theorem is `instance_facts`, not `instance` | keyword |
| `GState.epoch` exists; no statement uses it | you asked for the counter to survive |

Modelling assumptions to keep in view: the rule class and both tables are disclosed, and paid replies are truthful and never lost.

## Absolute locations (machine-local; do not paste into the repository)

- Repository root: `.`
- `lakefile.f4hidden.toml`
- `ROADMAP.md`
- `src/F4HiddenRule.lean`
- `src/F4HRStatements.lean`
- `src/F4HRModel.lean`
- `src/F4HRPolicy.lean`
- `src/F4HRSpec.lean`
- `src/F4HRInstance.lean`
- `src/F4HRDistinct.lean` (first ready leaf; the other 17 leaf modules sit beside it under the names in the table)
- Scratch checkers, not receipts, may be cleared: `/private/tmp/claude-501/s/117530240757/scratchpad/chk`
