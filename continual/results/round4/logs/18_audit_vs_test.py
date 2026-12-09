"""Do the audit examples and the test set come from one distribution?

Asked for by the owner before locking (LOG.md, note N16), because in one dev run on Split
CIFAR-10 the claim-2 bound is above the measured old-task test accuracy. Written and
committed before it was run. Dev data only: it runs no benchmark seed and writes no result
file of a run.

Background. A floor is a statement about the distribution the audit examples are drawn from.
Audit examples come from the "pool": 10% of each task's training images, held back by
data.py with one fixed seed and never trained on. Test accuracy is measured on the benchmark's
test file. If the two differ in distribution, a correct floor can be above test accuracy.
The pool and the test set are the same in every run; only which 600 pool rows are audited
changes with the run seed.

Four parts.
A. The run in question, from its committed result file.
B. From the committed dev result files, no new run: the final model's accuracy on its audit
   examples against its accuracy on the test sets, for every audited dev run of the frozen
   variant and of baseline (a). z is the difference over its binomial standard error.
C. A reference model, to measure the same gap with more examples: the harness's MLP trained
   on all training rows of all tasks at once (Adam, rate 0.001, batch 128, 2 epochs, the
   harness's settings), then its accuracy on ALL pool rows against the test rows. Five
   repetitions with script seeds 0 to 4, on raw inputs and on 1-bit inputs.
D. A classifier two-sample test that needs no task model: an MLP is trained to tell pool rows
   from test rows (equal numbers per class from each side, half to fit, half to evaluate).
   Accuracy near 50% on the evaluation half means it cannot tell them apart. Five
   repetitions, raw and 1-bit inputs.

Reading rule, fixed here before the run. A difference between pool and test is called
"detected" on a benchmark if, for either input form, the mean gap of part C is more than 3.09
standard errors from zero, or the mean accuracy of part D is more than 3.09 standard errors
above 50% (standard error of one repetition; one-sided 99.9%). Otherwise "not detected",
which is not proof of no difference: the smallest gap each part could detect is printed.

Run from the repo root:  python -I continual/results/round4/logs/18_audit_vs_test.py
Output: logs/18_audit_vs_test.txt (printed) and logs/18_audit_vs_test.json.
"""
import glob
import json
import math
import os
import sys

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.dirname(HERE)
CONTINUAL = os.path.dirname(os.path.dirname(ROOT4))
sys.path.insert(0, CONTINUAL)

import bounds_round4 as B  # noqa: E402
import run_round4  # noqa: E402
from arms import make_model  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402

DATA = os.path.join(CONTINUAL, "data")
ROOT3 = os.path.join(CONTINUAL, "results", "round3")
NAMES = {"split": "Split-MNIST", "permuted": "Permuted-MNIST", "split_cifar10": "Split CIFAR-10"}
SEEDS = [0, 1, 2, 3, 4]
REPS = [0, 1, 2, 3, 4]  # seeds of this script's own models; unrelated to benchmark seeds
Z999 = 3.09


def p(x):
    return f"{100 * x:.2f}"


def final_counts(rec):
    ex = rec["arm_extra"]
    last = ex["audit_counts"][-1]["correct"]
    return [int(last[str(j)]) for j in range(len(rec["R"]))], int(ex["audit_per_task"])


def run_dirs():
    """Audited dev runs: the frozen variant of addendum 1 and baseline (a) at the audit sizes
    in use. Round-3 files for baseline (a) on the MNIST benchmarks."""
    out = []
    for b, run in (("split", "b1_a600_r99_charged"), ("permuted", "b1_a600_r99_charged"), ("split_cifar10", "b1_a600_r385_charged")):
        out.append((b, "frozen variant (attempt 6), 600 audit examples per task", os.path.join(ROOT4, "runs", run, b)))
    for a in (50, 100, 200):
        out.append(("split_cifar10", f"baseline (a) recipe, {a} audit examples per task", os.path.join(ROOT4, "runs", f"u8_a{a}_r3073", "split_cifar10")))
    for b, sizes in (("split", (200, 50)), ("permuted", (100, 50))):
        for a in sizes:
            out.append((b, f"baseline (a), {a} audit examples per task (timing rerun, equal to the round-3 file)",
                        os.path.join(ROOT4, "timing_addendum", "baseline_r3", f"a{a}", b)))
    return out


def part_a(w):
    f = os.path.join(ROOT4, "runs", "b1_a600_r385_charged", "split_cifar10", "s4.json")
    rec = json.load(open(f))
    ks, n = final_counts(rec)
    T = len(ks)
    test = rec["R"][-1]
    old = range(T - 1)
    f2 = B.avg_pooled_cp([np.r_[np.ones(ks[j]), np.zeros(n - ks[j])] for j in old])
    pa, pt = sum(ks[j] for j in old) / (n * (T - 1)), float(np.mean([test[j] for j in old]))
    w("## A. The run in question: Split CIFAR-10, frozen variant, dev seed 4\n")
    w("| Task | Audit: correct of 600 | Audit accuracy | Test accuracy (2,000 test images) | Audit minus test | Claim-1 floor | Floor above test accuracy |")
    w("|---|---|---|---|---|---|---|")
    for j in old:
        fl = clopper_pearson_lb(ks[j], n, B.delta_each(T))
        w(f"| {j + 1} | {ks[j]} | {p(ks[j] / n)} | {p(test[j])} | {100 * (ks[j] / n - test[j]):+.2f} | {p(fl)} | {'yes' if fl > test[j] else 'no'} |")
    se = math.sqrt(sum((ks[j] / n) * (1 - ks[j] / n) / n + test[j] * (1 - test[j]) / 2000 for j in old)) / (T - 1)
    w("")
    w(f"- Old tasks together: audit accuracy {p(pa)} ({sum(ks[j] for j in old)} of {n * (T - 1)}), test accuracy {p(pt)} ({2000 * (T - 1):,} test images).")
    w(f"  Audit minus test: {100 * (pa - pt):+.2f} points, {(pa - pt) / se:+.2f} standard errors of that difference.")
    w(f"- Claim-2 bound (F2): {100 * f2:.4f}. Measured old-task test accuracy: {100 * pt:.4f}. The bound is above it by {100 * (f2 - pt):.4f} points.")
    w("")
    return {"audit_correct": ks, "test": test, "f2": f2, "audit_old": pa, "test_old": pt, "z": (pa - pt) / se}


def part_b(w, test_sizes):
    w("## B. Audit accuracy against test accuracy of the final model, all audited dev runs\n")
    w("All tasks of a run, at the end of the run. Positive means the audit examples were easier than the test set.")
    w("z is the difference over its binomial standard error. The runs of one benchmark share one pool and one test set.\n")
    w("| Benchmark | Arm | Audit minus test per seed, points | Mean | z per seed | Runs with z above 1.645 |")
    w("|---|---|---|---|---|---|")
    out = []
    for b, label, folder in run_dirs():
        diffs, zs = [], []
        for s in SEEDS:
            f = os.path.join(folder, f"s{s}.json")
            if not os.path.exists(f):
                continue
            rec = json.load(open(f))
            ks, n = final_counts(rec)
            test = rec["R"][-1]
            T = len(ks)
            pa = [k / n for k in ks]
            d = float(np.mean(pa) - np.mean(test))
            se = math.sqrt(sum(a * (1 - a) / n + t * (1 - t) / test_sizes[b][j] for j, (a, t) in enumerate(zip(pa, test)))) / T
            diffs.append(d)
            zs.append(d / se if se > 0 else 0.0)
        if not diffs:
            continue
        w(f"| {NAMES[b]} | {label} | " + ", ".join(f"{100 * d:+.2f}" for d in diffs) + f" | {100 * np.mean(diffs):+.2f} | "
          + ", ".join(f"{z:+.2f}" for z in zs) + f" | {sum(z > 1.645 for z in zs)} of {len(zs)} |")
        out.append({"benchmark": b, "arm": label, "diff": diffs, "z": zs})
    w("")
    return out


def fit(x, y, n_out, seed, epochs, dim):
    torch.manual_seed(seed)
    model = make_model() if (dim == 784 and n_out == 10) else torch.nn.Sequential(
        torch.nn.Linear(dim, 400), torch.nn.ReLU(), torch.nn.Linear(400, 400), torch.nn.ReLU(), torch.nn.Linear(400, n_out))
    opt = torch.optim.Adam(model.parameters(), lr=1e-3)
    g = torch.Generator().manual_seed(seed)
    for _ in range(epochs):
        order = torch.randperm(len(y), generator=g)
        for i in range(0, len(y), 128):
            idx = order[i:i + 128]
            opt.zero_grad()
            torch.nn.functional.cross_entropy(model(x[idx]), y[idx]).backward()
            opt.step()
    return model


def acc(model, x, y):
    with torch.no_grad():
        return float((torch.cat([model(x[i:i + 4096]).argmax(1) for i in range(0, len(y), 4096)]) == y).float().mean())


def forms(x_uint8):
    x = torch.from_numpy(np.ascontiguousarray(x_uint8))
    return {"raw 8-bit": x.float() / 255.0, "1-bit": (x >= 128).float()}


def part_cd(w, tasks_by_benchmark):
    res = {}
    for b, tasks in tasks_by_benchmark.items():
        if b == "permuted":  # same source images as Split-MNIST; an MLP does not care about a fixed pixel order
            tasks = tasks[:1]
        xtr = np.concatenate([t.x_train for t in tasks]); ytr = np.concatenate([t.y_train for t in tasks])
        xp = np.concatenate([t.x_pool for t in tasks]); yp = np.concatenate([t.y_pool for t in tasks])
        xt = np.concatenate([t.x_test for t in tasks]); yt = np.concatenate([t.y_test for t in tasks])
        dim = xtr.shape[1]
        res[b] = {"train_rows": len(ytr), "pool_rows": len(yp), "test_rows": len(yt), "C": {}, "D": {}}
        ftr, fp, ft = forms(xtr), forms(xp), forms(xt)
        ytr_t, yp_t, yt_t = (torch.from_numpy(v).long() for v in (ytr, yp, yt))
        for form in ftr:
            gaps, ap, at = [], [], []
            for r in REPS:
                m = fit(ftr[form], ytr_t, 10, r, 2, dim)
                a_pool, a_test = acc(m, fp[form], yp_t), acc(m, ft[form], yt_t)
                gaps.append(a_pool - a_test); ap.append(a_pool); at.append(a_test)
            a, t = float(np.mean(ap)), float(np.mean(at))
            se = math.sqrt(a * (1 - a) / len(yp) + t * (1 - t) / len(yt))
            res[b]["C"][form] = {"pool_acc": ap, "test_acc": at, "gap": gaps, "mean_gap": float(np.mean(gaps)), "se_one_rep": se,
                                 "z": float(np.mean(gaps)) / se, "smallest_detectable_gap": Z999 * se}
        # D: pool against test, equal numbers per class from each side
        for form in ftr:
            accs, n_eval = [], 0
            for r in REPS:
                rng = np.random.default_rng(1000 + r)
                rows_p, rows_t = [], []
                for c in np.unique(yp):
                    ip, it = np.flatnonzero(yp == c), np.flatnonzero(yt == c)
                    m_c = min(len(ip), len(it))
                    rows_p.append(rng.choice(ip, m_c, replace=False)); rows_t.append(rng.choice(it, m_c, replace=False))
                rows_p, rows_t = np.concatenate(rows_p), np.concatenate(rows_t)
                x = torch.cat([fp[form][rows_p], ft[form][rows_t]])
                d = torch.cat([torch.zeros(len(rows_p)), torch.ones(len(rows_t))]).long()
                order = torch.from_numpy(rng.permutation(len(d)))
                half = len(d) // 2
                m = fit(x[order[:half]], d[order[:half]], 2, r, 10, dim)
                accs.append(acc(m, x[order[half:]], d[order[half:]])); n_eval = len(d) - half
            se = math.sqrt(0.25 / n_eval)
            res[b]["D"][form] = {"accuracy": accs, "mean": float(np.mean(accs)), "n_eval": n_eval, "se_one_rep": se,
                                 "z": (float(np.mean(accs)) - 0.5) / se, "smallest_detectable_accuracy": 0.5 + Z999 * se}
        res[b]["detected"] = bool(any(abs(v["z"]) > Z999 for v in res[b]["C"].values()) or any(v["z"] > Z999 for v in res[b]["D"].values()))

    w("## C. A reference model's accuracy on all pool rows against the test rows\n")
    w("The harness's MLP trained on all training rows of all tasks at once, 2 epochs. Five repetitions. Positive gap: the pool is easier.\n")
    w("| Benchmark | Inputs | Pool rows | Test rows | Accuracy on the pool | Accuracy on the test set | Gap, points (per repetition) | Mean gap | Standard error | z | Smallest gap this could detect |")
    w("|---|---|---|---|---|---|---|---|---|---|---|")
    for b, r in res.items():
        for form, v in r["C"].items():
            w(f"| {NAMES[b]}{' (task 1 only)' if b == 'permuted' else ''} | {form} | {r['pool_rows']:,} | {r['test_rows']:,} | {p(np.mean(v['pool_acc']))} | {p(np.mean(v['test_acc']))} | "
              + ", ".join(f"{100 * g:+.2f}" for g in v["gap"]) + f" | {100 * v['mean_gap']:+.2f} | {100 * v['se_one_rep']:.2f} | {v['z']:+.2f} | {100 * v['smallest_detectable_gap']:.2f} |")
    w("")
    w("## D. Can a classifier tell pool rows from test rows?\n")
    w("An MLP trained to tell them apart, equal numbers per class from each side, evaluated on rows it was not fitted on. 50% is chance.\n")
    w("| Benchmark | Inputs | Rows evaluated | Accuracy per repetition | Mean | Standard error | z above 50% | Smallest accuracy this could detect |")
    w("|---|---|---|---|---|---|---|---|")
    for b, r in res.items():
        for form, v in r["D"].items():
            w(f"| {NAMES[b]}{' (task 1 only)' if b == 'permuted' else ''} | {form} | {v['n_eval']:,} | " + ", ".join(p(a) for a in v["accuracy"])
              + f" | {p(v['mean'])} | {100 * v['se_one_rep']:.2f} | {v['z']:+.2f} | {p(v['smallest_detectable_accuracy'])} |")
    w("")
    w("## Reading, by the rule fixed before the run\n")
    for b, r in res.items():
        w(f"- {NAMES[b]}: a difference between the pool and the test set is **{'DETECTED' if r['detected'] else 'not detected'}**.")
    w("")
    return res


def main():
    global REPS
    smoke = "--smoke" in sys.argv  # one repetition with another seed, to try the code; writes nothing
    if smoke:
        REPS = [99]
    torch.set_num_threads(8)
    lines = []
    w = lines.append
    w("# Audit examples against the test set (logs/18_audit_vs_test.py)\n")
    tasks_by_benchmark, test_sizes = {}, {}
    for b in NAMES:
        tasks = run_round4.load_tasks(b, DATA, with_indices=False)
        tasks = tasks[0] if isinstance(tasks, tuple) else tasks
        tasks_by_benchmark[b] = tasks
        test_sizes[b] = [len(t.y_test) for t in tasks]
    w("Rows per task (training / pool / test): " + "; ".join(
        f"{NAMES[b]} " + ", ".join(f"{len(t.y_train):,}/{len(t.y_pool):,}/{len(t.y_test):,}" for t in ts[: (1 if b == 'permuted' else len(ts))])
        + (" for each of 10 tasks" if b == "permuted" else "") for b, ts in tasks_by_benchmark.items()) + ".\n")
    res = {"A": part_a(w)}
    res["B"] = part_b(w, test_sizes)
    res["CD"] = part_cd(w, tasks_by_benchmark)
    print("\n".join(lines))
    if not smoke:
        with open(os.path.join(HERE, "18_audit_vs_test.json"), "w") as fh:
            json.dump(res, fh, indent=1)


if __name__ == "__main__":
    main()
