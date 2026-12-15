# Phase 1 preregistration: per-task certified floors on Split CIFAR-100

STATUS: DRAFT. NOT LOCKED. For Anthony's review.

Written 2026-12-10, before any CIFAR-100 image was read by any code in this project and
before any Phase 1 training run. To lock: resolve every item in section 9, replace every
`[PROPOSED]` by a final value, copy this file to `PREREG_PHASE1.md`, set the status line to
`STATUS: LOCKED`, commit and push. The code refuses the audit pool and seeds above 99
before that. Only Anthony decides to lock.

## 1. What Phase 0 showed and what it did not

On MNIST, an arm that spends part of a 2,000-example byte budget on 1-bit audit examples
certified per-task accuracy floors 7.45 (Split) and 10.62 (Permuted) points above the
uncompressed audited baseline, with no floor above measured accuracy in 20 of 20 runs.
MNIST with an MLP is not accepted as evidence at a workshop today, 1-bit pixels do not
work on natural images, and the comparison was against our own baseline (a), not against
a published method reproduced at its published number.

## 2. Gate G0 (before anything below)

`README.md`, "Gate G0". DER++ and ER-ACE, buffers 500 and 2000, seeds 0 to 2, X-DER
protocol, 3-seed mean within 2.0 points of X-DER Table I in all four cells. If G0 fails,
this preregistration is not locked and nothing below is run.

## 3. Data

`data_c100.py`. Split CIFAR-100, tasks of 10 classes in label order, class-incremental,
100-way head. Audit pool: 50 training images per class (500 per task, 5,000 in total),
seed `20261211`, fixed by index and label. Never trained on by any arm, never read in any
dev run. Dev decisions use the 45-per-class validation split only. The test file is read
in G0 (role `protocol`) and in the confirmatory run, nowhere else. [PROPOSED]

Every confirmatory arm trains on the same 450 images per class.

## 4. Arms

Two tracks. Track A is the one a reviewer will compare with the literature. Track B is
where the storage lever lives. They are separate claims and neither rescues the other.

**Track A, from scratch (ResNet-18, X-DER protocol).** The network changes during
training, so a stored feature goes stale and only raw images can be audited.

- A0 `derpp`, A1 `er_ace`: the G0 baselines at the byte budget, no audit. They certify
  nothing. They give the accuracy an uncertified learner gets from the same bytes.
- A2 `derpp+audit`, A3 `er_ace+audit`: the same learner; a share of the byte budget holds
  `a` raw audit images per task, drawn from the audit pool in an order fixed by the seed,
  never replayed, never trained on. Floors are Clopper-Pearson on those images.

**Track B, frozen encoder (same encoder in every arm, trainable linear head or small MLP).**

- B0 nearest class mean on the frozen features (stores 100 means, 100 x 2,048 bytes).
- B1 replay of float32 features (latent replay), no audit.
- B2 replay of quantised features, no audit (REMIND-style, with scalar quantisation).
- B3 the candidate: quantised feature replay plus quantised feature audit with matched
  inference. The deployed system quantises its own features, so its accuracy on a stored
  code is its accuracy on that image.
- B4 B3 with float32 audit features: the same audit at 4 to 32 times the bytes. This is
  the control that isolates the storage lever.

## 5. Budgets

Bytes, by `budget.py`. Two budgets: 1,536,500 (500 raw examples) and 6,146,000 (2,000).
DER++ logits are charged. Quantiser tables are charged. In track B the encoder is shared
by all arms and reported, not charged; track A and track B are never compared with each
other on bytes. [PROPOSED]

## 6. The certificate

As Phase 0 (`../PHASE0_GUARANTEE.md`), unchanged in form: after the last task, for each
task j, the floor is the one-sided Clopper-Pearson lower bound at `0.05 / N` on the final
system's accuracy on task j's stored audit items, `N = T(T+1)/2 = 55`. All 55 floors of a
run hold at once with probability at least 95% over the draw of the audit items, provided
the audit items of task j are exchangeable with fresh draws from task j's training-file
distribution and independent of the final system.

What that gives with 500 pool images per task is fixed arithmetic, not a result:

| True accuracy on the audit items | Floor, n = 100 | Floor, n = 500 |
|---|---|---|
| 40% | 25.3 | 33.2 |
| 50% | 34.3 | 43.0 |
| 60% | 44.0 | 53.0 |
| 80% | 65.2 | 73.9 |

(Computed with `gate.clopper_pearson_lb` at 0.05 / 55.) Old-task class-incremental accuracy for DER++ at buffer 500 is
typically well under 40%, so track A floors will be low numbers. That is the honest size
of the claim on this benchmark.

Three things that are different from Phase 0 and need a ruling:

1. **Independence under early stopping or model selection.** If any training decision
   reads the audit outcomes (a gate, a revert), the final system depends on the audit
   items and the simple guarantee fails. Phase 1 proposes: audit items are write-only
   until the end. No gate. [PROPOSED]
2. **Augmented stream, unaugmented audit.** The floor is on unaugmented images from the
   training file, which is what is deployed. No issue, but stated.
3. **Track B, quantiser fitted on task 1.** The quantiser is fixed before any audit item
   is encoded and never refitted. The encoder is fixed before the run. So the deployed
   system does not depend on the audit items.

## 7. Claims [ALL PROPOSED; thresholds to be set from dev runs on dev seeds and the
validation split, never from the audit pool, then frozen here]

Seeds 100 to 119, run once.

- **P1-A (price of certification, from scratch).** At each budget, the audited arm's
  final average accuracy is within X points of its unaudited twin's, and its mean
  certified floor F1 is at least Y. Validity: at most 3 of 20 runs with any final floor
  above that task's accuracy on the never-audited remainder of the pool.
- **P1-B (the storage lever).** At each budget, B3's F1 is at least Z points above B4's,
  and B3's final average accuracy is within W points of B2's. Same validity rule.
- **Not claimed:** anything comparing track A with track B; anything about `lid` unless
  the authors' code reproduces its own paper here first; anything called verified or
  Lean-checked.

F1 is Phase 0's: the mean over old tasks of the final floors.

A miss is reported as a miss. No rerun, no other bound, no added claim.

## 8. What would make this not worth a workshop paper (decide now, not after)

- G0 fails and cannot be fixed.
- Track A floors are below about 20 points at both budgets: a certificate that low is not
  interesting, and the paper would have to be about track B alone.
- In track B, B0 (class means, no replay at all) is within a couple of points of every
  replay arm. Then replay is irrelevant on a frozen encoder, and the audit is a cheap
  add-on to a solved problem. Still a result (a certificate for almost free), but a much
  smaller one, and the framing changes from "continual learning method" to "audit
  protocol".

## 9. Open decisions for Anthony

1. **Which frozen encoder.** (a) ImageNet-1k supervised ResNet-18 from torchvision: simple
   and standard, but ImageNet contains most CIFAR-100 concepts, a known objection to
   pretrained continual learning. (b) Self-supervised ImageNet encoder: same data overlap,
   no label overlap. (c) Encoder trained on task 1 only and then frozen: no outside data,
   weakest features, the cleanest story. My recommendation: (a) as the main result because
   reviewers know it, (c) as the control that answers the leakage objection.
2. **Is track A in the paper's claims or only a baseline table?** It costs about 9 hours
   for G0 and roughly 5 days of M5 time for 20 seeds times 4 arms times 2 budgets (160 runs at about
   45 minutes, estimated from synthetic-data timing), less if runs are packed in parallel. I
   recommend running it: without a from-scratch result the paper is a frozen-feature paper
   and competes with RanPAC-style methods it does not beat.
3. **Audit share and bit width for B3** are chosen on dev seeds and the validation split.
   Proposed grids: audit share 10, 25, 50% of bytes; int8, int4, 1 bit.
4. **Tiny ImageNet** after CIFAR-100 passes, same design, its own preregistration. Not in
   this lock.
5. **The 2.0-point G0 tolerance** and the 3-of-20 validity rule (kept from Phase 0).
6. **Whether the remainder of the pool or the test file is the validity reference.**
   Phase 0's binding check was the test file; its check on never-audited pool images found
   4 of 20 runs on Split-MNIST with a floor above measured accuracy (largest excess 0.99
   points), more than the guarantee's nominal rate suggests, and that is unexplained. With all 500 pool
   images per task stored there is no remainder; with fewer there is. Proposed: remainder
   of the pool is the binding check, the test file is reported.

## 10. Decisions taken (2026-12-11)

Anthony delegated the choices of section 9 ("choose whatever would make this paper the
strongest", project chat, 2026-12-11 00:20 EST). He did not pick option by option, and he
has not reviewed this document. The choices below are Claude's recommendations, taken
under that delegation. This file stays a draft until the dev results and the DER++
diagnosis have been reported to him.

1. Encoder: (a) ImageNet-1k supervised ResNet-18 is the main track B result; (c) an encoder
   trained on task 1 only and then frozen is the control for the leakage objection.
2. Track A (from scratch) is a claim, not only a table.
3. Dev grid for track B: audit share 10, 25, 50% of bytes; float32, int8, int4, 1 bit.
4. Tiny ImageNet: later, with its own preregistration.
5. G0 tolerance 2.0 points (used; passed). Validity rule: more than 3 of 20 runs fails.
6. Validity reference: held-back training-file images the system never trained on or
   audited decide; the test file is reported beside them.

"Strongest" is read here as: the claim most likely to survive a hostile reviewer, not the
largest number. No threshold is set to be easy to pass, and nothing in sections 3, 6 or 8
is loosened.

## 11. Proposed final claims after the dev stage (2026-12-11). STILL A DRAFT.

This section replaces section 7 and decision 6 of section 10 if Anthony accepts it. Dev
evidence: `results/phase1/TRACKB_DEV_imagenet.md`, `TRACKB_DEV_task1.md` (903 runs each,
dev seeds 10 to 12), `TRACKA_DEV.md` (12 runs, dev seed 10), all scored on the validation
split. The audit pool and the test file were not read in the dev stage.

Confirmatory: seeds 100 to 119, each run once, role `confirmatory` (450 training images per
class; audit pool of 500 per task; test file). Means over the 20 seeds, unrounded.

**Frozen configuration of the candidate (B3):** ER-ACE on a linear head, 4-bit codes, 25%
of the byte budget to the audit (capped at the 500 pool images per task; bytes the cap
frees go to the buffer), head learning rate 0.01, 50 epochs, flip augmentation. Budgets
1,536,500 and 6,146,000 bytes. Chosen on dev because it is at or near the best F1 at both
budgets without the audit taking the whole held-out set at the smaller one.

**Claim B (main; ImageNet encoder).** At both budgets:
- B-lever: F1 of B3 minus F1 of B4 (the same system with the audit stored in float32) is
  at least 10.0 points at 1,536,500 bytes and at least 5.0 at 6,146,000. Dev: +23.7, +10.4.
- B-price: final average accuracy of B3 is at most 2.0 points below B2 (the same learner,
  no audit). Dev: 0.8 and 0.4 below.
- B-replay: final average accuracy of B3 is at least 3.0 points above class means with the
  same audit. Dev: +7.6 and +10.7.
- Validity: at most 3 of 20 runs with a final old-task floor above that task's accuracy
  on the test file (1,000 images per task).

**Claim B-control (encoder trained on task 1 only, one encoder per run seed).** B-lever
at least 5.0 and 4.0 points (dev +13.2, +9.0); B-price at most 2.0 (dev 0.8 and below 0);
same validity rule. No B-replay claim. Stated in advance: this control shows the lever
without outside data; it does not show good accuracy without outside data. On dev it
reaches 31.6% and 34.6%, against 45.8% for from-scratch ER-ACE with an audit at the larger
budget. The accuracy of claim B comes from ImageNet pretraining and the paper says so.

**Claim A (from scratch, ER-ACE, raw-image audit, 25% of bytes).** Budgets 6,146,000
(50 audit images per task) and 15,365,000 (125 per task).
- A-price: the audited arm's final average accuracy is at most 5.0 points below the
  unaudited arm's at 6,146,000 bytes and at most 4.0 at 15,365,000. Dev (one seed): 3.2, 1.6.
- A-floor: F1 at least 18.0 and 30.0. Dev (one seed): 26.2 and 39.7.
- Same validity rule.
DER++ with the same audit is run on seeds 100 to 104 and reported, not claimed.

**Why decision 6 is reversed.** The dev grid showed that the best configurations audit
almost every held-out image of a task, leaving as few as 2 for the reference, and at 150
reference images the reference accuracy has a standard error near 4 points, as large as
the gap the check is meant to detect. "Floors above reference" counts on dev are therefore
noise where the reference is small and are not evidence about validity. The test file
decides, as in Phase 0; the pool remainder is reported where it has at least 250 images.

**Not claimed:** any comparison of track A with track B; anything about `lid` on
CIFAR-100; anything called verified.

**Cost:** track A about 34 hours of M5 time for ER-ACE (80 runs) plus about 13 for the
DER++ report; track B minutes, plus about 2 hours to train 20 task-1 encoders.
