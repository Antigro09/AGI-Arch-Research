# Round 4 preregistration (DRAFT, not locked)

STATUS: DRAFT

This is a draft for the owner. It is not the lock file and nothing here has been run on
held-out seeds. To approve it, the owner copies this file to `continual/PREREG_R4.md`,
reviews it, and in a separate commit replaces the status line above with a line that reads
exactly `STATUS: LOCKED` and nothing else. The runner refuses held-out seeds until such a
line exists. A sentence that mentions the phrase, like this one, does not count.

Nothing below may change after locking. A miss is reported as a miss.

This draft replaces the draft of commit `28037c9`. It follows `DECLARATION.md` and
`DECLARATION_ADDENDUM_1.md`. Section 11 lists what changed and why.

## 1. What is tested

Two claims, each with its own rule. They are never merged.

- **Claim 1 (per-task floors, shared 95%).** For each run, one floor per task seen, after
  every task: 15 floors on Split-MNIST and on Split CIFAR-10, 55 on Permuted-MNIST. All floors of a
  run hold at once with probability at least 95%, each computed at 0.05 divided by the
  number of floors. **F1** is the mean, over old tasks, of the final system's floors.
- **Claim 2 (one bound on the average).** One 95% lower bound on the unweighted mean of the
  final system's true accuracy over old tasks. **F2** is that bound. It is not a per-task
  floor and says nothing about any single task.

The frozen variant is tested against baseline (a) at matched total memory (2000 examples in
bytes) on three benchmarks: Split-MNIST and Permuted-MNIST, which the declaration names, and
Split CIFAR-10, which addendum 1 added. An uncertified control is run next to it and is
not part of any rule. Baseline (b) is not tested against (section 3).

## 2. Frozen variant

Run configuration `b1_a600_r99_charged` on the two MNIST benchmarks and `b1_a600_r385_charged` on
Split CIFAR-10: one recipe, two input sizes. Frozen on 2026-12-08 after attempt 6 of the round-4 log.

- The system reduces every input to 1 bit per value (value at least 128) before the model
  sees it: training rows, replayed rows, audit rows and test rows.
- Learner: the harness's unchanged replay learner. MLP with 784 inputs on MNIST and 3,072
  on CIFAR, then 400-400-10. Adam, learning rate 0.001, batch 128, 2 epochs per task, the
  harness's compute budget.
- Measured model: the current weights, 12-bit quantised, exact integer inference.
- 600 held-out audit examples per task, drawn once from the task's audit pool by a
  generator that does not depend on the learner, never trained on, only counted. The
  disjointness assertion is on. A run in which it fires records the violation in place of a
  result, and the command stops; scoring then gives no verdict.
- **Every stored byte is charged.** A stored example, audit or replay, costs its packed
  values, 1 label byte and 4 bytes for its example id. The outcome log costs 1 bit per audit
  example and floor, and each floor's count 2 bytes. The arm holds exactly these bytes and
  a run fails if it holds more.
- Bounds: Clopper-Pearson per task for claim 1; pooled Clopper-Pearson (with the guard in
  `bounds_round4.py`) for claim 2.

| Benchmark | Budget, bytes | Bytes per stored example | Replay slots | Replay rows | Audit examples | Outcome log | Counts | Total charged |
|---|---|---|---|---|---|---|---|---|
| Split-MNIST | 1,570,000 | 103 | 12,231 | 1,259,793 | 309,000 | 1,125 | 30 | 1,569,948 |
| Permuted-MNIST | 1,570,000 | 103 | 9,201 | 947,703 | 618,000 | 4,125 | 110 | 1,569,938 |
| Split CIFAR-10 | 6,146,000 | 389 | 12,796 | 4,977,644 | 1,167,000 | 1,125 | 30 | 6,145,799 |

## 3. Baseline, control, and what is not compared

- **Baseline (a): the round-3 arm** at its dev-best audit size for each claim.
  - Split-MNIST: 200 audit examples per task for claim 1 and 50 for claim 2 (the unchanged round-3 arm).
  - Permuted-MNIST: 100 audit examples per task for claim 1 and 50 for claim 2 (the unchanged round-3 arm).
  - Split CIFAR-10: 200 audit examples per task for claim 1 and 200 for claim 2 (the round-3 recipe on raw 8-bit inputs through the round-4 arm, because the round-3 arm is fixed to 784 inputs).
  Baseline (a) is not charged for its example ids (7 bytes per replay slot), as in round 3.
  That is in its favour.
- **Control: uncertified replay on the same 1-bit rows.** The same learner, every byte of the
  budget in replay rows, no audit examples, no ids, no log, no floors. It is run on every
  benchmark and reported as the accuracy cost of certification. It is not in any rule.
- **Baseline (b), `lid` (arXiv 2512.01899), is NOT REPRODUCED and is not run on held-out.**
  The reimplementation could not be brought to the numbers the paper reports
  (`lid_reproduction/NOTES.md`). No claim of beating it is made, on dev or on held-out.
  Its dev numbers stay in `SUMMARY.md` as a record of the reimplementation.

## 4. Seeds and commands

Held-out seeds 100 to 119 (20 seeds), each run once. The exact commands are in
`continual/results/round4/heldout_commands.sh`: 11 runner calls and one scoring call.

- Results go to `continual/results/round4/heldout/`. An existing held-out result is never
  replaced; the runner stops instead.
- Every result file records the git revision, the code hash, the hashes of the declaration
  and of the addendum, and the lock file's hash.
- Scoring: `python continual/summarize_round4.py --heldout`. It needs all 20 seeds of all 11
  runner calls.
- **No verdict.** Scoring gives no verdict, and neither claim is established, if any run is
  missing, ended with an error, or recorded a disjointness violation, or if any record is
  not a held-out run of the frozen code under the declaration, the addendum and one lock
  file (section 7). This includes the runs on Split CIFAR-10 and the control runs.
  A run that was interrupted before it wrote its file may be run. A run that wrote an error
  record is not run again.

## 5. Rules

Means are over the 20 held-out seeds, unrounded.

- **Claim 1 holds on held-out** if F1 of the frozen variant is at least 3.0 points above F1
  of baseline (a) on Split-MNIST and Permuted-MNIST, **and** the validity check for claim 1
  passes on both. These are the two benchmarks of the declaration.
- **Claim 2 holds on held-out** if the same is true with F2 and the validity check for
  claim 2.
- **Split CIFAR-10 is stated next to each verdict**, whichever way it comes out: whether the
  same rule is met there, and whether it is met on all three benchmarks. The addendum says
  the CIFAR result does not replace the declared verdict. Whether a claim should need all
  three is an open point for the owner (section 10, point 1).
- **Validity check.** Claim 1: per benchmark, count the runs in which a floor of the final
  system on an old task is above that task's test accuracy. Claim 2: count the runs in
  which F2 is above the mean test accuracy on old tasks. More than 3 such runs out of 20 on
  a benchmark means the certificate failed there, and the claim is reported as failed there
  whatever its margin.
- **Cost of certification** is reported per benchmark: the control's accuracy minus the
  variant's, over all tasks and over old tasks. It decides nothing.
- Each claim is reported on its own, with its own verdict. A result for claim 2 is never
  presented as a per-task floor.
- No rerun, no re-scoring with another bound, no change to the frozen variant afterwards.

## 6. Dev results this draft rests on (optimistic)

Means over dev seeds 0 to 4, in points. Wall seconds are per run, from runs made one process
at a time. They include the harness measuring test accuracy after every task, which is slower
for the audited arms (integer inference) than for the control (`logs/16_wall_breakdown.txt`).

| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s |
|---|---|---|---|---|---|---|
| Split-MNIST | frozen variant | 87.58 | 90.09 | 91.26 | 92.12 | 9.1 |
| Split-MNIST | baseline (a) for claim 1, 200 audit examples per task | 81.34 | 86.53 | 88.42 | 90.00 | 7.9 |
| Split-MNIST | baseline (a) for claim 2, 50 audit examples per task | 75.85 | 87.54 | 90.56 | 91.58 | 7.6 |
| Split-MNIST | control (certifies nothing) | none | none | 92.09 | 92.72 | 1.1 |
| Permuted-MNIST | frozen variant | 91.24 | 94.16 | 94.60 | 94.75 | 171.7 |
| Permuted-MNIST | baseline (a) for claim 1, 100 audit examples per task | 80.79 | 90.76 | 92.41 | 92.82 | 165.3 |
| Permuted-MNIST | baseline (a) for claim 2, 50 audit examples per task | 75.77 | 91.23 | 93.46 | 93.78 | 166.6 |
| Permuted-MNIST | control (certifies nothing) | none | none | 94.93 | 95.04 | 9.4 |
| Split CIFAR-10 | frozen variant | 11.09 | 13.09 | 14.09 | 25.72 | 25.7 |
| Split CIFAR-10 | baseline (a) for claim 1, 200 audit examples per task | 4.88 | 6.66 | 8.39 | 20.19 | 21.9 |
| Split CIFAR-10 | baseline (a) for claim 2, 200 audit examples per task | 4.88 | 6.66 | 8.39 | 20.19 | 21.9 |
| Split CIFAR-10 | control (certifies nothing) | none | none | 14.07 | 25.50 | 1.7 |

- **Rule 1 against baseline (a) on dev: met on the two declared benchmarks; met on Split
  CIFAR-10; met on all three.** F1 minus baseline (a), seed by seed:
  - Split-MNIST: 6.62, 8.54, 4.21, 6.08, 5.72. Mean 6.24, standard error 0.70: 4.6 standard errors above 3.00.
  - Permuted-MNIST: 11.61, 10.63, 9.87, 9.65, 10.49. Mean 10.45, standard error 0.34: 21.8 standard errors above 3.00.
  - Split CIFAR-10: 9.04, 2.82, 6.82, 6.70, 5.66. Mean 6.21, standard error 1.01: 3.2 standard errors above 3.00.
- **Rule 2 against baseline (a) on dev: not met on the two declared benchmarks; met on Split
  CIFAR-10; not met on all three.** F2 minus baseline (a), seed by seed:
  - Split-MNIST: 3.88, 1.74, 2.82, 1.28, 3.04. Mean 2.55, standard error 0.47: 1.0 standard errors below 3.00.
  - Permuted-MNIST: 3.52, 2.51, 0.97, 3.19, 4.46. Mean 2.93, standard error 0.58: 0.1 standard errors below 3.00.
  - Split CIFAR-10: 10.95, 2.32, 6.20, 5.90, 6.76. Mean 6.43, standard error 1.37: 2.5 standard errors above 3.00.
- Certification costs this much accuracy over all tasks (control minus variant): Split-MNIST +0.61; Permuted-MNIST +0.29; Split CIFAR-10 -0.22.
- Runs in which a floor of the frozen variant is above test accuracy on dev: Split-MNIST 0 of 5, Permuted-MNIST 0 of 5, Split CIFAR-10 0 of 5.
  Runs with F2 above mean old-task test accuracy: Split-MNIST 0 of 5, Permuted-MNIST 0 of 5, Split CIFAR-10 1 of 5.
- The disjointness assertion fired in 0 of 15 runs of the frozen variant.

These numbers are optimistic. On the MNIST benchmarks the variant's design was chosen among
five attempts on the same five seeds, and attempt 6 is that design with its memory charged.
On Split CIFAR-10 one configuration was run, with nothing tuned.

## 7. Code that is fixed

- Git revision of the dev runs of the frozen variant: `a5333a6` (branch `claude/project-thread-6cclqc`).
- Code hash recorded by the runner (`code_sha256` over `arms.py`, `gate.py`, `data.py`, `run_dev.py`, `lid.py`, `arms_round3.py`, `run_round3.py`, `arms_round4.py`, `bounds_round4.py`, `run_round4.py`, `data_cifar.py`):
  `b61c07fd354556cedac07f7701269bfef8c9ca7a83cdea4d33a1cbd64d8393ce`.
  Every held-out result must carry this hash. The scoring code checks it in every record,
  with the hashes of the declaration and the addendum, and the hash of the lock file as it
  is when the scoring runs. It also checks that each record is the run its folder says it
  is and that no run is over a budget. It gives no verdict otherwise. So the lock file must
  not change after the held-out run.
- Scoring code `summarize_round4.py`, SHA-256
  `7d64c09258f58001e75f1b1669664dec890b78a7bc061b0e3f9cdef2563402f9`.
- Declaration `results/round4/DECLARATION.md`, SHA-256
  `3783446fe1b5d1ad5301eb94478316b281286769fc2c2100fdeecec901fd459d`.
- Addendum `results/round4/DECLARATION_ADDENDUM_1.md`, SHA-256
  `3677f1bd90c67a1547637dcb8077d34be93187ef33585f0718fd69e0fb9a1ec0`.
- CIFAR-10 data file `cifar-10-binary.tar.gz`: 170,052,171 bytes, MD5 `c32a1d4ab5d03f1284b67883e8d87530`,
  SHA-256 `c4a38c50a1bc5f3a1c5537f2155ab9d68f9f25eb1ed8d9ddda3db29a59bca1dd`. The loader refuses any other file.
- Environment of the dev runs: Python 3.12.14, torch 2.15.0, arm64, CPU.

## 8. Cost

No paid compute. CPU only. One seed takes about 26 s on Split-MNIST, 513 s on Permuted-MNIST, 49 s on Split CIFAR-10,
so the 20 held-out seeds take about 3.3 hours on the machine used here, one process at a time.

## 9. Limitations to carry into any report of the result

- **Permuted-MNIST reuses images.** Every task uses the same MNIST images under its own
  pixel order. An audit example of one task is the same image, differently permuted, as a
  training example of the other tasks (30,000 of 30,000 audit examples in the dev runs of
  the frozen variant). Audit examples are disjoint from training as (task, image) pairs,
  not as images. On Split-MNIST and Split CIFAR-10 there is no such reuse.
- **Claim 2 on Permuted-MNIST assumes independent audit outcomes across tasks**, but two old
  tasks' audit sets share images (207 to 216 pairs of outcomes among 5,400 on dev seeds;
  `logs/07_audit_image_overlap.txt`, which depends only on the seed and the audit size). If
  the two outcomes of one image were perfectly correlated, the 5% would be at most 5.67%;
  lowering F2 by 0.04 points would restore it. Claim 1 is not affected.
- **The audit pools are the same for dev and held-out seeds.** A held-out seed draws new
  audit examples from the pools the dev seeds drew from, and trains with new randomness. It
  does not test new pools. The test splits are also the same.
- **The floors refer to the 1-bit system**, not to a model on raw inputs.
- **The control shows what certification costs in accuracy** (section 6). The control
  certifies nothing, so this is the price of having floors at all.
- **The memory count leaves out optimiser state** (Adam's moments) and the two lookup tables
  of the disjointness check (600,000 bytes on Split-MNIST, 1,200,000 bytes on Permuted-MNIST, 500,000 bytes on Split CIFAR-10), for every arm.
- **Baseline (a) is this project's own earlier arm.** With baseline (b) not reproduced, the
  held-out run compares the variant with no method from outside the project.
- **Small scale**: three benchmarks, one architecture. On Split CIFAR-10 the model is an MLP.
  Accuracy over all tasks on dev there: frozen variant 25.72, control 25.50,
  baseline (a) 20.19 (200 audit examples per task); chance is 10.00.

## 10. Open points for the owner before locking

Each is a choice the declaration and the addendum do not settle. Strike or change any of
them before locking.

1. **Which benchmarks decide a claim.** This draft keeps the declared verdict on the two MNIST
   benchmarks and states Split CIFAR-10 next to it. On dev, rule 1 is met on the two and met on
   Split CIFAR-10; rule 2 is not met on the two and met on Split CIFAR-10. The owner may want a claim to need all
   three. The scoring prints both verdicts, so this is a choice of wording, to be made before locking.
2. **No outside baseline.** Baseline (b) is not reproduced and is left out of the held-out
   run. Options: accept that; keep it in the run as a labelled record with no claim; or
   wait for the authors' code or another published method.
3. **The disjointness check's lookup tables are not charged** (addendum, section A). Charging
   them would put every audited arm over the budget, baseline (a) included. An exact check
   that needs no table is possible, because ids are stored with the examples, and is slower.
4. **Baseline (a) is not charged for its ids.** Charged, it would lose replay slots. Leaving
   it as it is favours the baseline.
5. **Validity check on the frozen variant only.** The baselines' counts are printed next to
   their floors but do not decide anything.
6. **Margins within two standard errors of the 3.00 bar on dev**: rule 2 on Split-MNIST (+2.55, 1.0 standard errors below 3.00); rule 2 on Permuted-MNIST (+2.93, 0.1 standard errors below 3.00).
   A held-out result on the other side of the bar is a realistic outcome for these.
7. **Claim 2 is not expected to hold.** Rule 2 is not met on dev on the two declared benchmarks.
   The owner may prefer to preregister claim 1 only.
8. **A weak spot in `lid.py` is reported and not patched.** A box search can end with no saved
   box, and the model is then unprotected for the next task. No committed run met it. A patch
   is proposed in `lid_reproduction/NOTES.md`. With baseline (b) out of the run it decides
   nothing here; whether to patch the baseline is the owner's call.
9. **The ids of stored audit examples are charged, though nothing reads them.** The
   disjointness check uses its lookup tables. The charge is 4 bytes for each of the 600 audit
   examples per task and it only costs the frozen variant replay rows. Dropping the charge
   would be a new variant, so it is kept.
10. **A margin of exactly 3.00 points.** The rule is "at least 3.0". A margin that is 3.00 on
    paper can come out a hair under 3.00 in floating point and read as not met. The rule code
    is unchanged since the declaration. The owner may want to say how such a tie is read.

## 11. What changed since the draft of commit `28037c9`

The owner asked for four things before locking. Each was declared in
`DECLARATION_ADDENDUM_1.md` before its runs.

1. **The outcome log and the id bytes are charged** (old open points 1 and 2). The frozen
   variant is now attempt 6. It has fewer replay slots than attempt 5 had.
2. **A control arm was added**: uncertified replay on the same 1-bit rows at the same total
   memory. It is in the held-out run and in no rule.
3. **Split CIFAR-10 was added** to the dev runs and to the held-out run, with the same rules
   and nothing tuned.
4. **Baseline (b) was checked against its paper's numbers and could not be reproduced.** It is
   marked not reproduced, taken out of the held-out run, and no claim of beating it is made.
   Old open points 3 and 4, which were about its configurations, no longer apply.
5. The code hash, the scoring hash and the commands changed with the above. No held-out seed
   was run under either draft.
