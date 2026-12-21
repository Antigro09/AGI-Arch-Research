# Phase 4 gate G-R: cached CoP2L on Split Tiny ImageNet, 40 tasks

| Seed | FAA | Old-task acc | CoP2L F1 (delta 0.01) | CoP2L F1 (delta 0.05) | len(full_dataset) | Old-task bytes read by final bound | Minutes |
|---|---|---|---|---|---|---|---|
| 60 | 47.47 | 46.39 | 5.68 | 5.69 | 100000 | 938,855,022 | 10 |
| 61 | 46.13 | 44.95 | 5.53 | 5.53 | 100000 | 939,027,068 | 10 |
| 62 | 47.89 | 46.73 | 5.63 | 5.64 | 100000 | 940,022,477 | 11 |

Mean FAA 47.16 vs published 51.59 (tolerance 2.0); len(full_dataset) == 100000 in every seed: True.

**Gate G-R: FAIL**
