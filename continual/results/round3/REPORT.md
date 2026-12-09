# Round 3 report: certification cost curve

Written 2026-12-08. Branch `claude/project-thread-6cclqc` (PR 2), not merged. Dev seeds 0 to 4 only;
held-out seeds stay closed; `PREREG_S1.md` not created. The rules were committed in
[DECLARATION.md](DECLARATION.md) before any code (commit `056a7e5`; one line naming the base
revision was corrected in `9aafc5b`, also before any code) and the file has not been edited since.
Full tables: [SUMMARY_ROUND3.md](SUMMARY_ROUND3.md). Values are in points (percentage points of
accuracy), means over seeds 0 to 4, unless stated.

## 1. Verdict

**Negative result.** By the declared rule, no audit size with a total memory of at most 2000 brings
the mean gap between real accuracy and the certified floor to 5 points or less on both benchmarks.
It is not met on either benchmark alone.

- **Closest within total memory 2000**: 7.07 points on Split-MNIST (200 audit examples per
  task, 1000 replay slots) and 11.62 points on Permuted-MNIST (100 per task,
  1000 replay slots).
- **Accuracy is not what fails.** At those two cells the arm is 1.29 and 1.38
  points behind replay with all 2000 examples in the buffer, inside the 5 points allowed. The gap
  condition fails in every cell with total memory at most 2000.
- **What it takes to get under 5 points**: 500 audit examples per task, 3.93
  points on Split-MNIST and 3.69 on Permuted-MNIST. That is 2,500 and
  5,000 stored examples for audit alone, more than the whole budget of 2000, so those cells were run at
  total memory 10000 and cannot satisfy the rule.
- **Predicted before any run.** Section 10 of the declaration worked out from the bound alone that the
  rule was out of reach on Permuted-MNIST under this reading. The runs agree.
- **One labelled reading would meet the rule; the other four would not** (section 4). If "the floor"
  is a single bound on the average accuracy over the old tasks (reading E) instead of one floor per
  task, the rule is met in the same cell on both benchmarks
  (audit 50 at memory 2000, audit 100 at memory 2000). That is a weaker
  certificate: it says nothing about any single task. The declaration fixed the per-task reading for
  the verdict, so the verdict is negative; which certificate is wanted is the owner's call.

The seven cells that exist on both benchmarks with total memory at most 2000:

| Audit size | Total memory | Split-MNIST: mean gap | Split-MNIST: accuracy minus replay | Split-MNIST: both met | Permuted-MNIST: mean gap | Permuted-MNIST: accuracy minus replay | Permuted-MNIST: both met | Rule met |
|---|---|---|---|---|---|---|---|---|
| 10 | 200 | 44.48 | -3.54 | no | 47.21 | -4.68 | no | no |
| 10 | 500 | 45.29 | +0.40 | no | 51.32 | -0.57 | no | no |
| 25 | 500 | 27.43 | -2.26 | no | 28.29 | -2.88 | no | no |
| 10 | 2000 | 43.20 | +0.03 | no | 50.08 | -0.31 | no | no |
| 25 | 2000 | 24.24 | +0.01 | no | 28.75 | -0.29 | no | no |
| 50 | 2000 | 14.71 | +0.29 | no | 17.69 | -0.43 | no | no |
| 100 | 2000 | 10.30 | -0.13 | no | 11.62 | -1.38 | no | no |

## 2. The curve

![Mean gap against audit size](gap_vs_audit_size.svg)

- **The gap is set by the audit size, hardly by anything else.** Across all budgets and both benchmarks
  the mean gap is 43.2 to 51.3 points with 10 audit examples per task, 21.4 to 28.8 with 25,
  14.7 to 19.2 with 50, 9.3 to 11.6 with 100, 6.7 to 7.1 with 200 and 3.7 to 3.9
  with 500.
- **Almost all of the gap is the bound itself**, not a difference between audit examples and test
  set (section 3).
- **Accuracy given up is small while audit takes a small share of memory, and large when it does
  not.** The worst cell is Split-MNIST at total memory 200 with 25 audit examples per task
  (125 of 200 examples in audit): 15.88 points behind replay.

Split-MNIST (5 tasks):

| Total memory | Audit per task | Audit examples | Replay slots | Accuracy | Replay accuracy, all memory in replay | Accuracy given up (paired; seed range) | Test accuracy, old tasks | Floor, old tasks | Mean gap (seed range) |
|---|---|---|---|---|---|---|---|---|---|
| 200 | 10 | 50 | 150 | 75.47 | 79.02 | 3.54 (1.47 to 6.79) | 69.93 | 25.44 | 44.48 (38.01 to 49.03) |
| 200 | 25 | 125 | 75 | 63.14 | 79.02 | 15.88 (10.56 to 18.24) | 54.48 | 29.63 | 24.85 (20.63 to 30.28) |
| 500 | 10 | 50 | 450 | 86.41 | 86.01 | -0.40 (-2.09 to 0.99) | 83.84 | 38.55 | 45.29 (39.85 to 48.93) |
| 500 | 25 | 125 | 375 | 83.75 | 86.01 | 2.26 (-0.27 to 5.12) | 80.45 | 53.02 | 27.43 (23.70 to 31.97) |
| 500 | 50 | 250 | 250 | 81.83 | 86.01 | 4.18 (3.53 to 4.73) | 77.98 | 58.75 | 19.23 (14.33 to 21.11) |
| 2000 | 10 | 50 | 1950 | 91.33 | 91.29 | -0.03 (-0.50 to 0.74) | 90.05 | 46.86 | 43.20 (36.71 to 48.42) |
| 2000 | 25 | 125 | 1875 | 91.30 | 91.29 | -0.01 (-0.64 to 0.86) | 90.09 | 65.86 | 24.24 (21.77 to 27.43) |
| 2000 | 50 | 250 | 1750 | 91.58 | 91.29 | -0.29 (-1.76 to 0.92) | 90.56 | 75.85 | 14.71 (13.04 to 16.59) |
| 2000 | 100 | 500 | 1500 | 91.16 | 91.29 | 0.13 (-1.12 to 0.75) | 89.93 | 79.63 | 10.30 (8.18 to 12.95) |
| 2000 | 200 | 1000 | 1000 | 90.00 | 91.29 | 1.29 (-0.03 to 3.30) | 88.42 | 81.34 | 7.07 (6.10 to 7.85) |
| 10000 | 10 | 50 | 9950 | 92.53 | 92.46 | -0.07 (-1.98 to 1.49) | 91.67 | 45.84 | 45.83 (38.49 to 52.85) |
| 10000 | 25 | 125 | 9875 | 92.48 | 92.46 | -0.03 (-1.44 to 1.25) | 91.67 | 70.22 | 21.44 (15.80 to 27.11) |
| 10000 | 50 | 250 | 9750 | 92.31 | 92.46 | 0.15 (-0.38 to 0.85) | 91.41 | 75.21 | 16.19 (13.82 to 18.09) |
| 10000 | 100 | 500 | 9500 | 92.16 | 92.46 | 0.29 (-0.65 to 1.67) | 91.28 | 81.95 | 9.34 (6.87 to 10.62) |
| 10000 | 200 | 1000 | 9000 | 92.07 | 92.46 | 0.38 (-1.74 to 2.00) | 90.98 | 84.31 | 6.67 (5.90 to 7.79) |
| 10000 | 500 | 2500 | 7500 | 92.34 | 92.46 | 0.12 (-0.57 to 1.94) | 91.50 | 87.57 | 3.93 (2.77 to 4.93) |

Permuted-MNIST (10 tasks):

| Total memory | Audit per task | Audit examples | Replay slots | Accuracy | Replay accuracy, all memory in replay | Accuracy given up (paired; seed range) | Test accuracy, old tasks | Floor, old tasks | Mean gap (seed range) |
|---|---|---|---|---|---|---|---|---|---|
| 200 | 10 | 100 | 100 | 81.17 | 85.85 | 4.68 (3.30 to 6.46) | 79.47 | 32.26 | 47.21 (41.84 to 51.68) |
| 500 | 10 | 100 | 400 | 90.28 | 90.85 | 0.57 (0.01 to 1.07) | 89.59 | 38.27 | 51.32 (46.08 to 56.37) |
| 500 | 25 | 250 | 250 | 87.97 | 90.85 | 2.88 (2.38 to 3.53) | 87.03 | 58.74 | 28.29 (25.24 to 35.17) |
| 2000 | 10 | 100 | 1900 | 93.89 | 94.20 | 0.31 (0.09 to 0.63) | 93.60 | 43.52 | 50.08 (45.26 to 52.83) |
| 2000 | 25 | 250 | 1750 | 93.91 | 94.20 | 0.29 (0.17 to 0.46) | 93.63 | 64.88 | 28.75 (26.36 to 31.23) |
| 2000 | 50 | 500 | 1500 | 93.78 | 94.20 | 0.43 (0.35 to 0.50) | 93.46 | 75.77 | 17.69 (14.41 to 20.51) |
| 2000 | 100 | 1000 | 1000 | 92.82 | 94.20 | 1.38 (1.16 to 1.60) | 92.41 | 80.79 | 11.62 (10.80 to 12.49) |
| 10000 | 10 | 100 | 9900 | 95.62 | 95.50 | -0.12 (-0.61 to 0.20) | 95.53 | 45.57 | 49.97 (47.29 to 52.60) |
| 10000 | 25 | 250 | 9750 | 95.56 | 95.50 | -0.06 (-0.34 to 0.15) | 95.46 | 67.92 | 27.54 (24.41 to 30.04) |
| 10000 | 50 | 500 | 9500 | 95.50 | 95.50 | -0.00 (-0.49 to 0.21) | 95.41 | 79.21 | 16.20 (13.49 to 17.86) |
| 10000 | 100 | 1000 | 9000 | 95.49 | 95.50 | 0.01 (-0.49 to 0.23) | 95.38 | 84.48 | 10.91 (10.39 to 12.35) |
| 10000 | 200 | 2000 | 8000 | 95.40 | 95.50 | 0.10 (-0.43 to 0.64) | 95.27 | 88.46 | 6.81 (6.01 to 7.52) |
| 10000 | 500 | 5000 | 5000 | 95.08 | 95.50 | 0.42 (-0.08 to 0.63) | 94.90 | 91.21 | 3.69 (3.40 to 4.22) |

"Accuracy given up" is replay accuracy minus the arm's accuracy, paired by seed; a negative value
means the arm scored higher. "Replay accuracy" is the `er` arm with all of the total memory in its
buffer.

Gap per old task, Split-MNIST:

| Total memory | Audit per task | task 0 | task 1 | task 2 | task 3 | mean |
|---|---|---|---|---|---|---|
| 200 | 10 | 43.56 | 45.07 | 45.44 | 43.86 | 44.48 |
| 200 | 25 | 27.95 | 24.21 | 23.62 | 23.60 | 24.85 |
| 500 | 10 | 42.24 | 44.29 | 43.86 | 50.77 | 45.29 |
| 500 | 25 | 26.98 | 32.53 | 26.94 | 23.27 | 27.43 |
| 500 | 50 | 18.06 | 23.38 | 22.69 | 12.80 | 19.23 |
| 2000 | 10 | 40.38 | 48.68 | 41.74 | 41.98 | 43.20 |
| 2000 | 25 | 23.17 | 24.79 | 25.78 | 23.20 | 24.24 |
| 2000 | 50 | 14.14 | 19.37 | 13.80 | 11.52 | 14.71 |
| 2000 | 100 | 10.35 | 10.39 | 8.84 | 11.64 | 10.30 |
| 2000 | 200 | 6.89 | 8.02 | 7.64 | 5.76 | 7.07 |
| 10000 | 10 | 41.05 | 50.32 | 46.78 | 45.18 | 45.83 |
| 10000 | 25 | 23.31 | 24.71 | 19.25 | 18.51 | 21.44 |
| 10000 | 50 | 15.63 | 17.14 | 20.45 | 11.56 | 16.19 |
| 10000 | 100 | 8.15 | 9.61 | 7.18 | 12.40 | 9.34 |
| 10000 | 200 | 6.49 | 8.34 | 5.28 | 6.57 | 6.67 |
| 10000 | 500 | 4.13 | 5.24 | 3.35 | 3.00 | 3.93 |

Gap per old task, Permuted-MNIST:

| Total memory | Audit per task | task 0 | task 1 | task 2 | task 3 | task 4 | task 5 | task 6 | task 7 | task 8 | mean |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 200 | 10 | 45.85 | 44.81 | 46.70 | 45.08 | 49.72 | 56.25 | 46.31 | 43.71 | 46.45 | 47.21 |
| 500 | 10 | 54.34 | 49.27 | 57.72 | 49.74 | 51.66 | 44.72 | 53.11 | 53.14 | 48.18 | 51.32 |
| 500 | 25 | 28.24 | 34.97 | 28.60 | 28.87 | 30.18 | 30.42 | 29.68 | 21.81 | 21.83 | 28.29 |
| 2000 | 10 | 52.72 | 51.97 | 50.26 | 48.31 | 58.19 | 44.43 | 47.58 | 48.29 | 48.97 | 50.08 |
| 2000 | 25 | 31.15 | 27.97 | 31.91 | 28.67 | 33.98 | 28.98 | 24.72 | 25.71 | 25.67 | 28.75 |
| 2000 | 50 | 17.12 | 19.32 | 16.61 | 18.75 | 16.27 | 17.82 | 18.26 | 18.98 | 16.08 | 17.69 |
| 2000 | 100 | 13.90 | 10.74 | 10.56 | 10.45 | 12.88 | 11.51 | 11.24 | 13.06 | 10.23 | 11.62 |
| 10000 | 10 | 47.50 | 47.98 | 52.98 | 50.27 | 57.53 | 46.20 | 46.42 | 51.51 | 49.31 | 49.97 |
| 10000 | 25 | 27.04 | 27.21 | 29.00 | 22.51 | 31.97 | 31.99 | 26.08 | 24.74 | 27.28 | 27.54 |
| 10000 | 50 | 15.92 | 15.98 | 15.89 | 18.09 | 16.32 | 15.59 | 16.80 | 15.22 | 15.97 | 16.20 |
| 10000 | 100 | 10.27 | 8.53 | 12.42 | 10.67 | 13.17 | 10.11 | 10.39 | 11.37 | 11.24 | 10.91 |
| 10000 | 200 | 7.53 | 6.33 | 7.71 | 4.72 | 8.11 | 6.41 | 6.05 | 6.43 | 8.03 | 6.81 |
| 10000 | 500 | 4.43 | 3.62 | 4.02 | 2.78 | 4.42 | 3.87 | 4.24 | 2.61 | 3.23 | 3.69 |

## 3. Where the gap comes from

The mean gap splits exactly into (audit accuracy minus floor), which is what the bound costs at
that audit size, and (test accuracy minus audit accuracy).

| Benchmark | Total memory | Audit per task | Audit accuracy minus floor | Test accuracy minus audit accuracy | Mean gap |
|---|---|---|---|---|---|
| Split-MNIST | 200 | 10 | 41.06 | +3.43 | 44.48 |
| Split-MNIST | 200 | 25 | 25.97 | -1.12 | 24.85 |
| Split-MNIST | 500 | 10 | 45.45 | -0.16 | 45.29 |
| Split-MNIST | 500 | 25 | 26.98 | +0.45 | 27.43 |
| Split-MNIST | 500 | 50 | 18.35 | +0.88 | 19.23 |
| Split-MNIST | 2000 | 10 | 45.14 | -1.95 | 43.20 |
| Split-MNIST | 2000 | 25 | 24.94 | -0.71 | 24.24 |
| Split-MNIST | 2000 | 50 | 15.65 | -0.94 | 14.71 |
| Split-MNIST | 2000 | 100 | 10.52 | -0.22 | 10.30 |
| Split-MNIST | 2000 | 200 | 7.21 | -0.13 | 7.07 |
| Split-MNIST | 10000 | 10 | 45.16 | +0.67 | 45.83 |
| Split-MNIST | 10000 | 25 | 23.78 | -2.33 | 21.44 |
| Split-MNIST | 10000 | 50 | 15.79 | +0.41 | 16.19 |
| Split-MNIST | 10000 | 100 | 9.90 | -0.57 | 9.34 |
| Split-MNIST | 10000 | 200 | 6.69 | -0.02 | 6.67 |
| Split-MNIST | 10000 | 500 | 3.85 | +0.08 | 3.93 |
| Permuted-MNIST | 200 | 10 | 50.63 | -3.42 | 47.21 |
| Permuted-MNIST | 500 | 10 | 51.29 | +0.03 | 51.32 |
| Permuted-MNIST | 500 | 25 | 29.70 | -1.41 | 28.29 |
| Permuted-MNIST | 2000 | 10 | 51.15 | -1.06 | 50.08 |
| Permuted-MNIST | 2000 | 25 | 28.45 | +0.30 | 28.75 |
| Permuted-MNIST | 2000 | 50 | 17.70 | -0.01 | 17.69 |
| Permuted-MNIST | 2000 | 100 | 11.59 | +0.03 | 11.62 |
| Permuted-MNIST | 10000 | 10 | 51.10 | -1.14 | 49.97 |
| Permuted-MNIST | 10000 | 25 | 27.46 | +0.08 | 27.54 |
| Permuted-MNIST | 10000 | 50 | 16.52 | -0.32 | 16.20 |
| Permuted-MNIST | 10000 | 100 | 10.52 | +0.38 | 10.91 |
| Permuted-MNIST | 10000 | 200 | 6.63 | +0.18 | 6.81 |
| Permuted-MNIST | 10000 | 500 | 3.76 | -0.07 | 3.69 |

- With 100 or more audit examples per task the second part is between
  -0.57 and +0.08 points on Split-MNIST and
  between -0.07 and +0.38 on
  Permuted-MNIST. With fewer examples it is noisier
  (-3.42 to +3.43
  over all cells).

## 4. Other readings (labelled; none of them decides the verdict)

The declaration fixed one reading for the verdict and named five others to report. Mean gap under
each, from the same runs:

| Benchmark | Total memory | Audit per task | declared (all floors of a run at once) | B: final model's floors at once | A: each floor on its own | D: declared bound, last task included | E: one floor for the average | Accuracy minus replay |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 200 | 10 | 44.48 | 40.01 | 31.34 | 44.34 | 17.52 | -3.54 |
| Split-MNIST | 200 | 25 | 24.85 | 21.71 | 15.87 | 23.80 | 7.57 | -15.88 |
| Split-MNIST | 500 | 10 | 45.29 | 39.55 | 29.08 | 44.79 | 12.37 | +0.40 |
| Split-MNIST | 500 | 25 | 27.43 | 23.63 | 17.05 | 25.69 | 8.12 | -2.26 |
| Split-MNIST | 500 | 50 | 19.23 | 16.60 | 12.07 | 17.73 | 6.29 | -4.18 |
| Split-MNIST | 2000 | 10 | 43.20 | 37.00 | 26.13 | 43.06 | 8.81 | +0.03 |
| Split-MNIST | 2000 | 25 | 24.24 | 20.40 | 14.06 | 23.79 | 5.49 | +0.01 |
| Split-MNIST | 2000 | 50 | 14.71 | 12.25 | 8.21 | 14.10 | 3.02 | +0.29 |
| Split-MNIST | 2000 | 100 | 10.30 | 8.68 | 5.98 | 10.48 | 2.58 | -0.13 |
| Split-MNIST | 2000 | 200 | 7.07 | 5.98 | 4.15 | 6.62 | 1.89 | -1.29 |
| Split-MNIST | 10000 | 10 | 45.83 | 39.69 | 28.88 | 45.60 | 11.60 | +0.07 |
| Split-MNIST | 10000 | 25 | 21.44 | 17.66 | 11.51 | 21.72 | 3.03 | +0.03 |
| Split-MNIST | 10000 | 50 | 16.19 | 13.72 | 9.66 | 15.33 | 4.45 | -0.15 |
| Split-MNIST | 10000 | 100 | 9.34 | 7.78 | 5.23 | 9.29 | 2.03 | -0.29 |
| Split-MNIST | 10000 | 200 | 6.67 | 5.64 | 3.93 | 6.21 | 1.82 | -0.38 |
| Split-MNIST | 10000 | 500 | 3.93 | 3.35 | 2.37 | 3.68 | 1.18 | -0.12 |
| Permuted-MNIST | 200 | 10 | 47.21 | 39.61 | 25.61 | 47.42 | 4.43 | -4.68 |
| Permuted-MNIST | 500 | 10 | 51.32 | 43.06 | 28.41 | 50.87 | 6.83 | -0.57 |
| Permuted-MNIST | 500 | 25 | 28.29 | 22.78 | 13.88 | 27.84 | 2.67 | -2.88 |
| Permuted-MNIST | 2000 | 10 | 50.08 | 41.33 | 26.32 | 49.76 | 4.53 | -0.31 |
| Permuted-MNIST | 2000 | 25 | 28.75 | 23.22 | 14.52 | 28.89 | 3.70 | -0.29 |
| Permuted-MNIST | 2000 | 50 | 17.69 | 14.16 | 8.71 | 18.06 | 2.23 | -0.43 |
| Permuted-MNIST | 2000 | 100 | 11.62 | 9.35 | 5.81 | 11.45 | 1.64 | -1.38 |
| Permuted-MNIST | 10000 | 10 | 49.97 | 41.03 | 25.88 | 49.90 | 3.85 | +0.12 |
| Permuted-MNIST | 10000 | 25 | 27.54 | 22.04 | 13.55 | 27.31 | 3.07 | +0.06 |
| Permuted-MNIST | 10000 | 50 | 16.20 | 12.79 | 7.65 | 16.98 | 1.59 | +0.00 |
| Permuted-MNIST | 10000 | 100 | 10.91 | 8.79 | 5.54 | 10.83 | 1.75 | -0.01 |
| Permuted-MNIST | 10000 | 200 | 6.81 | 5.51 | 3.47 | 6.85 | 1.10 | -0.10 |
| Permuted-MNIST | 10000 | 500 | 3.69 | 2.97 | 1.83 | 3.69 | 0.50 | -0.42 |

Would the rule be met?

| Reading | Rule met | Where |
|---|---|---|
| Declared (section 8) | no | nowhere |
| B: final model's floors at once, same cell on both benchmarks | no | nowhere |
| A: each floor on its own, same cell on both benchmarks | no | nowhere |
| D: declared bound, last task included, same cell on both benchmarks | no | nowhere |
| E: one floor for the average, same cell on both benchmarks | YES | audit 50 / memory 2000, audit 100 / memory 2000 |
| C: free pairing, declared bound | no | Split-MNIST: nowhere; Permuted-MNIST: nowhere |
| A with C | no | Split-MNIST: audit 200 / memory 2000; Permuted-MNIST: nowhere |
| E with C | YES | Split-MNIST: audit 50 / memory 2000, audit 100 / memory 2000, audit 200 / memory 2000; Permuted-MNIST: audit 10 / memory 200, audit 25 / memory 500, audit 10 / memory 2000, audit 25 / memory 2000, audit 50 / memory 2000, audit 100 / memory 2000 |

- **A (each floor is its own 95% bound, the most literal reading)**: the smallest mean gap within
  total memory 2000 is 4.15 on Split-MNIST (audit 200, memory 2000), which is under
  5, and 5.81 on Permuted-MNIST (audit 100, memory 2000), which is not. So the rule is
  not met under A, with the declared pairing or with free pairing.
- **B and D** change the numbers by a few points and no outcome.
- **E (one floor for the average over old tasks)** is far tighter because it pools the audit
  examples of all old tasks into one bound. At audit 100 and memory 2000 the mean gap is
  2.58 on Split-MNIST and 1.64 on Permuted-MNIST, with the arm
  0.13 and 1.38 points behind replay, so the rule's two conditions hold on
  both benchmarks.
- **What E does not give.** It certifies the average only. In that same cell the pooled floor is
  87.36% on Split-MNIST while the weakest old task tests at 85.56%
  (mean of seeds); the test accuracy of a single task is below the pooled floor in
  5 of 20 task-seed pairs on Split-MNIST and
  11 of 45 on Permuted-MNIST.
- **Is E a valid floor for the average?** The declaration cited a result from memory for this. It was
  checked afterwards by exact enumeration over accuracy vectors with unequal per-task accuracies: the
  largest probability that the pooled floor exceeds the true average was at most 5%
  ([logs/07_reading_E_check.txt](logs/07_reading_E_check.txt)). That check is post hoc arithmetic, not a
  run, and it covers the cases it lists, not every case.

## 5. Disjointness

- **The assertion never fired**: 0 of 145 runs. It checked 78,636,160 training rows
  (every row of every gradient step, new and replayed) against 90,500 audit examples.
- **It can fire.** The unit tests include a learner that replays audit rows; the assertion stops it
  before the gradient step, and the runner then writes a marker and exits with status 3
  ([logs/01_tests.log](logs/01_tests.log)).
- **The audit cannot reach the learner.** A test shows that drawing different audit examples leaves
  the trained weights bit-identical, and another that the learner is bit-identical to the unchanged
  `Replay` class with the same buffer size.
- **Stated in the declaration, now counted**: on Permuted-MNIST the image behind 55,750 of
  55,750 audit examples was also in the training data of another task, under a different
  pixel order. On Split-MNIST the count is 0 of 34,750. This comes from how
  `data.py` builds Permuted-MNIST and was not changed.
- **Pixel twins**: 0 audit examples have a pixel-identical twin with the same label in the same
  task's training data.

| Benchmark | Total memory | Audit per task | Floors computed | Above test accuracy: declared | B | A | Training rows checked | Audit examples drawn | Assertion fired | Audit examples whose image was trained in another task | Audit examples with a pixel twin in own training data |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 200 | 10 | 75 | 0 | 0 | 0 | 538240 | 250 | 0 | 0 | 0 |
| Split-MNIST | 200 | 25 | 75 | 0 | 0 | 0 | 538240 | 625 | 0 | 0 | 0 |
| Split-MNIST | 500 | 10 | 75 | 0 | 0 | 0 | 538240 | 250 | 0 | 0 | 0 |
| Split-MNIST | 500 | 25 | 75 | 0 | 0 | 0 | 538240 | 625 | 0 | 0 | 0 |
| Split-MNIST | 500 | 50 | 75 | 0 | 2 | 2 | 536960 | 1250 | 0 | 0 | 0 |
| Split-MNIST | 2000 | 10 | 75 | 0 | 0 | 0 | 538240 | 250 | 0 | 0 | 0 |
| Split-MNIST | 2000 | 25 | 75 | 0 | 0 | 1 | 538240 | 625 | 0 | 0 | 0 |
| Split-MNIST | 2000 | 50 | 75 | 0 | 0 | 2 | 536960 | 1250 | 0 | 0 | 0 |
| Split-MNIST | 2000 | 100 | 75 | 0 | 1 | 2 | 535680 | 2500 | 0 | 0 | 0 |
| Split-MNIST | 2000 | 200 | 75 | 0 | 0 | 7 | 533120 | 5000 | 0 | 0 | 0 |
| Split-MNIST | 10000 | 10 | 75 | 0 | 0 | 0 | 538240 | 250 | 0 | 0 | 0 |
| Split-MNIST | 10000 | 25 | 75 | 0 | 0 | 1 | 538240 | 625 | 0 | 0 | 0 |
| Split-MNIST | 10000 | 50 | 75 | 0 | 0 | 1 | 536960 | 1250 | 0 | 0 | 0 |
| Split-MNIST | 10000 | 100 | 75 | 0 | 0 | 2 | 535680 | 2500 | 0 | 0 | 0 |
| Split-MNIST | 10000 | 200 | 75 | 1 | 1 | 4 | 533120 | 5000 | 0 | 0 | 0 |
| Split-MNIST | 10000 | 500 | 75 | 0 | 0 | 2 | 526080 | 12500 | 0 | 0 | 0 |
| Permuted-MNIST | 200 | 10 | 275 | 0 | 0 | 0 | 5395200 | 500 | 0 | 500 | 0 |
| Permuted-MNIST | 500 | 10 | 275 | 0 | 0 | 0 | 5395200 | 500 | 0 | 500 | 0 |
| Permuted-MNIST | 500 | 25 | 275 | 0 | 0 | 0 | 5395200 | 1250 | 0 | 1250 | 0 |
| Permuted-MNIST | 2000 | 10 | 275 | 0 | 0 | 0 | 5395200 | 500 | 0 | 500 | 0 |
| Permuted-MNIST | 2000 | 25 | 275 | 0 | 0 | 0 | 5395200 | 1250 | 0 | 1250 | 0 |
| Permuted-MNIST | 2000 | 50 | 275 | 0 | 0 | 2 | 5392000 | 2500 | 0 | 2500 | 0 |
| Permuted-MNIST | 2000 | 100 | 275 | 0 | 0 | 7 | 5387520 | 5000 | 0 | 5000 | 0 |
| Permuted-MNIST | 10000 | 10 | 275 | 0 | 0 | 0 | 5395200 | 500 | 0 | 500 | 0 |
| Permuted-MNIST | 10000 | 25 | 275 | 0 | 0 | 0 | 5395200 | 1250 | 0 | 1250 | 0 |
| Permuted-MNIST | 10000 | 50 | 275 | 0 | 0 | 0 | 5392000 | 2500 | 0 | 2500 | 0 |
| Permuted-MNIST | 10000 | 100 | 275 | 0 | 0 | 9 | 5387520 | 5000 | 0 | 5000 | 0 |
| Permuted-MNIST | 10000 | 200 | 275 | 0 | 0 | 6 | 5379200 | 10000 | 0 | 10000 | 0 |
| Permuted-MNIST | 10000 | 500 | 275 | 0 | 1 | 11 | 5351040 | 25000 | 0 | 25000 | 0 |

**Floors above test accuracy.** Under the declared reading, 1 of 4,775 floors
was above the test accuracy of the same model on the same task (1 on Split-MNIST,
0 on Permuted-MNIST). Under reading A, where each floor is allowed to fail 5% of
the time, 59 of 4,775 were (24 of 1,200 and
35 of 3,575). Test accuracy is itself measured on a finite
test set, so a floor slightly above it is not proof that the bound failed.

## 6. What ran, what failed

- **Tests**: 64 of 64 pass (40 from rounds 1 and 2, 24 new).
- **Smoke test**: passed first time ([logs/02_smoke.log](logs/02_smoke.log)).
- **Grid**: 145 of 145 declared runs finished (80 Split-MNIST,
  65 Permuted-MNIST). Errors: 0. Over the compute budget: 0
  (highest use 0.9995 of budget).
- **Baselines**: 10 new `er` runs at total memory 10000, with the unchanged arm through the unchanged
  `run_dev.py`.
- **Harness files** (`arms.py`, `gate.py`, `data.py`, `run_dev.py`, `summarize.py`) and all round-1 and
  round-2 files are byte-identical to before. Every result file records one hash of the code it ran:
  `e1f3c775f97e`.

| Benchmark | Total memory | Audit per task | Ledger units used / budget | Wall seconds per run (mean) | Integer minus float accuracy (mean) |
|---|---|---|---|---|---|
| Split-MNIST | 200 | 10 | 0.9972 | 8.0 | -0.00 |
| Split-MNIST | 200 | 25 | 0.9979 | 8.2 | -0.00 |
| Split-MNIST | 500 | 10 | 0.9972 | 8.1 | +0.00 |
| Split-MNIST | 500 | 25 | 0.9979 | 8.2 | +0.00 |
| Split-MNIST | 500 | 50 | 0.9967 | 7.9 | +0.01 |
| Split-MNIST | 2000 | 10 | 0.9972 | 8.1 | +0.01 |
| Split-MNIST | 2000 | 25 | 0.9979 | 8.2 | +0.01 |
| Split-MNIST | 2000 | 50 | 0.9967 | 7.9 | +0.00 |
| Split-MNIST | 2000 | 100 | 0.9966 | 7.8 | -0.00 |
| Split-MNIST | 2000 | 200 | 0.9965 | 8.0 | +0.01 |
| Split-MNIST | 10000 | 10 | 0.9972 | 8.0 | +0.01 |
| Split-MNIST | 10000 | 25 | 0.9979 | 8.2 | -0.01 |
| Split-MNIST | 10000 | 50 | 0.9967 | 7.9 | +0.01 |
| Split-MNIST | 10000 | 100 | 0.9966 | 7.8 | -0.01 |
| Split-MNIST | 10000 | 200 | 0.9965 | 8.0 | +0.00 |
| Split-MNIST | 10000 | 500 | 0.9974 | 8.5 | -0.00 |
| Permuted-MNIST | 200 | 10 | 0.9993 | 185.2 | -0.02 |
| Permuted-MNIST | 500 | 10 | 0.9993 | 185.0 | -0.00 |
| Permuted-MNIST | 500 | 25 | 0.9995 | 181.7 | -0.01 |
| Permuted-MNIST | 2000 | 10 | 0.9993 | 186.1 | +0.00 |
| Permuted-MNIST | 2000 | 25 | 0.9995 | 185.9 | +0.00 |
| Permuted-MNIST | 2000 | 50 | 0.9994 | 184.6 | -0.00 |
| Permuted-MNIST | 2000 | 100 | 0.9994 | 186.0 | +0.00 |
| Permuted-MNIST | 10000 | 10 | 0.9993 | 185.9 | +0.00 |
| Permuted-MNIST | 10000 | 25 | 0.9995 | 186.1 | +0.00 |
| Permuted-MNIST | 10000 | 50 | 0.9994 | 182.9 | -0.00 |
| Permuted-MNIST | 10000 | 100 | 0.9994 | 186.7 | -0.00 |
| Permuted-MNIST | 10000 | 200 | 0.9995 | 186.9 | +0.00 |
| Permuted-MNIST | 10000 | 500 | 0.9994 | 186.2 | +0.00 |

| Benchmark | Total memory | Source | Accuracy (seed range) | Wall seconds per run (mean) |
|---|---|---|---|---|
| Split-MNIST | 200 | round 1, `results/dev/` | 79.02 (77.60 to 80.41) | 0.8 |
| Split-MNIST | 500 | round 1, `results/dev/` | 86.01 (84.24 to 87.26) | 0.8 |
| Split-MNIST | 2000 | round 1, `results/dev/` | 91.29 (90.47 to 92.00) | 0.8 |
| Split-MNIST | 10000 | round 3, `results/round3/baseline_er/` (unchanged `er` arm) | 92.46 (91.20 to 93.65) | 0.8 |
| Permuted-MNIST | 200 | round 1, `results/dev/` | 85.85 (85.19 to 86.67) | 7.8 |
| Permuted-MNIST | 500 | round 1, `results/dev/` | 90.85 (89.89 to 91.26) | 7.9 |
| Permuted-MNIST | 2000 | round 1, `results/dev/` | 94.20 (93.94 to 94.42) | 7.9 |
| Permuted-MNIST | 10000 | round 3, `results/round3/baseline_er/` (unchanged `er` arm) | 95.50 (95.03 to 95.69) | 8.7 |

## 7. Judgment calls, deviations, and things that looked wrong

Readings fixed in the declaration before any code (each was an open point in the instructions):

1. **"Clopper-Pearson at 95%"** is read as every floor of a run holding at once, which is how
   `gate.py` defines the certificate. Each floor then uses `delta_each` = 0.05/15 on Split-MNIST and
   0.05/55 on Permuted-MNIST. The literal per-floor reading is reported as A.
2. **Floors are per task**, and the mean gap is the average of the per-task gaps on the old tasks at
   the end of the stream. A single floor for the average is reported as E.
3. **Total memory budgets** are round 1's 200, 500 and 2000, plus 10000 so that every audit size could
   be run on both benchmarks. Audit sizes that leave no replay slot in a budget are not run there.
4. **"On both benchmarks"** is read as the same audit size and the same total memory on both. Free
   pairing is reported as C.
5. **Nothing is gated.** The measured model is the learner's current weights with the exact integer
   inference of `gate.py`, as for the round-1 candidate. Its accuracy differs from the float forward
   pass by at most 0.02 points (cell means).
6. **An example's identity** is (task number, MNIST training-image index).

Deviations from the declared procedure:

1. **Declaration, second commit.** Another session's documentation commit (`cd192e7`) landed on the
   branch just before the declaration was committed. The line naming the base revision was corrected
   in `9aafc5b`. No code or result existed at either commit.
2. **Arithmetic before the declaration.** Section 10 of the declaration was computed before the
   declaration was committed, with the unchanged `clopper_pearson_lb` and committed round-1 results.
   The script was committed with the code ([logs/00_feasibility_arithmetic.py](logs/00_feasibility_arithmetic.py)).
3. **Summary script written late.** The procedure listed it with the code. It was written while the
   Split-MNIST grid was running and committed with the Split-MNIST results. Its verdict logic was
   finished before any Permuted-MNIST result existed; the plot layout and the JSON output were added
   after Split-MNIST results were visible. It only reads result files.
4. **Parallel runs.** Split-MNIST ran as four processes, Permuted-MNIST as five (the fifth was started
   3.5 minutes after the others to shorten the slowest block). Results do not depend on this; wall
   seconds do.
5. **Two git revisions in the result files.** Split-MNIST files name `597af3c`, Permuted-MNIST files
   name `b955c7e` (the commit that added the Split-MNIST results). The code hash in every file is the
   same.
6. **One new test failed on its first run** because the test passed the wrong tasks to a helper. The
   test was fixed; no harness or round-2 file was touched.

Things that looked wrong or are worth knowing. None was fixed:

1. **Permuted-MNIST reuses images across tasks** (section 5). The audit examples are disjoint from
   training data as (task, image) pairs, but not as images. The audit-against-test difference in
   section 3 is the place where an effect of this would show.
2. **Wall time is not matched.** A round-3 run takes about 8 seconds on
   Split-MNIST and 186 on Permuted-MNIST, against
   0.8 and 7.9 for replay.
   Nearly all of it is the exact integer inference on the test sets, which the harness does not
   charge to the ledger. Round 1 reported the same thing for its candidate.
3. **The declared rule could not be met on Permuted-MNIST whatever the learner did.** With 100 audit
   examples per task and 55 floors sharing 5%, the floor is 93.2% even when every audit example is
   correct (arithmetic, section 10 of the declaration). The owner's rule was kept as written.
4. **Reading E leans on a result cited from memory** (Hoeffding 1956) for its validity with unequal
   per-task accuracies. The source was not re-read; the claim was checked numerically instead
   (section 4). That check and its script were added after the results were seen.
5. **Five seeds.** The mean gap moves by several points between seeds at small audit sizes (ranges in
   section 2).

## 8. For the paper outline

Row 5.1, "How the floor tightens with audit size when audit data never touches training", can now
be filled from this report. `docs/PAPER_OUTLINE.md` and `ROADMAP.md` were not edited here.

## Commands, revisions and timings

From the repo root, with the venv of the README (Python 3.12.14, torch 2.15.0, numpy 2.5.5):

```bash
python -m pytest -q continual/tests
python -I continual/run_round3.py --benchmark split --audit 10 --memory 200 --seeds 0 --out continual/results/round3/smoke
python -I continual/run_round3.py --benchmark split --skip-existing
python -I continual/run_dev.py --benchmark split --arms er --memory 10000 --out continual/results/round3/baseline_er
python -I continual/run_round3.py --benchmark permuted --skip-existing
python -I continual/run_dev.py --benchmark permuted --arms er --memory 10000 --out continual/results/round3/baseline_er
python -I continual/summarize_round3.py --json continual/results/round3/summary_round3.json > continual/results/round3/SUMMARY_ROUND3.md
python -I continual/results/round3/logs/06_build_report.py continual/results/round3/SUMMARY_ROUND3.md continual/results/round3/summary_round3.json continual/results/round3/REPORT.md continual/results/round3/logs
```

The grids were split over parallel processes by total memory; the exact command of each process is
the first line of its log in [logs/](logs/).

| Step | Wall time |
|---|---|
| Split-MNIST grid, 80 runs, 4 processes | 4 min 4 s |
| Permuted-MNIST grid, 65 runs, 5 processes, with its 5 baseline runs | 46 min 54 s |

Commits: `056a7e5` declaration, `9aafc5b` base-revision line, `597af3c` code and tests, `b955c7e`
Split-MNIST results, `cca005c` Permuted-MNIST results; this report, the summary and the plot follow
in the next commit.
