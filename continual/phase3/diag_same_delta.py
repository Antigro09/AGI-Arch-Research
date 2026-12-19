"""Post hoc, REPORTED ONLY (not a preregistered claim): the budget-honest comparison at one delta.

score_phase3.py's "budget-honest" line took CoP2L's diagonal bounds as logged (delta 0.01) and
ours at delta 0.05. This recomputes CoP2L's diagonal (task t certified at the end of task t) with
the authors' own bound function at delta 0.05 and 0.01, from the P1 logs, next to ours.
  .venv-cop2l/bin/python continual/phase3/diag_same_delta.py --code .local-cop2l/code
"""
from __future__ import annotations

import argparse
import json
import os
import statistics as st
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common3  # noqa: E402

RES = os.path.join(HERE, "..", "results", "phase3")
T = common3.T


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--code", required=True)
    a = ap.parse_args()
    sys.path.insert(0, os.path.abspath(a.code))
    from bound.bound_kl import kl_bound_for_update as kl  # the authors' function, unchanged

    rows = {0.05: [], 0.01: [], "logged": [], "ours": []}
    for s in common3.CONF_SEEDS:
        c0 = common3.load_c0(os.path.join(RES, "C0c_confirmatory", f"c0_s{s}.json"))
        c1 = json.load(open(os.path.join(RES, "C1c_confirmatory", f"c1_s{s}.json")))
        for delta in (0.05, 0.01):
            v = []
            for t in range(T):
                p1 = c0["bound"][f"task_{t}_p1"]
                b = kl(p1["first_compression_size"][t], p1["second_compression_size"][t], p1["dataset_size"][t],
                       p1["complement_error"][t], t, p1["c_star_list"], p1["k"], delta)
                v.append(100 * (1 - b))
            rows[delta].append(st.mean(v))
        rows["logged"].append(100 * st.mean(1 - c0["bound"][f"task_{t}_bound"][str(t)] for t in range(T)))
        rows["ours"].append(100 * st.mean(c1["floors"]["floors"][t][t] for t in range(T)))
    m = {k: st.mean(v) for k, v in rows.items()}
    sd = {k: st.stdev(v) for k, v in rows.items()}
    print("# Budget-honest comparison at one delta (post hoc, reported only)\n")
    print("Mean over tasks of the floor for task t at the end of task t; mean (sd) over seeds 500-519.\n")
    print("| Arm | Floor |")
    print("|---|---|")
    print(f"| CoP2L, delta 0.05 (recomputed) | {m[0.05]:.2f} ({sd[0.05]:.2f}) |")
    print(f"| CoP2L, delta 0.01 (recomputed) | {m[0.01]:.2f} ({sd[0.01]:.2f}) |")
    print(f"| CoP2L, as logged | {m['logged']:.2f} ({sd['logged']:.2f}) |")
    print(f"| Ours (C1), delta 0.05 over 55 floors | {m['ours']:.2f} ({sd['ours']:.2f}) |")
    print(f"\nDifference at delta 0.05: {m['ours'] - m[0.05]:+.2f}")


if __name__ == "__main__":
    main()
