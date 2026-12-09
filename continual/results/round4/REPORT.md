# Round 4 report: certified continual learning, dev seeds only

Round 4 follows `DECLARATION.md` (commit `4aac2ba`, written before any round-4 code). Floors
and accuracies are means over dev seeds 0 to 4, in points. Every number is built from committed
result files by `logs/10_build_report.py`. **No held-out seed was run.**

## Result

**One variant met rule 1 on dev at attempt 5 of 15, and the round stopped there as declared.**
It is frozen. Rule 2 was not met.

The frozen variant reduces every input to 1 bit per pixel and stores audit and replay examples
at 99 bytes instead of 785. In the same 1,570,000 bytes it holds 600 audit examples per task
and 12,858 (Split-MNIST) or 9,858 (Permuted-MNIST) replay rows. The learner, its settings
and its compute budget are those of round 3.

The two claims are separate statements. Claim 1 is a floor for every task. Claim 2 is one
bound on the average over old tasks and says nothing about any single task.

### Claim 1: per-task floors, all floors of a run sharing the 5% (F1)

| Benchmark | Frozen variant | Baseline (a), round-3 best | Baseline (b), prior art | Margin over (a) | Margin over (b) | Needed | Rule 1 | Test accuracy, old tasks: frozen / (a) / (b) | Wall s per run: frozen / (a) / (b) |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 86.45 | 81.34 | 24.76 | +5.11 | +61.69 | +3.00 | passes | 90.26 / 88.42 / 24.97 | 9 / 8 / 3 |
| Permuted-MNIST | 91.44 | 80.79 | 11.76 | +10.65 | +79.68 | +3.00 | passes | 94.83 / 92.41 / 20.14 | 170 / 186 / 18 |

**Rule 1 is met on dev.** Wall seconds in these two tables are from the dev runs; the timing
pass below is the cleaner measurement.

### Claim 2: one bound on average old-task accuracy (F2)

| Benchmark | Frozen variant | Baseline (a), round-3 best | Baseline (b), prior art | Margin over (a) | Margin over (b) | Needed | Rule 2 | Test accuracy, old tasks: frozen / (a) / (b) | Wall s per run: frozen / (a) / (b) |
|---|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 89.06 | 87.54 | 23.86 | +1.52 | +65.20 | +3.00 | fails | 90.26 / 90.56 / 24.97 | 9 / 8 / 3 |
| Permuted-MNIST | 94.34 | 91.23 | 12.04 | +3.11 | +82.30 | +3.00 | passes | 94.83 / 93.46 / 20.14 | 170 / 185 / 18 |

**Rule 2 is not met on dev.** F2 is a lower bound on average old-task accuracy. The frozen
variant's mean old-task test accuracy on Split-MNIST is 90.26, and rule 2 needs F2 of at least
90.54. A valid bound stays below the accuracy it bounds, so no change of bound closes that.
Only a learner that forgets less can.

### What these numbers are and are not

- They are dev numbers of a variant chosen among five attempts on the same five seeds, so
  they are optimistic. The held-out run exists to test them, and it has not been done.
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

## Wall time next to every accuracy

The ledger was not changed (declaration, section 9): it does not charge test-set inference
for any arm. Instead wall seconds per run are reported. They cover training, audits and
test-set inference with exact integer arithmetic. The table is from a timing pass on dev
seeds 0 to 4, one process at a time with nothing else running (`logs/08_timing_pass.sh`).
Every timing run reproduced its dev result exactly.

| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s, timing pass (range) | Wall s, dev run | Identical to the dev result |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | frozen variant | 86.45 | 89.06 | 90.26 | 91.39 | 9.0 (9.0 to 9.0) | 9.0 | yes |
| Split-MNIST | baseline (a), 200 audit examples per task | 81.34 | 86.53 | 88.42 | 90.00 | 7.9 (7.9 to 7.9) | 8.0 | yes |
| Split-MNIST | baseline (b), buffer 2000, minimum accuracy 0.80 | 24.24 | 22.47 | 24.98 | 19.98 | 57.1 (55.4 to 58.1) | 60.6 | yes |
| Split-MNIST | baseline (b), extra: literal 200 iterations | 24.76 | 23.86 | 24.97 | 19.97 | 1.6 (1.5 to 1.6) | 3.0 | yes |
| Permuted-MNIST | frozen variant | 91.44 | 94.34 | 94.83 | 94.95 | 170.3 (169.6 to 170.9) | 170.4 | yes |
| Permuted-MNIST | baseline (a), 100 audit examples per task | 80.79 | 90.76 | 92.41 | 92.82 | 165.5 (164.9 to 166.1) | 186.0 | yes |
| Permuted-MNIST | baseline (b), no buffer, minimum accuracy 0.90 | 11.26 | 11.44 | 20.14 | 19.20 | 9.8 (9.7 to 9.9) | 17.5 | yes |
| Permuted-MNIST | baseline (b), extra: literal 200 iterations | 11.76 | 12.04 | 20.14 | 19.20 | 15.6 (9.5 to 21.2) | 17.8 | yes |

The frozen variant takes 9.0 s per run on Split-MNIST against 7.9 s for baseline (a), and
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

| | Round-3 best (a) | Frozen variant |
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
  model cannot move. That higher value is used as baseline (b), in the baseline's favour.
- Its box (3.8 MB) and its compute (1.4 to 169 times the budget) are reported and not counted.
- A claim to beat the prior art here means beating this reimplementation in this harness.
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
- **The frozen variant keeps a per-example outcome log that is not charged.** After every audit
  it keeps one bit per audit example and floor (correct or not) until the run ends: 1,125 bytes on
  Split-MNIST and 4,125 on Permuted-MNIST. Section 4 of the declaration counts "per-example extras
  such as stored outputs". Charged, the variant would use 1,571,067 and 1,574,067 bytes: over the
  budget by 1,067 and 4,067 bytes, or 11 and 42 replay slots. Clopper-Pearson needs only the
  counts. The log exists so that other bounds can be scored, and nothing reads it during
  training. Log note N6 said before any attempt that it is not counted. Baseline (a) keeps no
  such log. Charging or removing it changes the variant's code and needs new dev runs, which
  the stop rule did not allow. It is the first open point in the draft.
- **Example ids are kept with every replay label and are not charged.** The harness holds each
  label with its example id as one 8-byte integer and charges 1 byte. Only the disjointness
  assertion reads the ids. More replay slots mean more of them: 90,006 uncharged bytes on
  Split-MNIST and 69,006 on Permuted-MNIST for the frozen variant, against 7,000 and 7,000 for
  baseline (a).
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
  file and prints the baselines' validity counts. The draft lists what is left for the owner.
- One test runs seed 100 through the held-out path on a small synthetic dataset in a temporary
  folder, with the lock check replaced. It reads no MNIST data and creates no lock file.

## Not done

- No held-out seed was run, and no lock file was created. `PREREG_DRAFT.md` is a draft for the
  owner; `heldout_commands.sh` lists the commands and was not run.
- Direction 4 as written (replay plus distillation) was not tried, because the round stopped.
  Neither were other audit sizes or other reductions. Rule 2 would need such a learner.
- Nothing was merged. `ROADMAP.md` and `docs/PAPER_OUTLINE.md` were not edited.

## Files

| File | What it is |
|---|---|
| `DECLARATION.md` | Metric, budget, seeds, baselines, rules, stop and held-out protocol, fixed first |
| `LOG.md` | Notes N1 to N6, one entry per attempt, the stop and the freeze |
| `SUMMARY.md`, `summary_round4.json` | Every dev number, from `summarize_round4.py` |
| `PREREG_DRAFT.md`, `heldout_commands.sh` | Draft preregistration and the held-out commands, not run |
| `runs/`, `baseline_lid/`, `timing/` | One JSON per run |
| `logs/` | The scripts that produced the runs and their output |
| `../../LID_NOTES.md` | How the prior-art baseline was built |
