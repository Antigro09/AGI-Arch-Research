"""Round-3 summary (results/round3/DECLARATION.md): tables, the verdict against the declared
rule, the labelled other readings, and the plot of mean gap against audit size.

Reads only committed result files. Floors for every reading are recomputed here from the
stored audit counts with the unchanged clopper_pearson_lb.

  python continual/summarize_round3.py > continual/results/round3/SUMMARY_ROUND3.md
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from gate import clopper_pearson_lb  # noqa: E402

BENCHES = [("split", "Split-MNIST"), ("permuted", "Permuted-MNIST")]
AUDIT_SIZES = [10, 25, 50, 100, 200, 500]
MEMORY = [200, 500, 2000, 10000]
SEEDS = [0, 1, 2, 3, 4]
DELTA = 0.05
GAP_LIMIT = 0.05  # 5 points
ACC_LIMIT = -0.05  # arm minus replay must be at least this
RULE_MAX_MEMORY = 2000
READINGS = [
    ("P", "declared (all floors of a run at once)"),
    ("B", "B: final model's floors at once"),
    ("A", "A: each floor on its own"),
    ("D", "D: declared bound, last task included"),
    ("E", "E: one floor for the average"),
]


def mean(v):
    v = list(v)
    return sum(v) / len(v)


def pts(x, signed=False):
    return f"{100 * x:+.2f}" if signed else f"{100 * x:.2f}"


def rng_txt(v, signed=False):
    return f"{pts(min(v), signed)} to {pts(max(v), signed)}"


def load(root, dev_root):
    runs, bad = {}, []
    for bench, _ in BENCHES:
        for path in sorted(glob.glob(os.path.join(root, bench, "a*_M*_s*.json"))):
            r = json.load(open(path))
            if "acc" not in r:
                bad.append((bench, os.path.basename(path), "disjointness" if "disjointness_violation" in r else "error"))
                continue
            runs[(bench, r["audit_per_task"], r["memory"], r["seed"])] = r
    er = {}
    for bench, _ in BENCHES:
        for M in MEMORY:
            for s in SEEDS:
                cand = [
                    os.path.join(dev_root, bench, f"er_M{M}_s{s}.json"),
                    os.path.join(root, "baseline_er", bench, f"er_M{M}_s{s}.json"),
                ]
                for p in cand:
                    if os.path.exists(p):
                        er[(bench, M, s)] = json.load(open(p))
                        break
    return runs, er, bad


def run_stats(r):
    """Everything the tables need from one run, for every reading."""
    T = len(r["R"])
    a = r["audit_per_task"]
    final_counts = r["arm_extra"]["audit_counts"][-1]["correct"]
    k = [final_counts[str(j)] for j in range(T)]
    test = r["R"][-1]
    old = list(range(T - 1))
    n_bounds = T * (T + 1) // 2
    d = {"P": DELTA / n_bounds, "B": DELTA / T, "A": DELTA}
    out = {"T": T, "acc": r["acc"], "test_old": mean(test[j] for j in old)}
    for name, delta in d.items():
        floors = [clopper_pearson_lb(k[j], a, delta) for j in range(T)]
        out[f"floors_{name}"] = floors
        out[f"gaps_{name}"] = [test[j] - floors[j] for j in old]
        out[f"gap_{name}"] = mean(out[f"gaps_{name}"])
    out["gap_D"] = mean(test[j] - out["floors_P"][j] for j in range(T))
    pooled = clopper_pearson_lb(sum(k[j] for j in old), a * len(old), DELTA)
    out["floor_E"] = pooled
    out["gap_E"] = out["test_old"] - pooled
    out["audit_acc_old"] = mean(k[j] / a for j in old)
    out["floor_old_P"] = mean(out["floors_P"][j] for j in old)
    # floors above test accuracy, over every floor the run computed
    for name, delta in d.items():
        above = total = 0
        for entry in r["arm_extra"]["audit_counts"]:
            t = entry["after_task"]
            for j, kk in entry["correct"].items():
                total += 1
                above += clopper_pearson_lb(kk, a, delta) > r["R"][t][int(j)]
        out[f"above_{name}"], out["n_floors"] = above, total
    assert abs(out["gap_P"] - r["mean_gap_old_tasks"]) < 1e-12, "summary and runner disagree on the declared gap"
    return out


def cells(runs, er):
    """{(bench, a, M): aggregated dict} for cells with all five seeds."""
    out = {}
    for bench, _ in BENCHES:
        for M in MEMORY:
            for a in AUDIT_SIZES:
                rs = [runs.get((bench, a, M, s)) for s in SEEDS]
                if any(x is None for x in rs):
                    continue
                st = [run_stats(x) for x in rs]
                T = st[0]["T"]
                c = {"T": T, "audit_total": a * T, "replay": M - a * T, "stats": st, "runs": rs}
                c["acc"] = [s["acc"] for s in st]
                ers = [er.get((bench, M, s)) for s in SEEDS]
                c["er_acc"] = None if any(e is None for e in ers) else [e["acc"] for e in ers]
                c["diff"] = None if c["er_acc"] is None else [x - y for x, y in zip(c["acc"], c["er_acc"])]
                for name, _ in READINGS:
                    c[f"gap_{name}"] = [s[f"gap_{name}"] for s in st]
                out[(bench, a, M)] = c
    return out


def passes(c, reading):
    if c["diff"] is None:
        return False
    return mean(c[f"gap_{reading}"]) <= GAP_LIMIT and mean(c["diff"]) >= ACC_LIMIT


def verdict_same_cell(cs, reading):
    """Declared pairing: the same audit size and the same total memory on both benchmarks."""
    hits = []
    for a in AUDIT_SIZES:
        for M in MEMORY:
            if M > RULE_MAX_MEMORY:
                continue
            both = [cs.get((b, a, M)) for b, _ in BENCHES]
            if all(x is not None for x in both) and all(passes(x, reading) for x in both):
                hits.append((a, M))
    return hits


def verdict_free(cs, reading):
    """Reading C: each benchmark may use its own cell, each with total memory at most 2000."""
    per = {}
    for b, _ in BENCHES:
        per[b] = [(a, M) for (bb, a, M), c in cs.items() if bb == b and M <= RULE_MAX_MEMORY and passes(c, reading)]
    return per


# --- plot ------------------------------------------------------------------------------
RAMP = {200: "#84b9f3", 500: "#338ced", 2000: "#1b64be", 10000: "#0e3d7e"}  # one hue, light to dark
INK, INK2, GRID, SURFACE, RULE = "#191919", "#666666", "#e6e6e6", "#ffffff", "#dc3c3d"


def write_svg(path, cs):
    import math

    W, H = 920, 540
    left, top, pw, ph, gutter = 64, 138, 372, 290, 64
    ymax = 60.0
    xmin, xmax = math.log(8), math.log(640)
    dodge = {200: -9, 500: -3, 2000: 3, 10000: 9}  # sideways spread so equal values stay visible
    shade = "#f1f1f1"

    def X(a, x0):
        return x0 + pw * (math.log(a) - xmin) / (xmax - xmin)

    def Y(v):
        return top + ph * (1 - v / ymax)

    s = [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}" height="{H}" '
        f'font-family="-apple-system, Segoe UI, Helvetica, Arial, sans-serif" role="img" '
        f'aria-label="Mean gap between test accuracy and certified floor against audit size per task">',
        f'<rect width="{W}" height="{H}" fill="{SURFACE}"/>',
        f'<text x="{left}" y="28" font-size="16" font-weight="600" fill="{INK}">'
        f"The certified floor closes in on real accuracy only with hundreds of audit examples per task</text>",
        f'<text x="{left}" y="48" font-size="12" fill="{INK2}">Mean gap on old tasks (test accuracy minus certified '
        f"floor), in points. Mean of seeds 0 to 4.</text>",
    ]
    # legend, two rows: the series, then the two reference marks
    lx = left
    s.append(f'<text x="{lx}" y="76" font-size="12" fill="{INK2}">Total memory (audit + replay):</text>')
    lx += 182
    for M in MEMORY:
        s.append(f'<line x1="{lx}" y1="72" x2="{lx + 22}" y2="72" stroke="{RAMP[M]}" stroke-width="2" stroke-linecap="round"/>')
        s.append(f'<circle cx="{lx + 11}" cy="72" r="4" fill="{RAMP[M]}" stroke="{SURFACE}" stroke-width="2"/>')
        s.append(f'<text x="{lx + 28}" y="76" font-size="12" fill="{INK}">{M:,}</text>')
        lx += 86
    s.append(f'<line x1="{left}" y1="92" x2="{left + 22}" y2="92" stroke="{RULE}" stroke-width="1.5" stroke-dasharray="5 4"/>')
    s.append(f'<text x="{left + 28}" y="96" font-size="12" fill="{INK}">declared rule: mean gap of 5 points or less</text>')
    s.append(f'<rect x="{left + 300}" y="85" width="22" height="14" fill="{shade}" stroke="{GRID}" stroke-width="1"/>')
    s.append(f'<text x="{left + 328}" y="96" font-size="12" fill="{INK}">audit sets this large leave no replay slot '
             f"within total memory 2,000</text>")

    for i, (bench, title) in enumerate(BENCHES):
        x0 = left + i * (pw + gutter)
        T = next(c["T"] for (b, _, _), c in cs.items() if b == bench)
        fits = [a for a in AUDIT_SIZES if a * T <= RULE_MAX_MEMORY - 1]
        edge = X(math.sqrt(max(fits) * AUDIT_SIZES[AUDIT_SIZES.index(max(fits)) + 1]), x0)
        s.append(f'<rect x="{edge:.1f}" y="{top}" width="{x0 + pw - edge:.1f}" height="{ph}" fill="{shade}"/>')
        for v in range(0, int(ymax) + 1, 10):
            s.append(f'<line x1="{x0}" y1="{Y(v):.1f}" x2="{x0 + pw}" y2="{Y(v):.1f}" stroke="{GRID}" stroke-width="1"/>')
            s.append(f'<text x="{x0 - 8}" y="{Y(v) + 4:.1f}" font-size="11" fill="{INK2}" text-anchor="end">{v}</text>')
        for a in AUDIT_SIZES:
            s.append(f'<text x="{X(a, x0):.1f}" y="{top + ph + 18}" font-size="11" fill="{INK2}" text-anchor="middle">{a}</text>')
        s.append(f'<text x="{x0 + pw / 2}" y="{top + ph + 40}" font-size="12" fill="{INK2}" text-anchor="middle">'
                 f"audit examples per task (log scale)</text>")
        s.append(f'<text x="{x0}" y="{top - 12}" font-size="13" font-weight="600" fill="{INK}">{title} ({T} tasks)</text>')
        s.append(f'<line x1="{x0}" y1="{Y(5):.1f}" x2="{x0 + pw}" y2="{Y(5):.1f}" stroke="{RULE}" stroke-width="1.5" '
                 f'stroke-dasharray="5 4"/>')
        last = {}
        for M in MEMORY:
            pts_ = [(X(a, x0) + dodge[M], Y(100 * mean(cs[(bench, a, M)]["gap_P"])), a)
                    for a in AUDIT_SIZES if (bench, a, M) in cs]
            if not pts_:
                continue
            if len(pts_) > 1:
                d = " ".join(f"{'M' if n == 0 else 'L'}{x:.1f},{y:.1f}" for n, (x, y, _) in enumerate(pts_))
                s.append(f'<path d="{d}" fill="none" stroke="{RAMP[M]}" stroke-width="2" stroke-linejoin="round" '
                         f'stroke-linecap="round"/>')
            for x, y, _ in pts_:
                s.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="4" fill="{RAMP[M]}" stroke="{SURFACE}" stroke-width="2"/>')
            last[M] = pts_[-1]
        # direct labels, sparing: the end of the 2,000 line (largest audit size the rule can use) and of the 10,000 line
        for M in (2000, 10000):
            if M in last:
                x, y, a = last[M]
                val = 100 * mean(cs[(bench, a, M)]["gap_P"])
                s.append(f'<text x="{x:.1f}" y="{y - 11:.1f}" font-size="12" font-weight="600" fill="{INK}" '
                         f'text-anchor="middle">{val:.1f}</text>')
    s.append(f'<text x="{left - 8}" y="{top - 12}" font-size="11" fill="{INK2}" text-anchor="end">points</text>')
    s.append(f'<text x="{left}" y="{H - 34}" font-size="11" fill="{INK2}">Bound: one-sided Clopper-Pearson, all floors of a '
             f"run holding at once at 95% (the declared reading). Each line is one total memory budget and ends where</text>")
    s.append(f'<text x="{left}" y="{H - 18}" font-size="11" fill="{INK2}">the audit sets leave no replay slot. Points are '
             f"spread sideways a little so equal values stay visible. Numbers: the last point of the 2,000 and 10,000 lines.</text>")
    s.append("</svg>")
    with open(path, "w") as f:
        f.write("\n".join(s) + "\n")


# --- tables ----------------------------------------------------------------------------
def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.join(HERE, "results", "round3"))
    ap.add_argument("--dev", default=os.path.join(HERE, "results", "dev"))
    ap.add_argument("--svg", default=None, help="write the plot here (default: <root>/gap_vs_audit_size.svg)")
    ap.add_argument("--json", default=None, help="also write the numbers behind the tables to this file")
    args = ap.parse_args()
    runs, er, bad = load(args.root, args.dev)
    cs = cells(runs, er)
    P = print

    P("# Round 3 summary: certification cost curve")
    P()
    P("Generated by `continual/summarize_round3.py` from the committed result files. Rules and readings are")
    P("in [DECLARATION.md](DECLARATION.md). All values are in points (percentage points of accuracy) unless")
    P("a column says otherwise. Mean of seeds 0 to 4; ranges are the lowest and highest seed.")
    P()

    P("## Runs")
    P()
    P("| Benchmark | Cells with 5 seeds | Runs finished | Errors | Disjointness assertion fired | Over budget | Code hashes | Git revisions |")
    P("|---|---|---|---|---|---|---|---|")
    for bench, title in BENCHES:
        rs = [r for (b, *_), r in runs.items() if b == bench]
        n_cells = sum(1 for (b, _, _) in cs if b == bench)
        errs = sum(1 for b, _, kind in bad if b == bench and kind == "error")
        leaks = sum(1 for b, _, kind in bad if b == bench and kind == "disjointness")
        over = sum(1 for r in rs if r["over_budget"])
        hashes = sorted({r["code_sha256"][:12] for r in rs})
        revs = sorted({r["git_rev"][:7] for r in rs})
        P(f"| {title} | {n_cells} | {len(rs)} | {errs} | {leaks} | {over} | {', '.join(hashes)} | {', '.join(revs)} |")
    P()

    P("## Verdict against the declared rule")
    P()
    hits = verdict_same_cell(cs, "P")
    P("Declared reading (section 8): the same audit size and the same total memory, at most 2000, on both")
    P("benchmarks; mean gap at most 5.00 and accuracy at least -5.00 against replay at that total memory.")
    P()
    P("| Audit size | Total memory | " + " | ".join(f"{t}: mean gap | {t}: accuracy minus replay | {t}: both met" for _, t in BENCHES) + " | Rule met |")
    P("|---|---|" + "---|" * (3 * len(BENCHES)) + "---|")
    for M in MEMORY:
        if M > RULE_MAX_MEMORY:
            continue
        for a in AUDIT_SIZES:
            both = [cs.get((b, a, M)) for b, _ in BENCHES]
            if any(x is None for x in both):
                continue
            row = []
            for c in both:
                row += [pts(mean(c["gap_P"])), pts(mean(c["diff"]), True), "yes" if passes(c, "P") else "no"]
            P(f"| {a} | {M} | " + " | ".join(row) + f" | {'YES' if (a, M) in hits else 'no'} |")
    P()
    P(f"**Declared rule met: {'YES at ' + ', '.join(f'audit {a} / memory {M}' for a, M in hits) if hits else 'NO. Negative result.'}**")
    P()

    P("## The curve: every cell")
    P()
    for bench, title in BENCHES:
        P(f"### {title}")
        P()
        P("| Total memory | Audit per task | Audit examples | Replay slots | Accuracy | Replay accuracy, all memory in replay | Accuracy given up (paired; seed range) | Test accuracy, old tasks | Floor, old tasks | Mean gap (seed range) |")
        P("|---|---|---|---|---|---|---|---|---|---|")
        for M in MEMORY:
            for a in AUDIT_SIZES:
                c = cs.get((bench, a, M))
                if c is None:
                    continue
                st = c["stats"]
                if c["diff"] is None:
                    er_txt, give = "missing", "missing"
                else:
                    er_txt = pts(mean(c["er_acc"]))
                    give = f"{pts(-mean(c['diff']))} ({rng_txt([-d for d in c['diff']])})"
                P(f"| {M} | {a} | {c['audit_total']} | {c['replay']} | {pts(mean(c['acc']))} | {er_txt} | {give} | "
                  f"{pts(mean(s['test_old'] for s in st))} | {pts(mean(s['floor_old_P'] for s in st))} | "
                  f"{pts(mean(c['gap_P']))} ({rng_txt(c['gap_P'])}) |")
        P()

    P("## Gap per old task (declared bound, mean of seeds)")
    P()
    for bench, title in BENCHES:
        T = next((c["T"] for (b, _, _), c in cs.items() if b == bench), None)
        if T is None:
            continue
        P(f"### {title}")
        P()
        P("| Total memory | Audit per task | " + " | ".join(f"task {j}" for j in range(T - 1)) + " | mean |")
        P("|---|---|" + "---|" * T)
        for M in MEMORY:
            for a in AUDIT_SIZES:
                c = cs.get((bench, a, M))
                if c is None:
                    continue
                per = [mean(s["gaps_P"][j] for s in c["stats"]) for j in range(T - 1)]
                P(f"| {M} | {a} | " + " | ".join(pts(v) for v in per) + f" | {pts(mean(c['gap_P']))} |")
        P()

    P("## Where the gap comes from (declared bound, old tasks)")
    P()
    P("Mean gap = (audit accuracy minus floor) + (test accuracy minus audit accuracy). The first part is what")
    P("the bound costs at this audit size; the second is the difference between audit examples and test set.")
    P()
    P("| Benchmark | Total memory | Audit per task | Audit accuracy minus floor | Test accuracy minus audit accuracy | Mean gap |")
    P("|---|---|---|---|---|---|")
    for bench, title in BENCHES:
        for M in MEMORY:
            for a in AUDIT_SIZES:
                c = cs.get((bench, a, M))
                if c is None:
                    continue
                st = c["stats"]
                bound = mean(s["audit_acc_old"] - s["floor_old_P"] for s in st)
                shift = mean(s["test_old"] - s["audit_acc_old"] for s in st)
                P(f"| {title} | {M} | {a} | {pts(bound)} | {pts(shift, True)} | {pts(mean(c['gap_P']))} |")
    P()

    P("## Other readings (labelled; they do not decide the verdict)")
    P()
    P("Mean gap under each reading of section 9 of the declaration.")
    P()
    P("| Benchmark | Total memory | Audit per task | " + " | ".join(lbl for _, lbl in READINGS) + " | Accuracy minus replay |")
    P("|---|---|---|" + "---|" * (len(READINGS) + 1))
    for bench, title in BENCHES:
        for M in MEMORY:
            for a in AUDIT_SIZES:
                c = cs.get((bench, a, M))
                if c is None:
                    continue
                diff = "missing" if c["diff"] is None else pts(mean(c["diff"]), True)
                P(f"| {title} | {M} | {a} | " + " | ".join(pts(mean(c[f'gap_{n}'])) for n, _ in READINGS) + f" | {diff} |")
    P()
    P("Would the rule be met under each reading?")
    P()
    P("| Reading | Rule met | Where |")
    P("|---|---|---|")

    def where(h):
        return ", ".join(f"audit {a} / memory {M}" for a, M in h) if h else "nowhere"

    P(f"| Declared (section 8) | {'YES' if hits else 'no'} | {where(hits)} |")
    for name, lbl in READINGS[1:]:
        h = verdict_same_cell(cs, name)
        P(f"| {lbl}, same cell on both benchmarks | {'YES' if h else 'no'} | {where(h)} |")
    for name, lbl in (("P", "C: free pairing, declared bound"), ("A", "A with C"), ("E", "E with C")):
        per = verdict_free(cs, name)
        ok = all(per[b] for b, _ in BENCHES)
        txt = "; ".join(f"{t}: {where(per[b])}" for b, t in BENCHES)
        P(f"| {lbl} | {'YES' if ok else 'no'} | {txt} |")
    P()

    P("## Floors above test accuracy, and disjointness")
    P()
    P("A floor above the test accuracy of the same model on the same task would be a failed certificate. Counted")
    P("over every floor a run computed (one per finished task at the end of every task).")
    P()
    P("| Benchmark | Total memory | Audit per task | Floors computed | Above test accuracy: declared | B | A | Training rows checked | Audit examples drawn | Assertion fired | Audit examples whose image was trained in another task | Audit examples with a pixel twin in own training data |")
    P("|---|---|---|---|---|---|---|---|---|---|---|---|")
    for bench, title in BENCHES:
        for M in MEMORY:
            for a in AUDIT_SIZES:
                c = cs.get((bench, a, M))
                if c is None:
                    continue
                st, rs = c["stats"], c["runs"]
                dj = [r["arm_extra"]["disjointness"] for r in rs]
                P(f"| {title} | {M} | {a} | {sum(s['n_floors'] for s in st)} | {sum(s['above_P'] for s in st)} | "
                  f"{sum(s['above_B'] for s in st)} | {sum(s['above_A'] for s in st)} | "
                  f"{sum(d['training_rows_checked'] for d in dj)} | {sum(d['audit_examples_drawn'] for d in dj)} | "
                  f"{sum(d['violations'] for d in dj)} | "
                  f"{sum(r['audit_examples_whose_image_was_trained_in_another_task'] for r in rs)} | "
                  f"{sum(r['audit_examples_with_pixel_twin_in_own_training_data'] for r in rs)} |")
    P()

    P("## Compute and wall time")
    P()
    P("| Benchmark | Total memory | Audit per task | Ledger units used / budget | Wall seconds per run (mean) | Integer minus float accuracy (mean) |")
    P("|---|---|---|---|---|---|")
    for bench, title in BENCHES:
        for M in MEMORY:
            for a in AUDIT_SIZES:
                c = cs.get((bench, a, M))
                if c is None:
                    continue
                rs = c["runs"]
                used = sum(sum(r["units_used_per_task"]) for r in rs)
                budget = sum(sum(r["budget_units_per_task"]) for r in rs)
                P(f"| {title} | {M} | {a} | {used / budget:.4f} | {mean(r['wall_seconds'] for r in rs):.1f} | "
                  f"{pts(mean(r['acc'] - r['acc_float'] for r in rs), True)} |")
    P()

    P("## Replay baselines used")
    P()
    P("| Benchmark | Total memory | Source | Accuracy (seed range) | Wall seconds per run (mean) |")
    P("|---|---|---|---|---|")
    for bench, title in BENCHES:
        for M in MEMORY:
            es = [er.get((bench, M, s)) for s in SEEDS]
            if any(e is None for e in es):
                P(f"| {title} | {M} | missing | | |")
                continue
            src = "round 1, `results/dev/`" if M <= 2000 else "round 3, `results/round3/baseline_er/` (unchanged `er` arm)"
            accs = [e["acc"] for e in es]
            P(f"| {title} | {M} | {src} | {pts(mean(accs))} ({rng_txt(accs)}) | {mean(e['wall_seconds'] for e in es):.1f} |")
    P()

    if bad:
        P("## Runs without a result")
        P()
        for b, name, kind in bad:
            P(f"- {b}/{name}: {kind}")
        P()

    svg = args.svg or os.path.join(args.root, "gap_vs_audit_size.svg")
    if all(any(b == bench for (b, _, _) in cs) for bench, _ in BENCHES):
        write_svg(svg, cs)
    if args.json:
        with open(args.json, "w") as f:
            json.dump(facts(runs, er, bad, cs), f, indent=1)


def facts(runs, er, bad, cs):
    """The numbers behind the tables, unrounded, for the report builder."""
    out = {"cells": {}, "verdict": {}, "runs": {}, "replay": {}}
    for (bench, a, M), c in cs.items():
        st, rs = c["stats"], c["runs"]
        dj = [r["arm_extra"]["disjointness"] for r in rs]
        d = {
            "T": c["T"], "audit_total": c["audit_total"], "replay_slots": c["replay"],
            "acc": mean(c["acc"]),
            "replay_acc": None if c["er_acc"] is None else mean(c["er_acc"]),
            "diff": None if c["diff"] is None else mean(c["diff"]),
            "diff_min": None if c["diff"] is None else min(c["diff"]),
            "diff_max": None if c["diff"] is None else max(c["diff"]),
            "test_old": mean(s["test_old"] for s in st),
            "audit_acc_old": mean(s["audit_acc_old"] for s in st),
            "floor_old": mean(s["floor_old_P"] for s in st),
            "gap_min": min(c["gap_P"]), "gap_max": max(c["gap_P"]),
            "per_task_gap": [mean(s["gaps_P"][j] for s in st) for j in range(c["T"] - 1)],
            "per_task_test": [mean(r["R"][-1][j] for r in rs) for j in range(c["T"] - 1)],
            "floor_E": mean(s["floor_E"] for s in st),
            "tasks_below_floor_E": sum(sum(r["R"][-1][j] < s["floor_E"] for j in range(c["T"] - 1)) for r, s in zip(rs, st)),
            "old_task_floors": len(rs) * (c["T"] - 1),
            "floors": sum(s["n_floors"] for s in st),
            "rows_checked": sum(x["training_rows_checked"] for x in dj),
            "audit_drawn": sum(x["audit_examples_drawn"] for x in dj),
            "violations": sum(x["violations"] for x in dj),
            "cross_task": sum(r["audit_examples_whose_image_was_trained_in_another_task"] for r in rs),
            "twins": sum(r["audit_examples_with_pixel_twin_in_own_training_data"] for r in rs),
            "units_ratio": sum(sum(r["units_used_per_task"]) for r in rs) / sum(sum(r["budget_units_per_task"]) for r in rs),
            "wall": mean(r["wall_seconds"] for r in rs),
            "int_minus_float": mean(r["acc"] - r["acc_float"] for r in rs),
        }
        for name, _ in READINGS:
            d[f"gap_{name}"] = mean(c[f"gap_{name}"])
        for name in ("P", "B", "A"):
            d[f"above_{name}"] = sum(s[f"above_{name}"] for s in st)
        d["passes_P"] = passes(c, "P")
        out["cells"][f"{bench}|{a}|{M}"] = d
    out["verdict"]["declared"] = verdict_same_cell(cs, "P")
    for name, _ in READINGS[1:]:
        out["verdict"][name] = verdict_same_cell(cs, name)
    for name, key in (("P", "C"), ("A", "A+C"), ("E", "E+C")):
        out["verdict"][key] = verdict_free(cs, name)
    for bench, _ in BENCHES:
        rs = [r for (b, *_), r in runs.items() if b == bench]
        out["runs"][bench] = {
            "finished": len(rs), "cells": sum(1 for (b, _, _) in cs if b == bench),
            "errors": sum(1 for b, _, k in bad if b == bench and k == "error"),
            "assertion_fired": sum(1 for b, _, k in bad if b == bench and k == "disjointness"),
            "over_budget": sum(1 for r in rs if r["over_budget"]),
            "code_hashes": sorted({r["code_sha256"] for r in rs}),
            "git_revs": sorted({r["git_rev"] for r in rs}),
            "wall_sum": sum(r["wall_seconds"] for r in rs),
        }
        for M in MEMORY:
            es = [er.get((bench, M, s)) for s in SEEDS]
            if all(e is not None for e in es):
                out["replay"][f"{bench}|{M}"] = {"acc": mean(e["acc"] for e in es), "wall": mean(e["wall_seconds"] for e in es)}
    return out


if __name__ == "__main__":
    main()
