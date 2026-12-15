# Phase 2 results packet: Split Tiny ImageNet, and CIFAR-100 without ImageNet

Same system, formulas, bound, byte accounting and arm names (B0 to B4) as Phase 1, with no
retuning. Units are percentage points; "(x.xx)" is the standard error over 20 seeds.
Nothing here is machine-checked.

## 1. What was asked and what was run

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

## 2. Locked claims and results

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

## 3. Full descriptive tables (computed after scoring; they decide nothing)

### Arms (mean (SE), seeds 300 to 319)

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

### Lever against arithmetic, paired price, and how close the floors came to test accuracy (B3)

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

## 4. Interpretation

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

## 5. Caveats to state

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

## 6. Suggested wording

"With no retuning, the same audit was replicated on Split Tiny ImageNet and with an encoder
never trained on ImageNet (20 seeds, thresholds fixed in advance). Reserving a quarter of
memory for 4-bit audit codes cost 0.2 to 1.4 points of accuracy. At 6.1 MB the mean certified
old-task floor was 35.4 on Tiny ImageNet (measured 41.5) and 43.1 on CIFAR-100 (measured 49.5)
with a Places365 encoder, and 20.6 on Tiny ImageNet (measured 25.3) with an encoder trained on
the first task only. No floor exceeded measured test accuracy in any of the 120 runs."

## 7. Provenance

Lock `continual/phase2/PREREG_PHASE2.md` at commit a165ba9. Result
`continual/results/phase2/CONFIRMATORY_RESULT.md`, per-run files in
`continual/results/phase2/trackB_confirmatory/`, downloads and hashes in `DOWNLOADS.md`.
Apple M5 Max, about 9.4 hours for the confirmatory stage.
