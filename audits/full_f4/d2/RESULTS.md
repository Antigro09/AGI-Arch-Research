# F4.D2 held-out results

The matched dependence-aware planner achieved lower priced decision loss than the native verification policy in every primary family and in all 12 same-opportunity factorial cells. None of the 15 family/control comparisons cleared all three preregistered gates. Buying a check did improve the native policy's mean result over passive sensing in every primary family. Every lower confidence limit for that improvement was below the required 0.05. [All matched effects and simultaneous intervals](official/ANALYSIS.md)

The single committed opening produced 300 unseen layouts, 30,000 four-opportunity arm episodes and 120,000 decisions across ten arms. Each family contributed 100 layouts spanning 11×11 and 17×17 rooms. Four primary cells cross familiar/changed rules with fresh/stale sensing. Five supplementary stress cells use a fixed subset of 20 layouts per family. [Prospective protocol](PROTOCOL.md) · [Public sample-size decision](PILOT_DECISION.json) · [Opening](official/opening.json) · [Layout manifest](official/layouts.jsonl.gz)

## Matched dependence-aware comparison

Each primary cost difference below equals matched planner minus native for normalized excess loss plus actual check price. Positive values favor native. Fixed-opportunity intervals cover all 45 primary components simultaneously using paired resampling of whole layouts. Closed-loop intervals are descriptive pointwise 95% intervals over the same initial layouts with action-dependent subsequent opportunities.

| Family | Fixed-opportunity cost difference [95%] | Fixed wrong-action reduction [95%] | Native minus matched coverage [95%] | Closed-loop cost difference [95%] |
|---|---:|---:|---:|---:|
| Compound | -0.111 [-0.128, -0.093] | -0.471 [-0.546, -0.395] | -0.383 [-0.460, -0.306] | -0.107 [-0.119, -0.094] |
| Fork | -0.092 [-0.108, -0.075] | -0.304 [-0.365, -0.244] | -0.072 [-0.118, -0.027] | -0.100 [-0.111, -0.089] |
| Inspection | -0.096 [-0.115, -0.077] | -0.450 [-0.530, -0.370] | -0.454 [-0.540, -0.367] | -0.103 [-0.117, -0.089] |

On the 4,800 primary fixed opportunities per arm, native issued 1,103 paid attempts (178 erasures), spent 2,072 and made 2,885 suboptimal decisions. The matched planner issued 634 attempts (102 erasures), spent 1,233 and made 925 suboptimal decisions. Native committed to a route 2,826 times, with 1,235 wrong commitments. The matched planner committed 4,281 times, with 722 wrong commitments. Waiting counts as suboptimal when the world admits a cheaper action. The matched planner could choose among the same legal contacts, condition on previous replies and observed sensor age, and used publicly fitted joint error likelihoods. Its additional flexibility and joint likelihood were tested together. [Arm levels](official/arm_levels.csv) · [Depth, charges and wrong commitments](official/by_depth.csv)

## Shared sensor faults, actual rule changes and ablations

With familiar rules and stale/conflicting sensors, native's normalized benefit over the matched planner was −0.089 in compound rooms, −0.056 in forks and −0.077 in inspections. With the changed rule and stale sensing it was −0.091, −0.085 and −0.074 respectively. All matched arms received the same equipment manual and counterfactual loss table. The holdout measured decision-making with a supplied rule on unfamiliar rooms. It provides no measurement of learning an undisclosed rule. [Every factorial and stress cell with paired intervals](official/paired_cells.csv)

Giving the native policy the correct *displayed sensor symbols* produced zero paired change in its primary normalized cost in each family. The full-state oracle is a separate privileged arm. On primary fixed opportunities the native catalog retained the true state throughout. Stress conditions broke specific assumptions. Unregistered correlated faults excluded the true state on 72/240 fixed opportunities. In the stale-anchor condition, at least one legal contact offered an incorrect payload on 102/240. With two rule changes and joint faults, 9/240 excluded truth and 99/240 had a corrupt legal contact. These counts include legal contacts the policy did not purchase. Per-cell results include passive, single-view, naive-independent, always-check, ungrouped, no-source, oracle-symbol and perfect-action controls in both modes. [Per-mode differences](official/paired_modes.csv) · [All arm levels](official/arm_levels.csv)

Across all 12,000 paired native and oracle-symbol records, their check requests, actions, regret, price and positions agreed exactly. On the common trajectories, removing sensor groups changed 1,153 of 6,000 actions and removing source information changed 642. [Ablation record comparisons](official/paired_trace_differences.json)

## Independent verification

**Execution PASS. Superiority UNMET.** The decision verifier recomputed sensor confidences, feasible decisions, prices, erasures and physical consequences from the released opening and raw records. It regenerated frames with the frozen generator and separately implemented policy scoring. Across all arms it checked 27,555 attempts, 4,754 erasures and 50,660 price units. On the candidate's 12,000 decisions it identified 11,439 in-contract cases and 561 violations. The statistical verifier reproduced 6,480 absolute arm-cell means, 5,832 cell intervals, 648 pooled intervals and all 45 simultaneous components. The familywise critical value was 3.1287031315. [Decision replay](official/replay.json) · [Statistical replay](official/statistical_replay.json) · [Empirical findings](official/FINDINGS.md)

| SHA-256 receipt | Digest |
|---|---|
| Official analysis | `5ce5b239e2aaded876b660b4c202515aa8358e7504f8c6576e1917f2c2176dc8` |
| Independent decision replay | `c2280af7892aff33f5e77aef05f4e93fed5a6fd33daba33d2e0f37cab0a906c1` |
| Independent interval replay | `fa3fbb33b0831aa70866f656e31eb032da9a2fdb260dea0aecd6d949b4b720d9` |

## Freeze and replay

The public encoder and control fits reproduced before opening. A public locality check had exercised the original isolated wiring inversion. Before the freeze we reserved a distinct cross-lock rule for the official changed-mechanics cell and retained the earlier fixture. The public pilot used 24 additional layouts; all five matched controls and both evaluation modes were frozen. Counterfactual locality tests exercised 4,608 hidden-state variants and 16,176 legal contacts. A successful contact supplied only the declared local bit. [Perception and locality](PERCEPTION.md) · [Locality counts](locality_public.json) · [Earlier fixture](public_history/world_before_cross_lock.py) · [Pilot](public_pilot/ANALYSIS.md)

The commitment is `10ea1b5eece566f6f43c38bea6a6fec1becfffa18a94162dc626743607700e60`. The 43-entry source lock has SHA-256 `759165ec0837afdd1e6a58d2ad0c898891e4d2c63faaa9072793f28b1745b73c`. The compressed official decisions have SHA-256 `72118659e8c575cf2d4c6aa3af0adfbb8cd26a198a9f46313a47be93c1c3813c`. Generation took 24.33 seconds, with 14,178 distinct native requests and 3,748 distinct RGB frames. [Lock](SOURCE_LOCK.json) · [Raw decisions](official/decisions.jsonl.gz) · [Recorded RGB frames](official/frames.jsonl.gz) · [Runtime, bytes and digests](official/execution.json)

Commands below record the public rehearsal, immutable official execution and two independent checks from the project root. The opening and replay commands create new paths. To repeat a replay, give it fresh output filenames. The released seed in `official/opening.json` encodes the original 32 bytes.

```sh
d=audits/full_f4/d2
python3 -B "$d/run.py" --pilot --output "$d/public_pilot"
python3 -B "$d/analysis.py" "$d/public_pilot" --pilot
python3 -B "$d/run.py" --freeze "$d/SOURCE_LOCK.json"
python3 -B "$d/run.py" --heldout .lake/f4-custody/d2.bin --lock "$d/SOURCE_LOCK.json" --output "$d/official"
python3 -B "$d/analysis.py" "$d/official"
python3 -B "$d/replay.py" "$d/official" --released-official --output "$d/official/replay.json"
python3 -B "$d/compare_stats.py" "$d/official" --analysis "$d/official/analysis.json" --replay "$d/official/replay.json" --output "$d/official/statistical_replay.json"
```
