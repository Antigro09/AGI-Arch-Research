# F4.D1 exhaustive audit — PASS

The native Lean executable and independent minimax enumeration agreed on every field across 70,626 frozen cases (72,126 opportunities). All six preregistered panels completed. No native or replay discrepancy, illegal action or query, retry-cap failure, overspend, in-contract certificate failure, flagged-loss-bound failure or duplicate-invariance failure occurred. The independent run flagged 41,822 opportunities and admitted 30,304. Flags can overlap. [Protocol](PROTOCOL.md) · [Full counts and witnesses](official/score.json) · [Compressed raw receipts](official/raw.jsonl.gz) · [Independent replay](official/replay.json)

| Direct check | Observed |
| --- | ---: |
| In-contract step bounds / all-in-contract episode bounds | 30,304 / 29,452 |
| Unconditional budget and flagged-loss checks on complete episodes | 70,626 |
| Three-round episodes / mixed-contract three-round episodes | 750 / 540 |
| Decisions with a purchased query / attempts / charged erasures | 18,773 / 27,097 / 10,848 |
| Total sensing spend / actions changed from passive | 50,043 / 10,676 |
| Successful selected checks delivering a stale payload | 4,390 |
| Unseen truth / empty compatible catalog | 8,358 / 1,248 |
| In-contract opportunities with at least two erroneous registered groups | 3,968 |
| Paired duplicate-registration comparisons / differences | 1,458 / 0 |
| Flagged episodes whose actual loss exceeded the ordinary certificate | 13,237 |

With identical all-missing packets in the eight-world case, the passive certificate was 12. Buying the local two-bit check for 3 yielded actions 0 and 1 on worlds 0 and 1 at cases sensors/3745 and sensors/3747. In channels/4285 the same ambiguity remained with a legal constant check, and the policy retained its passive risk of 12. A paid observation reached the last permitted retry in channels/1876 and cost 9 for three attempts.

A delivered check can still be wrong. In channels/111 the signal returned 1 instead of 0. The policy paid 3, chose action 1 and incurred decision loss 12. The independent scorer marked the payload fault. In episodes/253 one of three rounds had unseen, incompatible truth. Cost plus loss was 27, exceeding the ordinary certificate of 15 and satisfying the separate flagged bound of 39. [Descriptive reductions and concrete traces](DESCRIPTIVE.json)

Across the exact in-contract opportunities the native policy incurred 199,920 decision loss plus 25,117 of sensing cost, versus 266,664 decision loss for passive. It won 5,562 same-opportunity net comparisons, lost 1,917 and tied 22,825. On flagged opportunities its total was 396,758 versus passive 362,112. These totals weight cases by their declared factorial frequency. They do not estimate a deployment distribution. [Independent descriptive reduction script](describe.py)

The adaptive multi-type minimax oracle matched the native one-type certificate on 118 of 144 cases and beat it on 26. The maximum gap was 10 units. An all-missing ambiguous packet with two legal binary checks can require both checks to distinguish four actions. [All 144 tree comparisons](official/trees.json)

The single official opening ran for 13.991 seconds including integrated independent replay. The driver peak resident size was 25,427,968 bytes and the largest child peak was 5,750,784 bytes. The compressed raw receipt is 556,674 bytes with SHA-256 fe2f79cc019187c092746bbf0b96a10685112fd9150a09d2521966de7a9909ab. A separate read-only replay reproduced the same score and tree hashes. The complete finite grid has no sampling uncertainty. Population performance is addressed by D2. [Runtime and stream digests](official/runtime.json) · [Source lock](SOURCE_LOCK.json) · [Reproduction commands and schema](README.md)
