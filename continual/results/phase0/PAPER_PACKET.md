# Phase 0: paper packet (for Anthony to fold into the master paper)

Everything here comes from `continual/results/phase0/` at commit `f9d49a7` (branch
`claude/project-thread-g15dqr`, draft PR 4). Preregistration `continual/PREREG_PHASE0.md`, locked at
`84c9c73` and pushed before any run. Numbers are in points (percent); SE is the standard error of the
mean over 20 seeds, computed from paired per-seed differences. Nothing here is machine-checked: do not
call any of it Lean-verified.

## 1. What we did, in plain words

1. **Image-level audit split.** Round 4 held back a different 10% of the images for each
   Permuted-MNIST task, so an image audited for one task was a training image for the other nine
   (under another pixel order). Phase 0 holds one set of 6,000 images back from *every* task's
   training. Each run cuts it into 10 disjoint chunks of 600, one audit pool per task. On
   Split-MNIST each task's pool is 10% of its images, as before. Training sets keep their round-4
   sizes (54,000 per Permuted task; 10,137 to 11,399 per Split task), so the compute budgets are unchanged.
2. **Audit images never touched before.** Every earlier audit, certificate and pool use of MNIST in
   the project came from the same `data.py` pools, which cover 41,268 of the 60,000 training images.
   Phase 0 audit images were drawn only from the other 18,732, so no earlier design decision was
   scored on them. (They were training images in earlier dev runs: see section 6.)
3. **Image-level leak assertion.** The run stops with an error if any audit image (by MNIST index,
   under any permutation) enters a training batch, the replay buffer, or two audit sets, or if a
   verification image is ever trained on. It never fired: 0 violations in 120 runs. Round 3's
   (task, image) check stayed on as well.
4. **Locked before running.** The split, the arms, the scoring code, the rule and every secondary
   analysis were committed with code hashes, locked and pushed before any phase-0 seed ran. There
   were no dev seeds and nothing was tuned: the method is round 4's frozen variant, byte for byte.
   Fresh seeds 200 to 219, each run once.
5. **Matched-inference control.** The uncertified control (all memory in 1-bit replay, no audits) is
   now measured with the same 12-bit integer inference as the audited arms. In round 4 it used float
   inference.
6. **Audit-distribution check (new).** Every floor is also compared with accuracy on the task's
   held-back images that were neither trained on nor audited for that task (526 to 666 per task on
   Split, 5,400 on Permuted). These come from the distribution the floors certify (the training file),
   unlike the test file.

## 2. Main result (preregistered rule: margin of at least 3.0 points and validity 3 or fewer of 20, on both)

**Suggested Table A.** Phase 0, image-level split, seeds 200 to 219.

| Benchmark | Mean old-task floor, 1-bit audited (600/task) | Mean old-task floor, 8-bit audited (baseline a) | Margin (SE) | Per-seed margin range | Seeds ahead | Runs with a final floor above test acc. | Round 4 margin |
|---|---|---|---|---|---|---|---|
| Split-MNIST | 87.08 | 79.63 (200/task) | **+7.45 (0.37)** | 4.75 to 10.04 | 20/20 | 0/20 (baseline 0/20) | +7.40 (SE 0.40) |
| Permuted-MNIST | 90.43 | 79.81 (100/task) | **+10.62 (0.24)** | 8.39 to 12.67 | 20/20 | 0/20 (baseline 0/20) | +10.70 (SE 0.32) |

**Verdict: the rule was met on both benchmarks; the claim holds under the image-level split.** The
margins moved by +0.05 and -0.08 points from round 4, so the image reuse was not producing the result.

Other accuracies (means, all tasks, integer inference): Split variant 92.22, baseline 89.45,
control 92.28. Permuted: 94.75, 92.88, 95.10. Old tasks, variant, three ways: Split test 91.41,
verification 90.63, audit 90.67; Permuted test 94.61, verification 93.97, audit 94.03.

## 3. Secondary analyses (declared before running; decide nothing)

**Suggested Table B.** Sensitivity of the margin.

| Analysis | Split-MNIST margin (SE), seeds ahead | Permuted-MNIST margin (SE), seeds ahead |
|---|---|---|
| Main (600 audit examples/task, floors at 0.05/N) | +7.45 (0.37), 20/20 | +10.62 (0.24), 20/20 |
| Nested: first 200 of the same 600 outcomes | +4.49 (0.36), 20/20 | +7.06 (0.23), 20/20 |
| Nested: first 100 of the same 600 outcomes | **+1.07 (0.50), 13/20** | +3.12 (0.31), 20/20 |
| Selection-adjusted, K = 6 designs (floors at 0.05/(N·6), both arms) | +8.30 (0.38), 20/20 | +12.18 (0.25), 20/20 |
| Selection-adjusted, K = 100 (robustness) | +9.49 (0.39), 20/20 | +14.42 (0.26), 20/20 |

Mean floors behind these: nested 100/200/600 give 80.70 / 84.13 / 87.08 (Split) and 82.93 / 86.87 / 90.43
(Permuted). At K = 6: 86.30 vs 77.99 (Split), 89.79 vs 77.61 (Permuted). At K = 100: 85.22 vs 75.73,
88.88 vs 74.46. No nested or adjusted setting produced a final floor above test accuracy (0/20 throughout).

How to read it:
- **The gain comes from audit size.** The nested analysis keeps the same models and only shrinks the
  audit set. At 100 examples per task the advantage almost vanishes on Split (+1.07). So the method wins
  because 1-bit storage pays for 600 audit examples per task inside the budget, not because of a better
  bound. Say that plainly.
- **Selection makes the claim stronger, not weaker.** Correcting for choosing among the six round-4
  designs costs the 8-bit baseline more (its audit sets are smaller), so the margins grow.

**Matched-inference cost of certification** (control minus variant, both with 12-bit integer inference):

| | All tasks (SE) | Old tasks (SE) |
|---|---|---|
| Split-MNIST | +0.06 (0.18) | +0.01 (0.24) |
| Permuted-MNIST | +0.35 (0.07) | +0.38 (0.08) |

On Split the cost is indistinguishable from zero. On Permuted it is small but real. Float and integer
inference gave the same mean accuracy for both arms (Split control 92.28 both ways, variant 92.22 both ways;
Permuted 95.10 and 94.75 both ways). Under matched inference the wall times were also equal (mean
12 s per Split run and about 248 s per Permuted run for all three arms, six processes running at once).
So round 4's 8x to 19x wall-time gap was the inference path, not certification.

**Audit-distribution check** (final floor vs accuracy on held-back, never-trained, never-audited images):

| | Runs with a final floor above it | Runs with any floor above it at its own time point | Largest excess | Expected (post-hoc) |
|---|---|---|---|---|
| Split-MNIST, variant | 4/20 | 5/20 | +0.99 points | about 1.6 |
| Split-MNIST, baseline (a) | 0/20 | 0/20 | | |
| Permuted-MNIST, variant | 1/20 | 1/20 | +0.13 points | about 0.2 |
| Permuted-MNIST, baseline (a) | 1/20 | 2/20 | | |

The "expected" column is **post-hoc** (`posthoc/verify_check_simulation.py`, written after the results
were seen, not preregistered). It assumes correct floors, one shared distribution, and independent runs.
The four Split cases sit on tasks 1 and 2 (seeds 204, 213, 214, 216). Their verification sets are only
526 to 609 images and are shared across runs, so the events cluster. This is not evidence that the
guarantee fails, but it is the softest number here and a reviewer may press on it.

## 4. The proposition, paper-ready (drop-in revision of your section on the guarantee)

Your `main.tex` already states (A1) to (A4) and Proposition 1. The statement and proof sketch stand
as written. What changes is which assumptions hold. Suggested replacement for (A3) and (A4), and for the
paragraph that says the guarantee is not established:

> **(A3)** Each model $h_t$ is a function of data independent of every audit set. No audit image is
> used, under any pixel order, in training or replay for any task, and no audit outcome is read by the
> learner. In the phase-0 runs this was enforced by MNIST image index and checked at every training
> step, every replay-buffer update and every audit draw.
>
> **(A4)** The procedure (the learner, $a$, $\alpha$ and the family of floors) was fixed without
> reference to the audit sets. In the phase-0 runs the audit images had never been audit, certificate
> or pool images in any earlier experiment, and every setting was preregistered and locked before any
> phase-0 run.

**Proposition 2 (selection among designs), new.** If the design is chosen by any rule (including one
that looks at the audit sets) from a finite set $d_1,\dots,d_K$ fixed in advance, and every floor is
computed at $\alpha/(NK)$, then all floors of the chosen design hold at once with probability at least
$1-\alpha$. *Proof:* the failure event of the chosen design is contained in the union of the $K$
designs' failure events, each of probability at most $\alpha/K$ by Proposition 1.

Paper-ready status sentence: *"Under the image-level split of Section X, (A2) to (A4) hold by
construction and are checked at run time; the guarantee then rests on (A1) alone. The earlier design
search is covered by Proposition 2 for the K = 6 recorded designs, and the margins with that
correction are +8.30 and +12.18 points."*

The full version, with the five conditions spelled out ((C1) sampling, (C2) no feedback, (C3) a fixed
family, (C4) a design fixed without the audit sample, and the data assumption (A1)), the lemma proving
exact Clopper-Pearson coverage, and why each condition holds, is in `continual/PHASE0_GUARANTEE.md`.

## 5. What this replaces in your paper (FACTS.md / main.tex on the paper branch)

| Item | Status now |
|---|---|
| **L0** "The guarantee is not established for the reported runs" | **Replace.** For the phase-0 runs, (A2) to (A4) hold by construction and the guarantee rests on (A1). Keep L0 for the round-4 runs if you still report them as the main result. Cleaner: make phase 0 the headline and round 4 the earlier run. |
| **L3** Permuted-MNIST image reuse | **Fixed in phase 0** (0 audit images trained on in any task, 120/120 runs). Keep it only as history of round 4. |
| **L4** pools shared between dev and held-out | **Fixed in phase 0**: no dev seeds, and the audit images are new. A narrower form remains: the 20 runs share one held-back set per benchmark (section 6). |
| **L7** wall time 8x to 19x the control | **Replace**: under matched inference the times are equal; the earlier gap was float vs integer inference. |
| **R3** "control uses float inference, so not a pure certification cost" | **Replace** with the matched-inference costs: +0.06 (0.18) Split, +0.35 (0.07) Permuted. |
| **L11** gain from storage, audit and replay effects not separated | **Partly answered.** The nested analysis isolates the audit-size effect: +1.07 at 100/task on Split vs +7.45 at 600. The replay-capacity effect is still not separated. |
| **L8** design chosen among attempts on dev seeds | **Quantified** by Proposition 2 at K = 6 (margins grow). |
| **R1, R2** | Keep, and add Table A next to them. R2's caveat still applies: 0/20 does not confirm 95% coverage. |
| **The abstract's line** "independence assumptions are not established for Permuted-MNIST..." | Rewrite along the lines of: "under an image-level split, preregistered and run on fresh seeds, the assumptions other than i.i.d. sampling of the training file hold by construction and the margins were +7.45 and +10.62 points." |

## 6. What must NOT be claimed

- Not "Lean-verified", "formally verified" or "machine-checked". The proof is a hand sketch.
- Not that the floors bound test-set accuracy. They certify accuracy on the training-file distribution
  of each task (A1). MNIST's train and test files differ slightly (round 4, detected at 3.83 SE).
- Not that 95% coverage was confirmed empirically. 0/20 test exceedances and 4/20 or 1/20
  audit-distribution exceedances neither confirm nor refute it. The runs share one held-back set, so
  they are not independent trials.
- Not that the design is independent of every image. The phase-0 audit images were *training* images
  in earlier dev runs. Proposition 2 covers selection among the 6 recorded round-4 designs only, not
  every choice made in rounds 1 to 3.
- Not that the method beats prior art. Baseline (a) is the project's own 8-bit arm, and `lid` was not
  reproduced (L2 stands).
- Not "model-agnostic" as a tested fact (one MLP family). Not CIFAR: Split CIFAR-10 was not rerun in
  phase 0.
- Not that the bound is new or tighter. The win is the larger audit set that 1-bit storage pays for
  (Table B).
- The Permuted-MNIST benchmark changed slightly: every task now trains on the same 54,000 images
  (round 4: a different 90% per task). Say so if you compare the two numerically.
- Say who locked the preregistration: Claude, under your Phase 0 plan, without your review before the lock.

## 7. Provenance to cite

- Preregistration lock `84c9c73` (`PREREG_PHASE0.md`, SHA-256 `fa4c9284…757b`); result commit `f9d49a7`.
- Code hash recorded in all 120 results: `90b81dc5…20f6`; scoring script SHA-256 `2afb6a71…bfd8`.
- Environment: CPU, Python 3.12.14, torch 2.15.0, Apple M5 Max; about 1 hour wall time for all 120 runs.
- Files: `SUMMARY.md`, `summary.json`, per-run JSON under `variant_b1_a600_r99_charged/`, `baseline_a/`,
  `control_b1_r99_int/`; the post-hoc diagnostic in `posthoc/`.
