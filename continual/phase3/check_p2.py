"""Patch P2 equivalence check (PREREG_PHASE3_DRAFT.md, section 3, as amended 2026-12-18):
cached C0 seeds 40-42 vs the gate's uncached seeds 40-42. Pass: mean FAA within 1.0 point and
mean CoP2L F1 at delta 0.05 within 2.0 points. Run in the CoP2L environment:
  python continual/phase3/check_p2.py --code .local-cop2l/code > continual/results/phase3/P2_EQUIVALENCE.md
"""
from __future__ import annotations

import argparse
import os
import statistics as st
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common3  # noqa: E402

RES = os.path.join(HERE, "..", "results", "phase3")
T = common3.T
SEEDS = (40, 41, 42)


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--code", required=True)
    a = ap.parse_args()
    sys.path.insert(0, os.path.abspath(a.code))
    from bound.bound_kl import kl_bound_for_update as kl

    def stats(d):
        last = d[f"task_{T-1}"]
        faa = 100 * st.mean(last[f"Top1_Acc_Exp/eval_phase/test_stream/Task000/Exp{n:03d}"] for n in range(T))
        p1 = d["bound"][f"task_{T-1}_p1"]
        b = [kl(p1["first_compression_size"][j], p1["second_compression_size"][j], p1["dataset_size"][j],
                p1["complement_error"][j], T - 1, p1["c_star_list"], p1["k"], 0.05) for j in range(T)]
        return faa, 100 * st.mean(1 - x for x in b[:-1]), d["time"]["total_time"] / 60

    rows, u, c = [], [], []
    for s in SEEDS:
        su = stats(common3.load_c0(os.path.join(RES, "gate", f"cop2l_dino_vit_{s}.json")))
        sc = stats(common3.load_c0(os.path.join(RES, "C0c_dev", f"c0_s{s}.json")))
        u.append(su)
        c.append(sc)
        rows.append(f"| {s} | {su[0]:.2f} | {sc[0]:.2f} | {su[1]:.2f} | {sc[1]:.2f} | {su[2]:.0f} | {sc[2]:.0f} |")
    dfaa = st.mean(x[0] for x in c) - st.mean(x[0] for x in u)
    df1 = st.mean(x[1] for x in c) - st.mean(x[1] for x in u)
    ok = abs(dfaa) <= 1.0 and abs(df1) <= 2.0
    print("# Patch P2 equivalence check\n")
    print("| Seed | FAA uncached | FAA cached | F1 uncached (delta 0.05) | F1 cached | Minutes uncached | Minutes cached |")
    print("|---|---|---|---|---|---|---|")
    print("\n".join(rows))
    print(f"\nMean FAA difference (cached - uncached) {dfaa:+.2f} (tolerance 1.0); mean F1 difference {df1:+.2f} (tolerance 2.0).")
    print(f"\n**P2 equivalence: {'PASS' if ok else 'FAIL'}**")


if __name__ == "__main__":
    main()
