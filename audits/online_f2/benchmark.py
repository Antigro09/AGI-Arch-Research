"""Native online F2 protocol. Public rehearsal and explicitly gated held-out grading."""
import argparse
import gzip
import hashlib
import hmac
import itertools
import json
import os
import select
import subprocess
import tempfile
import time
from collections import Counter
from contextlib import contextmanager
from dataclasses import asdict, dataclass
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
BINARY = ROOT / ".lake/build/bin/f2online"
LOCK_FILES = (
    "audits/online_f2/benchmark.py", "audits/online_f2/PROTOCOL.md",
    "src/F2OnlineMain.lean", "src/F2OnlineSketch.lean", "src/F2Upper.lean",
    "src/F2WordCode.lean", "src/Target.lean", "lean-toolchain", "lakefile.toml",
    "lake-manifest.json", ".lake/build/bin/f2online",
)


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
    def slot_bits(self):
        return self.n.bit_length()

    @property
    def slots(self):
        return min(self.T, self.B // self.slot_bits)


ROWS = [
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
]
COIN_KEYS = tuple(hashlib.sha256(f"online-f2-v1|reservoir-key|{r}".encode()).digest()
                  for r in range(4))


def require(ok, message):
    if not ok:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def locked_sources():
    return {name: digest((ROOT / name).read_bytes()) for name in LOCK_FILES}


def save_new(path, value):
    with path.open("x", encoding="utf-8") as out:
        json.dump(value, out, indent=2, sort_keys=True)
        out.write("\n")


def bounded_draw(key, label, size):
    span = 1 << 256
    limit = span - span % size
    for counter in itertools.count():
        message = f"online-f2-v1|{label}|{counter}".encode("ascii")
        x = int.from_bytes(hmac.digest(key, message, "sha256"), "big")
        if x < limit:
            return x % size


def corpus(row, key):
    if row.name.startswith("small_"):
        for i, tape in enumerate(itertools.product(range(row.n + 1), repeat=row.T)):
            yield "exhaustive", i, tape
        return
    for symbol in range(row.n + 1):
        yield "stress", symbol, (symbol,) + (0,) * (row.T - 1)
    for j in range(8):
        events = tuple(bounded_draw(key, f"event|{row.n}|{row.T}|{j}|{i}", row.n + 1)
                       for i in range(row.T))
        yield "generated", j, events


def truth(n, events):
    coordinates = [False] * n
    for event in events:
        if event:
            coordinates[event - 1] = not coordinates[event - 1]
    return sum(int(value) << j for j, value in enumerate(coordinates))


def ordinary_state(row, events):
    state = 0
    for symbol in events:
        if symbol and row.B:
            state ^= (1 << (symbol - 1)) if row.B >= row.n else 1
    return state


def ordinary_answer(row, state, goal, request):
    if row.B >= row.n:
        return (state >> goal) & 1
    if row.B == 0 or row.Q <= row.E or row.L <= (row.E + 1) * row.p:
        return 0
    for _ in range(row.E + 1):
        received = request()
        if received is not None:
            parity = state
            for coord in range(row.n):
                parity ^= (received >> coord) & 1
            return parity
    raise ValueError("promised success did not arrive")


def bounds(row):
    buys = 0 < row.B < row.n and row.E < row.Q and (row.E + 1) * row.p < row.L
    if row.B >= row.n:
        return {"mistake": 0, "cost": 0}
    if buys:
        return {"mistake": 0, "cost": (row.E + 1) * row.p}
    return {"mistake": 1, "cost": row.L}


def raw_state(row, events, coin_key=None):
    slots = [0] * row.slots
    if slots:
        for i, symbol in enumerate(events, start=1):
            if i <= len(slots):
                slots[i - 1] = symbol
            elif coin_key is None:
                slots = slots[1:] + [symbol]
            else:
                pick = bounded_draw(coin_key, f"reservoir|{i}", i)
                if pick < len(slots):
                    slots[pick] = symbol
    return sum(symbol << (j * row.slot_bits) for j, symbol in enumerate(slots))


def raw_answer(row, state, goal):
    mask = (1 << row.slot_bits) - 1
    return sum(((state >> (j * row.slot_bits)) & mask) == goal + 1
               for j in range(row.slots)) % 2


def hindsight_state(row, events, early_goal):
    bit = 0
    if row.B:
        for symbol in events:
            if symbol == early_goal + 1:
                bit ^= 1
    return bit


def byte_width(bits):
    return (bits + 7) // 8


def pack(row, state):
    require(0 <= state < 1 << row.B, "durable-state overflow")
    return state.to_bytes(byte_width(row.B), "little")


class Meter:
    def __init__(self, row, word, goal, mask):
        require(0 <= mask < 1 << row.Q and bin(mask).count("1") <= row.E, "illegal schedule")
        self.row, self.word, self.goal, self.mask = row, word, goal, mask
        self.frames = []

    def request(self):
        used = len(self.frames)
        require(used < self.row.Q, "illegal read after Q charged slots")
        erased = self.mask >> used & 1
        field = None if erased else self.word & ~(1 << self.goal)
        self.frames.append(field)
        return field

    def score(self, guess):
        require(guess in (0, 1), "invalid guess")
        miss = int(guess != (self.word >> self.goal & 1))
        reads = len(self.frames)
        failures = self.frames.count(None)
        success = reads - failures
        price = self.row.p * reads
        penalty = self.row.L * miss
        request_bits = 1 + (self.row.n - 1).bit_length()
        return {"mistake": miss, "reads": reads, "erasures": failures, "successes": success,
                "price": price, "penalty": penalty, "cost": price + penalty,
                "request_bits": reads * request_bits, "request_bytes": reads * byte_width(request_bits),
                "reply_bits": failures + success * (1 + self.row.n),
                "reply_bytes": failures + success * byte_width(self.row.n + 1)}


def tape_bytes(events):
    return "".join("-\n" if x == 0 else f"{x - 1}\n" for x in events).encode("ascii")


NATIVE_ENV = {"LANG": "C", "PATH": "/usr/bin:/bin"}


def ingest(row, events, snapshot, record):
    with tempfile.TemporaryDirectory() as cwd:
        source = "-" if snapshot is None else "state"
        if snapshot is not None:
            (Path(cwd) / source).write_bytes(snapshot)
        argv = ["ingest", str(row.n), str(row.B), str(len(events)), source, "out"]
        tape = tape_bytes(events)
        with subprocess.Popen([BINARY, *argv], cwd=cwd, env=NATIVE_ENV, stdin=subprocess.PIPE,
                              stdout=subprocess.PIPE, stderr=subprocess.PIPE) as proc:
            try:
                out, err = proc.communicate(tape, timeout=10)
            except subprocess.TimeoutExpired:
                proc.kill()
                raise
            require(proc.returncode == 0 and not out and not err, f"ingestion failure {err!r}")
        payload = (Path(cwd) / "out").read_bytes()
        require(payload == pack(row, int.from_bytes(payload, "little")), "noncanonical checkpoint")
        record.append({"pid": proc.pid, "argv": argv, "exit": proc.returncode,
                       "input_checkpoint_sha256": None if snapshot is None else digest(snapshot),
                       "event_wire_bytes": len(tape), "event_wire_sha256": digest(tape),
                       "output_checkpoint_hex": payload.hex(), "output_checkpoint_sha256": digest(payload)})
        return payload


class Dialog:
    def __init__(self, proc):
        self.proc = proc
        self.buffer = b""
        self.sent = hashlib.sha256()
        self.received = hashlib.sha256()
        self.sent_bytes = self.received_bytes = 0

    def send(self, line):
        payload = (line + "\n").encode("ascii")
        self.proc.stdin.write(payload)
        self.proc.stdin.flush()
        self.sent.update(payload)
        self.sent_bytes += len(payload)

    def read(self):
        deadline = time.monotonic() + 5
        while b"\n" not in self.buffer:
            require(len(self.buffer) <= 4096, "oversized native record")
            wait = max(0, deadline - time.monotonic())
            ready, _, _ = select.select([self.proc.stdout], [], [], wait)
            require(bool(ready), "native response timed out")
            piece = os.read(self.proc.stdout.fileno(), 4096)
            require(bool(piece), "premature end of native response")
            self.buffer += piece
        line, self.buffer = self.buffer.split(b"\n", 1)
        self.received.update(line + b"\n")
        self.received_bytes += len(line) + 1
        return line.decode("ascii")

    def answer(self, meter, batch_goal=None):
        if batch_goal is not None:
            self.send(f"GOAL {batch_goal}")
        while True:
            action = self.read()
            if action in ("COMMIT 0", "COMMIT 1"):
                return int(action[-1])
            require(action == "READ", f"unknown native action {action!r}")
            field = meter.request()
            self.send("ERASE" if field is None else f"SURVIVORS {field}")


@contextmanager
def native_query(row, snapshot, process_log, single_goal=None):
    with tempfile.TemporaryDirectory() as cwd:
        (Path(cwd) / "state").write_bytes(snapshot)
        args = [str(x) for x in (row.n, row.B, row.Q, row.E, row.p, row.L)]
        argv = (["batch", *args, "state"] if single_goal is None else
                ["query", *args, str(single_goal), "state"])
        with subprocess.Popen([BINARY, *argv], cwd=cwd, env=NATIVE_ENV, bufsize=0,
                              stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.PIPE) as proc:
            dialog = Dialog(proc)
            try:
                yield dialog
                proc.stdin.close()
                proc.wait(timeout=10)
                err = proc.stderr.read()
                require(proc.returncode == 0 and not err, f"query failed {err!r}")
                require(not dialog.buffer and not proc.stdout.read(), "trailing native output")
            finally:
                if proc.poll() is None:
                    proc.kill()
                    proc.wait()
                process_log.append({"pid": proc.pid, "argv": argv, "exit": proc.returncode,
                                    "checkpoint_sha256": digest(snapshot),
                                    "stdin_bytes": dialog.sent_bytes, "stdin_sha256": dialog.sent.hexdigest(),
                                    "stdout_bytes": dialog.received_bytes, "stdout_sha256": dialog.received.hexdigest()})


def split_run(row, events, cut, log):
    direct = ingest(row, events, None, log)
    prefix = ingest(row, events[:cut], None, log)
    require(prefix == pack(row, ordinary_state(row, events[:cut])), "prefix state mismatch")
    resumed = ingest(row, events[cut:], prefix, log)
    require(resumed == direct == pack(row, ordinary_state(row, events)), "split state mismatch")
    return direct, resumed


def smoke():
    # Every value here is public. No held-out key or generator is used in this mode.
    fixtures = [
        (Row("partial_retry", 5, 1, 9, 3, 1, 2, 7), (5, 0, 2, 2, 4, 4, 3, 0, 1), 2, [(4, 1), (3, 0)]),
        (Row("full_10bit", 9, 10, 7, 2, 1, 1, 7), (9, 0, 4, 4, 8, 0, 1), 2, [(8, 1), (0, 0)]),
        (Row("empty", 5, 0, 4, 3, 1, 2, 7), (5, 0, 1, 1), 1, [(4, 1), (0, 0)]),
    ]
    receipts = []
    for row, events, cut, episodes in fixtures:
        log, answers = [], []
        direct, resumed = split_run(row, events, cut, log)
        word = truth(row.n, events)
        for goal, mask in episodes:
            ref = Meter(row, word, goal, mask)
            expected = ordinary_answer(row, ordinary_state(row, events), goal, ref.request)
            for path, checkpoint in [("direct", direct), ("restored", resumed)]:
                metered = Meter(row, word, goal, mask)
                with native_query(row, checkpoint, log, single_goal=goal) as dialog:
                    guess = dialog.answer(metered)
                require((guess, metered.frames) == (expected, ref.frames), "replayed answer mismatch")
                answers.append({"path": path, "goal": goal, "mask": mask, "guess": guess,
                                "replies": metered.frames, **metered.score(guess)})
        require(len(log) == len({proc["pid"] for proc in log}), "smoke fresh process PID collision")
        receipts.append({"row": asdict(row), "events": events, "cut": cut, "word": word,
                         "answers": answers, "processes": log})
    # The first partial trace must expose both a charged failure and a charged success.
    require(receipts[0]["answers"][0]["erasures"] == 1 and receipts[0]["answers"][0]["successes"] == 1,
            "missing charged erasure/success smoke witness")
    return {"kind": "public-process-rehearsal", "heldout_opened": False,
            "sources": locked_sources(), "fixtures": receipts}


def deterministic_summary(row):
    return {"candidate_worst_over_legal_inputs": bounds(row),
            "durable_cap_bits": row.B, "checkpoint_bytes": byte_width(row.B),
            "candidate_and_ordinary_used_bits": row.n if row.n <= row.B else min(1, row.B),
            "raw_slots": row.slots, "raw_bits_per_slot": row.slot_bits,
            "raw_used_bits": row.slots * row.slot_bits, "hindsight_used_bits": min(1, row.B),
            "hindsight_early_goal_bits": (row.n - 1).bit_length(), "archive_bits": row.n,
            "external_schedule_bits": row.Q, "clock_bits": row.T.bit_length(),
            "public_reservoir_seed_bits_per_repetition": 256,
            "reservoir_keys_hex": [key.hex() for key in COIN_KEYS]}


def check_raw(row, events, state, key):
    # External verifier enumerates retained positions independently of stored slot values.
    k = row.slots
    positions = list(range(k))
    if key is None:
        positions = list(range(len(events) - k, len(events)))
    elif k:
        for pos in range(k, len(events)):
            dest = bounded_draw(key, f"reservoir|{pos + 1}", pos + 1)
            if dest < k:
                positions[dest] = pos
    require(state == sum(events[pos] << (j * row.slot_bits) for j, pos in enumerate(positions)),
            "raw slot identity mismatch")
    for goal in range(row.n):
        expected = sum(events[pos] == goal + 1 for pos in positions) % 2
        require(raw_answer(row, state, goal) == expected, "raw decode mismatch")


class Totals:
    def __init__(self, deterministic):
        self.num = 0
        self.sums = Counter()
        self.maxima = {"mistake": 0, "cost": 0} if deterministic else None

    def update(self, metrics):
        self.num += 1
        self.sums.update(metrics)
        if self.maxima is not None:
            for key in self.maxima:
                self.maxima[key] = max(self.maxima[key], metrics[key])

    def report(self):
        means = {k: value / self.num for k, value in self.sums.items()}
        result = {"episodes": self.num, "sums": dict(self.sums), "means": means}
        if self.maxima is not None:
            result["observed_maxima"] = self.maxima
        return result


def grade_stream(row, events, emit):
    # All private words, positions, goals, schedule masks and scoring data stay outside native.
    require(len(events) == row.T and all(0 <= symbol <= row.n for symbol in events),
            "fixture outside public dimensions")
    log = []
    cut = row.T // 2
    emit("fixture", {"events": list(events), "split": cut})
    direct, resumed = split_run(row, events, cut, log)
    gold = truth(row.n, events)
    ordinary = ordinary_state(row, events)
    raw = {"fifo": raw_state(row, events)}
    for r, key in enumerate(COIN_KEYS):
        raw[f"reservoir_{r}"] = raw_state(row, events, key)
    for name, state in raw.items():
        pack(row, state)
        key = None if name == "fifo" else COIN_KEYS[int(name[-1])]
        check_raw(row, events, state, key)
    early = [hindsight_state(row, events, g) for g in range(row.n)]
    for g, state in enumerate(early):
        pack(row, state)
        require(state == (int(row.B > 0) * (gold >> g & 1)), "hindsight boundary mismatch")
    emit("stream", {"events": list(events), "truth_word": gold, "split": cut,
                    "snapshot_hex": direct.hex(), "ordinary_state": ordinary,
                    "raw_states": raw, "privileged_goal_indexed_states": early})
    metrics_by_arm = {}
    allowed_max = bounds(row)
    with native_query(row, direct, log) as forward:
        for goal in range(row.n):
            for mask in range(1 << row.Q):
                if bin(mask).count("1") > row.E:
                    continue
                meters = [Meter(row, gold, goal, mask) for _ in range(3)]
                decisions = {}
                try:
                    ref = ordinary_answer(row, ordinary, goal, meters[2].request)
                    decisions["ordinary"] = ref
                    first = forward.answer(meters[0], batch_goal=goal)
                    decisions["direct"] = first
                    # A cold process cannot retain survivors bought for an earlier goal.
                    with native_query(row, resumed, log, single_goal=goal) as restarted:
                        restored = restarted.answer(meters[1])
                    decisions["restored"] = restored
                    require(first == restored == ref and meters[0].frames == meters[1].frames == meters[2].frames,
                            "native, cold restore and ordinary recovery disagree")
                except BaseException as exc:
                    emit("episode_failure", {"goal": goal, "mask": mask, "checkpoint_hex": resumed.hex(),
                         "decisions": decisions, "direct_frames": meters[0].frames,
                         "restored_frames": meters[1].frames, "ordinary_frames": meters[2].frames,
                         "last_process_record": log[-1], "detail": str(exc)})
                    raise
                answers = {"native": (first, meters[0]), "ordinary": (ref, meters[2])}
                for arm, state in raw.items():
                    answers[arm] = raw_answer(row, state, goal), Meter(row, gold, goal, mask)
                answers["privileged_hindsight"] = early[goal], Meter(row, gold, goal, mask)
                episode = {}
                for arm, (guess, meter) in answers.items():
                    metrics = meter.score(guess)
                    if arm not in metrics_by_arm:
                        metrics_by_arm[arm] = Totals(not arm.startswith("reservoir_"))
                    metrics_by_arm[arm].update(metrics)
                    episode[arm] = {"guess": guess, "replies": meter.frames, **metrics}
                require(all(episode["native"][k] <= v for k, v in allowed_max.items()),
                        f"candidate exceeds declared bound at goal={goal} mask={mask}")
                emit("episode", {"goal": goal, "mask": mask, "arms": episode})
    emit("processes", {"records": log})
    return metrics_by_arm


def add_totals(aggregate, addition):
    for arm, totals in addition.items():
        if arm not in aggregate:
            aggregate[arm] = Totals(totals.maxima is not None)
        dest = aggregate[arm]
        dest.num += totals.num
        dest.sums.update(totals.sums)
        if dest.maxima is not None:
            for k in dest.maxima:
                dest.maxima[k] = max(dest.maxima[k], totals.maxima[k])


def summarize(aggregate):
    reports = {arm: totals.report() for arm, totals in aggregate.items()}
    seeds = [reports[f"reservoir_{r}"] for r in range(len(COIN_KEYS))]
    reports["reservoir_across_seed_means"] = {
        key: sum(seed["means"][key] for seed in seeds) / len(seeds) for key in seeds[0]["means"]}
    return reports


def public_baseline_check():
    sample = Row("public_raw_control", 7, 6, 9, 2, 1, 1, 7)
    events = (5, 0, 0, 4, 3, 1, 5, 2, 0)
    info = {}
    def record(kind, value):
        if kind != "episode":
            info[kind] = value
    totals = grade_stream(sample, events, record)
    return {"row": asdict(sample), "accounting": deterministic_summary(sample),
            "arms": summarize(totals), **info}


def run_heldout(options):
    require(options.confirm_after_proof, "held-out mode requires the deliberate post-proof flag")
    require(options.output and options.lock and options.commitment, "supply new output, source lock and commitment")
    frozen = json.loads(options.lock.read_text())
    require(frozen == locked_sources(), "frozen source or executable mismatch")
    commitment = options.commitment.lower()
    require(len(commitment) == 64 and all(x in "0123456789abcdef" for x in commitment),
            "expected SHA-256 hex commitment")
    options.output.mkdir(exist_ok=False)
    save_new(options.output / "lock.json", frozen)
    save_new(options.output / "invocation.json", {"commitment": commitment, "protocol": "online-f2-v1"})
    try:
        key = options.heldout.read_bytes()
        require(len(key) == 32 and digest(key) == commitment, "opening does not match commitment")
        save_new(options.output / "opening.json", {"seed_hex": key.hex()})
        traces = options.output / "traces.jsonl.gz"
        summaries = {}
        with gzip.open(traces, "xt", encoding="utf-8") as stream:
            for row in ROWS:
                panels = {}
                for panel, index, events in corpus(row, key):
                    def emit(kind, record):
                        item = {"kind": kind, "row": row.name, "panel": panel, "stream": index, **record}
                        stream.write(json.dumps(item, separators=(",", ":")) + "\n")
                    try:
                        measured = grade_stream(row, events, emit)
                    except BaseException as exc:
                        emit("stream_failure", {"type": type(exc).__name__, "detail": str(exc)})
                        raise
                    add_totals(panels.setdefault(panel, {}), measured)
                exact_panel = panels.get("exhaustive", panels.get("stress"))
                require(exact_panel["native"].maxima == bounds(row), "stress/exhaustive maximum mismatch")
                summaries[row.name] = {"row": asdict(row), "resources": deterministic_summary(row),
                                       "panels": {name: summarize(arms) for name, arms in panels.items()}}
        save_new(options.output / "summary.json", {"rows": summaries, "traces_sha256": digest(traces.read_bytes())})
    except BaseException as exc:
        save_new(options.output / "failure.json", {"type": type(exc).__name__, "detail": str(exc)})
        raise


def main():
    args = argparse.ArgumentParser(description=__doc__)
    modes = args.add_mutually_exclusive_group(required=True)
    modes.add_argument("--smoke", action="store_true", help="public fixed-fixture fresh-process replay")
    modes.add_argument("--freeze", type=Path, metavar="NEW_LOCK", help="write exact-source and binary hashes")
    modes.add_argument("--heldout", type=Path, metavar="RAW_SEED_FILE", help="open fixed suite after proof and lock")
    args.add_argument("--output", type=Path, help="new smoke JSON or new held-out directory")
    args.add_argument("--lock", type=Path)
    args.add_argument("--commitment", help="prior SHA-256 commitment to a raw 32-byte key")
    args.add_argument("--confirm-after-proof", action="store_true")
    options = args.parse_args()
    if options.freeze:
        save_new(options.freeze, locked_sources())
    elif options.smoke:
        receipt = smoke()
        receipt["public_multimethod_check"] = public_baseline_check()
        if options.output:
            save_new(options.output, receipt)
        else:
            print(json.dumps(receipt, indent=2))
    else:
        run_heldout(options)


if __name__ == "__main__":
    main()
