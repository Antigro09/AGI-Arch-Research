# Phase 2 preregistration (DRAFT): the certified audit on Split Tiny ImageNet, and without ImageNet

STATUS: DRAFT, NOT LOCKED. Anthony reviews this before anything is locked. The code refuses
the audit pool and seeds above 99 until `PREREG_PHASE2.md` exists with `STATUS: LOCKED`.

Written 2026-12-14 by Claude, in a cloud session that ran no training. Nothing in this
file comes from a Tiny ImageNet image: no Tiny ImageNet file has been read by any code in
this project. The CIFAR-100 numbers quoted are the locked Phase 1 confirmatory results
(`../results/phase1/CONFIRMATORY_RESULT.md`, commit 9178ccc).

## 1. Question

Phase 1 showed, on Split CIFAR-100, that a frozen encoder plus 4-bit stored codes makes a
per-task certified audit cheap: claim B (ImageNet encoder) and B-control (encoder trained
on task 1 only) passed every part. Two objections a reviewer will raise:

1. **One benchmark is one data point.** Does the same system, with no retuning, behave the
   same way on a second, harder benchmark (200 classes, 64x64 images)?
2. **Claim B's accuracy depends on ImageNet.** The ImageNet-1k encoder was trained with
   labels on most CIFAR-100 concepts; without outside data, accuracy fell from 61-65% to
   32-35%. Does a pretrained encoder that never saw ImageNet's object images still give
   useful floors?

Phase 2 answers both with three claims: Tiny ImageNet with a Places365 encoder (T), Tiny
ImageNet with an encoder trained on task 1 only (T-control), and CIFAR-100 with the
Places365 encoder (C-P). Same budgets, same learner, same hyperparameters as the locked
Phase 1 claim B. Nothing is tuned for the new benchmark.

## 2. What the "lever" is, said plainly before anyone writes it up

In claim B, arms B3 (audit stored as 4-bit codes) and B4 (audit stored as float32
features) are the same learner. The deployed system always sees decoded codes, so storing
the float32 feature changes only the byte count of each audit item, and therefore how many
items fit: 149 against 18 per task at 1,536,500 bytes. The two arms differ in buffer size
only by the rounding of whole items. So the lever F1(B3) - F1(B4) is, to within noise, a
Clopper-Pearson calculation at the system's accuracy:

| Phase 1 cell | old-task test accuracy (B3) | lever predicted from accuracy alone | lever observed |
|---|---|---|---|
| B, 1,536,500 B (149 vs 18) | 61.8% | +24.5 | +23.9 |
| B, 6,146,000 B (500 vs 74) | 66.1% | +11.6 | +12.2 |
| B-control, 1,536,500 B | 33.0% | +14.7 | +14.4 |
| B-control, 6,146,000 B | 36.2% | +9.4 | +10.1 |

(Prediction: lower bound at `0.05/55` with `round(p * n)` successes, n = 149 or 18, 500 or
74; computed from the committed result files.) The observed lever is within 0.7 points of
arithmetic in every cell.

What this means for the paper: the lever is a design calculation, not an empirical
discovery, and must not be sold as one. The empirical content of claim B is (a) 4-bit
matched inference costs almost no accuracy (price), (b) replay on top of the encoder beats
class means (replay), (c) the floors are valid on fresh data (validity) and (d) accuracy is
high enough that the floors are useful (floor level). Phase 2 keeps the lever as a part,
for continuity with Phase 1, and adds an absolute floor part, which is the number a
deployer actually cares about. See question Q2 in section 10.

## 3. Data and encoders

**Split Tiny ImageNet** (`data_tiny.py`). The CS231n archive `tiny-imagenet-200.zip`,
MD5 `90528d7ca1a48142e341f4ef8d21d0de`; its SHA-256 is pinned from the first read, before
the lock. 200 classes, the WordNet ids of `wnids.txt` sorted as strings, 10 tasks of 20
classes in that order (the task count of Mammoth's seq-tinyimg; T = 10 keeps 55 floors per
run, as in Phase 1). Train 500 per class. The labelled `val` folder (50 per class, 1,000 per
task) is the test file. Audit pool: 50 training images per class (1,000 per task), fixed by
index and label with seed `20261214`. Dev val: 45 per class from the rest. Train: 405 per
class (dev), 450 per class (confirmatory).

**Split CIFAR-100** for claim C-P: Phase 1's archive, roles and audit pool unchanged
(`../phase1/data_c100.py`). The pool was scored once in Phase 1 under other systems. It was
never trained on, and nothing in Phase 2 is chosen by looking at it (every setting is
inherited from Phase 1), so the audit items are still independent of the Phase 2 systems.

**Encoders** (`encoders.py`), all ResNet-18, 512-d, frozen:

| Encoder | Trained on | Role in Phase 2 |
|---|---|---|
| `places365` | Places365-Standard, scene labels (Places authors' released weights, `resnet18_places365.pth.tar`) | claims T and C-P |
| `task1` | task 1 of Tiny ImageNet only, from scratch, 20 classes x 405 images, one encoder per run seed | claim T-control |
| `imagenet` | ImageNet-1k with labels (torchvision) | Tiny ImageNet, reported only |

Places365 contains scene photographs, not ImageNet's images. Some scene photos will show
objects that are also Tiny ImageNet classes, and web-collected datasets can share
individual photos by accident; the claim is "an encoder never trained on ImageNet or on
object labels", not "an encoder that has seen no object". The Places input path is the one
Phase 1 used for ImageNet (upsample to 224, ImageNet normalisation), so only the encoder's
training data changes between C-P and Phase 1 claim B.

**Why the ImageNet encoder is not claimed on Tiny ImageNet.** Tiny ImageNet is made of
downsampled ImageNet images, so that encoder has very likely seen the audit pool, and
possibly the test file, with labels. Its floors would certify accuracy on images the
encoder memorised. It is run and reported because it is cheap and shows what contamination
does to the floor/test gap; no sentence of the paper may use it as evidence.

## 4. Arms (inherited unchanged from Phase 1 claim B)

`track_b2.py`, which imports Phase 1's quantiser, learner, buffer, floors and ledger.
ER-ACE on a linear head over frozen features (200-way on Tiny, 100-way on CIFAR), learning
rate 0.01, 50 epochs per task, batch 32, replay batch 32, steps at epochs 35 and 45, flip
augmentation, 4-bit codes with a quantiser fitted on task-1 training features only, matched
inference. Budgets 1,536,500 and 6,146,000 bytes.

| Arm | What it is |
|---|---|
| B3 (candidate) | 25% of bytes to the audit as 4-bit codes, rest to replay |
| B4 (lever control) | same, audit stored as float32 features |
| B2 (price control) | no audit, all bytes to replay |
| NCM + audit (replay control) | nearest class mean with the same audit as B3 |
| B0, B1 (reported) | NCM without audit; float32 replay without audit |

Audit items per task: 149 (codes) / 18 (float32) at the small budget, 597 / 74 at the large
one. On CIFAR-100 the large budget is capped at the 500-image pool, as in Phase 1. On Tiny
the pool is 1,000 per task, so the cap does not bind; the large-budget Tiny floors are
therefore not directly comparable with CIFAR's (597 against 500 items).

## 5. Claims

Means over seeds 300 to 319, unrounded. A value exactly at a threshold meets it. A claim
holds only if every part holds at both budgets. FAA is final average accuracy on the test
file. `score_phase2.py` with the thresholds in `claims.py` is the scoring rule.

For each claim and each budget:

- **lever**: F1(B3) - F1(B4) >= L. Inherited ceilings: 10.0 / 5.0 (pretrained encoders),
  5.0 / 4.0 (control). L set from dev by the rule in section 6, never above the ceiling.
- **floor**: F1(B3) >= F. New in Phase 2. F set from dev by the rule.
- **price**: FAA(B2) - FAA(B3) <= 2.0. Inherited, not tuned.
- **replay** (T and C-P only): FAA(B3) - FAA(NCM + audit) >= 3.0. Inherited. Dropped before
  the lock if the dev margin is below 5.0 (section 6), and the drop is reported.
- **validity**: at most 3 of the 20 B3 runs have any final old-task floor above that task's
  test accuracy. Inherited.

Stated as part of claim T and C-P: the encoder was trained with labels on 1.8 M scene
photographs. These are claims about a pretrained, non-ImageNet encoder, not about learning
without outside data. T-control is the no-outside-data check, and is expected to have low
accuracy; it shows the cost of the audit does not come from pretraining.

### Reported, not claimed

Tiny ImageNet with the ImageNet encoder (all arms). B0 and B1. All 55 floors per run. Floors
against the never-audited rest of the pool. The CP-predicted lever beside the observed one.

### Not claimed

- **Track A (from scratch) on Tiny ImageNet.** Not run. On the Mac, Phase 1 track A took
  1.3 to 2 hours per CIFAR run (50 epochs, 32x32). The Tiny ImageNet protocol (100 epochs in
  Mammoth's seq-tinyimg, 64x64, twice the images per task) is roughly 16 times the compute:
  about a day per run, so 80 runs would be 2 to 3 months of one machine. Out of scope.
- Any comparison between datasets beyond side-by-side tables. Anything called verified,
  formally proved or Lean-checked.

## 6. Dev stage and the threshold rule (fixed now, before any dev run)

Dev: seeds 20 to 24, role `dev` (trains on 405 per class, audit and reference drawn from the
45-per-class dev val split, no test file, no audit pool). `run_dev.sh` runs every arm of
section 4 for every encoder; `summarize_dev.py` prints the table and the thresholds below.
Dev may be used for nothing else: no hyperparameter, arm, budget or encoder changes on the
basis of dev numbers. If dev shows a bug, the fix and the reason are committed and dev is
rerun in full.

Thresholds, per claim and budget, from the dev means over the 5 seeds
(`claims.propose_thresholds`, committed with this draft and tested):

- floor F = max(0, floor(mean F1(B3) - max(4.0, 3 x sd of F1(B3) across dev seeds)))
- lever L = max(0, min(inherited ceiling, floor(0.5 x mean dev lever)))
- replay kept at 3.0 if the dev mean margin is at least 5.0 at both budgets, else dropped
- price 2.0 and validity 3 of 20: fixed, not from dev

Known differences between dev and confirmatory, not corrected for: 405 vs 450 training images
per class; dev val vs audit pool as held-out set (same distribution, different images); on
Tiny the large-budget dev audit is 597 of 900 held-out images per task, leaving 303 for the
dev reference.

## 7. Confirmatory procedure

After the lock: seeds 300 to 319, every cell once, by `run_confirmatory.sh`. A run killed
before writing its result file is restarted from the beginning with the same seed and that
is reported; a run with a result file is never run again. `score_phase2.py` is run once
after the last cell. After the lock: no threshold change, no added or dropped arm, seed,
budget or encoder, no change to `claims.py`, `score_phase2.py`, `track_b2.py`,
`encoders.py`, `data_tiny.py`, or the Phase 1 files they import. A miss is reported as a
miss, part by part.

## 8. What each outcome means (decided now)

- **T, T-control and C-P all pass:** the paper may say the cost of a certified per-task audit
  (under 2 points of accuracy, with valid floors) was replicated on a second benchmark and
  with an encoder never trained on ImageNet, with no retuning.
- **T passes, T-control fails on floor or lever:** without outside data, Tiny ImageNet
  accuracy is too low for useful floors. Say so; the CIFAR control does not generalise.
- **C-P passes, T fails:** the result holds without ImageNet on CIFAR-100 but does not
  transfer to 200 classes at these budgets. The paper is a CIFAR-100 paper with a stated
  limitation.
- **C-P fails on floor or replay:** the ImageNet caveat of Phase 1 stands; claim B's useful
  accuracy needs an encoder trained on the target concepts.
- **Validity fails anywhere:** the certificate is in question for that setting and nothing
  else in that claim is reported as a result.
- **The ImageNet-on-Tiny run shows floors above test accuracy:** expected from contamination,
  reported as a warning about where the guarantee applies, not as a failure of the method.

## 9. Runtime (estimates from Phase 1 timings on the same Mac, not measured on Tiny ImageNet)

Phase 1 on the M5 Max: one track-B ER-ACE run on CIFAR took 108-110 s on CPU with 8 runs in
parallel; 20 task-1 CIFAR encoders took 36 minutes on MPS. Tiny ImageNet has twice the
images per task (so about 220 s per track-B run) and four times the pixels (so about 15
minutes per task-1 encoder).

| Stage | Work | Estimate |
|---|---|---|
| Downloads | Tiny ImageNet 237 MB, Places365 ResNet-18 45 MB | minutes |
| Dev, features | 3 cached encoder passes at 224 px (Tiny Places, CIFAR Places, Tiny ImageNet) + 5 task-1 encoders | 2 to 3 h |
| Dev, track B | 240 runs (160 ER-ACE) | about 1 h |
| Confirmatory, features | 20 task-1 encoders | about 5 h |
| Confirmatory, track B | 960 runs (640 ER-ACE) | about 4.5 h |
| Total | | about 4 h dev + about 10 h confirmatory |

## 10. Questions for Anthony before the lock

- **Q1. Places365 as the non-ImageNet encoder.** Alternatives: CLIP or DINOv2 (much stronger,
  but trained on web data that includes ImageNet-like images, and DINOv2's LVD-142M was
  built by retrieving images similar to ImageNet), or no pretrained encoder at all
  (T-control only). Recommendation: Places365. It is the cleanest "never saw ImageNet"
  story, the same architecture as Phase 1, and its weakness (scene features, lower
  accuracy) makes the test harder, not easier.
- **Q2. Keep the lever as a claimed part?** It is arithmetic (section 2). Recommendation:
  keep it for continuity but describe it in the paper as a design calculation verified by
  experiment, and lead with price, floor level and validity.
- **Q3. Who locks.** In Phase 1 the lock was delegated to Claude. This draft assumes Anthony
  reviews the thresholds from `DEV_SUMMARY.md` before locking. If he delegates again, that
  goes in the locked file, as in Phase 1.
