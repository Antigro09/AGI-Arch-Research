"""Run and replay D1 from the AGI checkout. See PROTOCOL.md and RESULTS.md."""
import argparse
from datetime import datetime, timezone
import gzip
from hashlib import sha256
import io
from itertools import islice, zip_longest
import json
from pathlib import Path
import platform
import resource
import subprocess
import sys
from time import monotonic

from grid import cases
from score import Score, ROUND_FIELDS, EPISODE_FIELDS

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BINARY = ROOT / ".lake/f4/bin/f4D1"
LOCK = HERE / "SOURCE_LOCK.json"
SOURCES = [BINARY, ROOT / "src/Target.lean", ROOT / "src/F4Target.lean",
           ROOT / "src/F4D1Main.lean", ROOT / "lean-toolchain", ROOT / "lakefile.f4.toml",
           HERE / "PROTOCOL.md", HERE / "grid.py", HERE / "score.py", HERE / "run.py"]


def digest(p):
    return sha256(p.read_bytes()).hexdigest()


def save(path, data):
    with path.open("x") as f:
        json.dump(data, f, indent=2, sort_keys=True)
        f.write("\n")


def sources():
    return {str(f.relative_to(ROOT)): digest(f) for f in SOURCES}


def utc():
    return datetime.now(timezone.utc).isoformat()


def wire(case):
    _, _, size, budget, rows = case
    fields = [size, budget, len(rows), *(v for row in rows for v in row)]
    return " ".join(map(str, fields))


def replay(folder, public):
    scorer = Score()
    count = 0
    with gzip.open(folder / "raw.jsonl.gz", "rt") as f:
        for record, case in zip_longest(f, cases(public=public)):
            if record is None or case is None:
                raise ValueError("receipt count differs from complete ordered grid")
            raw = json.loads(record)
            panel, idx, size, budget, rows = case
            if raw[:5] != [panel, idx, size, budget, list(map(list, rows))]:
                raise ValueError(f"receipt input differs from generated case {panel} {idx}")
            flags = scorer.episode(*raw[:6])
            if flags != raw[6]:
                raise ValueError(f"independent assumption flags differ for {panel} {idx}")
            count += 1
    result = scorer.result(public)
    if result != json.loads(json.dumps(result)):
        # Integer histogram keys become strings in JSON. Normalize for comparison.
        result = json.loads(json.dumps(result))
    if result != json.loads((folder / "score.json").read_text()):
        raise ValueError("independent summary reproduction disagrees")
    if scorer.tree_rows != json.loads((folder / "trees.json").read_text()):
        raise ValueError("independent adaptive tree reproduction disagrees")
    return {"status": result["status"], "replayed_episodes": count,
            "replayed_rounds": result["total"]["rounds"],
            "receipt_sha256": digest(folder / "raw.jsonl.gz"),
            "score_sha256": digest(folder / "score.json"),
            "trees_sha256": digest(folder / "trees.json")}


def run(folder, public):
    folder.mkdir(exist_ok=False)
    if not public:
        recorded = json.loads(LOCK.read_text())
        if recorded["files"] != sources():
            raise RuntimeError("source lock disagrees before opening")
    started = monotonic()
    start_utc = utc()
    scorer = Score()
    case_stream = iter(cases(public))
    wire_hash, native_hash = sha256(), sha256()
    with (folder / "raw.jsonl.gz").open("xb") as raw_file:
        with gzip.GzipFile(filename="", mode="wb", fileobj=raw_file, compresslevel=6, mtime=0) as zipped:
            with io.TextIOWrapper(zipped, encoding="utf-8", newline="\n") as out:
                while True:
                    batch = list(islice(case_stream, 512))
                    if not batch:
                        break
                    buf = ("\n".join(map(wire, batch)) + "\n").encode()
                    wire_hash.update(buf)
                    result = subprocess.run([str(BINARY)], input=buf, stdout=subprocess.PIPE,
                                            stderr=subprocess.PIPE, check=True, timeout=120)
                    native_hash.update(result.stdout)
                    lines = result.stdout.splitlines()
                    if len(lines) != len(batch):
                        raise ValueError("native batch length differs")
                    for case, native_line in zip(batch, lines):
                        panel, idx, size, budget, rs = case
                        rows = [list(r) for r in rs]
                        native = list(map(int, native_line.split()))
                        flags = scorer.episode(panel, idx, size, budget, rows, native)
                        json.dump([panel, idx, size, budget, rows, native, flags], out,
                                  separators=(",", ":"))
                        out.write("\n")
    score = scorer.result(public)
    save(folder / "score.json", score)
    save(folder / "trees.json", scorer.tree_rows)
    replayed = replay(folder, public)
    save(folder / "replay.json", replayed)
    unit = "bytes" if sys.platform == "darwin" else "platform ru_maxrss units"
    resource_data = dict(start_utc=start_utc, end_utc=utc(), elapsed_seconds=monotonic()-started,
                         python=platform.python_version(), platform=platform.platform(),
                         maxrss_units=unit, driver_ru_maxrss=resource.getrusage(resource.RUSAGE_SELF).ru_maxrss,
                         max_child_ru_maxrss=resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss,
                         stdin_sha256=wire_hash.hexdigest(), stdout_sha256=native_hash.hexdigest(),
                         binary=str(BINARY.relative_to(ROOT)), batch_size=512,
                         source_lock_sha256=None if public else digest(LOCK), argv=sys.argv)
    save(folder / "runtime.json", resource_data)
    print(json.dumps(replayed, sort_keys=True))
    return 0 if score["status"] == "PASS" else 1


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("mode", choices=["public", "lock", "official", "replay"])
    parser.add_argument("--public", action="store_true", help="select public receipts for replay")
    args = parser.parse_args()
    if Path.cwd().resolve() != ROOT:
        raise SystemExit(f"run from {ROOT}")
    if args.mode == "lock":
        passed = replay(HERE / "public", True)
        if passed["status"] != "PASS":
            raise SystemExit("public rehearsal failed")
        save(LOCK, dict(files=sources(), utc=utc(), public=passed,
                        adapter_episode_fields=EPISODE_FIELDS, adapter_round_fields=ROUND_FIELDS,
                        python=platform.python_version(),
                        toolchain=subprocess.check_output(["lake", "--version"], text=True).strip()))
        print(digest(LOCK))
        return 0
    if args.mode == "replay":
        print(json.dumps(replay(HERE / ("public" if args.public else "official"), args.public), sort_keys=True))
        return 0
    return run(HERE / args.mode, args.mode == "public")


if __name__ == "__main__":
    raise SystemExit(main())
