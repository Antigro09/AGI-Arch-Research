"""Reproduce the fixed full F2 audit with the actual executable and an independent oracle."""
import argparse
import csv
import hashlib
import itertools
import json
import subprocess
from collections import Counter
from fractions import Fraction
from pathlib import Path

from oracle import Oracle, canonical_partitions, cells_for, encode, popcount

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
PRICES = [(0, 0), (0, 7), (2, 0), (1, 7), (5, 2), (2, 4)]
METHODS = ("lean", "raw", "count", "parity")
PROTOCOL_SHA = "56849211a8c817627c9656648b8b31bc017d9a35fb79224dbaaf8d27edaa6587"


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def settings():
    for n in [1, 2, 3]:
        for q in range(4):
            for e in range(q + 2):
                for price, penalty in PRICES:
                    for bits in range(n + 2):
                        yield n, bits, q, e, price, penalty, 0
    for n in [4, 6, 8, 10]:
        yield n, 1, 3, 1, 2, 7, 0
    yield 4, 1, 3, 1, 2, 7, 1


def frontier(n, bits, q, e, price, penalty):
    if bits >= n:
        return 0
    if bits == 0 or q <= e:
        return penalty
    return min(penalty, (e + 1) * price)


def packed(value, bits):
    assert 0 <= value < (1 << bits)
    return value.to_bytes((bits + 7) // 8, "little")


def controls(binary):
    actual = subprocess.run([binary, "--controls"], capture_output=True, check=True, text=True)
    expected = []
    for q in range(4):
        for price in [0, 2]:
            for mask in range(1 << q):
                for depth in range(q + 2):
                    expected.append((q, price, mask, depth, depth * price if depth <= q else -1))
    observed = [tuple(map(int, line.split())) for line in actual.stdout.splitlines()]
    assert observed == expected, (observed[:3],expected[:3])
    return {"native_chain_cases":len(expected), "illegal_cases":sum(r[-1] == -1 for r in observed),
            "sha256": hashlib.sha256(actual.stdout.encode()).hexdigest()}


def leakage_checks():
    flips = 0
    inadmissible = 0
    for n in [1,2,3]:
        for w, g in itertools.product(range(1 << n), range(n)):
            alternate = w ^ (1 << g)
            assert (w & ~(1 << g)) == (alternate & ~(1 << g))
            flips += 1
    for q in range(4):
        for e in range(q+2):
            for s in range(1 << q):
                if popcount(s) > e:
                    inadmissible += 1
    return {"single_goal_flips":flips, "excluded_schedule_parameters":inadmissible}


def streaming_parity(n, bits, q, e, price, penalty, code, goal, mask, reply):
    if bits >= n:
        return (code >> goal) & 1, 0
    if bits == 0 or q <= e or penalty <= (e + 1) * price:
        return 0, 0
    for k in range(q):
        if not ((mask >> k) & 1):
            return code ^ (popcount(reply) & 1), k + 1
    raise AssertionError("guaranteed read did not arrive")


def record(stats, prefix_bits, truth, guess, valid_cost, reads, q, mask, n, price, penalty):
    assert 0 <= reads <= q and guess in [0,1]
    wrong = int(guess != truth)
    cost = wrong * penalty + reads * price
    assert valid_cost is None or valid_cost == cost, (valid_cost,cost)
    failures = popcount(mask & ((1 << reads) - 1))
    successes = reads - failures
    stats["cases"] += 1
    stats["wrong"] += wrong
    stats["max_cost"] = max(stats["max_cost"],cost)
    stats["sum_cost"] += cost
    stats["paid_reads"] += reads
    stats["failures"] += failures
    stats["successes"] += successes
    stats["return_bits"] += failures + successes*(n+1)
    stats["return_bytes"] += failures * len(packed(0,1)) + successes * prefix_bits
    stats["price_paid"] += reads*price
    stats["max_reads"] = max(stats["max_reads"],reads)


class Measurements:
    def __init__(self):
        self.oracle_key = None
        self.orc = None
        self.opt_key = None
        self.opt = None
        self.table = []
        self.histories = 0
        self.cross_goal_checks = 0
        self.checkpoint_map = {}

    def row(self, cfg, lines):
        n, bits, q, e, price, penalty, stale = cfg
        key = n, price, penalty
        if self.oracle_key != key:
            self.oracle_key = key
            self.orc = Oracle(*key)
        oracle = self.orc
        ok = n, q, e, price, penalty
        if n <= 3 and self.opt_key != ok:
            self.opt_key = ok
            self.opt = oracle.all_encoder_optima(q, e)
        key = n, bits
        word_codes = self.checkpoint_map.setdefault(key, {})
        history_actions = {}
        groups = {m:cells_for(m, n, bits) for m in METHODS[1:]}
        metrics = {m: Counter() for m in METHODS}
        codes = {m:set() for m in METHODS}
        masks = [s for s in range(1 << q) if popcount(s) <= e]
        native_sha = hashlib.sha256()
        for world in range(1 << n):
            backing = packed(world, n)
            assert int.from_bytes(backing,"little") == world
            native_code = None
            for goal in range(n):
                truth = (world >> goal) & 1
                reply = world & ~(1 << goal)
                if stale:
                    reply ^= 1 << (1 if goal == 0 else 0)
                serialized = packed((reply << 1) | 1, 1+n)
                for mask in masks:
                    line = next(lines)
                    native_sha.update(line.encode())
                    code, guess, reads, native_cost = map(int, line.split())
                    assert native_cost >= 0
                    assert int.from_bytes(packed(code,bits),"little") == code
                    if native_code is None:
                        native_code = code
                    assert native_code == code
                    self.cross_goal_checks += 1
                    # Encoding is independent even of the separate price/schedule grid.
                    assert word_codes.setdefault(world,code) == code
                    codes["lean"].add(code)
                    prefix = ()
                    for j in range(reads+1):
                        action = 2 if j < reads else guess
                        h = (code, goal, prefix)
                        assert history_actions.setdefault(h,action) == action
                        if j < reads:
                            prefix += (0 if (mask >> j)&1 else int.from_bytes(serialized,"little"),)
                    record(metrics["lean"],len(serialized),truth,guess,native_cost,reads,q,mask,n,price,penalty)
                    for m in METHODS[1:]:
                        code = encode(m,n,bits,world)
                        codes[m].add(code)
                        assert int.from_bytes(packed(code,bits),"little") == code
                        if m == "raw":
                            guess = (code >> goal)&1
                            reads = 0
                        elif m == "parity":
                            guess, reads = streaming_parity(n,bits,q,e,price,penalty,code,goal,mask,reply)
                        else:
                            guess, reads = oracle.recover(groups[m][code],goal,q,e,mask,reply)
                        if m == "parity":
                            other_guess, other_reads = oracle.recover(groups[m][code],goal,q,e,mask,reply)
                            # With zero error penalty either guess is minimax. Compare costs as well
                            # as the decisions whenever a wrong bit can incur a positive penalty.
                            assert reads == other_reads
                            assert penalty == 0 or guess == other_guess
                        record(metrics[m],len(serialized),truth,guess,None,reads,q,mask,n,price,penalty)
        target = frontier(n,bits,q,e,price,penalty)
        self.histories += len(history_actions)
        for m in METHODS:
            s = metrics[m]
            fixed = None
            all_codes = self.opt[bits] if n <= 3 else None
            if not stale:
                if m in ["lean","parity"]:
                    assert s["max_cost"] == target
                if n <= 3:
                    assert all_codes == target
                    if m != "lean":
                        fixed = oracle.peak(groups[m].values(),q,e)
                        assert s["max_cost"] == fixed
            self.table.append({
                "n":n, "B":bits, "Q":q, "E":e, "price":price, "penalty":penalty,
                "stale":stale, "method":m, **s,
                "mean_cost":str(Fraction(s["sum_cost"], s["cases"])),
                "wrong_fraction":str(Fraction(s["wrong"], s["cases"])),
                "framed_request_bytes":s["paid_reads"]*((1+(n-1).bit_length()+7)//8),
                "public_setting_bytes_uleb128":sum(max(1,(x.bit_length()+6)//7) for x in cfg[:6]),
                "frontier_in_class":target if not stale else None,
                "all_encoder_minimax":all_codes if not stale else None,
                "method_oracle_minimax":fixed,
                "used_checkpoint_codes":len(codes[m]),
                "information_bits_required":(len(codes[m])-1).bit_length(),
                "checkpoint_bytes":len(packed(0,bits)),
                "backing_bytes":len(packed(0,n)),
                "schedule_bytes":len(packed(0,q)),
                "goal_bytes":len(packed(0,(n-1).bit_length())),
                "native_sha256":native_sha.hexdigest() if m == "lean" else None,
            })


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--binary", type=Path, default=ROOT/".lake/build/bin/f2audit")
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    assert digest(HERE/"PROTOCOL.md") == PROTOCOL_SHA
    args.output.mkdir(parents=True,exist_ok=True)
    binary = args.binary.resolve()
    summary = {**controls(binary), **leakage_checks()}
    mm = Measurements()
    requests = list(settings())
    # Use batches so requests cannot fill the child's stdin while its stdout is waiting.
    for offset in range(0,len(requests),40):
        batch = requests[offset:offset+40]
        text = "".join(" ".join(map(str,cfg))+"\n" for cfg in batch)
        result = subprocess.run([binary],input=text,text=True,capture_output=True,check=True)
        lines = iter(result.stdout.splitlines(keepends=True))
        for cfg in batch:
            mm.row(cfg,lines)
        assert next(lines,None) is None
    with (args.output/"rows.csv").open("w",newline="") as f:
        writer = csv.DictWriter(f,fieldnames=mm.table[0].keys())
        writer.writeheader()
        writer.writerows(mm.table)
    summary.update({"settings":len(requests), "native_cases":sum(r["cases"] for r in mm.table if r["method"]=="lean"),
                    "distinct_information_history_checks":mm.histories,
                    "checkpoint_consistency_observations":mm.cross_goal_checks,
                    "small_encoder_partitions":{f"n{n}":len(canonical_partitions(n)) for n in (1,2,3)},
                    "sha256":{str(p.relative_to(ROOT) if p.is_relative_to(ROOT) else p):digest(p)
                              for p in (binary,HERE/"PROTOCOL.md",HERE/"audit.py",HERE/"oracle.py",
                                        ROOT/"src/F2AuditMain.lean",ROOT/"src/F2Upper.lean",ROOT/"src/Target.lean",
                                        args.output/"rows.csv")}})
    (args.output/"summary.json").write_text(json.dumps(summary,indent=2)+"\n")
    print(json.dumps(summary,indent=2))


if __name__ == "__main__":
    main()
