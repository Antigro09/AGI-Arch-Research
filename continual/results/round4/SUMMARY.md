# Round 4 summary (dev seeds 0 to 4, total memory 2000)

Values are in points, means over the five dev seeds. F1 is claim 1 (per-task floors, shared
95%). F2 is claim 2 (one bound on average old-task accuracy). They are different claims.
Wall seconds are per run.

## Baseline (a): round-3 arm, total memory 2000

| Benchmark | Audit per task | F1 | F2 | Test accuracy, old tasks | Accuracy | Wall s |
|---|---|---|---|---|---|---|
| Split-MNIST | 10 | 46.86 | 81.24 | 90.05 | 91.33 | 8 |
| Split-MNIST | 25 | 65.86 | 84.60 | 90.09 | 91.30 | 8 |
| Split-MNIST | 50 | 75.85 | 87.54 (best) | 90.56 | 91.58 | 8 |
| Split-MNIST | 100 | 79.63 | 87.36 | 89.93 | 91.16 | 8 |
| Split-MNIST | 200 | 81.34 (best) | 86.53 | 88.42 | 90.00 | 8 |
| Permuted-MNIST | 10 | 43.52 | 89.07 | 93.60 | 93.89 | 186 |
| Permuted-MNIST | 25 | 64.88 | 89.93 | 93.63 | 93.91 | 186 |
| Permuted-MNIST | 50 | 75.77 | 91.23 (best) | 93.46 | 93.78 | 185 |
| Permuted-MNIST | 100 | 80.79 (best) | 90.76 | 92.41 | 92.82 | 186 |

## Baseline (b): `lid`

**Baseline (b) is NOT REPRODUCED.** The reimplementation could not be brought to the numbers the paper reports (addendum 1, section D; `lid_reproduction/NOTES.md`). Its values below are those of this reimplementation only and are kept as a record. No claim of beating baseline (b) is made, and the rules are stated against baseline (a) alone.

| Benchmark | Configuration | F1 | F2 | Test accuracy, old tasks | Accuracy | Wall s | Units used / budget | Bytes stored | Runs with a floor above test accuracy |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | m0_acc65 | 16.32 | 16.23 | 24.98 | 19.98 | 9 | 20.9 | 3,827,280 | 0 of 5 |
| Split-MNIST | m0_acc80 | 20.54 | 20.20 | 24.98 | 19.98 | 9 | 18.2 | 3,827,280 | 0 of 5 |
| Split-MNIST | m0_acc90 | 22.76 | 22.22 | 24.98 | 19.98 | 8 | 15.7 | 3,827,280 | 0 of 5 |
| Split-MNIST | m2000_acc65 | 24.14 | 22.42 | 24.98 | 19.98 | 112 | 169.3 | 5,397,280 | 0 of 5 |
| Split-MNIST | m2000_acc80 | 24.24 | 22.47 | 24.98 | 19.98 | 61 | 157.8 | 5,397,280 | 0 of 5 |
| Split-MNIST | m2000_acc90 | 24.24 | 22.47 | 24.98 | 19.98 | 53 | 145.2 | 5,397,280 | 0 of 5 |
| Split-MNIST | m0_acc65_literal200 (extra, not one of the six) | 24.76 (best) | 23.86 (best) | 24.97 | 19.97 | 3 | 4.1 | 3,827,280 | 0 of 5 |
| Permuted-MNIST | m0_acc65 | 8.02 | 8.01 | 20.20 | 19.27 | 15 | 2.0 | 3,827,280 | 0 of 5 |
| Permuted-MNIST | m0_acc80 | 9.49 | 9.49 | 20.16 | 19.23 | 19 | 1.8 | 3,827,280 | 0 of 5 |
| Permuted-MNIST | m0_acc90 | 11.26 | 11.44 | 20.14 | 19.20 | 18 | 1.6 | 3,827,280 | 0 of 5 |
| Permuted-MNIST | m2000_acc65 | 6.26 | 6.62 | 27.29 | 26.36 | 139 | 10.2 | 5,397,280 | 0 of 5 |
| Permuted-MNIST | m2000_acc80 | 8.13 | 8.28 | 24.80 | 23.70 | 123 | 8.6 | 5,397,280 | 0 of 5 |
| Permuted-MNIST | m2000_acc90 | 8.88 | 10.24 | 22.49 | 21.29 | 104 | 6.8 | 5,397,280 | 0 of 5 |
| Permuted-MNIST | m0_acc65_literal200 (extra, not one of the six) | 11.76 (best) | 12.04 (best) | 20.14 | 19.20 | 18 | 1.4 | 3,827,280 | 0 of 5 |

## Bars for the rules (baseline + 3.00)

The columns for (b) are those of the reimplementation and are a record, not a claim. The bar that is
claimed against is baseline (a) + 3.00.

| Benchmark | F1 of (a) | F1 of (b) | Rule 1 needs F1 of at least | F2 of (a) | F2 of (b) | Rule 2 needs F2 of at least |
|---|---|---|---|---|---|---|
| Split-MNIST | 81.34 | 24.76 | 84.34 | 87.54 | 23.86 | 90.54 |
| Permuted-MNIST | 80.79 | 11.76 | 83.79 | 91.23 | 12.04 | 94.23 |

## Attempts

"Over (b)" is over the reimplementation of baseline (b), kept as a record. It is not a claim of
beating the published method.

| # | Attempt | Run | Bound 1 / bound 2 | Benchmark | Audit per task | Replay slots | F1 (seed range) | F1 over (a) | F1 over (b) | F2 (seed range) | F2 over (a) | F2 over (b) | Test accuracy, old tasks | Accuracy | Wall s |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| repro | round-3 arm rerun by the round-4 runner | u8_a100_r785 | cp / pooled_cp | Split-MNIST | 100 | 1500 | 79.63 (77.29 to 82.24) | -1.71 | +54.87 | 87.36 (85.26 to 89.68) | -0.18 | +63.49 | 89.93 | 91.16 | 9 |
| repro | round-3 arm rerun by the round-4 runner | u8_a100_r785 | cp / pooled_cp | Permuted-MNIST | 100 | 1000 | 80.79 (80.13 to 81.87) | +0.00 | +69.03 | 90.76 (90.23 to 91.68) | -0.46 | +78.72 | 92.41 | 92.82 | 195 |
| 1 | hierarchical per-task floors; Chernoff-Hoeffding on the pooled average | u8_a100_r785 | hier / kl | Split-MNIST | 100 | 1500 | 45.09 (39.21 to 51.82) | -36.26 | +20.33 | 86.12 (83.93 to 88.56) | -1.42 | +62.26 | 89.93 | 91.16 | 9 |
| 1 | hierarchical per-task floors; Chernoff-Hoeffding on the pooled average | u8_a100_r785 | hier / kl | Permuted-MNIST | 100 | 1000 | 7.03 (3.43 to 12.97) | -73.76 | -4.73 | 90.03 (89.48 to 90.98) | -1.20 | +77.99 | 92.41 | 92.82 | 195 |
| 2 | empirical Bernstein, per task and on the per-index average | u8_a100_r785 | bernstein / bernstein | Split-MNIST | 100 | 1500 | 64.73 (62.05 to 67.71) | -16.62 | +39.96 | 77.46 (75.41 to 79.73) | -10.08 | +53.60 | 89.93 | 91.16 | 9 |
| 2 | empirical Bernstein, per task and on the per-index average | u8_a100_r785 | bernstein / bernstein | Permuted-MNIST | 100 | 1000 | 64.08 (63.29 to 65.33) | -16.71 | +52.32 | 81.28 (80.66 to 82.18) | -9.95 | +69.24 | 92.41 | 92.82 | 195 |
| 3 | betting bound, per task and on the per-index average | u8_a100_r785 | betting / betting | Split-MNIST | 100 | 1500 | 77.78 (76.05 to 79.85) | -3.57 | +53.02 | 84.48 (82.92 to 86.41) | -3.06 | +60.61 | 89.93 | 91.16 | 9 |
| 3 | betting bound, per task and on the per-index average | u8_a100_r785 | betting / betting | Permuted-MNIST | 100 | 1000 | 78.20 (77.69 to 79.13) | -2.59 | +66.44 | 86.86 (86.38 to 87.68) | -4.37 | +74.82 | 92.41 | 92.82 | 195 |
| 4 | 1-bit audit storage, 600 audit examples per task | b1_a600_r785 | cp / pooled_cp | Split-MNIST | 600 | 1621 | 83.31 (82.37 to 83.99) | +1.96 | +58.55 | 86.10 (85.17 to 86.81) | -1.44 | +62.24 | 87.77 | 89.44 | 9 |
| 4 | 1-bit audit storage, 600 audit examples per task | b1_a600_r785 | cp / pooled_cp | Permuted-MNIST | 600 | 1243 | 87.90 (87.13 to 88.46) | +7.11 | +76.13 | 91.25 (90.58 to 91.75) | +0.03 | +79.21 | 91.95 | 92.36 | 170 |
| 5 | 1-bit audit storage and 1-bit replay rows (99 bytes each), 600 audit examples per task | b1_a600_r99 | cp / pooled_cp | Split-MNIST | 600 | 12858 | 86.45 (83.40 to 88.46) | +5.11 | +61.69 | 89.06 (86.21 to 90.90) | +1.52 | +65.20 | 90.26 | 91.39 | 9 |
| 5 | 1-bit audit storage and 1-bit replay rows (99 bytes each), 600 audit examples per task | b1_a600_r99 | cp / pooled_cp | Permuted-MNIST | 600 | 9858 | 91.44 (91.34 to 91.55) | +10.65 | +79.68 | 94.34 (94.25 to 94.43) | +3.11 | +82.30 | 94.83 | 94.95 | 170 |
| 6 | attempt 5 with example ids, the outcome log and the counts charged to the budget (addendum 1) | b1_a600_r99_charged | cp / pooled_cp | Split-MNIST | 600 | 12231 | 87.58 (86.52 to 89.22) | +6.24 | +62.82 | 90.09 (89.11 to 91.60) | +2.55 | +66.23 | 91.26 | 92.12 | 9 |
| 6 | attempt 5 with example ids, the outcome log and the counts charged to the budget (addendum 1) | b1_a600_r99_charged | cp / pooled_cp | Permuted-MNIST | 600 | 9201 | 91.24 (90.81 to 91.74) | +10.45 | +79.48 | 94.16 (93.79 to 94.58) | +2.93 | +82.12 | 94.60 | 94.75 | 172 |

| # | Attempt | Rule 1 against (a) | Rule 2 against (a) | Rule 1 as declared, (a) and the reimplementation of (b) | Rule 2 as declared | Runs with a floor above test accuracy | Runs with F2 above test accuracy | Over compute budget | Disjointness assertion fired | Audit examples whose image was trained in another task |
|---|---|---|---|---|---|---|---|---|---|---|
| repro | round-3 arm rerun by the round-4 runner | not met | not met | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 1 | hierarchical per-task floors; Chernoff-Hoeffding on the pooled average | not met | not met | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 2 | empirical Bernstein, per task and on the per-index average | not met | not met | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 3 | betting bound, per task and on the per-index average | not met | not met | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 4 | 1-bit audit storage, 600 audit examples per task | not met | not met | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 15,000, Permuted-MNIST: 30,000 of 30,000 |
| 5 | 1-bit audit storage and 1-bit replay rows (99 bytes each), 600 audit examples per task | MET | not met | MET | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 15,000, Permuted-MNIST: 30,000 of 30,000 |
| 6 | attempt 5 with example ids, the outcome log and the counts charged to the budget (addendum 1) | MET | not met | MET | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 15,000, Permuted-MNIST: 30,000 of 30,000 |

## Addendum 1: charged memory, control, Split CIFAR-10

Declared in `DECLARATION_ADDENDUM_1.md` before any of these runs. The variant is attempt 6: attempt 5 with
example ids (4 bytes per stored example), the outcome log (1 bit per audit example and floor) and the
counts (2 bytes per floor) charged to the same budget. On Split CIFAR-10 the budget is 2000 examples of
3,073 bytes and nothing was tuned. Baseline (a) is the round-3 recipe; baseline (b) is not in these tables.

### What the charged variant stores (bytes)

| Benchmark | Budget | Replay slots | Replay rows | Audit examples | Outcome log | Counts | Total charged | Of which example ids | Held, by item | Assertion lookup tables (not charged) |
|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 1,570,000 | 12,231 | 1,259,793 | 309,000 | 1,125 | 30 | 1,569,948 | 60,924 | replay 1,259,793, audit 309,000, outcome_log 1,125, counts 30 | 600,000 |
| Permuted-MNIST | 1,570,000 | 9,201 | 947,703 | 618,000 | 4,125 | 110 | 1,569,938 | 60,804 | replay 947,703, audit 618,000, outcome_log 4,125, counts 110 | 1,200,000 |
| Split CIFAR-10 | 6,146,000 | 12,796 | 4,977,644 | 1,167,000 | 1,125 | 30 | 6,145,799 | 63,184 | replay 4,977,644, audit 1,167,000, outcome_log 1,125, counts 30 | 500,000 |

### The charged variant against baseline (a)

Margins are the variant minus baseline (a) at its dev-best audit size for that claim, seed by seed, with the
standard error of the mean over the five seeds.

| Benchmark | What | Audit per task | Replay slots | F1 (seed range) | F2 (seed range) | Test accuracy, old tasks | Accuracy | Wall s | Runs with a floor above test accuracy | Runs with F2 above test accuracy |
|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | charged variant (attempt 6) | 600 | 12,231 | 87.58 (86.52 to 89.22) | 90.09 (89.11 to 91.60) | 91.26 | 92.12 | 9 | 0 of 5 | 0 of 5 |
| Split-MNIST | baseline (a) for claim 1 | 200 |  | 81.34 (79.89 to 83.01) | 86.53 (85.15 to 88.08) | 88.42 | 90.00 | 8 | 0 of 5 | 0 of 5 |
| Split-MNIST | baseline (a) for claim 2 | 50 |  | 75.85 (73.28 to 78.54) | 87.54 (85.23 to 89.86) | 90.56 | 91.58 | 8 | 0 of 5 | 0 of 5 |
| Permuted-MNIST | charged variant (attempt 6) | 600 | 9,201 | 91.24 (90.81 to 91.74) | 94.16 (93.79 to 94.58) | 94.60 | 94.75 | 172 | 0 of 5 | 0 of 5 |
| Permuted-MNIST | baseline (a) for claim 1 | 100 |  | 80.79 (80.13 to 81.87) | 90.76 (90.23 to 91.68) | 92.41 | 92.82 | 186 | 0 of 5 | 0 of 5 |
| Permuted-MNIST | baseline (a) for claim 2 | 50 |  | 75.77 (73.08 to 79.07) | 91.23 (89.33 to 93.61) | 93.46 | 93.78 | 185 | 0 of 5 | 1 of 5 |
| Split CIFAR-10 | charged variant (attempt 6) | 600 | 12,796 | 11.09 (7.79 to 13.75) | 13.09 (9.37 to 16.23) | 14.09 | 25.72 | 26 | 0 of 5 | 1 of 5 |
| Split CIFAR-10 | baseline (a) recipe, 50 audit examples per task | 50 | 1,750 | 3.19 (2.01 to 3.99) | 6.65 (5.08 to 8.41) | 10.58 | 22.63 | 22 | 0 of 5 | 0 of 5 |
| Split CIFAR-10 | baseline (a) recipe, 100 audit examples per task | 100 | 1,500 | 2.54 (0.00 to 6.54) | 3.72 (0.00 to 7.41) | 5.84 | 17.47 | 21 | 0 of 5 | 0 of 5 |
| Split CIFAR-10 | baseline (a) recipe, 200 audit examples per task | 200 | 1,000 | 4.88 (2.62 to 6.93) | 6.66 (3.14 to 10.04) | 8.39 | 20.19 | 22 | 0 of 5 | 0 of 5 |

| Benchmark | Claim | Variant | Baseline (a) (audit per task) | Margin, mean | Standard error | Per seed | Needed | Rule against (a) |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 1 | 87.58 | 81.34 (200) | +6.24 | 0.70 | +6.62, +8.54, +4.21, +6.08, +5.72 | +3.00 | met |
| Split-MNIST | 2 | 90.09 | 87.54 (50) | +2.55 | 0.47 | +3.88, +1.74, +2.82, +1.28, +3.04 | +3.00 | not met |
| Permuted-MNIST | 1 | 91.24 | 80.79 (100) | +10.45 | 0.34 | +11.61, +10.63, +9.87, +9.65, +10.49 | +3.00 | met |
| Permuted-MNIST | 2 | 94.16 | 91.23 (50) | +2.93 | 0.58 | +3.52, +2.51, +0.97, +3.19, +4.46 | +3.00 | not met |
| Split CIFAR-10 | 1 | 11.09 | 4.88 (200) | +6.21 | 1.01 | +9.04, +2.82, +6.82, +6.70, +5.66 | +3.00 | met |
| Split CIFAR-10 | 2 | 13.09 | 6.66 (200) | +6.43 | 1.37 | +10.95, +2.32, +6.20, +5.90, +6.76 | +3.00 | met |

- **Rule 1 against baseline (a), dev:** met on the two declared benchmarks (Split-MNIST and Permuted-MNIST); met on Split CIFAR-10; met on all three.
- **Rule 2 against baseline (a), dev:** not met on the two declared benchmarks (Split-MNIST and Permuted-MNIST); met on Split CIFAR-10; not met on all three.

### What certification costs in accuracy: the uncertified control

The control is the same replay learner on the same 1-bit inputs with every byte of the budget in replay
rows: no audit sets, no ids, no log, no floors. It certifies nothing and is not a baseline in any rule.
Cost is control minus variant, seed by seed, in points. The variant predicts with 12-bit integer
inference and the control with the float model; the variant's own float accuracy is in the table.

| Benchmark | Control replay slots | Variant replay slots | Accuracy, all tasks: control / variant | Cost, all tasks (standard error) | Per seed | Accuracy, old tasks: control / variant | Cost, old tasks (standard error) | Per seed | Variant with float inference, all tasks | Wall s: control / variant |
|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 15,858 | 12,231 | 92.72 / 92.12 | +0.61 (0.34) | +0.55, +0.17, +0.23, +0.15, +1.93 | 92.09 / 91.26 | +0.83 (0.45) | +0.67, +0.34, +0.47, +0.06, +2.59 | 92.12 | 1 / 9 |
| Permuted-MNIST | 15,858 | 9,201 | 95.04 / 94.75 | +0.29 (0.12) | +0.21, +0.59, +0.54, +0.01, +0.10 | 94.93 / 94.60 | +0.33 (0.13) | +0.26, +0.67, +0.57, +0.02, +0.11 | 94.75 | 9 / 172 |
| Split CIFAR-10 | 15,963 | 12,796 | 25.50 / 25.72 | -0.22 (1.55) | -2.94, +3.26, -4.69, +0.79, +2.48 | 14.07 / 14.09 | -0.02 (1.85) | -2.79, +3.68, -5.83, +1.50, +3.36 | 25.73 | 2 / 26 |

The wall seconds are not the time cost of certifying. They include the harness measuring test accuracy
on every test set after every task, which the variant does with integer inference and the control with
the float model. `logs/16_wall_breakdown.txt` splits one run of each into its parts.

