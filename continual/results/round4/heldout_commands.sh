#!/bin/sh
# Round 4 held-out run. NOT run in round 4, and not to be run before the owner has locked the
# preregistration: every command below is refused by the runner until continual/PREREG_R4.md
# exists with its status line set to locked (see results/round4/PREREG_DRAFT.md).
#
# Written by logs/14_build_prereg_draft.py from the frozen settings in summarize_round4.py.
# Run from the repo root, once, with nothing else on the machine. A held-out result file that
# exists is never replaced: the runner stops instead. If the run is interrupted, rerun only
# the commands and seeds that have no result file yet.
set -e
PY=".venv-continual/bin/python -I"
SEEDS="100 101 102 103 104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119"

# 1. The frozen variant (attempt 6): 1-bit inputs, 600 audit examples per task, 1-bit replay
#    rows, with example ids, the outcome log and the counts charged to the budget.
$PY continual/run_round4.py --benchmark split --codec b1 --audit 600 --replay-bytes 99 --charged --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --codec b1 --audit 600 --replay-bytes 99 --charged --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark split_cifar10 --codec b1 --audit 600 --replay-bytes 385 --charged --seeds $SEEDS --heldout

# 2. Baseline (a) at its dev-best audit size for claim 1, the only preregistered claim. On the
#    MNIST benchmarks the unchanged round-3 arm; on Split CIFAR-10 (secondary) the round-3 recipe
#    on raw 8-bit inputs.
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 200 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 100 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark split_cifar10 --codec u8 --audit 200 --seeds $SEEDS --heldout

# 3. The control: uncertified replay on the same 1-bit rows. Reported, not in the rule.
$PY continual/run_round4.py --benchmark split --control --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --control --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark split_cifar10 --control --seeds $SEEDS --heldout

# Baseline (b), lid, is not run: it was not reproduced against its paper's numbers, and no
# claim of beating it is made (addendum 1, section D).

# Claim 2 was dropped before any held-out run. Baseline (a) is not run at its claim-2 audit
# sizes, and the scoring computes nothing for claim 2.

# 4. Score. Prints claim 1 with its rule and its validity check on Split-MNIST and
#    Permuted-MNIST, which decide it, Split CIFAR-10 as secondary, and the accuracy cost of
#    certification.
$PY continual/summarize_round4.py --heldout --json continual/results/round4/heldout/summary_heldout.json \
  > continual/results/round4/heldout/SUMMARY_HELDOUT.md
