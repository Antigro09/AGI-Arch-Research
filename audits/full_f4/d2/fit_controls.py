"""Public-control calibration, using the same interactive policy used in the audit."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import time

import perception
import policy
import world

HERE = Path(__file__).resolve().parent
MODES = ("fresh", "stale")
HORIZON = 4
BUDGET = 8


def raw_statistics():
    return {"prior": [0] * 8, "patterns": {}, "marginal": [[0, 0] for _ in range(4)]}


def update(store, symbols, expected, truth):
    present, error = policy.error_pattern(symbols, expected)
    store["prior"][truth] += 1
    pattern = store["patterns"].setdefault(str(present), {})
    pattern[str(error)] = pattern.get(str(error), 0) + 1
    for j, s in enumerate(symbols):
        if s is not None:
            store["marginal"][j][0] += int(s != expected[j])
            store["marginal"][j][1] += 1


def public_stream(index_range):
    for family in world.FAMILIES:
        for index in index_range:
            layout = world.make_layout("cal", family, index, world.CAL_KEY)
            # Both sensor histories start from identical doors, trajectory and key.
            episode_seed = world.seed("public-control-calibration-v1", family, index)
            for mode in MODES:
                e = world.Episode(layout, episode_seed, "familiar", mode)
                seq = []
                for tick in range(HORIZON):
                    pub, audit = e.observe()
                    seq.append((pub, audit))
                    e.step(1 + ((tick + index) % 3))
                yield layout, mode, episode_seed, seq


def collect_counts(enc):
    family_data = {fam: raw_statistics() for fam in world.FAMILIES}
    ages = {fam: {k: raw_statistics() for k in ("current", "delayed")} for fam in world.FAMILIES}
    attempts, first, fit_rows = 0, 0, 0
    manifests = {}
    for layout, _, episode_seed, seq in public_stream(range(12)):
        m = layout.manifest()
        manifests[m["generator_id"]] = dict(m, episode_seed=episode_seed)
        for pub, audit in seq:
            symbols, _ = enc.predict(pub)
            truth = audit["truth"]
            current = pub["sensor_ticks"][0] == max(pub["sensor_ticks"])
            update(family_data[layout.family], symbols, pub["expected"][truth], truth)
            update(ages[layout.family]["current" if current else "delayed"], symbols, pub["expected"][truth], truth)
            for q in pub["legal"]:
                available = audit["channels"][q]["tape"][0]
                attempts += 1
                first += int(available)
            fit_rows += 1
    for fam in world.FAMILIES:
        family_data[fam]["by_age"] = ages[fam]
    return {"by_family": family_data, "availability": (first + 1) / (attempts + 2),
            "first_attempt_counts": {"success": first, "legal_offers": attempts},
            "availability_estimator": "(successes+1)/(legal_offers+2); all legal first-attempt potential outcomes",
            "training_layouts": list(manifests.values()), "fit_rows": fit_rows}


def evaluate_view(fit, enc, sensor, streams):
    score_by_family = {f: [] for f in world.FAMILIES}
    detail = Counter()
    for layout, _, _, seq in streams:
        remaining = BUDGET
        for pub, audit in seq:
            symbols, _ = enc.predict(pub)
            d = policy.Decision(pub, symbols, layout.family, dict(fit, single_view=sensor), "single", remaining, None)
            attempt_by_query = Counter()
            while True:
                kind, value = d.next()
                if kind == "act":
                    action = value
                    break
                ch = audit["channels"][value]
                n = attempt_by_query[value]
                assert value in pub["legal"] and n < len(ch["tape"])
                attempt_by_query[value] += 1
                d.deliver(ch["payload"] if ch["tape"][n] else None)
            remaining -= d.spent
            assert 0 <= remaining <= BUDGET
            loss = pub["losses"][audit["truth"]][action]
            cap = max(1, max(max(row) for row in pub["losses"]))
            score_by_family[layout.family].append((loss + d.spent) / cap)
            detail["rows"] += 1
            detail["abstain"] += action == 0
            detail["wrong_commit"] += action != 0 and loss > 0
            detail["spent"] += d.spent
            detail["attempts"] += sum(attempt_by_query.values())
    means = {f: sum(v)/len(v) for f, v in score_by_family.items()}
    return {"sensor": sensor, "equal_family_normalized_cost": sum(means.values()) / len(means),
            "normalized_cost_by_family": means, "counts": dict(detail)}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--output", type=Path, default=HERE / "CONTROL_FIT.json")
    args = ap.parse_args()
    if args.output.exists():
        raise FileExistsError("use a new output path to reproduce the frozen fit")
    t = time.monotonic()
    enc = perception.Encoder.load()
    fit = collect_counts(enc)
    selection = list(public_stream(range(12, 16)))
    scores = [evaluate_view(fit, enc, i, selection) for i in range(4)]
    selected = min(scores, key=lambda s: (s["equal_family_normalized_cost"], s["counts"]["abstain"],
                                         s["counts"]["wrong_commit"], s["sensor"]))
    m = {}
    for layout, _, episode_seed, _ in selection:
        record = layout.manifest()
        m[record["generator_id"]] = dict(record, episode_seed=episode_seed)
    fit.update({"single_view": selected["sensor"], "selection_scores": scores, "selection_layouts": list(m.values()),
                "horizon": HORIZON, "initial_budget": BUDGET, "sensor_conditions": list(MODES),
                "mechanics": "familiar", "split_key": world.CAL_KEY,
                "command": "PYTHONDONTWRITEBYTECODE=1 python3 audits/full_f4/d2/fit_controls.py --output PATH",
                "selection_rule": "min equal-family average of per-context (regret+spend)/max(1,context loss cap); tie: fewer abstentions, fewer wrong commitments, lower sensor index",
                "truth_access": "training counts and validation scorer only",
                "behavior_action": "1 + ((tick + layout_index) % 3)",
                "encoder_sha256": hashlib.sha256(perception.CHECKPOINT.read_bytes()).hexdigest(),
                "policy_sha256": hashlib.sha256((HERE / "policy.py").read_bytes()).hexdigest()})
    with args.output.open("x", encoding="utf-8") as f:
        json.dump(fit, f, indent=2, sort_keys=True)
        f.write("\n")
    print(json.dumps({"selection": selected, "fit_rows": fit["fit_rows"],
                      "seconds": time.monotonic() - t,
                      "output_sha256": hashlib.sha256(args.output.read_bytes()).hexdigest()}, sort_keys=True))


if __name__ == "__main__":
    main()
