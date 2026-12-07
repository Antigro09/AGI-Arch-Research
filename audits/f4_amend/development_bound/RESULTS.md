# How much could a different certified policy recover?

On the original released fixed opportunities, the selected contender was within 0.00221 normalized cost of the most optimistic value achievable in each family under the inherited step certificate. Even a selector that knew all four future opportunities, true worlds and contact outcomes could not match the unrestricted dependence-aware planner while meeting that certificate. The required benefit over the planner is +0.05.

| Family | Matched planner cost | Retrospective certified cost floor | Selected contender cost | Maximum possible benefit over planner |
|---|---:|---:|---:|---:|
| Compound | 0.04065 | 0.14964 | 0.15028 | −0.10899 |
| Fork | 0.04892 | 0.13417 | 0.13638 | −0.08525 |
| Inspection | 0.04173 | 0.13291 | 0.13397 | −0.09119 |

## Scope of the bound

There are 1,200 four-tick episodes on the shared fixed routes. Each family contributes 100 layouts under four equally weighted conditions. At each tick, require the benchmark's legal menu, prices, public compatible worlds, original certificate at the actual remaining balance, and at most two paid attempts. Start each episode at eight units. Outcomes of an unpurchased port are available only to this retrospective calculation. A real policy can use history to select its tree. Every tree it could select at a given balance is included as long as it must cover the original packet's full compatible set. The calculation neither limits methods with a different proved decision guarantee nor establishes a bound on other populations or on closed-loop routes.

## Computation and independent check

1. For each possible starting balance at a tick, consider stopping with each action and starting with each legal, affordable contact. After a contact, inspect every reply and erasure branch. Two successive erasures of the same port before delivery are outside the original contract. An unaffordable or illegal query is excluded even on a branch outside that contract.
2. Keep a terminal action only if accumulated price plus regret fits the original offer for every world still requiring coverage. A proposed internal query needs a valid continuation on every branch. Along the realized tape retain the least true regret for **each** possible spend, so that later opportunities can receive different budgets. This enumerates the full bounded tree class: any such tree either stops or has one of the enumerated legal root contacts and a valid subtree for each possible outcome.
3. Minimize the four-tick sum of per-tick normalized regret plus price, carrying the actual balance and recomputing the certificate at each tick. Future observations on these fixed routes do not depend on selected actions. Allowing different choices for indistinguishable histories across episodes gives the selector an advantage and therefore gives a lower bound on the cost of any deployable certified policy.
4. A backward calculation constructed trees attaining the retrospective minimum. The frozen native executable accepted and executed all 4,800 witness trees. A separately written forward calculation enumerated realized paths with admissible continuations on the other branches. The two procedures agreed exactly, using rational arithmetic, on all 1,200 episode sums. Their shared episode digest is `573411303fd69e21216ded9d8ba88c6e1088186f687e04fef06bf39f04a03545`. [Native witness calculation](bound.py) · [Witness totals and input hashes](bound.json) · [Independent enumeration](independent.py) · [Independent episode results](verify.json)

Only the first, released D2 evaluation and its previously recorded development selection entered the calculation. The frozen confirmatory sample contributed no measurements to this analysis. Its verdict remains a miss and the single-opening rule remains in force.

To reproduce the native-checked calculation from the AGI root, pass a fresh output path:

```sh
python3 -B audits/f4_amend/development_bound/bound.py /tmp/f4-development-bound-new.json
```

