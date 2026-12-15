# Phase 2 confirmatory result

| Claim | Part | Budget (bytes) | Value | Rule | Verdict |
|---|---|---|---|---|---|
| T | lever | 1,536,500 | F1 24.23 (codes) - 9.84 (float32) = +14.38 | >= 7.0 | PASS |
| T | floor | 1,536,500 | F1 24.23 | >= 21.0 | PASS |
| T | price | 1,536,500 | FAA 38.19 (no audit) - 37.02 (audited) = +1.17 | <= 2.0 | PASS |
| T | replay | 1,536,500 | FAA 37.02 - 31.93 (class means) = +5.09 | >= 3.0 | PASS |
| T | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| T | lever | 6,146,000 | F1 35.41 (codes) - 24.16 (float32) = +11.25 | >= 5.0 | PASS |
| T | floor | 6,146,000 | F1 35.41 | >= 30.0 | PASS |
| T | price | 6,146,000 | FAA 42.45 (no audit) - 41.82 (audited) = +0.63 | <= 2.0 | PASS |
| T | replay | 6,146,000 | FAA 41.82 - 31.93 (class means) = +9.89 | >= 3.0 | PASS |
| T | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| T-control | lever | 1,536,500 | F1 12.28 (codes) - 3.89 (float32) = +8.39 | >= 4.0 | PASS |
| T-control | floor | 1,536,500 | F1 12.28 | >= 8.0 | PASS |
| T-control | price | 1,536,500 | FAA 22.48 (no audit) - 21.11 (audited) = +1.37 | <= 2.0 | PASS |
| T-control | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| T-control | lever | 6,146,000 | F1 20.57 (codes) - 12.45 (float32) = +8.12 | >= 3.0 | PASS |
| T-control | floor | 6,146,000 | F1 20.57 | >= 16.0 | PASS |
| T-control | price | 6,146,000 | FAA 25.92 (no audit) - 25.56 (audited) = +0.36 | <= 2.0 | PASS |
| T-control | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| C-P | lever | 1,536,500 | F1 33.78 (codes) - 14.19 (float32) = +19.60 | >= 8.0 | PASS |
| C-P | floor | 1,536,500 | F1 33.78 | >= 28.0 | PASS |
| C-P | price | 1,536,500 | FAA 45.18 (no audit) - 44.15 (audited) = +1.03 | <= 2.0 | PASS |
| C-P | replay | 1,536,500 | FAA 44.15 - 33.40 (class means) = +10.75 | >= 3.0 | PASS |
| C-P | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| C-P | lever | 6,146,000 | F1 43.09 (codes) - 31.84 (float32) = +11.25 | >= 5.0 | PASS |
| C-P | floor | 6,146,000 | F1 43.09 | >= 36.0 | PASS |
| C-P | price | 6,146,000 | FAA 47.96 (no audit) - 47.74 (audited) = +0.22 | <= 2.0 | PASS |
| C-P | replay | 6,146,000 | FAA 47.74 - 33.40 (class means) = +14.34 | >= 3.0 | PASS |
| C-P | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |

- Claim T: **PASS** (holds only if every part holds at both budgets)
- Claim T-control: **PASS** (holds only if every part holds at both budgets)
- Claim C-P: **PASS** (holds only if every part holds at both budgets)
