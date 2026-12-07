# Compound-room superiority headroom

The dependence-aware planner's normalized cost averaged **0.040012** across 4,096 public development layouts. The prospectively specified **one-sided 95% upper confidence limit was 0.042157**. Even a free, always-correct contender can improve expected cost by only the baseline's own expected cost. On this generator, the upper limit falls 0.007843 below the required +0.05 benefit in compound rooms alone. This ceiling applies regardless of how a contender handles history, perception, query allocation, or certification.

All **65,536 decisions** used the frozen RGB/history encoder, public sensors, actual check prices and original joint planner. The replay regenerated the layouts and contacts, independently decoded the sensors, recomputed the Bayesian planner's moves, and verified all **13,551** attempted purchases and resulting task losses. The raw aggregate was exactly 1,724,895,253 / 43,109,580,800. The predeclared test’s e-value at the threshold was 7,201,535.89. [Protocol and finite-sample coverage argument](PROTOCOL.md) · [Source and public-key commitment](FREEZE.json) · [Scores](scores.json) · [Independent replay receipt](verification.json) · [All layout and decision records](layout_scores.jsonl.gz)

There were 2,048 independent sampling units. Each unit paired a random 11×11 and 17×17 room under a single random key. The calculation estimates the equally weighted expected score over the original test index roster, for the unconditional procedural generator. It allows arbitrary dependence between the two sizes within a pair and among a room’s sensor, mechanical and four-tick observations. It does not address different task populations or establish deterministic impossibility on every finite draw. The parameters, 2,048 public keys, selected index pairs, family, scoring rule and stopping rule were fixed before generating rooms. This study evaluated a single necessary baseline comparison on public development data. It supplied no new confirmatory sample and did not tune or qualify any candidate.

Commands from the AGI root:

```sh
python3 -B audits/f4_history/headroom/study.py freeze
python3 -B audits/f4_history/headroom/study.py run
python3 -B audits/f4_history/headroom/verify.py
```

All outputs are exclusive. To reproduce the same panel separately, copy the frozen relative source paths, manifest, and freeze receipt to a clean checkout, run the generation and verification commands there, and compare the recorded costs and decisions. The [public seed manifest](public_keys.json) reproduces every sampled layout.
