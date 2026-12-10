# Phase 0 confirmatory result (image-level audit split, seeds 200 to 219)

Code hash `90b81dc56ba9cb1eba5bea3fe5421d4c8940e862189907dd413db9c5eea120f6`. Lock file hash `fa4c9284ca2f5e5ed6fa1322d5cc4ca0525b1d42f1a004b23e24b9c43a87757b`.

## Verdict: claim 1 HOLDS under the image-level split (both MNIST benchmarks, margin >= 3.0 and validity check)

## Split-MNIST

| | F1 | test acc, old tasks | verification acc, old tasks | audit acc, old tasks |
|---|---|---|---|---|
| frozen variant (600 audit/task) | 87.08 | 91.41 | 90.63 | 90.67 |
| baseline (a) (200 audit/task) | 79.63 | 87.74 | | |

- **Margin: +7.45 points** (standard error 0.37); round 4 held-out: +7.40.
- Validity check (test file): 0 of 20 runs with a final old-task floor above test accuracy (more than 3 fails). Baseline (a): 0 of 20.
- **Rule (margin >= 3.0 and validity): MET.**
- Audit-distribution check (verification images, never trained, never audited for that task): 4 of 20 runs with a final old-task floor above verification accuracy; 5 of 20 with any of the run's 15 floors above it at its time point. Largest final floor minus verification accuracy: +0.99 points. Baseline (a): 0 and 0 of 20.

Nested audit sizes (the variant's own outcomes, first n of its stored order, same models):

| n per task | F1 | margin vs baseline (a) | runs with floor > test | runs with floor > verification |
|---|---|---|---|---|
| 100 | 80.70 | +1.07 | 0 | 0 |
| 200 | 84.13 | +4.49 | 0 | 0 |
| 600 | 87.08 | +7.45 | 0 | 4 |

Selection-adjusted floors (each floor at 0.05 / (N K), both arms):

| K | F1 variant | F1 baseline (a) | margin | >= 3.0 | runs with floor > test |
|---|---|---|---|---|---|
| 6 | 86.30 | 77.99 | +8.30 | yes | 0 |
| 100 | 85.22 | 75.73 | +9.49 | yes | 0 |

Matched-inference control (same 1-bit rows, all memory in replay, 12-bit integer inference):

- Accuracy, all tasks: control 92.28, variant 92.22; cost of certification +0.06 points (standard error 0.18).
- Old tasks: control 91.41, variant 91.41; cost +0.01 (standard error 0.24).
- Float forward pass, diagnostic: control 92.28, variant 92.22.

## Permuted-MNIST

| | F1 | test acc, old tasks | verification acc, old tasks | audit acc, old tasks |
|---|---|---|---|---|
| frozen variant (600 audit/task) | 90.43 | 94.61 | 93.97 | 94.03 |
| baseline (a) (100 audit/task) | 79.81 | 92.48 | | |

- **Margin: +10.62 points** (standard error 0.24); round 4 held-out: +10.70.
- Validity check (test file): 0 of 20 runs with a final old-task floor above test accuracy (more than 3 fails). Baseline (a): 0 of 20.
- **Rule (margin >= 3.0 and validity): MET.**
- Audit-distribution check (verification images, never trained, never audited for that task): 1 of 20 runs with a final old-task floor above verification accuracy; 1 of 20 with any of the run's 55 floors above it at its time point. Largest final floor minus verification accuracy: +0.13 points. Baseline (a): 1 and 2 of 20.

Nested audit sizes (the variant's own outcomes, first n of its stored order, same models):

| n per task | F1 | margin vs baseline (a) | runs with floor > test | runs with floor > verification |
|---|---|---|---|---|
| 100 | 82.93 | +3.12 | 0 | 0 |
| 200 | 86.87 | +7.06 | 0 | 0 |
| 600 | 90.43 | +10.62 | 0 | 1 |

Selection-adjusted floors (each floor at 0.05 / (N K), both arms):

| K | F1 variant | F1 baseline (a) | margin | >= 3.0 | runs with floor > test |
|---|---|---|---|---|---|
| 6 | 89.79 | 77.61 | +12.18 | yes | 0 |
| 100 | 88.88 | 74.46 | +14.42 | yes | 0 |

Matched-inference control (same 1-bit rows, all memory in replay, 12-bit integer inference):

- Accuracy, all tasks: control 95.10, variant 94.75; cost of certification +0.35 points (standard error 0.07).
- Old tasks: control 94.98, variant 94.61; cost +0.38 (standard error 0.08).
- Float forward pass, diagnostic: control 95.10, variant 94.75.

