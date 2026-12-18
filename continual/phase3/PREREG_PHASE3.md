# Phase 3 preregistration: head-to-head with CoP2L at matched memory

STATUS: LOCKED

Locked 2026-12-18 by Claude, on Anthony's delegation, before any confirmatory run (seeds 500 to
519) and before any read of the audit pool. Body (sections 1 to 10) is the draft as of commit
f8e187e, unchanged except this header and section 0.

## 0. Lock record

**Delegation.** Anthony, 2026-12-18 ~05:55Z: "yes lock and patch and run". ~05:57Z: "i am going
to sleep, when u get the thresholds, lock them. i lock them ahead of time". So the thresholds
below were set by Claude with the section 6 rule, not chosen by Anthony after seeing them. The
paper must disclose this.

**Section 10 answers.** Q2 (patch and run their code) and Q3 (lock) answered as above. Q1
(score CoP2L at delta 0.05, report 0.01 alongside) and Q4 (CIFAR-100 10 tasks only) were not
answered explicitly; the recommended options are taken. Dev shows delta 0.01 vs 0.05 changes
CoP2L's F1 by about 0.01 points, so Q1 does not move K1.

**Gate G-R (section 5), dev seeds 40 to 42, CoP2L uncached on CPU: PASS.** Mean FAA 72.08 vs
published 73.49 (tolerance 2.0; 1.41 below). len(full_dataset) = 50000 in all 3 seeds. Old-task
bytes read by the final bound: 110,621,854 / 110,508,153 / 109,567,815. The first gate attempt
on mps trained at chance; it is kept in gate/logs (seed_40_mps_failed.log, partial json) and was
rerun on CPU.

**P2 equivalence (cached vs uncached C0, seeds 40 to 42): PASS.** Mean FAA difference -0.72
(tolerance 1.0), cached lower in all 3 seeds by 0.4 to 1.1; mean F1(delta 0.05) difference -0.17
(tolerance 2.0). So the confirmatory C0 and C1 run on cached features (`"cached": true`). The
paper must report the consistent cached shortfall.

**Dev (seeds 40 to 44, cached C, role dev).** F1(C1) - F1(C0, delta 0.05): mean +41.08, sd 0.54,
above 4.0, so K1 is claimed. t1 = floor(41.08 - max(4, 1.62)) = 37. E1 F1: 67.52 (sd 1.12) at
1,536,500 B and 72.88 (sd 0.12) at 6,146,000 B, so t4 = 63 and 68. K2 (2.0) and K3 (3 of 20)
are fixed by section 6.

```json
{"K1_claimed": true, "t1": 37.0, "t4": {"1536500": 63.0, "6146000": 68.0}, "cached": true}
```

---

## 1. Question

CoP2L (Comeau, Bazinet, Germain, Subakan, arXiv 2503.10503) is the closest rival. It gives
non-vacuous, simultaneous upper bounds on each task's true error for continual learners with
frozen DINO encoders. On its own benchmark, Split CIFAR-100 in 10 class-incremental tasks with
a frozen DINO ViT-S/8:

1. **Memory.** How many bytes of old-task training data does CoP2L read to compute its final
   old-task bounds, against its declared 2,000-image buffer?
2. **Certificate, same learner, same declared bytes.** Run CoP2L's own learner and swap its
   certificate for our write-only audit, paid inside the same 6,146,000-byte budget. Is the
   final old-task floor at least as high as CoP2L's own floor, when CoP2L is allowed its
   retained data?
3. **Price.** What does paying for the audit inside the budget cost CoP2L's learner in accuracy?
4. **Our pipeline on their encoder.** Does Phase 1's pipeline (ER-ACE head, 4-bit codes, 25%
   audit) carry over to the DINO ViT-S/8 encoder, which is self-supervised and has a different
   architecture from anything used so far?

## 2. What we already know (code read, not run)

From `algorithms/CoP2L_algorithm.py` in the authors' zip, class `CoP2L_dino`:

- Line 490 stores `self.adapted_dataset._datasets[0]` as `self.full_dataset`, with the comment
  "Store complete dataset of every task in a variable".
- Lines 689-714: after each task, for every earlier task j, the complement set (task j's training
  points outside both compression sets) is updated and kept.
- Lines 729-766: for every earlier task j, the current model is run on
  `full_dataset.subset(complement_set_list[j])`, and that error goes into
  `kl_bound_for_update(..., delta=0.01)`. The bound divides delta by the number of tasks seen.
- `class_incremental_cifar100_10_tasks_benchmark.py`: `mem_size: 2000`, `k_add: 4` (ViT),
  `num_epochs: 2`, `lr: 0.001`, `momentum: 0.9`, `train_mb_size: 256`, images resized to 64x64,
  encoder `torch.hub.load('facebookresearch/dino:main', 'dino_vits8')` (384-d).

**Prediction, fixed now (fact F):** the final bound computation reads at least 100 MB of old-task
training images. About 45,000 images x 3,073 bytes is about 138 MB. The declared buffer is
2,000 x 3,073 = 6,146,000 bytes. If F fails (it reads under 10 MB), section 2.3a of the plan
is wrong, and the paper's framing must change before anything else is written.

**Defect in the released scripts, found while reading:** the CIFAR-100 10-task and 20-task and
Tiny ImageNet 40-task scripts are copies of the CIFAR-10 script. They have `num_classes=10`,
`num_exp=5` and `fixed_class_order = np.arange(10)`. As released, they can't produce the
paper's CIFAR-100 numbers. Patch P0 (section 3) fixes this. That's why gate G-R exists.

## 3. Code, patches and sandboxing

Their code runs from a separate virtual environment with their pinned `requirements.txt`
(avalanche-lib 0.6.0), in its own directory, never from inside this repository. Before the
first run, Claude reads every file that the CIFAR-100 10-task CoP2L path imports. It downloads
DINO weights from GitHub through torch.hub and CIFAR-100 through Avalanche, and nothing else is
expected.

| Patch | What it changes | Why |
|---|---|---|
| P0 | In `class_incremental_cifar100_10_tasks_benchmark.py`: `num_classes=100`, `num_exp=10`, `fixed_class_order=np.arange(100)` | Makes the script the benchmark the paper describes |
| P0b | Same file: accept `-d mps` so the Apple GPU can be used (their script only knows `cuda` or `cpu`) | Compute only; no change to the method |
| P1 | Instrumentation only: log `len(full_dataset)`; for every bound, log `complement_error`, both compression-set sizes, `dataset_size`, `c_star_list`, `k`; log the number of distinct old-task training indices read by each bound computation; log per-task test accuracy after every task; log wall time | Fact F, and lets us recompute their bound at delta = 0.05 without rerunning |
| P2 | Only if one run of C0 takes more than 30 min: replace the on-the-fly DINO forward with features cached once (their transform has no augmentation, and the encoder is in eval mode, so outputs are the same up to float rounding). Implemented in `run_cop2l.py --cached` without editing their files: the dataset yields cached features and their `self.dino` becomes the identity (C0) or the int4 encode-decode (C1) | Compute. **Equivalence check (amended 2026-12-18, before any gate result existed):** cached C0 on seeds 40-42 against the gate's uncached seeds 40-42: mean FAA within 1.0 point and mean CoP2L F1 (delta 0.05) within 2.0 points. The original per-seed tolerance (FAA within 0.1, every bound within 0.005) was replaced because CoP2L's greedy compression loop amplifies float-rounding differences and device changes, so even two uncached runs of one seed need not agree that closely. If the check fails, P2 is dropped and every C run is uncached. |
| P3 (arm C1 only) | Hold out the audit pool from the stream; insert quantise-then-decode after DINO on every forward (training, buffer, complement, test, audit); shrink the raw-image buffer to the bytes left after the audit; after each task, score the audit and store hit/miss outcomes | Turns CoP2L's learner into C1 (section 4) |

Patches are applied by `continual/phase3/patch_cop2l.py` (P0, P0b and P1 written 2026-12-18; it edits their files by
anchored replacement and refuses to run if an anchor is missing or the zip's SHA-256 differs from
`94ec3ca84c0c85a8d5162926c48280d0e1f976dfed648b9c7796a983fefd48e7`, the hash of the copy read for this draft).

## 4. Data, encoder and arms

- **Benchmark:** Split CIFAR-100, class-incremental, 10 tasks of 10 classes in label order, one
  100-way head, no task identity at test time.
- **Encoder:** DINO ViT-S/8, frozen, eval mode, inputs resized to 64x64 and normalised with mean
  0.5 and std 0.5, exactly as in their script. It is self-supervised on ImageNet without labels.
  That is still outside data, so state it.
- **Roles:** Phase 1's split, seed 20261211: audit pool of 50 per class, never trained on; dev
  val of 45 per class; train 405 per class (dev) or 450 per class (confirmatory).
- **Bytes:** a raw image is 3,072 bytes plus a 1-byte label. A 4-bit code of a 384-d feature is
  192 bytes plus 1. The quantiser is fitted on task 1's training features (per-dimension min and
  max), and its tables are charged. Ledger rules are Phase 1's `budget.py`.

| Arm | Learner | Stored | Certificate | Trains on (confirmatory) |
|---|---|---|---|---|
| **C0** | CoP2L, P0+P1(+P2), their hyperparameters | 2,000 raw images (6,146,000 B) **plus the retained old-task data its bound reads (counted by P1, reported in bytes)** | CoP2L's bound | all 500 per class, as published |
| **C1** | CoP2L learner, P0-P3, same hyperparameters | Audit: 500 codes per task (capped at the pool, as in Phase 1) = 965,000 B; quantiser tables; the rest of 6,146,000 B as raw images (about 1,684) | Our write-only audit, one-sided Clopper-Pearson at 0.05/55, all 55 floors simultaneous | 450 per class |
| **E0** | ER-ACE linear head on cached DINO ViT-S/8 features, Phase 1 track-B settings unchanged (lr 0.01, 50 epochs/task, flip augmentation, reservoir buffer of int4 codes) | Buffer only, no audit | none | 450 per class |
| **E1** | as E0 | 25% audit share as int4 codes (capped at 500 per task), the rest buffer | Our audit, 0.05/55 | 450 per class |

E0 and E1 run at both budgets, 1,536,500 and 6,146,000 B. C0 and C1 run at 6,146,000 B only,
which is CoP2L's own operating point.

**CoP2L floor.** For each task j, floor = 100 x (1 - bound_j) on the final model. The claimed
number recomputes their bound at **delta = 0.05**, from the logged quantities with their own
`kl_bound_for_update`, so the confidence level matches ours. That favours them: a larger delta
gives a tighter bound. Their published delta = 0.01 is reported too. Ours stays at 0.05/55 over
all time points, which is stricter than their union over tasks at one time. That favours them
again, deliberately.

## 5. Gate G-R: reproduce CoP2L before anything else (dev, seeds 40 to 42)

C0 with P0+P1 on CIFAR-100 10 tasks, ViT, three seeds, scored on the test file. This is a
reproduction check, and as in Phase 1's G0 it reads the test file for C0 only.

- **Pass:** the 3-seed mean FAA is within 2.0 points of their reported 73.49 (Table 9), and
  `len(full_dataset)` is 50,000.
- **Device note (2026-12-18, before any gate result):** the first gate attempt on the Apple GPU
  (`-d mps`) trained at chance: seed 40's accuracy on the classes seen so far fell to 0-3% from task 2
  on, while the same seed through the same code on the CPU with cached features learned normally
  (FAA 70.9), and DINO outputs on mps and CPU agree to 3e-6. So the gate and every uncached run use
  the CPU. The device is not part of the method. The partial mps file is kept under `gate/logs/`.
- **Fail:** stop Phase 3 and report. Anthony decides whether to contact the authors. No arm is
  retuned to rescue the gate.

## 6. Claims (confirmatory, seeds 500 to 519, means over seeds, unrounded)

A value exactly at a threshold meets it. Each claim stands alone. No claim is rescued by another.

| ID | Claim | Rule |
|---|---|---|
| **F** | Fact, not statistics | P1's count of old-task training bytes read by C0's final bound computation is at least 100,000,000 B in every one of the 20 runs |
| **K1** | Certificate | mean final old-task floor F1(C1, ours) - F1(C0, CoP2L at delta 0.05) >= t1 |
| **K2** | Price | FAA(C0) - FAA(C1) <= 2.0 |
| **K3** | Validity | C1: at most 3 of 20 runs with any final floor above that task's test accuracy. Same rule for E1 at each budget |
| **K4** | Floor on their encoder | F1(E1) >= t4 at each budget |

"Old task" means tasks 1 to 9 after task 10. FAA is the final average accuracy over all 10 tasks
on the test file.

### Thresholds t1 and t4: rule fixed now, values set from dev

Dev: seeds 40 to 44 (C0, C1, E0, E1), role `dev`. Train on 405 per class, with audit and
reference from the 45-per-class val split. C0 trains as published, since its certificate uses
its own data.

- t1 = max(0, floor(mean dev diff - max(4.0, 3 x sd of the diff across dev seeds)))
- t4 = max(0, floor(mean dev F1(E1) - max(4.0, 3 x sd)))
- **If the dev mean diff for K1 is at or below 4.0 points, K1 is not claimed.** It becomes a
  reported comparison, and that change is recorded in the lock before any confirmatory run. A
  K1 that dev can't support is not tested on the confirmatory seeds and hoped for.

### Reported, not claimed

- FAA of E1 vs C0. This is our pipeline against theirs, but the learners differ, so it's not a
  claim.
- **Budget-honest CoP2L:** the bound CoP2L gives for task t at the end of task t, when task t's
  data is legitimately present, against our floor for task t at the same moment. This is the
  only certificate CoP2L can issue inside its buffer. It says nothing about the final model.
- CoP2L at its published delta = 0.01, per-task floors, CoP2L's own validity count (runs with
  1 - bound above test accuracy), all wall times.
- E0/E1 at 1,536,500 B.

### Not claimed

- Anything about Tiny ImageNet, the 20-task split or ResNet-50. Their scripts for those have
  the same defect, and a separate preregistration would cover them.
- That CoP2L's bound is wrong. Fact F is about memory, not correctness.

## 7. Confirmatory procedure

After the lock: seeds 500 to 519, every cell once, by a queue script that skips existing
result files. A run killed before writing its result is restarted from the start with the same
seed, and the restart is logged. After the lock: no threshold change, no added or dropped arm,
seed or patch. Scoring by `score_phase3.py`, written and committed before the lock.

## 8. What each outcome means (decided now)

- **F and K1 hold:** in budget, our certificate is tighter than CoP2L's out-of-budget one on
  their own learner and benchmark. This is the headline.
- **F holds, K1 fails or isn't claimed:** CoP2L's bound is tighter, but only by keeping old
  data. The paper reports the cost of staying in budget, in floor points, honestly. It's a
  weaker paper, still publishable as a trade-off.
- **F fails:** the "budget-honest" framing is withdrawn. Phase 3 is then just a comparison
  study.
- **K2 fails:** the audit costs CoP2L's learner more than 2 points. Report it. The claim of a
  cheap audit is then limited to linear heads on cached features.
- **K3 fails:** stop and look for a bug before writing anything. Phases 1 and 2 had none in any
  claimed cell.

## 9. Runtime (estimates, not measured)

- C0 and C1: unknown on this Mac. CoP2L recomputes DINO features on every forward. Their
  RTX 4090 times are 820 s for the 20-task CIFAR-100 ViT run. The dev pass measures it first.
  - Without P2: perhaps 1 to 2 h per run on MPS, so 40 confirmatory runs take about 40 to 80 h.
    Too long; that's why P2 exists.
  - With P2: perhaps 5 to 15 min per run on CPU, so about 4 to 10 h.
- E0 and E1: Phase 1's track B took 1.8 min per run per worker. 20 seeds x 2 arms x 2 budgets
  = 80 runs, under 1 h on 8 workers. DINO feature extraction is a one-time cost, about 15 to
  30 min.
- Dev (5 seeds of everything plus G-R): about the same as one quarter of the confirmatory.

## 10. Questions for Anthony before the lock

1. **delta:** score CoP2L at delta = 0.05, recomputed to match ours, with their 0.01 reported
   alongside? (Recommended: yes.)
2. **Patches:** OK to apply P0 to P3 to their code, and to run their code on your Mac in its
   own environment, after Claude has read every file it imports? (Needed for any comparison.)
3. **Lock:** do you lock t1 and t4 yourself after the dev numbers, as in Phase 2? (Recommended:
   yes.)
4. **Scope:** CIFAR-100 10 tasks only for this preregistration, with Tiny ImageNet in a later
   one? (Recommended: yes, given an April CoLLAs deadline.)
