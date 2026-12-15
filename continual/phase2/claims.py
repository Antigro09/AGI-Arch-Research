"""Phase 2 claims, thresholds and the threshold-setting rule (PREREG_PHASE2_DRAFT.md, s. 5-6).

Thresholds were set from the dev runs (results/phase2/DEV_SUMMARY.md, locked 2026-12-15) by `propose_thresholds` (the rule below,
fixed before any dev run), written in here by hand at the lock, and never changed after.
The scorer refuses to score while any threshold of a claim is None.
"""
from __future__ import annotations

import math

import numpy as np

B_SMALL, B_LARGE = 1_536_500, 6_146_000
BUDGETS = (B_SMALL, B_LARGE)
CONF_SEEDS = list(range(300, 320))
DEV_SEEDS = list(range(20, 25))
MAX_VIOLATING_RUNS = 3
PRICE_MAX = 2.0  # inherited from Phase 1, not tuned
REPLAY_MIN = 3.0  # inherited from Phase 1, not tuned
REPLAY_DROP_BELOW = 5.0  # if the dev replay margin is below this, the replay part is dropped before the lock
INHERITED_LEVER = {"pretrained": {B_SMALL: 10.0, B_LARGE: 5.0}, "control": {B_SMALL: 5.0, B_LARGE: 4.0}}

# claim name -> dataset, encoder, kind, parts per budget. None = set at the lock from dev.
CLAIMS = {
    "T": {"dataset": "tiny", "encoder": "places365", "kind": "pretrained",
          "lever": {B_SMALL: 7.0, B_LARGE: 5.0}, "floor": {B_SMALL: 21.0, B_LARGE: 30.0}, "replay": True},
    "T-control": {"dataset": "tiny", "encoder": "task1", "kind": "control",
                  "lever": {B_SMALL: 4.0, B_LARGE: 3.0}, "floor": {B_SMALL: 8.0, B_LARGE: 16.0}, "replay": False},
    "C-P": {"dataset": "c100", "encoder": "places365", "kind": "pretrained",
            "lever": {B_SMALL: 8.0, B_LARGE: 5.0}, "floor": {B_SMALL: 28.0, B_LARGE: 36.0}, "replay": True},
}
# Run but never claimed: Tiny ImageNet with the ImageNet-1k encoder (contaminated).
REPORTED_ONLY = [("tiny", "imagenet")]


def propose_thresholds(dev: dict) -> dict:
    """The rule, fixed before the dev runs. `dev` holds, per budget, lists over dev seeds of
    F1(B3), F1(B4), and the replay margin FAA(B3) - FAA(NCM with audit) on the dev val split.
      floor  >= max(0, floor(mean F1(B3) - max(4, 3 * sd)))
      lever  >= max(0, min(inherited, floor(0.5 * mean(F1(B3) - F1(B4)))))
      replay  kept at 3.0 if the dev mean margin is at least 5.0, otherwise dropped
    """
    out = {"lever": {}, "floor": {}, "replay_kept": True}
    for B in BUDGETS:
        f3 = np.asarray(dev[B]["F1_B3"], float)
        f4 = np.asarray(dev[B]["F1_B4"], float)
        sd = float(np.std(f3, ddof=1)) if len(f3) > 1 else 0.0
        out["floor"][B] = float(max(0, math.floor(f3.mean() - max(4.0, 3 * sd))))
        out["lever"][B] = float(max(0, min(INHERITED_LEVER[dev["kind"]][B], math.floor(0.5 * float(np.mean(f3 - f4))))))
        if "replay" in dev[B] and float(np.mean(dev[B]["replay"])) < REPLAY_DROP_BELOW:
            out["replay_kept"] = False
    return out
