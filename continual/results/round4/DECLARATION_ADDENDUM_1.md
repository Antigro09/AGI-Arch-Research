# Round 4 declaration, addendum 1: four additions before the preregistration is locked

Written 2026-12-08 on branch `claude/project-thread-6cclqc` (PR 2), on top of `28037c9`, before
any code for these additions and before any run for them. `DECLARATION.md` is not edited and
still holds. Where this file and the declaration differ, this file says so and gives the
owner's instruction as the reason. After the first result under this addendum exists, this
file is not edited.

## 0. The owner's instruction, verbatim

> Before locking the preregistration:
> 1. Charge the outcome log and id bytes to the memory budget. Rerun the frozen variant on dev seeds and log it.
> 2. Add a control arm: uncertified replay with the same 1-bit rows at the same total memory. Report the certified variant's accuracy cost against it.
> 3. Add a non-binary benchmark: Split CIFAR-10, same rules. Declare it before running, and report it whether it helps or hurts.
> 4. Debug the lid reimplementation against the paper's own reported numbers. If you can't reproduce them, mark baseline (b) as not reproduced and make no claim of beating it.
> 5. Update PREREG_DRAFT.md with all of the above. Don't run held-out seeds, don't lock, don't merge.

Everything below runs on dev seeds 0 to 4 only. No held-out seed is run and no lock file is
written.

## A. Charged memory for the frozen variant

### What is charged from now on

Total memory stays 2000 examples, 1,570,000 bytes on the MNIST benchmarks. The variant now
pays for everything it stores about an example and about its audits:

| Item | Bytes | Held as |
|---|---|---|
| Pixels of a stored example at 1 bit per pixel | 98 | 98 bytes |
| Its label | 1 | 1 byte |
| Its example id (read only by the disjointness assertion) | 4 | one 4-byte unsigned integer |
| **A stored example, replay slot or audit example** | **103** | |
| Outcome log: 1 bit per audit example per floor | 75 per floor at 600 audit examples | packed bits |
| Count of correct audit examples per floor | 2 per floor | |

- The log and the counts are charged at their final size from the first task on: 15 floors on
  Split-MNIST (1,125 + 30 bytes), 55 on Permuted-MNIST (4,125 + 110 bytes).
- **Charged is what is held.** The arm stores labels in 1 byte and ids in 4 bytes. The code
  compares the bytes held with the bytes charged for every item and fails the run if more is
  held. A test checks this.
- An id needs 4 bytes because ids go up to 600,000 (task number times 60,000 plus the image
  index). Until now each replay label was held with its id as one 8-byte integer and
  charged 1 byte.
- Nothing else changes: 1 bit per pixel at threshold 128, 600 audit examples per task,
  Clopper-Pearson per task for claim 1, pooled Clopper-Pearson for claim 2, the same
  learner, settings and compute budget.

Replay slots that are left, by arithmetic, before any run:

| Benchmark | Audit bytes | Log and counts | Replay slots | Bytes used of 1,570,000 | Slots before charging |
|---|---|---|---|---|---|
| Split-MNIST | 309,000 | 1,155 | 12,231 | 1,569,948 | 12,858 |
| Permuted-MNIST | 618,000 | 4,235 | 9,201 | 1,569,938 | 9,858 |

### What is still not charged, and why

- **The two lookup tables of the disjointness assertion**: one flag per (task, image) pair
  for "was trained on" and one for "is an audit example". 600,000 bytes on Split-MNIST and
  1,200,000 on Permuted-MNIST as held. They are the checker, not the system. Their size
  depends on the data set, not on what a variant stores, and baseline (a) holds the same
  tables. This is a reading; the owner may strike it.
- **Live weights and optimiser state**, for every arm, as before (log note N6, point 7).
- The list of pool rows that were drawn is no longer kept by the arm. The runner recomputes
  it from the seed for its reports.

### Baseline (a) is not charged again

Its values stay the declared ones from the committed round-3 files. It holds 7,000 bytes of
replay ids and its audit ids uncharged. Leaving that as it is favours baseline (a).

### How the rerun is recorded

- Run name `b1_a600_r99_charged`, dev seeds 0 to 4, both MNIST benchmarks.
- Logged in `LOG.md` as **attempt 6**, made after the stop by the owner's instruction. It
  counts towards the 15 and towards "chosen among several attempts".
- **The charged variant replaces the frozen one, whatever its numbers.** Rule 1 and rule 2
  are evaluated on it as declared and reported. If rule 1 is no longer met on dev, that is
  the result. No further attempt is made to win it back.
- Attempt 5's runs stay in the repository as they are.

## B. Control arm: uncertified replay on the same 1-bit rows

- **What it is.** The harness's unchanged replay learner. The system reduces every input to
  1 bit per pixel, exactly as the variant does. Every byte of the budget goes to replay rows
  at 99 bytes each (98 for pixels, 1 for the label): 15,858 slots, 1,569,942 bytes.
- **What it does not have.** No audit sets, no example ids, no outcome log, no floors. It
  certifies nothing.
- **Same as the variant.** Model, training settings, compute budget, training data (never
  the audit pool), dev seeds.
- **Prediction** by the float model, as the harness's replay arm does. The variant predicts
  with 12-bit integer inference. The variant's own weights are also evaluated with the float
  forward pass (already recorded per run), so the cost of integer inference can be told
  apart from the cost of the memory and compute that certification takes.
- **Reported.** Accuracy over all tasks and over old tasks, control against variant, the
  difference per seed with its mean and standard error, and wall seconds per run. On every
  benchmark the variant runs on.
- The control is not a baseline in any rule.

## C. Split CIFAR-10

### Data

- File `cifar-10-binary.tar.gz` from `https://www.cs.toronto.edu/~kriz/cifar-10-binary.tar.gz`,
  170,052,171 bytes, MD5 `c32a1d4ab5d03f1284b67883e8d87530` as published on the CIFAR page.
- The binary version is read as raw bytes (one label byte and 3072 pixel bytes per image).
  Nothing in it is unpickled or executed. The loader checks the MD5 and a SHA-256 that is
  recorded when the file is first read.
- New loader file. `data.py` is not changed.

### Benchmark

- Five tasks of two classes in label order: airplane/automobile, bird/cat, deer/dog,
  frog/horse, ship/truck. Class-incremental: one 10-way head, no task identity at test time.
  This is `data.py`'s Split-MNIST construction on CIFAR-10.
- 10% of each task's training images are held back as the audit pool, with the same seed and
  procedure as `data.py`. 9,000 training images and 1,000 pool images per task.
- Test set: the CIFAR-10 test images of the task's classes, 2,000 per task.
- An input is 3,072 values from 0 to 255 (red, green and blue planes).

### Same rules

- Claims, F1, F2, 15 floors sharing the 5%, old tasks, dev seeds 0 to 4: as declared.
- Total memory: 2000 examples in bytes, 2000 x 3073 = 6,146,000.
- Model: the harness's MLP with 3,072 inputs (3072-400-400-10). Adam, learning rate 0.001,
  batch 128, 2 epochs per task, the harness's compute budget. Not tuned.
- Measured model: 12-bit quantised, exact integer inference.
- Audit examples are real pool rows, never trained on. The assertion is on.

### What is run

| What | Stored example | Audit per task | Replay slots | Bytes used of 6,146,000 |
|---|---|---|---|---|
| The variant, same recipe as on MNIST: 1 bit per input value (value at least 128), charged as in section A | 384 + 1 + 4 = 389 bytes | 600 | 12,796 | 6,145,799 |
| Baseline (a): the round-3 recipe on raw 8-bit inputs, ids not charged, as in round 3 | 3,073 bytes | 50, 100 and 200 | 1,750, 1,500 and 1,000 | 6,146,000 |
| Control of section B | 384 + 1 = 385 bytes | none | 15,963 | 6,145,755 |

- Baseline (a)'s value for a claim is the best of its three audit sizes on dev, as in the
  declaration (section 12, point 3).
- Baseline (b) is run on CIFAR only if section D ends in "reproduced".
- **Rule on CIFAR**: rule 1 is met there if the variant's F1 is at least 3.0 points above
  baseline (a)'s. Rule 2 the same with F2.
- **Nothing is tuned for CIFAR.** The threshold, the audit size and every setting are the
  MNIST ones. No second configuration is run after seeing a CIFAR result. A bug fix is
  logged and its runs redone.

### What the CIFAR result does

- It is reported whichever way it comes out: helps, hurts, or no difference.
- It does not change the frozen variant.
- The declared verdict (both MNIST benchmarks) is still stated on its own. Next to it the
  report states the verdict on all three benchmarks.
- Split CIFAR-10 goes into the held-out protocol of the draft whatever its dev result.

## D. Reproduction check for baseline (b)

### The paper's own numbers

The paper (arXiv 2512.01899, version 2) reports its Split-MNIST results only as a figure
(Fig. 3). The arXiv HTML page serves that figure as a vector file. On 2026-12-08 the values
were read from the file's coordinates by a script, using the axis ticks at 0 and 1. The
target is the class-incremental panel, the setting closest to this harness:

| After task | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| No buffer, accuracy averaged over tasks seen (100 runs) | 0.991 | 0.674 | 0.463 | 0.346 | 0.277 |
| No buffer, certificate | 0.878 | 0.595 | 0.410 | 0.308 | 0.248 |
| Small buffer of 1000 samples, accuracy (15 runs) | 0.996 | 0.843 | 0.718 | 0.566 | 0.455 |
| Small buffer, certificate | 0.844 | 0.714 | 0.579 | 0.448 | 0.380 |

The figure's 80% interval for the final no-buffer accuracy is 0.181 to 0.374.

### The paper's setting, as far as the text gives it

- Split-MNIST in five contexts, each one odd and one even digit, allocated at random per run.
  Class-incremental, 10 outputs.
- Network: 2 convolutional layers (8 channels, 5x5 kernels) and a dense layer.
- Training: learning rate 0.001, batch 64, 5 epochs, L2 regularisation 0.01, de-bias
  regularisation 0.01 with uniform noise.
- Box search: primal rate 0.33, dual rate 0.01, batch 400, 200 iterations, a box saved every
  20 iterations.
- Buffer variant: 200 samples per earlier task, target accuracy 0.65, at most 7 calls.

Not in the text: the size objective, the variables and the optimiser of the search, the
minimum accuracy, the stride, padding and pooling of the network, the optimiser for
training, the rule that picks a saved box, the data the certificate is computed on, and how
the buffer is filled.

### Procedure

1. The paper's setting is built in new files that reuse `lid.py`. `lid.py` and the `lid` arm
   are not changed during the search.
2. **Search.** At most 24 configurations of the unstated choices, 5 runs each (reproduction
   seeds 0 to 4, which pick the digit allocation and the training randomness of this check
   and are unrelated to the benchmark's seeds). A configuration's score is the largest
   absolute difference between its mean and the paper's over the 10 no-buffer numbers. The
   search stops at 24 configurations or at the first score of 0.05 or less.
3. **Confirmation, with no more tuning.** The best configuration on 20 new runs without a
   buffer (seeds 5 to 24) and on 15 new runs with the small buffer.
4. **Verdict.** Algorithm 1 is reproduced if all 10 no-buffer means of the confirmation runs
   are within 0.05 of the paper's. Algorithm 2 is reproduced if all 10 small-buffer means
   are. **Baseline (b) is "reproduced" only if both are.**
5. A bug found in `lid.py` on the way is fixed and logged whatever the verdict, and the
   baseline (b) runs it affects are redone.

0.05 is a fair width: the paper's own runs spread more than that, and a mean over 20 runs
is much steadier than one run.

### What follows from the verdict

- **Not reproduced.** Baseline (b) is marked "not reproduced" in the report and the draft.
  No claim of beating it is made anywhere. Its dev numbers stay in the tables under that
  label. The rules are then stated against baseline (a) only, and the draft says so.
- **Reproduced.** The choices that reproduce the paper are carried into the harness's `lid`
  arm. Baseline (b) is rerun on dev with them on every benchmark, including CIFAR, and the
  rules use the new values.

## E. Order of work

1. Commit and push this file alone.
2. Code for sections A, B and C with tests, and the reproduction check of section D.
3. Freeze the system's code, then run sections A, B and C on dev seeds under one code hash.
4. Log entries, scoring, report, and the updated `PREREG_DRAFT.md`. Push. No merge.

Wall seconds are reported next to every accuracy and floor, from runs made one at a time.

## F. Readings chosen where the instruction left a choice

1. **"Id bytes" means the id of every stored example**, replay and audit, at 4 bytes. The
   report so far counted replay ids only.
2. **The assertion's lookup tables are not charged** (section A).
3. **Baseline (a) is not charged again** (section A).
4. **The rerun is attempt 6**, not a note, because it is a different variant.
5. **The control predicts with the float model**, since integer inference exists only to
   make the certificate exact.
6. **"Same rules" on CIFAR** means the declared metric, bounds, error split, seeds, learner
   settings and a budget of 2000 examples in bytes. The input layer is wider because the
   images are larger.
7. **The reproduction target is the class-incremental panel of Fig. 3**, with a tolerance of
   0.05 on every point of both curves, for both algorithms.
8. **CIFAR-10 is downloaded** from its authors' page because the instruction needs it. The
   file, its size and its checksum are stated above.
