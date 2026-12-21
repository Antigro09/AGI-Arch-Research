# Phase 6 preregistration (draft): head-to-head with PSMU on Split CIFAR-100

STATUS: DRAFT, NOT LOCKED

Written 2026-12-21, before any Phase 6 run on real data. The code has run only on synthetic
features. Results there informed two decisions, both recorded in section 9.

## 1. Question

Phase 5 beat Provably Safe Model Updates (PSMU, arXiv 2512.01899) on Split-MNIST only. Does the
result hold on Split CIFAR-100, with PSMU's certificate made valid the same way?

1. **At PSMU's memory.** With the bytes of one PSMU box (410,400) as our whole budget, is our mean
   final old-task floor above PSMU's?
2. **At our memory.** With 6,146,000 bytes for both (the Phase 1 and Phase 3 budget), is our floor
   above that of PSMU's buffer variant carrying our audit?

## 2. What PSMU's authors did and did not run (code and paper read)

- **They never ran CIFAR-100 as a benchmark.** Their CIFAR experiment is CIFAR-10 in 5 tasks, on
  frozen ResNet-18 features with a linear head (`notebooks/cifar10_resnet_all.ipynb`). So there is
  no published CIFAR-100 number to reproduce, and no gate against one. The paper must say so.
- **Their encoder can't be used here.** The notebook loads a ResNet-18 pretrained on CIFAR-100, so
  it has seen this benchmark's labels. Its weights are not in the repository either.
- **Their method carries over in shape.** Frozen ResNet-18 features and a linear head is exactly
  Phase 1's track B. Phase 1's encoder is ImageNet-trained. A box covers 51,300 weights,
  2 x 4 bytes each.
- `configs/IntervalTrainer.py` gives CIFAR a checkpoint interval of 20. Their notebook and the
  paper's Table II use 2. We use 2.
- Their buffer loop stops for good once any task's share of the buffer is used up. With 7 calls
  allowed per task, on 10 tasks that can happen at task 2 or 3.

## 3. Setup

- **Benchmark:** Phase 1's Split CIFAR-100: 10 tasks of 10 classes in label order,
  class-incremental, one 100-way head, no task identity. Frozen ImageNet ResNet-18 features, 512-d.
  Task-incremental is not used: with a linear head and masked outputs, tasks share no weights
  that matter, so nothing is forgotten and there is nothing to certify.
- **Roles (Phase 1's split):** dev learns from Phase 1's train role and certifies on its dev val
  split (450 images per task). Confirmatory learns from train + val and certifies on the audit pool
  (500 per task). In both, 30 learning images per class are set aside for every arm (`decide`).
- **The test file is read in confirmatory runs only,** for measured accuracy and the validity
  check. In dev, `decide` is the accuracy reference.
- **The audit pool is not fresh.** Phases 1 and 3 certified on it. No choice in this phase was made
  from those results: our settings were locked before Phase 1 read the pool, and PSMU's are tuned
  on dev images only.
- **PSMU code:** commit `1aa3f5a`, unmodified, cloned at run time.

## 4. Arms

| Arm | Learner | Memory | Certificate |
|---|---|---|---|
| **P1** | Their `IntervalTrainer`, no buffer, raw float features | one box, 410,400 B | worst case over the box on the task's held-out images, counted right after the box search; Clopper-Pearson (CP) at 0.05/9 |
| **P2** | Their `BufferTrainer`, 4-bit codes | 6,146,000 B: box, buffer, our audit | our write-only audit, CP at 0.05/55 |
| **U** | Phase 1's locked pipeline: ER-ACE head, 4-bit codes, no flips | 6,146,000 B: replay, audit | write-only audit, CP at 0.05/55 |
| **Ubox** | same as U | 410,400 B: 1,165 codes, audit 39 per task | same as U |
| V, Vbox | PSMU's CIFAR recipe plus plain replay of codes | as U, Ubox | same as U. **Reported, not claimed** |

- **P1's certificate** is Phase 5's: the box is fit on 400 training images, the held-out counts are
  taken while the task's data is at hand, and training on the next task picks the box without
  looking at them. A task whose certifying box does not hold the final weights gets floor 0.
- **Audit size:** Phase 1's 25% share, capped at the held-out images: 500 per task at 6,146,000 B,
  39 at 410,400 B. At 39 images no floor can exceed 83.6. P1's ceiling is 99.0.
- **Bytes:** a code is 256 B, plus 1 for the label and 4 for the image id. Quantiser tables, the
  outcome log and the counts are charged. The head and the shared encoder are not, for any arm.
- **P2's decisions** (when to call the buffer, early stopping) use `decide`. Their script uses test.
- **Choices that favour PSMU:** it is tuned and we are not; P1 pays for 9 statements, not 55; P1
  uses uncompressed features; its de-bias range sees all tasks' training features, as in their
  notebook; our arms lose Phase 1's flip augmentation.

## 5. Tuning PSMU (seeds 85 to 87, dev images)

There are no published settings for this benchmark, so an untuned PSMU would be a straw man.
`tune6.py` fixes the grid and the rule: highest mean F1 over the three seeds, ties to the setting
listed first, which starts with the released one.

- **P1, 24 settings:** accuracy allowance {0.2, 0.1, 0.35, 0.6} x learning rate {0.02, 0.005} x
  epochs {5, 20, 50}.
- **P2, 36 settings:** allowance {0.2, 0.1, 0.35} x target accuracy {0.65, 0.8} x buffered images
  held out of training or not x how the buffer is spent: as released; spread so it lasts to the
  last task; or reused in full at every call (up to 3 per task). The last two are ours and exist to
  help PSMU. Learning rate and epochs come from P1's choice, epochs capped at 20.
- **Amendment, 2026-12-21, during tuning.** P1's choice moved the epochs to 20, which left the
  exact released P2 setting (5 epochs) out of the grid. It is added as a 37th candidate, listed
  first. When this was written, P1's grid was done and 9 P2 runs had been seen, all seed 85 with
  the released buffer policy. The change can only help PSMU.
- **Second amendment, 2026-12-21, during tuning: grid edges.** If a grid's winner sits on its outer
  allowance, the search goes further on that side with the winner's other settings: P1 at 0.1 adds
  0.05 and 0.02; P2 at 0.35 adds 0.6 and 1.0 (constraint off), each with buffered images held out
  or not. These join the ranking. When this was written, P1's winner was known to be at 0.1 and
  P2's seed-85 winner at 0.35 (reuse policy, F1 44.3). It can only help PSMU on the tuning seeds.

The choice is written to `psmu_config.json` and committed before dev. If a setting crashes, it is
recorded, and any change to the grid is written here before dev.

## 6. Claims (confirmatory, seeds 800 to 819, means over seeds, unrounded)

F1 is the mean over old tasks (1 to 9) of the final system's floors, in points.

- **K1 (PSMU's memory):** mean of F1(Ubox) - F1(P1), paired by seed, is at least t1.
- **K2 (our memory):** mean of F1(U) - F1(P2), paired by seed, is at least t2.
- **K3 (validity):** for each of U, Ubox, P1 and P2, at most 3 of 20 runs have a final old-task
  floor above that task's test accuracy.

**Threshold rule (Phases 3 to 5, unchanged).** From dev seeds 80 to 84:
`t_k = max(0, floor(mean diff - max(4.0, 3 x sd)))`. K_k is claimed only if its dev mean difference
is above 4.0. If a dev difference is negative, the paper says PSMU wins there.

**Reported, not claimed:** V and Vbox against P2 and P1; every arm's accuracy; floors per task;
PSMU's released-style certificate (worst case on the images the box was fit on) minus P1's valid
floor; containment; buffer calls; the full tuning table.

**Not claimed:** anything about CIFAR-10, task- or domain-incremental learning, or other encoders.
The scope difference from Phase 5 still holds: PSMU's box covers every model inside it, ours only
the models it audited.

## 7. Procedure

`run_queue6.sh tune`, commit, `run_queue6.sh dev`, commit, lock, `run_queue6.sh confirmatory`.
The lock is `PREREG_PHASE6.md`: this text, `STATUS: LOCKED`, and a json block with t1, t2,
K1_claimed, K2_claimed and code_sha256. **No verdict** if a run is missing or carries another code
hash, PSMU commit or role. After the lock nothing changes. A miss is reported as a miss.

## 8. What each outcome means (decided now)

- **K1 and K2 pass:** the Phase 5 result holds on CIFAR-100, against a tuned PSMU.
- **K1 fails or is unclaimed, K2 passes:** our advantage on CIFAR-100 needs room to store data.
- **K2 fails or is unclaimed:** PSMU's learner with our audit matches our pipeline. The audit still
  stands, but "beats PSMU" is limited to Split-MNIST.
- **Vbox is not above P1 while Ubox is:** the win at PSMU's memory comes from the ER-ACE learner.
  The paper says so.
- **K3 fails for an arm:** its floors are invalid here, and any claim using them is void until
  explained.
- **Expected weakness to state either way:** without a buffer PSMU protects task 1 and then can
  hardly learn later classes. Most of any K1 gap is PSMU's lack of plasticity in class-incremental
  learning, which its own paper calls extremely challenging. It is not a tighter certificate.

## 9. Decisions made after the synthetic smoke runs

Synthetic features (100 Gaussian classes, 512-d) were used to test the code. Seen there:

1. PSMU's released buffer loop ran out of buffer at task 2 or 3. The `spread` and `reuse` policies
   were added to the tuning grid because of that.
2. Our arms were first written with PSMU's recipe plus plain replay, as in Phase 5. That learner
   forgot heavily at 410,400 B (F1 about 8). The claimed arms were then set to Phase 1's locked
   pipeline, the system the paper is about, and the first version was kept as V and Vbox. No real
   data had been touched, but it was a choice made after seeing a weak number, so the paper reports
   V and Vbox next to U and Ubox.

## 10. Open question for Anthony

Who locks t1 and t2 after dev: Anthony, as in Phases 4 and 5 (recommended), or Claude by the rule.
