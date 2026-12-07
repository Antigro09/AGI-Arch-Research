# F-native public checkpoint — not F4 qualification

**CG2 UNMET; F4 OPEN; F5 gated. No holdout opened.** Additive to A–E and the separate JavaScript F run. This C++17 screen follows PUBLIC_PROTOCOL_F_NATIVE.md with 192 new independent public layouts (16 per family × sensor cell), 24 ticks, 12 arms, 112 learned finite hypotheses. Source training is shared: 12 isolated primitive and 48 paired-port response maps, six noisy replicates, 16 contexts, 5,760 measurements. Continuous target scales and nonlinear interactions were not supplied to the policies. The candidate anticipates future observations and may defer paid probes; conventional deferred control can additionally adapt its next-tick query to the next observed report. Both receive the same prior, workload, query menu, reports, price and resource limits. The deferred control has greater measured proposal, posterior-update and marginal counts in all three families. All results are public exploratory, not frozen D2.

## Result

Positive benefit = control normalized cost − candidate normalized cost; quality = fraction zero regret; coverage = fraction nonabstaining.

| Family | Lowest-cost control | Control cost | Candidate cost | Benefit | Simultaneous lower cost | Simultaneous lower quality | Simultaneous lower coverage |
|---|---|---:|---:|---:|---:|---:|---:|
| Persistent | composition_budget | 0.13437500 | 0.13619792 | −0.00182292 | −0.04151326 | −0.03787607 | 0 |
| Transfer | deferred_control | 0.11927083 | 0.11927083 | 0 | 0 | 0 | 0 |
| Switch | mixture_budget | 0.20638021 | 0.22018229 | −0.01380208 | −0.04711814 | −0.04185956 | 0 |

Only 3/30 public family/control comparisons satisfy all three strict simultaneous thresholds; none against the strongest control. No new method selected. The oracle-zero floor does not rule out future gains on this model class, but the actual tested gain is insufficient. Do not freeze this method or change +0.05/−0.01/−0.01 thresholds.

## Independent replay

Separately implemented Python/NumPy generator, source estimator, posterior and accounting reproduced all **55,296** decisions in **2,304** arm episodes, 6,965 paid attempts (1,566 erased), 13,930 charged units, and all 5,760 source measurements (maximum absolute discrepancy 8.88e−16). All terminal decisions were reproduced, with zero tie exceptions. Legal contacts, attempt caps, remaining budget, each erasure and each successful reply, observations, bank/conveyor transitions, quality, coverage and regret are checked. Paired 5,000-replicate simultaneous max-standardized-deviation intervals stratify by family and sensor cell and resample complete layout episodes; descriptive public intervals only.

Limitations: no independent reoptimization of planner argmins; finite learned library misspecified relative to continuous targets; forecast marginalizes each future report separately, not a joint history or globally optimal adaptive planner; matched-charge masking and corruption diagnostics not run for this negative screen (separate JS F has them). It is not full multimodal grounding, Lean, D1 or D2. No change to original frozen evidence.

## Reproduce

```sh
git fetch origin
git switch research/f4-cg-public-qualification
bash audits/f4_history/causal_public/reproduce_composition_native.sh
```

The script needs a C++17 compiler and Python 3 with NumPy. It runs new public layouts in a temporary directory, prints that path, and emits complete traces, source measurements, episode aggregates, independent replay/paired intervals as summary.json.

SHA256 of original native execution artifacts:
```
09e47c03d146934fd63e1cc53f10dba3027371318849f24fe77ad66a41350c6f  composition_pilot.cpp
b90c56567d0747d0282d212f337a9052b561c2371d327c480d608270972a5c86  composition_replay.py
33f13a46d0b12c9a07c34e4ebfc052b0a66ed171dad1284477a01b39b88d5f8a  summary.json
15f813f9fb844756c74d90834e6155bdfd133f024d927bf72574dc6f129a8d1f  episodes_0.tsv
d648c4c7dcdaf5c19f4004f5ededb1c82dcc46b9e62f2eb5f0b7be2422f1a432  episodes_1.tsv
1f956f7c16958325d17f79e8b5f2710eb40420c94351e4e64d673b187973f601  episodes_2.tsv
4290e5bf407437a9fb76058ad7d04333b55adfa334237a9e468359f43a800ac0  source.tsv
d2484c185c640a114160177b447710168326fafe634b2c6d4d329b74dada1bf6  traces_0.tsv
103b89c60a3b23962edd323776fd79b2858b549e31f2365bee3dc49435bb8e6f  traces_1.tsv
9c6d3c9913911f883f6b03292079a2f1ed5e775e59436178502e0991cb48d034  traces_2.tsv
```

Raw files from this execution remain separate downloadable artifacts; the complete verified source, reproducible script and immutable digest record are committed. Floating point text receipts may vary across platforms; independently verify decision and score invariants rather than silently treating a platform-specific digest mismatch as success.

No CG3–CG5 authorization; F4 remains OPEN.
