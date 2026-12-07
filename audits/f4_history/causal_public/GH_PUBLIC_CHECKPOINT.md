# G, H and H2 public development checkpoint

**CG1 qualification remains OPEN; CG2 not satisfied; CG3–CG5 gated; F4 OPEN; F5 gated. No new holdout.** This is additive public development, preserving all historical failures and thresholds.

## G: completed continuous mechanism screen

All 12 family/cell runs are now present (36,864 decision records, of which 18,432 were generated in the completion run). The existing continuous_screen.js, source training and public F archives were unchanged. Replay of the 12 new G cells verifies 4,986 paid attempts, 1,178 erasures and 9,972 charged units; 69,120 preexisting F decision records were also replayed, not counted as new. See [full aggregate](continuous_summary.json).

| Family | Strongest tested control | Cost | Candidate cost | Benefit | Simultaneous lower cost | Lower quality | Lower coverage |
|---|---|---:|---:|---:|---:|---:|---:|
| Persistent | structured_forecast | .17434896 | .20039063 | -.02604167 | -.06715035 | -.06649066 | 0 |
| Transfer | F:forecast | .17643229 | .18294271 | -.00651042 | -.04640670 | -.04694706 | 0 |
| Switch | structured_forecast | .22890625 | .22513021 | +.00377604 | -.03207570 | -.03211808 | 0 |

6/60 public descriptive family/control comparisons clear all thresholds, none against the strongest family control. The zero oracle floor permits loose headroom but does not establish an achievable gain. The same-class control is not fully compute-qualified and the independently reconstructed posterior/accounting does not reoptimize all planner choices. G is a negative screen, not CG1/CG2 qualification.

## H/H2: sparse actuator calibration

[H protocol](PUBLIC_PROTOCOL_H_SPARSE.md) and [H2 protocol](PUBLIC_PROTOCOL_H2.md) preceded execution. Fixed five-sparse signed actuator law in 64 dimensions, noisy costed 12-response interventions, four legal queries, budget 8, two attempts/tick, 16 ticks, own bank trajectory, 96 independent public layouts across three families and four cells. H: 21,504 records; H2: 9,216 additional records. Total 30,720 records and 1,920 arm episodes on the same 96 layouts, not 30,720 independent samples. Switch and sensor drift separate. Controls retain common evidence and model. Candidate uses nonlocal paired-coordinate search; stronger H2 beam/exchange controls receive the same acquisition policies.

| Family | Strongest H control cost | H candidate cost | Strongest H2 control | H2 control cost | H2 confidence candidate cost | Benefit |
|---|---:|---:|---|---:|---:|---:|
| Persistent | .075390625 | .189453125 | exchange_confidence | .040625 | .040625 | 0 |
| Transfer | .114453125 | .196875 | beam_confidence | .03828125 | .040234375 | -.001953125 |
| Switch | .344140625 | .3265625 | beam_confidence | .312890625 | .31875 | -.005859375 |

On these fixed public opportunities all costs are nonnegative. Even a perfect zero-cost policy cannot attain +.05 improvement over the stronger stationary controls. This is a fixed-sample ceiling, not a population-wide impossibility theorem. For the H2 confidence candidate the simultaneous cost lower bounds against the strongest family controls are 0, -.007829990, -.062558043, quality lower bounds 0, -.007829990, -.063237740, coverage lower bounds 0 throughout. H candidate 8/42, candidate_early3 18/42, candidate_confidence 20/42 descriptive comparisons clear all thresholds; none against strongest family controls.

Independent replay checks all 30,720 decision rows, 4,376 attempts, 985 erasures, 8,752 charged units, 1,536 identical matched-charge masking opportunities, own bank trajectories and legal prices/caps. Max reply residual 8.88e-16. A separate small 112-model exact posterior fixture gives an identical missing observation and goal with opposite laws reversing the action, distinct intervention means, and direct-product/log posterior agreement to 1.62e-27. Gaussian observations can overlap: the conditional posterior risk on one idealized reply is not a deterministic separation or integrated probe value. The first replay failed because NumPy draws for signs and indices were evaluated in the wrong order in the independent generator; that generator was corrected, no pilot data changed, and all rows then passed. The replay checks scoring and terminal decision consistency, not independent reoptimization. Objective evaluation cap 32,000 per fit does not prove total compute equality; missing full swapped-history diagnostics and original control semantics equivalence preclude qualification independently of the negative results.

## Reproduction

Native Python 3.13.5, NumPy 2.3.5, SciPy 1.17.0. From repository root:

```sh
d=audits/f4_history/causal_public
out=$(mktemp -d)
for f in 0 1 2; do
  OPENBLAS_NUM_THREADS=1 python3 "$d/sparse_pilot.py" controls "$out" "$f"
  OPENBLAS_NUM_THREADS=1 python3 "$d/sparse_pilot.py" candidate "$out" "$f"
  OPENBLAS_NUM_THREADS=1 python3 "$d/sparse_h2.py" "$f" "$out"
done
OPENBLAS_NUM_THREADS=1 python3 "$d/sparse_replay.py" "$out"
```

Executed sources (Git blob IDs verified against uploaded bytes):
- sparse_pilot.py: 48e5158bdbc1491f41811926967f2e9241d73b36
- sparse_h2.py: 9ebed432bd2beabd4638ba1780925ed0886611b4
- sparse_replay.py: 9a49f0d7e03d8916a3446f2d30e4c039206c5c6c

Original independent_summary.json SHA256: 9eae487d12e4146d65506dd48e8dcbbd714ed8d9619e8c96b3054346493b4b86. Raw compressed evidence SHA256:
```
34eb7ff2bd93fef55f9caac771bb1e1d23b60c17572f89acfe383d9c9fdd1f6b  candidate_0.jsonl.gz
d94913d7efc6d62c09d1dca1e5e47bd878909c570c964979047f9403566a794e  candidate_1.jsonl.gz
aa363542762e1089f5e9a912ea1e5a4512ee27638963d4f919c35819d7b07b66  candidate_2.jsonl.gz
5ab5452a2a4f152620bb739e0f6b853d07cfd08ee0f9712ea751ac76e35447cc  controls_0.jsonl.gz
9147d9bf7dc2937984cc163732f635f286da7ce6d131196dec1ae811371ea069  controls_1.jsonl.gz
e20ac6795918a1e6c1c083ff4f61430a2e777c56bb3184b17301e9221e05ef84  controls_2.jsonl.gz
3850d154d88916788bfb42df874a4296088c7a594ff89bf9e8049d453a742514  h2_0.jsonl.gz
2aa409c98857d6abfbda8a3c442f7ad18afe4f19701d398a44dc2cb9db61f7ef  h2_1.jsonl.gz
7830f176d214c3b593dbdf2abf84e4a680df40289620238fbfa83f573dcf157d  h2_2.jsonl.gz
```
Native raw files are retained as separate execution artifacts; sources and digest checkpoint committed. Compressed digests may differ on regeneration because gzip headers and floating point platforms vary; verify uncompressed decision/scoring invariants. No full-class exact Bayesian planner is claimed.

## Decision

Retire H/H2 as superiority designs: acquisition improvements make the required fixed-sample stationary margins impossible. G is a completed negative candidate screen. Do not reinterpret headroom alone as CG1 qualification. The next candidate design must provide meaningful gains with genuinely matched resources and preserve the original controls, objectives and all three strict thresholds. No new Lean root, D1 or D2 opening. F4 OPEN, F5 gated.
