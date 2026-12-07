# Public-history methods on the original released F4 benchmark

On all three families, the ordinary history-aware Bayesian planner achieved lower normalized cost and fewer suboptimal actions than the frozen dependence-aware planner. Its mean cost gains were 0.01520, 0.01800 and 0.02060 for compound, fork and inspection. All three fall below the required +0.05 point margin. The history-certified method substantially reduced the original minimax policy’s cost, while still losing to the two unrestricted planners. These are development comparisons. [Design](DESIGN.md) · [All means, layout-paired estimates and intervals](released_v1/summary.json)

| Method | Compound cost | Fork cost | Inspection cost |
|---|---:|---:|---:|
| Original verified | 0.15122 | 0.14062 | 0.13762 |
| Original dependence-aware | 0.04065 | 0.04892 | 0.04173 |
| Single sensor | 0.09260 | 0.09048 | 0.13417 |
| Passive minimax | 0.19588 | 0.15922 | 0.15796 |
| Naive independent | 0.06600 | 0.09224 | 0.06052 |
| Always check | 0.18233 | 0.17515 | 0.17744 |
| Calibrated current packet | 0.03736 | 0.03726 | 0.03232 |
| Temporal prior, original likelihood | 0.02989 | 0.03564 | 0.02707 |
| Aligned temporal prior, no paid-reply memory | 0.02642 | 0.03126 | 0.02209 |
| Aligned temporal prior and paid-reply memory | 0.02545 | 0.03092 | 0.02112 |
| Certified support with original posterior | 0.11073 | 0.11047 | 0.10483 |
| Certified support with temporal posterior | 0.11067 | 0.11004 | 0.10464 |

At a repeated station the probabilistic filter uses the same two physical lock bits. Public movement rejects prior states that could not have produced the observed route outcome. The current credential can persist or be replenished. The statistical filter incorporates the reported exposure timestamp for each slot. The proposed tree still buys its own contact and pays for erasures. For certification, the checker uses only the verified one-step dynamics, past purchased replies and per-packet fault limit. A different history can give a different valid support. The guarantee across rounds requires trusted prior and current packet/channel evidence and the declared public movement semantics. If history support is empty the implementation uses the original packet and minimax action/check policy.

## Matched outcomes

Each cost and wrong-action difference is reference minus method. Coverage is method minus reference. Positive favors the method. Intervals here are descriptive paired 95% Student intervals over 100 whole layouts per family, each with four primary conditions and four ticks. The original superiority gate requires simultaneous limits. The observed cost point estimates already miss its threshold.

| Family | Method | Cost benefit vs original dependence-aware [95%] | Wrong-action reduction | Coverage difference |
|---|---|---:|---:|---:|
| compound | Aligned temporal prior and paid-reply memory | +0.01520 [+0.01115, +0.01926] | +0.04813 | +0.00688 |
| compound | Certified support with temporal posterior | -0.07002 [-0.08016, -0.05988] | -0.30250 | -0.24250 |
| fork | Aligned temporal prior and paid-reply memory | +0.01800 [+0.01271, +0.02330] | +0.13000 | +0.00438 |
| fork | Certified support with temporal posterior | -0.06112 [-0.07110, -0.05113] | -0.19187 | -0.03938 |
| inspection | Aligned temporal prior and paid-reply memory | +0.02061 [+0.01403, +0.02718] | +0.10063 | +0.07938 |
| inspection | Certified support with temporal posterior | -0.06292 [-0.07349, -0.05235] | -0.25125 | -0.25062 |

The two certified proposals narrowed the possible world set without giving the learner any hidden control inputs. In the temporal certified arm, 525 compound, 554 fork and 682 inspection decisions had fewer possible worlds than their original packet alone. All 4,800 such decisions retained the true world and passed the native tree gate. All 3,600 transitions after the initial tick in this arm also matched the native Lean history update. Against the same aligned emission model without any temporal carry, the ordinary temporal planner improved normalized cost by 0.01190, 0.00634 and 0.01120 in compound, fork and inspection respectively. Removing only past paid replies increased cost by 0.00097, 0.00034 and 0.00097 respectively. The run includes the stronger ordinary history-aware comparator using the same evidence, movement model, fit and payments.

## Reproduction and evidence

The aligned error and refill tables were fitted on 288 opportunities from 36 original public calibration layouts. Public mode names and truth labels serve only as supervised calibration/scorer evidence. Decision code takes only a public packet, already received labels and its own charged answers. Per-policy budgets and memory reset at each new episode. [Training counts and public layout IDs](released_v1/training.json) · [Public policy implementation](history.py) · [Evaluator](run.py)

An independent replay reconstructed the possible worlds from the previous public price-independent route costs and movement; the primary implementation uses the rule card's open/closed logic. It compared every realized action, legal check, charged erasure, remaining budget, regret, coverage and normalized cost with the original released observations. For both certified variants it enumerated each possible model-consistent branch and independently recomputed the original offer on the narrowed compatible set. All 28,800 policy records, 9,600 native tree-risk checks and six methods’ summaries matched. [Independent replay](released_v1/replay.json) · [Checker](review.py) · [New development receipts](released_v1/traces.jsonl.gz)

Run these commands from the AGI checkout with a new output directory. Both native executables are required. Neither command creates or reads a confirmatory split.

```sh
d=audits/f4_history/method
python3 -B "$d/run.py" /tmp/f4-history-new
python3 -B "$d/review.py" /tmp/f4-history-new
```
