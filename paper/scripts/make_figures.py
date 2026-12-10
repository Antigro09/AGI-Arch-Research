"""Build every table, figure and number used in paper/ from committed result files only.

Run from the repository root:

    python paper/scripts/make_figures.py

Needs numpy and matplotlib. It does not train anything and does not need torch: the one
function it needs from continual/arms_round4.py (unpack_outcomes, pure numpy) is loaded from
that file's source, so the scoring is the project's own scoring code, unchanged.

Sources (all committed on the PR 2 branch):
  continual/results/round4/heldout/**            round-4 held-out records, seeds 100-119
  continual/results/round4/heldout/summary_heldout.json   the committed scoring output
  continual/results/round3/summary_round3.json    round-3 cost curve (dev seeds 0-4)
  continual/results/round2/audit_gap/**           round-2 audit diagnostic (dev seeds 0-4)

Outputs, all under paper/generated/:
  numbers.json        every number with its source
  numbers.tex         the same numbers as LaTeX macros (\\NumXxx)
  tab_heldout.tex     Table 1
  tab_cost.tex        Table 2
  tab_round3.tex      Table 3
  fig_*.pdf and fig_*.png (300 dpi, for the Word version)

The script stops with an error if its recomputation of the held-out means differs from the
committed summary_heldout.json, so a number in the paper cannot drift from the scored result.
"""
from __future__ import annotations

import ast
import glob
import json
import os
import sys
import types

import numpy as np

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
CONT = os.path.join(ROOT, "continual")
RES = os.path.join(CONT, "results")
OUT = os.path.join(ROOT, "paper", "generated")
HELD = os.path.join(RES, "round4", "heldout")
LABEL = {"split": "Split-MNIST", "permuted": "Permuted-MNIST", "split_cifar10": "Split CIFAR-10"}
ORDER = ["split", "permuted", "split_cifar10"]


# --- load the project's scoring code without torch ---------------------------------------
def _load_scoring():
    sys.path.insert(0, CONT)
    try:
        import arms_round4  # noqa: F401  (works where torch is installed)
    except ModuleNotFoundError as e:
        if e.name != "torch":
            raise
        src = open(os.path.join(CONT, "arms_round4.py")).read()
        fn = next(n for n in ast.parse(src).body
                  if isinstance(n, ast.FunctionDef) and n.name == "unpack_outcomes")
        mod = types.ModuleType("arms_round4")
        mod.np = np
        exec(compile(ast.Module(body=[fn], type_ignores=[]), "arms_round4.py", "exec"), mod.__dict__)
        sys.modules["arms_round4"] = mod
    import summarize_round4 as S
    return S


S = _load_scoring()
NUM: dict[str, dict] = {}


def put(key: str, value, source: str, fmt: str = "{:.2f}"):
    NUM[key] = {"value": value, "text": fmt.format(value) if fmt else str(value), "source": source}
    return value


def rel(p):
    return os.path.relpath(p, ROOT)


# --- round 4 held-out ----------------------------------------------------------------------
committed = json.load(open(os.path.join(HELD, "summary_heldout.json")))
frozen = committed["frozen"]
recomputed = S.heldout_scores(HELD, frozen)
if not recomputed["complete"] or recomputed["provenance"]:
    raise SystemExit(f"held-out records do not pass the scoring checks: {recomputed['provenance']}")


def _close(a, b, path="summary"):
    if isinstance(a, dict):
        for k in a:
            _close(a[k], b[k], f"{path}.{k}")
    elif isinstance(a, list):
        for i, (x, y) in enumerate(zip(a, b)):
            _close(x, y, f"{path}[{i}]")
    elif isinstance(a, float):
        if abs(a - b) > 1e-12:
            raise SystemExit(f"recomputed {path} = {b} differs from committed {a}")
    elif a != b:
        raise SystemExit(f"recomputed {path} = {b} differs from committed {a}")


_close(committed["benchmarks"], recomputed["benchmarks"], "benchmarks")
_close(committed["rule1"], recomputed["rule1"], "rule1")
SRC4 = rel(os.path.join(HELD, "summary_heldout.json"))

# per-seed scores, for the figure and for standard errors
per_seed = {}
for b in ORDER:
    recs = S.load_dir(os.path.join(HELD, "runs", S.frozen_run(frozen, b), b), S.HELDOUT_SEEDS)
    fz = [S.score_run(r, frozen["bound1"], frozen["bound2"])["F1"] for r in recs]
    a = S.HELDOUT_A[1][b]
    if b in S.BENCHMARKS:
        recs_a = S.load_dir(os.path.join(HELD, "baseline_r3", f"a{a}", b), S.HELDOUT_SEEDS)
        ba = [S.score_r3(r, a)["F1"] for r in recs_a]
    else:
        recs_a = S.load_dir(os.path.join(HELD, "runs", S.CIFAR_A_RUN.format(a=a), b), S.HELDOUT_SEEDS)
        ba = [S.score_run(r, "cp", "pooled_cp")["F1"] for r in recs_a]
    per_seed[b] = (np.array(fz), np.array(ba))

KEY = {"split": "SplitMNIST", "permuted": "PermMNIST", "split_cifar10": "SplitCIFAR"}
for b in ORDER:
    k, res = KEY[b], committed["benchmarks"][b]
    fz, ba = per_seed[b]
    d = 100 * (fz - ba)
    put(f"{k}FrozenFone", 100 * res["frozen"]["F1"], SRC4)
    put(f"{k}BaseFone", 100 * res["a_claim1"]["F1"], SRC4)
    put(f"{k}BaseAudit", res["a_claim1"]["audit_per_task"], SRC4, "{:d}")
    put(f"{k}Margin", committed["rule1"]["margins"][b]["over_a"], SRC4)
    put(f"{k}MarginSE", float(np.std(d, ddof=1) / np.sqrt(len(d))), "per-seed records under " + rel(HELD))
    put(f"{k}MarginMin", float(d.min()), "per-seed records under " + rel(HELD))
    put(f"{k}MarginMax", float(d.max()), "per-seed records under " + rel(HELD))
    put(f"{k}SeedsAhead", int((d > 0).sum()), "per-seed records under " + rel(HELD), "{:d}")
    put(f"{k}BadRuns", committed["rule1"]["bad_runs"][b], SRC4, "{:d}")
    put(f"{k}BaseBadRuns", res["a_claim1"]["runs_with_floor_above_test"], SRC4, "{:d}")
    for who, name in (("frozen", "Frozen"), ("a_claim1", "Base"), ("control", "Control")):
        put(f"{k}{name}Acc", 100 * res[who]["acc"], SRC4)
        put(f"{k}{name}TestOld", 100 * res[who]["test_old"], SRC4)
        put(f"{k}{name}Wall", res[who]["wall"], SRC4, "{:.1f}")
    put(f"{k}CostAcc", committed["cost"][b]["acc"], SRC4)
    put(f"{k}CostTestOld", committed["cost"][b]["test_old"], SRC4)
    put(f"{k}WallRatio", res["frozen"]["wall"] / res["control"]["wall"], SRC4, "{:.1f}")
for b in ("split", "permuted"):
    k, res = KEY[b], committed["benchmarks"][b]
    gain = 100 * (res["frozen"]["test_old"] - res["a_claim1"]["test_old"])
    put(f"{k}TestOldGain", gain, SRC4)
    put(f"{k}GapCut", committed["rule1"]["margins"][b]["over_a"] - gain, SRC4)
n_seeds = len(S.HELDOUT_SEEDS)
put("ExceedUpper", 100 * (1 - 0.05 ** (1 / n_seeds)), "exact one-sided 95% bound for 0 of n_seeds, 1 - 0.05^(1/n)", "{:.1f}")
put("HeldoutSeeds", len(S.HELDOUT_SEEDS), "continual/summarize_round4.py HELDOUT_SEEDS", "{:d}")
put("Margin", S.MARGIN, "continual/summarize_round4.py MARGIN", "{:.1f}")
put("MaxBadRuns", S.MAX_BAD_RUNS, "continual/summarize_round4.py MAX_BAD_RUNS", "{:d}")

# --- round 3 cost curve ----------------------------------------------------------------------
r3_path = os.path.join(RES, "round3", "summary_round3.json")
r3 = json.load(open(r3_path))
SRC3 = rel(r3_path)
curve = {}
for key, c in r3["cells"].items():
    b, a, M = key.split("|")
    curve.setdefault(b, []).append({
        "a": int(a), "M": int(M), "gap": 100 * float(np.mean(c["per_task_gap"])),
        "gap_min": 100 * c["gap_min"], "gap_max": 100 * c["gap_max"],
        "given_up": -100 * c["diff"], "acc": 100 * c["acc"], "replay": 100 * c["replay_acc"],
        "floor": 100 * c["floor_old"], "test_old": 100 * c["test_old"]})
for b in curve:
    curve[b].sort(key=lambda r: (r["M"], r["a"]))
for b, k in (("split", "SplitMNIST"), ("permuted", "PermMNIST")):
    cell = {(r["a"], r["M"]): r for r in curve[b]}
    put(f"RthreeGapHundredTwoK{k}", cell[(100, 2000)]["gap"], SRC3)
    if (200, 2000) in cell:
        put(f"RthreeGapTwoHundredTwoK{k}", cell[(200, 2000)]["gap"], SRC3)
    put(f"RthreeGapFiveHundredTenK{k}", cell[(500, 10000)]["gap"], SRC3)
    put(f"RthreeGivenUpFiveHundredTenK{k}", cell[(500, 10000)]["given_up"], SRC3)

# --- round 2 leakage diagnostic --------------------------------------------------------------
leak = {}
for f in sorted(glob.glob(os.path.join(RES, "round2", "audit_gap", "*", "*.json"))):
    r = json.load(open(f))
    old = r["tasks"][:-1]
    gap = 100 * float(np.mean([t["audit_acc_final"] - t["test_acc_final"] for t in old]))
    leak.setdefault((r["benchmark"], r["arm"], r["memory"]), []).append(gap)
SRC2 = rel(os.path.join(RES, "round2", "audit_gap"))
ARMS2 = [("cbrA_fallback", "A"), ("cbrB_cp", "B"), ("cbrC_reuse", "C"), ("cbrD_all", "D")]
ARM2_NAME = {"A": "step-back", "B": "exact-bound", "C": "audit-reuse", "D": "combined"}
for b, k in (("split", "SplitMNIST"), ("permuted", "PermMNIST")):
    for arm, tag in ARMS2:
        vals = [np.mean(leak[(b, arm, M)]) for M in (200, 500, 2000)]
        put(f"RtwoLeak{tag}{k}", float(np.mean(vals)), SRC2 + " (mean over M and seeds)")

# --- write numbers --------------------------------------------------------------------------
os.makedirs(OUT, exist_ok=True)
json.dump(NUM, open(os.path.join(OUT, "numbers.json"), "w"), indent=1, sort_keys=True)
with open(os.path.join(OUT, "numbers.tex"), "w") as fh:
    fh.write("% Generated by paper/scripts/make_figures.py. Do not edit. Sources: numbers.json\n")
    for k in sorted(NUM):
        fh.write(f"\\newcommand{{\\Num{k}}}{{{NUM[k]['text']}}}\n")

# --- tables ---------------------------------------------------------------------------------
def f2(x):
    return f"{100 * x:.2f}"


with open(os.path.join(OUT, "tab_heldout.tex"), "w") as fh:
    fh.write("% Generated from " + SRC4 + "\n")
    fh.write("\\begin{tabular}{llrrrrr}\n\\toprule\n")
    fh.write("Benchmark & Arm & $\\bar{L}_{\\mathrm{old}}$ & Test acc., old & Acc., all & Wall (s) & Exceed. \\\\\n\\midrule\n")
    for b in ORDER:
        res = committed["benchmarks"][b]
        name = LABEL[b] + ("$^{\\dagger}$" if b == "split_cifar10" else "")
        rows = [("1-bit audited replay", res["frozen"], True),
                (f"8-bit audited replay, {res['a_claim1']['audit_per_task']}/task", res["a_claim1"], True),
                ("1-bit replay, no audits", res["control"], False)]
        for i, (arm, r, has) in enumerate(rows):
            fh.write(f"{name if i == 0 else ''} & {arm} & {f2(r['F1']) if has else '--'} & {f2(r['test_old'])} & "
                     f"{f2(r['acc'])} & {r['wall']:.1f} & {r['runs_with_floor_above_test'] if has else '--'} \\\\\n")
        fh.write("\\midrule\n" if b != ORDER[-1] else "\\bottomrule\n")
    fh.write("\\end{tabular}\n")

with open(os.path.join(OUT, "tab_cost.tex"), "w") as fh:
    fh.write("% Generated from " + SRC4 + "\n")
    fh.write("\\begin{tabular}{lrrrr}\n\\toprule\n")
    fh.write("Benchmark & Margin & Acc. diff., all & Acc. diff., old & Wall-time ratio \\\\\n\\midrule\n")
    for b in ORDER:
        k = KEY[b]
        fh.write(f"{LABEL[b]} & {NUM[k + 'Margin']['text']} $\\pm$ {NUM[k + 'MarginSE']['text']} & "
                 f"{NUM[k + 'CostAcc']['text']} & {NUM[k + 'CostTestOld']['text']} & "
                 f"{NUM[k + 'WallRatio']['text']}$\\times$ \\\\\n")
    fh.write("\\bottomrule\n\\end{tabular}\n")

with open(os.path.join(OUT, "tab_round3.tex"), "w") as fh:
    fh.write("% Generated from " + SRC3 + " (dev seeds 0-4)\n")
    fh.write("\\begin{tabular}{lrrrrrr}\n\\toprule\n")
    fh.write("Benchmark & Memory & Audit/task & Floor, old & Test acc., old & Gap & Acc. given up \\\\\n\\midrule\n")
    for b in ("split", "permuted"):
        for i, r in enumerate(x for x in curve[b] if x["M"] in (2000, 10000)):
            fh.write(f"{LABEL[b] if i == 0 else ''} & {r['M']} & {r['a']} & {r['floor']:.2f} & {r['test_old']:.2f} & "
                     f"{r['gap']:.2f} & {r['given_up']:.2f} \\\\\n")
        fh.write("\\midrule\n" if b == "split" else "\\bottomrule\n")
    fh.write("\\end{tabular}\n")

# --- figures --------------------------------------------------------------------------------
plt.rcParams.update({"font.family": "serif", "font.size": 9, "axes.spines.top": False,
                     "axes.spines.right": False, "pdf.fonttype": 42})
C_FZ, C_BA, C_GR = "#1f4e79", "#b85c00", "#777777"

# Figure 1: per-seed F1, held-out
fig, axs = plt.subplots(1, 3, figsize=(7.0, 2.6))
rng = np.random.default_rng(0)  # horizontal jitter only, for legibility
for ax, b in zip(axs, ORDER):
    fz, ba = per_seed[b]
    for x, v, c in ((0, ba, C_BA), (1, fz, C_FZ)):
        ax.scatter(x + rng.uniform(-0.12, 0.12, len(v)), 100 * v, s=10, color=c, alpha=0.8, lw=0)
        ax.hlines(100 * v.mean(), x - 0.25, x + 0.25, color="black", lw=1.2)
    ax.set_xticks([0, 1], ["8-bit\naudited", "1-bit\naudited"])
    ax.set_title(LABEL[b] + (" (secondary)" if b == "split_cifar10" else ""), fontsize=9)
    ax.set_xlim(-0.6, 1.6)
axs[0].set_ylabel("Mean old-task floor (%)")
fig.tight_layout()
fig.savefig(os.path.join(OUT, "fig_heldout_seeds.pdf"), metadata={"CreationDate": None})
fig.savefig(os.path.join(OUT, "fig_heldout_seeds.png"), dpi=300)
plt.close(fig)

# Figure 2: round-3 cost curve
fig, axs = plt.subplots(1, 2, figsize=(7.0, 2.7))
for b, ls in (("split", "-"), ("permuted", "--")):
    for M, c in ((2000, C_FZ), (10000, C_BA)):
        rows = [r for r in curve[b] if r["M"] == M]
        a = [r["a"] for r in rows]
        axs[0].plot(a, [r["gap"] for r in rows], ls, marker="o", ms=3, color=c, label=f"{LABEL[b]}, M={M}")
        axs[1].plot(a, [r["given_up"] for r in rows], ls, marker="o", ms=3, color=c)
for ax in axs:
    ax.set_xscale("log")
    ax.set_xlabel("Audit examples per task")
axs[0].set_ylabel("Test acc. minus floor (points)")
axs[1].set_ylabel("Acc. given up vs replay (points)")
axs[1].axhline(0, color=C_GR, lw=0.6)
axs[0].legend(fontsize=7, frameon=False)
fig.tight_layout()
fig.savefig(os.path.join(OUT, "fig_round3_curve.pdf"), metadata={"CreationDate": None})
fig.savefig(os.path.join(OUT, "fig_round3_curve.png"), dpi=300)
plt.close(fig)

# Figure 3: round-2 audit minus test accuracy, by arm
fig, ax = plt.subplots(figsize=(4.6, 2.6))
w = 0.18
for i, (arm, tag) in enumerate(ARMS2):
    for j, b in enumerate(("split", "permuted")):
        vals = [np.mean(leak[(b, arm, M)]) for M in (200, 500, 2000)]
        ax.bar(j + (i - 1.5) * w, np.mean(vals), w, color=[C_GR, C_GR, C_BA, C_BA][i],
               edgecolor="black", lw=0.4)
        ax.text(j + (i - 1.5) * w, max(np.mean(vals), 0) + 0.4, ARM2_NAME[tag], ha="center", fontsize=6, rotation=90, va="bottom")
ax.set_xticks([0, 1], [LABEL["split"], LABEL["permuted"]])
ax.axhline(0, color="black", lw=0.6)
ax.set_ylabel("Audit acc. minus test acc.,\nold tasks (points)")
fig.tight_layout()
fig.savefig(os.path.join(OUT, "fig_round2_leak.pdf"), metadata={"CreationDate": None})
fig.savefig(os.path.join(OUT, "fig_round2_leak.png"), dpi=300)
plt.close(fig)

print(f"wrote {len(NUM)} numbers, 3 tables and 3 figures to {rel(OUT)}")
print("held-out recomputation matches", SRC4)
