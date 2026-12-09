"""Scores the reproduction check of baseline (b) from its run files and writes summary.json.

Section D of ../DECLARATION_ADDENDUM_1.md. This script was written by the session that
ordered the check, not by the one that made the runs. It reads only the run files
(search/<configuration>/b<buffer>/s<seed>.json, and confirm/ in the same layout if a
configuration reached the confirmation step) and the paper's values
(paper_fig3/fig3_values.json). It uses none of the check's own code.

The declared procedure: at most 24 configurations, 5 runs each on reproduction seeds 0 to 4.
The score of a configuration is the largest absolute difference between its mean and the
paper over the 10 no-buffer numbers (accuracy and certificate after each of five tasks). A
configuration with a score of at most 0.05 goes to confirmation: 20 more no-buffer runs
(seeds 5 to 24) and 15 runs with the small buffer. Baseline (b) is "reproduced" only if all
10 no-buffer numbers and all 10 small-buffer numbers of the confirmation are within 0.05.

Run from the repo root: python -I continual/results/round4/lid_reproduction/summarize.py
"""
import glob
import json
import os

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
TOLERANCE = 0.05
MAX_CONFIGURATIONS = 24
SEARCH_SEEDS = [0, 1, 2, 3, 4]
CONFIRM_SEEDS = list(range(5, 25))
SMALL_BUFFER_RUNS = 15
# Findings in words, added by hand after the check ended. Each is a statement about the run
# files or the code, with the place to check it.
EXTRA_NOTES = [
    "Three choices of the closest configuration are not in `lid.py`: a scale on the size objective, a box "
    "search for a task the model misses the minimum accuracy on, and a certificate counted over the task's "
    "own box. Each was added during the search, after earlier results had been seen, and scale 7 was picked "
    "after scale 10 on the same five seeds (`NOTES.md`, batches 3 and 4). This is inside the declared limit "
    "of 24 configurations, and it is why the search score was optimistic.",
    "The code of the check changed during the search. One stored run of each of the five earlier versions "
    "was rerun with the final code, and each rerun equals the stored run (`checks/final_code/`). All "
    "confirmation runs were made with the final code.",
    "Two trial runs on reproduction seed 50 (`smoke/`) were made to try the code and to time it. They are "
    "in no number here.",
    "The minimum accuracy of 0.80 was read off the target line of the paper's Fig. 2. The script that read "
    "it was not kept, so that one reading cannot be rerun from the repo.",
    "**No bug was found in `lid.py`, and `lid.py` was not changed.** Its box search matches the check's own "
    "step for step in a test, and the interval bounds are sound in the tests of both files. One weak spot "
    "was found and is reported, not patched: a box search can end with no saved box, and the model is then "
    "unprotected for the next task. That is the behaviour the function's own description states. It ended "
    "this way in none of the 1,640 box searches of the committed baseline (b) and timing runs (`NOTES.md` "
    "counts 2,015 searches; the recount from the `lid_log` of the 90 result files gives 1,640; neither "
    "count has one), so no committed number is affected. A patch is proposed in `NOTES.md` and was not run.",
    "Five places were found where `lid.py` reads the paper differently from what the paper's figures and "
    "tables point to (`NOTES.md`, \"Findings about `lid.py`\"): the scale of the size objective, no box for "
    "a task that is learned only in part, no de-bias and L2 terms in the harness arm, the order of the "
    "buffer loop and the task's own box, and the minimum accuracy. None was applied to `lid.py`.",
]


def paper():
    panels = json.load(open(os.path.join(HERE, "paper_fig3", "fig3_values.json")))["panels"]

    def series(panel, name, kind):
        rows = [s for s in panels[panel] if s["series"] == name and s["kind"].startswith(kind)]
        assert len(rows) == 1, (panel, name, kind)
        return rows[0]["after_tasks_1_to_5"]

    nb, wb = "class-IL, no buffer: lines", "class-IL, with buffer: lines"
    return {
        "no_buffer": {"accuracy": series(nb, "PGD w/ LID", "accuracy"), "certificate": series(nb, "PGD w/ LID", "certificate")},
        "small_buffer": {"accuracy": series(wb, "SMALL buf.", "accuracy"), "certificate": series(wb, "SMALL buf.", "certificate")},
    }


def load(folder):
    """Runs of one configuration at one buffer size, by seed. A run with an error is kept as None."""
    out = {}
    for f in glob.glob(os.path.join(folder, "s*.json")):
        rec = json.load(open(f))
        seed = int(os.path.basename(f)[1:-5])
        assert rec.get("seed", seed) == seed
        out[seed] = rec if "acc_curve" in rec and "cert_curve" in rec else None
    return out


def curves(recs):
    return {"accuracy": np.mean([r["acc_curve"] for r in recs], axis=0).tolist(),
            "certificate": np.mean([r["cert_curve"] for r in recs], axis=0).tolist()}


def score(c, target):
    return float(max(abs(x - y) for k in ("accuracy", "certificate") for x, y in zip(c[k], target[k])))


def block(recs, target):
    """Means of the confirmation runs against the paper, number by number. The last row of
    `R` in a run file is the accuracy on each task at the end of the run."""
    c = curves(recs)
    diff = {k: [x - y for x, y in zip(c[k], target[k])] for k in ("accuracy", "certificate")}
    final = np.array([r["R"][-1] for r in recs])
    return {
        **c,
        "runs": len(recs),
        "difference": diff,
        "within": int(sum(abs(d) <= TOLERANCE for k in diff for d in diff[k])),
        "score": score(c, target),
        "sd_over_runs": {"accuracy": np.std([r["acc_curve"] for r in recs], axis=0, ddof=1).tolist(),
                         "certificate": np.std([r["cert_curve"] for r in recs], axis=0, ddof=1).tolist()},
        "final_accuracy_per_task": {"mean": final.mean(0).tolist(), "max": final.max(0).tolist()},
        "certificate_over_accuracy": [x / y for x, y in zip(c["certificate"], c["accuracy"])],
        "wall_seconds_per_run": float(np.mean([r["wall_seconds"] for r in recs])),
    }


def lines(r):
    """The result in words and tables, as Markdown lines, for the report and the log. Every
    number is read from the summary `r`."""
    out = []
    w = out.append
    best, tol, conf = r["best"], r["tolerance"], r["confirmation"]
    w(f"**Search.** {r['configurations_run']} configurations of at most {r['max_configurations']} were run, "
      f"{r['runs_per_configuration']} runs each (reproduction seeds 0 to 4).")
    if not r["configurations_within_tolerance"]:
        w(f"None is within {tol:.2f} of the paper. The closest is `{best['name']}`: largest difference {best['score']:.3f}.")
    else:
        w(f"The search stopped at the first one within {tol:.2f} of the paper, as declared: `{best['name']}`, "
          f"largest difference {best['score']:.3f}.")
    w("")
    w("| After task | Paper: accuracy | Search, 5 runs: accuracy | Difference | Paper: certificate | Search, 5 runs: certificate | Difference |")
    w("|---|---|---|---|---|---|---|")
    for t in range(5):
        pa, pc, ga, gc = r["paper"]["accuracy"][t], r["paper"]["certificate"][t], best["accuracy"][t], best["certificate"][t]
        w(f"| {t + 1} | {pa:.3f} | {ga:.3f} | {ga - pa:+.3f} | {pc:.3f} | {gc:.3f} | {gc - pc:+.3f} |")
    w("")
    if conf is None:
        w("**Confirmation.** Not reached: the search found no configuration to confirm.")
        w("")
        return out
    for key, label, paper, alg in (("no_buffer", "without a buffer", r["paper"], "algorithm_1_reproduced"),
                                   ("small_buffer", "with the small buffer of 1,000 samples", r["paper_small_buffer"], "algorithm_2_reproduced")):
        b = conf.get(key)
        if b is None:
            w(f"**Confirmation {label}.** Not complete: {len(conf[key + '_seeds'])} runs are present.")
            w("")
            continue
        seeds = conf[key + "_seeds"]
        w(f"**Confirmation {label}.** The same configuration, with no more tuning, on {b['runs']} new runs (seeds {seeds[0]} to {seeds[-1]}). "
          f"{b['within']} of 10 means are within {tol:.2f} of the paper. The largest difference is {b['score']:.3f}. "
          f"**{'Reproduced' if r[alg] else 'Not reproduced'}.**")
        w("")
        w("| After task | Paper: accuracy | Ours: accuracy | Difference | Paper: certificate | Ours: certificate | Difference |")
        w("|---|---|---|---|---|---|---|")
        for t in range(5):
            da, dc = b["difference"]["accuracy"][t], b["difference"]["certificate"][t]
            mark = lambda d: f"**{d:+.3f}**" if abs(d) > tol else f"{d:+.3f}"
            w(f"| {t + 1} | {paper['accuracy'][t]:.3f} | {b['accuracy'][t]:.3f} | {mark(da)} | {paper['certificate'][t]:.3f} | {b['certificate'][t]:.3f} | {mark(dc)} |")
        w("")
        w(f"Means over {b['runs']} runs, as fractions. A difference in bold is outside the tolerance. About {b['wall_seconds_per_run']:.0f} seconds per run.")
        w("")
    return out


def main():
    target = paper()
    configs, incomplete = [], []
    for folder in sorted(glob.glob(os.path.join(HERE, "search", "*", "b0"))):
        name = os.path.basename(os.path.dirname(folder))
        runs = load(folder)
        if sorted(runs) != SEARCH_SEEDS or any(r is None for r in runs.values()):
            incomplete.append({"name": name, "seeds_present": sorted(runs), "failed": sorted(s for s, r in runs.items() if r is None)})
            continue
        recs = [runs[s] for s in SEARCH_SEEDS]
        c = curves(recs)
        configs.append({"name": name, "config": recs[0]["config"], **c, "score": score(c, target["no_buffer"]),
                        "per_seed_final_accuracy": [r["acc_curve"][-1] for r in recs],
                        "per_seed_final_certificate": [r["cert_curve"][-1] for r in recs],
                        "wall_seconds_per_run": float(np.mean([r["wall_seconds"] for r in recs])),
                        "code_sha256": sorted({str(r.get("code_sha256")) for r in recs})})
    configs.sort(key=lambda c: c["score"])
    assert len(configs) + len(incomplete) <= MAX_CONFIGURATIONS, "more configurations than the declared 24"

    # Confirmation, if any configuration reached it.
    confirmation = None
    for folder in sorted(glob.glob(os.path.join(HERE, "confirm", "*"))):
        name = os.path.basename(folder)
        nb = load(os.path.join(folder, "b0"))
        small = {}
        for sub in glob.glob(os.path.join(folder, "b*")):
            if os.path.basename(sub) != "b0":
                small = load(sub)
        entry = {"name": name, "no_buffer_seeds": sorted(nb), "small_buffer_seeds": sorted(small)}
        if sorted(nb) == CONFIRM_SEEDS and all(nb.values()):
            entry["no_buffer"] = block([nb[s] for s in CONFIRM_SEEDS], target["no_buffer"])
        if len(small) == SMALL_BUFFER_RUNS and all(small.values()):
            entry["small_buffer"] = block([small[s] for s in sorted(small)], target["small_buffer"])
        assert confirmation is None, "more than one configuration in confirm/: the declared procedure confirms one"
        confirmation = entry
    alg1 = bool(confirmation is not None and confirmation.get("no_buffer", {}).get("score", 1.0) <= TOLERANCE)
    alg2 = bool(confirmation is not None and confirmation.get("small_buffer", {}).get("score", 1.0) <= TOLERANCE)
    reproduced = alg1 and alg2
    best = configs[0]
    # Statements computed from the run files; the report prints them under the tables.
    notes = [
        f"No configuration is within {TOLERANCE:.2f}." if not any(c["score"] <= TOLERANCE for c in configs)
        else "Within the tolerance on the search runs: " + ", ".join(f"`{c['name']}`" for c in configs if c["score"] <= TOLERANCE) + ".",
        "The confirmation step (20 more runs without a buffer, 15 with the small buffer) was not reached, "
        "because the search found no configuration to confirm." if confirmation is None
        else f"The confirmation step was run for `{confirmation['name']}`.",
    ]
    if incomplete:
        notes.append("Configurations listed for the search but without five complete runs, not scored: "
                     + ", ".join(f"`{c['name']}` ({len(c['seeds_present']) - len(c['failed'])} of 5 runs)" for c in incomplete) + ".")
    nb, sb = (confirmation or {}).get("no_buffer"), (confirmation or {}).get("small_buffer")
    if nb:
        sd2 = nb["sd_over_runs"]["accuracy"][1]
        notes.append(
            f"The search score did not hold on new runs: {best['score']:.3f} on {len(SEARCH_SEEDS)} runs, {nb['score']:.3f} on {nb['runs']} new ones. "
            f"Over the {nb['runs']} runs the accuracy after task 2 has a standard deviation of {sd2:.3f}, so a mean of "
            f"{len(SEARCH_SEEDS)} runs has a standard error of about {sd2 / len(SEARCH_SEEDS) ** 0.5:.3f}, as large as the tolerance.")
        notes.append(
            f"Where the means are close, the runs still do not behave like the paper's. Without a buffer, no task after "
            f"the second is learned: over the {nb['runs']} runs the highest final accuracy on any of tasks 3 to 5 is "
            f"{max(nb['final_accuracy_per_task']['max'][2:]):.3f}. The certificate is {min(nb['certificate_over_accuracy']):.2f} to "
            f"{max(nb['certificate_over_accuracy']):.2f} of the accuracy; in the paper's numbers it is "
            f"{min(c / a for c, a in zip(target['no_buffer']['certificate'], target['no_buffer']['accuracy'])):.2f} to "
            f"{max(c / a for c, a in zip(target['no_buffer']['certificate'], target['no_buffer']['accuracy'])):.2f}.")
    if sb:
        notes.append(
            f"With the small buffer, the third task ends at a mean accuracy of {sb['final_accuracy_per_task']['mean'][2]:.3f} over the "
            f"{sb['runs']} runs, and the accuracy over tasks seen falls short of the paper's from task 3 on "
            f"({', '.join(f'{d:+.3f}' for d in sb['difference']['accuracy'][2:])}).")
    notes += EXTRA_NOTES
    # Wall time of every run file of the check, the trial runs and the reruns included.
    wall = {}
    for part in ("search", "confirm", "smoke", "checks"):
        files = glob.glob(os.path.join(HERE, part, "**", "s*.json"), recursive=True)
        wall[part] = {"run_files": len(files), "hours": sum(json.load(open(f)).get("wall_seconds", 0.0) for f in files) / 3600}
    wall["all"] = {"run_files": sum(v["run_files"] for v in wall.values()), "hours": sum(v["hours"] for v in wall.values())}
    summary = {
        "tolerance": TOLERANCE, "max_configurations": MAX_CONFIGURATIONS, "runs_per_configuration": len(SEARCH_SEEDS),
        "paper": target["no_buffer"], "paper_small_buffer": target["small_buffer"],
        "configurations_run": len(configs), "incomplete": incomplete, "configurations": configs, "best": best,
        "configurations_within_tolerance": [c["name"] for c in configs if c["score"] <= TOLERANCE],
        "confirmation": confirmation, "algorithm_1_reproduced": alg1, "algorithm_2_reproduced": alg2,
        "reproduced": reproduced, "notes": notes, "wall": wall,
    }
    with open(os.path.join(HERE, "summary.json"), "w") as fh:
        json.dump(summary, fh, indent=1)

    print(f"Paper, no buffer:  accuracy {target['no_buffer']['accuracy']}  certificate {target['no_buffer']['certificate']}")
    print(f"{len(configs)} complete configurations of at most {MAX_CONFIGURATIONS}; incomplete: {len(incomplete)}\n")
    print("| Rank | Configuration | Score | Accuracy after tasks 1 to 5 | Certificate after tasks 1 to 5 |")
    print("|---|---|---|---|---|")
    for i, c in enumerate(configs, 1):
        print(f"| {i} | {c['name']} | {c['score']:.3f} | " + " ".join(f"{x:.3f}" for x in c["accuracy"]) + " | "
              + " ".join(f"{x:.3f}" for x in c["certificate"]) + " |")
    print(f"\nWithin {TOLERANCE}: {summary['configurations_within_tolerance'] or 'none'}")
    print(f"Confirmation: {'none was run' if confirmation is None else json.dumps({k: v for k, v in confirmation.items() if 'seeds' in k or k == 'name'})}")
    print()
    print("\n".join(lines(summary)))
    for n in notes:
        print(f"- {n}")
    print("\nBaseline (b): " + ("reproduced" if reproduced else "NOT REPRODUCED"))


if __name__ == "__main__":
    main()
