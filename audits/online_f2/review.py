"""Verify the saved official F2 run using only Python's standard library; no learner runs."""

import argparse
from collections import Counter
from dataclasses import asdict, dataclass
from functools import cache
import gzip
import hashlib
import hmac
import itertools
import json
from pathlib import Path
import shlex


AUDIT = Path(__file__).resolve().parent
ROOT = AUDIT.parent.parent


@dataclass(frozen=True)
class Row:
    name: str
    n: int
    B: int
    T: int
    Q: int
    E: int
    p: int
    L: int

    @property
    def buys(self):
        return 0 < self.B < self.n and self.Q > self.E and (self.E + 1) * self.p < self.L

    @property
    def maxima(self):
        if self.B >= self.n:
            return {"mistake": 0, "cost": 0}
        if self.buys:
            return {"mistake": 0, "cost": (self.E + 1) * self.p}
        return {"mistake": 1, "cost": self.L}

    @property
    def slots(self):
        return min(self.T, self.B // self.n.bit_length())


# Transcribed independently from the prospective protocol's table.
ROWS = (
    Row("small_zero", 2, 0, 2, 2, 1, 1, 7),
    Row("small_retry", 3, 1, 3, 3, 1, 2, 7),
    Row("no_reads", 5, 1, 64, 0, 0, 2, 7),
    Row("all_erasures", 5, 1, 64, 2, 3, 2, 7),
    Row("thin_useful", 5, 1, 64, 3, 1, 2, 7),
    Row("cost_tie", 5, 1, 64, 3, 1, 3, 6),
    Row("expensive", 5, 1, 64, 3, 1, 5, 7),
    Row("free_reads", 5, 1, 64, 3, 1, 0, 7),
    Row("raw_one", 7, 3, 128, 3, 1, 2, 7),
    Row("raw_two", 17, 10, 257, 3, 1, 2, 7),
    Row("full", 9, 10, 64, 2, 1, 2, 7),
)
RESERVOIRS = tuple(f"reservoir_{index}" for index in range(4))
ARMS = ("native", "ordinary", "fifo", *RESERVOIRS, "privileged_hindsight")
KEYS = tuple(hashlib.sha256(f"online-f2-v1|reservoir-key|{i}".encode()).digest() for i in range(4))


def equal(value, expected, where):
    if value != expected:
        raise ValueError(f"{where} disagrees with independent reconstruction")


def sha(data):
    return hashlib.sha256(data).hexdigest()


def hashfile(path):
    with path.open("rb") as stream:
        digest = hashlib.sha256()
        for block in iter(lambda: stream.read(1 << 20), b""):
            digest.update(block)
        return digest.hexdigest()


def load(path):
    return json.loads(path.read_text(encoding="utf-8"))


def width(bits):
    return (bits + 7) // 8


def pack(number, bits):
    if not 0 <= number < 2**bits:
        raise ValueError("checkpoint outside declared capacity")
    return number.to_bytes(width(bits), "little")


def world(events):
    # Counting each symbol independently avoids using the learner's transition.
    counts = Counter(events)
    return sum(1 << (coordinate - 1) for coordinate, count in counts.items()
               if coordinate and count % 2)


def state(row, word):
    if row.B >= row.n:
        return word
    return bin(word).count("1") % 2 if row.B else 0


def draw(key, label, modulus):
    for retry in itertools.count():
        data = f"online-f2-v1|{label}|{retry}".encode("ascii")
        value = int.from_bytes(hmac.new(key, data, hashlib.sha256).digest(), "big")
        if value < ((1 << 256) // modulus) * modulus:
            return value % modulus


def streams(row, key):
    if row.name.startswith("small_"):
        for index, events in enumerate(itertools.product(range(row.n + 1), repeat=row.T)):
            yield "exhaustive", index, events
    else:
        for symbol in range(row.n + 1):
            yield "stress", symbol, (symbol, *([0] * (row.T - 1)))
        for index in range(8):
            events = tuple(draw(key, f"event|{row.n}|{row.T}|{index}|{i}", row.n + 1)
                           for i in range(row.T))
            yield "generated", index, events


@cache
def kept_positions(slots, ticks, key):
    positions = list(range(slots))
    if slots:
        for tick in range(slots + 1, ticks + 1):
            pick = draw(key, f"reservoir|{tick}", tick)
            if pick < slots:
                positions[pick] = tick - 1
    return positions


def resources(row):
    return {
        "candidate_worst_over_legal_inputs": row.maxima,
        "durable_cap_bits": row.B, "checkpoint_bytes": width(row.B),
        "candidate_and_ordinary_used_bits": row.n if row.B >= row.n else min(row.B, 1),
        "raw_slots": row.slots, "raw_bits_per_slot": row.n.bit_length(),
        "raw_used_bits": row.slots * row.n.bit_length(), "hindsight_used_bits": min(row.B, 1),
        "hindsight_early_goal_bits": (row.n - 1).bit_length(), "archive_bits": row.n,
        "external_schedule_bits": row.Q, "clock_bits": row.T.bit_length(),
        "public_reservoir_seed_bits_per_repetition": 256,
        "reservoir_keys_hex": [key.hex() for key in KEYS],
    }


def bill(row, goal_bit, guess, replies):
    reads = len(replies)
    erased = replies.count(None)
    success = reads - erased
    request = 1 + (row.n - 1).bit_length()
    mistake = int(guess != goal_bit)
    return {
        "mistake": mistake, "reads": reads, "erasures": erased, "successes": success,
        "price": row.p * reads, "penalty": row.L * mistake, "cost": row.p * reads + row.L * mistake,
        "request_bits": reads * request, "request_bytes": reads * width(request),
        "reply_bits": erased + success * (row.n + 1), "reply_bytes": erased + success * width(row.n + 1),
    }


class Totals:
    def __init__(self):
        self.count = 0
        self.sums = Counter()
        self.maxima = {"mistake": 0, "cost": 0}

    def add(self, metrics):
        self.count += 1
        self.sums.update(metrics)
        for metric in self.maxima:
            self.maxima[metric] = max(self.maxima[metric], metrics[metric])

    def summarize(self, arm):
        report = {"episodes": self.count, "sums": dict(self.sums),
                  "means": {k: v / self.count for k, v in self.sums.items()}}
        if arm not in RESERVOIRS:
            report["observed_maxima"] = self.maxima
        return report


def panel_summary(totals):
    reports = {arm: totals[arm].summarize(arm) for arm in ARMS}
    reports["reservoir_across_seed_means"] = {
        key: sum(reports[arm]["means"][key] for arm in RESERVOIRS) / len(RESERVOIRS)
        for key in totals["reservoir_0"].sums
    }
    return reports


def ingest_record(row, tape, input_snapshot, output_snapshot):
    wire = "".join("-\n" if symbol == 0 else f"{symbol - 1}\n" for symbol in tape).encode("ascii")
    return {
        "argv": ["ingest", str(row.n), str(row.B), str(len(tape)),
                 "-" if input_snapshot is None else "state", "out"],
        "exit": 0, "input_checkpoint_sha256": None if input_snapshot is None else sha(input_snapshot),
        "output_checkpoint_sha256": sha(output_snapshot), "output_checkpoint_hex": output_snapshot.hex(),
        "event_wire_bytes": len(wire), "event_wire_sha256": sha(wire),
    }


def query_record(argv, checkpoint, inbound, outbound):
    return {"argv": argv, "exit": 0, "checkpoint_sha256": sha(checkpoint),
            "stdin_bytes": len(inbound), "stdin_sha256": sha(inbound),
            "stdout_bytes": len(outbound), "stdout_sha256": sha(outbound)}


class Records:
    def __init__(self, stream):
        self.lines = enumerate(stream, 1)
        self.processes = 0
        self.streams = 0
        self.episodes = 0
        self.number = 0

    def read(self, row, panel, index, kind):
        record = next(self.lines, None)
        if record is None:
            raise ValueError(f"truncated before {row.name}/{panel}/{index}/{kind}")
        self.number, line = record
        data = json.loads(line)
        tag = tuple(data.pop(key) for key in ("row", "panel", "stream", "kind"))
        equal(tag, (row.name, panel, index, kind), f"trace line {self.number}")
        return data

    def match(self, row, panel, index, kind, expected):
        equal(self.read(row, panel, index, kind), expected, f"{row.name}/{panel}/{index}/{kind} line {self.number}")


def review_stream(records, row, panel, index, events, totals):
    cut = row.T // 2
    records.match(row, panel, index, "fixture", {"events": list(events), "split": cut})
    word = world(events)
    ordinary = state(row, word)
    snapshot = pack(ordinary, row.B)
    prefix = pack(state(row, world(events[:cut])), row.B)
    retained = {"fifo": events[row.T - row.slots:]}
    for arm, key in zip(RESERVOIRS, KEYS):
        retained[arm] = tuple(events[pos] for pos in kept_positions(row.slots, row.T, key))
    raw_states = {arm: sum(symbol * (2 ** row.n.bit_length()) ** j for j, symbol in enumerate(tape))
                  for arm, tape in retained.items()}
    for raw in raw_states.values():
        pack(raw, row.B)
    hindsight = [((word >> goal) & 1) if row.B else 0 for goal in range(row.n)]
    records.match(row, panel, index, "stream", {
        "events": list(events), "truth_word": word, "split": cut,
        "snapshot_hex": snapshot.hex(), "ordinary_state": ordinary,
        "raw_states": raw_states, "privileged_goal_indexed_states": hindsight,
    })
    expected_processes = [
        ingest_record(row, events, None, snapshot),
        ingest_record(row, events[:cut], None, prefix),
        ingest_record(row, events[cut:], prefix, snapshot),
    ]
    query_args = list(map(str, (row.n, row.B, row.Q, row.E, row.p, row.L)))
    batch_input, batch_output = bytearray(), bytearray()
    for goal in range(row.n):
        goal_bit = (word >> goal) & 1
        for mask in range(1 << row.Q):
            if bin(mask).count("1") > row.E:
                continue
            replies = []
            guess = goal_bit if row.B >= row.n else 0
            if row.buys:
                success = next(slot for slot in range(row.Q) if mask & (1 << slot) == 0)
                replies = [None] * success + [word & ~(1 << goal)]
                guess = (ordinary + bin(replies[-1]).count("1")) % 2
                equal(guess, goal_bit, "masked-word parity recovery")
            guesses = {"native": guess, "ordinary": guess, "privileged_hindsight": hindsight[goal]}
            guesses.update({arm: tape.count(goal + 1) % 2 for arm, tape in retained.items()})
            episode = {}
            for arm in ARMS:
                frames = replies if arm in ("native", "ordinary") else []
                metrics = bill(row, goal_bit, guesses[arm], frames)
                totals[arm].add(metrics)
                episode[arm] = {"guess": guesses[arm], "replies": frames, **metrics}
            records.match(row, panel, index, "episode", {"goal": goal, "mask": mask, "arms": episode})
            records.episodes += 1
            inbound = "".join("ERASE\n" if reply is None else f"SURVIVORS {reply}\n" for reply in replies).encode()
            outbound = ("READ\n" * len(replies) + f"COMMIT {guess}\n").encode()
            batch_input.extend(f"GOAL {goal}\n".encode() + inbound)
            batch_output.extend(outbound)
            expected_processes.append(query_record(["query", *query_args, str(goal), "state"],
                                                   snapshot, inbound, outbound))
    expected_processes.append(query_record(["batch", *query_args, "state"], snapshot, batch_input, batch_output))
    observed = records.read(row, panel, index, "processes")
    equal(set(observed), {"records"}, "process receipt fields")
    pids = [proc.pop("pid") for proc in observed["records"]]
    equal(all(type(pid) is int and pid > 0 for pid in pids) and len(set(pids)) == len(pids),
          True, "distinct positive process identifiers within each stream")
    equal(observed["records"], expected_processes, f"{row.name}/{panel}/{index} reset/wire receipts")
    records.processes += len(pids)
    records.streams += 1


def review(run):
    if (run / "failure.json").exists():
        raise ValueError("official failure receipt present")
    lock_path = AUDIT / "SOURCE_LOCK.json"
    lock = load(lock_path)
    equal(len(lock), 11, "frozen source count")
    equal(load(run / "lock.json"), lock, "run source lock")
    for path, digest in lock.items():
        equal(hashfile(ROOT / path), digest, f"frozen {path}")
    commit = load(AUDIT / "COMMITMENT.json")
    equal(commit["source_lock_sha256"], hashfile(lock_path), "committed source lock")
    equal(load(run / "invocation.json"), {"protocol": "online-f2-v1", "commitment": commit["commitment_sha256"]},
          "committed invocation")
    # Only the published opening in the completed receipt is read.
    key = bytes.fromhex(load(run / "opening.json")["seed_hex"])
    equal((len(key), sha(key)), (32, commit["commitment_sha256"]), "published opening")
    summary = load(run / "summary.json")
    trace = run / "traces.jsonl.gz"
    equal(hashfile(trace), summary["traces_sha256"], "compressed trace hash")
    equal(set(summary["rows"]), {r.name for r in ROWS}, "all preregistered rows")
    panel_sizes = Counter()
    with gzip.open(trace, "rt", encoding="utf-8") as stream:
        records = Records(stream)
        for row in ROWS:
            panels = {}
            for panel, index, events in streams(row, key):
                if panel not in panels:
                    panels[panel] = {arm: Totals() for arm in ARMS}
                review_stream(records, row, panel, index, events, panels[panel])
                panel_sizes[row.name, panel] += 1
            reports = {panel: panel_summary(totals) for panel, totals in panels.items()}
            equal(summary["rows"][row.name], {"row": asdict(row), "resources": resources(row), "panels": reports},
                  f"{row.name} summary accounting, sums, maxima and means")
            for panel, tables in reports.items():
                peak = tables["native"]["observed_maxima"]
                equal(all(peak[m] <= limit for m, limit in row.maxima.items()), True, f"{row.name} frontier cap")
                if panel != "generated":
                    equal(peak, row.maxima, f"{row.name}/{panel} attainment")
        if next(records.lines, None) is not None:
            raise ValueError("unexpected trailing evidence")
    return summary, panel_sizes, records


def markdown(run, summaries, sizes, records):
    try:
        directory = run.resolve().relative_to(ROOT)
    except ValueError:
        directory = run.resolve()
    rows = summaries["rows"]
    lines = [
        "# Online F2 held-out results",
        "",
        f"All {len(rows)} frozen rows passed independent receipt verification across {len(sizes)} panels, "
        f"{records.streams:,} streams, {records.episodes:,} scored goal/schedule episodes and "
        f"{records.processes:,} native process receipts. Each episode includes eight scored arms. "
        "The native and ordinary policies matched on every checkpoint, reply and guess. The restored "
        "single-goal process matched the continuous batch path on every episode.",
        "",
        "The two exhaustive panels cover all legal streams at their stated dimensions. The stress "
        "panels attain the prospective candidate maxima. Generated panels contain eight streams per row. "
        "The proof supplies the universal deterministic cost result. The four reservoir repetitions "
        "measure performance under the declared public coins.",
        "",
        "## Measured native frontier",
        "",
        "| Row | Panel | Streams | Episodes | Mistakes | Reads | Erased | Successful | Price | Penalty | Max cost |",
        "|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|",
    ]
    for row in ROWS:
        for panel, table in rows[row.name]["panels"].items():
            arm = table["native"]
            stats = arm["sums"]
            lines.append(f"| {row.name} | {panel} | {sizes[row.name, panel]} | {arm['episodes']} | "
                         f"{stats['mistake']} | {stats['reads']} | {stats['erasures']} | "
                         f"{stats['successes']} | {stats['price']} | {stats['penalty']} | "
                         f"{arm['observed_maxima']['cost']} |")
    lines.extend([
        "",
        "## Arm comparisons",
        "",
        "Entries give the mean cost per goal/schedule episode in each panel. R0 through R3 are "
        "the four fixed reservoir draws. R mean weights each repetition equally. Hindsight receives "
        "the goal before ingestion and uses a goal-specific checkpoint. "
        "The official summary also gives means for every accounting field and deterministic maxima.",
        "",
        "| Row | Panel | Native | Ordinary | FIFO | R0 | R1 | R2 | R3 | R mean | Hindsight |",
        "|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|",
    ])
    for row in ROWS:
        for panel, table in rows[row.name]["panels"].items():
            costs = [table[arm]["means"]["cost"] for arm in ("native", "ordinary", "fifo", *RESERVOIRS)]
            costs.extend((table["reservoir_across_seed_means"]["cost"], table["privileged_hindsight"]["means"]["cost"]))
            lines.append(f"| {row.name} | {panel} | " + " | ".join(f"{v:.4f}" for v in costs) + " |")
    lines.extend([
        "",
        "## Resources",
        "",
        "All arms receive B durable bits, rounded up to the indicated bytes, with zero high padding. "
        "A raw slot holds a complete event. The archive uses n bits, a schedule has Q bits and each "
        "reservoir repetition uses 256 external public seed bits. Hindsight receives the early goal "
        "bits shown below. Native process transport and operating-system memory fall outside the logical budget.",
        "",
        "| Row | n | B | Bytes | Candidate / ordinary used | Raw slots × bits | Hindsight used | Early goal bits | Clock bits |",
        "|---|---:|---:|---:|---:|---|---:|---:|---:|",
    ])
    for row in ROWS:
        res = rows[row.name]["resources"]
        lines.append(f"| {row.name} | {row.n} | {row.B} | {res['checkpoint_bytes']} | "
                     f"{res['candidate_and_ordinary_used_bits']} | {row.slots} × {row.n.bit_length()} | "
                     f"{res['hindsight_used_bits']} | {res['hindsight_early_goal_bits']} | {res['clock_bits']} |")
    lines.extend([
        "",
        "## Evidence and reproduction",
        "",
        "The verifier regenerates streams from the released opening, checks allowed schedules, "
        "independently reconstructs every arm and its charges, and checks the complete native input/output "
        "hashes against a fresh query process for each goal and schedule. The three ingestion records "
        "and their checkpoint links cover direct, prefix and restored suffix ingestion. Receipt verification "
        "reads the completed run and runs no learner.",
        "",
        f"Run from the repository root with `python3 audits/online_f2/review.py {shlex.quote(str(directory))}`.",
        "",
        "| File | SHA-256 |",
        "|---|---|",
    ])
    files = [AUDIT / "SOURCE_LOCK.json", AUDIT / "COMMITMENT.json", Path(__file__).resolve()]
    files += [run / filename for filename in ("invocation.json", "lock.json", "opening.json", "traces.jsonl.gz", "summary.json")]
    for path in files:
        lines.append(f"| {path.name} | `{hashfile(path)}` |")
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("run", type=Path, help="completed official evidence directory")
    parser.add_argument("--report", type=Path, help="optional new Markdown report path")
    args = parser.parse_args()
    summary, sizes, records = review(args.run)
    report = markdown(args.run, summary, sizes, records)
    if args.report:
        with args.report.open("x", encoding="utf-8") as file:
            file.write(report)
    else:
        print(report, end="")


if __name__ == "__main__":
    main()
