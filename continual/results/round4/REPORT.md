# Round 4 report: certified continual learning

Round 4 follows `DECLARATION.md` (commit `4aac2ba`) and `DECLARATION_ADDENDUM_1.md` (commit `ea6da96`).
Each was committed before the runs it covers. Floors and accuracies are means over seeds, in points:
the 20 held-out seeds in the section on the held-out result, dev seeds 0 to 4 everywhere else. Every
number is built from committed result files by `logs/10_build_report.py`.
**The preregistration is locked. The held-out seeds were run once. Claim 1 holds on held-out. Nothing is merged.**

The report starts with the held-out result. Then come the checks made before locking and the
owner's decision of 2026-12-09. Then it has two parts, which are the dev record as it stood before
the lock. Part 1 is where things stand after addendum 1. Part 2 is round 4 up to attempt 5, as it
was reported before the addendum.

Terms used below:

- **Floor**: a number the system's accuracy on a task stays above, with a stated probability.
- **Audit example**: a held-out example of a task that is never trained on and only counted.
- **F1** (claim 1): the mean, over old tasks, of the final system's per-task floors. All floors of a
  run hold at once with probability at least 95%.
- **F2** (claim 2): one 95% lower bound on the average accuracy over old tasks. It is not a per-task
  floor. The two claims are never merged.
- **Baseline (a)**: the round-3 arm at its best audit size on dev.
- **Baseline (b)**: the prior-art method `lid` (arXiv 2512.01899), reimplemented here.
- **Rule**: a claim's metric must be at least 3.00 points above the baseline on every benchmark.
- **Control**: the same replay learner on the same inputs with no certification at all.
- **Charged**: counted against the memory budget of 2000 examples in bytes.

# The held-out result (2026-12-09)

This section was added after the lock and the held-out run. Full record: `LOG.md`, notes N21 and
N22. Everything after this section is the dev record as it stood before the lock. Its numbers are
unchanged. A few sentences in it said that the held-out run had not been done; they now point here.

## The lock

- **Lock file:** `continual/PREREG_R4.md`. It is `PREREG_DRAFT.md` as the owner approved it, with one
  line changed: `STATUS: DRAFT` became `STATUS: LOCKED`. That change is a commit of its own, the lock
  commit `8a41e3a89d3d8cb0bca38629527e3316028de9c6`.
- **SHA-256 of the lock file:** `17440fad48547832ce739e6856f55ead44e14a8d1dad8fb76a4a655ce299093d`.
- **How the lock file reads.** The locked file's title line and opening paragraph still read as a draft.
  The title line is "Round 4 preregistration (DRAFT, not locked)". The opening paragraph says that the file is a
  draft and that nothing in it has been run on held-out seeds. They were left as they were: the
  owner asked that the lock change the status line alone, and that nothing in the file change after
  the lock. **The status line and the SHA-256 are authoritative.** The status line is `STATUS: LOCKED`,
  and the runner reads that line and nothing else. Every held-out record stores the SHA-256, and the
  scoring gives no verdict if the file no longer has it.
- `PREREG_DRAFT.md` is unchanged and still says `STATUS: DRAFT`.

## The run

- `heldout_commands.sh` was run once, as written, at the lock commit: seeds 100 to 119, 9 runner calls
  and one scoring call.
- It started at 2026-12-09 20:49:16 UTC and ended at 2026-12-09 23:07:02 UTC, 2 h 18 min, with exit code 0
  (`logs/19_heldout_run.log`).
- It wrote 180 result files. None is an error record. The disjointness assertion was on in every run
  and recorded 0 violations. No run is over a budget.
- Every record stores the lock commit, the frozen code hash `b61c07fd` and the lock file's SHA-256.
- No run was repeated. The result was not scored with another bound or another rule.

## Result, as the locked rule scores it

The rule (section 5 of the lock file): claim 1 holds on held-out if F1 of the frozen variant is at
least 3.0 points above F1 of baseline (a) on Split-MNIST and on Permuted-MNIST, and the validity check
passes on both. The validity check counts the runs in which a floor of the final system on an old
task is above that task's measured test accuracy. More than 3 such runs of 20 on a benchmark fail it.
Means are over the 20 seeds and are compared unrounded.

| Benchmark | F1, frozen variant (seed range) | F1, baseline (a) (audit per task) | Margin | Margin, unrounded | Needed | Runs with a floor above test accuracy | Allowed | On this benchmark |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 87.50 (85.96 to 89.20) | 80.10 (200) | +7.40 | 7.401590338163144 | 3.0 | 0 of 20 | 3 of 20 | margin met, check passed |
| Permuted-MNIST | 91.19 (89.45 to 91.87) | 80.49 (100) | +10.70 | 10.701139595909925 | 3.0 | 0 of 20 | 3 of 20 | margin met, check passed |
| Split CIFAR-10 (secondary) | 9.25 (5.86 to 12.72) | 5.06 (200) | +4.19 | 4.194635923042007 | 3.0 | 0 of 20 | 3 of 20 | margin met, check passed |

- Margin of at least 3.0 points on Split-MNIST and Permuted-MNIST: **yes**.
- Validity check on both: **passed**.
- **Claim 1 holds on held-out.** Split-MNIST and Permuted-MNIST decide it.
- **Split CIFAR-10 is secondary and decides nothing.** The same rule there is met: margin +4.19,
  0 of 20 runs with a floor above test accuracy.
- Baseline (a)'s own runs with a floor above test accuracy: Split-MNIST 0 of 20, Permuted-MNIST 0 of 20, Split CIFAR-10 2 of 20.
  They are printed. The validity check is on the frozen variant, whose certificate is the claim.

## Seed by seed (descriptive)

The locked rule compares the two means and nothing else. The figures below only describe the
20 seeds. The margin of a seed is the variant's F1 minus baseline (a)'s F1 on that seed.

| Benchmark | Mean margin | Standard error | Smallest | Largest | Seeds at or above 3.0 | Margin on dev (seeds 0 to 4), for comparison |
|---|---|---|---|---|---|---|
| Split-MNIST | +7.40 | 0.40 | +4.36 | +10.97 | 20 of 20 | +6.24 |
| Permuted-MNIST | +10.70 | 0.32 | +8.66 | +13.95 | 20 of 20 | +10.45 |
| Split CIFAR-10 | +4.19 | 0.70 | -1.80 | +11.20 | 12 of 20 | +6.21 |

## Accuracy, wall time and the cost of certification

Accuracy is in points. Wall seconds are per run, means over the 20 seeds, and cover training, audits
and test-set inference. The cost of certification is the control's accuracy minus the variant's. It
decides nothing.

| Benchmark | Frozen variant: accuracy, all tasks / wall s | Baseline (a): accuracy, all tasks / wall s | Control: accuracy, all tasks / wall s | Test accuracy, old tasks: variant / (a) / control | Cost: all tasks / old tasks |
|---|---|---|---|---|---|
| Split-MNIST | 92.13 / 9 | 89.64 / 8 | 92.38 / 1 | 91.30 / 87.99 / 91.60 | +0.25 / +0.29 |
| Permuted-MNIST | 94.86 / 170 | 92.94 / 166 | 95.04 / 9 | 94.72 / 92.54 / 94.93 | +0.19 / +0.21 |
| Split CIFAR-10 | 24.06 / 25 | 19.09 / 22 | 25.01 / 2 | 12.38 / 7.74 / 13.43 | +0.95 / +1.05 |

The control is uncertified 1-bit replay. It certifies nothing and is not a baseline in the rule.

## What the result is, and what it is not

- **Floors certify accuracy on the audit-pool (training-file) distribution, not the test file.** The
  audit pool is held back from the training file. The validity check compares each floor with
  measured test accuracy: that is a check across the two distributions, not what a floor certifies.
- **The comparison is with baseline (a), the project's own round-3 arm.** Baseline (b), the prior-art
  method `lid`, is NOT REPRODUCED (part 1, section D). It was not run on held-out seeds. No claim of
  beating it is made, and the variant is compared with no method from outside this project.
- **Permuted-MNIST reuses images.** 120,000 of 120,000 audit examples of the frozen variant's held-out
  runs there are images that another task trained on under a different pixel order. Audit examples
  are disjoint from training as (task, image) pairs, not as images. On Split-MNIST and Split
  CIFAR-10 the count is 0.
- **The audit pools and the test sets are those of the dev seeds.** A held-out seed draws new audit
  examples from the same pools and trains with new randomness. So the 20 runs are not 20 independent
  trials of the validity check.
- **On Split CIFAR-10 accuracy is low for every arm** (chance is 10.00), and the floors are low with it.
  Seed by seed, the margin there is at or above 3.0 on 12 of 20 seeds. It is secondary.
- **The floors refer to the 1-bit system**, not to a model on raw inputs.
- **The memory count leaves out optimiser state** and the lookup tables of the disjointness check, for
  every arm.
- **`lid.py` has an empty-box weakness, and it is not patched** (part 1, limitations).
- **Small scale**: three benchmarks, one architecture.

## Independent check

`logs/20_check_heldout.py` uses the standard library only and none of the round-4 code. It read all
180 records, checked what each one stores, and recomputed F1, the margins and the validity counts with
its own Clopper-Pearson floor. It found 0 problems. Its numbers differ from `summary_heldout.json`
by at most 2.13e-14. Output: `logs/20_check_heldout.txt`.

# Before locking: the checks and the owner's decision (2026-12-09)

In one dev run, Split CIFAR-10 seed 4, the claim-2 bound of the frozen variant was above the measured
old-task test accuracy: 12.45 against 12.44, a difference of 0.008 points. The owner asked
for a coverage test of the bound code and a comparison of audit and test data before locking. Both
scripts were committed before their runs (`05228d6`). Full record: `LOG.md`, note N16.

1. **The bound code passes a brute-force coverage test** (`logs/17_bound_coverage.txt`). Audit outcomes were
   simulated from known accuracies and put through the harness's own bound functions, in 196 settings.
   A miss is a bound above the truth, and at most 5% of runs may miss. The largest observed share of misses
   was 4.53% for claim 1 (any floor of a run) and 4.95% for claim 2. 196 of 196 settings pass the rule fixed before the run.
2. **The dev run is what chance gives.** Its audit accuracy was 1.15 points above its test accuracy,
   1.51 standard errors of that difference. Test accuracy is measured on a finite test set, so a correct
   bound can be above it. In the simulation this happens to the claim-2 bound in 6.4% of runs with
   CIFAR-like accuracies, so at least once in five runs with a chance of 28%.
3. **Audit pool against test set** (`logs/18_audit_vs_test.txt`). By the rule fixed before the run, a
   difference in distribution is detected on Split-MNIST; detected on Permuted-MNIST; not detected on Split CIFAR-10.
   On the MNIST benchmarks a classifier tells pool rows from test rows with 52.2% and 52.0% accuracy on 1-bit inputs,
   where 50% is chance. A reference model is not more accurate on the pool than on the test set on any
   benchmark: the gaps are -0.22 points on Split-MNIST, -0.03 points on Permuted-MNIST, -0.46 points on Split CIFAR-10, all within noise.

**The owner's decision, made before any held-out run:**

- **Only claim 1 is preregistered.** The reason, in the owner's words (`LOG.md`, note N19):
  "Claim 2 was dropped after inspecting dev results (seeds 0-4), before any held-out run: its rule
  was not met on either deciding benchmark (+2.55 and +2.93 vs 3.00 required). The claim-2 bound
  itself passed the coverage test; the drop reflects insufficient margin, not a defect. This
  decision was informed by dev data and is disclosed as such."
  The two numbers are F2 minus baseline (a) on Split-MNIST and on Permuted-MNIST, in points.
  The held-out scoring now computes nothing for claim 2.
- **Split-MNIST and Permuted-MNIST decide claim 1.** Split CIFAR-10 is reported as secondary.
- **`lid.py` is not patched.** Its empty-box weakness and the non-reproduced baseline (b) are listed as
  limitations.

Everything below is the dev record, with both claims, as it was measured. It is kept unchanged.

# Part 1. Where things stand after addendum 1

## Summary

The owner asked for four things before the preregistration was locked. All four were declared in
the addendum before any of their runs.

1. **Memory is now charged in full, and the frozen variant is attempt 6.** It is attempt 5's variant
   (1-bit inputs, 600 audit examples per task, 1-bit replay rows) with the id of every stored example,
   the outcome log and the counts charged to the same budget. That costs replay rows:
   12,231 instead of 12,858 on Split-MNIST and 9,201 instead of 9,858 on Permuted-MNIST.
   Rule 1 against baseline (a) on dev, margin in points: Split-MNIST +6.24 (met); Permuted-MNIST +10.45 (met); Split CIFAR-10 +6.21 (met).
   Rule 2 against baseline (a) on dev, margin in points: Split-MNIST +2.55 (not met); Permuted-MNIST +2.93 (not met); Split CIFAR-10 +6.43 (met).
2. **A control was added**: uncertified replay on the same 1-bit rows with every byte in the replay
   buffer. Certification costs this much accuracy over all tasks (control minus variant): Split-MNIST +0.61; Permuted-MNIST +0.29; Split CIFAR-10 -0.22.
3. **Split CIFAR-10 was added** as a non-binary benchmark, with the MNIST settings and nothing tuned.
   Rule 1 against baseline (a) is met there and rule 2 is met.
4. **Baseline (b) is marked NOT REPRODUCED.** The reimplementation could not be brought to the numbers
   its paper reports (section D). **No claim of beating baseline (b) is made anywhere.** The rules
   are stated against baseline (a) alone.

- **Rule 1 against baseline (a), dev: met on the two declared benchmarks** (Split-MNIST and
  Permuted-MNIST); met on Split CIFAR-10; met on all three.
- **Rule 2 against baseline (a), dev: not met on the two declared benchmarks** (Split-MNIST and
  Permuted-MNIST); met on Split CIFAR-10; not met on all three.

These are dev numbers. On the two MNIST benchmarks the variant's design was chosen among five
attempts on the same five seeds, so they are optimistic. The held-out run exists to test them.
It was made after the lock, and its result is at the top of this report.

## Claim 1: per-task floors, all floors of a run sharing the 5% (F1)

| Benchmark | Frozen variant (attempt 6) | Baseline (a) (audit per task) | Margin | Standard error | Margin per seed | Needed | Rule 1 against (a) | Test accuracy, old tasks: variant / (a) | Wall s per run: variant / (a) |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 87.58 | 81.34 (200) | +6.24 | 0.70 | +6.62, +8.54, +4.21, +6.08, +5.72 | +3.00 | met | 91.26 / 88.42 | 9.1 / 7.9 |
| Permuted-MNIST | 91.24 | 80.79 (100) | +10.45 | 0.34 | +11.61, +10.63, +9.87, +9.65, +10.49 | +3.00 | met | 94.60 / 92.41 | 171.7 / 165.3 |
| Split CIFAR-10 | 11.09 | 4.88 (200) | +6.21 | 1.01 | +9.04, +2.82, +6.82, +6.70, +5.66 | +3.00 | met | 14.09 / 8.39 | 25.7 / 21.9 |

**Rule 1 against baseline (a) is met on the two declared benchmarks, met on Split
CIFAR-10, and met on all three.** Runs in which the variant's bound is above its own test
accuracy: Split-MNIST 0 of 5, Permuted-MNIST 0 of 5, Split CIFAR-10 0 of 5.

## Claim 2: one bound on average old-task accuracy (F2)

| Benchmark | Frozen variant (attempt 6) | Baseline (a) (audit per task) | Margin | Standard error | Margin per seed | Needed | Rule 2 against (a) | Test accuracy, old tasks: variant / (a) | Wall s per run: variant / (a) |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 90.09 | 87.54 (50) | +2.55 | 0.47 | +3.88, +1.74, +2.82, +1.28, +3.04 | +3.00 | not met | 91.26 / 90.56 | 9.1 / 7.6 |
| Permuted-MNIST | 94.16 | 91.23 (50) | +2.93 | 0.58 | +3.52, +2.51, +0.97, +3.19, +4.46 | +3.00 | not met | 94.60 / 93.46 | 171.7 / 166.6 |
| Split CIFAR-10 | 13.09 | 6.66 (200) | +6.43 | 1.37 | +10.95, +2.32, +6.20, +5.90, +6.76 | +3.00 | met | 14.09 / 8.39 | 25.7 / 21.9 |

**Rule 2 against baseline (a) is not met on the two declared benchmarks, met on Split
CIFAR-10, and not met on all three.** Runs in which the variant's bound is above its own test
accuracy: Split-MNIST 0 of 5, Permuted-MNIST 0 of 5, Split CIFAR-10 1 of 5.

Claim 2 is one bound on an average. It is never a per-task floor, and a result for claim 2 is
never presented as claim 1.

## A. Memory charged in full (attempt 6)

Before the addendum the variant held two things it did not pay for: one bit per audit example and
floor (the outcome log), and the example id that the disjointness check keeps with every stored
example (held in 8 bytes with the label, charged 1). Now a stored example is charged its packed
pixels, 1 label byte and 4 id bytes. The log is charged 1 bit per audit example and floor, and each
floor's count 2 bytes. The arm holds exactly these bytes, and a run fails if it holds more than it
is charged.

| Benchmark | Budget | Replay rows (slots) | Audit examples | Outcome log | Counts | Total charged | Of which ids | Lookup tables of the check, not charged |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 1,570,000 | 1,259,793 (12,231) | 309,000 | 1,125 | 30 | 1,569,948 | 60,924 | 600,000 |
| Permuted-MNIST | 1,570,000 | 947,703 (9,201) | 618,000 | 4,125 | 110 | 1,569,938 | 60,804 | 1,200,000 |
| Split CIFAR-10 | 6,146,000 | 4,977,644 (12,796) | 1,167,000 | 1,125 | 30 | 6,145,799 | 63,184 | 500,000 |

What charging changed on the two MNIST benchmarks (attempt 5, then attempt 6):

| Benchmark | Replay slots | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks |
|---|---|---|---|---|---|
| Split-MNIST | 12,858, then 12,231 | 86.45, then 87.58 | 89.06, then 90.09 | 90.26, then 91.26 | 91.39, then 92.12 |
| Permuted-MNIST | 9,858, then 9,201 | 91.44, then 91.24 | 94.34, then 94.16 | 94.83, then 94.60 | 94.95, then 94.75 |

- Baseline (a) was not charged again. It holds 7 uncharged id bytes per replay slot, as in round 3.
  That is in the baseline's favour.
- **Not charged, for any arm:** the two lookup tables of the disjointness check (one byte per
  example of the stream, last column above) and optimiser state. The tables exist only so that the
  check can run. An exact check needs no table, because the ids are stored with the examples, but
  it would be slower. This is a choice of the addendum (section A) and is the owner's to overrule.

## B. What certification costs: the uncertified control

The control is the harness's replay learner on the same 1-bit inputs, with every byte of the budget
in replay rows. It keeps no audit examples, no ids and no log, and it certifies nothing. It is not
a baseline in any rule. Cost is control minus variant, seed by seed, in points.

| Benchmark | Replay slots: control / variant | Accuracy, all tasks: control / variant | Cost, all tasks (standard error) | Per seed | Accuracy, old tasks: control / variant | Cost, old tasks (standard error) | Per seed | Wall s per run: control / variant |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 15,858 / 12,231 | 92.72 / 92.12 | +0.61 (0.34) | +0.55, +0.17, +0.23, +0.15, +1.93 | 92.09 / 91.26 | +0.83 (0.45) | +0.67, +0.34, +0.47, +0.06, +2.59 | 1.1 / 9.1 |
| Permuted-MNIST | 15,858 / 9,201 | 95.04 / 94.75 | +0.29 (0.12) | +0.21, +0.59, +0.54, +0.01, +0.10 | 94.93 / 94.60 | +0.33 (0.13) | +0.26, +0.67, +0.57, +0.02, +0.11 | 9.4 / 171.7 |
| Split CIFAR-10 | 15,963 / 12,796 | 25.50 / 25.72 | -0.22 (1.55) | -2.94, +3.26, -4.69, +0.79, +2.48 | 14.07 / 14.09 | -0.02 (1.85) | -2.79, +3.68, -5.83, +1.50, +3.36 | 1.7 / 25.7 |

- A positive cost means the control is more accurate. The difference has three sources: the bytes
  that audit examples, ids and the log take from replay; the compute the audits take from training;
  and 12-bit integer inference, which the variant uses so that its certificate is exact.
- The last one can be told apart. The variant's own weights with the float forward pass score, over
  all tasks: Split-MNIST 92.12 (integer 92.12); Permuted-MNIST 94.75 (integer 94.75); Split CIFAR-10 25.73 (integer 25.72).
- The control certifies nothing. Its accuracy is measured on the test set and comes with no floor.
- **The wall seconds in this table are not the time cost of certifying.** Most of the variant's wall
  time is the harness measuring test accuracy with integer inference (section "Wall time" below).

## C. Split CIFAR-10

Five tasks of two classes in label order, class-incremental, one 10-way head. 9,000 training images
and 1,000 audit-pool images per task, 2,000 test images per task. The model is the harness's MLP
with 3,072 inputs. Budget: 2000 examples of 3,073 bytes. Every setting is the MNIST one. The
variant keeps 1 bit per input value (value at least 128), so a stored example is 389 bytes charged.
Chance for a 10-way answer is 10.00.

| What | Audit per task | Replay slots | F1 (seed range) | F2 (seed range) | Test accuracy, old tasks | Accuracy, all tasks | Wall s per run | Runs with a floor above test accuracy | Runs with F2 above test accuracy |
|---|---|---|---|---|---|---|---|---|---|
| frozen variant (attempt 6) | 600 | 12,796 | 11.09 (7.79 to 13.75) | 13.09 (9.37 to 16.23) | 14.09 | 25.72 | 25.7 | 0 of 5 | 1 of 5 |
| baseline (a) recipe, raw 8-bit inputs, 50 audit examples per task | 50 | 1,750 | 3.19 (2.01 to 3.99) | 6.65 (5.08 to 8.41) | 10.58 | 22.63 | 22.0 | 0 of 5 | 0 of 5 |
| baseline (a) recipe, raw 8-bit inputs, 100 audit examples per task | 100 | 1,500 | 2.54 (0.00 to 6.54) | 3.72 (0.00 to 7.41) | 5.84 | 17.47 | 21.5 | 0 of 5 | 0 of 5 |
| baseline (a) recipe, raw 8-bit inputs, 200 audit examples per task | 200 | 1,000 | 4.88 (2.62 to 6.93) | 6.66 (3.14 to 10.04) | 8.39 | 20.19 | 21.9 | 0 of 5 | 0 of 5 |
| control: uncertified 1-bit replay | none | 15,963 | none | none | 14.07 | 25.50 | 1.7 | | |

- **Claim 1. It helps:** the variant's F1 is 11.09 against 4.88 for baseline (a) at its best
  audit size (200). Margin +6.21 (standard error 1.01), needed +3.00: rule 1 is met
  on Split CIFAR-10.
- **Claim 2. It helps:** the variant's F2 is 13.09 against 6.66 for baseline (a) at its best
  audit size (200). Margin +6.43 (standard error 1.37), needed +3.00: rule 2 is met
  on Split CIFAR-10.
- "Helps" means the rule is met on this benchmark too. "Hurts" means it is not, so the claim does
  not carry over to this benchmark as it stands.
- Audit examples that become equal to a training row of the same task after the 1-bit reduction:
  1 to 4 per run of 3,000. Audit examples with a raw-pixel twin in their own
  task's training data: 0. Audit examples whose image another task trained on: 0 of 15,000.
- Nothing was tuned for CIFAR, and no second configuration was run after seeing the result.
- Baseline (b) was not run on CIFAR.

## D. Reproduction check of baseline (b)

Baseline (b) is `lid`, the method of "Provably Safe Model Updates" (arXiv 2512.01899). Its code is
not public, so the harness uses a reimplementation from the paper's text. The owner asked that it
be checked against the paper's own numbers before any claim of beating it.

- **Target.** The paper reports Split-MNIST results only as a figure (Fig. 3). The values were read
  from the figure's vector file by script: test accuracy and certificate after each of five tasks,
  class-incremental, for the method without a buffer and with a small buffer.
- **Setting.** The paper's own: a small convolutional network, batch 64, 5 epochs, its regularisers,
  random odd/even digit pairs. This is not the harness's setting, so the check is a separate script
  (`lid_paper.py`, `run_lid_paper.py`) that uses the same box search as `lid.py`.
- **Procedure, fixed before the runs** (addendum, section D): at most 24 configurations of the choices the
  paper leaves open, 5 runs each; the score of a configuration is the largest absolute difference
  from the paper over the 10 no-buffer numbers; the search stops at the first score of 0.05 or less.
  Then the closest configuration is run again, with no more tuning, on 20 new runs without a buffer and
  15 with the small buffer. Baseline (b) is reproduced only if all 10 means of each are within 0.05.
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

All configurations of the search and their scores (means over 5 runs):

| # | Configuration | Largest difference from the paper | Final accuracy | Final certificate |
|---|---|---|---|---|
| 1 | `nopool_acc80_literal_last_adam_size7_miss-search_cert-own` | 0.039 | 0.267 | 0.253 |
| 2 | `nopool_acc80_literal_last_adam_size10_miss-search_cert-own` | 0.059 | 0.277 | 0.262 |
| 3 | `nopool_acc80_literal_last_adam_size10_miss-search` | 0.096 | 0.277 | 0.276 |
| 4 | `nopool_acc80_literal_last_adam_size30` | 0.098 | 0.335 | 0.235 |
| 5 | `nopool_acc80_literal_last_adam_size10` | 0.141 | 0.262 | 0.181 |
| 6 | `nopool_acc80_literal_last_adam_size3` | 0.146 | 0.224 | 0.180 |
| 7 | `nopool_acc85_literal_largest_valid_adam` | 0.176 | 0.199 | 0.182 |
| 8 | `nopool_acc85_until_active_largest_valid_adam` | 0.176 | 0.199 | 0.181 |
| 9 | `pool_acc80_literal_last_adam_size3` | 0.178 | 0.198 | 0.189 |
| 10 | `pool_acc85_literal_last_adam` | 0.178 | 0.198 | 0.188 |
| 11 | `pool_acc65_literal_last_adam` | 0.189 | 0.199 | 0.162 |
| 12 | `nopool_acc65_until_active_largest_valid_adam` | 0.229 | 0.199 | 0.146 |
| 13 | `nopool_acc65_literal_largest_valid_adam` | 0.230 | 0.199 | 0.146 |
| 14 | `pool_acc65_literal_largest_valid_adam` | 0.240 | 0.199 | 0.159 |
| 15 | `pool_acc65_until_active_largest_valid_adam` | 0.240 | 0.199 | 0.159 |
| 16 | `stride_acc65_literal_last_adam_head-seen` | 0.291 | 0.222 | 0.014 |
| 17 | `nopool_acc65_literal_last_adam_head-seen` | 0.311 | 0.254 | 0.036 |
| 18 | `pool_acc75_literal_last_adam_head-seen` | 0.375 | 0.223 | 0.000 |
| 19 | `pool_acc65_literal_last_adam_head-seen` | 0.386 | 0.221 | 0.040 |
| 20 | `pool_acc65_literal_largest_valid_adam_head-seen` | 0.413 | 0.270 | 0.062 |
| 21 | `pool_acc85_literal_last_adam_head-seen` | 0.487 | 0.242 | 0.001 |
| 22 | `pool_acc85_literal_largest_valid_adam` | 0.502 | 0.199 | 0.186 |
| 23 | `pool_acc85_until_active_largest_valid_adam` | 0.502 | 0.199 | 0.185 |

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
- **Consequence, as declared:** baseline (b) is marked not reproduced. No claim of beating it is
  made, on dev or on held-out. The rules are stated against baseline (a) alone. Its dev numbers stay
  in the tables of part 2 as a record of what this reimplementation does, and are labelled so.
- This does not show that the paper's results are wrong. It shows that this reimplementation, with
  the choices tried, does not match them.

## Wall time next to every accuracy and floor

The ledger was not changed: it does not charge test-set inference for any arm. Instead wall seconds
per run are reported. They cover training, audits and test-set inference. All runs below were made
one process at a time (`logs/11_addendum_dev_runs.sh`, `logs/12_addendum_timing_baseline_a.sh`).
Baseline (a) on the two MNIST benchmarks is a rerun of the unchanged round-3 arm, and every rerun
is identical to its committed round-3 file.

| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s per run (range over seeds) | Source of the wall seconds |
|---|---|---|---|---|---|---|---|
| Split-MNIST | frozen variant (attempt 6, memory charged) | 87.58 | 90.09 | 91.26 | 92.12 | 9.1 (9.1 to 9.1) | dev run |
| Split-MNIST | baseline (a), 200 audit examples per task | 81.34 | 86.53 | 88.42 | 90.00 | 7.9 (7.9 to 8.0) | timing rerun, identical to the round-3 file: yes |
| Split-MNIST | baseline (a), 50 audit examples per task | 75.85 | 87.54 | 90.56 | 91.58 | 7.6 (7.6 to 7.6) | timing rerun, identical to the round-3 file: yes |
| Split-MNIST | control: uncertified 1-bit replay (certifies nothing) | none | none | 92.09 | 92.72 | 1.1 (1.1 to 1.1) | dev run |
| Permuted-MNIST | frozen variant (attempt 6, memory charged) | 91.24 | 94.16 | 94.60 | 94.75 | 171.7 (170.5 to 173.4) | dev run |
| Permuted-MNIST | baseline (a), 100 audit examples per task | 80.79 | 90.76 | 92.41 | 92.82 | 165.3 (165.1 to 165.6) | timing rerun, identical to the round-3 file: yes |
| Permuted-MNIST | baseline (a), 50 audit examples per task | 75.77 | 91.23 | 93.46 | 93.78 | 166.6 (164.9 to 168.8) | timing rerun, identical to the round-3 file: yes |
| Permuted-MNIST | control: uncertified 1-bit replay (certifies nothing) | none | none | 94.93 | 95.04 | 9.4 (9.3 to 9.6) | dev run |
| Split CIFAR-10 | frozen variant (attempt 6, memory charged) | 11.09 | 13.09 | 14.09 | 25.72 | 25.7 (25.2 to 26.2) | dev run |
| Split CIFAR-10 | baseline (a) recipe, 50 audit examples per task | 3.19 | 6.65 | 10.58 | 22.63 | 22.0 (21.3 to 22.6) | dev run |
| Split CIFAR-10 | baseline (a) recipe, 100 audit examples per task | 2.54 | 3.72 | 5.84 | 17.47 | 21.5 (21.3 to 21.6) | dev run |
| Split CIFAR-10 | baseline (a) recipe, 200 audit examples per task | 4.88 | 6.66 | 8.39 | 20.19 | 21.9 (21.8 to 21.9) | dev run |
| Split CIFAR-10 | control: uncertified 1-bit replay (certifies nothing) | none | none | 14.07 | 25.50 | 1.7 (1.7 to 1.7) | dev run |

**Where the wall seconds go.** The wall clock of a run covers training, the audits at the end of each
task, and the harness's own measurement of test accuracy on every test set after every task. The
audited arms are measured with 12-bit integer inference and the control with the float model. So a
gap in wall seconds between the control and an audited arm is mostly the price of how test accuracy
is measured. It is not the price of certifying. One run of each, timed in its parts
(`logs/16_wall_breakdown.py`; each rerun gives the accuracy of its committed dev run):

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

## Checks that stayed on

- **Audit data stays disjoint from training.** The assertion was on in all 15 runs of the frozen
  variant and fired in none (7,532,050 training and buffer rows checked). It was also on in the
  15 runs of baseline (a) on Split CIFAR-10 and fired in none.
- **No run is over the compute budget or the memory budget.**
- **Validity on dev.** Runs of the frozen variant with a per-task floor above that task's test
  accuracy: Split-MNIST 0 of 5, Permuted-MNIST 0 of 5, Split CIFAR-10 0 of 5. Runs with F2 above mean old-task test
  accuracy: Split-MNIST 0 of 5, Permuted-MNIST 0 of 5, Split CIFAR-10 1 of 5.
- **One code hash.** Every run of the addendum carries the frozen code hash
  `b61c07fd` and the addendum's hash.

## Limitations

- **The numbers of this part are dev numbers.** On the MNIST benchmarks the variant's design was
  chosen among five attempts on the same five seeds, and attempt 6 is that design with its memory
  charged. On Split CIFAR-10 one configuration was run once. The seeds are the same five dev seeds
  everywhere in this part. The held-out result is at the top of the report.
- **The floors refer to the 1-bit system**, the one that is tested. They are not floors for a model
  on raw inputs. 1 bit per value suits MNIST. It is not a general storage method.
- **Permuted-MNIST reuses images.** 30,000 of 30,000 audit examples there are images
  that another task trained on under a different pixel order. Audit examples are disjoint from
  training as (task, image) pairs, not as images. On Split-MNIST and Split CIFAR-10 the count is 0.
- **Claim 2 on Permuted-MNIST assumes independent outcomes across tasks**, and two old tasks' audit
  sets share some images (part 2, limitations). Claim 1 is not affected.
- **1-bit inputs make a few audit examples equal to a training row of the same task**: per run, 0 to 3 of 3,000 on Split-MNIST, 1 to 5 of 6,000 on Permuted-MNIST, 1 to 4 of 3,000 on Split CIFAR-10.
- **Audit pools and test sets are shared between dev and held-out seeds.** A held-out seed draws new
  audit examples from the same pools.
- **Optimiser state and the check's lookup tables are not counted as memory**, for any arm.
- **Baseline (b) is not reproduced** (section D). No claim of beating it is made, and the variant
  is compared with no method from outside this project.
- **`lid.py` has an empty-box weakness, and it is not patched.** Its box search can end with no saved
  box, and the model is then unprotected for the next task. It happened in none of the 1,640 box
  searches of the committed baseline (b) runs (`lid_reproduction/NOTES.md`).
- **Floors certify accuracy on the audit-pool (training-file) distribution, not the test file.** On the
  MNIST benchmarks a classifier tells pool rows from test rows slightly better than chance (the
  section before part 1).
- **Small scale.** Three benchmarks, one architecture (an MLP, also on CIFAR), five dev seeds.

# Part 2. Round 4 up to attempt 5, as reported before addendum 1

This part is the report as it stood at commit `28037c9`. Its numbers have not changed. Three things
in it are out of date and are marked: the frozen variant is now attempt 6, its uncharged bytes are
now charged, and baseline (b) carries the result of its reproduction check. After the lock two
sentences in it were brought up to date: the one that said the held-out run had not been done, and
the one that said the draft still listed open points.

## Result up to attempt 5

**One variant met rule 1 on dev at attempt 5 of 15, and the round stopped there as declared.**
It was frozen. Rule 2 was not met. Addendum 1 then replaced it with attempt 6, the same variant
with every stored byte charged; the first part of this report has attempt 6.

Baseline (b) was not reproduced against its paper (first part, section D). In the tables below its
columns are the reimplementation's values, kept as a record. The rule columns are against
baseline (a) alone. No claim of beating baseline (b) is made.

The frozen variant reduces every input to 1 bit per pixel and stores audit and replay examples
at 99 bytes instead of 785. In the same 1,570,000 bytes it holds 600 audit examples per task
and 12,858 (Split-MNIST) or 9,858 (Permuted-MNIST) replay rows. The learner, its settings
and its compute budget are those of round 3.

The two claims are separate statements. Claim 1 is a floor for every task. Claim 2 is one
bound on the average over old tasks and says nothing about any single task.

### Claim 1: per-task floors, all floors of a run sharing the 5% (F1)

| Benchmark | Variant of attempt 5 | Baseline (a), round-3 best | Reimplementation of (b), not reproduced | Margin over (a) | Over the reimplementation of (b) (a record, not a claim) | Needed | Rule 1 against (a) | Test accuracy, old tasks: variant / (a) / (b) | Wall s per run: variant / (a) / (b) |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 86.45 | 81.34 | 24.76 | +5.11 | +61.69 | +3.00 | passes | 90.26 / 88.42 / 24.97 | 9 / 8 / 3 |
| Permuted-MNIST | 91.44 | 80.79 | 11.76 | +10.65 | +79.68 | +3.00 | passes | 94.83 / 92.41 / 20.14 | 170 / 186 / 18 |

**Rule 1 against (a) was met on dev by attempt 5.** Wall seconds in these two tables are from the dev
runs; the timing pass below is the cleaner measurement.

### Claim 2: one bound on average old-task accuracy (F2)

| Benchmark | Variant of attempt 5 | Baseline (a), round-3 best | Reimplementation of (b), not reproduced | Margin over (a) | Over the reimplementation of (b) (a record, not a claim) | Needed | Rule 2 against (a) | Test accuracy, old tasks: variant / (a) / (b) | Wall s per run: variant / (a) / (b) |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 89.06 | 87.54 | 23.86 | +1.52 | +65.20 | +3.00 | fails | 90.26 / 90.56 / 24.97 | 9 / 8 / 3 |
| Permuted-MNIST | 94.34 | 91.23 | 12.04 | +3.11 | +82.30 | +3.00 | passes | 94.83 / 93.46 / 20.14 | 170 / 185 / 18 |

**Rule 2 against (a) was not met on dev by attempt 5.** F2 is a lower bound on average old-task accuracy. That
variant's mean old-task test accuracy on Split-MNIST is 90.26, and rule 2 needs F2 of at least
90.54. A valid bound stays below the accuracy it bounds, so no change of bound closes that.
Only a learner that forgets less can.

### What these numbers are and are not

- They are dev numbers of a variant chosen among five attempts on the same five seeds, so
  they are optimistic. The held-out run exists to test them. It was never made for this
  variant: after addendum 1 it was made for attempt 6 (top of the report).
- They are the numbers of the variant before its ids, outcome log and counts were charged.
- One dev seed on Split-MNIST (seed 3) has F1 83.40, below the bar of 84.34 on its own. The
  rule is on the mean. The range over seeds is 83.40 to 88.46 on Split-MNIST and
  91.34 to 91.55 on Permuted-MNIST.
- **With five seeds the Split-MNIST margin is not far from the bar.** Seed by seed, F1 minus
  baseline (a) is 6.08, 7.78, 3.89, 1.42, 6.37: mean 5.11, standard error 1.11, so the mean
  is 1.9 standard errors above 3.00. On Permuted-MNIST the differences are
  11.21, 11.33, 9.57, 10.03, 11.14 (mean 10.65, standard error 0.36).
- On Permuted-MNIST, F2 clears its 3.00 margin by 0.11 points. That is too little to count on.
- The floors are for the 1-bit system, the one that is tested. They are not floors for a
  model on raw pixels.
- The disjointness assertion stayed on and fired in 0 of 30 variant runs on dev
  (5,865,600 training rows checked in the frozen variant's runs alone). No floor of a
  final system was above its test accuracy in any of the 30 runs.

## Wall time next to every accuracy (timing pass of attempt 5)

The ledger was not changed (declaration, section 9): it does not charge test-set inference
for any arm. Instead wall seconds per run are reported. They cover training, audits and
test-set inference with exact integer arithmetic. The table is from a timing pass on dev
seeds 0 to 4, one process at a time with nothing else running (`logs/08_timing_pass.sh`).
Every timing run reproduced its dev result exactly.

| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s, timing pass (range) | Wall s, dev run | Identical to the dev result |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | variant frozen at attempt 5 | 86.45 | 89.06 | 90.26 | 91.39 | 9.0 (9.0 to 9.0) | 9.0 | yes |
| Split-MNIST | baseline (a), 200 audit examples per task | 81.34 | 86.53 | 88.42 | 90.00 | 7.9 (7.9 to 7.9) | 8.0 | yes |
| Split-MNIST | baseline (b), buffer 2000, minimum accuracy 0.80 | 24.24 | 22.47 | 24.98 | 19.98 | 57.1 (55.4 to 58.1) | 60.6 | yes |
| Split-MNIST | baseline (b), extra: literal 200 iterations | 24.76 | 23.86 | 24.97 | 19.97 | 1.6 (1.5 to 1.6) | 3.0 | yes |
| Permuted-MNIST | variant frozen at attempt 5 | 91.44 | 94.34 | 94.83 | 94.95 | 170.3 (169.6 to 170.9) | 170.4 | yes |
| Permuted-MNIST | baseline (a), 100 audit examples per task | 80.79 | 90.76 | 92.41 | 92.82 | 165.5 (164.9 to 166.1) | 186.0 | yes |
| Permuted-MNIST | baseline (b), no buffer, minimum accuracy 0.90 | 11.26 | 11.44 | 20.14 | 19.20 | 9.8 (9.7 to 9.9) | 17.5 | yes |
| Permuted-MNIST | baseline (b), extra: literal 200 iterations | 11.76 | 12.04 | 20.14 | 19.20 | 15.6 (9.5 to 21.2) | 17.8 | yes |

The variant of attempt 5 takes 9.0 s per run on Split-MNIST against 7.9 s for baseline (a), and
170.3 s against 165.5 s on Permuted-MNIST. The dev tables in `SUMMARY.md` and `LOG.md` carry the
wall seconds recorded during the dev runs, when other processes shared the machine at times.

## Log summary

Full entries, including the failures, are in `LOG.md`. Nothing was deleted.

| # | Direction | Attempt | Run | F1 Split | F1 Permuted | F2 Split | F2 Permuted | Test accuracy, old tasks (Split / Permuted) | Wall s (Split / Permuted) | Rule 1 | Rule 2 | Decision | Commit |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| | | Starting point: round-3 arm, 100 audit examples per task (not an attempt) | `u8_a100_r785` | 79.63 | 80.79 | 87.36 | 90.76 | 89.93 / 92.41 | 9 / 195 | not met | not met | base | `d80db03` |
| 1 | 1. share strength across tasks | Hierarchical per-task floors (average minus the other tasks' upper bounds) (bound only, no new run) | `u8_a100_r785` | 45.09 | 7.03 | 86.12 | 90.03 | 89.93 / 92.41 | 9 / 195 | not met | not met | drop | `01d8d48` |
| 2 | 2. tighter bounds | Empirical Bernstein (bound only, no new run) | `u8_a100_r785` | 64.73 | 64.08 | 77.46 | 81.28 | 89.93 / 92.41 | 9 / 195 | not met | not met | drop | `39b975d` |
| 3 | 2. tighter bounds | Betting bound (bound only, no new run) | `u8_a100_r785` | 77.78 | 78.20 | 84.48 | 86.86 | 89.93 / 92.41 | 9 / 195 | not met | not met | drop | `8a71a3d` |
| 4 | 3. compressed audit storage | 1-bit audit storage, 600 audit examples per task | `b1_a600_r785` | 83.31 | 87.90 | 86.10 | 91.25 | 87.77 / 91.95 | 9 / 170 | not met | not met | keep | `cb335df` |
| 5 | 3. compressed storage, spent on replay so the learner forgets less (the aim of 4) | 1-bit audit storage and 1-bit replay rows, 600 audit examples per task | `b1_a600_r99` | 86.45 | 91.44 | 89.06 | 94.34 | 90.26 / 94.83 | 9 / 170 | met | not met | keep, stop | `210d45e` |

What each attempt showed:

1. **Sharing strength across tasks does not help a per-task floor.** The hierarchical floor fell to 45.09 and
   7.03. Knowing the average says nothing about which task is the weak one. Sharing helps claim 2 only.
2. **Empirical Bernstein is looser** (64.73 and 64.08): its constant term alone costs 15.1 and 18.1 points
   at 100 audit examples.
3. **The betting bound is close but still looser** (77.78 and 78.20). For a fixed number of 0/1
   outcomes Clopper-Pearson is exact, so a tighter bound was not where the missing points were.
4. **Six times the audit examples in fewer bytes** raised F1 to 83.31 and 87.90, but 1-bit inputs
   cost accuracy, and Split-MNIST stayed 1.04 points short of its bar.
5. **Spending the saved bytes on replay too** raised old-task test accuracy to 90.26 and 94.83
   and F1 to 86.45 and 91.44.

Where the gain over round 3 comes from, on Split-MNIST and Permuted-MNIST:

| | Round-3 best (a) | Variant of attempt 5 |
|---|---|---|
| Audit examples per task | 200 / 100 | 600 / 600 |
| Replay rows | 1,000 / 1,000 | 12,858 / 9,858 |
| Test accuracy on old tasks | 88.42 / 92.41 | 90.26 / 94.83 |
| F1 | 81.34 / 80.79 | 86.45 / 91.44 |
| Wall s per run (dev runs) | 8 / 186 | 9 / 170 |
| Distance from F1 to test accuracy | 7.07 / 11.62 | 3.81 / 3.39 |

## The baselines

**(a) Round-3 best.** Recomputed from the committed round-3 files; equal to the declared values.
F1 81.34 (200 audit examples per task) and 80.79 (100); F2 87.54 and 91.23 (50 each).
The round-3 arm run through the round-4 runner is identical to the round-3 files on all 10 runs.
Runs in which baseline (a)'s own bound is above its own test accuracy, Split-MNIST and Permuted-MNIST:
0 and 0 of 5 for claim 1, 0 and 1 of 5 for claim 2. That one run raises the bar for claim 2.

**(b) Prior art, `lid`.** "Provably Safe Model Updates" (arXiv 2512.01899). Its code is not
public. The stub was finished from the paper's text and committed (`23099c3`) before any
comparison; `LID_NOTES.md` lists what is from the paper and what had to be chosen. 70 dev runs, none failed.
**It is marked NOT REPRODUCED** (first part, section D): the reimplementation could not be brought to
the numbers the paper reports. The table is a record of what this reimplementation does in this
harness. It is not evidence about the published method.

| Benchmark | Configuration | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s | Units used / budget |
|---|---|---|---|---|---|---|---|
| Split-MNIST | `m0_acc65` | 16.32 | 16.23 | 24.98 | 19.98 | 9 | 20.9 |
| Split-MNIST | `m0_acc80` | 20.54 | 20.20 | 24.98 | 19.98 | 9 | 18.2 |
| Split-MNIST | `m0_acc90` | 22.76 | 22.22 | 24.98 | 19.98 | 8 | 15.7 |
| Split-MNIST | `m2000_acc65` | 24.14 | 22.42 | 24.98 | 19.98 | 112 | 169.3 |
| Split-MNIST | `m2000_acc80` | 24.24 | 22.47 | 24.98 | 19.98 | 61 | 157.8 |
| Split-MNIST | `m2000_acc90` | 24.24 | 22.47 | 24.98 | 19.98 | 53 | 145.2 |
| Split-MNIST | `m0_acc65_literal200` (extra, not one of the six declared) | 24.76 | 23.86 | 24.97 | 19.97 | 3 | 4.1 |
| Permuted-MNIST | `m0_acc65` | 8.02 | 8.01 | 20.20 | 19.27 | 15 | 2.0 |
| Permuted-MNIST | `m0_acc80` | 9.49 | 9.49 | 20.16 | 19.23 | 19 | 1.8 |
| Permuted-MNIST | `m0_acc90` | 11.26 | 11.44 | 20.14 | 19.20 | 18 | 1.6 |
| Permuted-MNIST | `m2000_acc65` | 6.26 | 6.62 | 27.29 | 26.36 | 139 | 10.2 |
| Permuted-MNIST | `m2000_acc80` | 8.13 | 8.28 | 24.80 | 23.70 | 123 | 8.6 |
| Permuted-MNIST | `m2000_acc90` | 8.88 | 10.24 | 22.49 | 21.29 | 104 | 6.8 |
| Permuted-MNIST | `m0_acc65_literal200` (extra, not one of the six declared) | 11.76 | 12.04 | 20.14 | 19.20 | 18 | 1.4 |

- In every configuration it keeps the first task and learns almost nothing after it, so there
  is little old-task accuracy to certify. Its certificates are valid: no floor above test accuracy.
- **Departure from the paper**, needed for the method to do anything here: the box search runs
  until a constraint becomes active, then the paper's 200 iterations. The literal 200 iterations
  was run as an extra configuration. It scores highest, because its box is so small that the
  model cannot move. That higher value was used as baseline (b), in the baseline's favour.
- Its box (3.8 MB) and its compute (1.4 to 169 times the budget) are reported and not counted.
- **No claim to beat the prior art is made.** The earlier report said the variant was above this
  reimplementation; that is still true of the numbers, and it says nothing about the paper's method.
- The 70 dev runs were made under an earlier code hash (`126e5397`, before the review fixes
  to the runner). The four configurations that the held-out protocol uses were run again in the
  timing pass under the frozen code (`f0daae5e`) and are identical.

## Limitations

- **Permuted-MNIST reuses images.** Every task uses the same MNIST images under its own pixel
  order. In the frozen variant's runs, 30,000 of 30,000 audit examples are images that another
  task trained on under a different pixel order. Audit examples are disjoint from training as
  (task, image) pairs, not as images. So a Permuted-MNIST floor is not evidence about unseen
  images in the way a Split-MNIST floor is. On Split-MNIST the count is 0.
- **Claim 2 on Permuted-MNIST also assumes independent outcomes across tasks**, and the audit
  sets of two old tasks share images: 207 to 216 pairs of outcomes among 5,400 at 600 audit
  examples per task (`logs/07_audit_image_overlap.txt`). With perfectly correlated pairs the 5%
  would be at most 5.67%; lowering F2 by 0.04 points would restore it. Claim 1 is not affected.
  The declaration did not foresee this; an independent review found it (LOG note N6).
- **1-bit inputs make a few audit examples equal to a training row of the same task**: 0 to 3 of
  3,000 per run on Split-MNIST and 1 to 5 of 6,000 on Permuted-MNIST. They are different held-out
  images that look the same after the reduction. No audit example has a raw-pixel twin.
- **Audit pools are shared between dev and held-out seeds.** A held-out seed draws new audit
  examples from the same pools and tests on the same MNIST test split.
- **Small scale.** Two MNIST benchmarks, one architecture, five dev seeds.
- **Scale of the storage trick.** 1 bit per pixel suits MNIST. It is not a general method.

## Things that looked wrong, reported and not changed

- **Optimiser state is not counted as memory.** Adam's moments (3,827,280 bytes) persist across
  tasks for every arm, including both baselines. Section 4 of the declaration, read literally,
  would count them, and then no arm fits the budget. The harness's accounting was left as it is.
  The comparison is matched, but "1,570,000 bytes" is the stored examples, not all state.
- **The variant of attempt 5 keeps a per-example outcome log that is not charged.** After every audit
  it keeps one bit per audit example and floor (correct or not) until the run ends: 1,125 bytes on
  Split-MNIST and 4,125 on Permuted-MNIST. Section 4 of the declaration counts "per-example extras
  such as stored outputs". Charged, the variant would use 1,571,067 and 1,574,067 bytes: over the
  budget by 1,067 and 4,067 bytes, or 11 and 42 replay slots. Clopper-Pearson needs only the
  counts. The log exists so that other bounds can be scored, and nothing reads it during
  training. Log note N6 said before any attempt that it is not counted. Baseline (a) keeps no
  such log. Charging or removing it changes the variant's code and needs new dev runs, which
  the stop rule did not allow. **Addendum 1 charged it**: attempt 6, first part of this report.
- **Example ids are kept with every replay label and are not charged.** The harness holds each
  label with its example id as one 8-byte integer and charges 1 byte. Only the disjointness
  assertion reads the ids. More replay slots mean more of them: 90,006 uncharged bytes on
  Split-MNIST and 69,006 on Permuted-MNIST for the variant of attempt 5, against 7,000 and 7,000 for
  baseline (a). **Addendum 1 charged the variant's ids** at 4 bytes per stored example (attempt 6).
  Baseline (a) is not charged for its ids, which is in its favour.
- **`run_dev.py --arms lid --heldout`** would run baseline (b) on held-out seeds under the older
  lock file `PREREG_S1.md`, outside the round-4 guard. That file does not exist. Not changed.
- **The round-4 held-out guard, as first written, accepted any file containing the lock phrase.**
  The review caught it before any attempt; it now needs a whole line (commit `9dc2f6a`).

## Independent check

After the freeze a separate verifier agent, which did not use the round-4 scoring or bound code,
reported the following (log note N7). Its scripts were not committed.

- Its own Clopper-Pearson and pooled bound reproduce F1 and F2 of all 10 frozen runs and of both
  baselines; rule 1 met, rule 2 not met.
- A rerun of Split-MNIST seed 0 is identical to the committed file.
- It found no path from an audit example to training.
- It found the uncharged outcome log and the id bytes above, the thin Split-MNIST margin, and
  gaps in the held-out scoring. The scoring now refuses records of other code or another lock
  file and prints the baselines' validity counts. The draft listed what was left for the owner,
  and all of it was settled before the lock.
- One test runs seed 100 through the held-out path on a small synthetic dataset in a temporary
  folder, with the lock check replaced. It reads no MNIST data and creates no lock file.


# Not done

- Claim 2 was not preregistered and was not scored on held-out. Baseline (b) was not run on
  held-out seeds.
- No held-out seed was used for anything but the one run reported at the top. No run was
  repeated, and the result was not scored with another bound or another rule.
- Direction 4 as written (replay plus distillation) was not tried. Neither were other audit sizes
  or other reductions. Rule 2 would need a learner that forgets less.
- Nothing was tuned for Split CIFAR-10, and no convolutional model was tried there.
- Nothing was merged. `ROADMAP.md` and `docs/PAPER_OUTLINE.md` were not edited.

# Files

| File | What it is |
|---|---|
| `DECLARATION.md` | Metric, budget, seeds, baselines, rules, stop and held-out protocol, fixed first |
| `DECLARATION_ADDENDUM_1.md` | Charged memory, the control, Split CIFAR-10 and the reproduction check, fixed before their runs |
| `LOG.md` | Notes, one entry per attempt (six), the stop, the freezes, the lock (N21) and the held-out result (N22) |
| `SUMMARY.md`, `summary_round4.json` | Every dev number, from `summarize_round4.py` |
| `PREREG_DRAFT.md`, `heldout_commands.sh` | The draft the owner approved (claim 1 only, still marked DRAFT) and the held-out commands, run once |
| `../../PREREG_R4.md` | The lock file: the approved draft with its status line set to `STATUS: LOCKED` |
| `heldout/` | One JSON per held-out run, and `summary_heldout.json` and `SUMMARY_HELDOUT.md` from the scoring call |
| `runs/`, `control/`, `baseline_lid/`, `timing/`, `timing_addendum/` | One JSON per run |
| `lid_reproduction/` | The reproduction check of baseline (b): notes, runs, the paper's values |
| `logs/` | The scripts that produced the runs and their output, with the coverage test (17), the audit-versus-test checks (18), the console log of the held-out run (19) and the independent check of its records (20) |
| `../../LID_NOTES.md` | How the prior-art baseline was built |
