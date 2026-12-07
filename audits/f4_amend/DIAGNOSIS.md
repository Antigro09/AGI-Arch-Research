# Why the dependence-aware planner won the released D2 comparison

On the original 4,800 primary fixed opportunities, the joint planner reduced mean normalized cost from 0.14316 to 0.04377. **75.8% of the observed benefit came from opportunities where neither policy bought a check.** The planner’s calibrated evidence weights changed which action it took on these opportunities. Buying and spending differently also helped when coupled with that decision rule. These records are development data under the amendment.

## Evidence and decisions

Every pair had identical initial public observations, symbol predictions, local menu, price schedule, loss table and scorer environment. Both policies also started the tick with equal remaining budgets on 3,347 pairs. The other 1,453 reflect earlier spending along the same fixed trajectory. Identical paid transcripts require the same ordered check IDs, attempt slots, deliveries, payloads and prices.

| Purchased transcripts on the same opportunity | Pairs | Actions differ | Suboptimal, native / joint | Physical commitments, native / joint | Mean cost, native / joint |
|---|---:|---:|---:|---:|---:|
| Both empty | 3,434 | 1,994 | 2,378 / 746 | 1,775 / 2,980 | 0.14217 / 0.03693 |
| Identical, nonempty | 81 | 5 | 9 / 10 | 78 / 76 | 0.11553 / 0.11901 |
| Different | 1,285 | 428 | 498 / 169 | 973 / 1,225 | 0.14752 / 0.05730 |

On the stricter subset with identical starting budget and no purchase, 1,465 of 2,559 actions differed. Native made 1,767 suboptimal decisions and joint made 582. With identical starting budget and identical nonempty transcripts, three of 49 actions differed. The much smaller paid subset gives little evidence of a universal advantage after identical purchased replies. The original worst-case rule treats every compatible world as possible and minimizes the largest loss. Joint uses family-, age- and missingness-conditioned evidence and minimizes expected loss under those weights. This explains how identical observations can produce different actions.

## Check selection and spending

| First move | Native opportunities | Joint opportunities |
|---|---:|---:|
| Stop checking | 3,875 | 4,273 |
| Check 0 | 227 | 334 |
| Check 1 | 255 | 63 |
| Check 2 | 443 | 130 |
| Check 3 | 0 | 0 |

Native alone initiated checks on 839 opportunities and joint alone initiated checks on 441. They both initiated checks on 86, choosing different first checks on four. Native spent 1,103 attempts, including 178 second attempts that repeated an erased check. Joint spent 634 attempts. Of its 107 second attempts, 89 repeated an erased check and 18 switched after delivery. Both had identical menu availability at each opportunity. The machine-readable report includes first-move cross counts, availability and attempts by family.

| Tick (1,200 episodes each) | Attempts, native / joint | Spend, native / joint | Mean budget after tick, native / joint |
|---|---:|---:|---:|
| 0 | 289 / 172 | 562 / 345 | 7.53 / 7.71 |
| 1 | 292 / 161 | 549 / 311 | 7.07 / 7.45 |
| 2 | 245 / 164 | 462 / 326 | 6.69 / 7.18 |
| 3 | 277 / 137 | 499 / 251 | 6.27 / 6.97 |

Joint spent less at every tick. Of 1,200 episodes, 855 joint and 634 native episodes ended with all eight units. Only 12 joint and 10 native opportunities started the last tick with zero balance. Prices alone contributed 0.00815 to the total 0.09939 normalized benefit. Broad exhaustion of the episode budget cannot account for most of the gap.

## Swapping the terminal decision rule on fixed transcripts

For each arm’s purchased transcript we computed the terminal action under both decision rules and kept that transcript’s actual spend. Both original actions and normalized scores reproduced on all 4,800 pairs. The off-diagonal minimax calculation intersects the publicly compatible worlds with all delivered replies and minimizes worst-case loss on the resulting cell. This defines how to extend its terminal rule to a joint transcript containing two distinct checks. The weighted rule uses the original fitted joint masses, restricts worlds by the same delivered replies and minimizes weighted loss. The hidden state enters only the final scoring step. Same-opportunity public trajectories and the buyer’s recorded budget history are fixed throughout each swap.

| Buyer’s recorded checks | Terminal minimax cost | Terminal joint-weighted cost |
|---|---:|---:|
| Native | 0.14316 | 0.06714 |
| Joint | 0.16786 | 0.04377 |

Changing to joint’s checks reduces cost by 0.02337 with the weighted terminal rule and increases it by 0.02470 with minimax. Averaging each component’s benefit over the two possible orders of change yields +0.10005 for the terminal rule and −0.00067 for acquisition. The two components interact because a useful check depends on how the subsequent decision uses it. These are fixed-path descriptive contrasts. A hybrid policy’s induced closed-loop paths, retuned budget schedule and fresh-sample performance require separate evidence.

## Maximum possible normalized benefit

Normalized cost is the sum of nonnegative realized oracle excess and nonnegative paid prices, divided by the positive common loss scale. A hypothetical free, always-optimal candidate therefore sets an upper bound on the mean benefit anyone can achieve over joint on these opportunities. The released privileged diagnostic recorded exactly zero on all 4,800 rows. Equal weighting of four ticks and four cells within each of 100 layouts per family gives the following ceilings.

| Primary family | Joint mean cost and maximum conceivable benefit | Required cost lower bound |
|---|---:|---:|
| Compound | 0.040650 | > 0.050000 |
| Fork | 0.048922 | > 0.050000 |
| Inspection | 0.041726 | > 0.050000 |

Every family misses the point threshold even at zero candidate cost. A simultaneous lower endpoint cannot exceed its estimate. These ceilings are exact for the released opportunities. Sampling variation on a fresh independently generated split remains possible, and the ceiling supplies no authorization to screen splits for favorable joint costs.

## Reproduction

From the AGI repository root, run `python3 -B audits/f4_amend/diagnosis.py`. The script reads the released compressed trace and the frozen joint calibration, verifies the policy and calibration hashes against the released source lock, checks both original terminal rules row by row, and writes the complete numeric report. [Script](diagnosis.py) · [Numeric results](diagnosis.json) · [Original audit](../full_f4/d2/official/ANALYSIS.md)
