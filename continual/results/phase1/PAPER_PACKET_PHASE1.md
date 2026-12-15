# Certified per-task floors in continual learning: full results packet (Phases 0, 1 and 2)

This file is self-contained. It is written to be pasted into an assistant that has no
other context. It contains every experiment, setup, formula, locked threshold, number,
interpretation and caveat. Part I is Phase 1 (Split CIFAR-100). Part II is Phase 0 (MNIST),
reproduced in full. Part III is the prior-art comparison table, reproduced in full. Part IV
is Phase 2 (Tiny ImageNet, and CIFAR-100 with an encoder that never saw ImageNet).

Rules for whoever writes the paper from this:
- Every number below is final. Do not round a miss into a pass or change a threshold.
- Nothing here is machine-checked. Never write "formally verified", "Lean-verified" or
  "machine-checked". The guarantee is a pen-and-paper argument.
- The bound is not new (it is the textbook test-set bound) and the size of the storage
  lever is predictable from arithmetic (section 7, point 1). Do not call either a discovery.
  The empirical evidence is: the 4-bit audit is nearly free, the floors held on fresh data,
  and they are high enough to be useful. Do not lead with accuracy.
- Cite CoP2L (arXiv 2503.10503) and Ma and Wu (arXiv 2609.10873) as the closest prior work.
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
   0.248). Careful wording is needed here. The paper describes a population bound (Hoeffding
   or Chebyshev on held-out samples). The released code, as run, computes a deterministic
   worst-case accuracy over every model in a parameter box on 400 images drawn from the
   task's test set, which it also uses to search the box, and computes no Hoeffding term.
   So "certified on 400 test images" is a statement about the code as released, not about
   the method as published. Its guarantee covers every model in the box (so future updates
   too); ours covers one deployed model after the fact. It has not been run on CIFAR-100
   and no matched head-to-head number exists. Full comparison in Part III.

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
| derpp | 5 (100-104) | 6,146,000 | 0 | 1769 | 51.31 (0.22) |  |  | 47.95 (0.28) |  |  |  |
| derpp | 5 (100-104) | 6,146,000 | 50 | 1327 | 48.39 (0.27) | 23.96 (0.78) | 14.27 (0.53) | 44.71 (0.34) | 44.62 (0.90) | 0 | 0 |
| derpp | 5 (100-104) | 15,365,000 | 0 | 4424 | 58.63 (0.44) |  |  | 56.41 (0.55) |  |  |  |
| derpp | 5 (100-104) | 15,365,000 | 125 | 3318 | 56.63 (0.13) | 39.56 (0.62) | 32.02 (0.75) | 54.12 (0.18) | 53.67 (0.64) | 0 | 0 |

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

1. **The lever is real but it is a design calculation, not a discovery.** Same bytes,
   same learner, same accuracy; the only change is storing audit items as 4-bit codes
   instead of float32. That gives 8 times more audit items (149 vs 18 per task at the small
   budget, 500 vs 74 at the large) and raises the mean certified floor by 23.9 and 12.2
   points with the ImageNet encoder, and by 14.4 and 10.1 points with the no-outside-data
   encoder, on 20 of 20 seeds in all four cells. But this gain can be predicted from the
   Clopper-Pearson formula and the system's accuracy alone, without running anything:

   | Cell | Old-task test accuracy (candidate) | Lever predicted by arithmetic | Lever observed |
   |---|---|---|---|
   | B, 1,536,500 bytes (149 vs 18 items) | 61.8% | +24.5 | +23.9 |
   | B, 6,146,000 bytes (500 vs 74 items) | 66.1% | +11.6 | +12.2 |
   | B-control, 1,536,500 bytes | 33.0% | +14.7 | +14.4 |
   | B-control, 6,146,000 bytes | 36.2% | +9.4 | +10.1 |

   (Prediction: the floor at 0.05/55 with round(p * n) successes for each n; from the Phase
   2 preregistration draft, section 2.) Observed and predicted agree within 0.7 points. So
   what the experiment actually establishes is: (a) 4-bit matched inference costs almost no
   accuracy, (b) replay on the encoder beats class means, (c) the floors were valid on
   fresh data, and (d) accuracy is high enough that the floors are useful. Same mechanism
   as Phase 0 on MNIST (bigger audit set, not a better bound).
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
4b. **DER++ behaves the same (reported, not claimed, 5 seeds).** With the same 25% audit,
   DER++ from scratch loses 2.9 and 2.0 points of accuracy (51.31 to 48.39, 58.63 to
   56.63) and certifies F1 24.0 and 39.6, with no floor above test accuracy in any run. So
   the from-scratch picture does not depend on the choice of ER-ACE.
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
- **Phase 1 alone is one dataset** (Part IV adds Tiny ImageNet). **One architecture family, one task order** (label order). 20 seeds vary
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
- **Not a new bound.** The floor is the textbook test-set bound (Langford, JMLR 2005)
  applied per task and per time point with a Bonferroni split. Ma and Wu (arXiv 2609.10873,
  Sep 2026) already use per-task Clopper-Pearson bounds that are simultaneous across tasks.
- **Not the first non-vacuous population bound on old tasks on CIFAR-100.** CoP2L (arXiv
  2503.10503) bounds each task's true error from the training data, without spending
  memory on held-out items, and with a ViT reaches higher accuracy (73.5) than ours.
- **We measure, we do not protect.** Interval methods certify a region before an update
  and can reject a harmful update. Our audit reports afterwards.
- **The byte budget can be attacked:** a 44.7 MB frozen encoder sits beside a 1.5 to 6.1 MB
  memory limit.
- **The control encoder was trained on 405 images per class of task 1**, the heads on 450
  per class.

## 9. Suggested paper wording (short)

"On Split CIFAR-100 with a frozen feature extractor, storing audit examples as 4-bit
feature codes instead of float32 features raised the mean certified per-task accuracy
floor by 23.9 points at a 1.5 MB budget and 12.2 points at 6.1 MB (20 seeds, preregistered
thresholds of 10 and 5 points), as the binomial bound predicts for an eightfold larger
audit set, at a cost of under 1 point of accuracy. The effect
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
- Prior-art table: `continual/phase1/PRIOR_ART_TABLE.md` (draft PR 6). Lever prediction:
  `continual/phase2/PREREG_PHASE2_DRAFT.md`, section 2 (draft PR 7).
- References to cite: Langford (JMLR 2005) for the test-set bound; CoP2L (arXiv 2503.10503);
  Ma and Wu (arXiv 2609.10873); X-DER / Mammoth (Boschini et al., arXiv 2201.00766) for the protocol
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

---

# PART III. Prior-art comparison, reproduced in full

## Prior-art comparison: certified or guaranteed continual learning

Compiled 2026-12-14 for the Phase 1 write-up. Our numbers come from this repository:
`continual/results/phase1/CONFIRMATORY_RESULT.md` (commit 9178ccc, seeds 100 to 119) and
`continual/results/phase0/SUMMARY.md` (seeds 200 to 219). Other papers' numbers come from their
papers and, for Provably Safe Model Updates, from the authors' released code run here
(`continual/results/phase1/external_psmu/`). This file does not edit the paper.

### How to read this

1. **Read Table 1 before any number.** These methods certify different things. Some guarantees are
   deterministic statements about a finite set of inputs, or about every model inside a box of
   weights. Ours is a 95% confidence lower bound on the accuracy of the one deployed model, over a
   task's whole data distribution. A bigger number in one column is not "better" than a smaller
   number in another column when the two columns measure different things.
2. **Table 2 is the only place where numbers sit side by side**, and only on benchmarks both
   sides ran. Every row says what memory it used. No row is matched on memory or compute. A
   matched comparison has not been run yet; section 5 lists what it would take.
3. **Section 3 lists where we lose.** Put those points in the paper. A reviewer who knows this
   area will raise them if the paper doesn't.
4. **Tags.** [paper] means taken from the paper's text or tables. [code-run] means we ran the
   authors' code. [notebook] means read from saved outputs in the authors' repository, one run,
   not reproduced by us. [ours] means our locked confirmatory results.
5. "F1" means the mean over old tasks of the final per-task floors, in accuracy points (0 to
   100). "FAA" means final average accuracy over all tasks on the test file.

### Table 1: what each method guarantees

| Method | What is certified | Kind of guarantee | Covers which model | Memory it needs | Compute on top of training | Main assumptions | Code |
|---|---|---|---|---|---|---|---|
| **Ours (Phase 0, Phase 1)** | Lower bound on each old task's accuracy, after every task (55 floors per run on CIFAR-100) | Statistical. One-sided Clopper-Pearson at 0.05/55 on held-out audit items that are never trained on and never read by training ("write-only"). All floors of a run hold together with probability at least 95% | The single deployed model, after the fact | Audit items stored inside the same byte budget as replay (25% of the budget in Phase 1). Every byte charged | One forward pass over the stored audit items after each task | Audit items are exchangeable with fresh draws from the task's training-file distribution and independent of the final model. Holds only for that distribution, not under shift. Pen-and-paper proof (`continual/PHASE0_GUARANTEE.md`), not machine-checked | Ours |
| **Provably Safe Model Updates (PSMU)**, Elmecker-Plakolm et al., arXiv 2512.01899 | A box of weights (the "locally invariant domain") in which every model keeps a minimum accuracy on the old task. Later updates are projected back into the box | In the paper: a population bound via Hoeffding or Chebyshev on N held-out samples. In the released code: deterministic worst-case accuracy over all models in the box, on 400 images drawn from the task's **test** set. The box search uses the same test set. The code computes no Hoeffding term [code-run] | Every model in the box, so it also covers future updates (prospective) | The box: lower and upper bound per parameter, 2x the parameter count. No data in the Split-MNIST class-IL script. Optional replay buffers of 1,000 to 15,000 samples in the paper | 200 primal-dual iterations per task. Interval bound propagation costs about 4 forward passes. 5 to 9 min per seed on CPU for Split-MNIST [code-run] | Bounded loss, i.i.d. samples, monotonic activations. Interval bounds loosen with depth, so on CIFAR only a linear head on a frozen encoder is certified | MIT, reproduced (Split-MNIST, 5 seeds) |
| **InterContiNet**, Wołczyk et al., ICML 2022 | Old-task loss under any weights in the current box is at most the worst-case loss over the previous task's box (boxes are nested) | Deterministic upper bound on cross-entropy loss, computed on the **training** set. No accuracy guarantee, no test-time guarantee | Every model in the box | 2x parameters (interval centres and radii). No replay | Interval arithmetic in every training step | Feed-forward nets without batch norm. Boxes can shrink to zero volume on long sequences. Authors say train/test shift is not accounted for | MIT |
| **HINT**, Krukowski et al., 2024 | Non-forgetting inside the intersection of task-embedding intervals, through a hypernetwork | Deterministic, conditional on "the hypernetwork regulariser staying effective" (the authors' own condition) | Models generated from the shared embedding | Hypernetwork plus embeddings, or one weight set | Hypernetwork training | That condition; weak on tasks with many classes | Public |
| **Certified Continual Learning**, Pham and Sun, ISSTA 2024 | Keeps DeepPoly-verified properties (local robustness around 25 sampled inputs, ACAS Xu safety, fairness) through retraining | Deterministic, about specific properties. **Accuracy is not certified** | The retrained network | Per-neuron interval bounds per property, plus synthesised samples (250 on MNIST) | DeepPoly verification. Training time about +1% to +7% | Small networks (hundreds to about 4,600 neurons). Properties can erode over many retrains | Socrates repo (2023) |
| **CoP2L (sample compression)**, Comeau, Bazinet, Germain, Subakan, arXiv 2503.10503 | Upper bound on each task's true error, from the training data | Statistical. Sample-compression bound, holds for all tasks at once with probability 1-δ (union bound over tasks). Authors call it non-vacuous | The trained predictor (most likely the final one; the paper doesn't say so explicitly) | Replay buffer of raw images (2,000 in section 4.1) plus compression sets and messages | Iterative compression. For example 118 s (ViT) or 528 s (ResNet-50) on CIFAR-10 on one RTX 4090 | i.i.d. samples per task, tasks i.i.d. from a meta-distribution, loss in [0,1], deterministic reconstruction | Anonymised at submission |
| **Paired admission gate**, Ma and Wu, arXiv 2609.10873 (Sep 2026) | Admit an update only if, for each protected task, its success is not worse than a stored reference policy by more than ε | Statistical. Clopper-Pearson on paired differences, simultaneous across tasks and across repeated attempts (α spending, α_t = 6δ/(π²t²)) | Each admitted candidate, relative to a reference | Replay of 320 episodes, up to 10 reference policies, decision logs | Paired evaluation episodes, for example 117 pairs per comparison | Pairs i.i.d. per task, binary scores, no optional stopping. Robot pushing simulator only | Not checked |
| **PAC-Bayes forgetting bounds**, Friedman and Meir, arXiv 2406.09370 | Upper bound on backward transfer and forgetting | Statistical (PAC-Bayes), on expected loss | A Gibbs posterior, not a specific trained network | Needs old-task test sets as proxies | Analysis only | Bounded loss; past tasks act only through the prior | Not checked |
| **InTAct**, Krukowski et al., 2025 | Layer-wise bound on functional drift for activations inside a stored box | Deterministic, local, conditional on a small drift loss. The authors say it is **not** an end-to-end guarantee | The classifier's affine layers on a frozen ViT | Lower and upper bound per feature dimension. No replay | Small | Frozen ViT-B/16 (ImageNet-21k). Domain-incremental | Not checked |
| **SafeAdapt**, Anisimov, Belardinelli, Wicker, arXiv 2604.09452 | PSMU's box idea applied to reinforcement-learning policies: source-task safety rate stays at 1 | Deterministic | Every policy in the box | Box (2x parameters) | Interval bound propagation plus projection | Finite discrete state spaces, known unsafety labels. Grid worlds only | Not checked |
| **Test-set bound** (textbook), Langford, JMLR 2005 | Lower bound on accuracy from a held-out set | Statistical (binomial or Clopper-Pearson) | One fixed model | The held-out set | One forward pass | Held-out set independent of the model | n/a |

The last row is there on purpose. Our floor is this textbook bound, applied per task and per time
point with a Bonferroni split. The bound is not new. What we contribute is narrower: storing the
held-out set inside a continual learner's byte budget without the learner ever touching it, a
storage lever (4-bit feature codes, matched inference) that makes such an audit cheap, and a
validity check on the test file at scale.

### Table 2: numbers on the benchmarks both sides ran

#### Split-MNIST, class-incremental (5 tasks of 2 classes, one 10-way head)

| Method | Memory | Accuracy | Old-task guarantee in accuracy points | What that number is | Source |
|---|---|---|---|---|---|
| Ours, frozen variant, 600 audit items per task | 1,570,000 bytes (2,000 examples, audit plus replay) | 92.22 all tasks, 91.41 old tasks | **F1 87.08** | 95% simultaneous lower bound on population accuracy, deployed model | [ours] Phase 0 |
| Ours, matched control with no audit | Same bytes, all replay | 92.28 all tasks | none | — | [ours] Phase 0 |
| PSMU, "PGD w/ LID", no buffer | About 49 KB box + about 25 KB model (6,179 parameters), no data | 27.7 mean over tasks; 34.4 old tasks | Mean final certificate over the 4 old tasks: **29.4** (task 1: 87.0) | Worst case over every model in the box, on 400 test images that were also used to search the box. Not a population bound | [code-run], 5 seeds |
| InterContiNet | 2x parameters, no data | 40.73 | none in accuracy units | Training-set loss bound only | [paper] Table 1 |
| LwF (no guarantee), for scale | No data | 49.37 | none | — | [paper] InterContiNet Table 1 |
| HINT, task ID inferred from entropy | Hypernetwork plus embeddings | 55.38 | none in accuracy units | Conditional non-forgetting | [paper] HINT Table 2 |
| Friedman and Meir, PAC-Bayes | Old-task test sets | — | Bound on backward transfer 21.9 vs measured 18.4 (loss %) | Bound on a Gibbs posterior's expected loss | [paper] |

How to read it: our floor is about 58 points above PSMU's certificate, but we spend 1.57 MB on
stored examples and PSMU spends none. Most of the gap is replay, not the certificate. The two
numbers also measure different things (see Table 1). The fair claim: at 1.57 MB, a write-only
audit gives floors within about 4.3 points of the deployed model's test accuracy, and the audit's
own accuracy cost is 0.06 points. Interval methods with no replay reach 28 to 55% accuracy on this
benchmark, so their certificates can't be higher than that.

#### Split CIFAR-100, class-incremental (10 tasks of 10 classes, one 100-way head)

| Method | Encoder | Memory (excluding a shared frozen encoder) | FAA | Old-task guarantee | Source |
|---|---|---|---|---|---|
| Ours B3 (claim B) | ResNet-18, ImageNet-1k labels, frozen | 1,536,500 B | 61.38 | **F1 49.82**, 0 of 20 runs with a floor above test accuracy | [ours] |
| Ours B3 (claim B) | same | 6,146,000 B | 65.16 | **F1 60.61**, 0 of 20 | [ours] |
| Ours, class means with the same audit | same | same | 53.42 | — | [ours] |
| Ours B3 (claim B-control) | ResNet-18 trained on task 1 only | 1,536,500 / 6,146,000 B | 31.89 / 34.78 | F1 21.72 / 29.60 | [ours] |
| Ours, claim A, from scratch, ER-ACE | none (whole ResNet-18 trained) | 6,146,000 / 15,365,000 B | 47.22 / 54.14 | F1 24.84 / 38.61 | [ours] |
| CoP2L | ResNet-50, DINO (ImageNet, self-supervised), frozen | Raw-image buffer (size for CIFAR-100 not given in the text we read) | 49.53 | Bound values only in figures 7 and 8, not read | [paper] Table 9 |
| CoP2L | ViT, DINO, frozen | same | 73.49 | Same | [paper] Table 9 |
| DER (no guarantee), in CoP2L's table | ViT, DINO, frozen | same | 72.29 | — | [paper] Table 9 |
| HINT, task ID inferred | Trained | Hypernetwork | 44.58 last task | Conditional | [paper] HINT Table 2 |
| InterContiNet | AlexNet, no batch norm | 2x parameters | 20-task split; results only in figures | Training-set loss bound | [paper] |
| PSMU | — | — | Not run on CIFAR-100 | — | — |

The closest PSMU setting is Split **CIFAR-10** class-IL with a linear head on a frozen ResNet-18.
In the authors' saved notebook outputs (one run, ResNet-18 first fine-tuned on all of CIFAR-100),
mean accuracy over the tasks seen ends around 20%, and old-task certificates fall to about 0.69
for task 1 and 0.03 to 0.27 for the others [notebook]. Our round-4 MLP on Split CIFAR-10 was also
weak (25.7% accuracy, F1 11.1, dev only). Neither is a result to lean on.

Not comparable across rows: encoders differ (supervised ImageNet ResNet-18, DINO ResNet-50, DINO
ViT), buffers differ, and CoP2L stores raw images while our claim B stores 4-bit features.

### 3. Where we lose (state these in the paper)

1. **Our floor is not a new kind of bound.** It is Langford's test-set bound with a Bonferroni
   split. Ma and Wu (Sep 2026) already use per-task Clopper-Pearson bounds that are simultaneous
   across tasks, and also across repeated adaptive attempts, which our fixed schedule does not need
   but also does not handle. Don't claim the statistics as a contribution.
2. **We are not the first with a non-vacuous population bound on old tasks on CIFAR-100.** CoP2L
   bounds each task's true error, simultaneously over tasks, on CIFAR-100 and Tiny ImageNet, with
   frozen pretrained encoders. Its bound comes from the training data, so it **doesn't spend memory
   on held-out items**. Ours spends 25% of the budget. With a ViT it also reaches higher accuracy
   (73.5 vs our 61 to 65), with a different encoder, so this is not a matched comparison.
3. **We only measure. We don't protect.** Interval methods (PSMU, InterContiNet, SafeAdapt)
   certify a region before an update is made, so any future update inside it is safe, and they can
   reject a harmful update. Our audit says after the fact how much was kept. It doesn't stop
   forgetting, and it says nothing about the next update.
4. **Our guarantee is weaker in kind.** It holds with probability 95%, not 1, and only for the
   training-file distribution of each task under exchangeability. Under distribution shift it
   says nothing. Deterministic methods hold for certain on their input set, though that set is
   small (400 images in PSMU's code, 25 inputs in Certified CL).
5. **The audit has an accuracy cost.** FAA drops 0.83 / 0.26 points (claim B) and 2.61 / 1.94
   points (claim A, from scratch). Small, but not zero, and interval methods with no replay pay
   nothing in memory for data.
6. **Our CIFAR-100 accuracy relies on ImageNet labels.** With an encoder that saw no outside data,
   FAA is 32 to 35%. Every claim-B number needs that sentence next to it.
7. **The frozen-encoder byte budget is open to attack.** The frozen encoder is 44.7 MB; our
   largest buffer is 6.1 MB. Calling it "shared" is honest, but a reviewer can call a 1.5 MB limit
   artificial next to a 45 MB encoder.
8. **Nothing is machine-checked.** Several rivals use verified bound propagation, though in
   floating point. Never call our floors verified or Lean-checked.
9. **The storage lever builds on known work.** Latent replay (Pellegrini et al., 2020) and REMIND
   (Hayes et al., 2020, product-quantised features) already store compressed frozen features. What
   is new is using that lever to pay for an audit, not compressed replay itself.

### 4. Where we win (fair to claim, with the caveats above)

1. **Floors at a scale no interval method reaches.** Interval bounds loosen with depth and can't
   handle batch norm, so PSMU certifies only linear heads on CIFAR, and InterContiNet drops batch
   norm. Our audit treats the learner as a black box. It works with a from-scratch ResNet-18 with
   batch norm (claim A) and with any training method.
2. **Floors close to real accuracy.** On Split-MNIST, F1 is 87.08 against 91.41 old-task test
   accuracy. On CIFAR-100 claim B at 6.1 MB it is 60.61 against FAA 65.16. On the same Split-MNIST
   benchmark, interval methods with no replay reach 28 to 55% accuracy at most.
3. **Every floor of every run, at every time point, held on the test file:** 0 of 20 runs above
   test accuracy in every claim and budget. Rivals check certificates on the same data that built
   them (PSMU's code, InterContiNet's training set) or don't check against held-out accuracy.
4. **Honest byte accounting.** Every stored byte is charged, including quantiser tables, labels
   and ids. None of the papers above reports memory in bytes, as far as we read them.
5. **Preregistered and locked before the confirmatory seeds**, with misses defined in advance.

### 5. What would make the comparison fair (not run)

- Score PSMU's box the way we score ours: Clopper-Pearson on images that neither the box search
  nor training touched. This needs a held-out split in their script, a small code change.
- Run PSMU with a replay buffer at 1,570,000 bytes on Split-MNIST, so memory is matched.
- Run CoP2L on our Split CIFAR-100 with the same frozen ImageNet ResNet-18 at matched bytes, if
  its code is released. That is the comparison a reviewer will ask for first.

### Sources

- Provably Safe Model Updates: https://arxiv.org/abs/2512.01899 ; code https://github.com/leoelm/ProvablySafeModelUpdates (commit 1aa3f5a)
- InterContiNet: https://proceedings.mlr.press/v162/wolczyk22a.html ; https://arxiv.org/abs/2206.07996
- HINT: https://arxiv.org/abs/2405.15444
- Certified Continual Learning for Neural Network Regression (Pham and Sun, ISSTA 2024): https://arxiv.org/abs/2407.06697
- Sample Compression for Self-Certified Continual Learning (CoP2L): https://arxiv.org/abs/2503.10503
- When Validation Stops Learning: Auditing Update Admission for Continual Embodied Agents (Ma and Wu): https://arxiv.org/abs/2609.10873
- Data-dependent and Oracle Bounds on Forgetting in Continual Learning (Friedman and Meir): https://arxiv.org/abs/2406.09370
- InTAct: https://arxiv.org/abs/2511.17439
- SafeAdapt: https://arxiv.org/abs/2604.09452
- Certified Behavioral Retention with Held-Out Anchors (Hasan and Shahid), arXiv 2610.40740: checked and left out of the table. Despite the title, it is a deterministic worst-anchor KL check on UCI-HAR, with no confidence bound.
- Langford, Tutorial on Practical Prediction Theory for Classification, JMLR 6, 2005 (test-set bound).

---

# PART IV. Phase 2: Tiny ImageNet, and CIFAR-100 without ImageNet

## Phase 2 results packet: Split Tiny ImageNet, and CIFAR-100 without ImageNet

Same system, formulas, bound, byte accounting and arm names (B0 to B4) as Phase 1, with no
retuning. Units are percentage points; "(x.xx)" is the standard error over 20 seeds.
Nothing here is machine-checked.

### 1. What was asked and what was run

Two objections to Phase 1: it is one dataset, and its accuracy leaned on an ImageNet
encoder. Phase 2 tests the same frozen-feature system in three settings:

- **T:** Split Tiny ImageNet (200 classes, 10 tasks of 20 classes, 64x64 images) with a
  ResNet-18 trained on Places365 scene labels, never on ImageNet.
- **T-control:** Split Tiny ImageNet with a ResNet-18 trained from scratch on task 1 only
  (no outside data), one encoder per seed.
- **C-P:** Split CIFAR-100 with the Places365 encoder.
- Reported only, never evidence: Tiny ImageNet with the ImageNet encoder. Tiny ImageNet is
  made of ImageNet images, so that encoder has very likely seen the audit and test images.

Data roles on Tiny ImageNet: audit pool 50 training images per class (1,000 per task, seed
20261214), never trained on; confirmatory training 450 per class; test file = the labelled
validation folder (1,000 images per task). On CIFAR-100 the Phase 1 pool is reused: it was
scored once in Phase 1 under other systems, never trained on, and no Phase 2 setting was
chosen from it.

Learner, unchanged from Phase 1 claim B: ER-ACE on a linear head over frozen 512-d features,
4-bit codes, 25% of bytes to the audit, learning rate 0.01, 50 epochs per task. Budgets
1,536,500 and 6,146,000 bytes. Audit items per task: 149 and 597 as codes (500 on CIFAR-100,
the pool size), 18 and 74 as float32.

Order of events: 240 dev runs (seeds 20 to 24, validation split only), thresholds computed
by a rule committed before those runs, lock pushed (commit a165ba9), then 20 task-1 encoders
and 960 confirmatory runs (seeds 300 to 319, each once, no crash, no restart), scored once.

**The threshold rule (committed before dev):**

    floor threshold = floor( mean F1(B3) - max(4, 3 * sd over dev seeds) )
    lever threshold = min( Phase 1's threshold, floor( 0.5 * mean dev lever ) )
    price <= 2.0, replay >= 3.0, validity at most 3 of 20 runs: inherited from Phase 1

**Who locked:** Anthony, on 2026-12-15, after seeing the dev table and the proposed
thresholds ("1) yes, 2) yes, 3) i lock them"). Claude wrote the file on his instruction.
This differs from Phase 1, where the lock was delegated.

### 2. Locked claims and results

| Claim | Part | Budget (bytes) | Value | Rule | Verdict |
|---|---|---|---|---|---|
| T | lever | 1,536,500 | F1 24.23 (codes) - 9.84 (float32) = +14.38 | >= 7.0 | PASS |
| T | floor | 1,536,500 | F1 24.23 | >= 21.0 | PASS |
| T | price | 1,536,500 | FAA 38.19 (no audit) - 37.02 (audited) = +1.17 | <= 2.0 | PASS |
| T | replay | 1,536,500 | FAA 37.02 - 31.93 (class means) = +5.09 | >= 3.0 | PASS |
| T | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| T | lever | 6,146,000 | F1 35.41 (codes) - 24.16 (float32) = +11.25 | >= 5.0 | PASS |
| T | floor | 6,146,000 | F1 35.41 | >= 30.0 | PASS |
| T | price | 6,146,000 | FAA 42.45 (no audit) - 41.82 (audited) = +0.63 | <= 2.0 | PASS |
| T | replay | 6,146,000 | FAA 41.82 - 31.93 (class means) = +9.89 | >= 3.0 | PASS |
| T | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| T-control | lever | 1,536,500 | F1 12.28 (codes) - 3.89 (float32) = +8.39 | >= 4.0 | PASS |
| T-control | floor | 1,536,500 | F1 12.28 | >= 8.0 | PASS |
| T-control | price | 1,536,500 | FAA 22.48 (no audit) - 21.11 (audited) = +1.37 | <= 2.0 | PASS |
| T-control | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| T-control | lever | 6,146,000 | F1 20.57 (codes) - 12.45 (float32) = +8.12 | >= 3.0 | PASS |
| T-control | floor | 6,146,000 | F1 20.57 | >= 16.0 | PASS |
| T-control | price | 6,146,000 | FAA 25.92 (no audit) - 25.56 (audited) = +0.36 | <= 2.0 | PASS |
| T-control | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| C-P | lever | 1,536,500 | F1 33.78 (codes) - 14.19 (float32) = +19.60 | >= 8.0 | PASS |
| C-P | floor | 1,536,500 | F1 33.78 | >= 28.0 | PASS |
| C-P | price | 1,536,500 | FAA 45.18 (no audit) - 44.15 (audited) = +1.03 | <= 2.0 | PASS |
| C-P | replay | 1,536,500 | FAA 44.15 - 33.40 (class means) = +10.75 | >= 3.0 | PASS |
| C-P | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| C-P | lever | 6,146,000 | F1 43.09 (codes) - 31.84 (float32) = +11.25 | >= 5.0 | PASS |
| C-P | floor | 6,146,000 | F1 43.09 | >= 36.0 | PASS |
| C-P | price | 6,146,000 | FAA 47.96 (no audit) - 47.74 (audited) = +0.22 | <= 2.0 | PASS |
| C-P | replay | 6,146,000 | FAA 47.74 - 33.40 (class means) = +14.34 | >= 3.0 | PASS |
| C-P | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |

**All three claims hold, every part at both budgets.**

### 3. Full descriptive tables (computed after scoring; they decide nothing)

#### Arms (mean (SE), seeds 300 to 319)

| Claim | Dataset / encoder | Budget | Arm | Audit/task | FAA | F1 | Old-task test acc | Old-task audit acc |
|---|---|---|---|---|---|---|---|---|
| T | tiny / places365 | 1,536,500 | B0 class means | 0 | 31.93 (0.00) |  | 31.29 (0.00) |  |
| T | tiny / places365 | 1,536,500 | class means + audit | 149 | 31.93 (0.00) | 20.01 (0.21) | 31.29 (0.00) | 30.78 (0.25) |
| T | tiny / places365 | 1,536,500 | B1 float32 replay | 0 | 31.46 (0.10) |  | 29.76 (0.13) |  |
| T | tiny / places365 | 1,536,500 | B2 4-bit replay | 0 | 38.19 (0.07) |  | 37.53 (0.07) |  |
| T | tiny / places365 | 1,536,500 | B3 candidate | 149 | 37.02 (0.06) | 24.23 (0.25) | 36.21 (0.07) | 35.80 (0.28) |
| T | tiny / places365 | 1,536,500 | B4 float32 audit | 18 | 37.17 (0.06) | 9.84 (0.39) | 36.41 (0.07) | 37.50 (0.74) |
| T | tiny / places365 | 6,146,000 | B0 class means | 0 | 31.93 (0.00) |  | 31.29 (0.00) |  |
| T | tiny / places365 | 6,146,000 | class means + audit | 597 | 31.93 (0.00) | 25.28 (0.08) | 31.29 (0.00) | 30.90 (0.09) |
| T | tiny / places365 | 6,146,000 | B1 float32 replay | 0 | 35.58 (0.07) |  | 34.59 (0.07) |  |
| T | tiny / places365 | 6,146,000 | B2 4-bit replay | 0 | 42.45 (0.04) |  | 42.10 (0.05) |  |
| T | tiny / places365 | 6,146,000 | B3 candidate | 597 | 41.82 (0.06) | 35.41 (0.08) | 41.45 (0.07) | 41.61 (0.09) |
| T | tiny / places365 | 6,146,000 | B4 float32 audit | 74 | 41.83 (0.05) | 24.16 (0.26) | 41.48 (0.06) | 40.92 (0.30) |
| T-control | tiny / task1 | 1,536,500 | B0 class means | 0 | 16.70 (0.06) |  | 16.08 (0.06) |  |
| T-control | tiny / task1 | 1,536,500 | class means + audit | 149 | 16.70 (0.06) | 8.66 (0.15) | 16.08 (0.06) | 15.87 (0.22) |
| T-control | tiny / task1 | 1,536,500 | B1 float32 replay | 0 | 13.75 (0.09) |  | 12.47 (0.10) |  |
| T-control | tiny / task1 | 1,536,500 | B2 4-bit replay | 0 | 22.48 (0.10) |  | 22.12 (0.10) |  |
| T-control | tiny / task1 | 1,536,500 | B3 candidate | 149 | 21.11 (0.10) | 12.28 (0.19) | 20.66 (0.10) | 21.25 (0.24) |
| T-control | tiny / task1 | 1,536,500 | B4 float32 audit | 18 | 21.31 (0.09) | 3.89 (0.19) | 20.88 (0.10) | 22.22 (0.56) |
| T-control | tiny / task1 | 6,146,000 | B0 class means | 0 | 16.70 (0.06) |  | 16.08 (0.06) |  |
| T-control | tiny / task1 | 6,146,000 | class means + audit | 597 | 16.70 (0.06) | 12.11 (0.09) | 16.08 (0.06) | 16.10 (0.10) |
| T-control | tiny / task1 | 6,146,000 | B1 float32 replay | 0 | 19.78 (0.09) |  | 19.36 (0.09) |  |
| T-control | tiny / task1 | 6,146,000 | B2 4-bit replay | 0 | 25.92 (0.08) |  | 25.71 (0.08) |  |
| T-control | tiny / task1 | 6,146,000 | B3 candidate | 597 | 25.56 (0.07) | 20.57 (0.11) | 25.33 (0.08) | 25.80 (0.12) |
| T-control | tiny / task1 | 6,146,000 | B4 float32 audit | 74 | 25.61 (0.07) | 12.45 (0.24) | 25.42 (0.08) | 25.67 (0.34) |
| C-P | c100 / places365 | 1,536,500 | B0 class means | 0 | 33.40 (0.00) |  | 33.91 (0.00) |  |
| C-P | c100 / places365 | 1,536,500 | class means + audit | 149 | 33.40 (0.00) | 22.16 (0.18) | 33.91 (0.00) | 33.46 (0.20) |
| C-P | c100 / places365 | 1,536,500 | B1 float32 replay | 0 | 36.22 (0.07) |  | 36.13 (0.10) |  |
| C-P | c100 / places365 | 1,536,500 | B2 4-bit replay | 0 | 45.18 (0.06) |  | 46.65 (0.05) |  |
| C-P | c100 / places365 | 1,536,500 | B3 candidate | 149 | 44.15 (0.07) | 33.78 (0.23) | 45.51 (0.08) | 46.41 (0.24) |
| C-P | c100 / places365 | 1,536,500 | B4 float32 audit | 18 | 44.37 (0.08) | 14.19 (0.52) | 45.82 (0.09) | 45.65 (0.81) |
| C-P | c100 / places365 | 6,146,000 | B0 class means | 0 | 33.40 (0.00) |  | 33.91 (0.00) |  |
| C-P | c100 / places365 | 6,146,000 | class means + audit | 500 | 33.40 (0.00) | 27.26 (0.00) | 33.91 (0.00) | 33.64 (0.00) |
| C-P | c100 / places365 | 6,146,000 | B1 float32 replay | 0 | 42.77 (0.04) |  | 43.97 (0.06) |  |
| C-P | c100 / places365 | 6,146,000 | B2 4-bit replay | 0 | 47.96 (0.04) |  | 49.72 (0.04) |  |
| C-P | c100 / places365 | 6,146,000 | B3 candidate | 500 | 47.74 (0.05) | 43.09 (0.09) | 49.50 (0.05) | 50.11 (0.09) |
| C-P | c100 / places365 | 6,146,000 | B4 float32 audit | 74 | 47.75 (0.05) | 31.84 (0.41) | 49.53 (0.06) | 49.78 (0.46) |
| reported only | tiny / imagenet | 1,536,500 | B0 class means | 0 | 55.71 (0.00) |  | 55.30 (0.00) |  |
| reported only | tiny / imagenet | 1,536,500 | class means + audit | 149 | 55.71 (0.00) | 41.51 (0.32) | 55.30 (0.00) | 54.46 (0.33) |
| reported only | tiny / imagenet | 1,536,500 | B1 float32 replay | 0 | 55.52 (0.12) |  | 54.00 (0.16) |  |
| reported only | tiny / imagenet | 1,536,500 | B2 4-bit replay | 0 | 59.39 (0.07) |  | 58.73 (0.07) |  |
| reported only | tiny / imagenet | 1,536,500 | B3 candidate | 149 | 58.84 (0.09) | 44.64 (0.36) | 58.02 (0.10) | 57.64 (0.36) |
| reported only | tiny / imagenet | 1,536,500 | B4 float32 audit | 18 | 58.89 (0.07) | 23.58 (0.67) | 58.09 (0.07) | 59.20 (0.87) |
| reported only | tiny / imagenet | 6,146,000 | B0 class means | 0 | 55.71 (0.00) |  | 55.30 (0.00) |  |
| reported only | tiny / imagenet | 6,146,000 | class means + audit | 597 | 55.71 (0.00) | 47.86 (0.11) | 55.30 (0.00) | 54.30 (0.11) |
| reported only | tiny / imagenet | 6,146,000 | B1 float32 replay | 0 | 58.31 (0.06) |  | 57.37 (0.08) |  |
| reported only | tiny / imagenet | 6,146,000 | B2 4-bit replay | 0 | 62.81 (0.07) |  | 62.57 (0.07) |  |
| reported only | tiny / imagenet | 6,146,000 | B3 candidate | 597 | 62.28 (0.06) | 55.31 (0.12) | 61.98 (0.06) | 61.69 (0.12) |
| reported only | tiny / imagenet | 6,146,000 | B4 float32 audit | 74 | 62.22 (0.06) | 42.76 (0.39) | 61.93 (0.06) | 61.34 (0.39) |

#### Lever against arithmetic, paired price, and how close the floors came to test accuracy (B3)

| Claim | Budget | Lever (SE) | Lever predicted from per-task test accuracy | Price (SE) | Seeds lever > 0 | Runs with a final floor above test acc | Smallest (test acc - floor) | Runs with a final floor above pool-remainder acc |
|---|---|---|---|---|---|---|---|---|
| T | 1,536,500 | 14.38 (0.44) | +16.07 | 1.17 (0.11) | 20/20 | 0/20 | 4.50 | 0/20 (851 images) |
| T | 6,146,000 | 11.25 (0.26) | +10.76 | 0.63 (0.08) | 20/20 | 0/20 | 0.09 | 6/20 (403 images) |
| T-control | 1,536,500 | 8.39 (0.25) | +9.14 | 1.37 (0.13) | 20/20 | 0/20 | 1.73 | 0/20 (851 images) |
| T-control | 6,146,000 | 8.12 (0.24) | +8.06 | 0.36 (0.07) | 20/20 | 0/20 | 0.18 | 5/20 (403 images) |
| C-P | 1,536,500 | 19.60 (0.52) | +19.51 | 1.03 (0.10) | 20/20 | 0/20 | 2.06 | 0/20 (351 images) |
| C-P | 6,146,000 | 11.25 (0.42) | +11.01 | 0.22 (0.07) | 20/20 | 0/20 | 0.47 | no remainder |
| reported only | 1,536,500 | 21.06 (0.58) | +23.15 | 0.55 (0.11) | 20/20 | 1/20 | -0.20 | 0/20 (851 images) |
| reported only | 6,146,000 | 12.56 (0.33) | +12.33 | 0.53 (0.08) | 20/20 | 0/20 | 0.14 | 5/20 (403 images) |

"Lever predicted" is the Clopper-Pearson floor at 0.05/55 for the two audit sizes, at each
old task's measured test accuracy.

### 4. Interpretation

1. **The result replicates.** On a second dataset with twice the classes, with no retuning,
   a 25% audit costs 0.2 to 1.4 points of accuracy, and no claimed run had a floor above
   test accuracy (0 of 120).
2. **It does not need ImageNet.** The Places365 encoder passes on both datasets. What
   ImageNet bought in Phase 1 was accuracy: on CIFAR-100 the same system gets 61.4 and 65.2
   with the ImageNet encoder and 44.2 and 47.7 with Places365.
3. **Floors are useful but not high.** Best claimed floors: 35.4 on Tiny ImageNet (old-task
   accuracy 41.5) and 43.1 on CIFAR-100 (accuracy 49.5). With no outside data on Tiny
   ImageNet: 20.6 (accuracy 25.3). Chance is 0.5% on 200 classes and 1% on 100.
4. **The lever is again arithmetic.** Observed and predicted gains agree within 1.7 points in
   every claimed cell. Present it as a design calculation that the runs confirm.
5. **Replay beats class means** by 5.1 to 14.3 points in T and C-P. In T-control it does too
   (by 4.4 and 8.9), but that was not a claim.

### 5. Caveats to state

- **Absolute accuracy is low**, 21 to 48% in the claimed settings. Never lead with it.
- **Floors can sit very close to test accuracy.** The smallest gap between a final old-task
  floor and that task's test accuracy was 0.09 points in T, 0.18 in T-control and 0.47 in
  C-P, all at the large budget. No violation, but nearly.
- **Secondary check, report it.** Against accuracy on the never-audited rest of the pool (403
  images per task), 6 of 20 T runs and 5 of 20 T-control runs at the large budget had a final
  floor above it. A post-hoc calculation (`posthoc_remainder_check.py`, written after seeing
  this) says random audit splits alone would give about 3.7 and 4.0 such runs, because 403
  images measure accuracy only to about 2.5 points. So this is in line with chance and is not
  evidence against the guarantee. The preregistered validity check was the test file.
- **Places365 is still supervised pretraining** on 1.8 million scene photos. "Never saw
  ImageNet" is right; "no outside data" is only true of T-control.
- **The contaminated row** (Tiny ImageNet with the ImageNet encoder) had 1 of 20 runs with a
  floor above test accuracy at the small budget. It is not evidence for anything.
- **No from-scratch arm on Tiny ImageNet.** It would take months on this machine.
- **The three claims are not independent of Phase 1:** C-P reuses its dataset and audit pool.
- The bound is the textbook test-set bound. No matched comparison with CoP2L or with
  Provably Safe Model Updates was run.

### 6. Suggested wording

"With no retuning, the same audit was replicated on Split Tiny ImageNet and with an encoder
never trained on ImageNet (20 seeds, thresholds fixed in advance). Reserving a quarter of
memory for 4-bit audit codes cost 0.2 to 1.4 points of accuracy. At 6.1 MB the mean certified
old-task floor was 35.4 on Tiny ImageNet (measured 41.5) and 43.1 on CIFAR-100 (measured 49.5)
with a Places365 encoder, and 20.6 on Tiny ImageNet (measured 25.3) with an encoder trained on
the first task only. No floor exceeded measured test accuracy in any of the 120 runs."

### 7. Provenance

Lock `continual/phase2/PREREG_PHASE2.md` at commit a165ba9. Result
`continual/results/phase2/CONFIRMATORY_RESULT.md`, per-run files in
`continual/results/phase2/trackB_confirmatory/`, downloads and hashes in `DOWNLOADS.md`.
Apple M5 Max, about 9.4 hours for the confirmatory stage.
