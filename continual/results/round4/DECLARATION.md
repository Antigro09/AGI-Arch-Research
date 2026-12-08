# Round 4 declaration: raising the certified floor at matched memory

Written 2026-12-08 on branch `claude/project-thread-6cclqc` (PR 2), on top of `a3d2f0d`, before
any round-4 code and before any round-4 run. After the first round-4 result exists this file is
not edited. Methods may change between attempts. The metrics, the budget, the seeds, the
baselines, the rules and the held-out protocol below may not.

## 1. Goal

Make the certified floor on old tasks as high as possible at a total memory of 2000 examples
(1,570,000 bytes), on Split-MNIST and Permuted-MNIST, with audit data that never touches
training. Compare against (a) the best result of round 3 and (b) the closest prior art.

## 2. Words used here

- **Audit pool, test set, old tasks, point**: as in the round-3 declaration, section 2. The
  audit pool is the 10% of each task's training data that `data.py` holds back. Old tasks are
  tasks 0 to T-2 at the end of the stream. A point is one percentage point of accuracy.
- **Dev seeds**: run seeds 0 to 4. Everything in round 4 runs on these and nothing else.
- **Held-out seeds**: run seeds 100 to 119. Not run in round 4. They are not the audit pool
  and not the test set.
- **System**: everything between a raw 784-pixel input and a predicted class, including any
  fixed preprocessing a variant applies. Test accuracy and floors always refer to the same
  system.
- **Variant**: one fully specified method: learner, what is stored and in which format, audit
  examples per task, and the bound. The same variant, with the same audit size per task, is
  run on both benchmarks.

## 3. Two claims, kept apart

Each claim has its own metric and its own rule. A number for claim 2 is never reported as, or
compared with, a number for claim 1.

### Claim 1: per-task floor, shared 95%

- **Floors of a run**: one floor per finished task at the end of every task, as in round 3:
  `N = T(T+1)/2` floors, 15 on Split-MNIST and 55 on Permuted-MNIST.
- **Shared 95%**: with probability at least 95% over the audit draws, every one of the `N`
  floors holds at once. The 5% is split evenly, `delta_each = 0.05 / N`, as in round 3,
  section 6. A variant may not move error budget between floors or issue fewer floors.
- **F1 of a run**: the mean, over the old tasks, of the floor of the final system on that task.
- **F1 of a variant on a benchmark**: the mean of F1 over dev seeds 0 to 4.

### Claim 2: one bound on average old-task accuracy

- **F2 of a run**: a single number `L` such that, with probability at least 95% over the audit
  draws, the unweighted mean over the old tasks of the final system's true accuracy is at
  least `L`. One bound per run, with its own 5%. It says nothing about any single task.
- **F2 of a variant on a benchmark**: the mean of F2 over dev seeds 0 to 4.

A run that reports both claims makes two separate 95% statements. Both hold together with
probability at least 90%.

## 4. Fixed for the whole round

- **Benchmarks**: Split-MNIST (5 tasks, class-incremental) and Permuted-MNIST (10 tasks),
  from the unchanged `data.py`.
- **Total memory**: 2000 examples, counted in bytes: 2000 x 785 = 1,570,000. Everything a
  variant stores from one task to the next counts: replay examples, audit examples, labels,
  and any per-example extras such as stored outputs. A second copy of the weights or any
  per-parameter statistic would count at 4 bytes per number. The live weights are not
  counted, for any arm, as in the harness.
- **Compute**: the harness's unit budget per task (2 epochs, 3 units per trained example,
  1 per forward pass) binds every variant. Audit forward passes are charged, as in round 3.
- **Model and training settings**: MLP 784-400-400-10, Adam, learning rate 0.001, batch 128,
  as `run_dev.DEFAULT_CFG`. Not tuned.
- **Measured model**: the learner's current weights, 12-bit quantised, with the exact integer
  inference of `gate.py`, as in round 3.
- **Seeds**: dev seeds 0 to 4.

## 5. What counts as a certified floor

A number enters F1 or F2 only if all of these hold:

1. **Real held-out examples.** Audit examples are rows of the audit pool, drawn by a
   generator that does not depend on the learner. They may be stored in a compressed form.
2. **Disjoint from training.** No audit example is used for training, replay, model
   selection or tuning. The round-3 assertion stays on in every variant: the run fails if an
   audit example index appears in a training batch. If it ever fires, work stops and it is
   reported.
3. **Same system.** If audit examples are stored compressed, the certified system applies
   the same compression to every input, including test inputs. The floor is then a floor for
   that system, and test accuracy is measured on that system.
4. **Bound fixed before the run.** The bound, the error split and the order in which audit
   examples are read are fixed in code before the run and do not depend on audit outcomes.
5. **Nothing reads the audit outcomes.** If any part of training looks at audit outcomes, the
   bound must account for it, and the log entry must say how.
6. **Validity is argued and tested.** The log entry of an attempt that uses a new bound names
   the theorem it rests on. The test suite checks the bound's coverage by simulation or exact
   enumeration. A bound whose validity cannot be shown is dropped whatever its numbers.

Bounds that may be used for claim 2, given equal audit sizes per task: the Chernoff-Hoeffding
bound on the pooled mean; bounds for independent, identically distributed values in [0, 1]
applied to the per-index average over old tasks; and the pooled Clopper-Pearson bound of
round 3's reading E. Round 3 cited the result behind the last one from memory. Before a
variant uses it for claim 2, the citation is checked against a source and the check is logged.

## 6. Baselines

### (a) Round-3 best

The round-3 arm (`r3_audit`: unchanged replay plus audit sets that are only measured) at
total memory 2000, at the audit size that is best for the claim on that benchmark. Values
come from the committed round-3 result files:

| Claim | Split-MNIST | Permuted-MNIST |
|---|---|---|
| 1 (F1, per-task floors, shared 95%) | 81.34 (200 audit examples per task) | 80.79 (100 per task) |
| 2 (F2, round 3's reading E) | 87.54 (50 per task) | 91.23 (50 per task) |

### (b) Closest prior art: `lid`

"Provably Safe Model Updates" (Elmecker-Plakolm, Fasterling, Sosnin, Tsay, Wicker; arXiv
2512.01899). Its code is not public. `arms.py` has a stub for it. By the owner's instruction
the stub is finished from the paper's text and committed before any comparison. `arms.py`
changes in that one class only.

- **Taken from the paper as stated**: a box in parameter space with a lower and an upper
  bound per parameter; interval bound propagation with the paper's product rule; worst-case
  logits; the soft-accuracy constraint; primal-dual optimisation with primal rate 0.33, dual
  rate 0.01, batch 400, 200 iterations, a box saved every 20 iterations; projection by
  clamping; intersection of boxes across tasks (the paper's Algorithm 1); the buffer variant
  (Algorithm 2) with 200 samples per earlier task, target accuracy 0.65 and at most 7 buffer
  calls (class-incremental) or 3 (domain-incremental).
- **Kept from the harness, because every arm shares them**: the model and training settings of
  section 4. The paper used a small convolutional network, batch 64, 5 epochs and weight
  decay.
- **Not used**: the paper's look-ahead, which needs data of future tasks.
- **Not stated in the paper, chosen in the stub commit before any `lid` result**: the size
  objective, the initial box, the parametrisation, which saved box is used, and the minimum
  accuracy in the constraint. Each choice is listed in the stub's notes.
- **Its floors**: the paper reports a worst-case accuracy over the box and gives Hoeffding
  bounds for held-out data. Here the worst-case accuracy over the box is counted on held-out
  pool examples that were neither trained on nor used to compute the box, and a finite-sample
  bound is subtracted. Without a buffer, each task's box gives one floor that holds for every
  later model, so the 5% is shared by T floors. With a buffer, floors are computed at the end
  of every task on stored held-out examples, and the 5% is shared by `T(T+1)/2` floors.
- **Configurations**: minimum accuracy 0.65, 0.80 or 0.90, each without a buffer and with a
  buffer of 2000 examples: six configurations per benchmark.

The baseline is treated generously, so that beating it means something:

- Its value on a benchmark, for a claim, is the best of the six configurations.
- Each floor is the better of the paper's Hoeffding bound and Clopper-Pearson on the same
  counts.
- The box costs 2 numbers per parameter (3.8 MB, more than the whole memory budget). It is
  reported and not counted.
- Computing a box costs more units than a task's whole budget. `lid` trains with the full
  budget and the box is charged on top. Its units and wall time are reported.

If `lid` cannot be made to work in this harness, that is reported as such and its measured
floors stand.

## 7. Rules, fixed now

- **Rule 1 (claim 1)**: a variant meets it if, on each benchmark, its F1 is at least 3.0
  points above the F1 of baseline (a) and at least 3.0 points above the F1 of baseline (b).
- **Rule 2 (claim 2)**: the same with F2.
- Means are compared unrounded. Both benchmarks must pass, with the same variant.
- From (a) alone, rule 1 needs F1 of at least 84.34 on Split-MNIST and 83.79 on
  Permuted-MNIST, and rule 2 needs F2 of at least 90.54 and 94.23. The bars rise if `lid`
  turns out higher than (a).

## 8. Attempts, the log, stopping

- **Attempt**: one variant run on dev seeds 0 to 4 on both benchmarks. An attempt that changes
  only the bound may be scored from the stored audit outcomes of a committed run with the
  same learner, because runs are deterministic. The entry says so.
- **`LOG.md`**: one entry per attempt, numbered in order: the idea, the commit, F1 and F2 on
  both benchmarks next to both baselines, test accuracy, wall seconds per run, and keep or
  drop with the reason. Failed attempts are logged. No entry is deleted or rewritten. A
  correction is a new dated line under the entry. Baseline runs and reruns after a bug fix
  are logged too and are not attempts.
- **Keep or drop**: an attempt is kept as the base for later ones if it raises F1 on both
  benchmarks over the current base and meets section 5. Otherwise it is dropped. The best
  variant for claim 2 is tracked the same way with F2, separately.
- **Order of ideas**, roughly: sharing strength across tasks, tighter bounds, compressed
  audit storage, a learner that forgets less.
- **Stopping**: stop after 15 attempts, or as soon as one variant meets rule 1, whichever
  comes first. Rule 2 is evaluated for every attempt and reported, but meeting rule 2 alone
  does not stop the round.
- **At the stop**: freeze the variant that met rule 1. If none did, freeze the one with the
  largest worst-case margin (over the two benchmarks and the two baselines) on F1. Report
  rule 2 for the frozen variant, and name the best variant for claim 2 if it is a different
  one. Write the preregistration draft. Stop. No held-out run.

Dev numbers of a variant chosen among several attempts are optimistic, because the same five
seeds and the same audit draws chose it. That is what the held-out run is for.

## 9. Wall time

The harness does not charge test-set inference to the ledger, for any arm. The ledger counts
examples, so charging it would add the same units to every arm and would not show that exact
integer inference is slower per example. So the ledger is left as it is, and **wall seconds
per run are reported next to every accuracy and every floor**, for variants and baselines.

## 10. Final held-out protocol (not run in round 4)

Fixed now, run only after the owner approves and locks it:

1. The frozen variant, baseline (a) at its dev-best audit size for each claim, and baseline
   (b) at its dev-best configuration for each claim, each on seeds 100 to 119 (20 seeds), on
   both benchmarks, at total memory 2000. Once each. No reruns, no re-scoring.
2. The code revision, the configurations and the hashes of this file and of the locked
   preregistration are recorded in every result file.
3. **Claim 1 holds on held-out** if rule 1 holds with means over the 20 seeds. **Claim 2
   holds on held-out** if rule 2 does. Each is reported on its own.
4. **Validity check**: per benchmark, count the runs in which a floor of the final system on
   an old task is above that task's test accuracy (claim 1), and the runs in which F2 is
   above the mean test accuracy on old tasks (claim 2). More than 3 such runs out of 20 on a
   benchmark means the certificate failed there and the claim is reported as failed.
5. A miss is reported as a miss. The frozen variant is not changed afterwards.
6. The runner refuses seeds of 100 and above unless a lock file with `STATUS: LOCKED` exists.
   Round 4 writes a draft only (`results/round4/PREREG_DRAFT.md`) and never the lock file.

## 11. Limitations, stated in advance

- **Permuted-MNIST reuses images.** `data.py` uses the same MNIST training images in every
  task under different pixel orders. An audit example of one task is therefore the same
  image, differently permuted, as a training example of the other tasks. Audit examples are
  disjoint from training data as (task, image) pairs, not as images. The count is reported
  per run. `data.py` is not changed.
- **Floors refer to the audit pool's distribution**, which is MNIST training data. Real
  accuracy is measured on the MNIST test split.
- **Small scale**: two MNIST benchmarks, one architecture, five dev seeds.
- **The prior-art baseline is a reimplementation** from the paper's text, in a different
  architecture and budget from the paper's. Its interval arithmetic runs in floating point
  and is not machine-checked.

## 12. Readings chosen where the instructions left a choice

1. **Stopping follows claim 1.** The instructions give one stopping rule on "the shared-95%
   certified floor" and ask for two claims with their own rules. The stop is tied to rule 1.
   Rule 2 is reported for every attempt.
2. **The error split is part of the metric.** Giving the final floors a larger share of the
   5% would raise F1 without knowing anything more, so the even split of round 3 is fixed.
3. **"Round-3 best" is the best audit size per benchmark and per claim**, at total memory
   2000, which is the strongest version of that baseline.
4. **Wall time is reported instead of changing the ledger** (section 9).
5. **The preregistration is a draft** in the round-4 folder. The owner locks it.
6. **`arms.py` changes in the `lid` class only**, because the owner asked for that stub to be
   finished. Every other harness file stays as it is.

## 13. Procedure

1. Commit and push this file alone.
2. Finish the `lid` stub with tests and notes. Commit.
3. Write the round-4 runner, bounds, summary script and tests in new files. Commit.
4. Run `lid` on dev seeds. Commit results and the first log entries.
5. Attempts, one commit and one log entry each, until the stop of section 8.
6. Freeze, write `PREREG_DRAFT.md` and `REPORT.md`, commit, push. No merge.
