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

| Benchmark | F1 of (a) | F1 of (b) | Rule 1 needs F1 of at least | F2 of (a) | F2 of (b) | Rule 2 needs F2 of at least |
|---|---|---|---|---|---|---|
| Split-MNIST | 81.34 | 24.76 | 84.34 | 87.54 | 23.86 | 90.54 |
| Permuted-MNIST | 80.79 | 11.76 | 83.79 | 91.23 | 12.04 | 94.23 |

## Attempts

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

| # | Attempt | Rule 1 (claim 1) | Rule 2 (claim 2) | Runs with a floor above test accuracy | Runs with F2 above test accuracy | Over compute budget | Disjointness assertion fired | Audit examples whose image was trained in another task |
|---|---|---|---|---|---|---|---|---|
| repro | round-3 arm rerun by the round-4 runner | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 1 | hierarchical per-task floors; Chernoff-Hoeffding on the pooled average | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 2 | empirical Bernstein, per task and on the per-index average | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 3 | betting bound, per task and on the per-index average | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 2,500, Permuted-MNIST: 5,000 of 5,000 |
| 4 | 1-bit audit storage, 600 audit examples per task | not met | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 15,000, Permuted-MNIST: 30,000 of 30,000 |
| 5 | 1-bit audit storage and 1-bit replay rows (99 bytes each), 600 audit examples per task | MET | not met | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0, Permuted-MNIST: 0 | Split-MNIST: 0 of 15,000, Permuted-MNIST: 30,000 of 30,000 |
