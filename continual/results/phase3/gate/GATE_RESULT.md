# Phase 3 gate G-R: CoP2L reproduction

| Seed | FAA | Old-task acc | CoP2L F1 (delta 0.01) | CoP2L F1 (delta 0.05) | len(full_dataset) | Old-task bytes read by final bound | Minutes |
|---|---|---|---|---|---|---|---|
| 40 | 72.01 | 69.79 | 20.54 | 20.55 | 50000 | 110,621,854 | 545 |
| 41 | 72.37 | 70.09 | 20.43 | 20.44 | 50000 | 110,508,153 | 551 |
| 42 | 71.87 | 69.53 | 19.79 | 19.80 | 50000 | 109,567,815 | 552 |

Mean FAA 72.08 vs published 73.49 (tolerance 2.0); len(full_dataset) == 50000 in every seed: True.

**Gate G-R: PASS**
