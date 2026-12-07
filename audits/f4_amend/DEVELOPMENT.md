# F4 adaptive policy selection on released data

The selected policy searches public check-and-action trees under the original per-opportunity certificate. It improved on the original policy in all three families. Its normalized cost benefit against the dependence-aware planner remained negative in every family. The 0.05 requirement exceeded even the cost of that planner on these released opportunities. A free oracle with zero regret therefore could not meet the threshold here. The fresh population remains a separate question.

| Family | Original cost | Selected cost | Joint cost / free-oracle ceiling | Selected cost benefit over joint | Wrong-rate benefit over joint | Coverage benefit over joint |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Compound | .15122 | .15028 | .04065 | −.10963 | −.45500 | −.36875 |
| Fork | .14062 | .13638 | .04892 | −.08745 | −.26313 | −.06188 |
| Inspection | .13762 | .13397 | .04173 | −.09224 | −.42125 | −.44000 |

Each family contributes 100 released layouts, each with four equally weighted primary cells and four fixed-path opportunities per cell. All values are descriptive development estimates. Each variant starts each episode with eight tokens, pays every attempted contact, and chooses future checks from its own remaining balance. The evaluator sees the archived potential outcomes. The policy receives the public packet, frozen learned readings and fitted joint likelihood, family, remaining balance, and the clock already present in the sensor timestamps. Its proposed tree is complete before delivery. The archived native and joint decisions, complete request/reply traces, costs, and starting balances were reproduced for all 4,800 opportunities per arm. [Development receipt](development_v1/selection.json)

## Interventions and comparison

The terminal-only variant retains the exact original query/retry branches and chooses the least posterior expected-regret action allowed at each leaf. The adaptive search may also stop or change check type after a delivery or erasure. Its objective is expected regret plus posted prices. A second version adds a penalty for drawing the episode balance below two tokens per remaining opportunity. For balance b and h future opportunities, the penalty is max(0, 2h − b)² / (2 max(1, 2h)). Only the incremental penalty affects a purchase. It does not affect the actual debit, score, or certificate. Each variant uses the original calibration unchanged.

| Development variant | Equal-family normalized cost | Worst signed margin across comparison gates |
| --- | ---: | ---: |
| Original queries, posterior actions under certificate | .143210 | −.516875 |
| Adaptive queries and actions under certificate | **.140209** | **−.500625** |
| Adaptive queries and actions with episode scarcity under certificate | .140236 | −.500625 |

Selection maximized the smallest signed point-estimate margin across three metrics, three families, and six matched controls. Ties favored lower equal-family normalized cost. The sixth comparison is the unconstrained posterior planner with the episode scarcity penalty. The mandatory joint planner is the exact unconstrained counterpart of the selected variant. All 18 family/control development cells failed at least one point-estimate requirement. The complete released trees, executions, and six-arm comparisons are retained. [Selection](SELECTION.json) · [28,800 policy records](development_v1/traces.jsonl.gz)

The selected policy changed 45, 112, and 72 actions against the original in compound, fork, and inspection. First checks changed in 45, 119, and 73 opportunities, respectively. On equal starting balances the corresponding first-check differences were 32, 106, and 61. The original spent 2,072 tokens across the 4,800 opportunities. The selected policy spent 2,628. Its 1,361 paid attempts included four actual paths that bought two distinct check types. All 4,800 selected trees satisfied the original certificate at their own balances. In contrast, the joint comparison's unconstrained proposals satisfied that bound on 408 of 1,600 compound, 639 of 1,600 fork, and 468 of 1,600 inspection opportunities at their own balances. Adding the scarcity penalty in the unconstrained comparison slightly lowered primary mean cost in all three families. Its effect inside the certificate was too small to change the selection ranking. [Per-family counts and costs](development_v1/selection.json)

## Public algorithm and reproduction

At each node the policy tracks public statistical support, the compatible worlds that still require a guarantee, remaining money, and attempt counts. Each terminal action must fit the remaining original certificate on every obligated world. The search takes posterior expected cost over the displayed reply partitions and the erasure branch and compares affordable checks with immediate actions. An unanswered query must deliver by its own E+1-th attempt under the original premise. Two independent first requests can both erase. Answered checks cannot further partition a truthful world set and are skipped by the selected proposer. Every branch still ends legally and within budget. A separately compiled verifier checks each submitted tree and returns the original fallback if certification fails. The batch checked 4,984 distinct native requests across the four variants with certificate requirements. A second finite enumerator agreed on each risk, and the native verifier accepted each such submitted tree.

The D1 adapter can call the same request-table search with four reply values, uniform nonnegative world weights, and 0.5 first-attempt availability. D1 has no D2 calibration family. These weights guide proposal ranking only. The original bound and unqualified resource checks in the native verifier do not depend on those probabilities.

From the AGI project root, run the following command after building the native gate. Supply a new output directory.

```sh
PYTHONDONTWRITEBYTECODE=1 python3 audits/f4_amend/development.py /path/to/new/output
```

The first development invocation stopped at import because a new file in the audit directory shadowed the Python standard-library statistics module. It read zero traces, made zero policy decisions, and created no receipt directory. The collision was corrected before the sole completed development run. The six-arm trace archive is deterministic, and the selection records digests of the sources and original released trace file. [Policy](contender.py) · [Driver](development.py)
