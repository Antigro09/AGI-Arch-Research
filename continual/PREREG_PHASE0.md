# Phase 0 preregistration: the round-4 claim under an image-level audit split

STATUS: LOCKED

Written 2026-12-10, before any phase-0 run. Nothing below may change after the lock. A miss is
reported as a miss. No rerun, no re-scoring with another bound, no change to the frozen
variant, and no added claim afterwards.

## 1. Why phase 0

Round 4's claim 1 held on held-out seeds 100 to 119 (lock `8a41e3a`, result `be03496`):
F1 margin over baseline (a) +7.40 points on Split-MNIST and +10.70 on Permuted-MNIST, validity
check passed on both. A review found two holes in the 95% guarantee behind the floors:

1. **Permuted-MNIST reuses images.** Each task held back its own random 10% of the 60,000
   training images, so every audit image of one task was a training image of the other tasks,
   under another pixel order (`PREREG_R4.md`, section 10: 30,000 of 30,000 audit examples in
   the dev runs). The audit sample was then not independent of the model, and the condition
   the Clopper-Pearson guarantee needs (`PHASE0_GUARANTEE.md`, (C1)) did not hold there.
2. **Audit data must stay out of design decisions.** Every round drew its audit sets from the
   same pools of `data.py`, on dev and on held-out seeds, and the frozen variant was chosen
   among attempts scored on those pools.

Phase 0 reruns the frozen round-4 claim with both holes closed. It tests nothing new about
the method, and nothing is tuned.

## 2. What is tested

**Claim P0.** Under the image-level split of section 3, on seeds 200 to 219, the frozen
round-4 variant's F1 is at least 3.0 points above baseline (a)'s F1 on Split-MNIST **and** on
Permuted-MNIST, and the validity check passes on both. F1 and the validity check are round 4's
(`PREREG_R4.md`, sections 1 and 5): F1 is the mean over old tasks of the final system's floors,
each floor Clopper-Pearson at 0.05 / N, N = T(T+1)/2 (15 and 55). Means over the 20 seeds,
unrounded; a margin of exactly 3.0 meets the rule. The validity check fails on a benchmark if
more than 3 of 20 runs have a final old-task floor above that task's measured test accuracy.

The floors certify accuracy on the training-file distribution of each task, not on the test
file (`PHASE0_GUARANTEE.md`, section 5, (A1)).

Split CIFAR-10 is not run in phase 0.

## 3. The image-level split (`data_phase0.py`)

- **Old pools excluded.** Every MNIST training-file image that was in a pool of `data.py`, on
  Split-MNIST or on any task of Permuted-MNIST, is excluded from every phase-0 audit pool:
  41,268 images. 18,732 images were in no such pool. All earlier audit, certificate and pool
  use of MNIST in this project drew from those pools.
- **Split-MNIST.** Task t (classes 2t, 2t+1): pool = a random 10% of the task's images (1,266,
  1,209, 1,126, 1,218, 1,180), drawn only from never-pooled images with the generator
  `[20261210, 1, t]`. Training = the task's other images (11,399, 10,880, 10,137, 10,965,
  10,620: the same sizes as in `data.py`).
- **Permuted-MNIST.** H = 6,000 never-pooled images, drawn with the generator `[20261210, 2]`.
  Training = the other 54,000 images, the same for every task, each task under its `data.py`
  pixel order. For run seed s, H is cut into 10 disjoint chunks of 600 in the order
  `default_rng([5, s]).permutation(6000)`; task t's pool is chunk t under task t's pixel order.
  So within a run no image is in two tasks' audit sets, and no task trains on any image of H.
- **Audit draw.** Unchanged: the arm's `audit_order(seed, t, pool size)`, first a per task.
- **Verification sets.** For each run and task j: the images of j's eligible hold-out (its pool
  on Split-MNIST, H on Permuted-MNIST) that are not in j's audit set. Never trained on in any
  task, never audited for j. Measured only.
- **Checks.** `check_split` (every build): no eligible hold-out image is a training image of any
  task, and none was in a pool of `data.py`. In every run (`arms_phase0.ImageLevel`): an
  image-level `AuditLeakError` if any training batch (new or replayed rows), the replay buffer
  or an audit draw would put an audit image in training, if an image is drawn into two audit
  sets, or if a verification image was trained on. Round 3's (task, image) assertion stays on.

## 4. Arms (all at total memory 2000 examples, 1,570,000 bytes)

| Arm | What | Audit per task |
|---|---|---|
| variant | round 4's frozen `b1_a600_r99_charged`, unchanged | 600 |
| baseline (a) | round 3's arm, unchanged | 200 (Split-MNIST), 100 (Permuted-MNIST) |
| control | round 4's uncertified 1-bit replay control, unchanged in training, measured with the same 12-bit exact-integer inference as the audited arms (**matched inference**) | none |

Round 4's control predicted with the float forward pass, so its "cost of certification" mixed
the cost of the audit memory with the cost of integer inference. Here both are measured through
the same integer path; the float accuracy of the same final weights is recorded as a diagnostic.
The learners, budgets, settings and code of round 4 are unchanged (section 9).

## 5. Rule

Claim P0 holds if, on both Split-MNIST and Permuted-MNIST, the margin is at least 3.0 points and
the validity check passes. Otherwise it does not hold, and the report says on which benchmark
and by which part of the rule it failed.

**No verdict** if any of the 120 runs is missing, ended with an error or a disjointness
violation, is a smoke run, carries a code hash other than the one in section 9, carries a
preregistration hash other than the lock file's at scoring time, was over a budget, or reports a
nonzero count of: eligible hold-out images in training of any task, eligible hold-out images in
a `data.py` pool, audit examples whose image was trained in another task, audit images trained
in any task. A run that wrote an error record is not run again.

## 6. Declared analyses that are reported and decide nothing

All from the recorded runs, computed by `summarize_phase0.py`:

1. **Audit-distribution check.** Per benchmark: runs in which a final old-task floor is above
   the same task's verification accuracy; runs in which any of the run's N floors is above
   verification accuracy at its own time point; the largest final floor minus verification
   accuracy. For both audited arms. This compares floors with an independent sample of the
   distribution they certify, instead of the test file. Verification accuracy is itself a
   finite-sample estimate (about 500 to 1,100 images per task on Split-MNIST, 5,400 to 5,900 on
   Permuted-MNIST).
2. **Nested audit sizes.** The variant's floors recomputed from the first 100, 200 and 600 of
   its recorded per-example outcomes per task, in stored order (a uniformly random subset of
   each size, nested). Same models: this isolates the statistical effect of audit size and does
   not give back the memory a smaller audit set would free. Reported: F1, margin over baseline
   (a), validity counts against test and verification accuracy.
3. **Selection-adjusted floors** (`PHASE0_GUARANTEE.md`, proposition 2). Both arms' floors at
   0.05 / (N K) for K = 6 (round 4's design attempts) and K = 100. Reported: F1, margin, whether
   it is at least 3.0, validity count.
4. **Matched-inference cost of certification.** Control minus variant accuracy (integer
   inference), over all tasks and over old tasks, mean and standard error over seeds; the float
   accuracies of both as a diagnostic.
5. **Change from round 4.** The phase-0 margins next to round 4's held-out margins (+7.40,
   +10.70). The two use different splits and seeds; the difference is not a test.
6. Per run: image-level facts, including audit images with a pixel-identical image of the same
   label among the training images (reported; under (A1) such twins are legitimate draws).

## 7. Seeds, commands, environment

- Seeds 200 to 219, each run once per arm and benchmark: 120 runs. No dev seeds; nothing tuned.
- Commands: `continual/results/phase0/commands.sh` (six runner calls at a time, 3 threads each,
  then one scoring call). Results in `continual/results/phase0/`.
- CPU only, as round 4. The frozen variant's numbers were produced with float32 training on
  CPU; running it on the MPS GPU would change the training arithmetic, and these networks are
  small (batch 128, 400 hidden units). Environment: Python 3.12.14, torch 2.15.0, arm64.

## 8. What was run before this lock

- Unit tests on synthetic data and on MNIST indices (`tests/test_phase0.py`, 10 passed). The
  MNIST test checks only image indices; it evaluates no model.
- One smoke run per arm and benchmark (seed 900, 5% of one epoch of compute) to check the code
  path end to end, into a scratch directory outside the repository. Only completion, wall time
  and image-level index counts were looked at; no accuracy, floor or audit count was printed or
  read. The output was then deleted.
- The scoring script was run on synthetic records only.
- No phase-0 audit image has had an outcome recorded that anyone has read.

## 9. Code that is fixed

- Branch `claude/project-thread-g15dqr`, from `c62765e`.
- `code_sha256` recorded in every result (`run_phase0.CODE_FILES`: `arms.py`, `gate.py`,
  `data.py`, `run_dev.py`, `lid.py`, `arms_round3.py`, `run_round3.py`, `arms_round4.py`,
  `bounds_round4.py`, `data_phase0.py`, `arms_phase0.py`, `run_phase0.py`):
  `90b81dc56ba9cb1eba5bea3fe5421d4c8940e862189907dd413db9c5eea120f6`.
- `summarize_phase0.py`, SHA-256 `2afb6a7195edb872c65c862c30170208a63f8a49d69feeaba1e7092ba3c8bfd8`.
- `results/phase0/commands.sh`, SHA-256 `1b051d1fa7428c8543f9d93dd841c1ae33d44bbdd3197666bdc8f1d718f044a3`.
- `PHASE0_GUARANTEE.md`, SHA-256 `2debdf605a818c42ba98c854f73b71cd7a676417a4d6dcc79d6dc76880b7c92d`.
- The round-4 frozen files are byte for byte those of the round-4 lock.

## 10. Limitations to carry into any report

- The guarantee rests on (A1): the MNIST training file is an independent sample from one
  distribution. That cannot be checked here. The floors are not statements about the test file.
- The phase-0 audit images were training images in earlier dev runs, so the round-4 design
  depends on their content through training. Proposition 2 covers selection among the six
  recorded round-4 attempts (K = 6); it does not cover every unrecorded choice of earlier rounds.
- Within a benchmark the 20 runs share one set of held-back images, and all runs share the test
  file. The validity counts are not counts of independent trials.
- Permuted-MNIST now trains every task on the same 54,000 images (round 4: a different 90% per
  task). The benchmark is slightly different from round 4's; the method is not.
- Baseline (a) is the project's own round-3 arm. No method from outside the project is compared.
- Split CIFAR-10 is not rerun.
- Locked by Claude under the owner's phase-0 plan (relayed by the project coordinator on
  2026-12-10), not by the owner in person. The owner had not reviewed this file before the lock.
