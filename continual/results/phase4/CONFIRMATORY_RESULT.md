# Phase 4 confirmatory result (seeds 600-619, each run once)

| ID | Part | Value | Rule | Verdict |
|---|---|---|---|---|
| F | memory | old-task training bytes read by C0's final bound: min 937,687,567, mean 940,193,909 (declared buffer 24,578,000) | >= 245,780,000 in every run | PASS |
| K1 | certificate (dino) | F1 33.87 (C1, ours) - 5.69 (C0, delta 0.05) = +28.17 | >= 23.0 | PASS |
| K3 | validity C1 (dino) | 0 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |
| K2 | price | FAA 47.75 (C0) - 46.76 (C1) = +0.99 | <= 2.0 | PASS |
| K3 | validity E1 at 1,536,500 | 0 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |
| K4 | floor E1 at 1,536,500 | F1 35.35 | >= 29.0 | PASS |
| K3 | validity E1 at 6,146,000 | 0 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |
| K4 | floor E1 at 6,146,000 | F1 50.67 | >= 46.0 | PASS |
| K1p | certificate (places365) | F1 15.81 (C1, ours) - 0.74 (C0, delta 0.05) = +15.07 | >= 10.0 | PASS |
| K3p | validity C1 (places365) | 1 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |

## Reported, not claimed

- C0 F1 at the published delta 0.01: 5.69
- C0 runs with a final old-task floor (1 - bound, delta 0.05) above test accuracy: 0 of 20
- FAA C0 / C1 (test): 47.75 / 46.76; published CoP2L 51.59
- Wall time per run, minutes: C0 10, C1 9
