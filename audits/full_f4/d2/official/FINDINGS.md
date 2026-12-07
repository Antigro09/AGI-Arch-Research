# Held-out comparison

The native verification policy reduced normalized loss plus sensing cost against passive minimax in every family. All three improvements fell short of the frozen practical gate. The matched dependence-aware planner achieved lower loss, made fewer wrong decisions, and covered more opportunities in every family. Across all 15 primary family/control comparisons, zero cleared the three joint criteria. [All simultaneous 95% intervals and metric definitions](ANALYSIS.md)

| Family | Native benefit over joint on fixed opportunities, simultaneous 95% interval | Native benefit over passive on fixed opportunities, simultaneous 95% interval | Closed-loop absolute task cost plus price difference, joint minus native, pointwise 95% interval |
| --- | ---: | ---: | ---: |
| Compound | −0.111 [−0.128, −0.093] | 0.045 [0.033, 0.056] | −2.683 [−3.008, −2.358] |
| Fork | −0.092 [−0.108, −0.075] | 0.019 [0.010, 0.027] | −1.935 [−2.167, −1.703] |
| Inspection | −0.096 [−0.115, −0.077] | 0.020 [0.011, 0.030] | −2.139 [−2.448, −1.830] |

The normalized point estimate favored the joint planner in all 12 family-by-primary-condition comparisons. Under familiar rules with stale sensors, native benefit was −0.089 in compound, −0.056 in fork and −0.077 in inspection. With changed rules and fresh sensors it was −0.145, −0.122 and −0.115, respectively. The four-step closed-loop rollouts also favored the joint planner on absolute task cost plus price in all three families. Closed-loop paths can diverge after the first action. [Factorial cells and paired uncertainty](paired_cells.csv) · [Closed-loop comparisons](paired_modes.csv)

| Same-opportunity primary outcome | Native | Joint planner |
| --- | ---: | ---: |
| Decisions | 4,800 | 4,800 |
| Physical actions taken | 2,826 | 4,281 |
| Wrong physical commitments | 1,235 | 722 |
| All suboptimal decisions, including costly waits | 2,885 | 925 |
| Paid check attempts | 1,103 | 634 |
| Erased attempts | 178 | 102 |
| Total sensing price | 2,072 | 1,233 |

Replacing the learned readings with their displayed oracle symbols reproduced the same requested checks, actions, prices, regret and subsequent positions on all 12,000 paired records, including stress cases and closed-loop paths. This diagnostic supplies the rendered readings, which may themselves be stale. Removing grouping changed 1,153 of 6,000 actions on fixed opportunities. Removing current-rule loss information changed 642. [Paired raw trace differences](paired_trace_differences.json)

All 4,800 primary native fixed-path candidate sets contained the true state. In stress cells, unregistered dependence excluded truth in 72 of 240 opportunities. The double-change and joint-fault cell excluded truth in 9 of 240 and had a corrupt legal payload in 99 of 240. Anchor corruption affected 102 of 240 opportunities in the dedicated anchor cell. The legal-payload measure includes unpurchased checks. [Stress and depth counts](by_depth.csv)

The official opening generated 30,000 arm episodes and 120,000 decision records across 300 layouts in 24.334 seconds. The native binary processed 14,178 distinct cached requests using 5,608,707 input bytes and 1,364,664 output bytes. Driver and child-process peak resident sizes were 175,046,656 and 37,961,728 bytes. Input timings reflect the shared feature cache and fixed arm order. On these primary fixed paths, native policy evaluation averaged 74 microseconds per decision and joint planner evaluation averaged 167 microseconds. [Execution metadata](execution.json) · [Depth-level byte and timing totals](by_depth.csv)
