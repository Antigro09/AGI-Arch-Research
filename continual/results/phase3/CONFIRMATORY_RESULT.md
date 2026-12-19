# Phase 3 confirmatory result (seeds 500-519, each run once)

| ID | Part | Value | Rule | Verdict |
|---|---|---|---|---|
| F | memory | old-task training bytes read by C0's final bound: min 109,392,654, mean 109,979,751 (declared buffer 6,146,000) | >= 100,000,000 in every run | PASS |
| K1 | certificate | F1 61.28 (C1, ours) - 19.94 (C0, delta 0.05) = +41.34 | >= 37.0 | PASS |
| K2 | price | FAA 71.25 (C0) - 69.89 (C1) = +1.35 | <= 2.0 | PASS |
| K3 | validity C1 | 0 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |
| K3 | validity E1 at 1,536,500 | 0 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |
| K3 | validity E1 at 6,146,000 | 0 of 20 runs with a final old-task floor above test accuracy | <= 3 | PASS |
| K4 | floor E1 at 1,536,500 | F1 67.53 | >= 63.0 | PASS |
| K4 | floor E1 at 6,146,000 | F1 72.94 | >= 68.0 | PASS |

## Reported, not claimed

- C0 F1 at the published delta 0.01: 19.93
- C0 runs with a final old-task floor (1 - bound, delta 0.05) above test accuracy: 0 of 20
- E1 / E0 FAA at 1,536,500 B: 77.73 / 78.08
- E1 / E0 FAA at 6,146,000 B: 79.08 / 79.09
- Budget-honest comparison (each task certified at the end of its own task, delta 0.01 for CoP2L as logged): CoP2L 60.71, ours 85.83
- Wall time per run, minutes: C0 5, C1 4
