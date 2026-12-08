<!-- Verbatim final report of the `verifier` project agent on N2, 2026-12-08 UTC.
     Saved by the orchestrator from the session transcript. Unedited except that 0 absolute
     repository-root prefixes were removed. Session-scratch paths (/private/tmp/...) are temporary. -->

G1: PASS — every stored hash verifies, and both historical protocol hashes reproduce by cutting.
G2: PASS — builds with zero warnings; self-test exits 0 and is byte-identical to `calibration/selftest.json`.
G3: PASS — seven lists, ten TSVs, ten stdout lines and ten `check1` files are byte-identical to the stored ones.
G4: PASS — 63 table cells compared with my own script, 0 mismatches; totals 28 / 2,043 / 12,196.
G5: PASS — `analyze.py` exits 0 with `all_checks_pass True`; summary, listing and stdout are byte-identical to `run2/`.
G6: PASS — the four counterexamples and the 181,440-member family reproduce exactly; `reproduce.sh` exits 0.
G7: FAIL (one sentence) — the E1 work figure 183,530 is P3a's only (P3b's is 185,176); no other mismatch, and only the expected pointer is missing.

**Overall: PASS for the replay scope**, with one text correction outstanding in `RESULTS.md`. Scope is the public-development receipts of cycle N2 only. **Lean: NOT RUN** (no theorem or candidate exists for this cycle, so there is no `lake build`, placeholder scan or axiom trace). D1, D2 and holdout: NOT RUN. This is not a qualification; F4 stays open. I did not touch `ROADMAP.md`.

## Setup

- Revision `b442c41b97921e0f0475ff720de48136da35f8b7`, branch `research/f4-cg-public-qualification`. `cycle_n2/` and `falsifier_n2/` are untracked.
- Compiler: Apple clang 21.0.0 (clang-2100.4.1.1), target arm64-apple-darwin25.6.0. Python 3.9.6, always run as `python3 -B -I`.
- Binary built: `$S/n2_portfolio`, SHA-256 `e160fa72f802e84c086bc93d22eaadec9df44e541a353adca2e8d7f7a4d8e158`.
- Variables used below: `D=audits/f4_history/causal_public`, `N2=$D/cycle_n2`, `S=/private/tmp/claude-501/s/117530240757/scratchpad/verify_n2` (created with plain `mkdir`, exit 0; it did not exist before).
- Repository unchanged: `git status --porcelain` and SHA-256 of all 352 files under `cycle_n2`, `falsifier_n2`, `cycle_n1`, `falsifier_n1`, `falsifier_m1` are identical before and after (`cmp` exit 0 for both).
- Frozen inputs: `cycle_n1/shortlist.tsv` (`170938e1…`), `falsifier_n1/counterexample_x2.tsv` (`5d9fce9d…`), `counterexample_x4.tsv` (`37018144…`) and `search.py` (`65ad1ea1…`) match their own directories' `receipts.sha256`.
- Thresholds as run: `LIMIT1=295000` (`cycle_n1/n1_capped.cpp` line 35), limits 295,000, /1.25, /1.5, and the 0.05 line.

## G1 Integrity: PASS

| Command | Exit | Result |
|---|---|---|
| `cd $N2 && shasum -a 256 -c receipts.sha256` | 0 | 51 of 51 OK; not covered: `RESULTS.md` and `receipts.sha256` itself, as declared |
| `gunzip -c $p.gz \| shasum -a 256` for each line of `families.sha256` and `run1_uncompressed.sha256` | 0 | 15 of 15 equal (7 lists, 8 run TSVs); `gunzip -t` exit 0 on all 15 |
| `cd $D/falsifier_n2 && shasum -a 256 -c receipts.sha256` | 0 | 30 of 30 OK; not covered: `REPORT.md` and `receipts.sha256` |
| `shasum -a 256 $D/cycle_n1/n1_capped.cpp` | 0 | `b1b969d08e68c755ae14086525c6dd69b974f88a06ac403faff2c25f28eaddc6`, equal to the expected value |

Current hashes against the last entries in `SOURCE_HISTORY.txt`:
- `PROTOCOL.md` is `457573287a030903c658e701fe7c6a756124ab5f2392c101d841f065e604cbb9`, equal to the Amendment 2 entry.
- `n2_portfolio.cpp` is `75973b8b8fab4e3c4750d2de438a323a5846cba665a2023bc1bf64a6b294827d`, equal to the v2 entry.
- `gen_families.py` (`dab91315…`) and `analyze.py` (`75b736e7…`, v3) also equal their logged values.

Historical protocol hashes, both REPRODUCED. The cut is the bytes from the start of the file up to, but not including, the blank line before the heading, so the text ends with one newline after its last sentence:
- Before `## Amendment 1`: first 9,500 bytes hash to `d6bf5ccfcb850c7aacfd8177fef702ac9e66f1bffb48a86388745bd4632438b1`, the first logged hash.
- Before `## Amendment 2`: first 11,647 bytes hash to `38041616c238c24cf069cfc3f00ffc6199f43c8629bd5b5589f46bf160ae43b6`, the second logged hash.
- Keeping the blank line (9,501 and 11,648 bytes) or dropping the final newline does not match.

## G2 Build and self-test: PASS

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o $S/n2_portfolio audits/f4_history/causal_public/cycle_n2/n2_portfolio.cpp
$S/n2_portfolio selftest $S/selftest.json
cmp $S/selftest.json $N2/calibration/selftest.json
```

- Build: exit 0, stdout and stderr both 0 bytes, so no warnings.
- Self-test: exit 0, last line `all_checks_pass true`.
- `cmp`: exit 0; both files hash to `7989c341e42d002d5838969c52f25be73bd5e9b0ee731569c7e99d1920b757f8`.
- Each of the three calibration environments has 34,221 table comparisons; the largest difference is 2.84217094304e-14.

## G3 Replay: PASS

**Family lists.** `python3 -B -I $N2/gen_families.py F 1 $S/families/F_s1.tsv` for the seven families: exit 0 each. Each SHA-256 equals `families.sha256`, and `gunzip -c $N2/families/F_s1.tsv.gz | cmp - $S/families/F_s1.tsv` exits 0 each. Row counts are 12,960 / 30,528 / 8,560 / 8,000 / 40,704 / 15,400 / 40,000.

**How S0 was formed.** I passed the whole `cycle_n1/shortlist.tsv` (1,526 rows) unfiltered.
- The program drops the rows whose `passive` column is nonzero (`n2_portfolio.cpp` line 208, `if(stoi(c[6])!=0)continue;`), which leaves 1,501 rows numbered 0 to 1500.
- The stored `run1/S0_stdout.txt` records the same invocation (`list run1/S0.tsv 16 ../cycle_n1/shortlist.tsv`), and `analyze.py` applies the same filter (`r["passive"] == "0"`).
- Cross-check: a pre-filtered 1,501-row copy in scratch gives a byte-identical TSV (`cmp` exit 0).

**Runs.** `$S/n2_portfolio list $S/run1/SET.tsv 16 LIST` and `$S/n2_portfolio check1 $S/run2/check1_SET.json 16 LIST`. Stderr was 0 bytes in all 20 runs. TSVs were compared with `cmp` against the uncompressed stored file, stdout against line 1 of the stored file, and `check1` JSON with `cmp`.

| Set | Rows | `list` exit / wall | TSV `cmp` | stdout `cmp` | `check1` exit / wall | JSON `cmp` | Largest difference: optimum / P1 / P2 |
|---|---:|---|---|---|---|---|---|
| S0 | 1,501 | 0 / 0 s | 0 | 0 | 0 / 4 s | 0 | 8.88178e-17 / 8.88178e-17 / 8.88178e-17 |
| S1_x2 | 4 | 0 / 0 s | 0 | 0 | 0 / 0 s | 0 | 2.22045e-17 / 0 / 2.22045e-17 |
| S1_x4 | 3 | 0 / 0 s | 0 | 0 | 0 / 0 s | 0 | 3.55271e-17 / 0 / 0 |
| A8 | 12,960 | 0 / 3 s | 0 | 0 | 0 / 21 s | 0 | 1.33227e-16 (all three) |
| B9 | 30,528 | 0 / 12 s | 0 | 0 | 0 / 57 s | 0 | 7.89492e-17 / 3.94746e-17 / 3.94746e-17 |
| B10 | 8,560 | 0 / 3 s | 0 | 0 | 0 / 21 s | 0 | 7.10543e-17 (all three) |
| R | 8,000 | 0 / 3 s | 0 | 0 | 0 / 41 s | 0 | 1.57898e-16 (all three) |
| C9 | 40,704 | 0 / 10 s | 0 | 0 | 0 / 22 s | 0 | 7.89492e-17 / 3.94746e-17 / 3.94746e-17 |
| C10 | 15,400 | 0 / 6 s | 0 | 0 | 0 / 24 s | 0 | 7.10543e-17 (all three) |
| R2 | 40,000 | 0 / 23 s | 0 | 0 | 0 / 62 s | 0 | 1.18424e-16 / 9.4739e-17 / 9.4739e-17 |

- The eight large TSV hashes equal `run1_uncompressed.sha256`.
- Every stdout line reports `cost_below_optimum 0 work_over_limit 0`.
- Every `check1` reports `pass true`.

## G4 Headline figures from my replayed TSVs: PASS

Script `$S/scripts/g4_headline.py` (my own; no code from `analyze.py` or `check_tables.py`), exit 0. It reads `$S/run1/*.tsv` and the list files for price and reliability, and parses the two tables out of `RESULTS.md`.

```sh
python3 -B -I $S/scripts/g4_headline.py $S/run1 $S/families $D/cycle_n1/shortlist.tsv $D/falsifier_n1/counterexample_x2.tsv $D/falsifier_n1/counterexample_x4.tsv $N2/RESULTS.md
```

Decisive line: `comparison with RESULTS.md tables: 63 cells compared, 0 mismatches`.

At the archived limit, to six decimals (each rounds to the `RESULTS.md` cell):

| Set | n | H_min > 0.05 | Largest H_min (row) | Mean H: P1 / P2 / P3a / P3b | Smallest mean | Above 0.05: P1 / P2 / P3a / P3b |
|---|---:|---:|---|---|---|---|
| S0 | 1,501 | 0 | 0.027328 (295) | 0.002222 / 0.001132 / 0.004507 / 0.004507 | 0.001132 (P2) | 31 / 1 / 5 / 5 |
| S1_x2 | 4 | 0 | 0.000000 | 0.106002 / 0.090996 / 0.000000 / 0.000000 | 0.000000 | 4 / 3 / 0 / 0 |
| S1_x4 | 3 | 0 | 0.000504 (2) | 0.064609 / 0.064609 / 0.000168 / 0.000168 | 0.000168 | 3 / 3 / 0 / 0 |
| A8 | 12,960 | 0 | 0.049416 (10504) | 0.047765 / 0.048513 / 0.003411 / 0.003411 | 0.003411 | 5,135 / 5,200 / 0 / 0 |
| B9 | 30,528 | 0 | 0.048804 (17392) | 0.037963 / 0.037963 / 0.008116 / 0.007428 | 0.007428 (P3b) | 11,241 / 11,241 / 21 / 0 |
| B10 | 8,560 | 0 | 0.035799 (5899) | 0.038521 / 0.038508 / 0.004997 / 0.003787 | 0.003787 | 3,150 / 3,150 / 0 / 0 |
| R | 8,000 | 1 | 0.054250 (4775) | 0.007351 / 0.007267 / 0.004069 / 0.004066 | 0.004066 | 162 / 180 / 8 / 8 |
| C9 | 40,704 | 0 | 0.043826 (246) | 0.012925 / 0.012925 / 0.007713 / 0.006744 | 0.006744 | 2,964 / 2,964 / 189 / 0 |
| C10 | 15,400 | 0 | 0.038993 (10027) | 0.027202 / 0.026463 / 0.006485 / 0.005349 | 0.005349 | 3,412 / 3,412 / 8 / 0 |
| R2 | 40,000 | 27 | 0.055175 (1945) | 0.026069 / 0.025783 / 0.007289 / 0.004980 | 0.004980 | 8,078 / 8,079 / 389 / 27 |
| All | 157,660 | 28 | 0.055175 | | | |

Totals and the price-list table rows:

| Limit | H_min > 0.05 | Largest H_min | Largest smallest-planner mean over a set |
|---|---:|---|---|
| As declared | 28 | 0.055175 (R2 row 1945) | 0.007428 (B9) |
| 25% dearer | 2,043 | 0.072525 (R2 row 21339) | 0.013717 (B9) |
| 50% dearer | 12,196 | 0.098175 (R2 row 24222) | 0.038057 (S1_x4); 0.022598 (B9) among S0 and the seven families |

- The same counts come out of exact decimal arithmetic on the stored digits (28 / 2,043 / 12,196).
- 1,891,920 costs examined; none is below the optimum by more than 1e-9.

The 28 rows:
- Sets: R 1, R2 27.
- Price split: 3.0 in 1, 5.0 in 22, 6.0 in 5. Reliability 0.99 in all 28.
- All four planners' stored cost strings are identical in every one of the 28 (spread 0), and equal my own never-buy formula to 3.3e-13.
- H_min runs from 0.051506 to 0.055175.
- Nine distinct optimum values, with multiplicities 12, 3, 3, 3, 2, 2, 1, 1, 1.
- Distinct targets: 6 in one row, 9 in 2, 10 in 2, 11 in 7, 12 in 16.

## G5 `analyze.py` as stored: PASS

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -DPROBE_T=$T -o $S/probe/n0_probe_T$T $D/falsifier_m1/n0_probe.cpp     # T = 8..16
python3 -B -I $N2/analyze.py $N2/run1 $N2/families $D/cycle_n1 $D/falsifier_n1 $S/probe $S/analyze_stored/probe_scratch $S/analyze_stored/summary.json $S/analyze_stored/above_0.05_at_x1.tsv $N2/run2
```

- Probe builds: exit 0 for all nine, stderr empty.
- `analyze.py`: exit 0, stderr empty, 4 s.
- `cmp` against `run2/summary.json`, `run2/above_0.05_at_x1.tsv` and `run2/analyze_stdout.txt`: exit 0 for all three (hashes `04ff6a9f…`, `ed001c1e…`, `497b215d…`).
- `all_checks_pass`: true.

| Check | Figures | Pass |
|---|---|---|
| 1a | 157,660 environments, largest difference 1.57898e-16, tolerance 1e-13 | true |
| 1b | largest difference P1 1.0000056338554941e-12, P2 the same, optimum the same; rows differing P1 8, P2 8; tolerance 1.5e-12; `as_first_declared_below_1e-12` false | true |
| 2 | 0 violations | true |
| 3 | 1,613 environments compared, largest difference 0.0 | true |

- Rows above 0.05: 28. Also above 0.05 against the best uncapped simple rule: 6. All four planners equal to never-buy: 28.
- Best simple rule minus optimum ranges from 0.000629 to 0.055175.
- I also ran `analyze.py` on my own replayed inputs (`$S/run1`, `$S/families`, `$S/run2`): exit 0, and the same three outputs are byte-identical.

## G6 The reviewer's counterexamples: PASS

**(a)** `$S/n2_portfolio list $S/g6/cx_n2.tsv 4 $D/falsifier_n2/counterexample_n2.tsv`: exit 0, stderr empty.

```
environments 4 cost_below_optimum 0 work_over_limit 0 H_min>0.05 at x1 4 at +25% 4 at +50% 4 largest_H_min x1 0.0814181363636 (row 1) +25% 0.0814181363636 (row 1) +50% 0.0814181363636 (row 1)
```

The stdout begins with the expected text.

| Row | Optimum | P1 | P2 | P3a | P3b | H_min |
|---|---|---|---|---|---|---|
| F1 | 0.150624838789 | 0.21875 | 0.21875 | 0.21875 | 0.21875 | 0.068125 |
| F2 | 0.145854590909 | 0.227272727273 | 0.227272727273 | 0.227272727273 | 0.227272727273 | 0.081418 |
| F3 | 0.134108416667 | 0.208333333333 | 0.208333333333 | 0.208333333333 | 0.208333333333 | 0.074225 |
| F4 | 0.127267360339 | 0.1875 | 0.1875 | 0.1875 | 0.1875 | 0.060233 |

The TSV is byte-identical to `falsifier_n2/confirm_counterexample_n2.tsv`.

**(b)** `sh audits/f4_history/causal_public/falsifier_n2/reproduce.sh $S/falsifier_replay 16`: exit 0, stderr empty, 58 s. The directory did not exist beforehand.

Step 3 line:
```
2.3	4.5	0.99	0	181440	0	0.062431	0.062431	0.069870	0.069870	0.062431	0.062431	0.074225	0.013064	0.8373	0.068630	0.069711	0.138463	0
```

- The whole stdout is byte-identical to `falsifier_n2/reproduce_run1.log`.
- `family_summary.tsv` is byte-identical to `falsifier_n2/balanced_final_full_2.3_p4.5.tsv`.
- The binary it built has the same SHA-256 as mine.
- My own recomputation from the per-member output (`$S/scripts/g6_family.py`, exit 0):
  - 181,440 members, all schedules distinct, none violating the stated rule.
  - Mean H: P1 0.062431, P2 0.062431, P3a 0.069870, P3b 0.069870; smallest planner mean 0.062431.
  - H_min above 0.05 in 151,920 members, a share of 0.837302; largest 0.074225, smallest 0.013064.
  - Costs below the optimum: 0.

## G7 Text against receipts: FAIL on one sentence

**Does not match:**
- `RESULTS.md` says "On E1 both open-loop planners reach the optimum exactly (cost 0.1500), using 183,530 of 295,000 work units." In the stored and replayed `S1_x2.tsv` row 0, `work_P3a_x1` is 183,530 and `work_P3b_x1` is 185,176. Both costs do equal the optimum 0.1499830225; only the work figure is wrong for P3b.

**Loose, not counted as failures:**
- "at most about 1,000 units, 0.4% of the limit": this is verbatim from the reviewer's report, but 1,000 / 295,000 is 0.339%. No receipt exists for the estimate.
- "What N2 does not show: … horizons below 8": S0 contains 34 environments with horizon 4 (1,465 with 8, 2 with 12), all with H_min at most 0.0273. The seven families, F1 to F4 and the rule family are all horizon 8 or more.

**Pointers.** Of all link targets and paths in `RESULTS.md`, the only one that does not exist is `../verifier_n2/REPORT.md`, which is expected. The literal `VERIFIER_SECTION_PENDING` is present, also expected. `PROTOCOL.md` has no missing pointer.

**Checked and matching:**
- Every cell of both tables and the totals (G4).
- All "28 environments" statements, including depth 2 at the first tick for P1 and P2 in all 28.
- E2 to E4, X1, X2 at the optimum and X3 0.0005 above; "31 open" on S0.
- The checks table: 1.6e-16; 1,493 of 1,501 with 8 differing; 1,891,920; 1,613; 34,221 and 2.8e-14.
- 2,688 bytes in every set; P3a's largest work 294,998 in R (99.9993%) and 294,908 in R2 (99.969%).
- The F1 to F4 table, including the simple-rule column from `confirm_counterexample_simple_rules.jsonl`.
- Search counts 30,441 of 170,005 and 70,349 of 189,502.
- The family figures; the seed-2 cells 0.050519 to 0.059457; 0.039371 at price 3; the 96-cell grid; 0.043117 from 120 cells; 0.069868 on 1,871 members.
- The five verdict labels and both quotations from `falsifier_n2/REPORT.md`.
- The reading of `policy_R_s1_4775.txt`.

**Replayed beyond the gates, all matching:**
- I made two one-line derived copies in scratch with `sed` on the `LIMITS` line (`diff` shows line 203 only).
  - With limits /0.97, /0.90, /0.80: the F1 to F4 TSV is byte-identical to `confirm_counterexample_larger_allowance_103_111_125.tsv`. The family's best-planner means are 0.045857 / 0.041520 / 0.000000, equal to `family_2.3_p4.5_extra.txt`.
  - With limits /1.02, /1.05, /1.10 on all ten sets: 28 / 43 / 128 above 0.05, largest 0.055175 / 0.061070 / 0.061070, equal to `fine_sensitivity.txt` in every set.
- I rebuilt `falsifier_n2/p3_indep.cpp` and ran it on all ten sets, then ran `variant_effect.py`. Its output is byte-identical to `falsifier_n2/variant_effect.txt`: 157,660 rows, variant 0 agreeing on every row, and 28 / 2,043 / 12,196 with 0.0552 under all three readings.

## Not verified

- **Lean: NOT RUN.** D1: NOT RUN. D2: NOT RUN. No holdout was opened or touched. Nothing here bears on F5.
- **When the protocol was written relative to the runs.** `cycle_n2/` is untracked in Git, so the ordering rests on self-reported timestamps in `SOURCE_HISTORY.txt` and file modification times. The reproduced hashes show the pre-amendment text is intact, not when it was written.
- **Earlier program versions.** `n2_portfolio.cpp` v1 (`407dfbd5…`) and `analyze.py` v1 and v2 are not stored. I cannot confirm "adds mode check1 only", nor regenerate `run1/summary.json`, `run1/analyze_stdout.txt` or `run1/above_0.05_at_x1.tsv`. I only read the stored `run1/summary.json` (`all_checks_pass` false, check 1 failing at 1.0000056e-12).
- **Identity of the regenerated lists with the N1 reviewer's own lists.** Those lists are not stored. I checked only that the copied section of `gen_families.py` differs from `falsifier_n1/search.py` in the one argument line, and that the seven counts equal `falsifier_n1/search_runs/*_s1.json`.
- **Whether the planners implement the protocol text, and whether the charges are fair.** Not audited, including the unmetered operations and the memory accounting.
- **The reviewer's searches and grids.** The guided searches, the 96-cell and 120-cell grids, the seed-2 cells, the simple-rule run on 1,871 family members and the policy printout were read from stored receipts, not rerun.
- **Families outside those run.** Nothing beyond the ten sets, F1 to F4 and the one rule family at shape 2.3 and price 4.5; no other seeds; no passive stream (the 25 such rows were not run); no non-uniform prior, other attempt counts, more blocks or changing worlds.
- **Statements carried from N1.** E1 at twice the allowance, and the independent-solver confirmation on S0.
- **Reasoning and judgement in `RESULTS.md`**, and the reviewer's inferences.
- **Other compilers, platforms or optimisation levels.**

## Observations

- **No nondeterminism seen.** S0 at 1 thread and R at 5 threads give TSVs and stdout byte-identical to the 16-thread runs.
- **Warnings.** None for `n2_portfolio.cpp` or `p3_indep.cpp` under `-Wall -Wextra`. The probe was built without warning flags, as instructed; its stderr was empty.
- **Stored stdout files.** Eight of the ten `run1/*_stdout.txt` carry a second line, a shell timing record naming `n2_portfolio_v1`. The program's output is line 1 only, and that is what I compared.
- **Timing.**
  - `list` runs take 0 to 23 s.
  - `check1` runs take up to 62 s, so "each run takes seconds" is loose for that mode.
  - `reproduce.sh` took 58 s, not about four minutes.
  - The machine reports 18 logical CPUs; I used 16 threads.
- **Close to the line.** The nearest H_min values under 0.05 are 0.049959 (R2), 0.049416 (A8) and 0.048804 (B9).
- **Amendment 1 wording.** It says the optimum "agrees to 1e-12". Its largest stored-digit difference is the same 1.0000056e-12 (5 of 1,501 rows differ at all); it passes its declared 1e-9.
- **Protocol's family description.** "Seven to eleven distinct conjunctions (A8, B9, B10, C9, C10)" does not match the lists: A8 has 2 to 7, B9, C9 and C10 have 8, B10 has 8 or 9. R2's 8 to 11 does match.
- **Prices above the N1 range.** B9 and B10 reach 3.5, above S0's maximum of 3.0; `RESULTS.md` mentions only C9, C10 and R2.
- **Derived copies exit 1.** The larger-allowance copy reports `work_over_limit` because the over-limit test is fixed at 295,000. This affects only my extra replays.
- **Existing outputs are refused.** The program aborts with `FAILED: output already exists` (exit 134), as documented.
- **`ROADMAP.md`** was already modified before I started. `verifier_n2/` does not exist, and I created nothing in the repository.

All replay outputs and my scripts (`scripts/g4_headline.py`, `scripts/g6_family.py`, `scripts/g7_pointers.py`, `cut_protocol.py`) are in `/private/tmp/claude-501/s/117530240757/scratchpad/verify_n2`, which may be cleared.
