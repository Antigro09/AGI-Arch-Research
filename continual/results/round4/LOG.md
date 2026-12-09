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

### N6. Independent adversarial review before the first attempt (2026-12-08)

A separate reviewer was given the declaration and the round-4 code, without the results, and
asked to break the certificates. It ran its own exact enumerations and simulations on
synthetic data. It did not run any experiment.

Held up: every bound on the path the code takes (Clopper-Pearson, Hoeffding,
Chernoff-Hoeffding, empirical Bernstein, the betting bound and its monotonicity, the pooled
Clopper-Pearson with its guard); the hierarchical floors for equal audit sizes; no audit
example reaches training or the buffer; the audited system is the tested system with 1-bit
storage; nothing in a run reads audit outcomes; the audit draw does not depend on the
learner; the scoring uses the right tasks, level and order.

Found, and fixed in the code before any attempt was scored (see the commit of this note):

1. The held-out guard accepted any file that contained the phrase "STATUS: LOCKED", for
   example in a sentence. It now needs a whole line equal to it. It also let dev seeds 5 to 99
   run; the runner now runs dev seeds 0 to 4 and held-out seeds 100 to 119 only.
2. The rule check could say "met" against a baseline (b) with a missing or failed
   configuration. It now gives no verdict unless all six are present on both benchmarks.
   (All six are present here, and none failed.)
3. The hierarchical floors did not refuse unequal audit sizes, for which they are wrong. No
   run has unequal sizes. They now refuse.
4. The scoring did not check that the stored outcomes are the final system's, or their
   length. It now does.
5. With 1-bit storage, two different images can become the same input. The runner now also
   counts audit examples whose reduced input equals a training row's of the same task.

Found, not fixable here, reported as limitations:

6. **Shared images between audit sets on Permuted-MNIST affect claim 2 only.** The audit
   sets of two old tasks can hold the same image under two pixel orders. Claim 2's bounds
   treat all pooled outcomes as independent. `logs/07_audit_image_overlap.py` counts them
   (dev seeds, no training): with 100 audit examples per task, 4 to 10 pairs of outcomes
   among 900 share an image; with 600 per task, 207 to 216 pairs among 5,400. If the two
   outcomes of one image were perfectly correlated, the pooled bound's 5% would be at most
   5.19% and 5.67%. Lowering F2 by 0.11 and 0.04 points would restore 5%. On Split-MNIST
   there are no shared images. Claim 1 is not affected: within one task's audit set every
   image is distinct, and the shared 95% over floors needs no independence between tasks.
   The declaration's limitation on image reuse (section 11) covers audit against training;
   this is audit against audit, and was not foreseen there.
7. **The memory count leaves out the optimiser's state.** Adam's two moment vectors
   (3,827,280 bytes) persist from task to task and are not counted, for any arm of the
   harness, including both baselines. Read literally, section 4 of the declaration ("any
   per-parameter statistic would count") would count them, and then no arm fits the budget.
   The harness's accounting is not changed in this round. The comparison stays matched
   because every arm carries the same uncounted state.
8. **Checker bookkeeping is not counted.** The example ids, the trained and audit flags and
   the stored outcomes exist only for the disjointness assertion and for scoring. The
   learner never reads them. With 99-byte replay slots the buffer would still be held as
   784 bytes per row in memory; the charge is for the information stored.
9. **The audit pools are the same for dev and held-out seeds.** A held-out seed draws its
   audit examples from the pools the dev seeds drew from. The held-out run tests new
   training randomness and a new draw, not new pools.
10. **Choosing a bound after scoring several on the same outcomes is optimistic.** The
   bound-only attempts below do this on dev. The frozen variant has one bound, fixed before
   the held-out run.
11. `run_dev.py --arms lid --heldout` would run baseline (b) on held-out seeds under the
   older lock file `PREREG_S1.md`, outside the round-4 guard. That file does not exist.
   `run_dev.py` is not changed.

The fixes do not touch the learner, the audit draw, the storage or any bound's value for
equal audit sizes. The committed baseline and reproduction results are unchanged.

## Attempts

### Attempt 1. Share strength across tasks: hierarchical per-task floors (direction 1)

- **Idea.** Bound the average over old tasks from below (one pooled bound uses every old
  task's audit examples), bound every other task from above, and take the difference:
  `p_j >= J * L_avg - sum of U_i over the other tasks`. Each floor still uses its even share
  of the 5% (half for the average, half for the upper bounds), so the family of floors is
  the declared one. Claim 2 scored with the Chernoff-Hoeffding bound on the pooled mean,
  which needs no theorem beyond Hoeffding (1963, Theorem 1).
- **Run.** Bound only. Scored from the stored outcomes of `u8_a100_r785` (run under commit
  `2f57dd1`). No new training.
- **Theorems.** Hoeffding (1963) Theorem 1 for the average; Clopper-Pearson for each upper
  bound; a union bound. Coverage tested by simulation and, by the reviewer, by exact
  enumeration.
- **Dev numbers.**

| Benchmark | F1 | Base F1 | F1 minus baseline (a) | F2 | Base F2 | F2 minus baseline (a) | Test accuracy, old tasks | Wall s |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 45.09 | 79.63 | -36.26 | 86.12 | 87.36 | -1.42 | 89.93 | 9 |
| Permuted-MNIST | 7.03 | 80.79 | -73.76 | 90.03 | 90.76 | -1.20 | 92.41 | 195 |

- **Rule 1:** not met. **Rule 2:** not met. Floors above test accuracy: 0 of 10 runs.
- **Decision: drop.** A failure. The difference of bounds multiplies the average's slack by
  the number of old tasks (4 and 9), so the per-task floor gets far worse. A per-task floor
  that must hold for any set of task accuracies cannot borrow from other tasks: knowing the
  average says nothing about which task is the weak one. Sharing strength helps claim 2,
  not claim 1. For claim 2 the Chernoff-Hoeffding bound is looser than pooled
  Clopper-Pearson by 1.2 points on both benchmarks.
- **Committed as** `01d8d48`.

### Attempt 2. Tighter bounds: empirical Bernstein (direction 2)

- **Idea.** A bound that adapts to the observed variance instead of assuming the worst.
  Per task for claim 1. For claim 2 on the per-index average over old tasks (the average of
  the i-th audit outcome of every old task), which has a small variance.
- **Run.** Bound only. Scored from the stored outcomes of `u8_a100_r785` (commit `2f57dd1`).
- **Theorem.** Maurer and Pontil (2009), Theorem 4, one-sided. Coverage tested by exact
  enumeration for 0/1 outcomes and by simulation for the per-index average.
- **Dev numbers.**

| Benchmark | F1 | Base F1 | F1 minus baseline (a) | F2 | Base F2 | F2 minus baseline (a) | Test accuracy, old tasks | Wall s |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 64.73 | 79.63 | -16.62 | 77.46 | 87.36 | -10.08 | 89.93 | 9 |
| Permuted-MNIST | 64.08 | 80.79 | -16.71 | 81.28 | 90.76 | -9.95 | 92.41 | 195 |

- **Rule 1:** not met. **Rule 2:** not met. Floors above test accuracy: 0 of 10 runs.
- **Decision: drop.** A failure. The bound has a term `7 ln(2/delta) / (3 (n - 1))` that does
  not shrink with the variance. With 100 audit examples it costs 15.1 points per floor on
  Split-MNIST and 18.1 on Permuted-MNIST at claim 1's level, and 8.7 points for claim 2. For
  0/1 outcomes with one success rate Clopper-Pearson is exact, so no bound that holds for
  every rate can beat it by more than rounding.
- **Committed as** `39b975d`.

### Attempt 3. Tighter bounds: a betting-style bound (direction 2)

- **Idea.** A bound from a betting game against each candidate accuracy (Waudby-Smith and
  Ramdas 2024): the bets adapt to the outcomes seen so far, read in the fixed storage order.
  Per task for claim 1; on the per-index average over old tasks for claim 2.
- **Run.** Bound only. Scored from the stored outcomes of `u8_a100_r785` (commit `2f57dd1`).
- **Theorem.** Ville's inequality for a non-negative supermartingale. The bets depend only on
  earlier outcomes, and the wealth falls as the candidate accuracy rises, so bisection gives
  a valid bound. Coverage tested by simulation; the reviewer also enumerated all sequences
  for short lengths.
- **Dev numbers.**

| Benchmark | F1 | Base F1 | F1 minus baseline (a) | F2 | Base F2 | F2 minus baseline (a) | Test accuracy, old tasks | Wall s |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 77.78 | 79.63 | -3.57 | 84.48 | 87.36 | -3.06 | 89.93 | 9 |
| Permuted-MNIST | 78.20 | 80.79 | -2.59 | 86.86 | 90.76 | -4.37 | 92.41 | 195 |

- **Rule 1:** not met. **Rule 2:** not met. Floors above test accuracy: 0 of 10 runs.
- **Decision: drop.** A failure, but a close one for claim 1: 1.9 and 2.6 points below
  Clopper-Pearson. A betting bound pays for being valid at every stopping time, which a
  fixed audit size does not need. For claim 2 it uses 100 per-index averages where the
  pooled bound uses 400 or 900 outcomes, and loses 2.9 and 3.9 points to it.
- **Where direction 2 stands.** With a fixed number of 0/1 audit outcomes, Clopper-Pearson
  is the tightest of the three for claim 1, and pooled Clopper-Pearson for claim 2. The
  base keeps both. A tighter bound is not where the missing points are.
- **Committed as** `8a71a3d`.

### Attempt 4. Compressed audit storage: 1 bit per pixel, 600 audit examples per task (direction 3)

- **Idea.** Store each audit example at 1 bit per pixel (pixel at least 128), 99 bytes with
  its label instead of 785. The same bytes then hold about 8 times as many audit examples.
  To keep the floor honest the system itself reduces every input to 1 bit per pixel before
  the model sees it: training rows, replayed rows, audit rows and test rows alike. The audit
  examples are still real held-out pool rows, never trained on. 600 per task was fixed by
  arithmetic before the run: it leaves more replay slots than round 3's best settings on
  both benchmarks (1621 against 1000 on Split-MNIST, 1243 against 1000 on Permuted-MNIST).
  Replay slots are still charged at 785 bytes. Bounds as in the base.
- **Run.** `b1_a600_r785`, 10 runs, script and log `logs/04_attempt4_b1_a600.*`. Code as
  committed in `9dc2f6a` (the runs record `9dc2f6a` and `8a71a3d` because log commits were
  made while they ran; the code hash is the same in all 10).
- **Dev numbers.**

| Benchmark | Audit per task | Replay slots | Bytes used of 1,570,000 | F1 | Base F1 | F1 minus baseline (a) | F2 | Base F2 | F2 minus baseline (a) | Test accuracy, old tasks | Accuracy, all tasks | Wall s |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 600 | 1621 | 1,569,485 | 83.31 | 79.63 | +1.96 | 86.10 | 87.36 | -1.44 | 87.77 | 89.44 | 9 |
| Permuted-MNIST | 600 | 1243 | 1,569,755 | 87.90 | 80.79 | +7.11 | 91.25 | 90.76 | +0.03 | 91.95 | 92.36 | 170 |

- **Rule 1:** not met. Split-MNIST is 1.96 points above baseline (a), and 3.00 are needed.
  Permuted-MNIST clears its bar by 4.11. **Rule 2:** not met.
- **Checks.** Disjointness assertion fired in 0 of 10 runs (5,865,600 training rows
  checked). Floors above test accuracy: 0 of 10 runs. Compute over budget: 0 of 10. Audit
  examples whose reduced input equals a training row of the same task: 0 to 3 of 3,000 per
  run on Split-MNIST, 1 to 5 of 6,000 on Permuted-MNIST (different images that become the
  same 1-bit input; with raw pixels the count is 0).
- **Decision: keep.** F1 rises over the base on both benchmarks, so this is the new base.
  What it shows: six times the audit examples shrink the distance from floor to test
  accuracy from 10.3 to 4.5 points on Split-MNIST and from 11.6 to 4.1 on Permuted-MNIST.
  But 1-bit inputs cost accuracy: old-task test accuracy falls from 89.93 to 87.77 on
  Split-MNIST and from 92.41 to 91.95 on Permuted-MNIST, even with more replay slots. On
  Split-MNIST that loss eats half of the gain. The next attempt spends the bytes saved by
  1-bit storage on the replay buffer as well.
- **Committed as** `cb335df`.
- **Claim 2, tracked separately (2026-12-08).** None of attempts 1 to 4 raises F2 on both
  benchmarks over the reproduction run (87.36 and 90.76), so that run stays the best
  variant for claim 2 up to here. Attempt 4 raises F2 on Permuted-MNIST only.

### Attempt 5. 1-bit replay rows as well: the saved bytes go to the learner (directions 3 and 4)

- **Idea.** The system of attempt 4 already sees only 1-bit inputs, so its replay rows are
  1-bit rows too. Store them that way: 98 bytes of pixels and 1 of label per slot, 99 bytes
  instead of 785. The same budget then holds about 8 times as many replay examples, and the
  learner forgets less. The buffer really is held packed (`PackedRows`, commit `3d06ca3`);
  a test shows the learner trains exactly as with an unpacked buffer of the same capacity.
  Everything else as attempt 4: 600 audit examples per task at 99 bytes each, same bounds,
  same learner code, same compute budget. Nothing was tuned.
- **Run.** `b1_a600_r99`, 10 runs under commit `3d06ca3`, alone on the machine. Script and
  log: `logs/06_attempt5_b1_a600_r99.*`.
- **Dev numbers.**

| Benchmark | Audit per task | Replay slots | Bytes used of 1,570,000 | F1 (range over seeds) | Base F1 | F1 minus baseline (a) | F1 minus baseline (b) | F2 | F2 minus baseline (a) | Test accuracy, old tasks | Accuracy, all tasks | Wall s |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 600 | 12,858 | 1,569,942 | 86.45 (83.40 to 88.46) | 83.31 | +5.11 | +61.69 | 89.06 | +1.52 | 90.26 | 91.39 | 9 |
| Permuted-MNIST | 600 | 9,858 | 1,569,942 | 91.44 (91.34 to 91.55) | 87.90 | +10.65 | +79.68 | 94.34 | +3.11 | 94.83 | 94.95 | 170 |

- **Rule 1 (claim 1): met.** F1 is at least 3.00 points above both baselines on both
  benchmarks. The smallest margin is 5.11 (Split-MNIST, over baseline (a)).
- **Rule 2 (claim 2): not met.** F2 is 3.11 points above baseline (a) on Permuted-MNIST but
  only 1.52 on Split-MNIST.
- **Checks.** Disjointness assertion fired in 0 of 10 runs (5,865,600 training rows and
  920,280 buffer rows checked). Floors above test accuracy: 0 of 10 runs. F2 above mean
  old-task test accuracy: 0 of 10. Compute over budget: 0 of 10. Audit examples whose
  reduced input equals a training row of the same task: 0 to 3 of 3,000 per run on
  Split-MNIST, 1 to 5 of 6,000 on Permuted-MNIST.
- **Decision: keep. This is the stop.** F1 rises over the base on both benchmarks, and rule 1
  is met, so by section 8 of the declaration the round stops here with 5 of 15 attempts
  used. For claim 2 this is also the best variant: F2 rises over the reproduction run on
  both benchmarks.
- **Caveats to read with these numbers.** One dev seed on Split-MNIST (seed 3, F1 83.40) is
  below the 84.34 bar on its own; the rule is on the mean. These are dev numbers of a
  variant chosen among five attempts on the same five seeds. On Permuted-MNIST claim 2
  carries the shared-image caveat of note N6 (at most 5.67% instead of 5%, or 0.04 points
  off F2). The memory count leaves out optimiser state for every arm (note N6).

## Stop and freeze (2026-12-08)

Stopped after attempt 5, the first variant to meet rule 1. Attempts used: 5 of 15.

**Frozen variant**: run configuration `b1_a600_r99` with Clopper-Pearson per task for claim 1
and pooled Clopper-Pearson for claim 2.

- The system reduces every input to 1 bit per pixel (pixel at least 128).
- Learner: the unchanged replay learner of the harness, same settings and compute budget.
- Per task, 600 held-out audit examples, stored at 99 bytes each, only counted.
- Replay rows stored at 99 bytes each; the rest of the 1,570,000 bytes goes to replay slots
  (12,858 on Split-MNIST, 9,858 on Permuted-MNIST).

Not tried, because the round stopped: more or fewer than 600 audit examples per task, other
reductions (2 bits per pixel, lower resolution), replay with distillation (direction 4 as
written), and any change to the learner itself.

No held-out seed was run. The preregistration draft is `PREREG_DRAFT.md`. The lock file
`continual/PREREG_R4.md` does not exist and round 4 does not create it.

- **Freeze committed as** `8b04f2b` (frozen variant fixed in `summarize_round4.py`, held-out
  scoring and its tests on synthetic records). Attempt 5 and the stop are in `210d45e`.

### Timing pass (2026-12-08, after the freeze; not an attempt)

- **Why.** Wall time is reported next to every accuracy (declaration, section 9), and some dev
  runs shared the machine with other processes (attempt 4 ran while the test suite ran).
- **What.** Dev seeds 0 to 4 again, one process at a time with nothing else running, into
  `timing/`: the frozen variant, baseline (a) at its claim-1 audit sizes (200 on Split-MNIST,
  100 on Permuted-MNIST), and baseline (b) at the two configurations per benchmark that the
  held-out protocol uses. 40 runs. Script and log: `logs/08_timing_pass.*`; table:
  `logs/09_timing_table.py` and `logs/09_timing_table.txt`.
- **Result.** All 40 runs are identical to their dev results (accuracy matrix, compute units,
  bytes, audit counts, certificates). No number in any table changes. Wall seconds per run:
  frozen variant 9.0 (Split-MNIST) and 170.3 (Permuted-MNIST); baseline (a) 7.9 and 165.5;
  baseline (b) 57.1 and 1.6 on Split-MNIST, 9.8 and 15.6 on Permuted-MNIST.
- Baseline (a) at its claim-2 audit size (50) was not timed again; its dev-run wall seconds
  (7.9 and 184.6) stand.

### N7. Independent check of the frozen result (2026-12-08, after the freeze; not an attempt)

A separate verifier agent checked the frozen variant's dev result without using
`summarize_round4.py` or `bounds_round4.py`. It changed no file. Its scripts were not
committed. What it reported:

1. **The numbers reproduce.** Its own Clopper-Pearson and pooled bound give the same F1 and
   F2 for all 10 runs of `b1_a600_r99`, for baseline (a) at audit sizes 200 / 100 (claim 1)
   and 50 / 50 (claim 2), and for baseline (b). Rule 1 met, rule 2 not met. No floor of a
   final system is above its test accuracy in any of the 10 runs; the closest is Split-MNIST
   seed 1, task 3 (floor 91.481, test 91.490). A rerun of Split-MNIST seed 0 is identical to
   the committed file. It found no path from an audit example to training.
2. **Finding: an uncharged outcome log.** The frozen variant keeps one bit per audit example
   and floor until the run ends: 1,125 bytes on Split-MNIST, 4,125 on Permuted-MNIST. The
   slack under the budget is 58 bytes. Section 4 of the declaration counts "per-example
   extras such as stored outputs", so on that reading the variant is 1,067 and 4,067 bytes
   over, or 11 and 42 replay slots. Note N6 (point 8) said before any attempt that the
   stored outcomes are not counted, and gave the reason: nothing but the scoring reads them.
   Baseline (a) keeps no such log. **Not changed**: charging or removing the log changes
   the variant's code and needs new dev runs, and the stop rule had ended the attempts. It
   is the first open point in `PREREG_DRAFT.md`, for the owner.
3. **Finding: uncharged id bytes differ between the arms.** Each replay label is held with
   its example id as one 8-byte integer and charged 1 byte. Only the disjointness assertion
   reads the ids. Frozen variant: 90,006 uncharged bytes on Split-MNIST and 69,006 on
   Permuted-MNIST. Baseline (a): 7,000 on each. This sharpens point 8 of note N6, which
   called the bookkeeping uncounted without giving sizes. Not changed.
4. **Finding: the Split-MNIST margin is thin for five seeds.** Seed by seed, F1 minus
   baseline (a) is 6.08, 7.78, 3.89, 1.42, 6.37: mean 5.11, standard error 1.11, so 1.9
   standard errors above 3.00. On Permuted-MNIST F2 clears its margin by 0.11 points.
5. **Finding: baseline (a)'s claim-2 bound is above its own test accuracy in one dev run**
   (Permuted-MNIST, 50 audit examples per task, seed 2). It raises the bar for claim 2 and
   was in no table. It is now in the report.
6. **Findings on the held-out tooling, fixed in the scoring code (my own new code).**
   `summarize_round4.py --heldout` now gives no verdict unless every record is marked
   held-out, carries the frozen code hash and the declaration's hash, and names one lock
   file; it prints the baselines' validity counts next to their floors. The system's code
   hash (`f0daae5e`) is unchanged, and so is every dev number.
7. **Findings left to the owner**, listed in section 10 of the draft: baseline (b) on
   held-out is the higher of two configurations, one of them not among the six declared
   (can only raise the bar); an exact dev tie between two configurations of baseline (b) on
   Split-MNIST; the validity check applies to the frozen variant only; a run that wrote an
   error record is not run again and leaves no verdict.
8. **Provenance.** The 70 dev runs of baseline (b) and the reproduction run carry an earlier
   code hash (`126e5397`, before the review fixes to the runner). The four configurations
   of baseline (b) that the held-out protocol uses were run again in the timing pass under
   `f0daae5e` and are identical.
9. **One test runs seed 100** through the held-out path, on a small synthetic dataset in a
   temporary folder with the lock check replaced. It reads no MNIST data and creates no
   lock file. The verifier did not run it; it is part of the suite since `2f57dd1`.
10. It could not check the theorem number of Hoeffding (1956) against the source. Its own
    exact enumeration and 40,000 random cases found the pooled bound valid for unequal
    means (largest failure probability 0.049987 at 5%).
