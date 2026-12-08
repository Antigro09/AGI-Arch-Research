#!/usr/bin/env python3
"""M1 family roster: bound and control expectation for every stationary public schedule.

usage: run_roster.py M1_BOUND_BINARY EXTRACTED_M_ARCHIVE NEW_DIRECTORY [THREADS]

Per schedule: exact bound when at most three blocks are touched; passive cap 6
(value zero beyond, still a valid bound) when four are. 20,000 fresh tapes for
the archived control. The per-episode file is reduced to an exact
(loss, spent) histogram and then removed; means and standard errors are
recomputed from the histogram and must match the binary's summary.
"""
import csv, json, math, os, subprocess, sys

Z = 1.959963984540054
N_FRESH = 20000
FAMILIES = {0: "persistent", 1: "transfer"}


def blocks(schedule):
    used = 0
    for mask in schedule:
        for b in range(4):
            if (mask >> (2 * b)) & 3:
                used |= 1 << b
    return bin(used).count("1")


def main():
    if len(sys.argv) not in (4, 5):
        sys.exit(__doc__)
    binary, archive, out = sys.argv[1:4]
    threads = sys.argv[4] if len(sys.argv) == 5 else "16"
    os.mkdir(out)  # refuses an existing directory

    sched = {}
    with open(os.path.join(archive, "archive_L/run_public_v1/tapes.tsv")) as fh:
        rows = csv.reader(fh, delimiter="\t")
        next(rows)
        for r in rows:
            sched.setdefault((int(r[0]), int(r[1])), []).append(int(r[3]))
    with open(os.path.join(archive, "run_1x/decisions.tsv")) as fh:
        rows = list(csv.reader(fh, delimiter="\t"))
    header, saved = rows[0], {}
    for r in rows[1:]:
        saved.setdefault((int(r[0]), int(r[1])), []).append(r)
    ns, first_float = header.index("ns"), header.index("margin")
    realized = {}
    with open(os.path.join(archive, "episode_scores.tsv")) as fh:
        for r in csv.DictReader(fh, delimiter="\t"):
            if r["scale"] == "1":
                realized[(r["family"], int(r["layout"]))] = float(r["cost"])

    layouts = []
    for f, name in FAMILIES.items():
        for i in range(64):
            nblk = blocks(sched[(f, i)])
            cap = 8 if nblk <= 3 else 6
            d = os.path.join(out, "f%d_l%02d" % (f, i))
            subprocess.run([binary, str(f), str(i), str(cap), str(N_FRESH), threads, "0", "0", d],
                           check=True, stdout=subprocess.DEVNULL)
            with open(os.path.join(d, "summary.json")) as fh:
                s = json.load(fh)
            assert s["touched_blocks"] == nblk and s["split_law_regenerates_saved_tapes"] == 192
            # control harness against the archived 1x rows for this saved tape
            with open(os.path.join(d, "harness_control_decisions.tsv")) as fh:
                new = list(csv.reader(fh, delimiter="\t"))
            assert new[0] == header and len(new) == 9 and len(saved[(f, i)]) == 8
            int_bad, fmax = 0, 0.0
            for a, b in zip(saved[(f, i)], new[1:]):
                for c in range(len(header)):
                    if c == ns:
                        continue
                    if c < first_float:
                        int_bad += a[c] != b[c]
                    else:
                        fmax = max(fmax, abs(float(a[c]) - float(b[c])))
            # exact histogram of the fresh-tape control outcomes
            hist = {}
            with open(os.path.join(d, "episodes.tsv")) as fh:
                rows = csv.reader(fh, delimiter="\t")
                next(rows)
                for r in rows:
                    key = "%s,%s" % (r[1], r[2])
                    hist[key] = hist.get(key, 0) + 1
            n = sum(hist.values())
            vals = [((int(k.split(",")[0]) + int(k.split(",")[1])) / 80.0, c) for k, c in hist.items()]
            mean = sum(v * c for v, c in vals) / n
            var = sum(c * (v - mean) ** 2 for v, c in vals) / (n - 1)
            se = math.sqrt(var / n)
            assert n == N_FRESH and abs(mean - s["control_mean"]) < 1e-9 and abs(se - s["control_se"]) < 1e-9
            os.remove(os.path.join(d, "episodes.tsv"))
            layouts.append({
                "family": name, "family_id": f, "layout": i, "touched_blocks": nblk,
                "passive_cap": cap, "truncated": s["truncated"], "L": s["L"],
                "control_mean": mean, "control_se": se, "B_minus_L": mean - s["L"],
                "control_mean_paid_attempts": s["control_mean_paid_attempts"],
                "control_loss_spent_histogram": dict(sorted(hist.items())),
                "harness_integer_mismatches": int_bad, "harness_max_float_difference": fmax,
                "archived_realized_1x_cost": realized[(name, i)], "solve_seconds": s["solve_seconds"],
            })
            print(name, i, "blocks", nblk, "L %.6f B %.6f gap %.6f" % (s["L"], mean, mean - s["L"]), flush=True)

    fam = {}
    for f, name in FAMILIES.items():
        rows = [x for x in layouts if x["family_id"] == f]
        L = sum(x["L"] for x in rows) / 64
        Bm = sum(x["control_mean"] for x in rows) / 64
        se = math.sqrt(sum(x["control_se"] ** 2 for x in rows)) / 64
        fam[name] = {
            "layouts": len(rows), "L_family": L, "B_family": Bm, "B_se": se,
            "U_family": Bm + Z * se, "B_minus_L": Bm - L, "U_minus_L": Bm + Z * se - L,
            "headroom_excluded_at_0.05": Bm + Z * se - L <= 0.05,
            "layouts_with_gap_above_0.05": sum(x["B_minus_L"] > 0.05 for x in rows),
            "largest_layout_gap": max(x["B_minus_L"] for x in rows),
            "truncated_layouts": sum(bool(x["truncated"]) for x in rows),
            "harness_integer_mismatches": sum(x["harness_integer_mismatches"] for x in rows),
            "harness_max_float_difference": max(x["harness_max_float_difference"] for x in rows),
            "archived_realized_1x_mean": sum(x["archived_realized_1x_cost"] for x in rows) / 64,
        }
    with open(os.path.join(out, "roster.json"), "w") as fh:
        json.dump({"n_fresh_per_layout": N_FRESH, "layouts": layouts}, fh, indent=1)
    with open(os.path.join(out, "family_summary.json"), "w") as fh:
        json.dump(fam, fh, indent=1)
    print(json.dumps(fam, indent=1))


if __name__ == "__main__":
    main()
