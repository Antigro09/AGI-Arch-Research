# Provenance note: history rewrite on 2026-12-08

The branch history from `aba4512` onward was rewritten to remove a local
machine path from `continual/results/round2/logs/01_tests.log` (replaced
with `<repo>`, matching the later fix in `52a8175`). No other file changed
in any rewritten commit, and the tip tree is byte-identical to the
pre-rewrite tip (tree `d0a5511a9a92f5aa581fc15ea40b1a87e35c7e1c`).

Result files, reports and commit messages were deliberately left as
recorded, so they still cite the **old** hashes. Use this mapping:

| Old commit | New commit | Subject |
|---|---|---|
| `aba4512d619aee881c6d52aed7a890a4dcab5849` | `cd5ff8b62a4b9625dfb55e7565ae38e00d760fb4` | Add round-2 arms A-D as new files, with unit tests |
| `c34902c952d91065d4a41d6daa0a7571274f6dba` | `5efc1b283670133175aac1fae45baa98d067b3a4` | Add round-2 Split-MNIST results (arms A-D, seeds 0-4) and smoke test |
| `52a81759fbf635f6b6c23096a94a58359463c6a0` | `73009bd2da0ea6d4204a2a519c29045cb464a1df` | Add round-2 Permuted-MNIST results, summary script, Split audit diagnostic |
| `c943ef5ce9a696645cac7933f9906f467d78c8f5` | `c8f55c6eb35308c43ad0427e01c0608a5388ba6b` | Add round-2 morning report and summary (Permuted audit diagnostic pending) |
| `ae487873c25d70bc400211574cf06179b930eeb8` | `b60c35019fca2a6af6cff2d1e2374f60175032fe` | Finish round-2 morning report with the Permuted audit diagnostic |

Commits `e4a020c`, `b8d617d` and `1021b3b` were not rewritten and keep
their hashes. For each pair above, `git diff <old> <new>` lists only
`01_tests.log` (first two pairs) or nothing (last three), so every code
revision recorded in a result file has identical code under its new hash.
