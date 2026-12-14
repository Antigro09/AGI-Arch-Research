# Certified per-task floors in continual learning: full results packet (Phase 0 and Phase 1)

This file is self-contained. It is written to be pasted into an assistant that has no
other context. It contains every experiment, setup, formula, locked threshold, number,
interpretation and caveat. Part I is Phase 1 (Split CIFAR-100). Part II is Phase 0 (MNIST),
reproduced in full at the end.

Rules for whoever writes the paper from this:
- Every number below is final. Do not round a miss into a pass or change a threshold.
- Nothing here is machine-checked. Never write "formally verified", "Lean-verified" or
  "machine-checked". The guarantee is a pen-and-paper argument.
- The contribution is the storage lever on the certified floor, not accuracy.
- Units: accuracies and floors are in percentage points. "(x.xx)" after a mean is the
  standard error over seeds.

---

# PART I. Phase 1: Split CIFAR-100

## 1. The idea in three sentences

A continual learner keeps a small memory. If part of that memory holds held-out "audit"
examples per task that are never trained on, then after training we can count how many
the final model gets right and turn that count into a lower bound ("floor") on its true
accuracy on each old task that holds with 95% confidence for all tasks at once. The floor
gets higher when the audit set is larger, so storing audit examples in a compact form
(4-bit codes of frozen features instead of float32) buys a higher certified floor from the
same number of bytes.

## 2. Formulas

**Setting.** T = 10 tasks. After task k the deployed system is a fixed classifier h_k.
For each pair j <= k the quantity certified is p_{k,j} = P_{(x,y) ~ D_j}[h_k(x) = y], the
accuracy of h_k on the distribution D_j of task j's training-file images. There are
N = T(T+1)/2 = 55 such pairs.

**Audit set.** Task j has a audit examples drawn without replacement from a pool of 500
images of task j that no arm ever trains on. Which a images are used is fixed by the run
seed before the run: the first a entries of `numpy.random.default_rng([seed, 11, j]).permutation(500)`.
K_{k,j} = number of those a examples h_k classifies correctly.

**Floor (one-sided Clopper-Pearson lower bound).**

    L_{k,j} = CP_delta(K_{k,j}, a),   delta = alpha / N = 0.05 / 55 = 0.000909

    CP_delta(0, n) = 0
    CP_delta(k, n) = sup { q in [0,1] : P(Binomial(n, q) >= k) <= delta }     for k >= 1
                   = the delta-quantile of Beta(k, n - k + 1)

**Guarantee (Proposition 1).** If (C1) the audit examples of task j are independent draws
from D_j given everything that determines the models, (C2) nothing in training reads an
audit example or an audit outcome, (C3) N, alpha and the split alpha/N are fixed before the
run, and (C4) the design does not depend on the audit sample, then

    P( L_{k,j} <= p_{k,j} for all 55 pairs at once ) >= 1 - alpha = 0.95.

Proof idea: for one pair, exact Clopper-Pearson coverage gives P(L > p) <= delta because
K is Binomial(a, p) given the models; a union bound over 55 pairs gives 55 * delta = alpha.
Audit sets are drawn without replacement from a finite pool, which is treated as i.i.d.
sampling from D_j (the pool itself being a sample of D_j).

**Headline metric F1.** The mean of the final floors over the nine old tasks, in points:

    F1 = (100 / 9) * sum_{j=0..8} L_{9,j}

**Final average accuracy (FAA).** Mean over the 10 tasks of the final model's
class-incremental accuracy on the CIFAR-100 test file (1,000 images per task, 100-way).

**What a floor of a given size costs (pure arithmetic, at delta = 0.05/55):**

| True accuracy on the audit items | Floor with n = 100 | Floor with n = 500 |
|---|---|---|
| 40% | 25.3 | 33.2 |
| 50% | 34.3 | 43.0 |
| 60% | 44.0 | 53.0 |
| 80% | 65.2 | 73.9 |

**Byte accounting (every stored byte is charged).**

    raw image = 3,072 bytes, label = 1 byte, DER++ logits = 400 bytes (100 float32)
    512-d feature: float32 = 2,048 bytes, 4-bit code = 256 bytes
    "buffer 500" of the literature  = 500 * 3,073 = 1,536,500 bytes
    "buffer 2000"                   = 6,146,000 bytes
    "buffer 5000"                   = 15,365,000 bytes

    audit items per task:  a = min( floor( rho * B / (T * s_audit) ), 500 ),  rho = 0.25
    replay buffer items:   M = floor( (B - fixed - T * a * s_audit) / s_replay )

where B is the budget, s_audit and s_replay are bytes per stored item including its label,
and "fixed" is the quantiser tables (8 bytes per feature dimension = 4,096 bytes) plus an
8-byte counter. The frozen encoder (44.7 MB) is shared by all frozen-feature arms and is
reported, not charged. The trainable model is reported, not charged, in all arms.

**4-bit quantiser.** Per feature dimension d: lo_d and hi_d are the min and max over task
1's training features only; scale_d = (hi_d - lo_d) / 15; code = clamp(round((z_d - lo_d) /
scale_d), 0, 15); decode = code * scale_d + lo_d. Fitted once, then frozen.

**Matched inference.** In the frozen-feature arms the head always sees decode(encode(E(x))),
in training, at test time and on the audit. So the deployed system's answer on a stored
audit code is exactly its answer on that image, and the floor is about the deployed system.

## 3. Benchmark and protocol

- Split CIFAR-100, class-incremental: 10 tasks of 10 classes in label order, one 100-way
  head, no task identity at test time.
- Data roles, fixed by seed 20261211 before any run: audit pool = 50 training images per
  class (500 per task), never trained on; dev validation = 45 per class; dev training =
  405 per class. Confirmatory runs train on 450 per class (everything except the pool) and
  are scored on the test file.
- From-scratch arms ("track A"): ResNet-18 for CIFAR (3x3 stem, no max-pool, 11.2M
  parameters), the X-DER / Mammoth protocol: SGD, 50 epochs per task, batch 32 plus replay
  batch 32, learning rate 0.03 divided by 10 at epochs 35 and 45 and reset each task,
  random crop (padding 4) and horizontal flip, momentum 0, weight decay 0, reservoir buffer.
  Methods: ER-ACE (claimed) and DER++ with alpha 0.1, beta 0.5 (reported).
- Frozen-feature arms ("track B"): a frozen ResNet-18 encoder producing 512-d features, a
  trainable linear head (51,300 parameters), ER-ACE on the head, learning rate 0.01, 50
  epochs per task, flip augmentation only, reservoir buffer of codes.
  - Main encoder: torchvision ResNet-18 trained with labels on ImageNet-1k, images
    upsampled from 32x32 to 224x224.
  - Control encoder (no outside data): this project's CIFAR ResNet-18 trained from scratch
    on task 1 only (405 images per class, 10 classes, 50 epochs), then frozen. One encoder
    per run seed.
- Hardware and software: Apple M5 Max, PyTorch 2.15.0, MPS for from-scratch runs, CPU for
  frozen-feature runs, Python 3.12.14.

## 4. Everything that was run, in order

1. **Gate G0, baseline reproduction (seeds 0 to 2).** Rule written before the runs: the
   3-seed mean of DER++ and ER-ACE must be within 2.0 points of the published numbers
   (X-DER, Boschini et al., Table I) at buffers 500 and 2000. Passed.

   | Method | Buffer | Ours (3-seed mean) | Published | Difference |
   |---|---|---|---|---|
   | DER++ | 500 | 36.48 | 38.25 | -1.77 |
   | DER++ | 2000 | 51.93 | 53.63 | -1.70 |
   | ER-ACE | 500 | 38.28 | 38.75 | -0.47 |
   | ER-ACE | 2000 | 50.41 | 49.72 | +0.69 |
   | Fine-tune (1 seed) | 0 | 9.43 | 9.43 | 0.00 |
   | Joint (1 seed) | all | 73.41 | 70.44 | +2.97 |

   DER++ is about 1.7 points low in both cells. The public Mammoth reference code run on
   the same machine gives 34.88 and 52.34 (seed 0), so the gap is between this machine and
   the published number, not between this harness and the reference code. State it.

2. **Prior art re-check.** The public code of "Provably Safe Model Updates" (arXiv
   2512.01899, github.com/leoelm/ProvablySafeModelUpdates, commit 1aa3f5a) was run on
   Split-MNIST class-incremental, seeds 0 to 4. It reproduces its own paper: mean accuracy
   over seen tasks 0.992, 0.672, 0.465, 0.346, 0.277 (paper 0.991, 0.674, 0.463, 0.346,
   0.277); first-task certificate 0.870 (paper 0.878); final mean certificate 0.235 (paper
   0.248). Its certificate is a deterministic statement about 400 fixed test images holding
   for every model in a parameter box. Ours is a statistical bound on accuracy over the
   task's distribution. They are different objects. It has not been run on CIFAR-100, and
   no head-to-head number exists.

3. **Dev stage (dev seeds 10 to 12, validation split only; audit pool and test file never
   read).** 903 frozen-feature runs per encoder (methods class-mean, ER, ER-ACE, DER++;
   storage float32, 8-bit, 4-bit, 1-bit; audit share 0, 10, 25, 50%; three budgets), and 12
   from-scratch runs (seed 10). The configuration and all thresholds were chosen from
   these. Dev numbers of the chosen configuration appear beside each claim in section 5.

4. **Preregistration lock.** `continual/phase1/PREREG_PHASE1.md`, commit ec5520f, pushed
   before any confirmatory run. Code refuses the audit pool and seeds above 99 without it.

5. **Confirmatory stage (seeds 100 to 119, each cell run once).** 20 control encoders,
   480 frozen-feature runs, 80 from-scratch ER-ACE runs, 20 from-scratch DER++ runs. Scored
   once by the scoring script committed with the lock. No code or threshold changed after
   the lock.

## 5. The locked claims and the results

A claim holds only if every part holds at both budgets. A value exactly at a threshold
passes. Validity (part of every claim): at most 3 of 20 runs may have any final old-task
floor above that task's accuracy on the test file.

| Claim | Part | Budget (bytes) | Result | Locked rule | Dev value | Verdict |
|---|---|---|---|---|---|---|
| B (ImageNet encoder) | Lever: F1(codes) - F1(float32 audit) | 1,536,500 | 49.82 - 25.93 = +23.89 | >= 10.0 | +23.7 | PASS |
| B | Price: FAA(no audit) - FAA(audited) | 1,536,500 | 62.21 - 61.38 = 0.83 | <= 2.0 | 0.8 | PASS |
| B | Replay: FAA(candidate) - FAA(class means) | 1,536,500 | 61.38 - 53.42 = +7.96 | >= 3.0 | +7.6 | PASS |
| B | Validity | 1,536,500 | 0 of 20 | <= 3 | | PASS |
| B | Lever | 6,146,000 | 60.61 - 48.40 = +12.20 | >= 5.0 | +10.4 | PASS |
| B | Price | 6,146,000 | 65.42 - 65.16 = 0.26 | <= 2.0 | 0.4 | PASS |
| B | Replay | 6,146,000 | 65.16 - 53.42 = +11.74 | >= 3.0 | +10.7 | PASS |
| B | Validity | 6,146,000 | 0 of 20 | <= 3 | | PASS |
| B-control (no outside data) | Lever | 1,536,500 | 21.72 - 7.35 = +14.37 | >= 5.0 | +13.2 | PASS |
| B-control | Price | 1,536,500 | 32.78 - 31.89 = 0.89 | <= 2.0 | 0.8 | PASS |
| B-control | Validity | 1,536,500 | 0 of 20 | <= 3 | | PASS |
| B-control | Lever | 6,146,000 | 29.60 - 19.53 = +10.07 | >= 4.0 | +9.0 | PASS |
| B-control | Price | 6,146,000 | 35.00 - 34.78 = 0.22 | <= 2.0 | below 0 | PASS |
| B-control | Validity | 6,146,000 | 0 of 20 | <= 3 | | PASS |
| A (from scratch, ER-ACE) | Price | 6,146,000 | 49.83 - 47.22 = 2.61 | <= 5.0 | 3.2 | PASS |
| A | Floor F1 | 6,146,000 | 24.84 | >= 18.0 | 26.2 | PASS |
| A | Validity | 6,146,000 | 0 of 20 | <= 3 | | PASS |
| A | Price | 15,365,000 | 56.08 - 54.14 = 1.94 | <= 4.0 | 1.6 | PASS |
| A | Floor F1 | 15,365,000 | 38.61 | >= 30.0 | 39.7 | PASS |
| A | Validity | 15,365,000 | 0 of 20 | <= 3 | | PASS |

**All three claims hold.**

The arms, defined:
- B0: nearest class mean on frozen features, no replay, no audit.
- B1: ER-ACE with float32 feature replay, no audit (latent replay).
- B2: ER-ACE with 4-bit code replay, no audit.
- B3 (the candidate): B2 plus 25% of the bytes as 4-bit audit codes.
- B4 (the control that isolates the lever): B3 with the audit stored as float32 features.
  Same bytes for the audit, so 8 times fewer audit items.
- Track A audited arm: ER-ACE from scratch with 25% of the bytes as raw audit images.
  Features cannot be stored here because the network keeps changing, so a stored feature
  would go stale.

Text that is part of claim B and must travel with its accuracy numbers: the encoder was
trained with labels on ImageNet-1k, which contains most CIFAR-100 concepts. The accuracy
of every arm in claim B depends on that pretraining. With the control encoder that saw no
outside data, the same system reaches 31.9% and 34.8%.

## 6. Full descriptive tables (confirmatory; computed after scoring; they decide nothing)

<!--TABLES-BEGIN-->
### Track B arms (mean (SE) over 20 seeds; FAA on test file)

| Encoder | Budget | Arm | Audit items/task | Buffer items | FAA | F1 | Mean final floor, all tasks | Min final floor | Old-task test acc | Old-task audit acc |
|---|---|---|---|---|---|---|---|---|---|---|
| imagenet | 1,536,500 | B0 class means, no audit | 0 | 0 | 53.42 (0.00) |  | |  | 53.80 (0.00) |  |
| imagenet | 1,536,500 | class means + code audit | 149 | 0 | 53.42 (0.00) | 42.35 (0.29) | 41.72 (0.25) | 34.20 (0.53) | 53.80 (0.00) | 55.33 (0.29) |
| imagenet | 1,536,500 | B1 float32 replay, no audit | 0 | 749 | 55.62 (0.09) |  | |  | 54.60 (0.13) |  |
| imagenet | 1,536,500 | B2 4-bit replay, no audit | 0 | 5962 | 62.21 (0.08) |  | |  | 62.73 (0.09) |  |
| imagenet | 1,536,500 | B3 4-bit replay + 4-bit audit (candidate) | 149 | 4472 | 61.38 (0.09) | 49.82 (0.30) | 49.32 (0.29) | 42.86 (0.49) | 61.82 (0.10) | 62.83 (0.29) |
| imagenet | 1,536,500 | B4 4-bit replay + float32 audit | 18 | 4527 | 61.47 (0.08) | 25.93 (0.76) | 25.97 (0.72) | 12.96 (0.85) | 61.89 (0.08) | 62.35 (0.90) |
| imagenet | 6,146,000 | B0 class means, no audit | 0 | 0 | 53.42 (0.00) |  | |  | 53.80 (0.00) |  |
| imagenet | 6,146,000 | class means + code audit | 500 | 0 | 53.42 (0.00) | 48.62 (0.00) | 48.00 (0.00) | 42.37 (0.00) | 53.80 (0.00) | 55.67 (0.00) |
| imagenet | 6,146,000 | B1 float32 replay, no audit | 0 | 2999 | 60.20 (0.09) |  | |  | 60.34 (0.09) |  |
| imagenet | 6,146,000 | B2 4-bit replay, no audit | 0 | 23898 | 65.42 (0.06) |  | |  | 66.36 (0.07) |  |
| imagenet | 6,146,000 | B3 4-bit replay + 4-bit audit (candidate) | 500 | 18898 | 65.16 (0.05) | 60.61 (0.08) | 59.71 (0.08) | 51.64 (0.28) | 66.07 (0.06) | 67.44 (0.07) |
| imagenet | 6,146,000 | B4 4-bit replay + float32 audit | 74 | 17998 | 65.00 (0.05) | 48.40 (0.31) | 47.63 (0.29) | 37.59 (0.81) | 65.92 (0.05) | 66.96 (0.31) |
| task1 | 1,536,500 | B0 class means, no audit | 0 | 0 | 20.04 (0.07) |  | |  | 20.56 (0.07) |  |
| task1 | 1,536,500 | class means + code audit | 149 | 0 | 20.04 (0.07) | 11.53 (0.15) | 11.40 (0.15) | 3.23 (0.27) | 20.56 (0.07) | 19.81 (0.20) |
| task1 | 1,536,500 | B1 float32 replay, no audit | 0 | 749 | 23.53 (0.11) |  | |  | 23.36 (0.12) |  |
| task1 | 1,536,500 | B2 4-bit replay, no audit | 0 | 5962 | 32.78 (0.11) |  | |  | 33.97 (0.11) |  |
| task1 | 1,536,500 | B3 4-bit replay + 4-bit audit (candidate) | 149 | 4472 | 31.89 (0.11) | 21.72 (0.25) | 21.07 (0.23) | 13.25 (0.46) | 32.98 (0.11) | 32.89 (0.29) |
| task1 | 1,536,500 | B4 4-bit replay + float32 audit | 18 | 4527 | 31.93 (0.08) | 7.35 (0.30) | 7.19 (0.31) | 0.84 (0.16) | 33.01 (0.10) | 32.25 (0.66) |
| task1 | 6,146,000 | B0 class means, no audit | 0 | 0 | 20.04 (0.07) |  | |  | 20.56 (0.07) |  |
| task1 | 6,146,000 | class means + code audit | 500 | 0 | 20.04 (0.07) | 15.16 (0.10) | 14.94 (0.10) | 5.71 (0.17) | 20.56 (0.07) | 20.04 (0.11) |
| task1 | 6,146,000 | B1 float32 replay, no audit | 0 | 2999 | 30.89 (0.12) |  | |  | 31.82 (0.12) |  |
| task1 | 6,146,000 | B2 4-bit replay, no audit | 0 | 23898 | 35.00 (0.10) |  | |  | 36.35 (0.11) |  |
| task1 | 6,146,000 | B3 4-bit replay + 4-bit audit (candidate) | 500 | 18898 | 34.78 (0.10) | 29.60 (0.15) | 28.52 (0.14) | 18.86 (0.29) | 36.15 (0.10) | 36.10 (0.16) |
| task1 | 6,146,000 | B4 4-bit replay + float32 audit | 74 | 17998 | 34.59 (0.10) | 19.53 (0.25) | 18.90 (0.24) | 10.21 (0.54) | 35.93 (0.11) | 35.28 (0.31) |

### Track B paired differences (per-seed, mean (SE), range, seeds with the claimed sign)

| Encoder | Budget | Lever F1(B3)-F1(B4) | Price FAA(B2)-FAA(B3) | Replay FAA(B3)-FAA(class means+audit) |
|---|---|---|---|---|
| imagenet | 1,536,500 | 23.89 (0.81), 17.39 to 32.32, 20/20 | 0.83 (0.12), -0.55 to 1.57 | 7.96 (0.09), 7.24 to 8.62, 20/20 |
| imagenet | 6,146,000 | 12.20 (0.31), 10.33 to 15.52, 20/20 | 0.26 (0.07), -0.24 to 0.87 | 11.74 (0.05), 11.37 to 12.12, 20/20 |
| task1 | 1,536,500 | 14.37 (0.32), 11.63 to 17.36, 20/20 | 0.89 (0.07), 0.20 to 1.40 | 11.85 (0.10), 11.08 to 12.37, 20/20 |
| task1 | 6,146,000 | 10.07 (0.29), 7.66 to 12.10, 20/20 | 0.22 (0.07), -0.40 to 0.75 | 14.74 (0.08), 13.99 to 15.25, 20/20 |

### Track A (from scratch)

| Method | Seeds | Budget | Audit/task | Buffer | FAA | F1 | Min final floor | Old-task test acc | Old-task audit acc | Runs with a final old-task floor above test acc | ...above pool-remainder acc |
|---|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | 20 (100-119) | 6,146,000 | 0 | 1999 | 49.83 (0.12) |  |  | 48.03 (0.15) |  |  |  |
| er_ace | 20 (100-119) | 6,146,000 | 50 | 1499 | 47.22 (0.13) | 24.84 (0.44) | 14.04 (0.83) | 45.29 (0.17) | 45.56 (0.52) | 0 | 0 |
| er_ace | 20 (100-119) | 15,365,000 | 0 | 4999 | 56.08 (0.11) |  |  | 54.69 (0.12) |  |  |  |
| er_ace | 20 (100-119) | 15,365,000 | 125 | 3749 | 54.14 (0.13) | 38.61 (0.30) | 29.69 (0.64) | 52.64 (0.15) | 52.65 (0.32) | 0 | 0 |
| derpp | 3 (100-102) | 6,146,000 | 0 | 1769 | 51.57 (0.21) |  |  | 48.26 (0.34) |  |  |  |
| derpp | 3 (100-102) | 6,146,000 | 50 | 1327 | 48.71 (0.16) | 24.89 (0.68) | 13.99 (0.82) | 45.17 (0.22) | 45.70 (0.73) | 0 | 0 |
| derpp | 3 (100-102) | 15,365,000 | 0 | 4424 | 59.16 (0.25) |  |  | 57.07 (0.38) |  |  |  |
| derpp | 3 (100-102) | 15,365,000 | 125 | 3318 | 56.52 (0.19) | 39.73 (0.74) | 31.13 (0.85) | 53.98 (0.29) | 53.84 (0.74) | 0 | 0 |

Track A paired (ER-ACE, 20 seeds): 
- 6,146,000: price 2.61 (0.14), range 1.69 to 4.13; F1 range 21.93 to 29.42; seeds with F1 above threshold 20/20
- 15,365,000: price 1.94 (0.13), range 1.06 to 3.22; F1 range 36.34 to 41.42; seeds with F1 above threshold 20/20

### Track B validity detail (B3): runs with a final old-task floor above pool-remainder accuracy (only where remainder exists)

- imagenet 1,536,500: a=149, remainder 351/task; runs violating vs remainder: 0/20; smallest (test acc - floor) over old tasks and runs: 1.92 points
- imagenet 6,146,000: a=500, remainder 0/task; runs violating vs remainder: 0/20; smallest (test acc - floor) over old tasks and runs: 0.15 points
- task1 1,536,500: a=149, remainder 351/task; runs violating vs remainder: 1/20; smallest (test acc - floor) over old tasks and runs: 3.28 points
- task1 6,146,000: a=500, remainder 0/task; runs violating vs remainder: 0/20; smallest (test acc - floor) over old tasks and runs: 1.26 points
- track A 6,146,000: smallest (test acc - floor): 3.64 points; any of the 55 floors above remainder acc, total count over runs: 0 of 1100
- track A 15,365,000: smallest (test acc - floor): 3.20 points; any of the 55 floors above remainder acc, total count over runs: 1 of 1100
<!--TABLES-END-->

Notes on reading these tables:
- With the ImageNet encoder, nearest class mean has standard error 0.00 because nothing in
  it depends on the run seed (one encoder, deterministic means). It is one model, not 20.
- "Old-task audit acc" is measured on training-file images, "old-task test acc" on the
  test file. With the ImageNet encoder the audit accuracy is about 1 point higher. The
  floor certifies the training-file distribution, not the test file.
- Pool-remainder check: accuracy on pool images that were neither trained on nor audited
  (351 per task at the small budget in track B, 450 or 375 per task in track A; none at
  the large track B budget where all 500 are audited).

## 7. How to interpret the results (honest version)

1. **The lever is the result.** Same bytes, same learner, same accuracy; the only change
   is storing audit items as 4-bit codes instead of float32. That gives 8 times more audit
   items (149 vs 18 per task at the small budget, 500 vs 74 at the large) and raises the
   mean certified floor by 23.9 and 12.2 points with the ImageNet encoder, and by 14.4 and
   10.1 points with the no-outside-data encoder. It held on 20 of 20 seeds in all four
   cells. This is the same mechanism Phase 0 found on MNIST (bigger audit set, not a better
   bound), now on natural images.
2. **Certification is nearly free on frozen features.** Giving 25% of memory to the audit
   costs 0.2 to 0.9 points of accuracy.
3. **The gap between floor and accuracy.** Candidate B3 at the large budget: certified
   60.6 against 66.1 measured on old tasks. That 5.5-point gap is the price of a 95%
   simultaneous guarantee over 55 statements with 500 audit items per task.
4. **From scratch, the certificate is honest but modest.** ER-ACE certifies 24.8 with 50
   audit images per task (measured 45.3 on old tasks) and 38.6 with 125 (measured 52.6).
   The audit costs 2.6 and 1.9 points of accuracy. Raw images are expensive, so the audit
   sets are small and the floors sit 14 to 20 points under the truth. This is the case the
   storage lever cannot reach, because features cannot be frozen.
5. **Quantisation also helps replay itself, and that part is prior art.** B2 (4-bit
   replay) beats B1 (float32 replay) by 6.6 and 5.2 points with ImageNet features because
   the buffer holds 8 times more items. Compressed feature replay is known (REMIND, latent
   replay). Do not claim it. The new part is using the same compression for the audit and
   what that does to the certified floor.
6. **Validity.** No run in any cell had a final floor above test accuracy (0 of 120
   audited candidate runs). That is what a correct 95% bound should usually look like, and
   it also shows the bound is conservative (a union bound over 55). It does not prove the
   95% level empirically.
7. **"Why not just use a held-out set?"** The audit set is a held-out set. The point is
   that in continual learning memory is the constraint, held-out data competes with replay
   data for the same bytes, and nobody reports what a certificate costs in those bytes.
   Number to quote: for the same audit bytes, 4-bit codes give a floor 12 to 24 points
   higher than float32 features; or equivalently the float32 audit would need about 8
   times the bytes to hold the same number of items.

## 8. Caveats that must be stated in the paper

- **Who set the thresholds.** The configuration and every threshold were proposed by an
  AI assistant (Claude) from the dev results and locked by it under the author's
  delegation. The author did not review the preregistration before the lock. The lock
  itself says this.
- **Three runs were restarted.** The machine was rebooted while the queue was paused.
  Three from-scratch ER-ACE runs that had not finished (budget 15,365,000 with and without
  audit at seed 101; budget 6,146,000 without audit at seed 102) were started again from
  the beginning with the same seeds. The lock allows this for runs that had written no
  result. No finished run was rerun.
- **Thresholds were not tight.** Several margins were set well under the dev values (for
  example lever >= 10.0 where dev showed +23.7). Passing them is weaker evidence than the
  effect sizes themselves. Report the effect sizes with standard errors.
- **Claim A's thresholds came from one dev seed.**
- **ImageNet overlap.** See the text attached to claim B. The control encoder shows the
  lever without outside data, and shows poor accuracy without outside data.
- **The floors certify the training-file distribution**, not the test file. Test accuracy
  is used only as the validity check.
- **One dataset, one architecture family, one task order** (label order). 20 seeds vary
  initialisation, batch order, buffer sampling and audit draw, not the class order.
- **Floors sitting close to accuracy in one cell.** ImageNet encoder, large budget: the
  smallest margin between a final old-task floor and that task's test accuracy over all
  runs was 0.15 points. No violation, but it is close, and the audit accuracy there is
  about 1.4 points above test accuracy.
- **Pool-remainder check, reported.** One of 20 control-encoder runs at the small budget
  had a final floor above accuracy on the 351 never-audited pool images of that task. In
  track A, 1 of 1,100 floors at the large budget was above pool-remainder accuracy. Both
  are within what a 95% simultaneous bound allows.
- **DER++ baseline is about 1.7 points below its published number** on this machine; the
  reference implementation shows the same gap here.
- **No comparison with prior certified methods on CIFAR-100.** Provably Safe Model
  Updates was reproduced only on its own Split-MNIST setting, and its certificate is a
  different kind of statement.
- **No comparison of from-scratch arms with frozen-feature arms** is claimed. They have
  different learners and the encoder is not charged.
- **Not a new bound.** Clopper-Pearson with a Bonferroni split is standard.
- **The control encoder was trained on 405 images per class of task 1**, the heads on 450
  per class.

## 9. Suggested paper wording (short)

"On Split CIFAR-100 with a frozen feature extractor, storing audit examples as 4-bit
feature codes instead of float32 features raised the mean certified per-task accuracy
floor by 23.9 points at a 1.5 MB budget and 12.2 points at 6.1 MB (20 seeds, preregistered
thresholds of 10 and 5 points), at a cost of under 1 point of accuracy. The effect
persisted with an encoder trained without outside data (+14.4 and +10.1 points), where
absolute accuracy was low (32 to 35%). For a network trained from scratch, where stored
features go stale and only raw images can be audited, the certified floors were 24.8 and
38.6 points against measured old-task accuracies of 45.3 and 52.6. No run produced a floor
above measured test accuracy. The configuration and thresholds were selected on separate
development seeds and a validation split, fixed in a preregistration before the audit data
were read, and each confirmatory run was executed once."

## 10. Provenance

- Repository github.com/Antigro09/AGI-Arch-Research, branch claude/project-thread-1kd3lg, draft PR 5.
- Lock: `continual/phase1/PREREG_PHASE1.md` at commit ec5520f. Result: commit 9178ccc,
  `continual/results/phase1/CONFIRMATORY_RESULT.md`.
- Per-run files: `continual/results/phase1/trackB_confirmatory/` (480),
  `continual/results/phase1/confirmatory/` (100 plus per-example audit outcomes).
- Dev evidence: `TRACKB_DEV_imagenet.md`, `TRACKB_DEV_task1.md`, `TRACKA_DEV.md`, `G0_RESULT.md`.
- Compute: about 55 hours on one Apple M5 Max for the confirmatory stage.
- References to cite: X-DER / Mammoth (Boschini et al., arXiv 2201.00766) for the protocol
  and published baselines; DER++ (Buzzega et al., 2020); ER-ACE (Caccia et al., 2022);
  REMIND (Hayes et al., 2020) and latent replay (Pellegrini et al., 2020) for compressed
  feature replay; Clopper and Pearson (1934); Provably Safe Model Updates (arXiv
  2512.01899); CIFAR-100 (Krizhevsky, 2009). Check each citation against the source before
  using it; the years here are from memory.

---

# PART II. Phase 0 (MNIST), reproduced in full

## Phase 0: paper packet (for Anthony to fold into the master paper)

Everything here comes from `continual/results/phase0/` at commit `f9d49a7` (branch
`claude/project-thread-g15dqr`, draft PR 4). Preregistration `continual/PREREG_PHASE0.md`, locked at
`84c9c73` and pushed before any run. Numbers are in points (percent); SE is the standard error of the
mean over 20 seeds, computed from paired per-seed differences. Nothing here is machine-checked: do not
call any of it Lean-verified.

### 1. What we did, in plain words

1. **Image-level audit split.** Round 4 held back a different 10% of the images for each
   Permuted-MNIST task, so an image audited for one task was a training image for the other nine
   (under another pixel order). Phase 0 holds one set of 6,000 images back from *every* task's
   training. Each run cuts it into 10 disjoint chunks of 600, one audit pool per task. On
   Split-MNIST each task's pool is 10% of its images, as before. Training sets keep their round-4
   sizes (54,000 per Permuted task; 10,137 to 11,399 per Split task), so the compute budgets are unchanged.
2. **Audit images never touched before.** Every earlier audit, certificate and pool use of MNIST in
   the project came from the same `data.py` pools, which cover 41,268 of the 60,000 training images.
   Phase 0 audit images were drawn only from the other 18,732, so no earlier design decision was
   scored on them. (They were training images in earlier dev runs: see section 6.)
3. **Image-level leak assertion.** The run stops with an error if any audit image (by MNIST index,
   under any permutation) enters a training batch, the replay buffer, or two audit sets, or if a
   verification image is ever trained on. It never fired: 0 violations in 120 runs. Round 3's
   (task, image) check stayed on as well.
4. **Locked before running.** The split, the arms, the scoring code, the rule and every secondary
   analysis were committed with code hashes, locked and pushed before any phase-0 seed ran. There
   were no dev seeds and nothing was tuned: the method is round 4's frozen variant, byte for byte.
   Fresh seeds 200 to 219, each run once.
5. **Matched-inference control.** The uncertified control (all memory in 1-bit replay, no audits) is
   now measured with the same 12-bit integer inference as the audited arms. In round 4 it used float
   inference.
6. **Audit-distribution check (new).** Every floor is also compared with accuracy on the task's
   held-back images that were neither trained on nor audited for that task (526 to 666 per task on
   Split, 5,400 on Permuted). These come from the distribution the floors certify (the training file),
   unlike the test file.

### 2. Main result (preregistered rule: margin of at least 3.0 points and validity 3 or fewer of 20, on both)

**Suggested Table A.** Phase 0, image-level split, seeds 200 to 219.

| Benchmark | Mean old-task floor, 1-bit audited (600/task) | Mean old-task floor, 8-bit audited (baseline a) | Margin (SE) | Per-seed margin range | Seeds ahead | Runs with a final floor above test acc. | Round 4 margin |
|---|---|---|---|---|---|---|---|
| Split-MNIST | 87.08 | 79.63 (200/task) | **+7.45 (0.37)** | 4.75 to 10.04 | 20/20 | 0/20 (baseline 0/20) | +7.40 (SE 0.40) |
| Permuted-MNIST | 90.43 | 79.81 (100/task) | **+10.62 (0.24)** | 8.39 to 12.67 | 20/20 | 0/20 (baseline 0/20) | +10.70 (SE 0.32) |

**Verdict: the rule was met on both benchmarks; the claim holds under the image-level split.** The
margins moved by +0.05 and -0.08 points from round 4, so the image reuse was not producing the result.

Other accuracies (means, all tasks, integer inference): Split variant 92.22, baseline 89.45,
control 92.28. Permuted: 94.75, 92.88, 95.10. Old tasks, variant, three ways: Split test 91.41,
verification 90.63, audit 90.67; Permuted test 94.61, verification 93.97, audit 94.03.

### 3. Secondary analyses (declared before running; decide nothing)

**Suggested Table B.** Sensitivity of the margin.

| Analysis | Split-MNIST margin (SE), seeds ahead | Permuted-MNIST margin (SE), seeds ahead |
|---|---|---|
| Main (600 audit examples/task, floors at 0.05/N) | +7.45 (0.37), 20/20 | +10.62 (0.24), 20/20 |
| Nested: first 200 of the same 600 outcomes | +4.49 (0.36), 20/20 | +7.06 (0.23), 20/20 |
| Nested: first 100 of the same 600 outcomes | **+1.07 (0.50), 13/20** | +3.12 (0.31), 20/20 |
| Selection-adjusted, K = 6 designs (floors at 0.05/(N·6), both arms) | +8.30 (0.38), 20/20 | +12.18 (0.25), 20/20 |
| Selection-adjusted, K = 100 (robustness) | +9.49 (0.39), 20/20 | +14.42 (0.26), 20/20 |

Mean floors behind these: nested 100/200/600 give 80.70 / 84.13 / 87.08 (Split) and 82.93 / 86.87 / 90.43
(Permuted). At K = 6: 86.30 vs 77.99 (Split), 89.79 vs 77.61 (Permuted). At K = 100: 85.22 vs 75.73,
88.88 vs 74.46. No nested or adjusted setting produced a final floor above test accuracy (0/20 throughout).

How to read it:
- **The gain comes from audit size.** The nested analysis keeps the same models and only shrinks the
  audit set. At 100 examples per task the advantage almost vanishes on Split (+1.07). So the method wins
  because 1-bit storage pays for 600 audit examples per task inside the budget, not because of a better
  bound. Say that plainly.
- **Selection makes the claim stronger, not weaker.** Correcting for choosing among the six round-4
  designs costs the 8-bit baseline more (its audit sets are smaller), so the margins grow.

**Matched-inference cost of certification** (control minus variant, both with 12-bit integer inference):

| | All tasks (SE) | Old tasks (SE) |
|---|---|---|
| Split-MNIST | +0.06 (0.18) | +0.01 (0.24) |
| Permuted-MNIST | +0.35 (0.07) | +0.38 (0.08) |

On Split the cost is indistinguishable from zero. On Permuted it is small but real. Float and integer
inference gave the same mean accuracy for both arms (Split control 92.28 both ways, variant 92.22 both ways;
Permuted 95.10 and 94.75 both ways). Under matched inference the wall times were also equal (mean
12 s per Split run and about 248 s per Permuted run for all three arms, six processes running at once).
So round 4's 8x to 19x wall-time gap was the inference path, not certification.

**Audit-distribution check** (final floor vs accuracy on held-back, never-trained, never-audited images):

| | Runs with a final floor above it | Runs with any floor above it at its own time point | Largest excess | Expected (post-hoc) |
|---|---|---|---|---|
| Split-MNIST, variant | 4/20 | 5/20 | +0.99 points | about 1.6 |
| Split-MNIST, baseline (a) | 0/20 | 0/20 | | |
| Permuted-MNIST, variant | 1/20 | 1/20 | +0.13 points | about 0.2 |
| Permuted-MNIST, baseline (a) | 1/20 | 2/20 | | |

The "expected" column is **post-hoc** (`posthoc/verify_check_simulation.py`, written after the results
were seen, not preregistered). It assumes correct floors, one shared distribution, and independent runs.
The four Split cases sit on tasks 1 and 2 (seeds 204, 213, 214, 216). Their verification sets are only
526 to 609 images and are shared across runs, so the events cluster. This is not evidence that the
guarantee fails, but it is the softest number here and a reviewer may press on it.

### 4. The proposition, paper-ready (drop-in revision of your section on the guarantee)

Your `main.tex` already states (A1) to (A4) and Proposition 1. The statement and proof sketch stand
as written. What changes is which assumptions hold. Suggested replacement for (A3) and (A4), and for the
paragraph that says the guarantee is not established:

> **(A3)** Each model $h_t$ is a function of data independent of every audit set. No audit image is
> used, under any pixel order, in training or replay for any task, and no audit outcome is read by the
> learner. In the phase-0 runs this was enforced by MNIST image index and checked at every training
> step, every replay-buffer update and every audit draw.
>
> **(A4)** The procedure (the learner, $a$, $\alpha$ and the family of floors) was fixed without
> reference to the audit sets. In the phase-0 runs the audit images had never been audit, certificate
> or pool images in any earlier experiment, and every setting was preregistered and locked before any
> phase-0 run.

**Proposition 2 (selection among designs), new.** If the design is chosen by any rule (including one
that looks at the audit sets) from a finite set $d_1,\dots,d_K$ fixed in advance, and every floor is
computed at $\alpha/(NK)$, then all floors of the chosen design hold at once with probability at least
$1-\alpha$. *Proof:* the failure event of the chosen design is contained in the union of the $K$
designs' failure events, each of probability at most $\alpha/K$ by Proposition 1.

Paper-ready status sentence: *"Under the image-level split of Section X, (A2) to (A4) hold by
construction and are checked at run time; the guarantee then rests on (A1) alone. The earlier design
search is covered by Proposition 2 for the K = 6 recorded designs, and the margins with that
correction are +8.30 and +12.18 points."*

The full version, with the five conditions spelled out ((C1) sampling, (C2) no feedback, (C3) a fixed
family, (C4) a design fixed without the audit sample, and the data assumption (A1)), the lemma proving
exact Clopper-Pearson coverage, and why each condition holds, is in `continual/PHASE0_GUARANTEE.md`.

### 5. What this replaces in your paper (FACTS.md / main.tex on the paper branch)

| Item | Status now |
|---|---|
| **L0** "The guarantee is not established for the reported runs" | **Replace.** For the phase-0 runs, (A2) to (A4) hold by construction and the guarantee rests on (A1). Keep L0 for the round-4 runs if you still report them as the main result. Cleaner: make phase 0 the headline and round 4 the earlier run. |
| **L3** Permuted-MNIST image reuse | **Fixed in phase 0** (0 audit images trained on in any task, 120/120 runs). Keep it only as history of round 4. |
| **L4** pools shared between dev and held-out | **Fixed in phase 0**: no dev seeds, and the audit images are new. A narrower form remains: the 20 runs share one held-back set per benchmark (section 6). |
| **L7** wall time 8x to 19x the control | **Replace**: under matched inference the times are equal; the earlier gap was float vs integer inference. |
| **R3** "control uses float inference, so not a pure certification cost" | **Replace** with the matched-inference costs: +0.06 (0.18) Split, +0.35 (0.07) Permuted. |
| **L11** gain from storage, audit and replay effects not separated | **Partly answered.** The nested analysis isolates the audit-size effect: +1.07 at 100/task on Split vs +7.45 at 600. The replay-capacity effect is still not separated. |
| **L8** design chosen among attempts on dev seeds | **Quantified** by Proposition 2 at K = 6 (margins grow). |
| **R1, R2** | Keep, and add Table A next to them. R2's caveat still applies: 0/20 does not confirm 95% coverage. |
| **The abstract's line** "independence assumptions are not established for Permuted-MNIST..." | Rewrite along the lines of: "under an image-level split, preregistered and run on fresh seeds, the assumptions other than i.i.d. sampling of the training file hold by construction and the margins were +7.45 and +10.62 points." |

### 6. What must NOT be claimed

- Not "Lean-verified", "formally verified" or "machine-checked". The proof is a hand sketch.
- Not that the floors bound test-set accuracy. They certify accuracy on the training-file distribution
  of each task (A1). MNIST's train and test files differ slightly (round 4, detected at 3.83 SE).
- Not that 95% coverage was confirmed empirically. 0/20 test exceedances and 4/20 or 1/20
  audit-distribution exceedances neither confirm nor refute it. The runs share one held-back set, so
  they are not independent trials.
- Not that the design is independent of every image. The phase-0 audit images were *training* images
  in earlier dev runs. Proposition 2 covers selection among the 6 recorded round-4 designs only, not
  every choice made in rounds 1 to 3.
- Not that the method beats prior art. Baseline (a) is the project's own 8-bit arm, and `lid` was not
  reproduced (L2 stands).
- Not "model-agnostic" as a tested fact (one MLP family). Not CIFAR: Split CIFAR-10 was not rerun in
  phase 0.
- Not that the bound is new or tighter. The win is the larger audit set that 1-bit storage pays for
  (Table B).
- The Permuted-MNIST benchmark changed slightly: every task now trains on the same 54,000 images
  (round 4: a different 90% per task). Say so if you compare the two numerically.
- Say who locked the preregistration: Claude, under your Phase 0 plan, without your review before the lock.

### 7. Provenance to cite

- Preregistration lock `84c9c73` (`PREREG_PHASE0.md`, SHA-256 `fa4c9284…757b`); result commit `f9d49a7`.
- Code hash recorded in all 120 results: `90b81dc5…20f6`; scoring script SHA-256 `2afb6a71…bfd8`.
- Environment: CPU, Python 3.12.14, torch 2.15.0, Apple M5 Max; about 1 hour wall time for all 120 runs.
- Files: `SUMMARY.md`, `summary.json`, per-run JSON under `variant_b1_a600_r99_charged/`, `baseline_a/`,
  `control_b1_r99_int/`; the post-hoc diagnostic in `posthoc/`.
