# Why DER++ came in 1.7 points low at G0: it is not this harness

2026-12-11. Mammoth itself (`github.com/aimagelab/mammoth`, commit `d5aa312`), run on this
Mac with MPS, torch 2.15.0, with the X-DER hyperparameters:

    python main.py --model derpp --dataset seq-cifar100 --buffer_size {500,2000} \
      --lr 0.03 --alpha 0.1 --beta 0.5 --optim_mom 0 --optim_wd 0 --seed 0

One local change to Mammoth, unrelated to this run: `datasets/seq_8vision.py` was moved out
of the tree because it downloads CLIP weights at import and that download fails.

| DER++, class-IL final average accuracy | Buffer 500 | Buffer 2000 |
|---|---|---|
| Published (X-DER Table I) | 38.25 | 53.63 |
| Mammoth on this Mac, seed 0 | 34.88 | 52.34 |
| This harness, seeds 0 to 2 (mean; per seed) | 36.48 (37.19, 35.08, 37.18) | 51.93 (51.72, 52.11, 51.95) |

The reference implementation, on this machine, lands where this harness lands, and below
the published numbers (by 3.4 and 1.3 points on its one seed). So the G0 gap is between
"DER++ on this machine and software" and "DER++ as published", not between this harness
and Mammoth. Not established: which of MPS numerics, the PyTorch version, or the published
runs' seeds and selection accounts for it. One Mammoth seed per cell; at buffer 500 the
seed-to-seed spread here is about 2 points.

What the paper can say: baselines were reimplemented, match the reference implementation
run on the same hardware, and are 0.5 to 1.8 points from the published values; both sets
of numbers are reported.
