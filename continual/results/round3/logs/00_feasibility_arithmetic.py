"""Arithmetic for the round-3 declaration. Not a run: it evaluates the unchanged
clopper_pearson_lb from continual/gate.py on hypothetical counts, and reads round-1
replay results that are already committed. Usage: python feasibility_arithmetic.py <continual dir>"""
import glob, json, math, os, sys

sys.path.insert(0, sys.argv[1])
from gate import clopper_pearson_lb  # unchanged round-1 code

SIZES = [10, 25, 50, 100, 200, 500]
BENCH = {"split": 5, "permuted": 10}


def binom_pmf(n, p):
    return [math.exp(math.lgamma(n + 1) - math.lgamma(k + 1) - math.lgamma(n - k + 1)
                     + (k * math.log(p) if k else 0.0) + ((n - k) * math.log1p(-p) if n - k else 0.0))
            for k in range(n + 1)]


def expected_gap(n, p, d, lb_cache):
    pm = binom_pmf(n, p)
    return sum(w * (p - lb_cache[k]) for k, w in enumerate(pm))


for bench, T in BENCH.items():
    N = T * (T + 1) // 2
    readings = {"joint-all (primary)": 0.05 / N, "joint-final": 0.05 / T, "per-floor": 0.05}
    print(f"\n## {bench}: T={T}, bounds per run N={N}")
    for name, d in readings.items():
        print(f"\n{name}: delta_each = {d:.6g}")
        print("| n | floor if all correct | E[gap] p=0.85 | p=0.90 | p=0.95 | p=0.98 | smallest p with E[gap] <= 5 points |")
        print("|---|---|---|---|---|---|---|")
        for n in SIZES:
            lb = [clopper_pearson_lb(k, n, d) for k in range(n + 1)]
            row = [f"{100*lb[n]:.1f}"]
            for p in (0.85, 0.90, 0.95, 0.98):
                row.append(f"{100*expected_gap(n, p, d, lb):.1f}")
            need = None
            for i in range(500, 1000):
                p = i / 1000
                if expected_gap(n, p, d, lb) <= 0.05:
                    need = p
                    break
            row.append("none below 100%" if need is None else f"{100*need:.1f}%")
            print(f"| {n} | " + " | ".join(row) + " |")

print("\n## Round-1 replay (er), committed runs: final test accuracy on old tasks (all but the last), mean over seeds 0-4")
root = os.path.join(sys.argv[1], "results", "dev")
for bench, T in BENCH.items():
    for M in (200, 500, 2000):
        vals, accs = [], []
        for s in range(5):
            r = json.load(open(os.path.join(root, bench, f"er_M{M}_s{s}.json")))
            vals.append(sum(r["R"][-1][:T - 1]) / (T - 1))
            accs.append(r["acc"])
        print(f"{bench:9s} M={M:<5d} old-task acc {100*sum(vals)/5:.2f}  (min seed {100*min(vals):.2f}, max {100*max(vals):.2f});  acc all tasks {100*sum(accs)/5:.2f}")
