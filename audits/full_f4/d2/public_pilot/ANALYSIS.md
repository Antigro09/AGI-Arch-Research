# D2 public pilot

24 layouts contributed 3,840 decision records. The three primary outcomes are normalized oracle excess plus price, wrong-action rate and coverage. Positive differences favor native on these outcomes. An interval is simultaneous across all 45 primary comparisons. The familywise critical value was 2.9765.

The public familiar-mechanics pilot projected 47.21 seconds for 120,000 official records at observed throughput. At 100 layouts per family, projected simultaneous half-widths for normalized loss range from 0.0045 to 0.0275. These widths use public variability and do not cover mechanics-transfer uncertainty.

| Family | Comparison arm | Normalized benefit [95%] | Wrong-action reduction [95%] | Coverage difference [95%] |
| --- | --- | ---: | ---: | ---: |
| compound | joint | -0.052 [-0.107, 0.002] | -0.266 [-0.523, -0.008] | -0.266 [-0.523, -0.008] |
| compound | single | -0.058 [-0.111, -0.005] | -0.266 [-0.523, -0.008] | -0.266 [-0.523, -0.008] |
| compound | passive | 0.048 [-0.009, 0.104] | 0.219 [0.011, 0.427] | 0.219 [0.011, 0.427] |
| compound | independent | -0.023 [-0.112, 0.067] | -0.188 [-0.386, 0.011] | -0.312 [-0.594, -0.031] |
| compound | always | 0.014 [-0.042, 0.070] | -0.156 [-0.452, 0.140] | -0.156 [-0.452, 0.140] |
| fork | joint | -0.061 [-0.144, 0.022] | -0.125 [-0.406, 0.156] | -0.047 [-0.145, 0.051] |
| fork | single | -0.044 [-0.094, 0.006] | -0.062 [-0.335, 0.210] | -0.047 [-0.145, 0.051] |
| fork | passive | 0.069 [0.019, 0.119] | 0.297 [0.064, 0.529] | 0.109 [-0.021, 0.240] |
| fork | independent | -0.050 [-0.147, 0.047] | -0.156 [-0.435, 0.123] | -0.031 [-0.092, 0.030] |
| fork | always | 0.015 [-0.062, 0.091] | -0.062 [-0.261, 0.136] | -0.016 [-0.164, 0.132] |
| inspection | joint | -0.111 [-0.183, -0.040] | -0.562 [-0.761, -0.364] | -0.609 [-0.837, -0.382] |
| inspection | single | 0.015 [-0.027, 0.057] | -0.094 [-0.324, 0.137] | -0.094 [-0.324, 0.137] |
| inspection | passive | 0.008 [-0.008, 0.024] | 0.047 [-0.093, 0.186] | 0.078 [-0.078, 0.234] |
| inspection | independent | -0.063 [-0.147, 0.020] | -0.562 [-0.735, -0.390] | -0.734 [-0.939, -0.530] |
| inspection | always | 0.032 [0.002, 0.063] | -0.109 [-0.219, 0.000] | -0.141 [-0.250, -0.031] |

Each layout contributes one equally weighted mean of its four fixed decision depths per cell. Each primary cell has the same weight. A wrong action incurs excess task loss, including when waiting incurs excess loss. Wrong commitments additionally require action 1–3. Coverage counts action 1–3.

The paired tables report cell-specific and closed-loop effects on oracle excess, price, absolute task cost, wrong commitments, coverage, exclusions and realized movements. Same-mode movement follows the shared reference path. Closed-loop paths follow each arm's own actions. Each supplementary interval is a two-sided pointwise Student t interval on layout differences. Its width is upper minus lower.

[Every factorial and stress-cell comparison](paired_cells.csv) · [Primary cells pooled by mode, including closed-loop costs](paired_modes.csv) · [Per-arm absolute outcome levels](arm_levels.csv) · [Depth, actions, charges, bytes and timing](by_depth.csv) · [Complete estimates, bounds and execution metadata](analysis.json)
