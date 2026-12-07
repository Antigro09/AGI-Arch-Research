"""D2 layout-paired analysis. All inferential resampling units are layouts."""
import argparse
from collections import Counter, defaultdict
from functools import lru_cache
import csv
import gzip
import io
import json
import math
from pathlib import Path
import random
from statistics import fmean, stdev

FAMILIES = ("compound", "fork", "inspection")
CONTROLS = ("joint", "single", "passive", "independent", "always")
ARMS = ("native", *CONTROLS, "ungrouped", "no_source", "oracle_symbols", "perfect")
METRICS = ("normalized", "wrong", "coverage", "absolute", "regret", "spend", "attempts",
           "absolute_plus_spend", "wrong_commitment", "excluded", "violation", "movement")
SIGNS = (-1, -1, 1, -1, -1, -1, -1, -1, -1, -1, -1, 1)
PRIMARY = (("familiar","fresh"), ("familiar","stale"), ("changed","fresh"), ("changed","stale"))
THRESHOLDS = (.05, -.01, -.01)
SEED = 44017
B = 2500
HORIZON = 4


def finite(x):
    x = float(x)
    if not math.isfinite(x):
        raise ValueError("nonfinite outcome")
    return x


def interval(xs):
    mean = fmean(xs)
    if len(xs) < 2:
        return dict(n=len(xs), mean=mean, sd=None, se=None, lower=None, upper=None, width=None)
    sd = stdev(xs)
    se = sd / math.sqrt(len(xs))
    delta = critical_t(len(xs)-1) * se
    return dict(n=len(xs), mean=mean, sd=sd, se=se, lower=mean-delta, upper=mean+delta, width=2*delta)


@lru_cache(None)
def critical_t(df):
    """Two-sided 95% Student t critical. Integrate in angle with integer-df recurrence."""
    def integral(theta):
        # I(k) = integral_0^theta cos(x)^k dx; w = atan(t/sqrt(df)).
        k = df-1
        sine, cosine = math.sin(theta), math.cos(theta)
        total = theta if k % 2 == 0 else sine
        for power in range(2 + k%2, k+1, 2):
            total = sine * cosine**(power-1)/power + (power-1)*total/power
        return total
    norm = integral(math.pi/2)
    a, b = 0.0, math.pi/2
    for _ in range(54):
        c = (a+b)/2
        if integral(c)/norm < .95:
            a = c
        else:
            b = c
    return math.sqrt(df)*math.tan((a+b)/2)


def source_rows(folder):
    with gzip.open(folder/"decisions.jsonl.gz", "rt") as f:
        for line in f:
            yield json.loads(line)


def compact_bytes(d):
    return len(json.dumps(d, sort_keys=True, separators=(",", ":")).encode())


def read(folder):
    layout = {}
    audit = defaultdict(Counter)
    conf = defaultdict(Counter)
    for r in source_rows(folder):
        family, idx, mode, mech, sensors, arm = (r[k] for k in ("family","index","mode","mechanics","sensors","arm"))
        if family not in FAMILIES or mode not in ("same","closed") or arm not in ARMS:
            raise ValueError(f"unexpected family/mode/arm {(family,mode,arm)}")
        tick = r["tick"]
        if tick not in range(HORIZON):
            raise ValueError(f"unexpected decision depth {tick}")
        key = (family, idx, mode, mech, sensors, arm)
        sums, mask = layout.get(key, ([0.]*len(METRICS), 0))
        if mask & (1 << tick):
            raise ValueError(f"duplicate tick {key} {tick}")
        action = r["action"]
        wrong = int(r["regret"] > 0)
        coverage = int(action != 0)
        if (wrong, coverage) != (r["wrong"], r["coverage"]):
            raise ValueError(f"wrong/coverage divergence {key}")
        moved = int(r["public"]["position"] != r["position_after"])
        absolute_plus_spend = r["absolute"] + r["spend"]
        aux = dict(absolute_plus_spend=absolute_plus_spend, wrong_commitment=wrong*coverage, movement=moved)
        for j, k in enumerate(METRICS):
            sums[j] += finite(aux[k] if k in aux else r[k])
        layout[key] = sums, mask | (1 << tick)
        c = audit[(family,mode,mech,sensors,arm,tick)]
        c["opportunities"] += 1
        c["action_"+str(action)] += 1
        c["attempts"] += r["attempts"]
        c["spend"] += r["spend"]
        c["cost_plus_excess"] += r["regret"]+r["spend"]
        c["wrong"] += wrong
        c["wrong_committed"] += wrong*coverage
        c["coverage"] += coverage
        c["excluded"] += r["excluded"]
        c["violation"] += bool(r["violation"])
        c["position_displacements"] += moved
        c["public_json_bytes"] += compact_bytes(r["public"])
        for duration_name in ("wall_ns", "policy_ns", "observe_and_infer_ns"):
            c[duration_name + "_total"] += r[duration_name]
        c["corrupt_payload"] += bool(r["corrupt_payload"])
        c["unavailable"] += bool(r["unavailable"])
        c["setup_charges"] += r["public"]["acquisition"]["price"]
        for req in r["requests"]:
            c["checks_type_"+str(req["q"])] += 1
            if not req["delivered"]:
                c["erased"] += 1
                c["erasure_price"] += req["price"]
        for j, val in enumerate(r["confidence"]):
            if val is not None:
                conf[(family,mode,mech,sensors,arm,tick)][f"sensor{j}_sum"] += finite(val)
                conf[(family,mode,mech,sensors,arm,tick)][f"sensor{j}_n"] += 1
    for k,(sums,mask) in layout.items():
        if mask != (1<<HORIZON)-1:
            raise ValueError(f"incomplete tick cluster {k} {mask}")
        layout[k] = [v/HORIZON for v in sums]
    return layout, [dict(family=k[0], mode=k[1], mechanics=k[2], sensors=k[3], arm=k[4], tick=k[5],
                         **stats, **conf[k]) for k,stats in sorted(audit.items())]


def deltas(a, b):
    return [sign*(x-y) for sign, x, y in zip(SIGNS, a, b)]


def compare(layout, primary_cells, pilot):
    index = defaultdict(set)
    for family, idx, mode, mech, sensor, arm in layout:
        index[(family,mode,mech,sensor)].add(idx)
    cell_rows, aggregate, series, raw = [], [], {}, []
    for (f,mode,m,s), ids in sorted(index.items()):
        ids = sorted(ids)
        for arm in ARMS:
            values = [layout[f,i,mode,m,s,arm] for i in ids]
            arm_means = dict(zip(METRICS, map(fmean, zip(*values))))
            raw.append(dict(family=f,mode=mode,mechanics=m,sensors=s,arm=arm,layouts=len(ids),mean=arm_means))
            if arm != "native":
                samples = [deltas(layout[f,i,mode,m,s,"native"],v) for i,v in zip(ids,values)]
                cell_rows.append(dict(family=f,mode=mode,mechanics=m,sensors=s,control=arm,
                                      metrics={k:interval(x) for k,x in zip(METRICS,zip(*samples))}))
    for f in FAMILIES:
        ids = sorted(index[(f,"same",*primary_cells[0])])
        if len(ids)<2 or (not pilot and len(ids)!=100):
            raise ValueError(f"unexpected primary layout count {f} {len(ids)}")
        for mode in ("same","closed"):
            for cell in primary_cells:
                if set(ids) != index[(f,mode,*cell)]:
                    raise ValueError(f"unbalanced primary family/mode/cell {f} {mode} {cell}")
            for arm in ARMS[1:]:
                samples = []
                for i in ids:
                    contrasts = [deltas(layout[(f,i,mode,*c,"native")], layout[(f,i,mode,*c,arm)])
                                 for c in primary_cells]
                    samples.append([fmean(v) for v in zip(*contrasts)])
                aggregate.append(dict(family=f,mode=mode,control=arm,
                                      metrics={k:interval(x) for k,x in zip(METRICS,zip(*samples))}))
                if mode=="same" and arm in CONTROLS:
                    for j in range(3):
                        series[f,arm,METRICS[j]] = [row[j] for row in samples]
    return series, raw, cell_rows, aggregate


def simultaneous(series):
    stats = {k:interval(v) for k,v in series.items()}
    centered = {}
    for key, values in series.items():
        mn,se = stats[key]["mean"], stats[key]["se"]
        if se != 0:
            centered[key] = [(v-mn)/se for v in values]
    rng = random.Random(SEED)
    maxima = []
    for _ in range(B):
        maximum = 0.
        for f in FAMILIES:
            n = len(series[f, CONTROLS[0], METRICS[0]])
            draw = [rng.randrange(n) for _ in range(n)]
            for arm in CONTROLS:
                for k in METRICS[:3]:
                    centered_sample = centered.get((f,arm,k))
                    if centered_sample is not None:
                        deviation = abs(sum(centered_sample[i] for i in draw)/n)
                        maximum = max(maximum, deviation)
        maxima.append(maximum)
    critical = sorted(maxima)[math.ceil(.95*B)-1]
    records = []
    for f in FAMILIES:
        for arm in CONTROLS:
            estimates = {}
            for k, threshold in zip(METRICS[:3],THRESHOLDS):
                summary = stats[f,arm,k]
                mn = summary["mean"]
                half = critical*summary["se"]
                estimates[k] = dict(n=summary["n"], mean=mn, sd=summary["sd"], se=summary["se"],
                                    lower=mn-half, upper=mn+half, width=2*half,
                                    threshold=threshold, clears=mn-half > threshold,
                                    projected_halfwidth_n100=critical*summary["sd"]/10)
            records.append(dict(family=f,control=arm,metrics=estimates,
                                joint_gate=all(e["clears"] for e in estimates.values())))
    return critical, records


def serialize_csv(records):
    if not records:
        return ""
    fields = list(dict.fromkeys(k for row in records for k in row))
    stream = io.StringIO(newline="")
    writer = csv.DictWriter(stream, fieldnames=fields)
    writer.writeheader()
    writer.writerows(records)
    return stream.getvalue()


def put(path, body):
    raw = body.encode()
    if path.exists():
        if path.read_bytes() != raw:
            raise ValueError(f"existing results differ at {path}")
    else:
        with path.open("xb") as f:
            f.write(raw)


def flatten_comp(records):
    for entry in records:
        ident = {k:v for k,v in entry.items() if k != "metrics"}
        for k,values in entry["metrics"].items():
            yield dict(**ident, metric=k, **values)


def md_report(data, pilot):
    ex = data["execution"]
    s = data["simultaneous"]
    mark = "Public pilot" if pilot else "Held-out evaluation"
    lines = [f"# D2 {mark.lower()}", "",
             f"{ex['counts']['layouts']:,} layouts contributed {ex['counts']['decisions']:,} decision records. "
             f"The three primary outcomes are normalized oracle excess plus price, wrong-action rate and coverage. "
             f"Positive differences favor native on these outcomes. An interval is simultaneous across all "
             f"{len(s)*3} primary comparisons. The familywise critical value was {data['max_t_critical']:.4f}.",
             ""]
    if pilot:
        pr = data["pilot_projection"]
        lines += [f"The public familiar-mechanics pilot projected {pr['projected_run_seconds']:.2f} seconds for "
                  f"{pr['official_decisions']:,} official records at observed throughput. "
                  f"At 100 layouts per family, projected simultaneous half-widths for normalized loss "
                  f"range from {pr['normalized_halfwidth_range_at_n100'][0]:.4f} to "
                  f"{pr['normalized_halfwidth_range_at_n100'][1]:.4f}. "
                  "These widths use public variability and do not cover mechanics-transfer uncertainty.", ""]
    else:
        lines += [f"**Superiority gate {data['performance_gate']}**. "
                  f"{sum(c['joint_gate'] for c in s)} of {len(s)} family/control comparisons cleared all three lower limits. "
                  "The minimum normalized benefit is 0.05 and the quality and coverage tolerances are 0.01.", ""]
    lines += ["| Family | Comparison arm | Normalized benefit [95%] | Wrong-action reduction [95%] | Coverage difference [95%] |",
              "| --- | --- | ---: | ---: | ---: |"]
    for entry in s:
        cells=[]
        for k in METRICS[:3]:
            z=entry["metrics"][k]
            cells.append(f"{z['mean']:.3f} [{z['lower']:.3f}, {z['upper']:.3f}]")
        lines.append("| "+" | ".join([entry["family"],entry["control"],*cells])+" |")
    lines += ["","Each layout contributes one equally weighted mean of its four fixed decision depths per cell. "
              "Each primary cell has the same weight. A wrong action incurs excess task loss, including when waiting incurs excess loss. "
              "Wrong commitments additionally require action 1–3. Coverage counts action 1–3.",
              "",
              "The paired tables report cell-specific and closed-loop effects on oracle excess, price, absolute task cost, "
              "wrong commitments, coverage, exclusions and realized movements. Same-mode movement follows the shared reference path. "
              "Closed-loop paths follow each arm's own actions. Each supplementary interval is a two-sided pointwise "
              "Student t interval on layout differences. Its width is upper minus lower.",
              "",
              "[Every factorial and stress-cell comparison](paired_cells.csv) · "
              "[Primary cells pooled by mode, including closed-loop costs](paired_modes.csv) · "
              "[Per-arm absolute outcome levels](arm_levels.csv) · [Depth, actions, charges, bytes and timing](by_depth.csv) · "
              "[Complete estimates, bounds and execution metadata](analysis.json)"]
    return "\n".join(lines)+"\n"


def analyze(folder, pilot, elapsed=None):
    folder = Path(folder)
    execution = json.loads((folder/"execution.json").read_text())
    if bool(execution["public_pilot"]) != pilot:
        raise ValueError("input run type mismatches requested analysis")
    layout, depths = read(folder)
    if execution["counts"]["decisions"] != sum(x["opportunities"] for x in depths):
        raise ValueError("execution count disagrees with loaded decisions")
    primary_cells = PRIMARY[:2] if pilot else PRIMARY
    series, raw, cells, modes = compare(layout, primary_cells, pilot)
    critical, estimates = simultaneous(series)
    data = dict(execution=execution, design=dict(primary_cells=primary_cells,horizon=HORIZON,
        bootstrap_replicates=B, random_seed=SEED, bootstrap_draw_order="replicate, alphabetical family, layout draw",
        denominator="maximum excess in the public per-opportunity loss table",
        statistics="fixed original layout SE; 95% nearest-rank maximum absolute studentized mean shift, 45 primary contrasts",
        supplementary="paired layout Student t, pointwise 95%; centered contrasts control minus native except coverage/movement native minus control",
        metric_order=METRICS, thresholds=THRESHOLDS),max_t_critical=critical,simultaneous=estimates)
    data["performance_gate"] = "PUBLIC ONLY" if pilot else ("PASS" if all(e["joint_gate"] for e in estimates) else "UNMET")
    if pilot:
        official_decisions = 3*(100*4+20*5)*2*4*len(ARMS)
        secs = execution["wall_s"] if elapsed is None else elapsed
        widths = [r["metrics"]["normalized"]["projected_halfwidth_n100"] for r in estimates]
        data["pilot_projection"] = dict(official_decisions=official_decisions,official_layouts_per_family=100,
            projected_run_seconds=secs*official_decisions/execution["counts"]["decisions"],
            normalized_halfwidth_range_at_n100=[min(widths),max(widths)],runtime_includes="data generation only")
    data.update(arm_levels=raw, cell_contrasts=cells, mode_aggregate_contrasts=modes, depth=depths)
    put(folder/"paired_cells.csv", serialize_csv(list(flatten_comp(cells))))
    put(folder/"paired_modes.csv", serialize_csv(list(flatten_comp(modes))))
    put(folder/"by_depth.csv", serialize_csv(depths))
    put(folder/"arm_levels.csv", serialize_csv([{**{k:v for k,v in r.items() if k!="mean"},**r["mean"]} for r in raw]))
    put(folder/"analysis.json", json.dumps(data, sort_keys=True, separators=(",",":"))+"\n")
    put(folder/"ANALYSIS.md", md_report(data,pilot))
    print(json.dumps({k:data[k] for k in ("max_t_critical","performance_gate","pilot_projection") if k in data}, sort_keys=True))
    return data


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument("--pilot",action="store_true")
    parser.add_argument("--elapsed-seconds", type=float)
    args = parser.parse_args()
    analyze(args.directory,args.pilot,args.elapsed_seconds)
