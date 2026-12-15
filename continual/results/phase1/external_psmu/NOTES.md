# The authors' code of "Provably Safe Model Updates" reproduces its paper here

2026-12-10. Repository `github.com/leoelm/ProvablySafeModelUpdates` (MIT), commit `1aa3f5a`,
pushed 2026-03-24. Rounds 2 to 4 said the code was not public; it is. Run with
`continual/phase1/external/run_psmu_mnist_cil.py`, which repeats the authors' own
`scripts/run_mnist_cil.py` path without its online logging (no account, nothing uploaded)
and with the device as a flag. The method and its configuration are untouched. CPU,
torch 2.15.0, 5 to 9 minutes per seed.

Split-MNIST, class-incremental, no buffer, "PGD w/ LID". Mean accuracy over the tasks seen,
after tasks 1 to 5:

| | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| Paper, Fig. 3 (read from its vector file in round 4) | 0.991 | 0.674 | 0.463 | 0.346 | 0.277 |
| Authors' code here, mean of seeds 0 to 4 | 0.992 | 0.672 | 0.465 | 0.346 | 0.277 |

Certificate: first task's box 0.870 here against 0.878 in the paper; mean over the five
tasks at the end (the last task has none, counted as 0, as the authors' wrapper does)
0.235 against 0.248. The paper averages 100 seeds; this is 5. Per-seed files are in this
folder.

## What this changes

1. **Round 4's reimplementation (`lid.py`, `lid_paper.py`) was the problem, not the paper.**
   The paper's numbers are real and reproducible from its code. Any future comparison with
   `lid` uses the authors' code, not ours.
2. **What their certificate is.** As `scripts/run_mnist_cil.py` and
   `src/trainer/IntervalTrainer.py` are written, the box for a task is searched on, and its
   certificate computed over, a batch of 400 images drawn from that task's **test** set
   (`trainer.compute_rashomon_set(test, ...)`, `n_certificate_samples = 400`). The
   certificate is a statement about those 400 images holding for every model in the box.
   It is not a confidence bound on accuracy over the task's distribution. Ours is. The two
   are different objects, and a fair comparison has to say so: theirs is deterministic on a
   finite set, ours is statistical on a population. To compare on one scale, their box can
   be scored the way ours is: Clopper-Pearson on the held-out images the box certifies.
   That has not been done.
3. **Their setting is small.** A 6,179-parameter network, 5 epochs, final accuracy 27.7%
   on Split-MNIST class-incremental. Whether the interval method runs at all on ResNet-18
   and CIFAR-100 is untested; their repository has a CIFAR-10 notebook, not read yet.
