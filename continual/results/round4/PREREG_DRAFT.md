# Round 4 preregistration (DRAFT, not locked)

STATUS: DRAFT

This is a draft for the owner. It is not the lock file and nothing here has been run on
held-out seeds. To approve it, the owner copies this file to `continual/PREREG_R4.md`,
reviews it, and in a separate commit replaces the status line above with a line that reads
exactly `STATUS: LOCKED` and nothing else. The runner refuses held-out seeds until such a
line exists. A sentence that mentions the phrase, like this one, does not count.

Nothing below may change after locking. A miss is reported as a miss.

## 1. What is tested

Two claims, each with its own rule. They are never merged.

- **Claim 1 (per-task floors, shared 95%).** For each run, one floor per task seen, after
  every task: 15 floors on Split-MNIST, 55 on Permuted-MNIST. All floors of a run hold at
  once with probability at least 95%, each computed at 0.05 divided by the number of
  floors. **F1** is the mean, over old tasks, of the final system's floors.
- **Claim 2 (one bound on the average).** One 95% lower bound on the unweighted mean of the
  final system's true accuracy over old tasks. **F2** is that bound. It is not a per-task
  floor and says nothing about any single task.

The frozen variant is tested against two baselines at matched total memory (2000 examples,
1,570,000 bytes) on Split-MNIST and Permuted-MNIST.

## 2. Frozen variant

Run configuration `b1_a600_r99`, frozen on 2026-12-08 after attempt 5 of the round-4 log.

- The system reduces every input to 1 bit per pixel (pixel at least 128) before the model
  sees it: training rows, replayed rows, audit rows and test rows.
- Learner: the harness's unchanged replay learner. MLP 784-400-400-10, Adam, learning rate
  0.001, batch 128, 2 epochs per task, the harness's compute budget.
- Measured model: the current weights, 12-bit quantised, exact integer inference.
- 600 held-out audit examples per task, drawn once from the task's audit pool by a
  generator that does not depend on the learner, stored at 99 bytes each, never trained on,
  only counted. The disjointness assertion is on. A run in which it fires records the
  violation in place of a result, and the command stops; scoring then gives no verdict.
- Replay rows stored at 99 bytes each. Replay slots: 12,858 on Split-MNIST, 9,858 on
  Permuted-MNIST. Bytes used: 1,569,942 of 1,570,000 on both.
- Bounds: Clopper-Pearson per task for claim 1; pooled Clopper-Pearson (with the guard in
  `bounds_round4.py`) for claim 2.

## 3. Baselines

- **(a) Round-3 arm**, unchanged, at its dev-best audit size for each claim: 200 audit
  examples per task (claim 1) and 50 (claim 2) on Split-MNIST; 100 (claim 1) and 50 (claim
  2) on Permuted-MNIST.
- **(b) `lid`** (reimplementation of arXiv 2512.01899, see `LID_NOTES.md`), at its dev-best
  declared configuration, and at the extra configuration that scored higher on dev:
  - Split-MNIST: buffer 2000 with minimum accuracy 0.80 (tied on dev with 0.90; the first in
    the declared order is taken), and the extra (no buffer, 0.65, the paper's literal 200
    iterations).
  - Permuted-MNIST: no buffer with minimum accuracy 0.90, and the same extra.
  - Baseline (b)'s value for a claim on a benchmark is the higher of its two configurations.
    Its floors are the better of Hoeffding and Clopper-Pearson, as on dev.

## 4. Seeds and commands

Held-out seeds 100 to 119 (20 seeds), each run once. The exact commands are in
`continual/results/round4/heldout_commands.sh`: 10 runner calls and one scoring call.

- Results go to `continual/results/round4/heldout/`. An existing held-out result is never
  replaced; the runner stops instead.
- Every result file records the git revision, the code hash, the declaration's hash and the
  lock file's hash.
- Scoring: `python continual/summarize_round4.py --heldout`. It needs all 20 seeds of all 10
  runner calls.
- **No verdict.** Scoring gives no verdict, and neither claim is established, if any run is
  missing, ended with an error, or recorded a disjointness violation, or if any record is
  not a held-out run of the frozen code under the declaration and one lock file (section 7).
  A run that was interrupted before it wrote its file may be run. A run that wrote an error
  record is not run again.

## 5. Rules

Means are over the 20 held-out seeds, unrounded. Both benchmarks must pass.

- **Claim 1 holds on held-out** if F1 of the frozen variant is at least 3.0 points above F1
  of baseline (a) and at least 3.0 above F1 of baseline (b), on Split-MNIST and on
  Permuted-MNIST, **and** the validity check for claim 1 passes on both.
- **Claim 2 holds on held-out** if the same is true with F2, and the validity check for
  claim 2 passes on both.
- **Validity check.** Claim 1: per benchmark, count the runs in which a floor of the final
  system on an old task is above that task's test accuracy. Claim 2: count the runs in
  which F2 is above the mean test accuracy on old tasks. More than 3 such runs out of 20 on
  a benchmark means the certificate failed there, and the claim is reported as failed
  whatever its margin.
- Each claim is reported on its own, with its own verdict. A result for claim 2 is never
  presented as a per-task floor.
- No rerun, no re-scoring with another bound, no change to the frozen variant afterwards.

## 6. Dev results this draft rests on (optimistic)

Means over dev seeds 0 to 4, in points. Wall seconds are per run, from the timing pass (one
process at a time, nothing else running).

| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s |
|---|---|---|---|---|---|---|
| Split-MNIST | frozen variant | 86.45 | 89.06 | 90.26 | 91.39 | 9.0 |
| Split-MNIST | baseline (a) for claim 1, 200 audit examples per task | 81.34 | 86.53 | 88.42 | 90.00 | 8.0 (dev run) |
| Split-MNIST | baseline (a) for claim 2, 50 audit examples per task | 75.85 | 87.54 | 90.56 | 91.58 | 7.9 (dev run) |
| Split-MNIST | baseline (b), `m2000_acc80` | 24.24 | 22.47 | 24.98 | 19.98 | 57.1 |
| Split-MNIST | baseline (b), `m0_acc65_literal200` | 24.76 | 23.86 | 24.97 | 19.97 | 1.6 |
| Permuted-MNIST | frozen variant | 91.44 | 94.34 | 94.83 | 94.95 | 170.3 |
| Permuted-MNIST | baseline (a) for claim 1, 100 audit examples per task | 80.79 | 90.76 | 92.41 | 92.82 | 186.0 (dev run) |
| Permuted-MNIST | baseline (a) for claim 2, 50 audit examples per task | 75.77 | 91.23 | 93.46 | 93.78 | 184.6 (dev run) |
| Permuted-MNIST | baseline (b), `m0_acc90` | 11.26 | 11.44 | 20.14 | 19.20 | 9.8 |
| Permuted-MNIST | baseline (b), `m0_acc65_literal200` | 11.76 | 12.04 | 20.14 | 19.20 | 15.6 |

- Rule 1 on dev: met. Smallest margin 5.11 points (Split-MNIST, over baseline (a)).
  Seed by seed, F1 minus baseline (a) on Split-MNIST is 6.08, 7.78, 3.89, 1.42, 6.37:
  standard error 1.11, so the mean is 1.9 standard errors above 3.00. On
  Permuted-MNIST: 11.21, 11.33, 9.57, 10.03, 11.14 (standard error 0.36).
- Rule 2 on dev: not met. F2 is 3.11 points above baseline (a) on Permuted-MNIST and 1.52 on
  Split-MNIST. On dev numbers alone, claim 2 is expected to miss on held-out.
- Floors above test accuracy on dev: 0 of 10 runs. Assertion fired: 0 of 10 runs.

These numbers are optimistic. The variant was chosen among five attempts on the same five
seeds. One dev seed on Split-MNIST (seed 3, F1 83.40) is below the bar of 84.34 on its own.

## 7. Code that is fixed

- Git revision at the freeze: `8b04f2b` (branch `claude/project-thread-6cclqc`).
- Code hash recorded by the runner (`code_sha256` over `arms.py`, `gate.py`, `data.py`,
  `run_dev.py`, `lid.py`, `arms_round3.py`, `run_round3.py`, `arms_round4.py`,
  `bounds_round4.py`, `run_round4.py`):
  `f0daae5e30674ce538b8947f05b9b1c3a7cfa2823cc0451109277968a9a7df92`.
  Every held-out result must carry this hash.
  The scoring code checks this, the declaration's hash and the lock file's hash in every
  record, and gives no verdict otherwise.
- Scoring code `summarize_round4.py`, SHA-256
  `a964e949a4f4f8393e8e19581eed0d23fa619aed30b82ea3e79e332089a4b45c`.
  The scoring code was tightened after the freeze (log note N7). The system's code and its
  hash did not change.
- Declaration `results/round4/DECLARATION.md`, SHA-256
  `3783446fe1b5d1ad5301eb94478316b281286769fc2c2100fdeecec901fd459d`.
- Environment of the dev runs: Python 3.12.14, torch 2.15.0, arm64, CPU.

## 8. Cost

No paid compute. CPU only. From the timing pass, all runs of one seed take about 83 s on Split-MNIST and about 527 s on Permuted-MNIST,
so the 20 held-out seeds take about 3.4 hours on the machine used here, one process at a time.

## 9. Limitations to carry into any report of the result

- **Permuted-MNIST reuses images.** Every task uses the same MNIST images under its own
  pixel order. An audit example of one task is the same image, differently permuted, as a
  training example of the other tasks (30,000 of 30,000 audit examples in the dev runs of
  the frozen variant). Audit examples are disjoint from training as (task, image) pairs,
  not as images. On Split-MNIST there is no such reuse.
- **Claim 2 on Permuted-MNIST assumes independent audit outcomes across tasks**, but two old
  tasks' audit sets share images (207 to 216 pairs of outcomes among 5,400 on dev seeds). If
  the two outcomes of one image were perfectly correlated, the 5% would be at most 5.67%;
  lowering F2 by 0.04 points would restore it. Claim 1 is not affected.
- **The audit pools are the same for dev and held-out seeds.** A held-out seed draws new
  audit examples from the pools the dev seeds drew from, and trains with new randomness. It
  does not test new pools. The MNIST test split is also the same.
- **The floors refer to the 1-bit system**, not to a model on raw pixels. On dev, with
  replay slots still charged at 785 bytes, 1-bit inputs cost 2.2 points of old-task test
  accuracy on Split-MNIST (87.77 with 1,621 slots against 89.93 with 1,500 on raw pixels)
  and 0.5 on Permuted-MNIST (91.95 with 1,243 slots against 92.41 with 1,000).
- **The memory count leaves out optimiser state** (Adam's moments, 3,827,280 bytes) for
  every arm including both baselines.
- **Two uncharged items are larger for the frozen variant than for baseline (a)**; see
  section 10, points 1 and 2.
- **Baseline (b) is a reimplementation** from the paper's text in a different architecture.
  It learns almost nothing after the first task here. Beating it means beating this
  reimplementation.
- **Small scale**: two MNIST benchmarks, one architecture.

## 10. Open points for the owner before locking

An independent check of the frozen result (log note N7) confirmed the dev numbers and raised
these. Each is a choice the declaration does not settle. Strike or change any of them
before locking.

1. **Outcome log, not charged.** The frozen variant keeps one bit per audit example and
   floor (correct or not) until the run ends: 1,125 bytes on Split-MNIST and
   4,125 on Permuted-MNIST. Section 4 of the declaration counts "per-example extras such as stored
   outputs". Charged, the variant is over the budget by 1,067 and 4,067 bytes
   (11 and 42 replay slots). Clopper-Pearson needs only the counts; the log exists so
   that other bounds can be scored, and nothing reads it during training. Log note N6 said
   before any attempt that it is not counted. Baseline (a) keeps no such log.
   Options: accept it as a record, or have it charged or removed. The second changes the
   variant's code and needs new dev runs before locking; round 4 did not make that change
   because the stop rule had ended the attempts.
2. **Example ids, not charged.** The harness holds each replay label with its example id as
   one 8-byte integer and charges 1 byte. Only the disjointness assertion reads the ids. The
   frozen variant has more replay slots, so it holds more: 90,006 uncharged bytes on
   Split-MNIST and 69,006 on Permuted-MNIST, against 7,000 and 7,000 for baseline (a).
3. **Baseline (b) is the higher of two configurations on held-out**, one of them the extra
   configuration that is not among the six declared. Section 10 of the declaration says the
   dev-best configuration. This draft's choice can only raise the bar.
4. **Tie.** On Split-MNIST two declared configurations of baseline (b) are exactly tied on
   dev (buffer 2000 with minimum accuracy 0.80 and 0.90). This draft runs the first.
5. **Validity check on the frozen variant only.** The baselines' counts are printed next to
   their floors but do not decide anything. On dev, baseline (a)'s bound for claim 2 was
   above its own test accuracy in 1 of 5 runs on Permuted-MNIST and 0 of 5 on Split-MNIST.
6. **Thin dev margin on Split-MNIST** (section 6). A held-out miss of rule 1 there is a
   realistic outcome.
