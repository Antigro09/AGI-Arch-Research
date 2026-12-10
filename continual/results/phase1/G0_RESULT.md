# Gate G0 result: PASS (2026-12-10)

Rule (`continual/phase1/README.md`, committed in `6b85e69` before any run): the 3-seed mean
class-incremental final average accuracy of DER++ and ER-ACE is within 2.0 points of
X-DER Table I at buffers 500 and 2000. Fine-tune within 2.0 and joint within 3.0 are sanity
checks. Split CIFAR-100, 10 tasks, ResNet-18 from scratch, 50 epochs, X-DER's chosen
hyperparameters, nothing tuned. Seeds 0 to 2, each run once, no run discarded.

| Method | Buffer | Seeds | Mean FAA | Per seed | Published | Diff | Within tolerance |
|---|---|---|---|---|---|---|---|
| derpp | 500 | 0,1,2 | 36.48 | 37.19, 35.08, 37.18 | 38.25 | -1.77 | yes (tol 2.0) |
| derpp | 2000 | 0,1,2 | 51.93 | 51.72, 52.11, 51.95 | 53.63 | -1.70 | yes (tol 2.0) |
| er_ace | 500 | 0,1,2 | 38.28 | 37.67, 38.33, 38.85 | 38.75 | -0.47 | yes (tol 2.0) |
| er_ace | 2000 | 0,1,2 | 50.41 | 50.01, 50.54, 50.68 | 49.72 | +0.69 | yes (tol 2.0) |
| sgd | 0 | 0 | 9.43 | 9.43 | 9.43 | +0.00 | yes (tol 2.0) |
| joint | 0 | 0 | 73.41 | 73.41 | 70.44 | +2.97 | yes (tol 3.0) |

G0: PASS

Run on the M5 Max with PyTorch MPS (torch 2.15.0), three runs at a time, 03:25 to 11:36 EST.
Code revisions `79fc9a1` and `41ac7a2` (the second changed no code that runs). Per-run JSON
in `protocol/`, logs in `logs/`. Scored by `continual/phase1/score_g0.py`.

## Read this before trusting the pass

- **DER++ is low in both cells, by 1.77 and 1.70 points, and every one of its six runs is
  below the published mean.** That is a systematic gap inside the tolerance, not noise
  around the target. ER-ACE, which shares the network, data, augmentation, buffer and
  schedule, lands at -0.47 and +0.69, so the shared parts of the harness are right and the
  gap is in something DER++-specific or in what the published DER++ number includes.
  Not diagnosed. Candidates, untested: MPS against CUDA numerics on the logit-matching
  term; the X-DER authors' runs differing from the released defaults; their mean being
  over other seeds. One Mammoth DER++ run on this machine would settle which.
- **Joint is 2.97 above the published 70.44, 0.03 inside its tolerance.** One seed. A
  harness that is slightly stronger offline and slightly weaker for DER++ is consistent
  with a small protocol difference somewhere. Joint is not a gate cell.
- **Forgetting** (mean over old tasks of best minus final accuracy), against X-DER Table I:
  DER++ 55.3 and 34.4 here, 50.54 and 33.66 published; ER-ACE 39.3 and 28.6 here, 40.04 and
  25.71 published. DER++ at buffer 500 forgets about 5 points more than published.
- The tolerance and the 3 seeds were my choice, written down before the runs. A stricter
  reader could ask for 1.0 point; DER++ would fail that.

## Numbers the next step needs

Final accuracy on old tasks only (tasks 1 to 9, mean, seeds 0 to 2): DER++ 30.9 at buffer
500 and 48.6 at 2000; ER-ACE 35.9 and 48.3. With 100 audit images a task at 31% certifies
17.8, and at 48% 32.5 (Clopper-Pearson at 0.05 / 55). From-scratch floors on this
benchmark will be numbers of that size.
