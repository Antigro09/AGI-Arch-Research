# Phase 1 preregistration: per-task certified floors on Split CIFAR-100

STATUS: LOCKED

Locked 2026-12-12. This file is self-contained and replaces `PREREG_PHASE1_DRAFT.md`, which
is kept unchanged as the record of how the choices were reached.

**Who decided to lock.** Anthony delegated the decision ("u decide. i want u to make these
decisions and run stuff while i sleep", project thread, 2026-12-12). He had earlier
delegated the six design choices of the draft's section 9 ("choose whatever would make this
paper the strongest", 2026-12-11). He did not review this document before the lock. Every
threshold below was proposed by Claude from dev results and locked by Claude under that
delegation. That is a fact about this study and belongs in any statement about how it was
run.

**What had been read when this was locked.** Dev seeds 0 to 12 only. Training-file images
outside the audit pool, and the 45-per-class validation split, for all dev decisions. The
test file in gate G0 only (role `protocol`, baselines reproduced against published
numbers; no method decision). The audit pool: never, by any code. The test file under any
candidate configuration: never. Seeds above 99: never.

## 1. Gate G0 (passed before this lock)

`results/phase1/G0_RESULT.md`. Rule committed before the runs: 3-seed mean within 2.0
points of X-DER Table I in four cells. DER++ 36.48 / 51.93 against 38.25 / 53.63; ER-ACE
38.28 / 50.41 against 38.75 / 49.72. Passed. DER++ is 1.7 points low in both cells; the
public Mammoth code on the same machine gives 34.88 / 52.34 at seed 0, so the gap is to the
published number and not to this harness. The paper states the gap.

## 2. Data

`data_c100.py`. Split CIFAR-100, 10 tasks of 10 classes in label order, class-incremental,
100-way head. Audit pool: 50 training-file images per class (500 per task), chosen by seed
`20261211`. Role `confirmatory`: every arm trains on the same 450 non-pool images per
class; the pool is never trained on; the test file (1,000 images per task) is scored.

## 3. The certificate

After each task k and for each task j <= k, the floor is the one-sided Clopper-Pearson
lower bound at `0.05 / 55` on the deployed system's accuracy on task j's `a` audit items
(`floors.py`). The audit items of task j are the first `a` entries of
`default_rng([seed, 11, j]).permutation(500)` over that task's pool images, fixed by the
seed before the run. The audit is write-only: no training decision, stopping rule or
hyperparameter reads an audit outcome. F1 is the mean over the nine old tasks of the final
floors, in points. The guarantee (all 55 floors of a run hold at once with probability at
least 95% over the draw of the audit items) is a statement about accuracy on the
training-file distribution of each task, under exchangeability of the audit items with
fresh draws and their independence from the final system. It is a pen-and-paper argument
(`../PHASE0_GUARANTEE.md`). Nothing here is machine-checked.

## 4. Claims

Means over the 20 seeds, unrounded. A value exactly at a threshold meets it. A claim holds
only if every one of its parts holds at both of its budgets. Final average accuracy (FAA)
is on the test file. `score_confirmatory.py`, committed with this lock, is the scoring
rule; if its text and this section disagree, this section wins and the disagreement is
reported.

**Validity (part of every claim).** In the candidate arm, at each budget, at most 3 of the
20 runs have any final old-task floor above that task's accuracy on the test file.

### Claim B (frozen ImageNet encoder)

Stated as part of the claim: the encoder is torchvision's ResNet-18 trained with labels on
ImageNet-1k, which contains most CIFAR-100 concepts. The accuracy of every arm in claim B
depends on that pretraining. With an encoder that has seen no outside data (claim
B-control) the same system reached only 32 to 35% final average accuracy on dev, against
61 to 64% here. Claim B is therefore a claim about the cost of storing an audit on top of
a pretrained encoder, not a claim that this system learns CIFAR-100 continually by itself,
and its accuracy numbers may not be quoted without this paragraph.

Candidate B3: ER-ACE on a linear head over the frozen 512-d features; features stored as
4-bit codes (quantiser fitted on task-1 training features only, tables charged); the head
always sees decoded codes, in training, at test and on the audit; 25% of the byte budget
to audit codes, capped at the 500 pool images per task, bytes freed by the cap go to the
replay buffer; learning rate 0.01, 50 epochs per task, flip augmentation. Budgets
1,536,500 bytes (149 audit items per task) and 6,146,000 bytes (500 per task).

- **B-lever.** F1(B3) minus F1(B4) is at least 10.0 points at 1,536,500 bytes and at least
  5.0 at 6,146,000. B4 is the same system with the audit stored as float32 features (18
  and 74 items per task). Dev: +23.7 and +10.4.
- **B-price.** FAA(B2) minus FAA(B3) is at most 2.0 points at each budget. B2 is the same
  learner with no audit. Dev: 0.8 and 0.4.
- **B-replay.** FAA(B3) minus FAA(nearest class mean with the same audit) is at least 3.0
  points at each budget. Dev: +7.6 and +10.7.
- Validity, on B3.

### Claim B-control (encoder trained on task 1 only, no outside data)

One encoder per run seed: this project's CIFAR ResNet-18 trained from scratch on the
405-per-class dev-training images of task 1, 50 epochs, then frozen (`features.py`,
encoder seed = run seed). Same B3, B2, B4 as above.

- **Lever** at least 5.0 and 4.0 points (dev +13.2 and +9.0). **Price** at most 2.0 at each
  budget (dev 0.8 and below 0). Validity, on B3. No replay claim.
- Stated in advance: this control shows that the storage lever does not come from outside
  data. It does not show good accuracy without outside data.

### Claim A (from scratch)

ResNet-18 from scratch, X-DER protocol as in G0, ER-ACE. The audited arm gives 25% of the
bytes to raw audit images (3,073 bytes each with the label), never replayed. Budgets
6,146,000 bytes (50 audit images per task) and 15,365,000 bytes (125 per task).

- **A-price.** FAA(no audit) minus FAA(audited) is at most 5.0 points at 6,146,000 bytes
  and at most 4.0 at 15,365,000. Dev, one seed: 3.2 and 1.6.
- **A-floor.** F1 is at least 18.0 at 6,146,000 bytes and at least 30.0 at 15,365,000.
  Dev, one seed: 26.2 and 39.7.
- Validity, on the audited arm.

Known weakness, stated now: claim A's thresholds come from one dev seed. If seed-to-seed
spread is larger than the margins, claim A misses and is reported as a miss.

### Reported, not claimed

Class means and float32 replay with no audit (B0, B1) in both encoders. DER++ from scratch
with the same audit, seeds 100 to 104. Floors against the never-audited remainder of the
pool, where that remainder has at least 250 images per task. All 55 floors per run.

### Not claimed

Any comparison of from-scratch arms with frozen-encoder arms. Any comparison with `lid`
on CIFAR-100 (its certificate is over a finite test set, a different guarantee). Anything
called verified, formally proved or Lean-checked.

## 5. Procedure

Seeds 100 to 119. Every cell is run once by `run_confirmatory.sh`, started after this file
is pushed. A run that is killed before it writes its result file (crash, power, sleep) is
started again from the beginning with the same seed and that is reported; a run that wrote
a result file is never run again. The scorer is run once, after the last ER-ACE cell; the
DER++ report may finish later.

After this lock: no threshold changes, no other bound, no added or dropped arm, seed or
budget, no change to `score_confirmatory.py`, `floors.py`, `track_b.py`, `run.py`,
`methods.py`, `representations.py`, `features.py`, `data_c100.py`. A miss is reported as a
miss, part by part.

Differences from the dev runs, known in advance: confirmatory arms train on 450 images per
class (dev: 405), the held-out set is the 500-per-task pool (dev: 450-per-task validation
split), and accuracy is on the test file (dev: validation split). Thresholds were set from
dev numbers with margins; they were not adjusted for these differences.

## 6. What a miss would mean (decided now)

- B-lever misses: the storage lever is not established on natural-image features and the
  paper has no main result beyond MNIST.
- B-replay misses: replay adds little on a frozen encoder and the contribution is an audit
  protocol, not a continual-learning method.
- Claim A misses on A-floor: from-scratch floors are too low to be useful at these budgets
  and the paper says so.
- Validity fails anywhere: the certificate itself is in question and nothing else in that
  claim is reported as a result.
