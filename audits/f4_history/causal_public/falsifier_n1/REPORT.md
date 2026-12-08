<!-- Verbatim final report of the `falsifier` project agent on N1, 2026-12-07.
     Saved by the orchestrator from the session transcript. Unedited except that 0 absolute
     repository-root prefixes were removed. Session-scratch paths (/private/tmp/...) are temporary. -->

**C1: WEAKENED.** The 0.0115 figure reproduces, but a 2% stricter price list raises it to 0.0279; no row passes 0.05 at multiplier 2 until the list is 50% dearer.
**C2: WEAKENED.** 1,495 and 1,525 reproduce, but row 1516 holds depth 3 by 0.8% of the limit, and the tie-break control is worse than the declared one on that row (0.0457 against 0.0010).
**C3: WEAKENED.** Some work the program does is not metered; no single charge is below the archive's price for the same operation. Memory: NO COUNTEREXAMPLE FOUND.
**C4: COUNTEREXAMPLE FOUND to the mechanism, off the list.** Inside the list's own parameter ranges, an environment has the simple rules 0.0600 above the optimum and both controls 0.2250 above at multiplier 2. For the 1,526 themselves at multipliers 2 and 4: NO COUNTEREXAMPLE FOUND, which is not a verification.

## Counterexample at multiplier 2 (E1)

Targets are written as in `shortlist.tsv`: mask over a,b,c,d = 1,2,4,8, `:0` parity, `:1` conjunction.

- **Environment:** T=8, four attempts, price 2.5, reliability .99, erasure 0, uniform prior, no passive stream, schedule `5:0,15:0,15:0,15:0,15:0,14:1,11:1,10:1`.
- **Costs:** optimum 0.1499830225; set rule 0.2100080225; myopic and never 0.375; declared and tie-break control 0.375 at multipliers 1 and 2; optimum at 4.
- **Why:** the depth-4 solve at tick 0 costs 742,088 against 590,000, and a depth-3 plan sees no value in a four-bit parity, so the control never buys.

Reproduction with the unmodified N1 program:

```
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o BIN/n1_capped audits/f4_history/causal_public/cycle_n1/n1_capped.cpp
BIN/n1_capped list NEW.json 8 audits/f4_history/causal_public/falsifier_n1/counterexample_x2.tsv
```

Expected stdout: `environments 4 passive 0 check_failures 0 H_x1>0.05 4 H_x1>0.02 4 H_x2>0.05 4 largest_H_x1 0.2250169775 (row 0) largest_H_x2 0.2250169775 (row 0)`. Row 0 is E1; rows 1 and 2 are E2 and E3; row 3 is the multiplier-4 near miss E4 below.

- **Independent check:** `bf_ctrl` (my earlier enumerator plus the control written from the protocol text) agrees with the probe and the N1 program on 11 values per environment to 2.8e-17.
- **How common:** 392 of 12,960 in a structured T=8 family, across prices 2.5 and 3, reliability .95 and .99, erasure 0, .05 and .15. In 8,000 random schedules with five or more distinct targets, 18.
- **Not monotone in the allowance:** on E3 (`10:0,13:1,5:0,2:0,13:0,6:0,3:1,5:1`, price 3) the tie-break control is at the optimum at multiplier 1 and 0.0600 above it at multiplier 2.

## Multiplier 4

- **Inside the list's price range (1 to 3):** nothing found.
- **Near miss E4** (T=10, price 3.5, `9:0,15:0,14:1,6:1,13:1,12:1,15:1,3:1,7:1,11:1`): control 0.0669 above, simple rules 0.0480 above.
- **Counterexample X1, at price 4.0, above the list's range** (T=10, `10:0,15:0,3:1,6:1,15:1,13:1,12:1,9:1,14:1,7:1`): optimum 0.164091318875, set rule +0.0540, control +0.0675 at multiplier 4 with depths 3,3,4,4,4,4,4,4,4,2. Its depth-4 solve misses the limit by only 5% (1,238,996 against 1,180,000). Twelve such in one family, all at price 4.0 to 5.0.
- **Post hoc:** the price grid was widened after the first families fell short at its edge.
- **Reproduction:** `BIN/n1_reprice list NEW.json 8 audits/f4_history/causal_public/falsifier_n1/counterexample_x4.tsv`, field `H_x4`.

These are failures of this one control, not evidence of room for a superiority result. A planner that skips low-stake targets or keeps its tables across ticks may well fit depth 4 on E1; I did not test one.

## C3: the price list

- **`cur2` (two bought this tick, decide, continue next tick):** it does two table reads and two arithmetic steps beyond the single read-and-step (62) its caller pays.
- **Table reset each solve:** uncharged; the archive charges 3 per entry plus 8.
- **Per-tick `begin`:** 80, uncharged.
- **Building the distinct-target list:** uncharged.
- **No objection:** block posteriors at 160, the second-slot read, the Bayes action (inside the 5,000 reserve), and per-tick replanning.
- **Depth table:** defensible as a constant, because solve cost is belief-independent and has a closed form (exact on the rows I checked).

My list F1 adds: 80 per solve, 3 per used entry plus 8, 10 per target comparison, 30 per distinct target, and 62 per `cur2` call.

| Price list | Control | Tick-0 depth below 3 at ×1 | Tick-0 depth below 4 at ×2 | Rows above 0.05 at ×1 | Largest gap at ×2 | Rows above 0.05 at ×2 |
|---|---|---:|---:|---:|---:|---:|
| N1 as declared | declared | 1 | 3 | 31 | 0.0114 | 0 |
| N1 as declared | tie-break | 2 | 3 | 1 | 0.0114 | 0 |
| F1 | declared | 2 | 3 | 31 | 0.0114 | 0 |
| F1 | tie-break | 3 | 67 | 1 | 0.0279 | 0 |
| `cur2` at 124 | declared | 3 | 67 | 32 | 0.0279 | 0 |
| +2% | declared | 2 | 67 | 31 | 0.0279 | 0 |
| +25% | declared | 3 | 1,273 | 33 | 0.0279 | 0 |
| +25% | tie-break | 3 | 1,273 | 2 | 0.0279 | 0 |
| +50% | declared | 138 | 1,526 | 168 | 0.0600 | 30 |
| +50% | tie-break | 354 | 1,526 | 117 | 0.0279 | 0 |
| No offline depth table | declared | 3 | 1,526 | 33 | 0.0600 | 30 |

- **Multiplier 4:** nothing exceeds 0.0115 under any list, including +100%.
- **Slack:** under F1 the heaviest depth-4 row uses 588,786 of 590,000.
- **Row 1516 at multiplier 1:** goes from 0.0010 to 0.0457 under F1 and to 0.0800 at +10%.
- **Memory:** the reported 11,613 bytes omits the tie-break control's second value table (about 4,000 more) and assumes a compact index the program does not implement; its actual arrays are about 700 KB. A layout under 32,768 exists.

## Correctness of evaluated cost

- **Baseline:** the derived program with all knobs off reproduces `run2` and `run3` with zero difference on 12 fields over 1,526 rows.
- **Exact rows:** `bf_ctrl` matches the optimum, never, and both controls at ×1, ×2 and ×4 on 23 rows (0, 109, 317, 1516, 1522, 1525 and 17 random) to 5e-13.
- **Case C:** exact control cost is 0.427141738223 at ×1 and 0.425189547434 at ×2; N1's Monte Carlo is within 1.2 standard errors.
- **All 25 passive rows, exactly:** largest gap 0.00204 at ×1 (row 36) and 0.00013 at ×2 (row 58).
- **Law mismatch:** none detected; mean z is −0.07 over 75 comparisons. The spread is wider than nominal (sum of z² is 114 on 75) with opposite signs at ×2 and ×4 under identical policies, so it is sampling, at most 1e-4 in size.

## C4 reasoning and the tie-break

- **Strongest objection:** "closed at 2×" compares a control with twice the compute against a 1× gap; the handoff asks for the same resources as the contender. The protocol's own rule says an environment above 0.05 at multiplier 1 "stays shortlisted at multiplier 1", so row 1525 should be called shortlisted, and all 31 under the pre-declared control.
- **Against calling it room:** the handoff's metric is a per-family mean, and the mean gap over the list at ×1 is 0.0022 (declared) or 0.0011 (tie-break). But the list is post-selected and 99% two- or three-target cycles; only 6 rows have six or more distinct targets, which is where this control loses depth.
- **What would settle it:** fix the comparison multiplier in advance, then run a small portfolio of standard capped planners at that multiplier on row 1525, row 1516 and a declared many-distinct-target family (target pruning, tables kept across ticks, a metered set rule).
- **Tie-break:** it is a natural secondary objective and fair as a planner. As evidence it is tuning: it was chosen after seeing the 30 rows, fixes exactly those exact ties, and costs 7,440 units per solve, which is what drops row 1516. Off the list it does not remove the same ordering loss (E2: both controls 0.0600 above at ×1 and ×2).

## Residual risks, ranked

1. One control only; neither the on-list closure nor the off-list failure says what the strongest matched planner does.
2. Knife-edge fits: 0.2% to 1.9% slack on depth 4 at ×2 for 67 to 134 rows, 0.8% on row 1516 at ×1, and 5% the other way on X1.
3. The list under-samples many-distinct-target schedules.
4. The multiplier-4 counterexample needs a price outside the scanned range.
5. Work metering is not independently re-implemented; `bf_ctrl` takes depths as input.

## Not tested

- Any other capped planner.
- Passive-stream, non-uniform-prior or other attempt counts in the search.
- Multiplier-4 cases at price 3 or below, beyond the listed families.
- The cause of the Monte Carlo over-dispersion.
- `reproduce.sh` end to end.
- Switch and transfer families, Lean, any holdout.

## Process notes

- `build_reprice.py` had a quoting typo, fixed before any run.
- `search.py` gained three families after the first results; the earlier ones are unchanged.
- No existing file was edited; about 29 tool calls were used.

## Files

All in `audits/f4_history/causal_public/falsifier_n1/` (37 MB, mostly `reprice_runs/`, regenerable in about 3 minutes):

- **Programs:** `build_reprice.py`, `n1_reprice.cpp`, `build_bf_ctrl.py`, `bf_ctrl.cpp`, `reprice_sweep.py`, `bf_check.py`, `bf_passive_all.py`, `search.py`, `confirm.py`, `reproduce.sh`
- **Price-list receipts:** `reprice_summary.tsv`, `reprice_runs/`
- **Cost-check receipts:** `bf_check.json`, `bf_passive_all.json`
- **Search receipts:** `search_runs/`
- **Counterexamples:** `confirm_x2.envs`, `confirm_x2.json`, `counterexample_x2.tsv`, `confirm_x4.envs`, `confirm_x4.json`, `counterexample_x4.tsv`
- **Hashes:** `receipts.sha256`

Binaries are in `/private/tmp/claude-501/s/117530240757/scratchpad/falsify_n1` and may be cleared.
