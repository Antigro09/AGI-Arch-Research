"""Frozen Full F3 scorer, process driver and aggregate report. See PROTOCOL.md."""

import argparse
from collections import Counter, defaultdict
from datetime import datetime, timezone
import gzip
import hashlib
import hmac
import itertools
import json
import os
from pathlib import Path
import platform
import re
import resource
import select
import subprocess
import sys
import tempfile
import time


HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
BINARY = ROOT / ".lake/frontier-proofs/bin/f3audit"
DIMS = ((5, 2, 2), (8, 3, 3), (12, 5, 4))
PUBLIC_DIMS = ((4, 2, 1), (6, 3, 2))
PUBLIC_KEY = hashlib.sha256(b"full-f3-public-process-rehearsal").digest()
WARM = ("native", "syndrome", "belief", "source_only")
COLD = ("cold_grouped", "cold_truncated")
WALL = 5
RSS = 256 * 1024**2


def require(condition, message):
    if not condition:
        raise ValueError(message)


def new_json(path, data):
    with path.open("x", encoding="utf-8") as out:
        json.dump(data, out, indent=2, sort_keys=True)
        out.write("\n")


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8"))


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def sources():
    required = {HERE / name for name in ("PROTOCOL.md", "DARWIN_RESOURCE_AMENDMENT.md", "COMMITMENT.json", "audit.py", "ordinary.py")}
    required.update(ROOT / name for name in ("lakefile.toml", "lakefile.proofs.toml", "lean-toolchain", "lake-manifest.json"))
    required.add(BINARY)
    pending = list((ROOT / "src").glob("F3*.lean"))
    while pending:
        path = pending.pop()
        if path in required:
            continue
        required.add(path)
        for line in path.read_text().splitlines():
            if line.startswith("import "):
                for module in line.split()[1:]:
                    dep = ROOT / "src" / (module.replace(".", "/") + ".lean")
                    if dep.is_file():
                        pending.append(dep)
    return {str(path.relative_to(ROOT)): digest(path) for path in sorted(required)}


def mechanism(key, dims, j):
    a, k, c = dims
    def draw(label, bound):
        for counter in itertools.count():
            message = f"full-f3-v1|{a}|{k}|{c}|{j}|{label}|{counter}".encode("ascii")
            x = int.from_bytes(hmac.digest(key, message, "sha256"), "big")
            if x < ((1 << 256) // bound) * bound:
                return x % bound

    def shuffle(items, name):
        items = list(items)
        for i in reversed(range(1, len(items))):
            r = draw(f"{name}-{i}", i + 1)
            items[i], items[r] = items[r], items[i]
        return items

    labels = shuffle(range(k), "labels")
    sig = shuffle(range(2**c), "signatures")[:k]
    occupancy = list(range(k)) + [draw(f"extra-{i}", k) for i in range(a-k)]
    group = [labels[x] for x in shuffle(occupancy, "actions")]
    return {"labels": labels, "group": group, "signatures": sig, "old": draw("old", 2**k)}


def expand(group, word):
    return sum(((word >> group[x]) & 1) << x for x in range(len(group)))


def acquire(dims, private):
    a, k, c = dims
    trace, rows = [], []

    def source_probe(x, context):
        factor = private["group"][x]
        if context is None:
            value = (private["old"] >> factor) & 1
        else:
            value = (private["signatures"][factor] >> context) & 1
        trace.append([x, context, value])
        return value

    for x in range(a):
        previous = source_probe(x, None)
        signature = sum(source_probe(x, index) << index for index in range(c))
        rows.append((previous, signature))
    require(len(trace) == a*(c+1), "source accounting")
    names = {}
    classes = [names.setdefault(signature, len(names)) for _, signature in rows]
    require(len(names) == k, "nonseparating source")
    for x, y in itertools.product(range(a), repeat=2):
        require((classes[x] == classes[y]) == (private["group"][x] == private["group"][y]),
                "public action class mismatch")
    return trace, rows, classes


def public_reply(action_word, mask):
    # Coordinate-level reference procedure; independent of the learners' parity implementation.
    value = 0
    for coord in range(action_word.bit_length()):
        if (action_word >> coord) & (mask >> coord) & 1:
            value = 1 - value
    return value


def cpu_limit():
    resource.setrlimit(resource.RLIMIT_CPU, (WALL, WALL))


def trial(arm, dims, rows, classes, target, budget, output):
    a, k, c = dims
    native = arm == "native"
    cmd = ([str(BINARY)] if native else [sys.executable, "-I", "-B", str(HERE / "ordinary.py"), arm])
    cmd += list(map(str, (*dims, budget)))
    initial = ([str(group) for group in classes] if arm in COLD else [f"{old} {sig}" for old, sig in rows])
    input_lines = list(initial)
    output_lines, probes = [], []
    start = time.monotonic()
    end = start + WALL
    receipt = {"arm": arm, "argv": cmd, "source_probes": 0 if arm in COLD else a*(c+1),
               "provided_grouping_bits_upper": a*(k-1).bit_length() if arm in COLD else 0,
               "source_reply_bits": 0 if arm in COLD else a*(c+1), "target_budget": budget,
               "input_lines": input_lines, "output_lines": output_lines, "probes": probes,
               "deadline_s": WALL, "cpu_limit_s": WALL, "rss_limit_bytes": RSS}
    output["receipt"] = receipt
    with tempfile.TemporaryDirectory() as cwd:
        with subprocess.Popen(cmd, cwd=cwd, env={"PATH": "/usr/bin:/bin", "LANG": "C"},
                              close_fds=True, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                              stderr=subprocess.PIPE, bufsize=0, preexec_fn=cpu_limit) as proc:
            receipt["pid"] = proc.pid
            buffer = b""
            def read_line():
                nonlocal buffer
                while b"\n" not in buffer:
                    timeout = end - time.monotonic()
                    if timeout <= 0 or not select.select([proc.stdout], [], [], timeout)[0]:
                        raise TimeoutError("learner exceeded common wall deadline")
                    piece = os.read(proc.stdout.fileno(), 4096)
                    require(bool(piece) and len(buffer) <= 4096, "truncated or oversized learner output")
                    buffer += piece
                line, buffer = buffer.split(b"\n", 1)
                return line.decode("ascii")

            try:
                proc.stdin.write(("\n".join(initial) + "\n").encode("ascii"))
                while True:
                    line = read_line()
                    output_lines.append(line)
                    parsed = re.fullmatch(r"(PROBE|COMMIT) (0|[1-9][0-9]*)", line)
                    require(parsed is not None, "malformed learner action")
                    op, number = parsed[1], int(parsed[2])
                    require(number < 2**a, "action beyond public action space")
                    if op == "COMMIT":
                        guess = number
                        break
                    require(len(probes) < budget, "target budget overrun")
                    reply = public_reply(target, number)
                    probes.append([number, reply])
                    input_lines.append(str(reply))
                    proc.stdin.write(f"{reply}\n".encode("ascii"))
                proc.stdin.close()
                while True:
                    done, status, usage = os.wait4(proc.pid, os.WNOHANG)
                    if done:
                        proc.returncode = os.waitstatus_to_exitcode(status)
                        break
                    if time.monotonic() >= end:
                        raise TimeoutError("learner did not terminate on time")
                    time.sleep(0.0005)
                elapsed = time.monotonic() - start
                rss = usage.ru_maxrss if sys.platform == "darwin" else usage.ru_maxrss * 1024
                err = proc.stderr.read().decode("utf-8")
                receipt.update(exit=proc.returncode, peak_rss_bytes=rss, wall_s=elapsed,
                               cpu_s=usage.ru_utime+usage.ru_stime, stderr=err, guess=guess,
                               loss=int(guess != target), target_probes=len(probes),
                               target_reply_bits=len(probes), target_mask_bits=a*len(probes),
                               input_wire_bytes=sum(len(x)+1 for x in input_lines),
                               output_wire_bytes=sum(len(x)+1 for x in output_lines))
                require(proc.returncode == 0 and not buffer and not proc.stdout.read(), "abnormal learner termination")
                require(rss <= RSS and elapsed <= WALL, "resource acceptance limit exceeded")
                if native:
                    require(not err, "unexpected native stderr")
                    # Bounds per evaluation from the locked f3Rank/f3Representative definitions.
                    # Compiled sharing can reduce these bounds; do not count them as observed work.
                    receipt["native_analytic"] = {
                        "source_feature_bits": a*c, "classes": k, "syndrome_bits": budget,
                        "row_equalities_per_rank_upper": a*a + a,
                        "row_equalities_per_representative_upper": a,
                        "bool_comparisons_per_row_equality_upper": c,
                        "source_word_parity_queries_on_executed_path": len(probes),
                    }
                else:
                    receipt["compute"] = json.loads(err)
                return receipt
            finally:
                if proc.returncode is None:
                    proc.kill()
                    _, status, _ = os.wait4(proc.pid, 0)
                    proc.returncode = os.waitstatus_to_exitcode(status)


def run(directory, key, dims_list, source_count, public):
    require(platform.system() == "Darwin", "reviewed wait4 RSS convention is Darwin")
    require(len(key) == 32, "invalid seed length")
    measures = defaultdict(Counter)
    partitions, unique_sources, compositions = set(), set(), set()
    tuples = 0
    episode_count = 0
    controls = 0
    failed_criteria = []
    stream_path = directory / "evidence.jsonl.gz"

    def emit(kind, values):
        trace.write(json.dumps({"kind": kind, **values}, separators=(",", ":")) + "\n")
        trace.flush()

    with gzip.open(stream_path, "xt", encoding="utf-8") as trace:
        for dims in dims_list:
            a, k, c = dims
            for j in range(source_count):
                tag = {"a": a, "k": k, "c": c, "j": j}
                source = mechanism(key, dims, j)
                schedule, rows, classes = acquire(dims, source)
                group, old = source["group"], source["old"]
                warm_cap = k.bit_length()
                partitions.add((dims, tuple(classes)))
                unique_sources.add((dims, tuple(classes), tuple(rows)))
                emit("source", {**tag, "latent": source, "source_schedule": schedule,
                                "public_rows": rows, "class_by_action": classes})
                x, y = next((x, y) for x in range(a) for y in range(x+1, a) if classes[x] == classes[y])
                change = source["labels"][0]
                split_mask = 1 << group.index(change)
                matched_pair = [expand(group, old), expand(group, old ^ (1 << change))]
                challenge = [{"mask": mask, "replies": [public_reply(word, mask) for word in matched_pair]}
                             for mask in (0, split_mask)]
                require(challenge[0]["replies"][0] == challenge[0]["replies"][1] and
                        challenge[1]["replies"][0] != challenge[1]["replies"][1], "ambiguity witness")
                emit("ambiguity", {**tag, "worlds": matched_pair, "probes": challenge,
                                   "reference_probe_calls": 4})
                controls += 4
                experiments = [("primary", 0, old)] + [("primary", i+1, old ^ (1 << i)) for i in range(k)]
                wrong = old ^ (1 << change) ^ (1 << source["labels"][1])
                experiments.append(("two_flip", 0, wrong))
                experiments.extend(("cold_all", i, i) for i in range(2**k))
                cold_misses = 0
                for panel, index, factor_bits in experiments:
                    episode = {**tag, "panel": panel, "index": index, "factor_bits": factor_bits}
                    target = expand(group, factor_bits)
                    episode["truth"] = target
                    if panel != "cold_all":
                        tuples += 1
                        compositions.add((dims, tuple(rows), tuple(classes), target))
                    singleton_replies = [public_reply(target, 1 << action) for action in (x,y)]
                    require(singleton_replies[0] == singleton_replies[1], "equivalent-action witness")
                    emit("same_observation", {**episode, "actions": [x,y], "replies": singleton_replies,
                                             "reference_probe_calls": 2})
                    controls += 2
                    for arm in (COLD if panel == "cold_all" else WARM):
                        cap = k if arm == "cold_grouped" else warm_cap
                        partial = {}
                        try:
                            receipt = trial(arm, dims, rows, classes, target, cap, partial)
                            emit("episode", {**episode, **receipt})
                        except BaseException as exc:
                            emit("episode_failure", {**episode, "arm": arm, "observed": partial,
                                                     "exception": type(exc).__name__, "detail": str(exc)})
                            raise
                        episode_count += 1
                        sums = measures[f"{a}/{k}/{c}|{panel}|{arm}"]
                        sums["deployments"] += 1
                        for field in ("loss", "source_probes", "target_probes", "wall_s", "cpu_s"):
                            sums[field] += receipt[field]
                        for field in ("target_probes", "peak_rss_bytes", "wall_s"):
                            sums[f"max_{field}"] = max(sums[f"max_{field}"], receipt[field])
                        for metric, count in receipt.get("compute", {}).items():
                            sums["compute_"+metric] += count
                        if panel == "primary":
                            expected = int(arm == "source_only" and index != 0)
                            if receipt["loss"] != expected:
                                failed_criteria.append({**episode, "arm": arm, "criterion": "primary exact loss"})
                        if arm == "cold_grouped":
                            if receipt["loss"] != 0 or receipt["target_probes"] != k:
                                failed_criteria.append({**episode, "arm": arm, "criterion": "cold exhaustive"})
                        if arm == "cold_truncated":
                            cold_misses += receipt["loss"]
                if warm_cap < k and cold_misses == 0:
                    failed_criteria.append({**tag, "arm": "cold_truncated", "criterion": "missing witness"})
    summary = {
        "public_only": public, "sources": source_count * len(dims_list), "distinct_sources": len(unique_sources),
        "distinct_partitions": len(partitions), "warm_compositions": tuples,
        "distinct_warm_compositions": len(compositions), "deployments": episode_count,
        "control_probe_calls": controls, "aggregate": measures,
        "evidence_sha256": digest(stream_path), "failed_criteria": failed_criteria,
        "compute_convention": "wait4 per-child CPU and peak RSS; wall time includes startup and interaction",
    }
    new_json(directory / "summary.json", summary)
    require(not failed_criteria, "empirical criteria failed; all observed rows retained")
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--smoke", action="store_true", help="two public source families only")
    action.add_argument("--freeze", type=Path, help="write new hash lock")
    action.add_argument("--heldout", type=Path, help="32-byte precommitted opening")
    parser.add_argument("--output", type=Path, help="new evidence directory")
    parser.add_argument("--lock", type=Path)
    parser.add_argument("--commitment", type=Path, help="pre-opening commitment JSON")
    parser.add_argument("--confirm-after-proof", action="store_true")
    args = parser.parse_args()
    if args.freeze:
        new_json(args.freeze, sources())
        print("locked", args.freeze, digest(args.freeze))
        return
    require(args.output is not None, "provide a new output directory")
    if args.heldout:
        require(args.confirm_after_proof and args.lock and args.commitment,
                "formal gate, lock and commitment required")
        hashes = sources()
        require(hashes == read_json(args.lock), "source/executable lock mismatch")
        commitment = read_json(args.commitment)
        require(digest(args.commitment) == hashes["audits/full_f3/COMMITMENT.json"] and
                commitment["protocol_sha256"] == hashes["audits/full_f3/PROTOCOL.md"] and
                commitment["darwin_resource_amendment_sha256"] == hashes["audits/full_f3/DARWIN_RESOURCE_AMENDMENT.md"],
                "commitment, prospective protocol or platform amendment mismatch")
    args.output.mkdir(exist_ok=False)
    try:
        if args.heldout:
            new_json(args.output / "lock.json", hashes)
            new_json(args.output / "commitment.json", commitment)
            key = args.heldout.read_bytes()
            require(len(key) == 32 and hashlib.sha256(key).hexdigest() == commitment["seed_sha256"],
                    "opening digest mismatch")
            new_json(args.output / "opening.json", {"seed_hex": key.hex()})
            dims, count = DIMS, 4
        else:
            key, dims, count = PUBLIC_KEY, PUBLIC_DIMS, 1
        new_json(args.output / "invocation.json", {
            "mode": "heldout" if args.heldout else "public_rehearsal", "platform": platform.platform(),
            "python_version": sys.version, "source_count_per_dimension": count, "dimensions": dims,
            "started_utc": datetime.now(timezone.utc).isoformat(),
            "budget": {"cpu_s": WALL, "wall_s": WALL, "peak_rss_acceptance_bytes": RSS},
        })
        summary = run(args.output, key, dims, count, not args.heldout)
        print(json.dumps({k: v for k, v in summary.items() if k != "aggregate"}, sort_keys=True))
    except BaseException as exc:
        new_json(args.output / "failure.json", {"exception": type(exc).__name__, "detail": str(exc)})
        raise


if __name__ == "__main__":
    main()
