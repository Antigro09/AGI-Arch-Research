# Independent full F2 audit

**Passed for the frozen deterministic coordinate-retrieval model.** The actual Lean encoder and decoder attained the stated minimax cost in all 1,012 in-class settings and completed all 95,500 in-class world/goal/schedule cases legally. An independent adaptive minimax solver checked every deterministic checkpoint partition at n = 1, 2, 3. It matched the candidate's worst cost in all 1,008 small settings. The large-size measurements compare the candidate with fixed matched baselines. The universal lower bound is formal proof work. [Frozen protocol](PROTOCOL.md) · [Exact row totals, rational means and native trace digests](results/rows.csv)

## Growing goal family

Each row exhausts all words, all n goals, and all four admissible schedules for B = 1, Q = 3, E = 1, read price 2 and wrong-bit penalty 7. The two middle columns show the candidate's cost. The strong goal-aware decoder and population count modulo two achieved the same costs and correct decisions on every case. With one bit these two controls both retain parity.

| Word bits / possible goals | Cases | Candidate worst | Candidate mean | Raw reservoir worst | Raw reservoir mean | Candidate reads / charged erasures |
|---:|---:|---:|---:|---:|---:|---:|
| 4 | 256 | 4 | 5/2 | 7 | 21/8 | 320 / 64 |
| 6 | 1,536 | 4 | 5/2 | 7 | 35/12 | 1,920 / 384 |
| 8 | 8,192 | 4 | 5/2 | 7 | 49/16 | 10,240 / 2,048 |
| 10 | 40,960 | 4 | 5/2 | 7 | 63/20 | 51,200 / 10,240 |

The raw reservoir always answered its saved coordinate correctly. For each omitted coordinate, the two values remained indistinguishable after any permitted read. At n = 10 it made 18,432 wrong commitments and bought zero reads. The candidate answered all 40,960 correctly. A first-slot erasure forced two paid attempts in 10,240 cases. The successful reply contains *all* remaining coordinates, so a literal one-bit checkpoint suffices only with an external archive and this powerful read channel. [Per-method measurements](results/rows.csv)

## Exact finite optimum and edge cases

The oracle enumerated 2, 15 and 4,140 unlabeled partitions of the 2, 4 and 8 possible words, respectively. A given B admits precisely those partitions with at most 2ᴮ cells. These cover every deterministic encoder up to relabeling. In each cell and goal the solver compared both commitments with an adaptive read. It split the cell by each possible successful reply and preserved the whole cell on a paid erasure. It carried remaining read and erasure budgets down both branches. It maximized over reachable branches, cells and goals, then minimized over eligible partitions. This checked all 44,556 native small cases and independently found the optimal worst-case decoder values for the fixed raw, count-modulo and parity checkpoints. [Solver](oracle.py) · [Runner](audit.py)

| n | B | Q | E | Read / wrong price | Candidate worst | Candidate mean | Observation |
|---:|---:|---:|---:|---:|---:|---:|---|
| 3 | 0 | 3 | 0 | 0 / 7 | 7 | 7/2 | Free guaranteed other-bit evidence cannot reveal the missing target with no checkpoint. |
| 3 | 1 | 2 | 0 | 0 / 7 | 0 | 0 | A single parity bit and free reliable recall recover every goal. |
| 3 | 2 | 2 | 2 | 1 / 7 | 7 | 7/2 | An all-erased schedule is legal. The candidate commits immediately. |
| 3 | 2 | 3 | 1 | 1 / 7 | 2 | 5/4 | Raw retention has worst 7 and mean 7/6. Count modulo four has worst 2 and mean 15/16. |
| 3 | 1 | 3 | 1 | 5 / 2 | 2 | 1 | Paying through a failure costs more than guessing. |
| 3 | 2 | 3 | 1 | 2 / 4 | 4 | 2 | A worst-cost tie leads the candidate to commit immediately. |
| 3 | 3 | 0 | 1 | 5 / 2 | 0 | 0 | The full checkpoint answers every future coordinate with zero reads. |

Means give equal weight to each enumerated word, goal and admissible schedule for that setting. The smaller mean of count modulo four illustrates why attaining a minimax frontier does not imply the best average. With wrong-bit penalty zero, different harmless commitments can also have equal loss. [Full grid including zero penalties and E greater than Q](results/rows.csv)

All 128 native forced-read plans returned the independently predicted outcome, including 30 illegal attempts beyond Q, free illegal retries and immediate exhaustion at Q = 0. Erasures charged exactly the same per-read price as successes. Flipping only the target left the independent masked reply identical on all 34 small word/goal pairs. The native checkpoint stayed fixed over every goal and schedule. All recorded read/commit choices agreed whenever checkpoint, goal and observed reply prefix agreed within the setting. [Validation receipt](results/summary.json)

## Stale evidence

On 256 additional cases at n = 4, the archive returned one flipped non-goal bit after a successful read. The original checkpoint and current target truth stayed fixed. Candidate, count and strong parity recovery each went from 0/256 to 256/256 wrong and from worst cost 4 to 11 (mean 5/2 to 19/2). The raw reservoir bought no reads and maintained worst 7, mean 21/8. This corruption violates the model's truthful-success assumption. [Stale and current rows](results/rows.csv)

## Physical representation and working storage

The decoder's sole world-dependent durable input is one B-bit field. All four methods used the same allocated checkpoint width, including zero bytes for B = 0. The Python wire replay materialized zero-padded little-endian fields using ceil(B/8) bytes. The CSV reports allocated bytes and the number of distinct codes actually reached. For B < n the candidate needs one information bit if B > 0. At B ≥ n it needs n. The archive holds the n-bit source separately. The external goal requires ceil(log₂ n) public bits and the external schedule Q bits. No method's decoder receives future erasure flags. All six public setting fields fit six bytes total with unsigned LEB128 in the measured grid. A framed request reserves a one-bit operation tag plus the goal field. The returned full n-bit masked word has one additional presence tag. Failure uses one shared one-byte frame. Frames were independently constructed and their physical lengths summed. The read price is charged per operation regardless of payload size. [Wire replay implementation](resource_replay.py)

At n = 10 each method had a one-byte checkpoint, two archive bytes, a one-byte goal field and one schedule byte. A successful reply carried nine informative bits, a physical ten-bit field and the presence tag in two bytes. A request or erased reply took one byte. Across 40,960 cases the candidate sent 51,200 request bytes and received 92,160 reply bytes (460,800 logical response bits). Its read charges totaled 102,400. The raw reservoir sent and received zero bytes. The native adapter's decimal trace transport was 766,112 bytes across the entire in-class and stale audit, separate from these conceptual channel charges. [Exact byte totals](results/rows.csv) · [Physical replay receipt](results/resource_replay.json)

The matched parity decoder can scan a single delivered frame with a byte cursor, one parity bit, a retry counter through Q and public goal and size fields. Raw uses its checkpoint and coordinate; compact count needs a running count through n and its B-bit residue. Thus the same budget of one checkpoint, one input frame and O(B + log(n+1) + log(Q+1)) scratch bits admits all three compact decoders. A second implementation using fixed-width byte records and those recovery rules reproduced the errors, reads, costs and wire volume of all 287,268 baseline cases. Each permutation-invariant count residue reduces to a binary decision after the full non-goal reply when B > 0. The independent general oracle uses much more temporary storage to enumerate all partitions and reachable cells. Its public search tables depend only on model parameters. Its overhead was excluded from matched decoder storage. The recursive Lean witness also uses runtime objects, including an O(n)-depth parity recursion and a bounded retry chain. Native heap, stack and object-byte optima were not measured or stated in the Lean root. [Compact decoder and physical replay](resource_replay.py) · [Lean witness](../../src/F2Upper.lean)

## Reproduction

From the AGI root, build with `lake build f2audit`, run `python3 -B audits/full_f2/audit.py --output <fresh-directory>`, then `python3 -B audits/full_f2/resource_replay.py <fresh-directory>`. The second native execution reproduced all 1,013 per-setting trace digests. The frozen protocol digest is `56849211a8c817627c9656648b8b31bc017d9a35fb79224dbaaf8d27edaa6587`. The result CSV digest is `92f1e67ecb004b9ee44ee64e94a003622cf579295684c927574f189feb70ba8d`. The initial harness invocation stopped before grid evaluation because the system Python 3.9 lacks integer `bit_count`. The completed checker used the equivalent binary-digit count with the same predeclared grid, baselines and decision criteria. [Executable and source hashes](results/summary.json)

The theorem covers deterministic checkpoint encoders and decoders, post-encoding coordinate goals, truthful successful replies and a worst-case erasure bound. Randomized schemes with expected loss, arbitrary goal functions and stale channels require different claims.
