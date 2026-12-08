# Round 4 log

Rules for this file (declaration, section 8):

- One entry per attempt, in the order tried. An entry gives the idea, the commit, the dev
  numbers, and keep or drop with the reason.
- Entries are never deleted or rewritten. A correction is a new dated line under the entry.
- Baseline runs, reproduction runs and bug-fix reruns are logged as notes (N1, N2, ...). They
  are not attempts and do not count towards the 15.
- All numbers are means over dev seeds 0 to 4, in points, from committed result files.
  `summarize_round4.py` computes them. No held-out seed was run.
- **F1** is claim 1: the mean over old tasks of the per-task floor of the final system, all
  floors of a run sharing the 5%. **F2** is claim 2: one 95% bound on the average old-task
  accuracy. They are different claims. F2 is never a per-task floor.
- Wall seconds are per run, as recorded by the harness (training, audits and test-set
  inference together). Several processes shared the machine during the dev runs, so wall
  times in this log are upper estimates. The timing pass at the end of the round ran alone.

## Notes before the first attempt

### N1. Declaration

Commit `4aac2ba`, alone, before any round-4 code. It fixes the two claims, the metric, total
memory 2000 (1,570,000 bytes), both benchmarks, dev seeds 0 to 4, the two baselines, both
rules, the stop and the held-out protocol.

### N2. The prior-art baseline `lid` was finished first

Commit `23099c3`: `lid.py`, the `ProvablySafeLID` class in `arms.py`, `LID_NOTES.md`, 18 tests.
It is a reimplementation from the paper's text (arXiv 2512.01899); the authors' code is not
public. `LID_NOTES.md` lists what is from the paper, what had to be chosen, and one departure
that was needed for the method to do anything on this network (the number of search
iterations). No comparison was run before this commit.

### N3. Round-4 code and the citation check for the pooled bound

Commit `2f57dd1`: runner, arm, bounds, scoring, 83 tests. No round-4 result existed yet.

Claim 2's pooled Clopper-Pearson bound (round 3's reading E) needs a theorem, because the
old tasks have different accuracies and the pooled count is not binomial. The theorem is
Hoeffding (1956), "On the distribution of the number of successes in independent trials",
Annals of Mathematical Statistics 27, Theorem 5. Checked on 2026-12-08 by a web search that
returned the paper's abstract, which states the result used here. The paper's proof was not
read. The bound's docstring in `bounds_round4.py` gives the argument from that theorem to the
bound, including a guard for an average accuracy below 1/n. The tests check the coverage by
exact enumeration for unequal per-task accuracies (9 fixed cases at two levels, and 300
random cases).

### N4. Baseline (b), `lid`, on the dev grid

Code commit `2f57dd1`. 70 runs: six declared configurations and one extra, two benchmarks,
five dev seeds. No run failed. Scripts and logs: `logs/01_*` and `logs/02_*`.

| Benchmark | Configuration | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s | Units used / budget |
|---|---|---|---|---|---|---|---|
| Split-MNIST | no buffer, minimum accuracy 0.65 | 16.32 | 16.23 | 24.98 | 19.98 | 9 | 20.9 |
| Split-MNIST | no buffer, 0.80 | 20.54 | 20.20 | 24.98 | 19.98 | 9 | 18.2 |
| Split-MNIST | no buffer, 0.90 | 22.76 | 22.22 | 24.98 | 19.98 | 8 | 15.7 |
| Split-MNIST | buffer 2000, 0.65 | 24.14 | 22.42 | 24.98 | 19.98 | 112 | 169.3 |
| Split-MNIST | buffer 2000, 0.80 | 24.24 | 22.47 | 24.98 | 19.98 | 61 | 157.8 |
| Split-MNIST | buffer 2000, 0.90 | 24.24 | 22.47 | 24.98 | 19.98 | 53 | 145.2 |
| Split-MNIST | extra: no buffer, 0.65, the paper's literal 200 iterations | 24.76 | 23.86 | 24.97 | 19.97 | 3 | 4.1 |
| Permuted-MNIST | no buffer, 0.65 | 8.02 | 8.01 | 20.20 | 19.27 | 15 | 2.0 |
| Permuted-MNIST | no buffer, 0.80 | 9.49 | 9.49 | 20.16 | 19.23 | 19 | 1.8 |
| Permuted-MNIST | no buffer, 0.90 | 11.26 | 11.44 | 20.14 | 19.20 | 18 | 1.6 |
| Permuted-MNIST | buffer 2000, 0.65 | 6.26 | 6.62 | 27.29 | 26.36 | 139 | 10.2 |
| Permuted-MNIST | buffer 2000, 0.80 | 8.13 | 8.28 | 24.80 | 23.70 | 123 | 8.6 |
| Permuted-MNIST | buffer 2000, 0.90 | 8.88 | 10.24 | 22.49 | 21.29 | 104 | 6.8 |
| Permuted-MNIST | extra: no buffer, 0.65, literal 200 iterations | 11.76 | 12.04 | 20.14 | 19.20 | 18 | 1.4 |

What happened: in every configuration `lid` keeps the first task (99.7% to 99.9% on
Split-MNIST, 95% to 97% on Permuted-MNIST, seed 0) and learns almost nothing afterwards. The
box that protects the first task leaves no room for a new class or a new pixel order in this
network. With the buffer on Permuted-MNIST later tasks reach 11% to 25%. Its certificates are
valid (0 of 70 runs has a floor above test accuracy) but there is little old-task accuracy to
certify. The paper reports the same kind of outcome for the method without look-ahead.

The highest value on each benchmark comes from the extra configuration, the paper's literal
200 iterations. There the box has a radius of 0.000138 in every parameter, so the model
cannot move and nearly all of the first task's held-out examples are certified. As declared
(section 6), the baseline is treated generously: the extra configuration's higher value is
used as baseline (b), although it is not one of the six declared configurations.

`lid` used 1.4 to 169 times the compute budget and stored 3.8 MB for the box (5.4 MB with
the buffer), against a memory budget of 1.57 MB. Neither is counted against it.

**Baseline (b): F1 24.76 (Split-MNIST), 11.76 (Permuted-MNIST). F2 23.86, 12.04.**

Baseline (a), recomputed from the committed round-3 files, equals the declared values:
F1 81.34 (200 audit examples per task) and 80.79 (100); F2 87.54 and 91.23 (50 each).

So the bars are set by baseline (a) on both benchmarks and for both claims:

| | Split-MNIST | Permuted-MNIST |
|---|---|---|
| Rule 1 needs F1 of at least | 84.34 | 83.79 |
| Rule 2 needs F2 of at least | 90.54 | 94.23 |

### N5. Reproduction run and starting point

Code commit `2f57dd1`. Run `u8_a100_r785`: the round-3 arm through the round-4 runner, raw
storage, 100 audit examples per task (the largest round-3 audit size that fits on both
benchmarks). Script and log: `logs/03_reproduction.*`.

All 10 runs are identical to the committed round-3 files in accuracy, the accuracy matrix,
the audit counts, the compute units and the memory bytes. The runs also store each audit
example's outcome, which the bound-only attempts below are scored from.

| Benchmark | Audit per task | Replay slots | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s |
|---|---|---|---|---|---|---|---|
| Split-MNIST | 100 | 1500 | 79.63 | 87.36 | 89.93 | 91.16 | 9 |
| Permuted-MNIST | 100 | 1000 | 80.79 | 90.76 | 92.41 | 92.82 | 195 |

Bounds: Clopper-Pearson per task for F1, pooled Clopper-Pearson for F2. This is the
starting point ("the base") for keep or drop. Disjointness assertion: fired in 0 of 10 runs.

## Attempts
