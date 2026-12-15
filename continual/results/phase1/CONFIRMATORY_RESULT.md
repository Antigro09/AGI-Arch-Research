# Phase 1 confirmatory result

| Claim | Part | Budget (bytes) | Value | Rule | Verdict |
|---|---|---|---|---|---|
| B | lever | 1,536,500 | F1 49.82 (codes) - 25.93 (float32) = +23.89 | >= 10.0 | PASS |
| B | price | 1,536,500 | FAA 62.21 (no audit) - 61.38 (audited) = +0.83 | <= 2.0 | PASS |
| B | replay | 1,536,500 | FAA 61.38 - 53.42 (class means) = +7.96 | >= 3.0 | PASS |
| B | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| B | lever | 6,146,000 | F1 60.61 (codes) - 48.40 (float32) = +12.20 | >= 5.0 | PASS |
| B | price | 6,146,000 | FAA 65.42 (no audit) - 65.16 (audited) = +0.26 | <= 2.0 | PASS |
| B | replay | 6,146,000 | FAA 65.16 - 53.42 (class means) = +11.74 | >= 3.0 | PASS |
| B | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| B-control | lever | 1,536,500 | F1 21.72 (codes) - 7.35 (float32) = +14.37 | >= 5.0 | PASS |
| B-control | price | 1,536,500 | FAA 32.78 (no audit) - 31.89 (audited) = +0.89 | <= 2.0 | PASS |
| B-control | validity | 1,536,500 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| B-control | lever | 6,146,000 | F1 29.60 (codes) - 19.53 (float32) = +10.07 | >= 4.0 | PASS |
| B-control | price | 6,146,000 | FAA 35.00 (no audit) - 34.78 (audited) = +0.22 | <= 2.0 | PASS |
| B-control | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| A | price | 6,146,000 | FAA 49.83 (no audit) - 47.22 (audited) = +2.61 | <= 5.0 | PASS |
| A | floor | 6,146,000 | F1 24.84 | >= 18.0 | PASS |
| A | validity | 6,146,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |
| A | price | 15,365,000 | FAA 56.08 (no audit) - 54.14 (audited) = +1.94 | <= 4.0 | PASS |
| A | floor | 15,365,000 | F1 38.61 | >= 30.0 | PASS |
| A | validity | 15,365,000 | 0 of 20 runs with a final floor above test accuracy | <= 3 | PASS |

- Claim B: **PASS** (holds only if every part holds at both budgets)
- Claim B-control: **PASS** (holds only if every part holds at both budgets)
- Claim A: **PASS** (holds only if every part holds at both budgets)
