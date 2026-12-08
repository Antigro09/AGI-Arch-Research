"""Summarize dev results into a markdown table (mean and 95% t-interval over seeds),
plus the price of certification (cbr minus er, paired by seed, at equal memory)."""
from __future__ import annotations

import argparse
import glob
import json
import math
import os
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
T95 = {1: 12.71, 2: 4.30, 3: 3.18, 4: 2.78, 5: 2.57, 6: 2.45, 7: 2.36, 8: 2.31, 9: 2.26, 19: 2.09}


def ci(xs):
    n = len(xs)
    m = sum(xs) / n
    if n < 2:
        return m, float("nan")
    sd = math.sqrt(sum((x - m) ** 2 for x in xs) / (n - 1))
    return m, T95.get(n - 1, 2.0) * sd / math.sqrt(n)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--results", default=os.path.join(HERE, "results", "dev"))
    args = ap.parse_args()
    for bench_dir in sorted(glob.glob(os.path.join(args.results, "*"))):
        recs = [json.load(open(p)) for p in glob.glob(os.path.join(bench_dir, "*.json"))]
        groups = defaultdict(list)
        for r in recs:
            groups[(r["arm"], r["memory"])].append(r)
        print(f"\n## {os.path.basename(bench_dir)}\n")
        print("| arm | M | seeds | ACC | BWT | max forgetting | bytes | notes |")
        print("|---|---|---|---|---|---|---|---|")
        for (arm, M), rs in sorted(groups.items()):
            ok = [r for r in rs if "acc" in r]
            if not ok:
                print(f"| {arm} | {M} | {len(rs)} | infeasible | | | | {rs[0]['infeasible']} |")
                continue
            a = ci([r["acc"] for r in ok])
            b = ci([r["bwt"] for r in ok]) if "bwt" in ok[0] else (float("nan"), float("nan"))
            f = ci([r["max_forgetting"] for r in ok]) if "max_forgetting" in ok[0] else (float("nan"), float("nan"))
            notes = ""
            if arm == "cbr":
                ex = [r["arm_extra"] for r in ok]
                margins = [m for r in ok for m in r["cert_margins"].values()]
                floors = [v for e in ex for v in e["floors"].values()]
                rej = sum(e["gate_rejects"] for e in ex) / max(1, sum(e["gate_queries"] for e in ex))
                notes = (f"audit/task={ex[0]['audit_per_task']}, replay={ex[0]['replay_capacity']}, "
                         f"mean floor={sum(floors)/len(floors):.3f}, reject rate={rej:.2f}, "
                         f"min cert margin={min(margins):+.3f}, violations={sum(m < 0 for m in margins)}")
            print(f"| {arm} | {M} | {len(ok)} | {a[0]:.4f} ± {a[1]:.4f} | {b[0]:+.4f} ± {b[1]:.4f} | "
                  f"{f[0]:.4f} ± {f[1]:.4f} | {ok[0]['memory_bytes']} | {notes} |")
        # price of certification, paired by seed
        print("\nPrice of certification (er minus cbr ACC, paired by seed; positive = certification costs accuracy):\n")
        for M in sorted({m for (arm, m) in groups if arm == "cbr"}):
            er = {r["seed"]: r["acc"] for r in groups.get(("er", M), []) if "acc" in r}
            cb = {r["seed"]: r["acc"] for r in groups.get(("cbr", M), []) if "acc" in r}
            common = sorted(set(er) & set(cb))
            if common:
                d = ci([er[s] - cb[s] for s in common])
                print(f"- M={M}: {d[0]:+.4f} ± {d[1]:.4f} over {len(common)} seeds")


if __name__ == "__main__":
    main()
