#!/usr/bin/env python3
"""N1 amendment 2: list every environment in the falsifier's scans whose headroom against the
four simple rules exceeds 0.05. Reads falsifier_m1/n0_probe_runs/*.jsonl[.gz]; writes one TSV row
per distinct environment. usage: extract_shortlist.py RUN_DIR NEW_TSV"""
import glob, gzip, json, os, sys
d, out = sys.argv[1:3]
if os.path.exists(out):
    sys.exit("output exists")
seen, rows, per_file = {}, [], {}
for p in sorted(glob.glob(os.path.join(d, "*.jsonl")) + glob.glob(os.path.join(d, "*.jsonl.gz"))):
    op = gzip.open if p.endswith(".gz") else open
    name = os.path.basename(p).replace(".jsonl.gz", "").replace(".jsonl", "")
    n = k = 0
    with op(p, "rt") as fh:
        for line in fh:
            if not line.strip():
                continue
            r = json.loads(line)
            n += 1
            if not r["headroom"] > 0.05:
                continue
            k += 1
            key = (r["T"], r["attempts"], r["price"], r["rel"], r["erase"], r["passive"], tuple(r["prior"]), r["schedule"])
            if key in seen:
                continue
            seen[key] = name
            rows.append((name, r))
    per_file[name] = (n, k)
with open(out, "w") as f:
    f.write("scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n")
    for name, r in rows:
        best = min(r["never"], r["myopic2"], r["myopic2_best_threshold"], r["set_rule"])
        f.write("\t".join(str(x) for x in [name, r["T"], r["attempts"], repr(float(r["price"])), repr(float(r["rel"])), repr(float(r["erase"])),
                int(r["passive"])] + [repr(float(x)) for x in r["prior"]] + [r["schedule"], repr(r["optimum"]), repr(r["never"]), repr(best), repr(r["headroom"])]) + "\n")
for name in sorted(per_file):
    print("%-44s rows %6d above 0.05 %5d" % (name, per_file[name][0], per_file[name][1]))
print("distinct environments above 0.05:", len(rows))
