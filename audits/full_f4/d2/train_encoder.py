"""Train/calibrate only on public layout and rollout IDs, write actual frozen weights."""
import argparse
import collections
import hashlib
import json
import math
from pathlib import Path
import random
import statistics
import time

from perception import CHECKPOINT, Encoder, features, logits, softmax
import world

HERE = Path(__file__).resolve().parent
REPORT = HERE / "encoder_pilot_v1.json"


def public_set(split, count):
    manifest, examples = [], []
    for family in world.FAMILIES:
        for index in range(count):
            key = world.TRAIN_KEY if split == "train" else world.CAL_KEY
            layout = world.make_layout(split, family, index, key)
            manifest.append(layout.manifest())
            for replicate in range(3):
                # Training never sees held-out changed-rule examples. Calibration
                # also uses familiar public mechanics and both sensor conditions.
                rng = random.Random(world.seed(split, family, index, replicate, "behavior"))
                seed = world.seed(split, family, index, replicate, "episode")
                env = world.Episode(layout, seed, "familiar", ("fresh", "stale", "stale")[replicate])
                for _ in range(4):
                    obs, scorer = env.observe()
                    labels = tuple(2 if x is None else x for x in scorer["oracle_symbols"])
                    examples.append((features(obs), labels, family))
                    env.step(rng.randrange(4))
    return manifest, examples


def calibrate(weights, cal):
    temperatures, thresholds, calibration = [], [], []
    for h in range(4):
        zs = [(logits(weights[h], xs[h]), ys[h]) for xs, ys, _ in cal]
        choices = (.5, .75, 1., 1.5, 2.)
        nll = {t: sum(-math.log(max(softmax(z, t)[y], 1e-15)) for z, y in zs) / len(zs)
               for t in choices}
        t = min(choices, key=lambda v: (nll[v], abs(v - 1)))
        ps = [(softmax(z, t), y) for z, y in zs]
        def evaluate(cut):
            misses, false_present = 0, 0
            for p, y in ps:
                pred = max(range(3), key=p.__getitem__)
                pred = 2 if p[pred] < cut else pred
                misses += int(pred != y)
                false_present += int(pred < 2 and y == 2)
            return misses, false_present
        # Penalize hallucinated present observations as two sensor errors.
        choices = (.50, .60, .70, .80, .90)
        by_cut = {cut: evaluate(cut) for cut in choices}
        cut = min(choices, key=lambda c: (sum(by_cut[c]), c))
        temperatures.append(t)
        thresholds.append(cut)
        calibration.append({"head": h, "nll_by_temperature": nll, "errors_and_false_present_by_cut": by_cut})
    return temperatures, thresholds, calibration


def evaluate(enc, examples):
    confusion = [[[0] * 3 for _ in range(3)] for _ in range(4)]
    fams = collections.defaultdict(lambda: [[0, 0] for _ in range(4)])
    brier = [0.] * 4
    for xs, ys, family in examples:
        for h, (x, y) in enumerate(zip(xs, ys)):
            p = softmax(logits(enc.weights[h], x), enc.temperature[h])
            j = max(range(3), key=p.__getitem__)
            j = j if p[j] >= enc.threshold[h] else 2
            confusion[h][y][j] += 1
            fams[family][h][0] += j == y
            fams[family][h][1] += 1
            brier[h] += sum((v - int(k == y)) ** 2 for k, v in enumerate(p))
    return {"rows": len(examples), "confusion_actual_by_decoded_0_1_missing": confusion,
            "by_family_correct_and_total": fams, "multiclass_brier": [v / len(examples) for v in brier]}


def local_audit():
    counts = collections.Counter()
    optimal = collections.defaultdict(set)
    # Verify wiring uses a single physically available bit, joint physical
    # reports/queries need not return an entire state. Test public rooms only.
    for world_id in range(8):
        for q in range(4):
            bits = (*world.bits(world_id), 1)
            assert world.sample_contact(world.LocalPort(bits[q])) == world.REPLIES[world_id][q]
            for other in range(8):
                if world.REPLIES[world_id][q] == world.REPLIES[other][q]:
                    assert world.sample_contact(world.LocalPort((*world.bits(other), 1)[q])) == bits[q]
                    counts["noninterference_pairs"] += 1
    for fam in world.FAMILIES:
        for k in range(8):
            layout = world.make_layout("cal", fam, k, world.CAL_KEY)
            moves = []
            for act in (0, 1, 2, 3):
                env = world.Episode(layout, 938 + k, "familiar", "fresh")
                p, a = env.observe()
                lengths = a["contact_distances"]
                for q in range(4):
                    assert (q in p["legal"]) == (lengths[q] <= 3)
                    if q in p["legal"]:
                        assert a["channels"][q]["payload"] == a["actual_contacts"][q]
                        assert a["actual_contacts"][q] == p["replies"][a["truth"]][q]
                    counts["menu_contact_checks"] += 1
                for row in p["losses"]:
                    if row.count(0) == 1:
                        optimal[fam].add(row.index(0))
                env.step(act)
                next_p = env.observe()[0]
                moves.append(tuple(next_p["position"]))
                counts["closed_loop_opportunities"] += 1
            counts["contexts_with_different_reached_positions"] += len(set(moves)) > 1
    for fam in world.FAMILIES:
        assert set((1, 2, 3)).issubset(optimal[fam]), (fam, optimal[fam])
    return {"counts": counts, "strictly_optimal_actions_in_public_catalogs": {f: sorted(v) for f, v in optimal.items()}}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--output-dir", type=Path, default=HERE)
    outdir = ap.parse_args().output_dir
    outdir.mkdir(parents=True, exist_ok=True)
    checkpoint = outdir / CHECKPOINT.name
    report_path = outdir / REPORT.name
    if checkpoint.exists() or report_path.exists():
        raise FileExistsError("public encoder artifacts already exist; refusing to replace them")
    t = time.monotonic()
    train_layouts, train = public_set("train", 32)
    cal_layouts, cal = public_set("cal", 16)
    for k in ("geometry_sha256", "asset_alias_sha256", "mechanic_instance_sha256"):
        a = {m[k] for m in train_layouts}
        b = {m[k] for m in cal_layouts}
        assert not (a & b), ("train/cal duplicate", k)
        if k != "asset_alias_sha256":
            assert len(a) == len(train_layouts) and len(b) == len(cal_layouts)
    built = time.monotonic()
    weights = [[[0.] * len(x) for _ in range(3)] for x in train[0][0]]
    order = list(range(len(train)))
    rng = random.Random(120521)
    for epoch in range(12):
        rng.shuffle(order)
        rate = .04 / (1 + .25 * epoch)
        for index in order:
            xs, ys, _ = train[index]
            for h, (x, y) in enumerate(zip(xs, ys)):
                w = weights[h]
                p = softmax(logits(w, x))
                for j in range(3):
                    delta = rate * ((j == y) - p[j])
                    for k, v in enumerate(x):
                        w[j][k] += delta * v
    trained = time.monotonic()
    temps, cuts, calibration = calibrate(weights, cal)
    enc = Encoder(weights, temps, cuts)
    model = {"format": "f4-sensor-linear-v1", "raster": [24, 24, 3], "classes": [0, 1, "missing"],
             "weights": weights, "temperature": temps, "threshold": cuts}
    report = {"command": "python3 audits/full_f4/d2/train_encoder.py", "input_fields":
              ["rgb", "prev_rgb", "messages", "prev_messages"], "train_layouts": train_layouts,
              "calibration_layouts": cal_layouts, "train_split_key": world.TRAIN_KEY,
              "calibration_split_key": world.CAL_KEY, "train": evaluate(enc, train),
              "calibration": evaluate(enc, cal), "selection": calibration,
              "local_and_closed_loop_audit": local_audit(), "temperature": temps, "threshold": cuts,
              "seconds_build_examples": built - t, "seconds_optimizer": trained - built,
              "seed": 120521, "epochs": 12, "sensor_supervision": "visible surface token after corruption",
              "optimizer_steps": 12 * len(train)}
    sample = world.Episode(world.make_layout("cal", "compound", 3, world.CAL_KEY), 123).observe()[0]
    latency = []
    for _ in range(100):
        start = time.perf_counter_ns()
        enc.predict(sample)
        latency.append(time.perf_counter_ns() - start)
    report["public_warm_predict_latency_median_ns"] = statistics.median(latency)
    report["seconds_total_through_metrics"] = time.monotonic() - t
    buf = (json.dumps(model, sort_keys=True, separators=(",", ":")) + "\n").encode()
    report["checkpoint_sha256"] = hashlib.sha256(buf).hexdigest()
    report["checkpoint_bytes"] = len(buf)
    with checkpoint.open("xb") as f:
        f.write(buf)
    with report_path.open("x") as f:
        json.dump(report, f, indent=2, sort_keys=True)
        f.write("\n")
    print(json.dumps({"weights": report["checkpoint_sha256"], "training_rows": len(train),
                      "calibration_rows": len(cal), "seconds": report["seconds_total_through_metrics"],
                      "local_checks": report["local_and_closed_loop_audit"]}, sort_keys=True))


if __name__ == "__main__":
    main()
