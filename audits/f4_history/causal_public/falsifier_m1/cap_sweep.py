#!/usr/bin/env python3
"""Falsifier M1: try to push a policy of the class below the bound.

The archived posterior control at the original cap and at four times the cap are both
causal policies on the legal observation stream, so each one's expected cost must be
at least L on every schedule. This runs both (unmodified m1_bound.cpp; the 4x binary
differs only by -DF4_SEARCH_MULTIPLIER=4) on the same fresh tapes the roster used
(same seed formula, k < N), pairs them by tape, and compares each mean with the
roster's L. The solve inside each call uses passive cap 1 and is ignored.

usage: cap_sweep.py M1_BOUND_1X M1_BOUND_4X ROSTER_JSON NEW_OUTPUT_DIR N THREADS [family:layout ...]
"""
import csv, json, math, os, shutil, subprocess, sys
b1, b4, roster_path, out, N, threads = sys.argv[1:7]
N = int(N)
only = [tuple(int(v) for v in a.split(":")) for a in sys.argv[7:]]
roster = {(x["family_id"], x["layout"]): x for x in json.load(open(roster_path))["layouts"]}
os.mkdir(out)
rows = []
def episodes(binary, f, i, tag):
    d = os.path.join(out, "tmp_%s_f%d_l%02d" % (tag, f, i))
    subprocess.run([binary, str(f), str(i), "1", str(N), threads, "0", "0", d], check=True, stdout=subprocess.DEVNULL)
    with open(os.path.join(d, "episodes.tsv")) as fh:
        r = csv.reader(fh, delimiter="\t"); next(r)
        v = [(int(x[1]), int(x[2])) for x in r]
    shutil.rmtree(d)
    return v
def stat(x):
    n = len(x); m = sum(x) / n
    return m, math.sqrt(sum((a - m) ** 2 for a in x) / (n - 1) / n)
for (f, i), ro in sorted(roster.items()):
    if only and (f, i) not in only:
        continue
    e1 = episodes(b1, f, i, "1x") if N <= 20000 else None
    e4 = episodes(b4, f, i, "4x")
    c4 = [(a + b) / 80.0 for a, b in e4]
    m4, s4 = stat(c4)
    row = {"family_id": f, "layout": i, "touched_blocks": ro["touched_blocks"], "L_roster": ro["L"], "n": N,
           "control_4x_mean": m4, "control_4x_se": s4, "control_4x_minus_L": m4 - ro["L"], "z_4x_vs_L": (m4 - ro["L"]) / s4,
           "control_4x_mean_paid_attempts": sum(b for _, b in e4) / 2.0 / N}
    if e1 is not None:
        c1 = [(a + b) / 80.0 for a, b in e1]
        m1, s1 = stat(c1)
        md, sd = stat([a - b for a, b in zip(c1, c4)])
        row.update({"control_1x_mean": m1, "control_1x_se": s1, "control_1x_equals_roster_mean": abs(m1 - ro["control_mean"]) < 1e-12 if N == 20000 else None,
                    "control_1x_minus_L": m1 - ro["L"], "z_1x_vs_L": (m1 - ro["L"]) / s1,
                    "paired_1x_minus_4x_mean": md, "paired_1x_minus_4x_se": sd})
    rows.append(row)
    print("f%d l%02d L %.6f 4x %.6f (se %.6f) z %.2f%s" % (f, i, ro["L"], m4, s4, row["z_4x_vs_L"],
          "  1x-4x %.6f (se %.6f) 1x==roster %s" % (row["paired_1x_minus_4x_mean"], row["paired_1x_minus_4x_se"], row["control_1x_equals_roster_mean"]) if e1 is not None else ""), flush=True)
summary = {"n_per_schedule": N, "schedules": len(rows), "smallest_z_4x_vs_L": min(r["z_4x_vs_L"] for r in rows),
           "schedules_with_4x_mean_below_L": sum(r["control_4x_minus_L"] < 0 for r in rows)}
for f, name in ((0, "persistent"), (1, "transfer")):
    rs = [r for r in rows if r["family_id"] == f]
    if len(rs) != 64:
        continue
    L = sum(r["L_roster"] for r in rs) / 64; m4 = sum(r["control_4x_mean"] for r in rs) / 64
    se4 = math.sqrt(sum(r["control_4x_se"] ** 2 for r in rs)) / 64
    fam = {"L_family": L, "control_4x_family_mean": m4, "control_4x_family_se_within": se4, "control_4x_minus_L": m4 - L,
           "upper975_minus_L_4x": m4 + 1.959963984540054 * se4 - L}
    if "control_1x_mean" in rs[0]:
        m1 = sum(r["control_1x_mean"] for r in rs) / 64
        dse = math.sqrt(sum(r["paired_1x_minus_4x_se"] ** 2 for r in rs)) / 64
        fam.update({"control_1x_family_mean": m1, "paired_1x_minus_4x": m1 - m4, "paired_1x_minus_4x_se_within": dse,
                    "all_1x_means_equal_roster": all(r["control_1x_equals_roster_mean"] for r in rs)})
    summary[name] = fam
json.dump({"summary": summary, "rows": rows}, open(os.path.join(out, "cap_sweep.json"), "w"), indent=1)
print(json.dumps(summary, indent=1))
