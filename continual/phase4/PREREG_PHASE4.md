# Phase 4 preregistration: CoP2L head-to-head on Split Tiny ImageNet (40 tasks)

STATUS: LOCKED

Locked 2026-12-20 21:12Z by **Anthony himself** ("Lock them as proposed" on the lock card, after
seeing the dev summary), before any confirmatory run (seeds 600 to 619) and before any read of the
audit pool for Phase 4. The body (sections 1 to 10) is the draft as of commit 96f9b8f, unchanged
apart from this header and section 0.

## 0. Lock record

- **Gate G-R as re-based (section 5a, a post-failure deviation that the paper must disclose):**
  the authors' released code, uncached, seed 60, gives FAA 47.41; our cached C0 gives 47.47 on seed
  60 and a 47.16 mean over seeds 60-62. PASS. The published 51.59 does not reproduce from the
  released code; the authors have been asked.
- **Dev (seeds 60-64, `DEV_SUMMARY.md`):** DINO F1(C1) - F1(C0, delta 0.05) = +27.51 (sd 0.14),
  so t1 = 23. Places365 control: +14.90 (sd 0.23), so t1p = 10. E1 F1: 33.34 (sd 0.95) at
  1,536,500 B and 50.18 (sd 0.42) at 6,146,000 B, so t4 = 29 and 46. All by the section 6 rule.
- **Section 10:** encoder = DINO plus the Places365 control (Anthony); gate = cached, re-based on
  the released code (Anthony, 2026-12-20); lock = Anthony himself.
- K2 (price <= 2.0) and K3 (at most 3 of 20) are fixed by section 6.

```json
{"K1_claimed": true, "t1": 23.0, "K1p_claimed": true, "t1p": 10.0, "t4": {"1536500": 29.0, "6146000": 46.0}, "control": true}
```

---

## 1. Question

Does Phase 3's result hold on a second benchmark and encoder setting from CoP2L's own paper?
That benchmark is Split Tiny ImageNet, class-incremental, **40 tasks of 5 classes**, frozen DINO
ViT-S/8. CoP2L reports an FAA of 51.59 ± 0.24 there (arXiv 2503.10503v4, Table 11). Its bound
plot (Figure 9, left) puts most final old-task bounds at roughly 90 to 100% error, so CoP2L's
certificate is close to vacuous on this benchmark.

The same four questions as Phase 3 (memory, certificate, price, our pipeline on their encoder),
plus a fifth:

5. **Contamination control.** DINO ViT-S/8 was pretrained, without labels, on ImageNet-1k.
   Tiny ImageNet's images are downsampled ImageNet images, so the encoder has, with high
   probability, seen the audit images. Strictly, that breaks the independence that **both**
   certificates assume, ours and CoP2L's. Does the comparison hold with an encoder that never
   saw ImageNet?

## 2. What we already know (code read, not run)

From the authors' zip (SHA-256 `94ec3ca8...e48e7`, pinned in Phase 3), file
`class_incremental_tinyimagenet_40_tasks_benchmark.py`:

- It builds `SplitTinyImageNet(40, return_task_id=False, seed=seed, fixed_class_order=...,
  shuffle=True, ...)`. That is 40 experiences, but the script still carries the CIFAR-10 copy:
  `SimpleMLP(num_classes=10` (x4), `num_exp=5` (x4) and `fixed_class_order = np.arange(10)`
  (x1). This is the same defect that patch P0 fixed for CIFAR-100.
- CoP2L's hyperparameters are identical to the CIFAR-100 script: 2 epochs, k_add 4, mem_size
  2000, lr 0.001, momentum 0.9, batch 256, weight 25 on previously seen classes, Resize 64,
  Normalize 0.5.
- It imports the same `CoP2L_dino` class that P1 already instruments. P1's anchor is present
  unchanged.
- It has no `dataset_root`, so Avalanche reads `~/.avalanche/data/tinyimagenet` and downloads
  the CS231n archive there if it is missing (MD5 `90528d7c...`). The Phase 2 archive on the Mac
  has that MD5 and the SHA-256 pinned in `continual/phase2/data_tiny.py`.
- Avalanche numbers the classes in **`wnids.txt` file order**. Phase 2 sorted the wnids as
  strings. The cached path (P2) therefore relabels by `wnids.txt` order, so that task t is
  Avalanche classes 5t to 5t+4, exactly as in their run.

## 3. Patches

| Patch | Change |
|---|---|
| P0-T | In the Tiny script: `num_classes=200` (x4), `num_exp=40` (x4), `fixed_class_order = np.arange(200)` (x1). Same anchored-replacement rules and counts as P0. |
| P0b, P1 | Unchanged from Phase 3. P1's byte count uses 12,289 B per Tiny image (12,288 + 1 label) instead of 3,073. |
| P2 | Unchanged method: cached DINO features, read through the same transform (Tiny is already 64x64, so the Resize is the identity). It is **not re-validated by an uncached 3-seed gate** (see section 5). |
| P3 | Unchanged (arm C1). |

## 4. Data, encoders and arms

- **Benchmark:** Split Tiny ImageNet, 200 classes, 40 tasks of 5 classes in Avalanche's label
  order, one 200-way head, no task identity at test time. The test file is the labelled `val`
  folder (50 per class), as in CoP2L and Phase 2.
- **Roles:** Phase 2's split (`data_tiny.role_indices`, seed 20261214): audit pool of 50 per
  class, dev val 45 per class, train 405 per class (dev) or 450 per class (confirmatory).
  **Disclosure:** Phase 2's confirmatory runs already scored other models on this audit pool.
  Nothing in Phase 4 is chosen with it. Its floors are for new models trained without it, so
  their validity is unaffected, but the paper should say the pool was reused.
- **Bytes:** a raw Tiny image costs 12,288 B plus a 1-byte label. A 4-bit code of a 384-d
  feature costs 192 + 1 B, and of a 512-d feature 256 + 1 B.
- **Budget:** C arms use CoP2L's own buffer, 2,000 raw Tiny images = **24,578,000 B**. E arms run
  at Phase 3's budgets, **1,536,500 and 6,146,000 B**, because E's replay stores 193-byte codes,
  not raw images. At 24,578,000 B the E buffer would hold about 127,000 codes, more than the
  whole stream (about 100,000 images), so it would never forget and the comparison would be
  trivial.
- **Floors:** 40 x 41 / 2 = **820 floors**, one-sided Clopper-Pearson at 0.05/820, all
  simultaneous.

| Arm | Encoder | Learner | Stored | Certificate |
|---|---|---|---|---|
| **C0** | DINO ViT-S/8 | CoP2L, P0-T+P1+P2 | 2,000 raw images, **plus the retained old-task data its bound reads (P1)** | CoP2L's bound, recomputed at delta 0.05 |
| **C1** | DINO ViT-S/8 | CoP2L learner, P3 | Audit codes, capped at the held-out pool: 225 per task in dev, 250 in confirmatory (1,930,000 B at 250), plus quantiser tables; the rest as raw images (about 1,842) | Ours, 0.05/820 |
| **E0 / E1** | DINO ViT-S/8 | ER-ACE head, Phase 1 track-B settings unchanged | int4-code buffer (E1: 25% audit share) at 1,536,500 and 6,146,000 B | E1: ours, 0.05/820 |
| **C0p / C1p** | Places365 ResNet-18 (Phase 2's cached features, 512-d, never trained on ImageNet) | As C0 / C1, cached | As C0 / C1 at 24,578,000 B | As C0 / C1 |

The C0p/C1p control is claimed (Anthony's choice, section 10). C0p
has no published number to reproduce. It is CoP2L's learner and bound code on different
cached features, so it is a control, not a reproduction.

## 5. Gate G-R (dev, seeds 60 to 62)

Phase 3's 3-seed uncached gate took about 9 h per seed on the Mac's CPU for 50,000 images and
10 tasks. Tiny has 100,000 images and 40 tasks, and the bound's old-task re-reads grow with the
square of the task count. An uncached 3-seed gate is estimated at 1.5 to 3 days, unmeasured.
Proposed instead:

- **G-R (gating):** cached C0 (P2) on dev seeds 60, 61 and 62. Pass if the 3-seed mean FAA on
  the test file is within **2.0** points of 51.59 and `len(full_dataset)` is 100,000. P2's
  equivalence was shown on CIFAR-100 (Phase 3: mean FAA difference -0.72). Its mechanism
  (cache DINO outputs of a deterministic, augmentation-free transform) does not depend on the
  dataset. The Tiny-specific risks, label order and class count, are exactly what the gate
  against the published FAA catches.
- **Uncached spot check (reported, not gating):** the authors' script with P0-T+P1 on seed 60
  only, on the CPU, in the background. It is reported next to cached seed 60 whenever it
  finishes. If it lands more than 2.0 FAA points from cached seed 60, the paper says so.
- **Fail:** stop and report. No retuning.

### 5a. DEVIATION after the gate failed (2026-12-20, before any threshold was proposed)

**This amendment was made after seeing gate G-R fail. The paper must say so.**

- What happened: cached C0 on dev seeds 60-62 gave mean FAA 47.16 (47.47 / 46.13 / 47.89), 4.43
  points below the published 51.59, outside the 2.0 tolerance (`GATE_RESULT.md`).
- Diagnosis, in order:
  1. `check_pipeline4.py` (22e82ee): our Phase 2 labels, mapped, equal Avalanche's for all 100,000
     training and 10,000 test images; experience t holds classes 5t..5t+4 in seeds 60-62; DINO
     features through Avalanche's own loader equal the cache (max abs diff 1.7e-4 over 600 images).
  2. The authors' own script, uncached, with only P0-T, P0b and P1 (`run_spot4.sh`, seed 60, CPU,
     591 min): FAA **47.41**, against 47.47 for cached seed 60 (difference +0.06). CoP2L F1 at
     delta 0.05: 5.54 uncached vs 5.69 cached (`spot/SPOT_RESULT.md`).
- Conclusion: the published 51.59 does not reproduce from the released code on this machine. P2
  and our data pipeline are not the cause. The cause is unknown (a configuration difference
  between the released script and the paper's run, or hardware). The authors are being asked.
- **Amended gate (decided by Anthony, 2026-12-20 18:29Z, "ok then do that"):** C0 must reproduce
  the authors' **released code**, not the published number: cached C0 seed 60 within 1.0 FAA point
  of the uncached authors' script on seed 60 (met: +0.06), and the 3-seed cached mean within 2.0
  of that uncached run (met: 47.16 vs 47.41). `len(full_dataset)` = 100,000 (met).
- Reported in the paper next to every Tiny result: published 51.59, released code 47.41 on our
  machine, our cached C0 47.16 (3 seeds).
- Nothing else changes: arms, claims, the threshold rule, seeds and scoring stay as drafted.

## 6. Claims (confirmatory, seeds 600 to 619, means over seeds, unrounded)

| ID | Claim | Rule |
|---|---|---|
| **F** | Memory fact | C0's final bound reads at least 245,780,000 B of old-task training data (10x its declared buffer) in every run |
| **K1** | Certificate | F1(C1) - F1(C0, delta 0.05) >= t1 |
| **K2** | Price | FAA(C0) - FAA(C1) <= 2.0 |
| **K3** | Validity | At most 3 of 20 runs with any final old-task floor above that task's test accuracy, separately for C1 and for E1 at each budget |
| **K4** | Our pipeline | F1(E1) >= t4 at each budget |
| **K1p, K3p** | Contamination control (only if chosen) | As K1 and K3, for C1p against C0p, with its own t1p |

F1 is the mean final floor over old tasks 1 to 39 after task 40. FAA is the mean test accuracy
over all 40 tasks after task 40. Thresholds t1, t4 and t1p come from the dev runs (seeds 60 to
64) by Phase 3's rule: max(0, floor(mean - max(4.0, 3 x sd))). **If the dev mean difference
for K1 (or K1p) is at or below 4.0 points, it is not claimed.**

### Reported, not claimed

- C0 at delta 0.01; the budget-honest diagonal at one delta (`diag_same_delta.py`); FAA of E1
  vs C0; wall times; the uncached spot check.
- **Read before relying on K1:** CoP2L's Tiny bound is near-vacuous in its own paper
  (Figure 9). Beating it shows how loose it is, not how tight ours is. The informative numbers
  on this benchmark are K2 (the price), K3 (validity) and the absolute F1 of C1 and E1.

### Not claimed

- Anything with ResNet-50 or the task-incremental setting, and anything on CIFAR-100 20 tasks.
- That CoP2L's bound is wrong. Fact F is about memory.

## 7. Confirmatory procedure

As in Phase 3: after the lock, seeds 600 to 619, every cell once, through a queue that skips
existing results. No change to thresholds, arms, seeds or patches after the lock. Scoring is by
`score4.py confirmatory`, committed before the lock.

## 8. What each outcome means (decided now)

- **Everything holds, including the control:** Phase 3 replicates on a second benchmark with 4x
  the tasks, and contamination doesn't explain it.
- **DINO holds, the control fails K1p:** the advantage depends on an ImageNet-trained encoder
  on an ImageNet-derived benchmark. The paper reports it and restricts the claim.
- **K2 fails:** the audit costs more than 2 points when 40 tasks split the budget. Report it.
- **K3 fails:** stop and look for a bug.

## 9. Runtime (estimates, not measured)

- DINO features for 110,000 Tiny images on the Mac (mps for extraction only, checked against
  the CPU on a sample): about 30 to 60 min, once.
- Cached C0/C1: Phase 3 took 4 to 5 min per run for 10 tasks. With 40 tasks and twice the data,
  perhaps 20 to 60 min per run. Dev (5 seeds x 2 arms, plus 3 gate seeds that are dev seeds)
  takes about 2 to 5 h at 4 in parallel. Confirmatory (40 runs) takes about 4 to 10 h.
- Control C0p/C1p: the same again, so roughly +5 to 15 h in total (more than the 4 h I first
  guessed, because the 40-task bound cost is unmeasured).
- E arms: Phase 2's Tiny track B took 3.8 min per run per worker, so 80 confirmatory runs take
  under 2 h.
- Uncached spot check: 1 to 3 days in the background, on spare cores.

## 9a. Code (written 2026-12-18, before any Phase 4 run)

`continual/phase4/`: `common4.py` (seeds, roles, label map, byte plan), `patch_tiny.py` (P0-T,
P0b, Phase 3's P1), `encoders4.py` (DINO features of Tiny), `run_cop2l4.py` (C0/C1 and C0p/C1p,
cached), `track_b4.py` (E0/E1), `score4.py` (gate, spot, dev with the threshold rule,
confirmatory), and the queues `run_dev4.sh`, `run_spot4.sh` and `run_confirmatory4.sh`. Smoke
tests on fake features in the container: the patch diff is exactly P0-T, P0b and P1, and the
cached C0 runs all 40 tasks and logs `task_39_p1`.

## 10. Questions for Anthony before the lock

1. **Encoder: ANSWERED 2026-12-18 22:46Z.** Anthony chose "DINO plus clean control (both)": C0p/C1p
   are claimed arms (K1p, K3p), and the lock's JSON carries `"control": true`.
2. **Gate:** a cached 3-seed gate against the published 51.59, plus one uncached seed reported
   but not gating (recommended), or the full uncached 3-seed gate (adds about 1.5 to 3 days)?
3. **Lock: ANSWERED 2026-12-19 03:41Z.** Anthony locks Phase 4 himself ("I lock it myself"). Claude
   proposes thresholds by the rule and waits; no confirmatory seed runs before his lock.
