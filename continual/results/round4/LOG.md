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

## Addendum 1 (2026-12-08): four additions before the preregistration is locked

The owner asked for four things before locking: charge the outcome log and the id bytes and
rerun the frozen variant; add an uncertified control on the same 1-bit rows; add Split
CIFAR-10; check baseline (b) against its paper's numbers. Their wording is in
`DECLARATION_ADDENDUM_1.md`, section 0. Everything from here on belongs to that addendum.
Nothing above this line was changed.

### N8. The addendum was declared first (2026-12-08)

- **What.** `DECLARATION_ADDENDUM_1.md` was written and committed alone (`ea6da96`) before any
  code for it and before any of its runs. It fixes the charged accounting and the slot counts
  that follow from it, the control, the CIFAR benchmark and its rule, and the procedure and
  tolerance of the reproduction check.
- **Readings chosen where the instruction left a choice** (addendum, section F): the id of
  every stored example is charged at 4 bytes, audit examples included; the two lookup tables
  of the disjointness check are not charged; baseline (a) is not charged again; the rerun is
  attempt 6, because a variant with fewer replay slots is a different variant; the control
  predicts with the float model; "same rules" on CIFAR means the declared metric, bounds,
  error split, seeds, learner settings and a budget of 2000 examples in bytes.
- **The paper's numbers.** The paper (arXiv 2512.01899 v2) gives its Split-MNIST results only
  as Fig. 3. The values were read from the figure's vector file by script
  (`lid_reproduction/paper_fig3/`) before the addendum was written. Until then no number of
  this baseline had been compared with the paper beyond one value of its Table I.
- **Correction to `LID_NOTES.md`.** It lists the paper's de-bias regulariser as not part of
  this baseline. The paper's Split-MNIST setting uses it (weight 0.01), together with L2
  regularisation 0.01, a small convolutional network, batch 64 and 5 epochs. The harness's
  `lid` arm has none of these. The note is corrected by a dated section at its end, not by
  rewriting it.
- **CIFAR-10 was downloaded** from its authors' page, because the instruction needs it:
  `cifar-10-binary.tar.gz`, 170,052,171 bytes, MD5 `c32a1d4ab5d03f1284b67883e8d87530` as
  published, SHA-256 `c4a38c50a1bc5f3a1c5537f2155ab9d68f9f25eb1ed8d9ddda3db29a59bca1dd`. It
  is read as raw bytes (one label byte and 3,072 pixel bytes per image). Nothing in it is
  unpickled, extracted to disk or executed. The loader refuses any other file. The data
  folder is not committed.

### N9. Code for the addendum, and which of the round-4 tests were rewritten (2026-12-08)

- **New code, all in round-4 files.**
  - `arms_round4.py`: charged accounting (`r4_charged`): labels in 1 byte and ids in 4
    (`PackedTags`), the outcome log as packed bits, counts in 2 bytes, and a check that fails
    the run if any item holds more bytes than it is charged. `ControlReplay`, the uncertified
    control. An input width other than 784 (`r4_input_dim`).
  - `run_round4.py`: `--charged`, `--control`, `--benchmark split_cifar10`. Every record now
    carries the addendum's hash. `data_cifar.py` is part of the code hash.
  - `data_cifar.py`: the Split CIFAR-10 loader. `data.py` is not changed.
- **Not changed:** `arms.py`, `gate.py`, `data.py`, `run_dev.py`, `lid.py`, `arms_round3.py`,
  `run_round3.py`, `bounds_round4.py`, the compute ledger, the baselines, the seed guard.
- **Earlier runs are untouched by the new code.** Without the new flags the arm and the
  runner do what they did. The 82 tests of rounds 1 to 3 pass unchanged, and so do the 93
  round-4 tests outside the held-out scoring section. A charged run trains exactly like an
  uncharged run that is given the same number of slots (new test).
- **Round-4 tests that were rewritten, and why.** The instruction changes what they pin, so
  leaving them would have meant keeping the old protocol. They are my own tests of my own
  scoring code. No test of rounds 1 to 3 and no file of the old harness was changed.
  - The held-out scoring tests on synthetic records (`test_round4.py`, last section): the
    protocol now has three benchmarks, the control, the addendum's hash in every record, and
    baseline (b) only if it was reproduced. What they check is what they checked before:
    both rules, the validity check, a miss as a miss, no verdict for an incomplete or foreign
    record. Cases were added for CIFAR next to the declared verdict, baseline (b) in or out,
    the addendum's hash, a missing dev-best audit size, and the review's findings of note
    N11 (the lock file, the record's own benchmark and run, a budget, an undecided
    reproduction check). The section now has 28 tests.
  - "The frozen variant is attempt 5 and meets rule 1 on dev" became two tests: the frozen
    variant is attempt 6, and attempt 5 still scores as it did.
  - The test of the pinned hashes now also pins the addendum's hash and covers the runs of
    the addendum.
- **New tests:** `tests/test_round4_addendum.py` (41 tests): the charged arm holds what it
  is charged and no more; the slot counts of the addendum, from the arm itself; the control
  is the harness's replay learner on reduced inputs; wider inputs; the CIFAR loader on a
  made-up archive and, when it is on disk, on the real one; the runner's new paths; held-out
  seeds are still refused on the new paths; the margins, costs and rules of the addendum on
  made-up result folders. `tests/test_lid_paper.py` (31 tests) covers the reproduction
  check's code.
- **`logs/09_timing_table.py`** names the variant of attempt 5 directly instead of "the
  frozen variant", so that it stays the record of the timing pass it describes. Its table is
  unchanged apart from that label.

### N10. Reproduction check of baseline (b) against its paper's numbers (2026-12-08)

- **What.** Section D of the addendum. The check runs in the paper's own Split-MNIST setting
  (`lid_paper.py`, `run_lid_paper.py`), not in the harness, with the same box search as `lid.py`.
  It was made by a separate session of the same assistant. Plan, batches and findings were
  written to `lid_reproduction/NOTES.md` as the work went, each batch listed before it was run.
  The numbers below are scored from the run files by `lid_reproduction/summarize.py`, which uses
  none of the check's code. The check's own scorer gives the same means and the same verdict.
- **Verdict: baseline (b) is NOT REPRODUCED.** Algorithm 1 (no buffer): not reproduced. Algorithm 2 (small buffer): not reproduced.

**Search.** 23 configurations of at most 24 were run, 5 runs each (reproduction seeds 0 to 4).
The search stopped at the first one within 0.05 of the paper, as declared: `nopool_acc80_literal_last_adam_size7_miss-search_cert-own`, largest difference 0.039.

| After task | Paper: accuracy | Search, 5 runs: accuracy | Difference | Paper: certificate | Search, 5 runs: certificate | Difference |
|---|---|---|---|---|---|---|
| 1 | 0.991 | 0.996 | +0.005 | 0.878 | 0.917 | +0.039 |
| 2 | 0.674 | 0.668 | -0.006 | 0.595 | 0.632 | +0.037 |
| 3 | 0.463 | 0.445 | -0.018 | 0.410 | 0.421 | +0.011 |
| 4 | 0.346 | 0.334 | -0.012 | 0.308 | 0.316 | +0.008 |
| 5 | 0.277 | 0.267 | -0.010 | 0.248 | 0.253 | +0.005 |

**Confirmation without a buffer.** The same configuration, with no more tuning, on 20 new runs (seeds 5 to 24). 9 of 10 means are within 0.05 of the paper. The largest difference is 0.075. **Not reproduced.**

| After task | Paper: accuracy | Ours: accuracy | Difference | Paper: certificate | Ours: certificate | Difference |
|---|---|---|---|---|---|---|
| 1 | 0.991 | 0.996 | +0.005 | 0.878 | 0.927 | +0.049 |
| 2 | 0.674 | 0.701 | +0.027 | 0.595 | 0.670 | **+0.075** |
| 3 | 0.463 | 0.467 | +0.004 | 0.410 | 0.447 | +0.037 |
| 4 | 0.346 | 0.350 | +0.004 | 0.308 | 0.335 | +0.027 |
| 5 | 0.277 | 0.280 | +0.003 | 0.248 | 0.268 | +0.020 |

Means over 20 runs, as fractions. A difference in bold is outside the tolerance. About 300 seconds per run.

**Confirmation with the small buffer of 1,000 samples.** The same configuration, with no more tuning, on 15 new runs (seeds 5 to 19). 5 of 10 means are within 0.05 of the paper. The largest difference is 0.110. **Not reproduced.**

| After task | Paper: accuracy | Ours: accuracy | Difference | Paper: certificate | Ours: certificate | Difference |
|---|---|---|---|---|---|---|
| 1 | 0.996 | 0.996 | -0.000 | 0.844 | 0.926 | **+0.082** |
| 2 | 0.843 | 0.848 | +0.005 | 0.714 | 0.824 | **+0.110** |
| 3 | 0.718 | 0.624 | **-0.094** | 0.579 | 0.616 | +0.037 |
| 4 | 0.566 | 0.485 | **-0.081** | 0.448 | 0.480 | +0.032 |
| 5 | 0.455 | 0.395 | **-0.060** | 0.380 | 0.392 | +0.012 |

Means over 15 runs, as fractions. A difference in bold is outside the tolerance. About 1958 seconds per run.

- Within the tolerance on the search runs: `nopool_acc80_literal_last_adam_size7_miss-search_cert-own`.
- The confirmation step was run for `nopool_acc80_literal_last_adam_size7_miss-search_cert-own`.
- The search score did not hold on new runs: 0.039 on 5 runs, 0.075 on 20 new ones. Over the 20 runs the accuracy after task 2 has a standard deviation of 0.107, so a mean of 5 runs has a standard error of about 0.048, as large as the tolerance.
- Where the means are close, the runs still do not behave like the paper's. Without a buffer, no task after the second is learned: over the 20 runs the highest final accuracy on any of tasks 3 to 5 is 0.000. The certificate is 0.93 to 0.96 of the accuracy; in the paper's numbers it is 0.88 to 0.90.
- With the small buffer, the third task ends at a mean accuracy of 0.207 over the 15 runs, and the accuracy over tasks seen falls short of the paper's from task 3 on (-0.094, -0.081, -0.060).
- Three choices of the closest configuration are not in `lid.py`: a scale on the size objective, a box search for a task the model misses the minimum accuracy on, and a certificate counted over the task's own box. Each was added during the search, after earlier results had been seen, and scale 7 was picked after scale 10 on the same five seeds (`NOTES.md`, batches 3 and 4). This is inside the declared limit of 24 configurations, and it is why the search score was optimistic.
- The code of the check changed during the search. One stored run of each of the five earlier versions was rerun with the final code, and each rerun equals the stored run (`checks/final_code/`). All confirmation runs were made with the final code.
- Two trial runs on reproduction seed 50 (`smoke/`) were made to try the code and to time it. They are in no number here.
- The minimum accuracy of 0.80 was read off the target line of the paper's Fig. 2. The script that read it was not kept, so that one reading cannot be rerun from the repo.
- **No bug was found in `lid.py`, and `lid.py` was not changed.** Its box search matches the check's own step for step in a test, and the interval bounds are sound in the tests of both files. One weak spot was found and is reported, not patched: a box search can end with no saved box, and the model is then unprotected for the next task. That is the behaviour the function's own description states. It ended this way in none of the 1,640 box searches of the committed baseline (b) and timing runs (`NOTES.md` counts 2,015 searches; the recount from the `lid_log` of the 90 result files gives 1,640; neither count has one), so no committed number is affected. A patch is proposed in `NOTES.md` and was not run.
- Five places were found where `lid.py` reads the paper differently from what the paper's figures and tables point to (`NOTES.md`, "Findings about `lid.py`"): the scale of the size objective, no box for a task that is learned only in part, no de-bias and L2 terms in the harness arm, the order of the buffer loop and the task's own box, and the minimum accuracy. None was applied to `lid.py`.
- **Decision, as declared.** Baseline (b) is marked not reproduced in the report and the draft.
  No claim of beating it is made anywhere, on dev or on held-out. The rules are stated against
  baseline (a) alone. The dev numbers of note N4 and the margins "over baseline (b)" in attempts
  1 to 5 above stay as they were written. They are numbers of this reimplementation in the
  harness's setting, not of the paper's method, and from here on they support no claim.
- **On item 5 of the declared procedure** ("a bug found in `lid.py` on the way is fixed"): no bug
  was found, so nothing was fixed and no baseline (b) run was redone. The weak spot above is
  documented behaviour that no committed run met. Whether to patch it is left to the owner,
  because the owner asked that baselines be reported on, not changed.
- This does not show the paper's results are wrong. It shows that this reimplementation, with
  the choices tried, does not match them.
- **Compute.** The 159 run files of the check sum to 14.7 hours of wall time, one thread per run
  (search 4.0, confirmation 9.8, trial runs and reruns 0.9).

### N11. Independent adversarial review of the addendum's code, before the freeze (2026-12-08)

- **What.** A separate reviewer (the project's `falsifier` agent) was given the addendum and the
  uncommitted code for sections A, B and C, and asked to break it: bytes held against bytes
  charged, leakage of audit data, the outcome log, the behaviour of old runs, the control, the
  CIFAR loader, the scoring, the seed guard, and tests that pass for the wrong reason. It could
  not edit anything.
- **Result: it found no wrong number.** On real data for dev seed 0 and on toy data it checked:
  the slot counts, from the arm itself; every array the charged arm holds (the charged bytes
  and the two declared lookup tables, nothing else); that a charged run trains exactly like
  an uncharged run with the same slots; that the new code reproduces three committed round-4
  runs bit for bit (`b1_a600_r99`, `u8_a100_r785`, `b1_a600_r785`, Split-MNIST seed 0); that
  leaks are caught at both input widths; that ids survive storage; that the log equals an
  independent recount; that the CIFAR split is disjoint, covers all 50,000 training images
  and takes test images from the test file only; and that 12 commands with seeds outside 0
  to 4 are all refused.
- **It ran dev seed 0 before the freeze**, into a scratch folder that is not kept: the charged
  variant and the control on Split-MNIST, and the variant, the control and baseline (a) at 200
  audit examples on Split CIFAR-10. It reported structure and wall time and withheld the
  accuracies and floors, so I did not see them. They are not results, and nothing below was
  changed because of an accuracy.
- **Findings, and what was done.** All fixes are in round-4 files written for this round. No
  file of the old harness was changed.
  1. *Wall seconds.* Most of an audited run's wall time is the harness measuring test accuracy
     with integer inference, not certifying. The control's wall time next to the variant's
     read as a time cost of certification. Done: the summary, the report and the draft say
     so, and `logs/16_wall_breakdown.py` measures the parts (note N14).
  2. *Held-out scoring did not read the lock file.* Records only had to agree with each other.
     Done: every record is compared with the hash of the lock file as it is when the scoring
     runs, and there is no verdict without a locked file.
  3. *Held-out scoring trusted the folder, not the record.* Done: a record must name its
     folder's benchmark and run, and must not be over a budget; otherwise no verdict.
  4. *With the reproduction check undecided, the scoring treated baseline (b) as not
     reproduced.* Done: no verdict until the check's result is recorded.
  5. *The code behind the dev numbers of the addendum had no test.* Done: tests on made-up
     result folders whose expected values are worked out independently in the test. In a
     scratch copy, nine deliberate breakages of the scoring code (among them a wrong standard
     error, worst instead of best of three, a rule that is always met, a reversed sign, a lock
     file that is not read) each make a test fail. The slot-count test now builds the arm.
     The seed guard is tested on the new paths, CIFAR included.
  6. *The charged arm kept a small list (one pair of numbers per floor) that was not charged.*
     Done: removed. Which row of the log is which floor follows from the row number.
  7. *Stored audit ids are charged but nothing reads them.* The check uses its lookup tables.
     Left as it is: the charge is 4 bytes for each of the 600 audit examples per task, and
     it only costs the variant replay rows.
  8. *The float-inference accuracy is recorded over all tasks only.* It is reported as that.
  9. *Small.* Flags that the runner silently ignored are now refused. A stale comment was
     corrected. A margin of exactly 3.00 can come out as 2.9999999999999916 in floating
     point and read as not met; the rule code is unchanged since round 4.
- **Not checked by the reviewer:** the charged variant on Permuted-MNIST with real data (too
  long for its time limit), dev seeds other than 0, and the report scripts.

## Second freeze: the code of addendum 1 (2026-12-08)

- **What is frozen.** The variant of attempt 5 with its memory charged as the addendum says:
  `--codec b1 --audit 600 --replay-bytes 99 --charged` on the two MNIST benchmarks and
  `--replay-bytes 385` on Split CIFAR-10. The bounds are as before: Clopper-Pearson per task
  for claim 1, pooled Clopper-Pearson for claim 2. It is logged below as attempt 6, and it is
  the frozen variant whatever its numbers. No attempt follows it.
- **Frozen code hash:** `b61c07fd354556cedac07f7701269bfef8c9ca7a83cdea4d33a1cbd64d8393ce`
  (`run_round4.code_sha256()`). It is pinned in `summarize_round4.py` together with the
  addendum's hash, `3677f1bd90c67a1547637dcb8077d34be93187ef33585f0718fd69e0fb9a1ec0`. The
  first freeze had `f0daae5e`. The hash differs because `arms_round4.py` and `run_round4.py`
  gained the charged accounting, the control and the CIFAR path, and `data_cifar.py` is now
  one of the hashed files. `lid.py` and the files of rounds 1 to 3 are unchanged.
- **Order kept (addendum, section E).** The addendum was committed alone (`ea6da96`). This
  commit holds the code, the tests, the review fixes and the reproduction check. No run of
  sections A, B or C is in the result folders at this commit. The only runs of this code so
  far are the reviewer's on dev seed 0 (note N11), whose accuracies and floors I have not
  seen.
- **Result of the reproduction check as the scoring code holds it:**
  `BASELINE_B_REPRODUCED = False` (note N10).
- **Tests at the freeze:** 275 pass. Six more tests check the regenerated report, the draft
  and the command file. They are committed with those documents, after the runs.
- **Next.** `logs/11_addendum_dev_runs.sh`, then `logs/12_addendum_timing_baseline_a.sh`:
  dev seeds 0 to 4, one process at a time on an otherwise idle machine. No held-out seed is
  run. The lock file `continual/PREREG_R4.md` does not exist and this round does not create
  it.

### Attempt 6. Attempt 5's variant with the outcome log and the ids charged (addendum 1, section A)

- **Idea.** Not a new idea: the owner's instruction. The variant of attempt 5, with every stored
  byte charged to the same budget: 4 id bytes per stored example (audit and replay), 1 bit per
  audit example and floor for the outcome log, 2 bytes per floor for its count. The arm holds
  exactly these bytes. Replay slots: 12,231 on Split-MNIST, 9,201 on Permuted-MNIST (attempt 5: 12,858 and 9,858).
  Nothing else changed and nothing was tuned. It counts as an attempt because a variant with
  fewer replay slots is a different variant.
- **Run.** `b1_a600_r99_charged`, 10 runs under commit `a5333a6`, code hash `b61c07fd`, one process
  at a time. Script and log: `logs/11_addendum_dev_runs.*`.
- **Dev numbers.** Baseline (a) is the round-3 arm at its dev-best audit size for the claim.

| Benchmark | Audit per task | Replay slots | Bytes charged of 1,570,000 | F1 (range over seeds) | F1 minus baseline (a) (standard error) | F2 (range over seeds) | F2 minus baseline (a) (standard error) | Test accuracy, old tasks | Accuracy, all tasks | Wall s |
|---|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 600 | 12,231 | 1,569,948 | 87.58 (86.52 to 89.22) | +6.24 (0.70) | 90.09 (89.11 to 91.60) | +2.55 (0.47) | 91.26 | 92.12 | 9 |
| Permuted-MNIST | 600 | 9,201 | 1,569,938 | 91.24 (90.81 to 91.74) | +10.45 (0.34) | 94.16 (93.79 to 94.58) | +2.93 (0.58) | 94.60 | 94.75 | 172 |

- **Rule 1 (claim 1) against baseline (a): met** on the two declared benchmarks. Margins: Split-MNIST +6.24 (met; per seed +6.62, +8.54, +4.21, +6.08, +5.72); Permuted-MNIST +10.45 (met; per seed +11.61, +10.63, +9.87, +9.65, +10.49).
- **Rule 2 (claim 2) against baseline (a): not met** on the two declared benchmarks. Margins: Split-MNIST +2.55 (not met; per seed +3.88, +1.74, +2.82, +1.28, +3.04); Permuted-MNIST +2.93 (not met; per seed +3.52, +2.51, +0.97, +3.19, +4.46).
- **Against attempt 5** (same variant, ids and log not charged): Split-MNIST F1 86.45 then 87.58, F2 89.06 then 90.09, accuracy over all tasks 91.39 then 92.12; Permuted-MNIST F1 91.44 then 91.24, F2 94.34 then 94.16, accuracy over all tasks 94.95 then 94.75.
- **No comparison with baseline (b)** is made (note N10).
- **Checks.** Disjointness assertion fired in 0 of 10 runs (5,865,600 training rows and 868,470 buffer rows checked). Floors above test accuracy: 0 of 5 runs on Split-MNIST, 0 of 5 runs on Permuted-MNIST. F2 above mean old-task test accuracy: 0 of 5 on Split-MNIST, 0 of 5 on Permuted-MNIST. Over a budget: 0 of 10.
  Bytes held equal bytes charged for every item in every run (the arm fails a run otherwise).
- **Decision: this is the frozen variant, whatever its numbers.** The addendum fixed that before
  the run (section A). Attempts used: 6 of 15. No further attempt is made in this round.
- **Caveats.** Dev numbers, on the seeds the design was chosen on. Baseline (a) is not charged
  for its ids, which favours the baseline. The two lookup tables of the disjointness check and
  optimiser state are not charged for any arm.

### N12. The uncertified control (addendum 1, section B; not an attempt)

- **What.** The harness's replay learner on the same 1-bit inputs, every byte of the budget in
  replay rows, no audit examples, no ids, no log. It certifies nothing and is in no rule.
  Runs: `control/`, 5 per benchmark, same commit and code hash, in `logs/11_addendum_dev_runs.*`.
- **Cost of certification** (control minus variant, seed by seed, in points):

| Benchmark | Replay slots: control / variant | Accuracy, all tasks: control / variant | Cost (standard error) | Per seed | Accuracy, old tasks: control / variant | Cost (standard error) | Per seed | Wall s: control / variant |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 15,858 / 12,231 | 92.72 / 92.12 | +0.61 (0.34) | +0.55, +0.17, +0.23, +0.15, +1.93 | 92.09 / 91.26 | +0.83 (0.45) | +0.67, +0.34, +0.47, +0.06, +2.59 | 1 / 9 |
| Permuted-MNIST | 15,858 / 9,201 | 95.04 / 94.75 | +0.29 (0.12) | +0.21, +0.59, +0.54, +0.01, +0.10 | 94.93 / 94.60 | +0.33 (0.13) | +0.26, +0.67, +0.57, +0.02, +0.11 | 9 / 172 |
| Split CIFAR-10 | 15,963 / 12,796 | 25.50 / 25.72 | -0.22 (1.55) | -2.94, +3.26, -4.69, +0.79, +2.48 | 14.07 / 14.09 | -0.02 (1.85) | -2.79, +3.68, -5.83, +1.50, +3.36 | 2 / 26 |

- The variant predicts with 12-bit integer inference, the control with the float model. The
  variant's own weights with the float forward pass score, over all tasks: Split-MNIST 92.12 (integer 92.12); Permuted-MNIST 94.75 (integer 94.75); Split CIFAR-10 25.73 (integer 25.72).

### N13. Split CIFAR-10 (addendum 1, section C; one configuration, run once)

- **What.** Declared before it was run. Five tasks of two classes, MLP with 3,072 inputs, budget
  2000 x 3,073 bytes, every setting the MNIST one, nothing tuned. Variant `b1_a600_r385_charged`:
  12,796 replay slots, 6,145,799 bytes charged. Baseline (a) there is the round-3 recipe on raw
  8-bit inputs at 50, 100 and 200 audit examples per task; the best of the three is taken for each claim.
- **Dev numbers.**

| What | Audit per task | Replay slots | F1 (range over seeds) | F2 (range over seeds) | Test accuracy, old tasks | Accuracy, all tasks | Wall s | Runs with a floor above test accuracy | Runs with F2 above test accuracy |
|---|---|---|---|---|---|---|---|---|---|
| frozen variant (attempt 6) | 600 | 12,796 | 11.09 (7.79 to 13.75) | 13.09 (9.37 to 16.23) | 14.09 | 25.72 | 26 | 0 of 5 | 1 of 5 |
| baseline (a) recipe, 50 audit examples per task | 50 | 1,750 | 3.19 (2.01 to 3.99) | 6.65 (5.08 to 8.41) | 10.58 | 22.63 | 22 | 0 of 5 | 0 of 5 |
| baseline (a) recipe, 100 audit examples per task | 100 | 1,500 | 2.54 (0.00 to 6.54) | 3.72 (0.00 to 7.41) | 5.84 | 17.47 | 21 | 0 of 5 | 0 of 5 |
| baseline (a) recipe, 200 audit examples per task | 200 | 1,000 | 4.88 (2.62 to 6.93) | 6.66 (3.14 to 10.04) | 8.39 | 20.19 | 22 | 0 of 5 | 0 of 5 |
| control: uncertified 1-bit replay | none | 15,963 | none | none | 14.07 | 25.50 | 2 | | |

- **Claim 1: it helps.** F1 11.09 against 4.88 for baseline (a) at 200 audit examples per task. Margin +6.21 (standard error 1.01; per seed +9.04, +2.82, +6.82, +6.70, +5.66), needed +3.00: rule 1 is met on Split CIFAR-10.
- **Claim 2: it helps.** F2 13.09 against 6.66 for baseline (a) at 200 audit examples per task. Margin +6.43 (standard error 1.37; per seed +10.95, +2.32, +6.20, +5.90, +6.76), needed +3.00: rule 2 is met on Split CIFAR-10.
- "Helps" means the rule is met on this benchmark too; "hurts" means it is not. Both are reported as they came out.
- Rule 1 against baseline (a) on dev: met on the two declared benchmarks, met on Split CIFAR-10, met on all three.
- Rule 2 against baseline (a) on dev: not met on the two declared benchmarks, met on Split CIFAR-10, not met on all three.
- **Checks.** Disjointness assertion fired in 0 of 5 runs of the variant and 0 of 15 runs of baseline (a). Over a budget: 0 of 25 runs.
- **No second configuration was run after seeing the result.** Baseline (b) was not run on CIFAR.

### N14. Wall time: reruns of baseline (a) and where the seconds go (not an attempt)

- **What.** The dev runs of the addendum were made one process at a time, so their wall seconds are
  the reported ones. Baseline (a) on the two MNIST benchmarks was rerun the same way
  (`logs/12_addendum_timing_baseline_a.*`, results in `timing_addendum/`). Each of the 4 reruns gives the same
  accuracies, units and audit counts as its committed round-3 file (`logs/13_addendum_timing_table.txt`).
- **Wall seconds per run** (mean over dev seeds): Split-MNIST: variant 9, control 1, baseline (a) 8 (50 audit examples per task), 8 (200 audit examples per task); Permuted-MNIST: variant 172, control 9, baseline (a) 167 (50 audit examples per task), 165 (100 audit examples per task); Split CIFAR-10: variant 26, control 2, baseline (a) 22 (50 audit examples per task), 21 (100 audit examples per task), 22 (200 audit examples per task).
- **Where the seconds go.** The wall clock covers training, the audits, and the harness measuring test
  accuracy on every test set after every task. The audited arms are measured with integer inference,
  the control with the float model. One run of each on dev seed 0, timed in its parts
  (`logs/16_wall_breakdown.*`; each rerun gives the accuracy of its committed dev run):

| Benchmark | What | Wall s | Test measurement | Audits | Training and the rest | Same accuracy as the committed dev run |
|---|---|---|---|---|---|---|
| Split-MNIST | frozen variant (attempt 6) | 9.5 | 7.0 | 1.3 | 1.2 | yes |
| Split-MNIST | control: uncertified 1-bit replay | 1.1 | 0.1 | 0.0 | 1.0 | yes |
| Split-MNIST | baseline (a), 200 audit examples per task | 8.0 | 6.8 | 0.4 | 0.8 | yes |
| Permuted-MNIST | frozen variant (attempt 6) | 171.0 | 158.3 | 4.5 | 8.2 | yes |
| Permuted-MNIST | control: uncertified 1-bit replay | 9.2 | 1.0 | 0.0 | 8.2 | yes |
| Permuted-MNIST | baseline (a), 100 audit examples per task | 165.4 | 157.3 | 0.7 | 7.4 | yes |
| Split CIFAR-10 | frozen variant (attempt 6) | 24.8 | 19.5 | 3.8 | 1.5 | yes |
| Split CIFAR-10 | control: uncertified 1-bit replay | 1.7 | 0.2 | 0.0 | 1.5 | yes |
| Split CIFAR-10 | baseline (a) recipe, 200 audit examples per task | 21.7 | 19.4 | 1.2 | 1.1 | yes |

- So the gap in wall seconds between the control and the variant is mostly the price of how test
  accuracy is measured, not the price of certifying.


### N15. Independent check of the addendum's dev numbers (2026-12-09; not an attempt)

- **What.** The project's `verifier` agent, read-only, with its own script and its own
  Clopper-Pearson (bisection on the binomial tail). It did not import `summarize_round4.py`,
  ran no runner and no training, and edited nothing.
- **Result: every check passed.**
  1. F1, F2, old-task and all-task accuracy of the charged variant on the three benchmarks,
     and F1 and F2 of baseline (a) on CIFAR at its three sizes, equal `SUMMARY.md` to two
     decimals. So do the six margins, their standard errors and the per-seed values.
  2. The accuracy cost against the control: +0.61 (0.34), +0.29 (0.12), -0.22 (1.55).
  3. All 15 records of the variant: dev seed, not held-out, not over a budget, the frozen
     code hash, bytes charged within the budget (1,569,948, 1,569,938 and 6,145,799), and
     the final counts equal the stored outcome log. Replay slots 12,231, 9,201 and 12,796;
     control 15,858, 15,858 and 15,963.
  4. No `heldout/` folder, no lock file, no record marked held-out or with a seed of 100 or
     more in 206 result files. The draft's status line is DRAFT.
  5. The hashed code files and both declarations are unchanged since the freeze commit.
     `lid.py` and the files of rounds 1 to 3 are unchanged since `28037c9`.
  6. Part 1 of the report and the draft: no claim of beating baseline (b), claim 2 never
     presented as claim 1, rule 2 never said to be met on the MNIST benchmarks. The
     reproduction check's largest differences, recomputed: 0.075 and 0.110.
  7. No machine-local path and no email address in any text file under `continual/`.
- **One thing it pointed out.** Wall seconds of baseline (a) on MNIST differ between
  `SUMMARY.md` (8, 8, 186, 185: the round-3 dev runs, which shared the machine) and the
  report and draft (7.9, 7.6, 165.3, 166.6: the timing reruns of note N14). Both are measured.
  The report's are the ones to use.
- **A rounding tie.** One per-seed cost on CIFAR old tasks is exactly 3.675 and prints as
  +3.68 here and +3.67 in the verifier's script.
- **Not checked by it:** it reproduced no run and did not run the tests.
- **Stated plainly for the owner.** Rule 2 was not met on the two declared benchmarks at
  attempt 5 and is not met with the memory charged (+2.55 and +2.93 against 3.00). Rule 1 is
  met on all three benchmarks. On Split CIFAR-10 one of five dev runs has F2 above its own
  old-task test accuracy.

### N16. The CIFAR run with the claim-2 bound above its test accuracy: diagnosis (2026-12-09; not an attempt)

- **Asked by the owner before locking:** diagnose the run; test the bound code by brute-force Monte
  Carlo coverage for both claims; check whether audit and test sets differ in distribution; log it
  either way.
- **Declared first.** `logs/17_bound_coverage.py` and `logs/18_audit_vs_test.py` were committed as
  `05228d6` before their runs, with the pass rule and the reading rule written in the files. Before
  that commit each script was tried once in a small trial mode (1% of the simulated runs on another
  seed; one repetition on another seed). A trial writes no file, and no trial number is used here.
- **The run.** Split CIFAR-10, frozen variant, dev seed 4, from its committed record:

| Old task | Audit: correct of 600 | Audit accuracy | Test accuracy (2,000 test images) | Audit minus test, points |
|---|---|---|---|---|
| 1 | 5 | 0.83 | 1.05 | -0.22 |
| 2 | 46 | 7.67 | 6.85 | +0.82 |
| 3 | 138 | 23.00 | 20.55 | +2.45 |
| 4 | 137 | 22.83 | 21.30 | +1.53 |

  Old tasks together: audit accuracy 13.58 (326 of 2400), test accuracy 12.44
  (8,000 test images). The claim-2 bound is 12.4455 and the measured test accuracy 12.4375: the bound
  is above it by 0.0080 points. The audit examples came out 1.15 points easier than the test
  set, which is 1.51 standard errors of that difference. No claim-1 floor of the run is above its
  task's test accuracy.
- **Coverage test of the bound code: PASSED** (`logs/17_bound_coverage.txt`, `.json`).
  - What: audit outcomes are simulated from known true accuracies, 600 per task, and put through the
    harness's own functions `task_floor` (claim 1) and `avg_pooled_cp` (claim 2) of `bounds_round4.py`.
    A miss is a bound above the true value. The claims allow misses in at most 5% of runs.
  - Settings: 196 in all, for 5 tasks and for 10 tasks. Claim 2: 96 patterns of old-task accuracy
    (equal accuracies from 0.02 to 0.97, the accuracies of this CIFAR run, tasks forgotten, one task
    carrying the mean, a mean below 1/n, and 80 random patterns). Claim 1: 100 settings (five patterns
    of accuracy over time for each task count, each once with outcomes independent over time and once
    with the same examples reused over time, and 80 random patterns). 400,000 simulated runs per
    named pattern for claim 2, 200,000 for claim 1, 50,000 per random pattern.
  - Pass rule, fixed before the run: miss rate minus 3.09 standard errors at most 0.05, in every setting.
  - Result: 196 of 196 settings pass, and 196 of 196 have an observed miss rate at or under 5%.
    Largest observed miss rate: claim 1 4.53% (a run counts as a miss if any of its floors is above the
    truth), claim 2 4.95%.
  - Where an exact value can be computed (equal accuracies, claim 2), it agrees with the simulation: all 0.02: exact 3.80%, simulated 3.84%; all 0.50: exact 4.91%, simulated 4.92%; all 0.97: exact 4.96%, simulated 4.94%.
  - With the accuracies of this CIFAR run as the truth, the claim-2 bound misses in 4.01% of runs.
  - What this test covers: the arithmetic and the levels of the bound code. It does not test the
    assumption behind the bounds, that audit outcomes are independent draws from the distribution the
    claim is about.
- **A correct bound can still be above MEASURED test accuracy**, because test accuracy is measured on a
  finite test set. In the same simulation, with audit and test examples from one distribution:
  - Claim 2, CIFAR-like accuracies, 2,000 test images per task: in 6.4% of runs. At least one such run
    among 5: 28%. More than 3 among 20, which is the validity check: 3.6%.
  - Claim 1, CIFAR-like accuracies: a final old-task floor is above its measured test accuracy in 3.26%
    of runs. At least one among 5: 15.3%. More than 3 among 20: 0.36%.
  - These chances assume independent runs. They are not: see the next point.
- **Audit set against test set** (`logs/18_audit_vs_test.txt`, `.json`).
  - How the data is laid out: the audit pool of a task is 10% of the task's rows in the training
    file, held back and never trained on. The test set is the task's rows in the test file. Both are
    fixed by the benchmark and are the same in every run, dev or held-out. Only which 600 pool rows
    are audited depends on the run's seed.
  - Final model, audit accuracy minus test accuracy over all tasks, mean over the five dev seeds: -0.08 points on Split-MNIST, +0.09 points on Permuted-MNIST, +0.11 points on Split CIFAR-10 for the frozen variant.
    Over all 50 audited dev runs (variant and baseline (a)), 3 have a gap more than 1.645 standard errors
    above zero. Chance alone gives 2.5 on average. The gaps of every arm are in the file.
  - A reference model (the harness's MLP, trained on all training rows, 5 repetitions), accuracy on
    all pool rows minus on all test rows, and a classifier trained to tell pool rows from test rows
    (50% is chance). Standard errors are those of one repetition, because the repetitions share rows:

| Benchmark | Inputs | Reference model: pool minus test, points | Standard errors from 0 | Smallest gap it could detect | Classifier accuracy | Standard errors above 50% |
|---|---|---|---|---|---|---|
| Split-MNIST | raw 8-bit | -0.18 | -0.64 | 0.88 | 52.48 | +3.83 |
| Split-MNIST | 1-bit | -0.22 | -0.74 | 0.91 | 52.18 | +3.37 |
| Permuted-MNIST (task 1 only) | raw 8-bit | -0.10 | -0.37 | 0.85 | 52.27 | +3.51 |
| Permuted-MNIST (task 1 only) | 1-bit | -0.03 | -0.11 | 0.88 | 51.96 | +3.04 |
| Split CIFAR-10 | raw 8-bit | -0.25 | -0.29 | 2.64 | 49.61 | -0.55 |
| Split CIFAR-10 | 1-bit | -0.46 | -0.53 | 2.65 | 49.48 | -0.73 |

  - Reading rule, fixed before the run: a difference is detected on a benchmark if, for either input
    form, one of the two numbers is more than 3.09 standard errors from what equal distributions give.
    Result: **DETECTED** on Split-MNIST; **DETECTED** on Permuted-MNIST; **not detected** on Split CIFAR-10.
  - What the detection is: on the MNIST benchmarks a classifier tells pool rows from test rows with
    about 52% accuracy. The pool comes from MNIST's training file and the test set from its test file,
    and the two files differ slightly. Why they differ was not examined here. The difference does not
    show as an accuracy gap: the reference model is not more accurate on the pool on any benchmark.
  - What "not detected" on Split CIFAR-10 is worth: the reference check there could only have detected a gap of about
    2.6 points. The run in question has a gap of 1.15. So a small difference on CIFAR is not excluded;
    none was found.
- **Diagnosis.** The bound code is correct by this test. The run is the kind of event a correct bound
  gives in about 6 of 100 runs with these accuracies: its 600 audit examples per task happened to be
  easier than the test set by 1.51 standard errors, and the bound is above the measured test accuracy by
  0.008 points. No sign was found that the CIFAR audit pool is easier than the CIFAR test set.
- **Carried forward as limitations:** a floor is a statement about the pool's distribution, which on
  MNIST is slightly different from the test file's; all runs share one pool and one test set per
  benchmark, so the validity check's count over 20 held-out runs is not a count of 20 independent trials.
- **Nothing was changed by this note:** no bound, no setting, no result file, no hashed code file.

### N17. The owner's decision: claim 1 only. What changed in the scoring, the draft and the tests (2026-12-09)

- **The instruction, in the owner's words:** "If the bounds pass coverage: edit PREREG_DRAFT.md to
  preregister claim 1 only, MNIST benchmarks decide, CIFAR reported as secondary. State in the draft
  that claim 2 was dropped before any held-out run, and why." And: "Note lid.py's empty-box weakness
  and the non-reproduced baseline (b) as limitations. Don't patch lid.py." And: "Don't run held-out
  until I approve the final draft."
- **The condition is met:** the bounds passed the coverage test (note N16).
- **When.** At the time of this decision no held-out seed had been run. There is no `heldout/` folder
  and no lock file.
- **The reason given in the draft for dropping claim 2:** on dev its rule was not met on either deciding
  benchmark, +2.55 points on Split-MNIST and +2.93 points on Permuted-MNIST against the 3.00 needed. It was not dropped for a
  faulty bound. The wording of this reason is this session's, taken from the dev numbers and from open
  point 7 of the earlier draft. The owner may correct it before locking.
- **Scoring** (`summarize_round4.py`, which is not one of the hashed code files):
  - New constant `PREREGISTERED_CLAIMS = (1,)`. The held-out scoring scores only these claims.
  - For claim 2 it now loads no baseline runs, computes no rule and no validity check, and removes
    F2 from what it saves and prints.
  - Split CIFAR-10 is printed as secondary. The verdict "on all three benchmarks" is gone.
  - The rule of claim 1 is unchanged: F1 at least 3.00 points above baseline (a) on Split-MNIST and on
    Permuted-MNIST, and at most 3 of 20 runs per benchmark with a floor above test accuracy.
  - The dev scoring is unchanged: `SUMMARY.md` and `summary_round4.json` come out byte for byte as committed.
  - The frozen code hash is unchanged (`b61c07fd`). The scoring file's own hash changed and is
    named in the draft (`f9044d0d`).
- **Commands** (`heldout_commands.sh`, never run): 9 runner calls, was 11. Baseline (a) is no longer run
  at its claim-2 audit size (50 per task) on Split-MNIST and Permuted-MNIST.
- **Draft** (`PREREG_DRAFT.md`, built by `logs/14_build_prereg_draft.py`): one claim; the two MNIST
  benchmarks decide; Split CIFAR-10 secondary; claim 2 dropped before any held-out run, with the reason;
  the checks of note N16; new limitations (baseline (b) not reproduced, the empty-box weakness of
  `lid.py`, the pool against the test file, shared pools). The generator stops if the coverage result
  is not a pass.
- **`lid.py` was not patched.** It is unchanged since commit `28037c9`.
- **Report** (`REPORT.md`): a section before part 1 with the checks and the decision, and three
  limitations. The dev record below it keeps both claims as measured.
- **Tests, this session's own only** (no test of rounds 1 to 3 and no harness test was touched):
  - Held-out scoring tests in `tests/test_round4.py`: the tests of the two-claim machinery now ask for
    both claims through a fixture and check what they checked. The test of the CIFAR result was
    renamed and now also checks that CIFAR cannot rescue a miss on a deciding benchmark. The checks
    of the verdict on all three benchmarks went with that verdict. Two tests were added: claim 2 is
    neither scored, saved nor printed; a dropped claim needs no runs.
  - `tests/test_round4_documents.py`: the command file is checked against the preregistered claims,
    and a new test checks the draft's statements and that the coverage result is a pass.
  - All 284 tests pass.
- **Not done, on purpose:** no held-out seed was run, nothing is locked, nothing is merged. The held-out
  run waits for the owner's approval of the draft.

### N18. Independent check of the coverage result and of the documents (2026-12-09; not an attempt)

- **What.** The project's `verifier` agent, read-only, with its own Clopper-Pearson (bisection on
  the exact binomial tail) and its own scripts. It did not trust the simulation of note N16. It ran
  no runner and no training, and edited nothing. It checked the working files before their commit.
- **Result: all seven checks passed.**
  1. Its bound against the harness's bound functions: largest difference 8.9e-16. All 601 counts
     with 600 audit examples at both claim-1 levels, and 73 counts each with 2400 and 5400 pooled
     outcomes.
  2. Exact miss rates of the claim-2 bound with equal accuracies, computed with no simulation:
     0.037960, 0.048018, 0.049114, 0.046079 and 0.049557 for 5 tasks (accuracies 0.02, 0.14, 0.50,
     0.90, 0.97), 0.047277 and 0.049816 for 10 tasks (0.95, 0.50). All are at most 0.05. They equal
     the exact values in the result file, and the file's simulated values are within 1.6 standard
     errors of them.
  3. One claim-1 floor, exact miss rate: 0.0026863 and 0.0030932 with 15 floors per run (accuracies
     0.90 and 0.50), 0.00058264 and 0.00082361 with 55 floors. Times the number of floors: 0.0403,
     0.0464, 0.0320 and 0.0453, all under 0.05. The file's rates for whole runs are below these.
  4. Its own simulation with its own seed, with the accuracies of the CIFAR run as the truth: the
     claim-2 bound misses in 0.0409 of 200,000 runs (standard error 0.0004). The file has 0.0401.
     Exact, by convolution: 0.0403.
  5. The run in question, from its record: counts 5, 46, 138 and 137, confirmed from the stored
     outcome bits. Claim-2 bound 0.124455, measured old-task test accuracy 0.124375: above by 0.0080
     points. The four floors are 0.0016, 0.0502, 0.1851 and 0.1836, none above its task's test
     accuracy.
  6. The draft and the command file: the status line is DRAFT; one claim; the two MNIST benchmarks
     decide and Split CIFAR-10 is secondary; claim 2 dropped before any held-out run, with a reason.
     The draft's numbers agree with the two result files. The command file has 9 runner calls, all
     on held-out seeds through the seed list, none at 50 audit examples.
  7. No `heldout/` folder and no lock file. `lid.py` is unchanged since `28037c9`. The hashed code
     files and both declarations are unchanged since `cd84f6c`. The two scripts are unchanged since
     their commit `05228d6`, which is older than their output files.
- **Beyond what was asked.** It recomputed all 96 claim-2 settings exactly: every miss rate is at
  most 0.05 (largest 0.049816), and the file's simulation is within 2.44 standard errors. For one
  floor it scanned 1,999 accuracies: the largest miss rate is 0.00333281 with 15 floors and
  0.00090902 with 55, under the levels 0.00333333 and 0.00090909.
- **Not checked by it:** the 80 random claim-1 patterns as such, because their accuracies are not
  stored, and the training results of the audit-versus-test script.
- **Two things it pointed out.**
  - On Permuted-MNIST the 1-bit row of the classifier check is at +3.04 standard errors, under the
    3.09 of the reading rule. The benchmark counts as detected through its raw 8-bit row (+3.51).
    The frozen variant uses 1-bit inputs. The draft now says this in its section 7. That sentence
    was added after the check; nothing else in the draft changed after it.
  - `LOG.md` changed while it ran. That was this session appending notes N16 and N17.

### N19. The owner's answer to the claim-1-only draft: the reason in the owner's words, and what a floor certifies (2026-12-09; not an attempt)

- **The answer, in the owner's words**, passed on word for word by the session that started this one:
  "Approved: claim-1-only preregistration. Replace the reason in section 11 point 1 with: "Claim 2 was
  dropped after inspecting dev results (seeds 0-4), before any held-out run: its rule was not met on
  either deciding benchmark (+2.55 and +2.93 vs 3.00 required). The claim-2 bound itself passed the
  coverage test; the drop reflects insufficient margin, not a defect. This decision was informed by
  dev data and is disclosed as such." Also state in section 10 and in the claim wording that floors
  certify accuracy on the audit-pool (training-file) distribution, not the test file. Then show me
  the final diff before locking. Do not lock or run held-out yet."
- **How "the reason in section 11 point 1" was read.** Point 1 of section 11 was the open point about
  the reason that section 1 gave. So the owner's text is now that reason: the bullet "Why" of section 1
  is the owner's text, word for word, and nothing else. Point 1 of section 11 keeps its number, is
  marked settled, and quotes the same text. The text stands in both places, so that either reading of
  the instruction is met. Both come from one constant in the builder of the draft.
- **What went.** The reason of the draft of commit `2077631`, which this session had worded (note
  N17): "On dev its rule was not met on either deciding benchmark. F2 was above baseline (a) by +2.55
  points on Split-MNIST and +2.93 points on Permuted-MNIST, against the 3.00 needed. It was not
  expected to hold on held-out." The remark that the wording was to be confirmed by the owner went
  with it. The bullet "Not because the bound is faulty" restated part of the reason in this session's
  words. It is now the bullet "The coverage test" and keeps only its figures: 196 settings, 4.95% for
  claim 2 and 4.53% for claim 1.
- **The numbers in the owner's text are checked against the result files.** The builder stops unless
  all of this holds: rule 2 is not met on Split-MNIST and on Permuted-MNIST; its two margins print as
  +2.55 and +2.93; the bar is 3.00; the dev seeds are 0 to 4; the coverage test passed, with the
  claim-2 bound's largest miss rate at most 0.05; no `heldout/` folder exists. All of it held. From
  `summary_round4.json`, in points: F2 of the frozen variant 90.09 and of baseline (a) 87.54 on
  Split-MNIST, 94.16 and 91.23 on Permuted-MNIST. The unrounded margins are 2.549 and 2.930.
- **What a floor certifies.** The wording of claim 1 (section 1) now says: "The floors certify accuracy
  on the audit-pool (training-file) distribution, not the test file." The bullet of section 10 that
  began "A floor is a statement about the audit pool's distribution" now begins with the owner's
  sentence. It also says that the validity check compares floors with test accuracy across the two
  distributions, and that this is a check, not what a floor certifies. Section 5, the rule, is not
  changed: it does not say what a floor certifies.
- **Brought in line with the two changes:**
  - The draft's opening paragraph (it now also replaces the draft of `2077631`), the opening lines of
    section 11, and section 12 (a new first block, "Since the draft of commit `2077631`").
  - `REPORT.md`: the bullet on the owner's decision quotes the owner's reason in place of this
    session's wording, and the limitation on what a floor certifies begins with the owner's sentence.
    Nothing else in the report changed.
- **Not changed:** the frozen variant; the frozen code hash (`b61c07fd`); `summarize_round4.py` and its
  hash (`f9044d0d`); the rule; the seeds; `heldout_commands.sh`, byte for byte; `SUMMARY.md` and
  `summary_round4.json`; both declarations; `lid.py`; every result file. No run of any kind was made
  for this change: no training, no simulation, no scoring.
- **Tests, this session's own only** (`tests/test_round4_documents.py`): two tests were added. One
  checks that the reason in sections 1 and 11 of the draft and in the report is the owner's text word
  for word, that the old wording is gone, and that each fact in it agrees with the result files. The
  test has its own typed copy of the owner's text, apart from the builder's. The other checks the
  sentence on what a floor certifies in the wording of claim 1, in section 10 and in the report. No
  other test was touched. All 286 tests pass.
- **Still open for the owner:** points 2 to 8 of section 11 are as they were. The answer did not speak
  to them.
- **Not done, on purpose:** nothing is locked, no `continual/PREREG_R4.md` exists, no held-out seed was
  run, nothing is merged. The owner asked to see the final diff before locking.

### N20. The owner accepts the resolutions of points 2 to 8; the reading of a margin of exactly 3.0 (2026-12-09; not an attempt)

- **Before this, the owner's words on the diff of note N19:** "Diff approved. Before locking, list open
  points 2 to 8 with your recommended resolution for each, one line each. For point 8, quote the
  rule's exact wording from DECLARATION.md and resolve the 3.00 tie from that text. Do not lock or
  run held-out until I answer." This session gave the seven resolutions. Each one kept the draft as
  it was.
- **The owner's answer, word for word:** "Accept all recommended resolutions for points 2 to 8. Mark
  them settled in section 11, add the tie reading to section 5, and show me the diff. Do not lock or
  run held-out until I approve that diff."
- **The resolutions, as accepted** (section 11 of the draft has them under each point):
  2. No outside baseline: accepted. Addendum 1 states the rules against baseline (a) only when
     baseline (b) is not reproduced. The result is reported as above the project's own round-3 arm,
     never as beating prior art.
  3. The lookup tables of the disjointness check stay uncharged, and the limitation stays. The
     addendum reads them as the checker, not the system. Baseline (a) holds the same tables.
     Charging them would need a new variant and new dev runs.
  4. Baseline (a) stays uncharged for its ids. That favours the baseline.
  5. The validity check stays on the frozen variant only. The baseline's counts are printed.
  6. Nothing to decide: on dev, rule-1 margins are +6.24 on Split-MNIST (4.6 standard errors above
     3.00) and +10.45 on Permuted-MNIST (21.8 above).
  7. The charge for the ids of stored audit examples is kept.
  8. A margin of exactly 3.0: read from the declaration's own text, below.
- **The tie reading** (section 5 of the draft, new bullet). `DECLARATION.md`, section 7, says: "its F1
  is at least 3.0 points above the F1 of baseline (a)" and "Means are compared unrounded." So a margin
  of exactly 3.0 meets the rule, and the printed two-decimal figure decides nothing: a margin that
  prints as 3.00 and is below 3.0 unrounded is a miss. The value compared is the one the scoring code
  computes, 100 times the difference of the two means over the 20 seeds, tested with `>=` against
  3.0. No tolerance and no rounding step is added. The declaration does not speak of floating point;
  that the computed value stands as it is was this session's recommendation, and the owner accepted
  it. The unrounded margins are saved in `heldout/summary_heldout.json`.
- **Checked by the builder before it writes the draft:** both quoted sentences are in
  `DECLARATION.md`, whose hash is the declared one; the held-out scoring compares with `>=` against
  `MARGIN = 3.0`; the margin is 100 times the difference of two means that are not rounded; the
  command file writes the summary file named above. It stops if a dev margin of rule 1 is within two
  standard errors of the bar, because point 6 would then not be settled by this answer.
- **Changed in the draft:** section 5 (the new bullet); section 11 (new title, "Points put to the
  owner before locking (all settled)", new opening lines, and a line "Settled" under each of points
  2 to 8; the sentence "The owner may want to say how such a tie is read." is gone from point 8);
  section 12 (a new first block, "Since the draft of commit `fd95a03`"); the opening paragraph (it now
  also replaces the draft of `fd95a03`). `REPORT.md` did not change.
- **Not changed:** the frozen variant; the frozen code hash (`b61c07fd`); `summarize_round4.py` and its
  hash (`f9044d0d`); the rule; the seeds; `heldout_commands.sh`, byte for byte; `SUMMARY.md` and
  `summary_round4.json`; both declarations; `lid.py`; every result file. No run of any kind was made
  for this change.
- **Tests, this session's own only** (`tests/test_round4_documents.py`): two tests were added. One
  checks that every point of section 11 is marked settled and that no sentence of the draft still
  reads as open. The other checks the two quotes against `DECLARATION.md` and the comparison in the
  scoring code, and that a margin a hair under 3.0 prints as 3.00 and is not met. No other test was
  touched. All 288 tests pass.
- **Not done, on purpose:** nothing is locked, no `continual/PREREG_R4.md` exists, no held-out seed was
  run, nothing is merged. The owner asked to see this diff before locking.

### N21. The preregistration is locked (2026-12-09; not an attempt)

- **The owner's words on the diff of note N20, word for word:** "Diff approved. Lock it: set STATUS to
  LOCKED, commit that change alone, and push it. Confirm the pushed lock commit hash before starting
  any held-out run. Then run heldout_commands.sh exactly as written, once. Report the result exactly
  as the locked rule scores it, pass or fail, including the validity check and the CIFAR secondary.
  Do not change anything in the prereg after locking."
- **Two commits, so that the lock itself is a change of one line:**
  1. `ab50843`: `continual/PREREG_R4.md` is added as a byte-for-byte copy of
     `results/round4/PREREG_DRAFT.md` as the owner approved it at `781cb66` (SHA-256
     `912abf872746d733020c8fb5086b611ce5f33a0e414f990b5c4d54385f494f6c` for both). Its status line
     still read `STATUS: DRAFT`, so this commit locked nothing.
  2. `8a41e3a89d3d8cb0bca38629527e3316028de9c6`, the lock commit: line 3 of that file changes from
     `STATUS: DRAFT` to `STATUS: LOCKED`. The commit holds nothing else.
- **The lock file's SHA-256:** `17440fad48547832ce739e6856f55ead44e14a8d1dad8fb76a4a655ce299093d`.
  Every held-out record stores it, and the scoring refuses a record that names another.
- **Confirmed before any held-out command ran:** the branch tip on the remote was read back and was
  the lock commit; the file at that commit has the hash above; the working tree was clean and at
  that commit. The hash was given to the owner before the run started.
- **Left as it is, because the owner said that nothing in the preregistration changes after
  locking:** the file's title line still reads "(DRAFT, not locked)" and its opening paragraph
  still speaks as a draft. Only the status line was changed, as asked. The runner reads the status
  line and nothing else: the file is locked when one whole line is `STATUS: LOCKED`.
  `results/round4/PREREG_DRAFT.md` is unchanged and still says `STATUS: DRAFT`.
  `logs/14_build_prereg_draft.py` was not run again; it stops when a lock file exists.
- **Why this note comes after the lock commit:** it was written after the held-out run, together
  with note N22, so that no file changed between the lock commit and the end of the run.

### N22. The held-out run: claim 1 holds (2026-12-09; seeds 100 to 119, each run once)

- **What was run:** `sh continual/results/round4/heldout_commands.sh`, from the repository root, once,
  as written. It is the file the locked preregistration names in section 4 (SHA-256
  `112c8417414aea80380ee2fe00210ff3ad9cf95ea1d25beedeeb0dcbf6a0945f`). Its 9 runner calls wrote 180
  result files, 20 seeds each. Its scoring call wrote `heldout/summary_heldout.json` and
  `heldout/SUMMARY_HELDOUT.md`.
- **When and where:** started 2026-12-09T20:49:16Z, ended 2026-12-09T23:07:02Z, exit code 0. That is 2
  hours 18 minutes, on the machine of the dev runs (Python 3.12.14, torch 2.15.0, arm64, CPU). The
  tree was clean and at the lock commit `8a41e3a`, and every record stores that revision. The
  console output is `logs/19_heldout_run.log`: the start time and the revision, one line per run,
  then the exit code and the end time. Those four framing lines were written by the shell line that
  started the command file; the rest is the command file's own output.
- **Nothing was run twice.** No run was interrupted. No run wrote an error record. The disjointness
  assertion did not fire. No command was repeated, and nothing was scored a second way.
- **As the locked rule scores it** (`summary_heldout.json`: complete, no run missing, no record refused):
  - Split-MNIST: F1 87.50 (over seeds: 85.96 to 89.20) against 80.10 for baseline (a) with 200 audit examples per task. Margin +7.40 points (unrounded 7.401590338163144). Runs with a floor above test accuracy: 0 of 20.
  - Permuted-MNIST: F1 91.19 (over seeds: 89.45 to 91.87) against 80.49 for baseline (a) with 100 audit examples per task. Margin +10.70 points (unrounded 10.701139595909925). Runs with a floor above test accuracy: 0 of 20.
  - Margin of at least 3.0 points on both: yes. Validity check (at most 3 such runs of 20) on both: passed.
  - **Claim 1 holds on held-out.**
  - Secondary, decides nothing. Split CIFAR-10: F1 9.25 (over seeds: 5.86 to 12.72) against 5.06 for baseline (a) with 200 audit examples per task. Margin +4.19 points (unrounded 4.194635923042007). Runs with a floor above test accuracy: 0 of 20. The same rule there: met.
- **Accuracy over all tasks with wall time per run next to it** (means over the 20 seeds; points and seconds):
  - Split-MNIST: frozen variant 92.13 in 9 s; baseline (a) 89.64 in 8 s; uncertified control 92.38 in 1 s.
  - Permuted-MNIST: frozen variant 94.86 in 170 s; baseline (a) 92.94 in 166 s; uncertified control 95.04 in 9 s.
  - Split CIFAR-10: frozen variant 24.06 in 25 s; baseline (a) 19.09 in 22 s; uncertified control 25.01 in 2 s.
- **Test accuracy on old tasks** (what the validity check compares the floors with; points):
  - Split-MNIST: frozen variant 91.30; baseline (a) 87.99; control 91.60.
  - Permuted-MNIST: frozen variant 94.72; baseline (a) 92.54; control 94.93.
  - Split CIFAR-10: frozen variant 12.38; baseline (a) 7.74; control 13.43.
- **Cost of certification** (control minus frozen variant, points; decides nothing):
  - Split-MNIST: +0.25 over all tasks, +0.29 over old tasks.
  - Permuted-MNIST: +0.19 over all tasks, +0.21 over old tasks.
  - Split CIFAR-10: +0.95 over all tasks, +1.05 over old tasks.
- **Baseline (a)'s own runs with a floor above test accuracy** (printed; the validity check is on the frozen variant): Split-MNIST 0 of 20, Permuted-MNIST 0 of 20, Split CIFAR-10 2 of 20.
- **Disjointness assertion:** on in every run; violations recorded in the 180 records: 0.
- **Image reuse in the frozen variant's held-out runs** (audit examples whose image was trained in another task, of those drawn): Split-MNIST 0 of 60,000; Permuted-MNIST 120,000 of 120,000; Split CIFAR-10 0 of 60,000.
- **Independent check** (`logs/20_check_heldout.py`, standard library only, its own Clopper-Pearson floor; output in `logs/20_check_heldout.txt`):
      records read: 180; git revisions in them: ['8a41e3a89d3d8cb0bca38629527e3316028de9c6']
      lock file sha256: 17440fad48547832ce739e6856f55ead44e14a8d1dad8fb76a4a655ce299093d
      problems: 0
      split: F1 variant 87.4988, F1 baseline (a) 80.0972, margin +7.401590 (seed-wise: min +4.36, max +10.97, SE 0.405, seeds with margin >= 3.0: 20 of 20); runs with a floor above test: variant 0, baseline (a) 0; margin >= 3.0: True; valid: True
      baseline (a) stored floors vs my recomputation, largest difference: 1.11e-16
      wall seconds per run, mean: variant 8.9, baseline (a) 7.9, control 1.1; total 358
      permuted: F1 variant 91.1902, F1 baseline (a) 80.4890, margin +10.701140 (seed-wise: min +8.66, max +13.95, SE 0.321, seeds with margin >= 3.0: 20 of 20); runs with a floor above test: variant 0, baseline (a) 0; margin >= 3.0: True; valid: True
      baseline (a) stored floors vs my recomputation, largest difference: 1.11e-16
      wall seconds per run, mean: variant 170.5, baseline (a) 165.6, control 9.1; total 6904
      split_cifar10: F1 variant 9.2503, F1 baseline (a) 5.0556, margin +4.194636 (seed-wise: min -1.80, max +11.20, SE 0.704, seeds with margin >= 3.0: 12 of 20); runs with a floor above test: variant 0, baseline (a) 2; margin >= 3.0: True; valid: True
      wall seconds per run, mean: variant 24.7, baseline (a) 21.8, control 1.7; total 964
      largest difference between my recomputation and summary_heldout.json: 2.13e-14
      claim 1 by my recomputation: holds; summary says holds = True, complete = True, provenance = [], missing = []
- **What the result is, and what it is not** (section 10 of the locked file, carried here):
  - The floors certify accuracy on the audit-pool (training-file) distribution, not the test file.
  - The comparison is with baseline (a), the project's own round-3 arm. Baseline (b), the prior-art
    method `lid`, is NOT REPRODUCED. It was not run on held-out seeds. No claim of beating it, or
    any method from outside this project, is made.
  - Permuted-MNIST reuses images. Every audit example of the frozen variant there is an image that
    another task trained on, in another pixel order (the count is above). Audit examples are
    disjoint from training as (task, image) pairs, not as images.
  - The audit pools and the test splits are those of the dev seeds. The 20 runs are not 20
    independent trials of the validity check.
  - Split CIFAR-10 is secondary and decides nothing either way. Accuracy there is low for every arm
    (the lines above; chance is 10.00), and the floors are low with it. Seed by seed, the margin
    there was at or above 3.0 on 12 of the 20 seeds, and the smallest was below zero (the
    independent check prints both). The locked rule compares the two means, and on the means the
    rule is met there.
  - Claim 2 was dropped before any held-out run (notes N17 and N19). It is not scored, and nothing
    is said about it.
  - The floors refer to the 1-bit system. The scale is small: three benchmarks, one architecture.
- **Tests after the lock.** The full suite was run after the held-out run had ended: 284 pass, 4
  fail. All four are round-4 tests, and each fails on a line that says no lock file exists or no
  held-out folder exists:
  `test_round4.py::test_round_4_does_not_ship_a_lock_file`;
  `test_round4.py::test_heldout_scoring_checks_the_records_against_the_lock_file_itself` (its last line);
  `test_round4_documents.py::test_the_draft_is_a_draft_and_nothing_is_locked`;
  `test_round4_documents.py::test_the_reason_for_dropping_claim_2_is_the_owners_word_for_word`.
  They were guards for the time before the lock. They are left failing and are reported to the
  owner. No test was changed.
- **Not changed:** `continual/PREREG_R4.md` (hash as in note N21, read again after the run);
  `PREREG_DRAFT.md`; `summarize_round4.py` (hash `f9044d0d`, read again after the run); the frozen
  code (hash `b61c07fd` in every record); both declarations; `heldout_commands.sh`; `lid.py`; every
  earlier result file; every test.
- **Out of date now, and left so until the owner says:** `REPORT.md` was written before the lock and
  still says "No held-out seed was run. Nothing is locked." Its builder checks that no held-out
  folder exists, so it was not run again. `SUMMARY.md` is the dev summary and is unchanged.
- **Not done:** nothing is merged. No held-out seed was used for anything but the one run above.

### N23. After the lock: the tests and the report are brought to the locked state (2026-12-09; not an attempt)

- **The owner's words, word for word:** "Update the four pre-lock tests and REPORT.md to the locked state in
  one commit after be03496. Do not modify PREREG_R4.md. In REPORT.md, add a note that the locked
  file's title line and opening paragraph still read as a draft, and that the status line and the
  SHA-256 are authoritative. Update the PR description with the held-out result. Do not merge."
- **The four tests of note N22.** Each said that no lock file exists or that no held-out folder exists.
  Each now says what is locked.
  1. `test_round4.py::test_round_4_does_not_ship_a_lock_file` is now
     `test_round_4_ships_the_lock_file_and_it_is_the_one_that_was_locked`. The lock file exists, is
     locked, and has the SHA-256 of note N21. The hash is typed into the test, so a lock file that
     changes fails a test and not only the scoring.
  2. `test_round4.py::test_heldout_scoring_checks_the_records_against_the_lock_file_itself`. Its last
     line said that no real lock file exists. It now says that the real lock file still has its hash
     when the test ends. The test edits and removes a made-up lock file of its fixture, as before. A
     new line stops it if that file were ever in the real one's folder.
  3. `test_round4_documents.py::test_the_draft_is_a_draft_and_nothing_is_locked` is now
     `test_the_draft_is_still_a_draft_and_the_lock_file_is_the_draft_with_its_status_line_changed`.
     The draft still says DRAFT. The lock file is locked, has the hash of note N21, and is the draft
     byte for byte but for the status line. The held-out folder holds 180 records and the scoring
     call's two files and nothing else. No `PREREG_S1.md` exists.
  4. `test_round4_documents.py::test_the_reason_for_dropping_claim_2_is_the_owners_word_for_word`. Its
     line "no held-out folder exists" stood for the owner's words "before any held-out run". It now
     checks that the locked file holds the owner's words and that every held-out record names that
     file's hash. So the words were fixed before any held-out record was written.
- **More changes in `test_round4_documents.py`, which follow from the new report.**
  `test_the_report_says_what_was_not_done` asked for the sentence "No held-out seed was run. Nothing
  is locked. Nothing is merged." That sentence is gone from the report, so the test is now
  `test_the_report_says_what_was_done_and_what_was_not`. Two tests were added.
  `test_the_report_gives_the_held_out_result_as_the_locked_rule_scores_it` compares the report's
  held-out section with `summary_heldout.json`, and that file with the scoring code run again on the
  committed records. `test_the_report_says_how_the_lock_file_reads_and_what_is_authoritative` checks
  the note the owner asked for against the lock file itself. The module's docstring and the docstring
  of the fixture `held_a` in `test_round4.py` were updated. No other test was touched.
- **`REPORT.md`, rebuilt by `logs/10_build_report.py`.**
  - New first section, "The held-out result": the lock, the run, the result as the locked rule scores
    it, the seed-by-seed figures (marked as descriptive), accuracy with wall time, the cost of
    certification, what the result is and is not, and the independent check. Its numbers are those
    of note N22, read from the same files.
  - **The note the owner asked for** is in that section, under "The lock": the locked file's title
    line and opening paragraph still read as a draft, and the status line and the SHA-256 are
    authoritative. The builder reads the title line, the status line and the opening paragraph from
    the lock file and stops if they are not as the note says.
  - The title no longer says "dev seeds only". The opening lines say that the preregistration is
    locked, that the held-out seeds were run once, the verdict, and that nothing is merged.
  - Sentences of the dev record that said the held-out run had not been done now point to the new
    section: two in part 1, one in part 2. One sentence of part 2 that said the draft still listed
    open points now says they were settled. "Before the preregistration is locked" is now "was
    locked". The limitation "Dev numbers only" is now "The numbers of this part are dev numbers".
    The opening of part 2 says that two of its sentences were brought up to date.
  - "Not done" no longer says that no held-out seed was run. It says that claim 2 was not scored on
    held-out, that baseline (b) was not run on held-out seeds, and that no run was repeated. The
    table of files names the lock file, the held-out folder and logs 19 and 20.
  - **No dev number changed.** The diff of the report has 141 added and 22 removed lines, and every
    removed line is one of the sentences above or a line of the header and the two closing sections.
- **The builder, `logs/10_build_report.py`.** Two functions were added. `heldout_section` builds the
  new section and stops if `summary_heldout.json` is not what the scoring code gives for the
  records, if the lock file is not the approved draft with its status line changed, if a record
  names another lock file or another revision, or if the records' revision is not a commit that
  changes one line of the lock file and nothing else. `check_owner_reason_after_lock` checks the
  facts of the owner's reason as `logs/14_build_prereg_draft.py` does, except its last line, "no
  held-out folder exists", which is replaced as in test 4 above. `logs/14_build_prereg_draft.py` was
  not changed and not run.
- **The scoring code was run again on the committed records**, by the builder and by one test, to
  compare its output with `summary_heldout.json`. It is the same code on the same files, it gives
  the same content, and it writes nothing. No held-out seed was run, and no run was repeated.
- **Not changed:** `continual/PREREG_R4.md` (SHA-256 as in note N21, read again after the rebuild);
  `PREREG_DRAFT.md`; `summarize_round4.py` (hash `f9044d0d`); the frozen code (hash `b61c07fd`);
  `heldout_commands.sh`; both declarations; `logs/14_build_prereg_draft.py`; `lid.py`; every result
  file; `SUMMARY.md` and `summary_round4.json`.
- **Tests.** The full suite was run after these changes: all 290 pass. That is the 288 of note N20 and
  the two tests added here. The four tests that failed in note N22 pass in their new form.
- **The PR description** is updated with the held-out result after this commit, from the report's own
  lines. The PR's title still ends in "(not run)". It was left as it is, because the owner asked for
  the description.
- **Not done:** nothing is merged.
