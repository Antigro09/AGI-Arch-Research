# Round 4 held-out result (seeds 100 to 119, total memory 2000 examples)

Frozen variant: `b1_a600_r99_charged` (`b1_a600_r385_charged` on Split CIFAR-10), bounds cp. Means over 20 seeds, in points.
F1 is claim 1 (per-task floors, shared 95%), the only preregistered claim. Claim 2 (one bound on the
average) was dropped before any held-out run and is not scored here. Split-MNIST and Permuted-MNIST
decide the claim. Split CIFAR-10 is secondary and decides nothing.

| Benchmark | What | F1 | Test accuracy, old tasks | Accuracy | Wall s | Runs with a floor above test accuracy, of 20 |
|---|---|---|---|---|---|---|
| Split-MNIST | frozen variant | 87.50 | 91.30 | 92.13 | 9 | 0 |
| Split-MNIST | baseline (a) for claim 1, 200 audit examples per task | 80.10 | 87.99 | 89.64 | 8 | 0 |
| Split-MNIST | control: uncertified 1-bit replay (certifies nothing) | none | 91.60 | 92.38 | 1 | |
| Permuted-MNIST | frozen variant | 91.19 | 94.72 | 94.86 | 170 | 0 |
| Permuted-MNIST | baseline (a) for claim 1, 100 audit examples per task | 80.49 | 92.54 | 92.94 | 166 | 0 |
| Permuted-MNIST | control: uncertified 1-bit replay (certifies nothing) | none | 94.93 | 95.04 | 9 | |
| Split CIFAR-10 (secondary) | frozen variant | 9.25 | 12.38 | 24.06 | 25 | 0 |
| Split CIFAR-10 (secondary) | baseline (a) for claim 1, 200 audit examples per task | 5.06 | 7.74 | 19.09 | 22 | 2 |
| Split CIFAR-10 (secondary) | control: uncertified 1-bit replay (certifies nothing) | none | 13.43 | 25.01 | 2 | |

Baseline (b) was not reproduced against its paper's numbers (addendum 1, section D). It was not run,
and no claim of beating it is made. The rule below is against baseline (a) alone.
The validity check below is on the frozen variant, whose certificate is the claim; the baselines'
counts are in the table.

## Claim 1

- Split-MNIST: +7.40 points over baseline (a); runs with a bound above test accuracy: 0 of 20.
- Permuted-MNIST: +10.70 points over baseline (a); runs with a bound above test accuracy: 0 of 20.
- Margin of 3.00 points on Split-MNIST and Permuted-MNIST: yes.
- Validity check (at most 3 such runs of 20 per benchmark) on those two: passed.
- **Claim 1 holds on held-out.** Split-MNIST and Permuted-MNIST decide it.
- Secondary, decides nothing: on Split CIFAR-10 the margin is +4.19 points over baseline (a), with 0 of 20 runs with a bound above test accuracy. The same rule there is met.

## What certification cost in accuracy (control minus frozen variant, points)

- Split-MNIST: +0.25 over all tasks, +0.29 over old tasks.
- Permuted-MNIST: +0.19 over all tasks, +0.21 over old tasks.
- Split CIFAR-10: +0.95 over all tasks, +1.05 over old tasks.
