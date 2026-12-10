# Phase 0 restart note (2026-12-10)

- Branch `claude/project-thread-g15dqr`. Preregistration locked at `84c9c73` (pushed before any run),
  `PREREG_PHASE0.md` SHA-256 `fa4c9284ca2f5e5ed6fa1322d5cc4ca0525b1d42f1a004b23e24b9c43a87757b`.
- Command, from the repo root: `sh continual/results/phase0/commands.sh` (run once; about 1 hour on the
  M5 Max, CPU only, six processes at a time). 120 runs, 0 errors, 0 disjointness violations.
- Outputs: `results/phase0/<arm>/<benchmark>/s<seed>.json`, `SUMMARY.md`, `summary.json`, `logs/`.
- Verified outcome (scored by the locked `summarize_phase0.py`): claim 1 HOLDS under the image-level split.
  Margins +7.45 (Split-MNIST) and +10.62 (Permuted-MNIST); validity check 0 of 20 on both.
- Post-hoc, not preregistered: `posthoc/verify_check_simulation.py` and its output.
- Unresolved: the audit-distribution check on Split-MNIST (4 of 20 runs with a final floor above
  verification accuracy, about 1.6 expected under independence; clustered on tasks 1 and 2, which
  share one pool across runs). Split CIFAR-10 not rerun. No outside baseline.
- Next: a fresh-data check of the Split-MNIST audit-distribution question would need a new
  preregistration and images not used here (e.g. EMNIST-MNIST or QMNIST extra images).
