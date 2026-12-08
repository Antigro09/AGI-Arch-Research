#!/usr/bin/env python3
"""G3 replay comparison (verifier-authored): stored roster directory vs rerun.
usage: g3_compare.py STORED_ROSTER_DIR RERUN_ROSTER_DIR"""
import json, os, sys
st, rr = sys.argv[1:3]
ok = True
def verdict(name, cond, detail=""):
    global ok
    ok = ok and bool(cond)
    print("%-72s %s %s" % (name, "OK" if cond else "MISMATCH", detail))

a = json.load(open(st + "/roster.json")); b = json.load(open(rr + "/roster.json"))
verdict("roster.json top-level keys and n_fresh equal", list(a) == list(b) and a["n_fresh_per_layout"] == b["n_fresh_per_layout"])
verdict("roster.json layout count equal (128)", len(a["layouts"]) == len(b["layouts"]) == 128)
bad = []
for x, y in zip(a["layouts"], b["layouts"]):
    if list(x) != list(y): bad.append((x["family"], x["layout"], "keys")); continue
    for k in x:
        if k != "solve_seconds" and x[k] != y[k]: bad.append((x["family"], x["layout"], k, x[k], y[k]))
verdict("roster.json: every field of every layout equal except solve_seconds", not bad, "differences=%d %r" % (len(bad), bad[:5]))
la = open(st + "/roster.json").read().split("\n"); lb = open(rr + "/roster.json").read().split("\n")
dl = [i for i in range(max(len(la), len(lb))) if (la[i] if i < len(la) else None) != (lb[i] if i < len(lb) else None)]
verdict("roster.json text: same line count, differing lines all 'solve_seconds'", len(la) == len(lb) and all('"solve_seconds"' in la[i] and '"solve_seconds"' in lb[i] for i in dl),
        "lines=%d differing=%d" % (len(la), len(dl)))
fa = open(st + "/family_summary.json", "rb").read(); fb = open(rr + "/family_summary.json", "rb").read()
verdict("family_summary.json byte-identical", fa == fb, "(%d bytes)" % len(fa))
da = sorted(os.listdir(st)); db = sorted(os.listdir(rr))
verdict("same directory entries (128 schedule dirs + 2 json)", da == db and len(da) == 130, "stored=%d rerun=%d" % (len(da), len(db)))
sb = hb = 0; files_bad = []
for d in da:
    if not d.startswith("f"): continue
    if not os.path.isdir(st + "/" + d): continue
    if sorted(os.listdir(st + "/" + d)) != ["harness_control_decisions.tsv", "summary.json"] or sorted(os.listdir(rr + "/" + d)) != ["harness_control_decisions.tsv", "summary.json"]:
        files_bad.append(d); continue
    x = json.load(open(st + "/" + d + "/summary.json")); y = json.load(open(rr + "/" + d + "/summary.json"))
    if list(x) != list(y) or any(x[k] != y[k] for k in x if k != "solve_seconds"): sb += 1
    ha = [l.rstrip("\n").split("\t") for l in open(st + "/" + d + "/harness_control_decisions.tsv")]
    hh = [l.rstrip("\n").split("\t") for l in open(rr + "/" + d + "/harness_control_decisions.tsv")]
    ns = ha[0].index("ns")
    if len(ha) != len(hh) or any(len(r) != len(ha[0]) for r in ha + hh) or any(p[c] != q[c] for p, q in zip(ha, hh) for c in range(len(ha[0])) if c != ns): hb += 1
verdict("each schedule dir holds exactly summary.json + harness tsv (both sides)", not files_bad, repr(files_bad[:5]))
verdict("128 per-schedule summary.json equal except solve_seconds", sb == 0, "differing dirs=%d" % sb)
verdict("128 per-schedule harness tsv equal except ns column", hb == 0, "differing dirs=%d" % hb)
print("   total solve_seconds stored %.1f rerun %.1f" % (sum(x["solve_seconds"] for x in a["layouts"]), sum(x["solve_seconds"] for x in b["layouts"])))
print("G3 COMPARE OVERALL:", "ALL CHECKS OK" if ok else "AT LEAST ONE MISMATCH")
sys.exit(0 if ok else 1)
