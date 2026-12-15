# Phase 1: certified floors on Split CIFAR-100

**Status (2026-12-10): harness written and smoke-tested on synthetic data only. No real
run has happened. CIFAR-100 is not on disk yet. Nothing here is evidence.**

Phase 0 (MNIST, 1-bit pixels) is in `../PREREG_PHASE0.md` and `../results/phase0/`. Phase 1
asks whether the per-task Clopper-Pearson floors survive on a benchmark a workshop reviewer
accepts, and whether storing compact frozen-encoder features instead of raw images is the
storage lever that 1-bit pixels were on MNIST (1-bit pixels barely helped on CIFAR-10).

The preregistration is a draft: [PREREG_PHASE1_DRAFT.md](PREREG_PHASE1_DRAFT.md). It is not
locked and must not be locked before Anthony has reviewed it. The code refuses the audit
pool and seeds above 99 until `PREREG_PHASE1.md` exists with `STATUS: LOCKED`.

## Files

| File | What it is |
|---|---|
| `data_c100.py` | Split CIFAR-100, 10 tasks of 10 classes in label order. Raw-byte loader with the published MD5. Fixes three disjoint roles: audit pool (50 per class), dev validation (45 per class), train. |
| `model.py` | ResNet-18 as in Mammoth (3x3 stem, no max-pool, 11.2 M parameters), and the cosine head of the original ER-ACE code. |
| `augment.py` | Random crop with 4-pixel padding and horizontal flip, batched on the device, checked against torchvision. |
| `methods.py` | `sgd`, `joint`, `er`, `derpp`, `er_ace`, written against Mammoth's code step for step, and the reservoir buffer. |
| `representations.py` | What is stored and what the network sees: raw images, or quantised frozen-encoder features (fp32, fp16, int8, int4, 1 bit) with matched inference. |
| `budget.py` | The byte ledger. Every stored byte is charged, including DER++ logits and quantiser tables. |
| `run.py` | One run to one JSON under `../results/phase1/<role>/`. |
| `../tests/test_phase1.py` | 26 tests, no download. |

## Gate G0: reproduce the baselines first

Nothing else in Phase 1 starts until this passes. If it fails, stop and fix the harness.

Protocol: X-DER (Boschini et al., TPAMI 2022, arXiv 2201.00766), which is Mammoth's
`seq-cifar100`: ResNet-18 from scratch, SGD, 50 epochs per task, batch 32, replay batch 32,
learning rate divided by 10 at epochs 35 and 45 and reset at each task, crop and flip on
stream and replay independently, full 50,000 training images, scored on the test file,
class-incremental final average accuracy.

Targets (X-DER Table I) and the hyperparameters X-DER chose (its appendix E-B; Mammoth's
`utils/best_args.py` has the same values):

| Method | Buffer 500 | Buffer 2000 | lr | other |
|---|---|---|---|---|
| Fine-tune (`sgd`) | 9.43 | | 0.03 | |
| Joint | 70.44 | | 0.03 | |
| ER | 22.10 | 38.58 | 0.1 | |
| ER-ACE | 38.75 | 49.72 | 0.03 | |
| DER++ | 38.25 | 53.63 | 0.03 | alpha 0.1, beta 0.5 |

All with momentum 0 and weight decay 0.

**Pass rule (proposed, fixed before the first real run):** over seeds 0, 1, 2 the mean
final accuracy of DER++ and of ER-ACE is within 2.0 points of the published value at both
buffer sizes (four cells). `sgd` within 2.0 and `joint` within 3.0 are sanity checks. No
hyperparameter is tuned to pass. A miss is reported with the numbers and the harness is
debugged against Mammoth itself, run on this machine for one seed.

Known risks to G0, stated before running:

- **ER-ACE has two versions.** Mammoth today replaces the head with a cosine classifier
  (`--use_custom_classifier`, default on, added December 2024). The X-DER numbers are from
  2022, when Mammoth's ER-ACE used the plain linear head. The default here is the 2022
  version; `--cosine-head` gives the other. Both will be reported if they differ.
- **Mammoth's `derpp.yaml` says alpha 0.3; `best_args.py` and the paper say 0.1.** The
  paper's value is used.
- **X-DER does not say in the main text how many runs its means are over.** A 2-point
  tolerance on a 3-seed mean is my judgement of what "matches" means, not a published
  standard.
- **MPS is not bit-reproducible** and differs from the CUDA runs behind the published
  numbers. Seeds fix the data order, augmentation and reservoir draws, not the float
  results. The G0 runs say which device they used.

Commands, once CIFAR-100 is at `continual/data/CIFAR100/cifar-100-binary.tar.gz`:

```bash
source .venv-continual/bin/activate
python -m pytest -q continual/tests/test_phase1.py
for s in 0 1 2; do for m in 500 2000; do
  python continual/phase1/run.py --method derpp  --buffer $m --seed $s --role protocol
  python continual/phase1/run.py --method er_ace --buffer $m --seed $s --role protocol
done; done
python continual/phase1/run.py --method sgd --seed 0 --role protocol
python continual/phase1/run.py --method joint --seed 0 --role protocol
```

Measured on synthetic data on the M5 Max with MPS: about 43 ms per DER++ step and 27 ms per
ER-ACE step, so about 55 and 35 minutes per run (78,125 steps). The 12 gate runs are about
9 hours if run one after another. Not measured on real data.

## Data roles

The published numbers use all 50,000 training images, so G0 does too (`--role protocol`).
G0 makes no decision about the method and computes no certificate.

Everything after G0 holds back the audit pool: 50 images per class, 5,000 in total, chosen
by index and label with the seed `20261211`, before any CIFAR-100 image has been looked at
by any code in this project. Dev runs (`--role dev`) train on 405 images per class and are
scored on the 45-per-class validation split. The audit pool is returned only by the
confirmatory role, after the lock. `dev_test` trains on 450 per class and scores on the
test file; it is for reporting frozen baselines, not for choosing anything.

Cost, stated plainly: every arm in the confirmatory comparison trains on 90% of the data,
so its accuracies will be a little below the published ones and are not comparable to them.
G0 is the only place the published numbers are the yardstick.

## Budget accounting

`budget.py` has the rules. The ones that change conclusions:

- A raw image is 3,072 bytes and a label 1 byte. "Buffer 500" is 1,536,500 bytes.
- DER++ stores a 100-way float32 logit vector per example, 400 bytes. Mammoth's "buffer
  500" for DER++ is 1,736,500 bytes, 13% more than ER-ACE's. At equal bytes DER++ gets 442
  examples. Both conventions are reported; the byte one is the binding one for claims.
- A 512-dimensional feature is 2,048 bytes in float32, 512 in int8, 256 at 4 bits, 64 at
  1 bit, plus the quantiser's tables once (4,096 or 6,144 bytes).
- **The frozen encoder is 11.2 M parameters, 44.7 MB in float32. The whole "buffer 2000"
  is 6.1 MB.** If the audited arm uses a frozen pretrained encoder and a baseline does not,
  the encoder is charged to the audited arm and the comparison is lost on bytes before it
  starts. The only honest comparison is one where every arm has the same frozen encoder,
  and then the encoder is reported as shared and the buffer budget is compared. A reviewer
  can still say that with 45 MB of encoder on the device a 1.5 MB buffer limit is
  artificial. I do not have a good answer to that yet; see the draft's open questions.

## External baselines

- **Provably Safe Model Updates (`lid`, arXiv 2512.01899).** The authors' code is now
  public: `github.com/leoelm/ProvablySafeModelUpdates`, MIT, pushed 2026-03-24. Rounds 2 to
  4 said it was not public and used a reimplementation that did not reproduce the paper.
  It has `scripts/run_mnist_cil.py` and a `notebooks/cifar10_resnet_all.ipynb`. Not cloned
  or run yet (needs Anthony's go-ahead to run outside code). Plan: reproduce its
  Split-MNIST figure with its own script first, then decide whether it scales to
  CIFAR-100 at all. If it does not, the paper says so and compares on its benchmarks.
- **InterContiNet (ICML 2022):** `github.com/gmum/InterContiNet`, MIT. Also reimplemented
  inside the repository above.
- **Certified Continual Learning (Pham and Sun, ISSTA 2024):** code appears to be in
  `github.com/longph1989/Socrates` (`source/run_continual.py`), last pushed 2023. Regression
  and small verified networks; not expected to run on CIFAR-100. Cite, do not benchmark,
  unless it turns out to be easy.
- **Mammoth** (`github.com/aimagelab/mammoth`, commit `d5aa312`): read for the protocol,
  not run. Run it for one seed only if G0 misses.

## Prior art for the storage lever (this is not new, and the paper must say so)

Replaying stored features of a frozen or partly frozen network is well known: latent
replay (Pellegrini et al., IROS 2020), REMIND (Hayes et al., ECCV 2020, product-quantised
features, the closest to "quantised frozen features"), and the pretrained-backbone
literature (L2P, RanPAC, SLCA, FeTrIL) where a frozen encoder with a simple classifier
already beats from-scratch replay by a wide margin. What Phase 1 can claim is narrower:
that compact stored features make a **statistical audit** cheap enough to certify per-task
floors under a byte budget, with matched inference so that the stored code is exactly what
the deployed system sees. If the frozen-feature arm is run, a nearest-class-mean baseline
and REMIND-style replay on the same encoder are required baselines, or the result is not
interpretable.
