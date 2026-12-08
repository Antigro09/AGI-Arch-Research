# K0J result: the J four-purchase law has no credible room for +0.05

**Public development only. F4 OPEN; F5 gated. No holdout opened, no threshold changed.**
[Protocol](PROTOCOL.md) (SHA-256 `9a0605e0b6b27baab1af3a9a6fe0af59dbb261042e6992d61fd804fb8e57c5e6`,
written before the run) · [generator, bound and arms](jlaw.cpp) · [driver](run_k0j.py) ·
[summary](run1/summary.json) · all 2,000 instance receipts in `run1/instances.jsonl`.

400 evaluation instances per cell, settings frozen on 100 separate calibration
instances per cell. Costs are `(loss + 8)/160` for the fixed-four-purchase class.

| Cell | Support-genie floor | Best 1× control | Best 4× control | 500× tempered reference (two runs) | Gap, best 1× − reference |
|---|---:|---:|---:|---:|---:|
| d=128, σ=0.2 | 0.0208 | 0.2277 (AMP 0.3) | 0.1911 | 0.1730 / 0.1730 | 0.0547 |
| d=128, σ=0.4 | 0.0507 | 0.3887 (Gibbs ×1) | 0.3912 | 0.3836 / 0.3858 | 0.0052 |
| d=256, σ=0.2 | 0.0240 | 0.3819 (AMP 0.3) | 0.3789 | 0.3572 / 0.3661 | 0.0247 |
| d=256, σ=0.4 | 0.0628 | 0.4273 (Gibbs ×4) | 0.4213 | 0.4161 / 0.4161 | 0.0113 |
| **Pooled** | **0.0396** | **0.3564** | 0.3456 | 0.3325 / 0.3352 | **0.0239** (upper limit 0.0285) |

- The valid lower bound does **not** retire the law: pooled bound headroom is 0.317
  (upper limit 0.324). Revealing the true support makes the decisions nearly free,
  so this bound says nothing about what a real method can reach.
- The attainable gap does: a reference with 500× the operation budget beats the
  best matched 1× control by 0.0239 pooled, upper limit **0.0285 ≤ 0.05**. Under the
  predeclared rule the law is judged to have **no credible room** and is not
  pursued. This is a credibility judgment resting on the reference being close
  to the Bayes optimum (its two independent runs agree to 0.003 pooled); it is
  not a bound.
- One cell (d=128, σ=0.2) shows 0.0547 at 1×, falling to 0.0248 at 2× and 0.0181
  at 4×. That is a compute effect that a 2× control already removes; the other
  three cells are information-limited (error rates of 33–37% even for the reference).

## Independent checks

- **Verifier: PASS.** A strict recompile and rerun reproduced `instances.jsonl`
  and `summary.json` byte-for-byte; an independent recomputation gives pooled
  best 1× 0.356406, floor 0.039567, gap 0.023945 with upper limit 0.028547.
  Two notes: `gibbs4` and `amp3` tie exactly on calibration in d=256, σ=0.4 and
  the protocol has no tie rule (choosing `amp3` gives 0.0217, upper 0.0263);
  against the per-instance better of the two reference runs the gap is 0.0317,
  upper 0.0362. The decision is unchanged either way.
- **Falsifier: no counterexample found** (not a verification;
  [summary](../falsifier_k0/k0j_falsifier_summary.json)). The genie posterior
  matches a direct brute force on 119 instances to 3e-12 and the Gibbs kernel
  matches a 3^8 enumeration. On the first 100 evaluation instances per cell,
  tempering started from zero and from the truth agrees at 500× and 5000×
  (pooled difference −0.0002 ± 0.0011), which supports the reference being near
  the Bayes optimum. Annealed Gibbs and fully counted 3- and 5-replica tempering
  at 1× never beat the reference in any cell. Four packets is the best fixed
  purchase in every cell.
- **What the falsifier weakened.** Pooling hides one cell. In d=128, σ=0.2 the
  gap is 0.0547 (upper 0.0672), or 0.042–0.046 (upper 0.053–0.057) against the
  best 1× arms it tried, and no 1× method reached the reference there (best
  0.207 against 0.173). A per-cell reading does not exclude room in that cell,
  and the J specification says not to drop a failing cell. The predeclared rule
  here pooled the cells, so the decision stands as declared, but that cell is
  where a compute-efficient method would have to show itself. Adaptive
  purchasing was not tested.

Limits: fresh SplitMix-seeded draws of the J law, not J's numpy rosters; J's
mean-field and ridge arms were not implemented, which can only overstate the gap;
operation counts are the declared multiply-add tallies, not a cycle-exact audit;
supports above 24 (20 of 1,600 evaluation instances) contribute zero risk to the floor.

Reproduce from the repository root (new output directory required):

```sh
clang++ -O2 -std=c++17 -Wall -Wextra -Werror -o /tmp/jlaw audits/f4_history/causal_public/cycle_k0j/jlaw.cpp
```

```sh
python3 -B audits/f4_history/causal_public/cycle_k0j/run_k0j.py /tmp/jlaw audits/f4_history/causal_public/cycle_k0j/run_new 16
```
