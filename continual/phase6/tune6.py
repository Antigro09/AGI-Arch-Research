"""Phase 6 tuning of PSMU (PREREG_PHASE6_DRAFT.md, section 5). Only PSMU is tuned: its authors
publish no CIFAR-100 settings. Our arms take PSMU's CIFAR recipe as released.

    python tune6.py --list P1                      one json setting per line
    python tune6.py --list P2 --res <tune dir>     P2 inherits P1's choice (see grid_p2)
    python tune6.py --list P2 --edge --res <dir>   extra settings if the winner is on the grid's edge
    python tune6.py --pick --res <tune dir>        writes psmu_config.json and prints the ranking

Rule: the setting with the highest mean F1 over seeds 85-87; a tie goes to the earlier setting in
the list, which starts with the released one. A setting with a missing run stops the pick.
"""
from __future__ import annotations

import argparse
import itertools
import json
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common6 as C  # noqa: E402


# The released buffer setting, always a candidate even when P1's choice moves lr or epochs.
P2_RELEASED = {"inc": 0.2, "target": 0.65, "carve": 1, "policy": "released", "lr": 0.02, "epochs": 5}


def grid_p1() -> list[dict]:
    return [{"inc": i, "lr": lr, "epochs": e}
            for i, lr, e in itertools.product((0.2, 0.1, 0.35, 0.6), (0.02, 0.005), (5, 20, 50))]


def grid_p2(p1: dict) -> list[dict]:
    """P1's chosen lr and epochs (epochs capped at 20: P2 retrains up to 7 times per task)."""
    grid = [{"inc": i, "target": t, "carve": c, "policy": p, "lr": p1["lr"], "epochs": min(20, p1["epochs"])}
            for p, i, t, c in itertools.product(("released", "spread", "reuse"), (0.2, 0.1, 0.35), (0.65, 0.8), (1, 0))]
    return grid if P2_RELEASED in grid else [P2_RELEASED] + grid


def edge(arm: str, best: dict) -> list[dict]:
    """Extra settings when the grid's winner sits on the outer allowance of its grid. 1.0 turns
    P2's accuracy constraint off, so that side has nothing further to try."""
    if arm == "P1" and best["inc"] == 0.1:
        return [{**best, "inc": i} for i in (0.05, 0.02)]
    if arm == "P2" and best["inc"] == 0.35:
        return [{**best, "inc": i, "carve": c} for i in (0.6, 1.0) for c in (1, 0)]
    return []


def grid(res: str, arm: str) -> list[dict]:
    return grid_p1() if arm == "P1" else grid_p2(ranking(res, "P1", grid_p1())[0][1])


def final(res: str, arm: str) -> list[tuple[float, dict]]:
    g = grid(res, arm)
    return ranking(res, arm, g + edge(arm, ranking(res, arm, g)[0][1]))


def ranking(res: str, arm: str, grid: list[dict]) -> list[tuple[float, dict]]:
    recs = {}
    for f in os.listdir(res):
        if f.startswith(arm + "_s") and f.endswith(".json"):
            r = json.load(open(os.path.join(res, f)))
            recs[(json.dumps(r["hp"], sort_keys=True), r["seed"])] = r["F1"]
    out = []
    for hp in grid:
        key = json.dumps(hp, sort_keys=True)
        missing = [s for s in C.TUNE_SEEDS if (key, s) not in recs]
        if missing:
            raise SystemExit(f"{arm} {key}: missing seeds {missing}")
        out.append((float(np.mean([recs[(key, s)] for s in C.TUNE_SEEDS])), hp))
    return sorted(out, key=lambda v: -v[0])  # stable: ties keep grid order


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", choices=["P1", "P2"])
    ap.add_argument("--edge", action="store_true", help="list the edge settings instead of the grid")
    ap.add_argument("--pick", action="store_true")
    ap.add_argument("--res")
    a = ap.parse_args()
    if a.list:
        g = grid(a.res, a.list)
        g = edge(a.list, ranking(a.res, a.list, g)[0][1]) if a.edge else g
        for hp in g:
            print(json.dumps(hp, separators=(",", ":")))
    elif a.pick:
        r1, r2 = final(a.res, "P1"), final(a.res, "P2")
        C.write_json(C.PSMU_CONFIG, {"P1": r1[0][1], "P2": r2[0][1]})
        print(json.dumps({"P1": r1, "P2": r2}, indent=1))


if __name__ == "__main__":
    main()
