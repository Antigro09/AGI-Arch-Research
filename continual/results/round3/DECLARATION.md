# Round 3 declaration: certification cost curve

Written and committed before any round-3 code or result. Date written: 2026-12-08. Base
revision: `cd192e7` (harness files byte-identical to `b8d617d`). Dev seeds 0 to 4 only. Held-out seeds (100 and above) stay closed and
`PREREG_S1.md` is not created. This file is not edited after any round-3 result exists.

The certified-gate learner (S1a and its variants A to D) is closed as a failure in
`ROADMAP.md`. Round 3 does not reopen it. Nothing is gated, blended or reverted here: the
audit only measures.

## 1. Question

How tight does the certified floor get as audit memory grows, when audit data never touches
training? And what accuracy is given up by spending that memory on audit examples instead of
replay?

## 2. Words used here

- **Audit pool**: the 10% of each task's MNIST training data that `data.py` already holds
  back (`x_pool`). No arm in the harness trains on it.
- **Test set**: each task's MNIST test split (`x_test`), as in rounds 1 and 2. "Real
  accuracy" always means accuracy on the test set, on dev seeds.
- **Held-out seeds**: run seeds 100 and above. Never used here. They have nothing to do with
  the audit pool or the test set.
- **Old tasks**: at the end of the stream, every task except the last one (tasks 0 to T-2).
- **Point**: one percentage point of accuracy.

## 3. What is run

One new arm, in new files. `arms.py`, `gate.py`, `data.py`, `run_dev.py`, `summarize.py`, the
compute ledger and the memory accounting are not modified. The training loop is the unchanged
`run_dev.run_one`.

- **Learner**: the unchanged replay learner (`Replay` in `arms.py`, round-1 settings from
  `run_dev.DEFAULT_CFG`, nothing tuned) with a smaller buffer. With audit size `a` per task,
  total memory `M` and `T` tasks, the replay buffer holds `M - a*T` examples.
- **Audit set**: when task `j` finishes, `a` examples are drawn from task `j`'s audit pool,
  uniformly without replacement, and stored. The draw uses its own random generator, seeded
  from the run seed and the task number, so it does not disturb the learner's random stream.
  The draw is the first `a` entries of one random ordering of the pool, so for a given seed
  and task the smaller audit sets are subsets of the larger ones.
- **Measuring**: at the end of every task `t`, the current model is run on the audit set of
  every finished task `j <= t`, and the number correct is recorded. That is all the audit
  set is used for.
- **Model that is measured**: the learner's current weights, quantised to 12 bits and run
  with the exact integer inference of `gate.py`, as for the round-1 candidate. Test accuracy
  and audit counts use this same predictor.
- **Compute**: audit forward passes are charged to the round-1 ledger at 1 unit per example
  and reserved in advance, so every task stays inside the round-1 budget.

## 4. Disjointness (binding)

Audit examples are never used for training, replay, model selection or tuning.

- **Identity of an example**: the pair (task number, index of the MNIST training image). The
  indices are rebuilt in new code by repeating `data.py`'s split, and checked against the
  arrays `data.py` returns.
- **Assertion, enforced in code**. The run fails with an error if any of these happens:
  1. a training batch (new rows or replayed rows) contains an example that is in an audit
     set already drawn;
  2. an audit set is drawn that contains an example already used in any training batch;
  3. at the end of a task the replay buffer contains an audit example.
  Every gradient step in the arm goes through one function, and the check sits there.
- **No feedback path**: audit counts are written to the result file and read by nothing in
  the run. There is no gate, no checkpoint choice and no hyperparameter choice in round 3.
  A unit test checks that changing which audit examples are drawn leaves the trained weights
  bit-identical, and another shows the assertion firing on a deliberately leaky learner.
- **If the assertion fires in any run**: all runs stop, the event is reported, and no verdict
  is claimed. A result that breaks disjointness cannot satisfy the success rule.

Stated in advance, because it is a property of the harness and is not fixed here:

- On Permuted-MNIST every task is the same 60,000 images under a different pixel order, and
  `data.py` draws each task's audit pool independently. So the image behind an audit example
  of task `j` usually appears, in a different pixel order, in the training data of other
  tasks. The assertion above does not count that as a leak (the example is a different
  input and belongs to a different task). The number of audit examples for which it happens
  is reported for every run. On Split-MNIST each image belongs to one task, so it cannot
  happen there.
- The number of audit examples that have a pixel-identical twin with the same label in the
  same task's training data (a different MNIST index) is also reported.

## 5. Audit sizes, total memory, accounting

- **Audit sizes per task**: 10, 25, 50, 100, 200, 500.
- **Accounting**: audit memory counts against the same total budget `M` as replay, with
  round 1's rule: `a*T` examples for audit, `M - a*T` for replay, 785 bytes per example.
  Both parts are reported for every cell.
- **Total memory budgets**: 200, 500, 2000 (round 1's) and 10000. The last one exists only so
  that every audit size can be run on both benchmarks; it cannot satisfy the success rule.
- **A cell (a, M) is run only if at least one replay slot is left** (`a*T <= M - 1`), which
  is round 1's feasibility rule.

| Benchmark | T | M = 200 | M = 500 | M = 2000 | M = 10000 |
|---|---|---|---|---|---|
| Split-MNIST | 5 | 10, 25 | 10, 25, 50 | 10, 25, 50, 100, 200 | all six |
| Permuted-MNIST | 10 | 10 | 10, 25 | 10, 25, 50, 100 | all six |

That is 16 + 13 = 29 cells, 5 seeds each, 145 runs.

- **Replay at the same total memory**: for M = 200, 500, 2000 the committed round-1 `er` runs
  in `continual/results/dev/` are used. For M = 10000 the unchanged `er` arm is run through
  the unchanged `run_dev.py`, seeds 0 to 4, both benchmarks (10 new baseline runs), written
  under `continual/results/round3/`.

## 6. Bound

One-sided Clopper-Pearson lower bound, `clopper_pearson_lb` in `gate.py`, unchanged.

"At 95%" is read as: with probability at least 95% over the audit draws, **every floor in a
run holds at once**. This is how the repository's certificate is defined in `gate.py` (one
`delta` shared by every bound that is computed, the count declared before the run). A run
computes one floor per finished task at the end of every task, `N = T(T+1)/2` floors (15 on
Split-MNIST, 55 on Permuted-MNIST), so each floor uses `delta_each = 0.05 / N`. Nothing in
the run depends on the audit data, so no further correction for adaptive reuse is needed.

The floor of task `j` at the end of task `t` is
`clopper_pearson_lb(correct, a, delta_each)`.

## 7. Metrics

For one run:

- **Gap of old task j** = (test accuracy of the final model on task `j`) minus (floor of task
  `j` for the final model).
- **Mean gap of the run** = average of that over the old tasks.
- **Accuracy** = final test accuracy averaged over all tasks (the harness's `acc`).

For one cell (benchmark, a, M):

- **Mean gap** = mean over the 5 seeds of the run's mean gap. The per-task gaps (mean over
  seeds) are reported next to it.
- **Accuracy given up** = mean over seeds of (replay accuracy at total memory `M` minus the
  round-3 arm's accuracy), paired by seed.

## 8. Success rule (fixed now)

The owner's rule: at some audit size whose total memory is at most 2000, the mean gap is 5
points or less AND accuracy stays within 5 points of replay at the same total memory, on
both benchmarks. Otherwise it is a negative result, and it is reported as one.

Reading that decides the verdict:

- There is a cell (a, M) with M at most 2000, **the same a and the same M on both
  benchmarks**, such that on each benchmark the mean gap is at most 5.0 points and the paired
  mean of (arm minus replay at M) is at least -5.0 points.
- The cells that exist on both benchmarks with M at most 2000 are (10, 200), (10, 500),
  (25, 500), (10, 2000), (25, 2000), (50, 2000) and (100, 2000).
- Floors are per task, with the bound of section 6. Old tasks are those of section 2.
- Means are compared unrounded.

## 9. Other readings, reported with labels

Each is computed from the same committed runs. None can change the verdict of section 8.

- **A. Per-floor 95%**: each floor is its own 95% bound, `delta_each = 0.05`, no shared
  error budget. This is the most literal reading of "Clopper-Pearson at 95%".
- **B. Final model only**: the 95% is shared by the final model's T floors,
  `delta_each = 0.05 / T`.
- **C. Free pairing**: each benchmark may use its own audit size and its own total memory,
  each at most 2000.
- **D. All tasks**: the mean gap also includes the last task.
- **E. One floor for the average**: instead of one floor per task, a single Clopper-Pearson
  bound at 95% on the pooled audit examples of the old tasks, compared with the average test
  accuracy on the old tasks. With equal audit sizes this is a valid (conservative) floor for
  the average over old tasks, because a sum of independent 0/1 draws with different success
  rates is no more spread out than a binomial with the average rate (Hoeffding 1956, cited
  from memory). It certifies nothing about any single task.

The report states whether the rule would be met under A, B, C, D and E each on its own, under
A with C, and under E with C.

## 10. Feasibility arithmetic, done before any run (not a result)

The Clopper-Pearson floor depends only on the audit size, the number correct and
`delta_each`. So the gap a model can expect is arithmetic: for a model whose accuracy `p` is
the same on audit pool and test set, the expected gap is the average of `p - floor(k)` over
`k ~ Binomial(a, p)`. Computed with the unchanged `clopper_pearson_lb` (the script and its
full output are committed with the code, under `logs/`).

Largest audit size that leaves a replay slot within total memory 2000: 200 on Split-MNIST
(replay 1000) and 100 on Permuted-MNIST (replay 1000).

| Benchmark, audit size | Reading | Floor if every audit example is correct | Accuracy needed for an expected gap of 5 points or less |
|---|---|---|---|
| Split-MNIST, 200 | section 6 (`delta_each` = 0.05/15) | 97.2% | 96.8% |
| Split-MNIST, 200 | B (0.05/5) | 97.7% | 94.3% |
| Split-MNIST, 200 | A (0.05) | 98.5% | 82.6% |
| Split-MNIST, 100 | section 6 | 94.5% | not reachable below 100% |
| Split-MNIST, 100 | A | 97.0% | 95.5% |
| Permuted-MNIST, 100 | section 6 (`delta_each` = 0.05/55) | 93.2% | not reachable below 100% |
| Permuted-MNIST, 100 | B (0.05/10) | 94.8% | not reachable below 100% |
| Permuted-MNIST, 100 | A (0.05) | 97.0% | 95.5% |

For scale, round-1 replay with all 2000 examples in the replay buffer reached 90.07% on the
old tasks of Split-MNIST and 93.96% on the old tasks of Permuted-MNIST (mean of seeds 0 to
4, committed runs).

So before running anything: under the reading of section 8, and under reading B, the rule
looks out of reach on Permuted-MNIST whatever the learner does. Under reading A it would
need, on Permuted-MNIST, old-task accuracy above what replay reached with twice the replay
memory. The rule is the owner's and is not changed. The runs measure the curve; the verdict
comes from the runs.

## 11. What will be reported

For every cell: audit and replay parts of the memory, accuracy and accuracy given up (paired
mean and seed range), mean gap (mean and seed range) and per-task gaps, floors and test
accuracy, how the gap splits into (audit accuracy minus floor) and (test accuracy minus audit
accuracy), the number of floors above test accuracy, the disjointness counters (rows checked,
violations), the two counts of section 4, compute used against budget, and wall time. A table
and a plot of mean gap against audit size. The verdict of section 8, then the readings of
section 9 with their labels. Every number comes from a committed run, except section 10,
which is marked as arithmetic.

The environment has no plotting library and none is installed for this: the plot is an SVG
written by the summary script.

## 12. Procedure

1. Commit and push this file alone.
2. Write the arm, the runner, the summary script and the tests in new files. Tests cover the
   disjointness assertion (including a case where it fires), the equality of the learner
   with unchanged replay at the same buffer size, and the budget and memory accounting. Run
   all tests. If one fails, fix the new code only.
3. Smoke test: one cell on Split-MNIST, seed 0.
4. Full curve on Split-MNIST, then commit. New `er` baselines at M = 10000. Full curve on
   Permuted-MNIST, then commit.
5. Summary, plot and `REPORT.md`, then commit.

No hyperparameter is tuned. If something looks wrong in the harness it is logged in the
report, not fixed. Anything analysed that is not named in this file is labelled post hoc and
feeds no rule. No merge.
