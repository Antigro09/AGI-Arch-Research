# Continual-learning prototype (Stage S0 reference gate + Stage S1 dev grid)

The plan, prior art, and gates are in [PILLAR_PLAN.md](PILLAR_PLAN.md). This folder is
the first prototype: real training on Split-MNIST (class-incremental) and
Permuted-MNIST, a certified candidate, and the standard baselines under one binding
compute and memory budget.

**Status:** code written, **never run**. Only a syntax/compile check was done in the
cloud. Nothing here is evidence yet.

## Files

| File | What it is |
|---|---|
| `data.py` | Fixed benchmarks. Do not change after dev results are seen. |
| `gate.py` | S0 reference gate: exact int64 inference on 12-bit fixed-point weights, Hoeffding / Clopper–Pearson floors, union bound over a declared number of evaluations. |
| `arms.py` | `finetune`, `joint` (offline oracle), `cumulative` (unbounded-replay oracle), `er`, `ewc`, `si`, `lwf`, `cbr` (candidate: certified backtracking replay), `lid` (closest prior art, reimplemented from the paper's text). |
| `lid.py` | The `lid` baseline: interval bounds over a box of weights, the box search, projected training. What is from the paper and what was chosen: [LID_NOTES.md](LID_NOTES.md). |
| `run_dev.py` | Runs the grid; one JSON per (benchmark, arm, memory, seed) in `results/dev/`. |
| `arms_round4.py`, `bounds_round4.py`, `run_round4.py`, `summarize_round4.py` | Round 4 (certified floors at total memory 2000): the audited replay arm with 1-bit storage, the bounds for the two claims, the runner with its held-out guard, and the scoring. Start with [results/round4/REPORT.md](results/round4/REPORT.md). |
| `data_cifar.py`, `lid_paper.py`, `run_lid_paper.py` | Round 4, addendum 1: the Split CIFAR-10 loader (raw bytes, nothing unpickled), and the check of the `lid` reimplementation against its paper's own numbers. Result: not reproduced, so no claim of beating `lid` is made ([results/round4/lid_reproduction/NOTES.md](results/round4/lid_reproduction/NOTES.md)). |
| `summarize.py` | Markdown table with 95% intervals, certificate checks, price of certification. |
| `tests/test_gate.py` | Gate unit tests, no training and no download. |
| `PREREG_S1_TEMPLATE.md` | Fill in after dev, then copy to `PREREG_S1.md` and lock. |

## Instructions for Claude Code (run locally)

Work from the repo root on branch `claude/project-thread-6cclqc` (or wherever this was
merged). Python 3.10+. CPU is fine and is the default for reproducibility.

```bash
# 0. Environment
python3 -m venv .venv-continual && source .venv-continual/bin/activate
pip install -r continual/requirements.txt

# 1. Gate unit tests (seconds, no training)
python -m pytest -q continual/tests

# 2. Harness sanity check (one seed). Downloads MNIST to continual/data/.
python continual/run_dev.py --benchmark split --arms finetune cumulative joint --seeds 0
```

**Stop condition after step 2.** Compare with van de Ven & Tolias (class-IL Split-MNIST):
`finetune` ACC should be near 0.20 and `joint` near 0.98; `cumulative` should be well
above 0.90. If `finetune` is above ~0.30 or `joint` below ~0.95, the harness is broken.
Stop and report; do not tune anything to make the numbers fit.

```bash
# 3. Full dev grid (seeds 0-4). Estimated 1-3 hours on a laptop CPU; not measured.
python continual/run_dev.py --benchmark split --skip-existing
python continual/run_dev.py --benchmark permuted --skip-existing

# 4. Summary
python continual/summarize.py > continual/results/dev/SUMMARY.md
```

Then report back: `SUMMARY.md`, the exact commands, the git revision, wall time, and
any arm that errored. Commit `results/dev/` (the JSONs are small); never commit
`continual/data/` or the venv.

### Rules for whoever runs this

- **Dev seeds only (0–4).** `run_dev.py` refuses seeds ≥ 100 unless `PREREG_S1.md`
  exists and says `STATUS: LOCKED`. Don't work around that.
- DEV hyperparameters (listed in `run_dev.py`'s `DEFAULT_CFG`) may be tuned on dev seeds.
  Record every tuning run; don't delete results you don't like.
- Don't change `data.py`, the budgets, or the metrics after seeing results. If something
  is actually broken, fix it, say so in the commit message, and rerun all arms.
- If `cbr` is infeasible at some memory (too few examples for audit plus replay), that is
  a result. Report it; don't change `audit_share` just to make it run.

## What to look for in the dev results (decides what's next)

1. **Feasibility of G1:** does `cumulative` keep every old task within ε = 2 pp of its
   best? If not, the G1 safety threshold is too strict for any learner at this budget
   and has to be redesigned before locking.
2. **Price of certification:** `er` minus `cbr` ACC at each M. Over ~5 pp means S1a is
   weak and the S1b/S1c branches take priority.
3. **Certificate tightness:** `cbr` floors. Expect them to be loose at M = 200 (only ~20
   audit examples per task, so the Hoeffding floor is far below true accuracy). That's a
   real finding: a statistical certificate needs stored audit data, which competes with
   replay for the same memory.
4. **Certificate validity:** `violations` must be 0. A violation means the gate's
   certificate failed on test data, which is either a bug or a 1-in-20 event. Report it
   either way.
5. **Bytes:** EWC and SI store several copies of the weights (~3.8 MB and ~7.7 MB),
   which is more than `er` with 2,000 examples (~1.6 MB). Compare on bytes, not just
   on "number of stored examples".

## Known limitations (on purpose, or not done yet)

- `lid` (Provably Safe Model Updates, the closest prior art) is a reimplementation from
  the paper's text, not the authors' code, which is not public. [LID_NOTES.md](LID_NOTES.md)
  lists every choice the paper leaves open. A claim to beat the prior art means beating
  this reimplementation.
- The Lean checker (`src/ContinualGate.lean`, Stage S0) isn't written. `gate.py` is
  the reference it must match exactly.
- Permuted-MNIST uses a shared head, so it's domain-incremental, not class-incremental.
- EWC uses the empirical Fisher (true labels) on 200 examples per task.
- After a revert, `cbr` keeps Adam's moment estimates (declared, not tuned).
- Budget reservations are worst case, so `cbr` may stop a few steps early. That works
  against the candidate, not for it.
