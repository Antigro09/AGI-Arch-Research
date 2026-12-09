"""Independent check of the round-4 held-out records. Standard library only; imports no
repository code. Run from the repository root, with the lock commit's full hash:

  python -I continual/results/round4/logs/20_check_heldout.py <lock commit>

It checks every record's provenance (seed, benchmark, run folder, git revision, code hash,
declaration and addendum hashes, lock-file hash, budget, disjointness), then recomputes F1,
the margins and the validity counts with its own Clopper-Pearson floor, and compares them
with heldout/summary_heldout.json. It reads files and changes none. The seed-wise figures
it prints are descriptive: the locked rule compares the two means and nothing else.
Output: 20_check_heldout.txt."""
import hashlib
import json
import math
import os
import statistics as st
import sys

ROOT = "continual/results/round4/heldout"
SEEDS = list(range(100, 120))
LOCK_COMMIT = sys.argv[1]
CODE = "b61c07fd354556cedac07f7701269bfef8c9ca7a83cdea4d33a1cbd64d8393ce"
DECL = hashlib.sha256(open("continual/results/round4/DECLARATION.md", "rb").read()).hexdigest()
ADD = hashlib.sha256(open("continual/results/round4/DECLARATION_ADDENDUM_1.md", "rb").read()).hexdigest()
LOCK = hashlib.sha256(open("continual/PREREG_R4.md", "rb").read()).hexdigest()
FOLDERS = {
    "split": {"frozen": "runs/b1_a600_r99_charged", "a": "baseline_r3/a200", "control": "control/b1_r99"},
    "permuted": {"frozen": "runs/b1_a600_r99_charged", "a": "baseline_r3/a100", "control": "control/b1_r99"},
    "split_cifar10": {"frozen": "runs/b1_a600_r385_charged", "a": "runs/u8_a200_r3073", "control": "control/b1_r385"},
}


def log_tail(k, n, p):
    """log P(X >= k) for X ~ Binomial(n, p), by log-sum-exp."""
    if p <= 0.0:
        return 0.0 if k == 0 else -math.inf
    if p >= 1.0:
        return 0.0
    terms = [math.lgamma(n + 1) - math.lgamma(i + 1) - math.lgamma(n - i + 1) + i * math.log(p) + (n - i) * math.log1p(-p)
             for i in range(k, n + 1)]
    m = max(terms)
    return m + math.log(sum(math.exp(t - m) for t in terms))


def cp_lower(k, n, delta):
    """One-sided Clopper-Pearson lower bound: the p at which P(X >= k) = delta."""
    if k == 0:
        return 0.0
    lo, hi = 0.0, k / n
    for _ in range(200):
        mid = (lo + hi) / 2
        if log_tail(k, n, mid) > math.log(delta):
            hi = mid
        else:
            lo = mid
    return lo


def popcount(hex_string, n):
    raw = bytes.fromhex(hex_string)
    assert len(raw) == (n + 7) // 8
    bits = "".join(f"{b:08b}" for b in raw)
    assert "1" not in bits[n:], "padding bits set"
    return bits[:n].count("1")


problems, n_records = [], 0
revs, files = set(), 0
res = {}
for b, arms in FOLDERS.items():
    res[b] = {}
    for arm, what in arms.items():
        d = os.path.join(ROOT, what, b)
        names = sorted(os.listdir(d))
        if names != sorted(f"s{s}.json" for s in SEEDS):
            problems.append(f"{what}/{b}: files are {names}")
        rows = []
        for s in SEEDS:
            r = json.load(open(os.path.join(d, f"s{s}.json")))
            n_records += 1
            tag = f"{what}/{b} seed {s}"
            for key, want in (("seed", s), ("heldout", True), ("benchmark", b), ("what", what), ("git_rev", LOCK_COMMIT),
                              ("code_sha256", CODE), ("declaration_sha256", DECL), ("addendum_sha256", ADD),
                              ("prereg_sha256", LOCK), ("over_budget", False), ("memory", 2000)):
                if r.get(key) != want:
                    problems.append(f"{tag}: {key} is {r.get(key)!r}")
            if "error" in r or "disjointness_violation" in r:
                problems.append(f"{tag}: error or violation record")
            revs.add(r.get("git_rev"))
            T = len(r["R"])
            old = list(range(T - 1))
            test = [r["R"][-1][j] for j in old]
            row = {"acc": r["acc"], "wall": r["wall_seconds"], "test_old": st.mean(test)}
            if arm != "control":
                dj = r["arm_extra"]["disjointness"]
                if dj["violations"] != 0:
                    problems.append(f"{tag}: disjointness violations {dj['violations']}")
                n_floors = T * (T + 1) // 2
                if r["arm_extra"]["bounds_declared"] != n_floors or r["arm_extra"]["bounds_used"] != n_floors:
                    problems.append(f"{tag}: bounds declared/used {r['arm_extra']['bounds_declared']}/{r['arm_extra']['bounds_used']}")
                if what.startswith("baseline_r3"):  # round-3 arm: its own stored floors
                    fin = r["floors"][-1]["tasks"]
                    floors = [fin[str(j)]["floor"] for j in old]
                    a = r["arm_extra"]["audit_per_task"]
                    mine = [max(cp_lower(fin[str(j)]["correct"], a, 0.05 / n_floors),
                                max(0.0, fin[str(j)]["correct"] / a - math.sqrt(math.log(n_floors / 0.05) / (2 * a)))) for j in old]
                    row["stored_vs_recomputed"] = max(abs(x - y) for x, y in zip(floors, mine))
                    if any(abs(fin[str(j)]["test_acc"] - test[j]) > 1e-12 for j in old):
                        problems.append(f"{tag}: stored test accuracy differs from R")
                else:  # round-4 arm: Clopper-Pearson on the final system's audit outcomes
                    last = r["arm_extra"]["audit_outcomes"][-1]
                    assert last["after_task"] == T - 1 and sorted(int(j) for j in last["outcomes"]) == list(range(T))
                    n = last["n"]
                    ks = [popcount(last["outcomes"][str(j)], n) for j in old]
                    if ks != [r["arm_extra"]["audit_counts"][-1]["correct"][str(j)] for j in old]:
                        problems.append(f"{tag}: outcome bits and counts disagree")
                    if n != r["arm_extra"]["audit_per_task"]:
                        problems.append(f"{tag}: n is {n}")
                    floors = [cp_lower(k, n, 0.05 / n_floors) for k in ks]
                row["F1"] = st.mean(floors)
                row["bad"] = sum(f > t for f, t in zip(floors, test))
            else:
                if any(k in r.get("arm_extra", {}) for k in ("audit_outcomes", "audit_counts")):
                    problems.append(f"{tag}: the control has audit data")
            rows.append(row)
        res[b][arm] = rows

print(f"records read: {n_records}; git revisions in them: {sorted(revs)}")
print(f"lock file sha256: {LOCK}")
print(f"problems: {len(problems)}")
for p in problems:
    print("  ", p)

summ = json.load(open(os.path.join(ROOT, "summary_heldout.json")))
print()
worst = 0.0
for b in FOLDERS:
    fr, a, c = res[b]["frozen"], res[b]["a"], res[b]["control"]
    f1v, f1a = st.mean(x["F1"] for x in fr), st.mean(x["F1"] for x in a)
    margin = 100 * (f1v - f1a)
    d = [100 * (x["F1"] - y["F1"]) for x, y in zip(fr, a)]
    se = st.stdev(d) / math.sqrt(len(d))
    bad_v = sum(x["bad"] > 0 for x in fr)
    bad_a = sum(x["bad"] > 0 for x in a)
    s = summ["benchmarks"][b]
    diffs = [abs(f1v - s["frozen"]["F1"]), abs(f1a - s["a_claim1"]["F1"]), abs(margin - summ["rule1"]["margins"][b]["over_a"]),
             abs(st.mean(x["acc"] for x in fr) - s["frozen"]["acc"]), abs(st.mean(x["test_old"] for x in fr) - s["frozen"]["test_old"]),
             abs(st.mean(x["acc"] for x in c) - s["control"]["acc"]), abs(st.mean(x["wall"] for x in fr) - s["frozen"]["wall"])]
    worst = max(worst, *diffs)
    assert bad_v == s["frozen"]["runs_with_floor_above_test"] == summ["rule1"]["bad_runs"][b], (b, bad_v)
    assert bad_a == s["a_claim1"]["runs_with_floor_above_test"], (b, bad_a)
    print(f"{b}: F1 variant {100 * f1v:.4f}, F1 baseline (a) {100 * f1a:.4f}, margin {margin:+.6f} "
          f"(seed-wise: min {min(d):+.2f}, max {max(d):+.2f}, SE {se:.3f}, seeds with margin >= 3.0: {sum(x >= 3.0 for x in d)} of {len(d)}); "
          f"runs with a floor above test: variant {bad_v}, baseline (a) {bad_a}; margin >= 3.0: {margin >= 3.0}; valid: {bad_v <= 3}")
    if "stored_vs_recomputed" in a[0]:
        print(f"   baseline (a) stored floors vs my recomputation, largest difference: {max(x['stored_vs_recomputed'] for x in a):.2e}")
    print(f"   wall seconds per run, mean: variant {st.mean(x['wall'] for x in fr):.1f}, baseline (a) {st.mean(x['wall'] for x in a):.1f}, "
          f"control {st.mean(x['wall'] for x in c):.1f}; total {sum(x['wall'] for arm in (fr, a, c) for x in arm):.0f}")
print(f"\nlargest difference between my recomputation and summary_heldout.json: {worst:.2e}")
holds = all(100 * (st.mean(x["F1"] for x in res[b]["frozen"]) - st.mean(x["F1"] for x in res[b]["a"])) >= 3.0
            and sum(x["bad"] > 0 for x in res[b]["frozen"]) <= 3 for b in ("split", "permuted"))
print(f"claim 1 by my recomputation: {'holds' if holds else 'does not hold'}; summary says holds = {summ['rule1']['holds']}, "
      f"complete = {summ['complete']}, provenance = {summ['provenance']}, missing = {summ['missing']}")
