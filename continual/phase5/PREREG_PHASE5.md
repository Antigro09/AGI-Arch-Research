# Phase 5 preregistration: head-to-head with Provably Safe Model Updates (PSMU)

STATUS: LOCKED

Locked 2026-12-21 by Anthony himself (decision card, 06:38 UTC: "Lock both: t1=5, t2=14"), after
seeing the dev results (seeds 70-74). Text below is the draft (`PREREG_PHASE5_DRAFT.md`, commit
`c990b1c`) unchanged except this header and the "Lock" section at the end. Nothing in the method,
the code or the rule changed after dev. A miss is reported as a miss.

```json
{"t1": 5.0, "t2": 14.0, "K1_claimed": true, "K2_claimed": true}
```

---

## 1. Question

PSMU (Elmecker-Plakolm, Fasterling, Sosnin, Tsay, Wicker, arXiv 2512.01899) searches, after each
task, for a box of weights (one interval per parameter) inside which every model keeps a set
accuracy on that task, then trains the next task inside the box. Its certificate is the worst
accuracy over the box. It stores no data in its main variant; its buffer variant stores images.

On PSMU's own Split-MNIST protocol (their task split, their CNN, their training recipe):

1. **At PSMU's memory.** With the bytes of one PSMU box (49,432) as our whole budget, is our
   mean final old-task floor above PSMU's, once PSMU's certificate is made a valid population
   bound?
2. **At our memory.** With 1,570,000 bytes (round 4's budget) for both, PSMU's buffer variant
   spending the bytes its own way plus our audit, is our floor above PSMU's?
3. **How optimistic is the released certificate?** Their released runner fits the box on the test
   images and reports the worst case on those same images. By how much does that number exceed
   a valid floor from the same run?

**The central design question is memory parity** (section 10, Q1). PSMU without a buffer holds
49 KB; we hold 1.57 MB. Comparing those two numbers directly (29.4 against 87.1, as the project
notes do) compares memory, not methods. This draft therefore claims both parity rows, one at each
side's budget, and reports the unmatched comparison only as context.

## 2. What we already know (code read and run)

From the authors' repository (`github.com/leoelm/ProvablySafeModelUpdates`, MIT, commit
`1aa3f5a`; cloned at run time, never committed):

- `scripts/run_mnist_cil.py` calls `trainer.compute_rashomon_set(test, ...)` after each task.
  `src/interval_utils.py` (around lines 411-460) draws the 400 certificate images from the
  dataset passed in, optimises the box on batches from the same dataset, and returns the worst
  case accuracy over the box on those 400 images. **The released certificate is in-sample on
  test images. The code has no finite-sample term**; the paper mentions Hoeffding.
- `get_mnist_tasks(seed)`: 5 class-incremental tasks, each one random even and one random odd
  digit; train/val 0.8/0.2 of the MNIST training file, split with a fixed seed 42.
- `get_mnist_model`: two 5x5 conv layers (8 channels, then 1) and a 576-to-10 dense layer,
  6,179 parameters. A box is 2 x 4 bytes x 6,179 = **49,432 bytes**.
- Buffer variant (`scripts/mnist_buffer_run.py`, `BufferTrainer`): carves held-out images out of
  each task's training set; when a new task's accuracy is below 0.65 (class-incremental), it
  refits the box on k buffered images per old task and retrains with them, up to 7 times. Every
  one of those decisions, and early stopping, reads **test** accuracy.
- Phase 1 ran their unmodified class-incremental runner on seeds 0-4
  (`continual/results/phase1/external_psmu/`): final mean accuracy 27.68% against the paper's
  27.7% (its Fig. 3). Mean of the four old-task certificates 29.35% (in-sample, test images).

## 3. Code, data and sandboxing

- `setup5.sh` clones PSMU at `1aa3f5a` into `.local-psmu/` and builds `.venv-psmu` (Python 3.12,
  their pinned requirements without `pre-commit` and `scienceplots`). Both are gitignored.
- `common5.py`: their tasks as MNIST image ids, the partition below, the 1-bit codec,
  Clopper-Pearson, and the byte layouts. `run_ours5.py`: arms U and Ubox. `run_psmu5.py`: arms
  P1 and P2, driving their `IntervalTrainer` and `BufferTrainer`. `score5.py`: dev summary,
  threshold rule, confirmatory verdict. Tests: `continual/tests/test_phase5.py`.
- **Partition, per run seed s and task t** (`common5.partition`, fixed now):
  - val order = `default_rng([20261221, s, t, 1])` permutation of task t's val images;
  - audit (U, Ubox, P2) = first `a` of the val order; **U and P2 audit the same images**;
  - verification = the rest of the val order;
  - fit (P1, P2) = first 400 of `default_rng([20261221, s, t, 2])` permutation of task t's
    training images: the box is fit on these instead of on test;
  - P1 certificate sample = all of task t's val images (about 2,400).
- The test file is used by no arm for anything but measured accuracy, and by the validity check.

## 4. Arms (all on PSMU's protocol, CPU, float32)

| Arm | Learner | Inputs | Memory held | Certificate |
|---|---|---|---|---|
| **P1** | Their `IntervalTrainer`, MNIST config unchanged, no buffer | raw | one box, 49,432 B, no images | worst case over the box on task t's ~2,400 val images, computed right after the box search while task t's data is at hand; Clopper-Pearson at 0.05/4 |
| **P2** | Their `BufferTrainer`, MNIST buffer config, class-incremental loop | 1-bit | box 49,432 + 4 x 2,937 buffered images + audit, 1,569,940 of 1,570,000 B | our write-only audit (600 per task, same images as U), CP at 0.05/15 |
| **U** | Their CNN and recipe + reservoir replay of 1-bit images (64 new + 64 replayed per step) | 1-bit | 12,231 replay slots + audit 600/task, charged as round 4 | write-only audit, CP at 0.05/15 |
| **Ubox** | Same as U | 1-bit | 49,432 B: 389 replay slots + audit 18/task | same as U |

Details fixed now:

- **Their recipe** (for U, Ubox; P1 and P2 use their trainers): seed-fixed initialisation from
  `get_mnist_model(seed)`, Adam lr 0.001 with a fresh optimiser per task, batch 64, 5 epochs,
  cross-entropy + L2 0.01 + de-bias 0.01 (their regularisers).
- **Audit size rule** (`common5.audit_per_task`): the frozen round-4 variant's share of its budget
  in audit (600 x 5 x 103 / 1,570,000 = 19.68%), split over 5 tasks. Gives 600 at 1,570,000 B
  and 18 at 49,432 B. Not tuned. At 18 images, a floor can't exceed 72.8 (18 of 18 at 0.05/15):
  **Ubox carries a hard ceiling, P1 does not** (its ceiling is about 99.8).
- **P1's certificate is valid at zero storage.** Right after the box search for task t, every
  saved checkpoint box is scored on task t's val images, and only the counts are kept. The box
  their projection ends on during task t+1 (chosen on training batches, never on val) picks the
  count. Later boxes are searched inside it and training is projected into them, so the count
  bounds the accuracy of every later model. At the end, the run checks that the final weights lie
  inside each certifying box; a task that fails the check gets floor 0. P1 is given 0.05/4, not
  0.05/15, because it makes only 4 statements. Both choices favour PSMU.
- **P2's departures from their script, all forced by validity:** decisions and early stopping on
  the task's verification images (val minus audit) instead of test; box fit on 400 training
  images instead of test; per-task buffer 2,937 images (slots // 4), k = 419 per call
  (S // 7), at most 7 calls (their large-buffer setting). Inputs reduced to 1 bit so the buffer
  and audit cost the same bytes as U's: P2 and U then differ only in the learner. The buffer is
  held as float tensors inside their code and charged at its 1-bit size (the images are exactly
  binary).
- **The last task gets no PSMU certificate** (no box is searched after it), so every F1 below is
  the mean over the 4 old tasks.
- **Bytes not counted for anyone:** model weights, the run's checker tables, P1's copy of each
  certifying box kept only for the containment check.

## 5. Gate G-R (already met) and dev

- **Gate G-R:** their unmodified runner reproduces their Fig. 3 final mean accuracy within 2
  points. Met by the Phase 1 records (27.68 against 27.7, seeds 0-4, commit `1aa3f5a`). Not rerun.
- **Dev: seeds 70 to 74**, all four arms (`run_dev5.sh`), after Anthony's go-ahead. Dev results
  set t1 and t2 by the rule in section 6 and nothing else. Nothing in the method is changed after
  dev; if a dev run crashes, the fix and its reason are written into the lock.

## 6. Claims (confirmatory, seeds 700 to 719, means over seeds, unrounded)

F1 = mean over old tasks (1-4) of the final system's floors, in points.

- **K1 (PSMU's memory):** mean over seeds of F1(Ubox) - F1(P1), paired by seed, is at least t1.
- **K2 (our memory):** mean over seeds of F1(U) - F1(P2), paired by seed, is at least t2.
- **K3 (validity):** for each of U, Ubox, P1 and P2, at most 3 of 20 runs have a final old-task
  floor above that task's measured test accuracy.

### Thresholds t1 and t2: rule fixed now, values set from dev

`t_k = max(0, floor(mean dev diff_k - max(4.0, 3 x sd_k)))`, sd over the 5 dev seeds (ddof 1),
the Phase 3 rule. K_k is claimed only if its dev mean diff is above 4.0; otherwise it is reported
and decides nothing. If the dev diff for K1 is negative, the paper says PSMU wins at its own
memory, in those words.

### Reported, not claimed

1. **Released-style optimism:** P1's in-sample certificate (worst case on the 400 fit images,
   their kind of number) minus P1's valid floor, mean over seeds. And the Phase 1 records'
   released number (29.35, test images) next to P1's valid floor.
2. **Unmatched context:** U against P1 (1,570,000 B against 49,432 B). Labelled unmatched.
3. Final accuracy (all tasks, old tasks) of every arm; P2's buffer calls per task; P2's final-box
   worst case on its audit images; P1's containment check and which box was selected.
4. Verification-set check for U and Ubox (floors above accuracy on val images outside the audit).
5. The project's own harness on its own Split-MNIST (phase 0, MLP, 87.08): different benchmark
   and network, context only.

### Not claimed

- **Scope of the guarantee.** PSMU's box certifies every model inside it, including future
  updates that stay inside. Ours certifies only the models it audited, at the time points it
  audited. Neither dominates; the paper must say so.
- Anything on CIFAR-10 (their `notebooks/cifar10_resnet_all.ipynb`), task- or domain-incremental
  MNIST, or PSMU's LLM experiments.
- That the 1-bit codec is free. U and P2 both use it; P1 does not need it (it stores nothing).

## 7. Confirmatory procedure

After the lock: `run_confirmatory5.sh` (refuses to start unless the lock says `STATUS: LOCKED`),
then `score5.py --confirmatory`. **No verdict** if any of the 80 runs is missing, is a smoke run,
ended with an error, carries a different code hash or PSMU commit. A run that errors is not
rerun. A miss is reported as a miss.

## 8. What each outcome means (decided now)

- **K1 and K2 pass:** our floor is higher at either side's memory, on PSMU's own benchmark and
  network. The paper can say "at matched bytes".
- **K2 passes, K1 fails or is unclaimed:** we win only when given room to store data. The paper
  says PSMU is the better choice under about 50 KB, and that our advantage is memory spent well,
  not a better certificate.
- **K1 passes, K2 fails:** PSMU's learner uses a large buffer better than plain replay. Report it.
- **K3 fails for P1:** our fix of their certificate is wrong or the containment check missed
  something; K1 is void until explained.
- **K3 fails for U or Ubox:** our floors are invalid on this protocol; nothing is claimed.

## 9. Runtime (estimates, not measured on the Mac)

Smoke timings in the container (5% of one epoch): U 8 s, Ubox 7 s, P1 56 s, P2 537 s (box
searches don't shrink with the smoke). Full runs, guessed: P1 6-10 min (Phase 1 runs took
333-544 s), U and Ubox 10-15 min, P2 30-90 min. Dev, 4 workers: about 2-3 hours. Confirmatory,
80 runs: about 8-12 hours on the Mac CPU.

## 10. Questions for Anthony before the lock

1. **Memory parity (central).** Claim both rows, K1 at 49,432 B and K2 at 1,570,000 B
   (recommended)? Or only K2 (PSMU raised to our budget), or only K1?
2. **Who locks t1 and t2?** You, after seeing dev; or Claude, by the rule in section 6 with no
   other freedom (as in Phase 3).
3. **Go-ahead for dev** on your Mac (their MIT code, seeds 70-74, about 2-3 hours, CPU).
4. Optional: a raw-input P2 (their native 8-bit inputs, 8x fewer buffered images at the same
   bytes) as a reported row, to show the codec is not what decides K2. Adds about 3 hours.

## 11. Code that will be fixed at the lock

`common5.py`, `run_ours5.py`, `run_psmu5.py` (hash recorded in every result as `code_sha256`),
`score5.py`, `setup5.sh`, `run_dev5.sh`, `run_confirmatory5.sh`. The lock records the commit and
the hash.

## 12. Lock

- **Answers to section 10.** Q1: both rows claimed (K1 at 49,432 B, K2 at 1,570,000 B). Q2: Anthony
  locks, after seeing dev. Q3: dev approved and run. Q4: raw-input P2 not run.
- **Dev (seeds 70-74, run on Anthony's Mac CPU 2026-12-20 23:26 to 2026-12-21 00:14 EST, 20 of 20
  runs exit 0, code_sha256 `9b9085ee0d941479e30acab797afe0694150b4ac3dd1c025f79c4ee1af1c106d`,
  PSMU `1aa3f5a`):** F1 U 87.66, Ubox 49.18, P1 23.72, P2 43.64. diff1 mean 25.46 (sd 6.80) gives
  t1 = floor(25.46 - 20.41) = 5; diff2 mean 44.02 (sd 9.86) gives t2 = floor(44.02 - 29.59) = 14.
  Both above 4.0, so both claimed. Validity: 0 runs over for every arm. P1 containment failures: 0.
  P1 in-sample minus valid certificate: +1.18. Full record: `continual/results/phase5/dev/DEV_SUMMARY.json`.
- **Known before confirmatory (write it in the paper):** our floors win through retained accuracy,
  not a tighter certificate (Ubox floor 49.2 vs its old-task accuracy 81.6; P1 floor 23.7 vs 29.4).
- **Confirmatory:** seeds 700-719, `run_confirmatory5.sh`, scored by `score5.py --confirmatory`
  against this file. The code hash above must match every confirmatory record.
