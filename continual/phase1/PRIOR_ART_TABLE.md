# Prior-art comparison: certified or guaranteed continual learning

Compiled 2026-12-14 for the Phase 1 write-up. Our numbers come from this repository:
`continual/results/phase1/CONFIRMATORY_RESULT.md` (commit 9178ccc, seeds 100 to 119) and
`continual/results/phase0/SUMMARY.md` (seeds 200 to 219). Other papers' numbers come from their
papers and, for Provably Safe Model Updates, from the authors' released code run here
(`continual/results/phase1/external_psmu/`). This file does not edit the paper.

## How to read this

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

## Table 1: what each method guarantees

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

## Table 2: numbers on the benchmarks both sides ran

### Split-MNIST, class-incremental (5 tasks of 2 classes, one 10-way head)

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

### Split CIFAR-100, class-incremental (10 tasks of 10 classes, one 100-way head)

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

## 3. Where we lose (state these in the paper)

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

## 4. Where we win (fair to claim, with the caveats above)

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

## 5. What would make the comparison fair (not run)

- Score PSMU's box the way we score ours: Clopper-Pearson on images that neither the box search
  nor training touched. This needs a held-out split in their script, a small code change.
- Run PSMU with a replay buffer at 1,570,000 bytes on Split-MNIST, so memory is matched.
- Run CoP2L on our Split CIFAR-100 with the same frozen ImageNet ResNet-18 at matched bytes, if
  its code is released. That is the comparison a reviewer will ask for first.

## Sources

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
