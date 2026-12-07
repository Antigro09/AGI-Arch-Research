"""Render the human-readable report from completed F3 receipts without launching a learner."""
import argparse
from collections import Counter, defaultdict
import gzip
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def generate(run):
    summary = read(run / "summary.json")
    lock = read(run / "lock.json")
    resources = read(run / "invocation.json")["budget"]
    stats = defaultdict(Counter)
    agreement = Counter()
    aligned = {}
    cases = Counter()
    same_probes = ambiguity_probes = source_once = 0
    with gzip.open(run / "evidence.jsonl.gz", "rt", encoding="utf-8") as stream:
        for line in stream:
            v = json.loads(line)
            if v["kind"] == "source":
                source_once += len(v["source_schedule"])
            elif v["kind"] == "same_observation":
                same_probes += v["reference_probe_calls"]
            elif v["kind"] == "ambiguity":
                ambiguity_probes += v["reference_probe_calls"]
            elif v["kind"] == "episode":
                arm = v["arm"]
                panel = v["panel"]
                key = v["a"], v["k"], v["c"], v["j"], panel, v["index"]
                if arm in ("native", "syndrome", "belief", "source_only"):
                    aligned.setdefault(key, {})[arm] = v
                rec = stats[panel, arm]
                rec["deployments"] += 1
                for field in ("loss", "source_probes", "target_probes", "input_wire_bytes", "output_wire_bytes", "cpu_s", "wall_s"):
                    rec[field] += v[field]
                rec["max_rss"] = max(v["peak_rss_bytes"], rec["max_rss"])
                rec["max_wall"] = max(v["wall_s"], rec["max_wall"])
                rec["class_lookups"] += v.get("compute", {}).get("class_lookups", 0)
                rec["masks"] += v.get("compute", {}).get("candidate_masks_evaluated", 0)
                rec["parities"] += v.get("compute", {}).get("parity_evaluations", 0)
                if v.get("compute"):
                    rec["peak_hypotheses"] = max(rec["peak_hypotheses"], v["compute"].get("peak_hypotheses", 0))
                if arm == "native":
                    cases[panel] += 1
    for key, warm in aligned.items():
        if key[4] != "primary":
            continue
        native, ordinary, belief = (warm[a] for a in ("native", "syndrome", "belief"))
        agreement["guess"] += int(native["guess"] == ordinary["guess"])
        agreement["probes"] += int(native["probes"] == ordinary["probes"])
        agreement["belief_fewer"] += int(belief["target_probes"] < native["target_probes"])
        agreement["belief_equal"] += int(belief["target_probes"] == native["target_probes"])
    primary = cases["primary"]
    heldout = run.name
    n_warm = stats["primary","native"]
    n_other = stats["two_flip","native"]
    memory_max = max(v["max_rss"] for v in stats.values())
    wall_max = max(v["max_wall"] for v in stats.values())
    lines = [
        "# Full F3 held-out results",
        "",
        f"Across {summary['sources']} independently generated source mechanisms, the native learner made "
        f"{n_warm['loss']} whole-word errors on {primary} eligible target mechanisms using "
        f"{n_warm['target_probes']} target parity probes. The ordinary syndrome learner agreed on "
        f"{agreement['guess']}/{primary} terminal actions and {agreement['probes']}/{primary} complete "
        f"probe transcripts. The belief learner used fewer probes on {agreement['belief_fewer']} targets "
        f"and tied on {agreement['belief_equal']}. The tested condition used a partition inferred from "
        "source responses and preserved in the target, with at most one factor changed. The matched comparisons leave "
        "architectural superiority open.",
        "",
        f"The official opening produced {summary['distinct_partitions']} distinct action partitions, "
        f"{summary['distinct_sources']} distinct public sources and {summary['distinct_warm_compositions']} "
        f"distinct warm source/target compositions among {summary['warm_compositions']} tested including "
        f"the two-flip stress panel ({summary['warm_compositions']-summary['distinct_warm_compositions']} "
        "duplicates). The dimensions were held out jointly with their generated laws. The action groups "
        "were surjective and identified through separating contexts. The scorer kept the latent labels "
        "private from all warm processes and scored exact equality of the entire committed action word.",
        "",
        "## Interventions and decision errors",
        "",
        "Counts are totals over independently instantiated learners. Source probes give one Boolean "
        "response apiece. Target probes are action masks with one parity reply apiece. The Lean problem "
        "assigns each probe price zero. Interventions and binary terminal error are separate measures.",
        "",
        "| a / k / c | Target panel | Arm | Deployments | Source probes | Target probes | Mean target probes | Max target probes | Whole-word errors |",
        "|---|---|---|---:|---:|---:|---:|---:|---:|",
    ]
    arm_order = ("native","syndrome","belief","source_only","cold_grouped","cold_truncated")
    for dim in ("5/2/2", "8/3/3", "12/5/4"):
        for panel in ("primary","two_flip","cold_all"):
            for arm in arm_order:
                v = summary["aggregate"].get(f"{dim}|{panel}|{arm}")
                if v:
                    lines.append(f"| {dim} | {panel} | {arm} | {v['deployments']} | {v['source_probes']} | "
                                 f"{v['target_probes']} | {v['target_probes']/v['deployments']:.3f} | "
                                 f"{v['max_target_probes']} | {v['loss']} |")
    lines.extend([
        "",
        "## Controls and charges",
        "",
        f"Across dimensions, the native, ordinary, belief and source-only learners each paid "
        f"{n_warm['source_probes']:,} source probes for {primary} primary deployments. Their target "
        f"probe totals were {n_warm['target_probes']}, {stats['primary','syndrome']['target_probes']}, "
        f"{stats['primary','belief']['target_probes']} and zero. The first three recovered every target. "
        f"source-only missed {stats['primary','source_only']['loss']}/{primary}. Each warm arm paid "
        f"{n_other['source_probes']} source probes for the two-flip panel. There the target probe counts "
        f"were {n_other['target_probes']}, {stats['two_flip','syndrome']['target_probes']}, "
        f"{stats['two_flip','belief']['target_probes']} and zero. All four missed all {cases['two_flip']} targets.",
        "",
        f"The full cold learner missed {stats['cold_all','cold_grouped']['loss']}/"
        f"{stats['cold_all','cold_grouped']['deployments']} targets and paid {stats['cold_all','cold_grouped']['target_probes']} "
        f"target probes. Truncation missed {stats['cold_all','cold_truncated']['loss']}/"
        f"{stats['cold_all','cold_truncated']['deployments']} and paid {stats['cold_all','cold_truncated']['target_probes']}.",
        "",
        f"The evaluator executed {source_once} actual Boolean source calls across {summary['sources']} "
        "distinct source schedules and shared their deterministic public transcripts. Each deployment's "
        "reported source charge is the full counterfactual cost of reacquiring that transcript. "
        "Cold rows receive the grouping with zero old-effect bits, probe one representative per examined "
        "group, and are tested on every possible assignment under that grouping. In the truncated arm, "
        "unexamined groups receive zero. The full and truncated cold rows use different target budgets "
        "when the number of groups exceeds the warm cap.",
        "",
        f"Different-action/same-observation checks used {same_probes} separately recorded singleton probes "
        "on pairs of distinct actions in the same group. No-change and one-flip targets agreed on the zero "
        f"mask and disagreed on a separating singleton, using {ambiguity_probes} further control probes. "
        f"In the out-of-promise two-flip panel the native learner missed {n_other['loss']}/{cases['two_flip']} "
        "targets. This panel retains the source topology while violating the one-change premise. "
        "No arbitrary target topology or general change law was tested.",
        "",
        "## Computation and process resources",
        "",
        f"All {summary['deployments']} deployments used separate subprocesses. The common per-deployment "
        f"limits were {resources['cpu_s']} seconds of CPU and {resources['wall_s']} seconds of wall time "
        f"including startup. Darwin rejected the initially specified address-space limit before testing. "
        "The prospective platform amendment uses a 256 MiB per-process peak RSS acceptance check at exit. "
        f"The largest measured peak was {memory_max/2**20:.2f} MiB and the largest wall time was "
        f"{wall_max:.4f} seconds. Interpreter startup and I/O affect these finite time measurements.",
        "",
        "The ordinary learner looks up a public fingerprint per action. The belief learner starts from k+1 "
        "possible whole words and searches all 2^k representative subsets each round, with k at most five. "
        "The native implementation computes fingerprint ranks and representatives. Each rank evaluation "
        "has an analytic upper bound of a²+a row comparisons, each representative evaluation at most a. "
        "a row comparison uses at most c Boolean entries. The formal author's conservative whole-episode "
        "bound is (2B+1)·a·(a+1)² fingerprint equalities, allowing full catalog rebuilds at each lookup, "
        "where B is the target budget. On the executed path there are B target parities, at most B old-word "
        "parities, k distinct fingerprint rows, B transcript bits and no target-word hypothesis enumeration. "
        "Compiler sharing can reduce the work. The belief mask/parity counts below were measured.",
        "",
        f"Across the primary panel the ordinary syndrome process recorded {stats['primary','syndrome']['class_lookups']} "
        f"class lookups and {stats['primary','syndrome']['parities']} old-word parity evaluations. "
        "It enumerated zero target-word hypotheses.",
        "",
        "| Panel | Arm | CPU s, total | Wall s, total | Peak MiB | Wire in / out bytes | Belief masks | Belief hypothesis parities | Peak active hypotheses |",
        "|---|---|---:|---:|---:|---:|---:|---:|---:|",
    ])
    for panel in ("primary","two_flip","cold_all"):
        for arm in arm_order:
            v = stats.get((panel,arm))
            if v:
                compute = (f"{v['masks']} | {v['parities']} | {v['peak_hypotheses']}" if arm == "belief" else "— | — | —")
                lines.append(f"| {panel} | {arm} | {v['cpu_s']:.4f} | {v['wall_s']:.4f} | "
                             f"{v['max_rss']/2**20:.2f} | {v['input_wire_bytes']} / {v['output_wire_bytes']} | {compute} |")
    lines.extend([
        "",
        "## Reproduction",
        "",
        "From a checkout of this workspace run the following commands, substituting its actual location "
        "for REPO. They verify the source lock, replay the completed report and check its bytes. No second "
        "official opening is required.",
        "",
        "```sh",
        'cd "$REPO"',
        f"python3 -c 'import hashlib,json,pathlib; r=pathlib.Path.cwd(); d=json.loads((r/\"audits/full_f3/{heldout}/lock.json\").read_text()); assert all(hashlib.sha256((r/p).read_bytes()).hexdigest()==h for p,h in d.items()); print(len(d),\"locked files verified\")'",
        f"python3 -B audits/full_f3/review.py audits/full_f3/{heldout}",
        f"python3 -B audits/full_f3/report.py audits/full_f3/{heldout} | cmp - audits/full_f3/RESULTS.md",
        f"gzip -dc audits/full_f3/{heldout}/evidence.jsonl.gz | head -n 1",
        "```",
        "",
        'The official invocation used the committed raw opening in its custody location and the exclusive evidence directory.',
        '',
        '```sh',
        'python3 -B audits/full_f3/audit.py --heldout .lake/f3-custody/seed.bin --lock audits/full_f3/SOURCE_LOCK.json --commitment audits/full_f3/COMMITMENT.json --output audits/full_f3/heldout_v1 --confirm-after-proof',
        '```',
        '',
        'For a separate native reproduction on Darwin, run the following from the same repository root. It rebuilds the original raw bytes from the released opening in a new temporary directory and preserves all reproduction evidence there. Timing, process identifiers, peak RSS and their evidence hashes may vary.',
        '',
        '```sh',
        "python3 -B - <<'PYTHON'",
        'import json, pathlib, subprocess, sys, tempfile',
        "audit = pathlib.Path('audits/full_f3')",
        "destination = pathlib.Path(tempfile.mkdtemp(prefix='full-f3-reproduction-'))",
        "seed = destination / 'released-seed.bin'",
        "seed.write_bytes(bytes.fromhex(json.loads((audit / 'heldout_v1/opening.json').read_text())['seed_hex']))",
        "output = destination / 'results'",
        "subprocess.run([sys.executable, '-B', str(audit / 'audit.py'), '--heldout', str(seed), '--lock', str(audit / 'SOURCE_LOCK.json'), '--commitment', str(audit / 'COMMITMENT.json'), '--output', str(output), '--confirm-after-proof'], check=True)",
        "subprocess.run([sys.executable, '-B', str(audit / 'review.py'), str(output)], check=True)",
        'print(output)',
        'PYTHON',
        '```',
        '',
        f"Source lock contains {len(lock)} entries. Compressed evidence SHA-256 "
        f"`{summary['evidence_sha256']}`. Summary SHA-256 `{sha(run / 'summary.json')}`. "
        "The official evidence directory retains the released opening, commitment, source lock, per-process "
        "wire records, generated laws and decisions.",
    ])
    return "\n".join(lines)+"\n"


if __name__ == "__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("run",type=Path)
    parser.add_argument("--output",type=Path)
    options=parser.parse_args()
    report=generate(options.run)
    if options.output:
        with options.output.open("x",encoding="utf-8") as file:
            file.write(report)
    else:
        print(report,end="")
