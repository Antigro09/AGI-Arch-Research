# Phase 3 dev summary (seeds 40-44, dev val split; C0 as published)

## C1 (our audit on CoP2L's learner) vs C0 (CoP2L's own certificate), 6,146,000 B

| Seed | F1 C1 (ours) | F1 C0 (delta 0.05) | F1 C0 (delta 0.01) | Diff | FAA C1 (val) | C0 old-task bytes read | C1 buffer images | C1 minutes |
|---|---|---|---|---|---|---|---|---|
| 40 | 61.41 | 20.20 | 20.19 | +41.21 | 70.80 | 110,237,729 | 1716 | 10 |
| 41 | 60.81 | 20.30 | 20.29 | +40.51 | 70.36 | 110,256,167 | 1716 | 10 |
| 42 | 61.55 | 19.77 | 19.76 | +41.78 | 70.93 | 109,555,523 | 1716 | 11 |
| 43 | 60.18 | 19.63 | 19.62 | +40.55 | 69.73 | 109,589,326 | 1716 | 9 |
| 44 | 61.72 | 20.37 | 20.36 | +41.34 | 70.91 | 109,736,830 | 1716 | 5 |

Mean diff +41.08, sd 0.54. K1 CLAIMED (claimed only if the mean diff is above 4.0). Rule threshold t1 = 37.

## E0 / E1 (our pipeline on DINO ViT-S/8)

| Budget | F1 E1 mean | sd | t4 | FAA E1 (val) | FAA E0 (val) |
|---|---|---|---|---|---|
| 1,536,500 | 67.52 | 1.12 | 63 | 77.73 | 78.21 |
| 6,146,000 | 72.88 | 0.12 | 68 | 79.23 | 79.55 |

## Proposed thresholds (by the rule above)

- K1: mean F1(C1) - F1(C0, delta 0.05) >= 37
- K2: FAA(C0) - FAA(C1) <= 2.0 (fixed)
- K3: at most 3 of 20 runs with a final floor above test accuracy, for C1 and for E1 at each budget (fixed)
- K4 at 1,536,500 B: mean F1(E1) >= 63
- K4 at 6,146,000 B: mean F1(E1) >= 68

```json
{"K1_claimed": true, "t1": 37.0, "t4": {"1536500": 63.0, "6146000": 68.0}}
```
