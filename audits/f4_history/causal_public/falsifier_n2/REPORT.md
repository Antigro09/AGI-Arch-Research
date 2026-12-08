<!-- Verbatim final report of the `falsifier` project agent on N2, 2026-12-08 UTC.
     Saved by the orchestrator from the session transcript. Unedited except that 0 absolute
     repository-root prefixes were removed. Session-scratch paths (/private/tmp/...) are temporary. -->

C1: WEAKENED — every stored P3a/P3b cost reproduces in an independent program, but the code re-buys an erased bit in the same tick, which one protocol sentence says it does not do; the headline counts do not change.
C2: WEAKENED (minor) — no P3 charge is below the archive's price for a comparable operation and the work count reproduces on every row, but a few small operations are unmetered and the memory figure counts table entries only.
C3: COUNTEREXAMPLE FOUND — at the declared price list an environment at price 3 has all four planners 0.0681 above the optimum (0.0814 at price 6), and a rule-defined family of 181,440 environments has best single planner's mean H 0.0624 (at price 4.5; none found at price 3 or below).
C4: WEAKENED — the family-mean and 0.0552-ceiling reasons hold only for the ten sets, not for the class; the "planner depth under a price list" reason and the hand reading of R_s1_4775 both hold.
C5: WEAKENED — two statements are stronger than the stored rows (the "+50%, no set above 0.023" sentence and the "biggest trap family 0.0494" label); every other table entry reproduces.

F4 stays open either way; nothing here is evidence of room for a new mechanism (see C4).

## C3 counterexamples

Targets are mask over a,b,c,d = 1,2,4,8, `:1` conjunction. All have a uniform prior, four attempts, no passive stream, reliability .99. In all four, every planner never buys.

| | T | Price | Erasure | Schedule | Optimum | P1 = P2 = P3a = P3b | H_min | Best uncapped simple rule minus optimum |
|---|---:|---:|---:|---|---:|---:|---:|---:|
| F1 | 8 | 3.0 | .15 | `3:1,9:1,5:1,11:1,3:1,13:1,9:1,5:1` | 0.150624838789 | 0.21875 | 0.068125 | 0.0681251612113 |
| F2 | 11 | 6.0 | 0 | `12:1,6:1,5:1,5:1,12:1,5:1,6:1,6:1,12:1,14:1,13:1` | 0.145854590909 | 0.227272727273 | 0.081418 | 0.0814181363636 |
| F3 | 9 | 4.5 | 0 | `3:1,5:1,9:1,3:1,5:1,9:1,7:1,11:1,13:1` | 0.134108416667 | 0.208333333333 | 0.074225 | 0.0742249166667 |
| F4 | 8 | 3.0 | .05 | `7:1,13:1,9:1,11:1,3:1,13:1,9:1,5:1` | 0.127267360339 | 0.1875 | 0.060233 | 0.00504545793066 |

- **Structure:** every target is a conjunction containing one shared bit, with the two-bit ones repeated. This is the R_s1_4775 mechanism with repeats, which R2 never generates.
- **Optimum cross-checked three ways:** the N2 program, my own dynamic program, and `falsifier_m1/n0_probe.cpp` all agree on the four.
- **F4 is not open against everything:** the set rule is within 0.0050 of the optimum there.
- **Search scope:** a guided search, so its hits are post-selected.
  - Price at most 3: 170,005 environments evaluated, 30,441 with H_min > 0.05, 4,023 above 0.065, best 0.068125.
  - Price at most 6: 189,502 evaluated, 70,349 above 0.05, 40,508 above 0.065, best 0.081418.

Reproduction with the unmodified program, from the repository root:

```
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o BIN/n2_portfolio audits/f4_history/causal_public/cycle_n2/n2_portfolio.cpp
BIN/n2_portfolio list NEW.tsv 4 audits/f4_history/causal_public/falsifier_n2/counterexample_n2.tsv
```

Expected stdout: `environments 4 cost_below_optimum 0 work_over_limit 0 H_min>0.05 at x1 4 at +25% 4 at +50% 4 largest_H_min x1 0.0814181363636 (row 1) ...`

### Rule-defined family (b)

- **Rule** (`falsifier_n2/gen_balanced_family.py`, shape 2.3): pick a pivot bit; each of the three two-bit conjunctions containing it appears twice and each of the three three-bit ones once; every distinct ordering; T=9, price 4.5, reliability .99, erasure 0. Written out whole: 181,440 environments.
- **Mean H at the declared limit:** P1 0.062431120, P2 0.062431120, P3a 0.069870296, P3b 0.069870296, so the best single planner's mean is 0.0624.
- **Spread:** H_min is above 0.05 in 83.73% of members, largest 0.074225, smallest 0.013064; no cost is below the optimum.
- **Simple rules** on every 97th member (1,871): mean gap 0.069868, all above 0.05.
- **Other cells on a fresh seed** (20,000 each), best-planner mean:

| Shape (repeats.three-bit) | Price | Erasure | Best planner's mean H |
|---|---:|---:|---:|
| 3.3 | 6 | .05 | 0.059457 |
| 3.2 | 6 | 0 | 0.055943 |
| 3.3 | 4.5 | .15 | 0.054986 |
| 2.3 | 5 | 0 | 0.053333 |
| 3.2 | 5.5 | .05 | 0.051400 |
| 2.3 | 4.5 | .05 | 0.050519 |

- **Price 3 or below: nothing found.** The best cell (shape 2.2, price 3, erasure .15) gives 0.039371.
- **A first, broader rule failed:** six conjunctions once plus random extras, 120 cells of 1,000, topped out at 0.043117.
- **Post hoc:** the rule was chosen after the search and a 96-cell exploration at seed 1.

Reproduction: `sh audits/f4_history/causal_public/falsifier_n2/reproduce.sh NEW_DIR 16`, step 3. Expected line: `2.3 4.5 0.99 0 181440 0 0.062431 0.062431 0.069870 0.069870 0.062431 ...`.

### How fragile these are

Measured with a copy of the program whose only change is the `LIMITS` line (`LIMIT1/0.97, /0.90, /0.80`):

| | Allowance +3.1% | +11.1% | +25% |
|---|---|---|---|
| F1, F2 | P1 at the optimum | same | same |
| F3 | still never-buy | still never-buy | P1 and P2 at the optimum |
| F4 | P1 0.0146 above | same | 0.0006 above |
| Family, best planner's mean | 0.045857 | 0.041520 | 0.000000 |

- **Why F1 and F2 flip at 3.1%:** N1's list output shows a largest solve of 304,038 at the doubled allowance, where tick 0 is planned at depth 3; that is 3.1% over the 295,000 limit. Reading that figure as the tick-0 depth-3 solve is my inference.
- **The other direction:** with charges 25% and 50% dearer the family mean rises to 0.068630 and 0.069711.

## C1

- **Independent program:** `falsifier_n2/p3_indep.cpp` shares no code with the N1/N2 sources. It uses 16-world posteriors, direct enumeration of plan values, a closed-form work count and its own optimum.
- **Agreement on all 157,660 environments:**
  - P3a and P3b cost at all three limits, to the twelve stored digits;
  - the optimum;
  - the largest work of both planners;
  - the first-tick window and kept-target count.
- **Also on new lists:** all 181,440 family members agree to 3.3e-13.
- **The discrepancy:** PROTOCOL says the planner "does not consider reading the same bit twice within one tick". After an erased first check the code calls `plans_root(1,n1)`, which can buy that bit again at once.
- **Effect of reading the sentence literally:**

| Set | Rows where P3a cost still equals stored | P3 mean H, stored → literal |
|---|---:|---|
| R | 3,172 of 8,000 | 0.0041 → 0.0054 |
| S0 | 910 of 1,501 | 0.0045 → 0.0057 |
| R2 | 31,909 of 40,000 | P3b 0.0050 → 0.0053 |
| B9, C9 | all | unchanged |

  - In R, P3b is higher than stored in 4,649 rows and lower in 180; the largest single change I logged is 0.0234 (R_s1_2660).
  - The headline does not move: 28 / 2,043 / 12,196 and 0.0552 under all three readings I tried.

## C2

- **Prices against the archive** (my reading of `planner_scaled.hpp`): begin 80, table clear 3 per entry plus 8, cache read 30, moment 32, margin 24, risk 12, accumulate step 32, per candidate 80, branch 160. P3 charges 80, 8 plus 3 per entry, 62 per law factor, 186, 124 and 204. None is lower. The archive has no expectation tables, so this is by analogy.
- **Work count:** my closed-form count from the charge table equals the stored largest work on every row. I took the block-by-block table layout from the code, so this check is not blind.
- **Unmetered:**
  - P3b's "does the next target fit" loop;
  - P3a's search over candidate windows (only the chosen list is charged);
  - plan-loop skip tests.
  
  My estimate is at most about 1,000 units, 0.4% of the limit.
- **Would that matter?** Not re-priced directly. A uniformly dearer list gives 28 open at +2% (largest 0.0552), 43 at +5% (0.0611) and 128 at +10% (0.0611), so I infer it would not move the headline.
- **Second slot at worst case:** conservative; no objection.
- **Memory:** 2,688 is 336 table entries of eight bytes, as declared. It leaves out flags, the target list, P3b's stake and order arrays, and constants. The program's real arrays are sparse 6,561-entry vectors.

## C4

- **Hand reading of R_s1_4775 is true** (`falsifier_n2/policy_R_s1_4775.txt`). The exact optimal policy buys `a` at tick 0. If it reads 0 (probability 0.475) it never buys again; if it reads 1 it buys `d` and then exactly two more; if erased it buys `a` again.
- **Reasons 1 and 2 are too dismissive as worded.** The ten sets were built against P1 in the last cycle, not against this portfolio. One round of search against the portfolio gives a family mean of 0.0624 and single environments at 0.0681 and 0.0814, with the uncapped simple rules no better.
- **Reason 3 holds, and my results support it.** Every counterexample closes once P1 can afford depth 3. So these are the same depth-under-a-price-list effect, not room.
- **Not too generous on small perturbations:** the closure survives +2% and mostly +5%.
- **But the 0.05 line moves both ways within a few percent of the allowance** on five-target schedules.
- **The 22-of-28 simple-rule statement** matches the stored listing (6 above 0.05, closest 0.000629).

## C5

- **"Even 50% dearer, no set's best planner is more than 0.023 from the optimum on average"** (and the table's 0.0226): the stored rows for S1 X1 to X3 give 0.0381 at +50%.
- **"The largest gap in the biggest trap family is 0.0494":** that number is A8 (12,960 environments). The biggest trap family is C9 (40,704), at 0.0438; B9 is 0.0488.
- **RESULTS points to `receipts.sha256`;** no such file was in `cycle_n2/` when I looked.
- **Class-level wording:** "Per environment the most available is 0.0552" and "As families there is nothing near 0.05" are true only of the ten sets.
- **The 28 are 9 distinct optimum values;** 12 rows share one. That they are relabelings of each other is my inference.
- **Everything else reproduces from `run1/`:**
  - every per-set count, maximum and mean;
  - the per-planner counts;
  - 28 / 2,043 / 12,196 and 0.0552 / 0.0725 / 0.0982;
  - 0.0137 for B9 at +25%;
  - the 1 / 22 / 5 price split, reliability .99 throughout, the distinct-target counts;
  - all 28 at the never-buy cost;
  - 1,891,920 costs with none below the optimum;
  - self-test 34,221 comparisons and 2.8e-14.

## Tried, found nothing

- Any cost, optimum or work disagreement on the 157,660 stored rows.
- Any cost below the optimum in about 360,000 searched environments or the 181,440 family members.
- A rule-defined family above 0.05 at price 3 or below.
- A P3 charge below the archive's.
- A reading of the protocol that changes the headline counts.

## Residual risks, ranked

1. The 0.05 crossing depends on about 3% of the allowance in either direction for five-target schedules.
2. No cheap adaptive planner was tested (depth 3 with target pruning, or "buy the shared bit, stop on 0"). My inference is that one would close F1 to F3 and the family at the declared allowance.
3. The price comparison with the archive is by analogy, and the unmetered items were not re-priced.
4. The search used one seed and a grid: prices in steps of 0.25, three reliabilities, three erasure rates, T 8 to 16.
5. Family (b) leans on N1's P1/P2 code, taken as established; the optimum there is cross-checked.

## Not tested

- Passive stream, non-uniform prior, other attempt counts, T below 8.
- `analyze.py` itself (I recomputed the tables separately) and the `check1` mode.
- Byte identity of the regenerated lists, beyond R.
- Lean and any holdout.

## Process notes

- Two of my scripts had bugs, fixed before any number above: row matching by scan name broke on S0's repeated names, and a shell glob aborted the first sensitivity run before it started.
- `reproduce.sh` ran end to end once, exit 0.
- No existing file was edited; about 36 tool calls.

## Files

All in `audits/f4_history/causal_public/falsifier_n2/` (228 KB):

- **Programs:** `p3_indep.cpp`, `compare_indep.py`, `variant_effect.py`, `check_tables.py`, `search_n2.py`, `gen_pivot_family.py`, `pivot_grid.py`, `gen_balanced_family.py`, `balanced_grid.py`, `family_extra.py`, `reproduce.sh`
- **Counterexamples:** `counterexample_n2.tsv`, `confirm_counterexample_n2.tsv`, `confirm_counterexample_indep.tsv`, `confirm_counterexample_simple_rules.jsonl`, `confirm_counterexample_n1_list.json`, `confirm_counterexample_larger_allowance_103_111_125.tsv`
- **Family receipts:** `balanced_final_full_2.3_p4.5.tsv`, `balanced_final_seed2.tsv`, `family_2.3_p4.5_extra.txt`, `balanced_grid_explore_seed1.tsv`, `pivot_grid_explore_seed1.tsv`
- **Search receipts:** `search_p3_s1.json`, `search_p3_s1_top.tsv`, `search_p6_s1.json`, `search_p6_s1_top.tsv`
- **Check receipts:** `variant_effect.txt`, `fine_sensitivity.txt`, `policy_R_s1_4775.txt`, `reproduce_run1.log`
- **Hashes:** `receipts.sha256`

Binaries, the full family lists and the two derived copies (`n2_fine.cpp`, `n2_cheaper.cpp`, each one `sed` on the `LIMITS` line) are in `/private/tmp/claude-501/s/117530240757/scratchpad/falsify_n2` and may be cleared.
