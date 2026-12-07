# D2 held-out evaluation

300 layouts contributed 120,000 decision records. The three primary outcomes are normalized oracle excess plus price, wrong-action rate and coverage. Positive differences favor native on these outcomes. An interval is simultaneous across all 45 primary comparisons. The familywise critical value was 3.1287.

**Superiority gate UNMET**. 0 of 15 family/control comparisons cleared all three lower limits. The minimum normalized benefit is 0.05 and the quality and coverage tolerances are 0.01.

| Family | Comparison arm | Normalized benefit [95%] | Wrong-action reduction [95%] | Coverage difference [95%] |
| --- | --- | ---: | ---: | ---: |
| compound | joint | -0.111 [-0.128, -0.093] | -0.471 [-0.546, -0.395] | -0.383 [-0.460, -0.306] |
| compound | single | -0.059 [-0.079, -0.038] | -0.186 [-0.248, -0.123] | -0.326 [-0.401, -0.251] |
| compound | passive | 0.045 [0.033, 0.056] | 0.229 [0.182, 0.276] | 0.223 [0.170, 0.275] |
| compound | independent | -0.085 [-0.106, -0.064] | -0.439 [-0.514, -0.364] | -0.390 [-0.467, -0.313] |
| compound | always | 0.031 [0.022, 0.041] | -0.066 [-0.113, -0.019] | -0.127 [-0.194, -0.060] |
| fork | joint | -0.092 [-0.108, -0.075] | -0.304 [-0.365, -0.244] | -0.072 [-0.118, -0.027] |
| fork | single | -0.050 [-0.070, -0.031] | -0.133 [-0.188, -0.078] | -0.041 [-0.080, -0.003] |
| fork | passive | 0.019 [0.010, 0.027] | 0.115 [0.071, 0.159] | 0.021 [0.004, 0.038] |
| fork | independent | -0.048 [-0.074, -0.023] | -0.280 [-0.349, -0.211] | -0.078 [-0.126, -0.030] |
| fork | always | 0.035 [0.022, 0.047] | -0.109 [-0.152, -0.067] | -0.020 [-0.041, 0.001] |
| inspection | joint | -0.096 [-0.115, -0.077] | -0.450 [-0.530, -0.370] | -0.454 [-0.540, -0.367] |
| inspection | single | -0.003 [-0.016, 0.010] | -0.117 [-0.186, -0.048] | -0.206 [-0.264, -0.147] |
| inspection | passive | 0.020 [0.011, 0.030] | 0.150 [0.092, 0.208] | 0.177 [0.117, 0.237] |
| inspection | independent | -0.077 [-0.096, -0.058] | -0.449 [-0.525, -0.372] | -0.524 [-0.614, -0.434] |
| inspection | always | 0.040 [0.030, 0.049] | -0.069 [-0.113, -0.024] | -0.072 [-0.117, -0.027] |

Each layout contributes one equally weighted mean of its four fixed decision depths per cell. Each primary cell has the same weight. A wrong action incurs excess task loss, including when waiting incurs excess loss. Wrong commitments additionally require action 1–3. Coverage counts action 1–3.

The paired tables report cell-specific and closed-loop effects on oracle excess, price, absolute task cost, wrong commitments, coverage, exclusions and realized movements. Same-mode movement follows the shared reference path. Closed-loop paths follow each arm's own actions. Each supplementary interval is a two-sided pointwise Student t interval on layout differences. Its width is upper minus lower.

[Every factorial and stress-cell comparison](paired_cells.csv) · [Primary cells pooled by mode, including closed-loop costs](paired_modes.csv) · [Per-arm absolute outcome levels](arm_levels.csv) · [Depth, actions, charges, bytes and timing](by_depth.csv) · [Complete estimates, bounds and execution metadata](analysis.json)
