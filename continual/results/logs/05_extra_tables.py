"""Read-only extra tables from results/dev JSONs: spread, compute used, floor looseness.
Usage: python extra_tables.py <results/dev dir>"""
import glob
import json
import math
import os
import sys
from collections import defaultdict

root = sys.argv[1]
ORDER = ["finetune", "joint", "cumulative", "er", "ewc", "si", "lwf", "cbr"]
T95 = {1: 12.71, 2: 4.30, 3: 3.18, 4: 2.78}


def ms(xs):
    n = len(xs)
    m = sum(xs) / n
    sd = math.sqrt(sum((x - m) ** 2 for x in xs) / (n - 1)) if n > 1 else float("nan")
    return m, sd


for bench in ["split", "permuted"]:
    recs = [json.load(open(p)) for p in sorted(glob.glob(os.path.join(root, bench, "*.json")))]
    if not recs:
        continue
    g = defaultdict(list)
    for r in recs:
        g[(r["arm"], r["memory"])].append(r)
    print(f"\n## {bench}: accuracy, spread, compute\n")
    print("| arm | M | seeds | ACC mean | sd | min | max | 95% half-width | units used / budget | used % | wall s/run | bytes |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|")
    keys = sorted(g, key=lambda k: (ORDER.index(k[0]), k[1]))
    for arm, M in keys:
        rs = sorted(g[(arm, M)], key=lambda r: r["seed"])
        ok = [r for r in rs if "acc" in r]
        if not ok:
            print(f"| {arm} | {M} | {len(rs)} | infeasible: {rs[0]['infeasible']} | | | | | | | | |")
            continue
        acc = [r["acc"] for r in ok]
        m, sd = ms(acc)
        hw = T95.get(len(acc) - 1, float("nan")) * sd / math.sqrt(len(acc)) if len(acc) > 1 else float("nan")
        used = [sum(r["units_used_per_task"]) for r in ok]
        bud = sum(ok[0]["budget_units_per_task"])
        um = sum(used) / len(used)
        wall = sum(r["wall_seconds"] for r in ok) / len(ok)
        note = "" if len(ok) == len(rs) else f" ({len(rs) - len(ok)} infeasible)"
        print(f"| {arm} | {M} | {len(ok)}{note} | {m:.4f} | {sd:.4f} | {min(acc):.4f} | {max(acc):.4f} | {hw:.4f} | "
              f"{um:,.0f} / {bud:,} | {100 * um / bud:.2f} | {wall:.1f} | {ok[0]['memory_bytes']} |")

    print(f"\n### {bench}: cbr vs er at matched M (paired by seed, cbr minus er)\n")
    print("| M | seeds | cbr ACC | er ACC | cbr - er mean | sd | min | max | seeds cbr > er |")
    print("|---|---|---|---|---|---|---|---|---|")
    for M in sorted({m for a, m in g if a == "cbr"}):
        er = {r["seed"]: r["acc"] for r in g.get(("er", M), []) if "acc" in r}
        cb = {r["seed"]: r["acc"] for r in g.get(("cbr", M), []) if "acc" in r}
        common = sorted(set(er) & set(cb))
        if not common:
            print(f"| {M} | 0 | | | | | | | |")
            continue
        d = [cb[s] - er[s] for s in common]
        m, sd = ms(d)
        print(f"| {M} | {len(common)} | {sum(cb[s] for s in common)/len(common):.4f} | {sum(er[s] for s in common)/len(common):.4f} | "
              f"{m:+.4f} | {sd:.4f} | {min(d):+.4f} | {max(d):+.4f} | {sum(x > 0 for x in d)}/{len(d)} |")

    print(f"\n### {bench}: cbr certified floor vs measured test accuracy\n")
    print("floor_j = lower bound set when task j finished; the certificate promises accuracy >= floor_j - eps afterwards. "
          "'acc at finish' = test accuracy on task j right after task j; 'min later acc' = lowest test accuracy on task j from then to the end. "
          "Averages are over all (seed, task) pairs.\n")
    print("| M | audit/task | Hoeffding slack sqrt(ln(1/delta_each)/2n) | mean floor | min floor | max floor | floors <= 0 | mean acc at finish | mean (acc at finish - floor) | mean min later acc | mean (min later acc - (floor - eps)) | min margin | violations | gate queries | reject rate | reverts/run | gate exhausted runs |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|")
    for M in sorted({m for a, m in g if a == "cbr"}):
        ok = [r for r in g[("cbr", M)] if "acc" in r]
        if not ok:
            print(f"| {M} | infeasible | | | | | | | | | | | | | | | |")
            continue
        fl, a0, gap0, mla, marg = [], [], [], [], []
        for r in ok:
            R = r["R"]
            T = len(R)
            ex = r["arm_extra"]
            for k, f in ex["floors"].items():
                j = int(k)
                later = min(R[t][j] for t in range(j, T))
                fl.append(f)
                a0.append(R[j][j])
                gap0.append(R[j][j] - f)
                mla.append(later)
                marg.append(later - (f - ex["eps"]))
        ex0 = ok[0]["arm_extra"]
        n = ex0["audit_per_task"]
        slack = math.sqrt(math.log(1 / ex0["delta_each"]) / (2 * n))
        q = sum(r["arm_extra"]["gate_queries"] for r in ok)
        rej = sum(r["arm_extra"]["gate_rejects"] for r in ok)
        rev = sum(r["arm_extra"]["reverts"] for r in ok) / len(ok)
        exh = sum(bool(r["arm_extra"]["gate_exhausted"]) for r in ok)
        mean = lambda xs: sum(xs) / len(xs)
        print(f"| {M} | {n} | {slack:.3f} | {mean(fl):.3f} | {min(fl):.3f} | {max(fl):.3f} | {sum(f <= 0 for f in fl)}/{len(fl)} | "
              f"{mean(a0):.3f} | {mean(gap0):.3f} | {mean(mla):.3f} | {mean(marg):.3f} | {min(marg):+.3f} | {sum(x < 0 for x in marg)} | "
              f"{q} | {rej / max(1, q):.3f} | {rev:.1f} | {exh}/{len(ok)} |")

    # G1 feasibility: does cumulative keep every old task within 2pp of its best?
    cu = [r for r in g.get(("cumulative", 0), []) if "acc" in r]
    if cu:
        mf = [r["max_forgetting"] for r in cu]
        print(f"\n### {bench}: G1 feasibility (cumulative max forgetting per seed, threshold 0.02)\n")
        print(", ".join(f"s{r['seed']}={r['max_forgetting']:.4f}" for r in sorted(cu, key=lambda r: r['seed'])),
              f"-> {sum(x <= 0.02 for x in mf)}/{len(mf)} seeds within 0.02")
