# Round 2 morning report

Written 2026-12-08. Branch `claude/project-thread-6cclqc` (PR 2), not merged. Dev seeds 0-4 only;
held-out seeds untouched; `PREREG_S1.md` not created. Rules and arm definitions were committed in
[DECLARATION.md](DECLARATION.md) (commit `1021b3b`) before any code, and that file has not been
edited since. Full tables: [SUMMARY_ROUND2.md](SUMMARY_ROUND2.md).

## 1. Verdict

**By the declared rule, D works (within 2 points of replay at M=200 and M=500 on both benchmarks), so
the kill rule is not triggered; C also works (M=500); A and B fail.**

Read this before acting on it. C and D reach replay for two reasons: they get more replay data, and
the model is trained on its own audit examples, so the gate mostly stops rejecting (on
Permuted-MNIST, 0 to 10 rejections in about 800 checks per cell). The second reason is also what
makes their certificate invalid (stated in the declaration before the run, confirmed by the
numbers in section 3). Among
the arms whose audit examples are still held out (round 1, A, B), every one trails replay by more
than 5 points in all six cells. So the result is: accuracy can be recovered or the certificate
can be kept, and round 2 found no arm that does both.

| arm | verdict | budgets within 2 points on both benchmarks | cells below -5 points | counted violations |
|---|---|---|---|---|
| round-1 candidate | fails | none | 6 of 6 | 0 |
| A fallback | fails | none | 6 of 6 | 0 |
| B Clopper-Pearson | fails | none | 6 of 6 | 0 |
| C audit reuse | works | M=500 | 1 of 6 | 0 |
| D all three | works | M=200, M=500 | 1 of 6 | 0 |

"Counted violations" is the harness's measure (test accuracy below floor minus eps). It is 0
everywhere, including for C and D, because the floors are far below real accuracy. It does not
show that the C and D certificates are sound; see section 3.

## 2. Every arm against replay at matched memory

Arm minus replay, percentage points, paired by seed, 5 seeds per cell. Seed range is the lowest
and highest per-seed difference.

**Split-MNIST**

| M | arm | arm ACC % | replay ACC % | paired mean diff | seed range | seeds ahead |
|---|---|---|---|---|---|---|
| 200 | round-1 candidate | 47.57 | 79.02 | -31.44 | -44.78 to -9.31 | 0/5 |
| 200 | A fallback | 55.79 | 79.02 | -23.23 | -46.02 to -9.18 | 0/5 |
| 200 | B Clopper-Pearson | 47.57 | 79.02 | -31.44 | -44.78 to -9.31 | 0/5 |
| 200 | C audit reuse | 76.66 | 79.02 | -2.36 | -8.66 to +0.60 | 2/5 |
| 200 | D all three | 77.87 | 79.02 | -1.15 | -2.60 to +0.60 | 2/5 |
| 500 | round-1 candidate | 61.77 | 86.01 | -24.23 | -42.28 to -9.79 | 0/5 |
| 500 | A fallback | 57.54 | 86.01 | -28.46 | -47.46 to +5.67 | 1/5 |
| 500 | B Clopper-Pearson | 64.11 | 86.01 | -21.90 | -32.15 to -15.55 | 0/5 |
| 500 | C audit reuse | 87.34 | 86.01 | +1.33 | -0.73 to +3.35 | 4/5 |
| 500 | D all three | 87.24 | 86.01 | +1.24 | -1.53 to +4.58 | 3/5 |
| 2000 | round-1 candidate | 63.47 | 91.29 | -27.82 | -52.69 to -5.90 | 0/5 |
| 2000 | A fallback | 58.91 | 91.29 | -32.38 | -52.75 to -7.66 | 0/5 |
| 2000 | B Clopper-Pearson | 52.06 | 91.29 | -39.24 | -59.84 to -24.38 | 0/5 |
| 2000 | C audit reuse | 82.43 | 91.29 | -8.86 | -52.59 to +2.37 | 4/5 |
| 2000 | D all three | 83.91 | 91.29 | -7.38 | -14.41 to +2.03 | 1/5 |

**Permuted-MNIST**

| M | arm | arm ACC % | replay ACC % | paired mean diff | seed range | seeds ahead |
|---|---|---|---|---|---|---|
| 200 | round-1 candidate | 72.15 | 85.85 | -13.70 | -24.62 to -1.86 | 0/5 |
| 200 | A fallback | 68.65 | 85.85 | -17.20 | -40.96 to -6.82 | 0/5 |
| 200 | B Clopper-Pearson | 72.15 | 85.85 | -13.70 | -24.62 to -1.86 | 0/5 |
| 200 | C audit reuse | 84.74 | 85.85 | -1.11 | -3.20 to -0.24 | 0/5 |
| 200 | D all three | 84.74 | 85.85 | -1.11 | -3.20 to -0.24 | 0/5 |
| 500 | round-1 candidate | 66.14 | 90.85 | -24.71 | -38.40 to -9.93 | 0/5 |
| 500 | A fallback | 65.07 | 90.85 | -25.78 | -36.67 to -19.20 | 0/5 |
| 500 | B Clopper-Pearson | 67.48 | 90.85 | -23.37 | -38.40 to -3.24 | 0/5 |
| 500 | C audit reuse | 90.15 | 90.85 | -0.70 | -1.17 to +0.01 | 1/5 |
| 500 | D all three | 90.15 | 90.85 | -0.70 | -1.17 to +0.01 | 1/5 |
| 2000 | round-1 candidate | 87.05 | 94.20 | -7.15 | -10.76 to -1.95 | 0/5 |
| 2000 | A fallback | 75.42 | 94.20 | -18.78 | -36.59 to -7.35 | 0/5 |
| 2000 | B Clopper-Pearson | 74.21 | 94.20 | -20.00 | -34.21 to -7.67 | 0/5 |
| 2000 | C audit reuse | 93.77 | 94.20 | -0.43 | -0.79 to -0.14 | 0/5 |
| 2000 | D all three | 93.83 | 94.20 | -0.37 | -0.57 to -0.14 | 0/5 |

## 3. Gate rejection rate, floors against real accuracy, floors at or below zero

Floors are over all (seed, task) pairs. "Acc at finish" is the deployed model's test accuracy on a
task right after that task; the next column is how far below it the certified floor sits.

| benchmark | M | arm | audit per task | reject rate | mean floor | floors <= 0 | acc at finish | acc at finish minus floor | min margin | violations |
|---|---|---|---|---|---|---|---|---|---|---|
| split | 200 | round-1 candidate | 20 | 0.875 | -0.108 | 13/25 | 0.457 | 0.565 | +0.481 | 0 |
| split | 200 | A fallback | 20 | 0.878 | -0.066 | 12/25 | 0.504 | 0.570 | +0.433 | 0 |
| split | 200 | B Clopper-Pearson | 20 | 0.875 | 0.228 | 13/25 | 0.457 | 0.229 | +0.020 | 0 |
| split | 200 | C audit reuse | 20 | 0.305 | 0.374 | 1/25 | 0.947 | 0.573 | +0.115 | 0 |
| split | 200 | D all three | 20 | 0.229 | 0.498 | 0/25 | 0.986 | 0.488 | +0.023 | 0 |
| split | 500 | round-1 candidate | 50 | 0.802 | 0.230 | 9/25 | 0.588 | 0.358 | +0.240 | 0 |
| split | 500 | A fallback | 50 | 0.856 | 0.178 | 11/25 | 0.533 | 0.356 | +0.244 | 0 |
| split | 500 | B Clopper-Pearson | 50 | 0.822 | 0.403 | 8/25 | 0.573 | 0.171 | +0.020 | 0 |
| split | 500 | C audit reuse | 50 | 0.331 | 0.582 | 1/25 | 0.939 | 0.356 | +0.163 | 0 |
| split | 500 | D all three | 50 | 0.537 | 0.691 | 0/25 | 0.934 | 0.243 | +0.061 | 0 |
| split | 2000 | round-1 candidate | 200 | 0.795 | 0.403 | 8/25 | 0.582 | 0.179 | +0.158 | 0 |
| split | 2000 | A fallback | 200 | 0.820 | 0.373 | 9/25 | 0.552 | 0.179 | +0.158 | 0 |
| split | 2000 | B Clopper-Pearson | 200 | 0.838 | 0.399 | 10/25 | 0.467 | 0.068 | +0.020 | 0 |
| split | 2000 | C audit reuse | 200 | 0.584 | 0.673 | 3/25 | 0.854 | 0.181 | +0.093 | 0 |
| split | 2000 | D all three | 200 | 0.750 | 0.633 | 3/25 | 0.727 | 0.094 | +0.020 | 0 |
| permuted | 200 | round-1 candidate | 10 | 0.837 | -0.067 | 18/50 | 0.727 | 0.794 | +0.504 | 0 |
| permuted | 200 | A fallback | 10 | 0.834 | -0.169 | 23/50 | 0.640 | 0.809 | +0.643 | 0 |
| permuted | 200 | B Clopper-Pearson | 10 | 0.837 | 0.169 | 4/50 | 0.727 | 0.558 | +0.105 | 0 |
| permuted | 200 | C audit reuse | 10 | 0.000 | 0.169 | 2/50 | 0.965 | 0.796 | +0.510 | 0 |
| permuted | 200 | D all three | 10 | 0.000 | 0.252 | 0/50 | 0.965 | 0.713 | +0.431 | 0 |
| permuted | 500 | round-1 candidate | 25 | 0.869 | 0.154 | 18/50 | 0.656 | 0.501 | +0.412 | 0 |
| permuted | 500 | A fallback | 25 | 0.897 | 0.069 | 24/50 | 0.577 | 0.508 | +0.407 | 0 |
| permuted | 500 | B Clopper-Pearson | 25 | 0.868 | 0.336 | 1/50 | 0.666 | 0.330 | +0.076 | 0 |
| permuted | 500 | C audit reuse | 25 | 0.012 | 0.459 | 0/50 | 0.965 | 0.506 | +0.327 | 0 |
| permuted | 500 | D all three | 25 | 0.012 | 0.543 | 0/50 | 0.965 | 0.423 | +0.222 | 0 |
| permuted | 2000 | round-1 candidate | 100 | 0.748 | 0.572 | 4/50 | 0.830 | 0.258 | +0.211 | 0 |
| permuted | 2000 | A fallback | 100 | 0.795 | 0.493 | 11/50 | 0.748 | 0.255 | +0.178 | 0 |
| permuted | 2000 | B Clopper-Pearson | 100 | 0.826 | 0.543 | 0/50 | 0.700 | 0.157 | +0.093 | 0 |
| permuted | 2000 | C audit reuse | 100 | 0.001 | 0.713 | 0/50 | 0.965 | 0.252 | +0.188 | 0 |
| permuted | 2000 | D all three | 100 | 0.005 | 0.811 | 0/50 | 0.965 | 0.155 | +0.080 | 0 |

What these numbers say:

- **B tightens the floor but makes the gate stricter.** The gap between real accuracy and the floor
  shrinks (Split: 0.565 to 0.229, 0.358 to 0.171, 0.179 to 0.068; Permuted: 0.794 to 0.558, 0.501 to
  0.330, 0.258 to 0.157, for M = 200, 500, 2000). But the Clopper-Pearson bound falls faster per
  audit error near 100%, so with the same eps it tolerates fewer errors than Hoeffding (table
  below, computed from `gate.py`). At M=2000 accuracy dropped 11 to 13 points against round 1.
  Clopper-Pearson floors cannot go below zero; the zero floors for B are tasks the deployed model
  had not learned at all (0 audit examples correct).
- **A does not change what gets deployed.** The reject rate stays at 0.79 to 0.90 and the deployed
  model stays stale. The learner's own weights are much better than what the gate lets through
  (next table), but they are not certified.
- **C and D: the gate stops rejecting.** On Permuted-MNIST the gate rejected 0 of 805, 10 of 810 and
  1 of 776 checks for C, and 0 of 805, 10 of 810 and 4 of 779 for D (M = 200, 500, 2000). On Split
  the reject rate falls to 0.23 to 0.54 at M=200 and M=500; at M=2000 it is 0.58 for C and 0.75
  for D.

**Audit errors the gate tolerates** (starting from all audit examples correct, eps = 0.02,
`delta_each` = 2.5e-6; computed from the bound functions, not from runs):

| audit examples per task | 10 | 20 | 25 | 50 | 100 | 200 |
|---|---|---|---|---|---|---|
| Hoeffding | 0 | 0 | 0 | 1 | 2 | 4 |
| Clopper-Pearson | 0 | 0 | 0 | 0 | 0 | 1 |

**Forgetting.** On Permuted-MNIST at every budget, and on Split at M=200, C and D forget as much as
plain replay: the worst task drops 6 to 41 points, where the gate is meant to hold the drop on the
audit examples to about 2. On Split at M=500 and M=2000 they forget less than replay. BWT is final
accuracy minus accuracy right after the task, averaged over old tasks; both columns in percentage
points.

| benchmark | M | arm | BWT | max forgetting |
|---|---|---|---|---|
| split | 200 | replay | -24.53 | 42.20 |
| split | 200 | round-1 candidate | +2.34 | 3.45 |
| split | 200 | A fallback | +6.68 | 4.22 |
| split | 200 | B Clopper-Pearson | +2.34 | 3.45 |
| split | 200 | C audit reuse | -22.52 | 35.68 |
| split | 200 | D all three | -25.88 | 41.48 |
| split | 500 | replay | -15.40 | 23.28 |
| split | 500 | round-1 candidate | +3.72 | 4.23 |
| split | 500 | A fallback | +5.27 | 2.80 |
| split | 500 | B Clopper-Pearson | +8.46 | 2.61 |
| split | 500 | C audit reuse | -8.18 | 17.66 |
| split | 500 | D all three | -7.69 | 12.13 |
| split | 2000 | replay | -8.51 | 13.34 |
| split | 2000 | round-1 candidate | +6.57 | 2.72 |
| split | 2000 | A fallback | +4.70 | 2.00 |
| split | 2000 | B Clopper-Pearson | +6.67 | 1.55 |
| split | 2000 | C audit reuse | -3.70 | 5.69 |
| split | 2000 | D all three | +13.96 | 3.06 |
| permuted | 200 | replay | -11.84 | 23.26 |
| permuted | 200 | round-1 candidate | -0.59 | 9.21 |
| permuted | 200 | A fallback | +5.15 | 11.10 |
| permuted | 200 | B Clopper-Pearson | -0.59 | 9.21 |
| permuted | 200 | C audit reuse | -13.03 | 24.12 |
| permuted | 200 | D all three | -13.03 | 24.12 |
| permuted | 500 | replay | -6.31 | 12.38 |
| permuted | 500 | round-1 candidate | +0.62 | 2.98 |
| permuted | 500 | A fallback | +8.22 | 3.01 |
| permuted | 500 | B Clopper-Pearson | +0.93 | 3.03 |
| permuted | 500 | C audit reuse | -7.09 | 13.64 |
| permuted | 500 | D all three | -7.09 | 13.64 |
| permuted | 2000 | replay | -2.67 | 5.95 |
| permuted | 2000 | round-1 candidate | +4.48 | 2.97 |
| permuted | 2000 | A fallback | +0.66 | 2.32 |
| permuted | 2000 | B Clopper-Pearson | +4.64 | 2.23 |
| permuted | 2000 | C audit reuse | -3.08 | 6.13 |
| permuted | 2000 | D all three | -3.01 | 5.93 |

**Why C and D keep passing the gate (diagnostic added after the Split results, not in the
declaration, used in no rule).** Each cell was run again (120 of 120 reruns reproduce the
grid result exactly) and the deployed model was scored on its stored audit examples and on the test
set at the end of the stream, for old tasks. With audit reuse (C, D) the deployed model scores
100.00% on its audit examples in every Permuted cell and 88 to 100% on Split, while its test
accuracy on the same tasks is 73 to 94%. Without reuse (A, B) the mean gap is much smaller: -0.6 to
+2.5 points on Split and +0.3 to +5.8 on Permuted.

| benchmark | M | arm | audit acc % | test acc % | mean gap | largest gap | audit 100% while test below 90% |
|---|---|---|---|---|---|---|---|
| split | 200 | A fallback | 71.75 | 69.73 | +2.02 | +14.84 | 1/20 |
| split | 200 | B Clopper-Pearson | 61.50 | 59.46 | +2.04 | +14.10 | 0/20 |
| split | 200 | C audit reuse | 99.75 | 76.38 | +23.37 | +47.28 | 18/20 |
| split | 200 | D all three | 100.00 | 73.02 | +26.98 | +48.19 | 20/20 |
| split | 500 | A fallback | 69.00 | 67.82 | +1.18 | +13.51 | 0/20 |
| split | 500 | B Clopper-Pearson | 80.90 | 78.43 | +2.47 | +9.01 | 0/20 |
| split | 500 | C audit reuse | 99.00 | 85.18 | +13.82 | +24.81 | 10/20 |
| split | 500 | D all three | 99.90 | 91.16 | +8.74 | +23.11 | 7/20 |
| split | 2000 | A fallback | 71.17 | 71.55 | -0.38 | +3.12 | 0/20 |
| split | 2000 | B Clopper-Pearson | 64.18 | 64.75 | -0.58 | +3.77 | 0/20 |
| split | 2000 | C audit reuse | 88.15 | 84.68 | +3.47 | +8.69 | 0/20 |
| split | 2000 | D all three | 94.18 | 91.42 | +2.76 | +7.53 | 0/20 |
| permuted | 200 | A fallback | 76.67 | 73.37 | +3.30 | +18.04 | 9/45 |
| permuted | 200 | B Clopper-Pearson | 81.33 | 75.54 | +5.79 | +31.78 | 10/45 |
| permuted | 200 | C audit reuse | 100.00 | 83.43 | +16.57 | +31.34 | 35/45 |
| permuted | 200 | D all three | 100.00 | 83.43 | +16.57 | +31.34 | 35/45 |
| permuted | 500 | A fallback | 72.36 | 70.95 | +1.40 | +12.14 | 1/45 |
| permuted | 500 | B Clopper-Pearson | 74.22 | 72.04 | +2.18 | +11.60 | 1/45 |
| permuted | 500 | C audit reuse | 100.00 | 89.45 | +10.55 | +20.10 | 26/45 |
| permuted | 500 | D all three | 100.00 | 89.45 | +10.55 | +20.10 | 26/45 |
| permuted | 2000 | A fallback | 82.27 | 82.02 | +0.25 | +9.59 | 0/45 |
| permuted | 2000 | B Clopper-Pearson | 80.80 | 79.93 | +0.87 | +4.34 | 0/45 |
| permuted | 2000 | C audit reuse | 100.00 | 93.49 | +6.51 | +10.08 | 1/45 |
| permuted | 2000 | D all three | 100.00 | 93.55 | +6.45 | +10.08 | 1/45 |

**A: deployed model against the learner's working weights** (the working weights are uncertified
and used in no rule):

| benchmark | M | arm | deployed ACC % | working ACC % | working minus deployed | working minus replay |
|---|---|---|---|---|---|---|
| split | 200 | A fallback | 55.79 | 67.97 | +12.19 | -11.04 |
| split | 500 | A fallback | 57.54 | 80.83 | +23.29 | -5.18 |
| split | 2000 | A fallback | 58.91 | 81.89 | +22.98 | -9.40 |
| permuted | 200 | A fallback | 68.65 | 80.00 | +11.35 | -5.85 |
| permuted | 500 | A fallback | 65.07 | 85.43 | +20.37 | -5.41 |
| permuted | 2000 | A fallback | 75.42 | 91.58 | +16.16 | -2.62 |

So A's learner, which has half the buffer (the other half pays for audit examples) and is not
reverted by the gate, trails replay by 2.6 to 11.0 points. What the gate lets through is a further
11 to 23 points lower.

## 4. Ablation: which single change helped most

**C (audit reuse), by a wide margin: +19.49 points on average against the round-1 candidate, better
in 6 of 6 cells.** A averaged -2.80 (better in 1 of 6) and B averaged -3.43 (better in 2 of 6, equal
in 2). D is C plus about half a point (+19.93).

| arm | split M=200 | split M=500 | split M=2000 | permuted M=200 | permuted M=500 | permuted M=2000 | six-cell average | cells improved |
|---|---|---|---|---|---|---|---|---|
| A fallback | +8.21 | -4.23 | -4.56 | -3.50 | -1.07 | -11.63 | -2.80 | 1/6 |
| B Clopper-Pearson | +0.00 | +2.33 | -11.42 | +0.00 | +1.34 | -12.85 | -3.43 | 2/6 |
| C audit reuse | +29.08 | +25.56 | +18.96 | +12.59 | +24.01 | +6.72 | +19.49 | 6/6 |
| D all three | +30.30 | +25.47 | +20.44 | +12.59 | +24.01 | +6.78 | +19.93 | 6/6 |

The caveat is the one above: C helps for two reasons that these runs cannot fully separate. It
gives the learner more replay data, and it lets the model memorise the audit examples so the gate
stops binding. The second is not a real improvement. B's contribution is to the floor, not to
accuracy: floors are tighter by 0.10 to 0.34, at the cost of a stricter gate.

## 5. Deviations, errors and judgment calls

Judgment calls (all made before results unless marked):

1. **What "fallback" means.** Read as: after a full reject, the learner keeps its plain replay
   steps instead of having them reverted; the deployed model is still the last accepted one, and
   reported accuracy is the deployed model's. The other reading (deploy the uncertified step) would
   make A plain replay with half the buffer and a certificate that no longer applies. The working
   weights' accuracy is reported so both readings can be seen.
2. **"At a memory budget, on both benchmarks"** read as the same budget on both. The looser reading
   gives the same verdicts here.
3. **"Fails"** read as below -5 points in all six cells.
4. **Audit reuse** draws the replay half of each batch uniformly from the buffer plus the audit
   sets of finished tasks, with the round-1 memory split unchanged. About 31% of replay draws were
   audit examples.
5. **Empirical Bernstein not run.** Its constant term alone is 0.159 at 200 audit examples and
   above 1 at 20, larger than the whole Clopper-Pearson gap.
6. **New arms live in new files** (`arms_round2.py`, `run_round2.py`, `summarize_round2.py`,
   `audit_gap_round2.py`, `tests/test_round2.py`). `arms.py`, `gate.py`, `data.py`, `run_dev.py`,
   `summarize.py`, `tests/test_gate.py` and the round-1 results are byte-identical to `b8d617d`.
   `run_round2.py` has no held-out path and refuses seeds of 100 and above.
7. **Smoke test** output is kept in `smoke/`. The grid then ran those three cells again and got
   identical numbers.
8. **Audit diagnostic** (`audit_gap/`) was added after the Split results were seen. It is labelled
   as such everywhere and feeds no rule.

Deviations:

9. Runs went four processes at a time (one per arm, `--threads 4` each), not one after another as
   in round 1. Results are unaffected (reruns match exactly) but round-2 wall times were measured
   under load.
10. Split results record `git_rev` `aba4512`; Permuted results record `c34902c`, which was HEAD
    when they ran. The arm and runner code is identical in both commits.

Errors:

11. One test failed on first run: a helper class in the new test reused the attribute name `seen`,
    which replay uses as a counter. Fixed in the new test only. All 40 tests pass (6 round-1 gate
    tests, 34 new).
12. `logs/01_tests.log` was committed with a local home path in two lines (commit `aba4512`). It
    was replaced with `<repo>` in `52a8175`, but the old version is still in the branch history. I
    did not rewrite history; that is yours to decide.

Nothing else went wrong: the smoke test passed on the first attempt, 120 of 120 grid runs finished,
none errored, none was infeasible, none went over the compute budget. No hyperparameter was
changed. No run was deleted or repeated to get a different number.

Things that look wrong in the harness (logged, not fixed):

- **The gate has almost no tolerance at these audit sizes** (table in section 3). With 10 to 25
  audit examples per task, one audit error is a reject. Plain replay itself loses 6 to 42 points
  on its worst task at these budgets, and in round 1 unbounded replay lost 1.6 to 4.2 points on
  Split, so a gate that enforces 2 points cannot accept a learner that behaves like replay.
- **The violation count cannot detect a hollow certificate.** It is 0 for C and D even though
  their audit examples are trained on. It is also 0 when a floor is set from a model that never
  learned the task: for B on Split, 30 (seed, task) pairs have floor 0 and accuracy 0, which
  scores as a pass with margin +0.020.
- **Adaptive reuse of the audit set.** The gate divides delta by the number of evaluations, but
  which models get evaluated depends on earlier accept and reject outcomes on the same audit
  data. `PILLAR_PLAN.md` already lists this as a known weak spot. In the diagnostic above, the
  arms with held-out audit examples (A, B) score higher on their audit examples than on test in
  10 of 12 cells, most at the smallest audit sets (+3.3 and +5.8 points at 10 examples per task).
  That is the direction selection on the audit set would produce; it was not tested for
  significance, and round 2 does not resolve it.
- **Wall time is still not matched** though ledger compute is: gated arms take 8 to 12 s per
  Split run against 0.8 s for replay, and 182 to 212 s per Permuted run against about 8 s.

## 6. Recommendation: redesign

Not "continue", because the only arms that match replay do it by giving up the thing the track
exists for. Not "close", because the declared kill rule was not triggered and the runs point at
specific causes instead of a dead idea.

What the evidence supports:

- **Stop S1a in its current form.** With held-out audit examples the price of certification is
  still above 5 points in every cell, also after the two fixes that keep them held out (round 1:
  7 to 31; A: 17 to 32; B: 14 to 39). `PILLAR_PLAN.md` says that above 5 points S1a is weak and
  S1b/S1c take priority.
- **Do not carry C or D forward as a certified method.** They are replay with a gate that no
  longer rejects. If audit reuse is wanted, it needs a certificate that does not rest on those
  examples being held out.
- **The honest finding so far is the trade-off itself**: a statistical certificate needs stored
  examples that are never trained on, those examples cost replay memory (2.6 to 11.0 points here),
  and at 10 to 200 examples per task the bound is either too loose to mean much (Hoeffding) or too
  strict to let learning through (Clopper-Pearson).

If you want a next step inside this track, these are the two I would test, in this order. Neither
has been run:

1. Fix the target before the method: pick eps per benchmark from what unbounded replay achieves
   on dev seeds, and pick the audit size so that eps allows more than a handful of audit errors.
   Then rerun round 1 unchanged. This tests whether the gate is feasible at all.
2. Separate measuring from blocking: let the learner run as replay with held-out audit sets and
   report a Clopper-Pearson floor for whatever is deployed, without reverting anything. That keeps
   the audit examples held out and costs only the memory split (2.6 to 11.0 points for A's
   learner).

## Commands, revisions and timings

```
python -m pytest -q continual/tests                                   # 40 passed
python continual/run_round2.py --benchmark split --arms cbrD_all --seeds 0 --out continual/results/round2/smoke
python continual/run_round2.py --benchmark split    --arms <arm> --skip-existing   # one process per arm
python continual/run_round2.py --benchmark permuted --arms <arm> --skip-existing   # one process per arm
python continual/audit_gap_round2.py --benchmark split
python continual/audit_gap_round2.py --benchmark permuted --arms <arm> --skip-existing
python continual/summarize_round2.py > continual/results/round2/SUMMARY_ROUND2.md
```

| step | commit | wall time |
|---|---|---|
| Declaration | `1021b3b` | |
| Arms and tests | `aba4512` | tests 3 s |
| Smoke test (D, Split, seed 0, three budgets) | in `c34902c` | 32 s |
| Split grid, 60 runs | `c34902c` | 2 min 59 s |
| Permuted grid, 60 runs | `52a8175` | 53 min 45 s |
| Audit diagnostic, Permuted, 60 reruns | this commit | 53 min 37 s |

Environment: Apple M5 Max, CPU, Python 3.12.14, torch 2.15.0, numpy 2.5.5, same venv as round 1.
Logs are in [logs/](logs/).
