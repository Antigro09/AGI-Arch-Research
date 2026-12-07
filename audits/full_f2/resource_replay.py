"""Recompute packed-wire costs with bounded-state raw/count/parity decoders.

The external checker may enumerate histories. A decoder gets its fixed-length
checkpoint, the public setting and goal, and an iterator yielding one frame per
actual request. The native candidate rows are independently hashed again.
"""
import csv
import hashlib
import json
import subprocess
import sys
from collections import Counter
from pathlib import Path

from audit import HERE, ROOT, settings


def wire(value, bits):
    return value.to_bytes((bits+7)//8, "little")


def ones_of_byte(b):
    # At most eight iterations and a four-bit accumulator, regardless of n.
    count = 0
    while b:
        count += b & 1
        b >>= 1
    return count


def one_count(frame, compress_to_parity):
    # LSB is always the successful frame's presence tag. Skip it.
    value = 0
    for i,b in enumerate(frame):
        piece = ones_of_byte(b & ~1 if i == 0 else b)
        value = (value ^ (piece & 1)) if compress_to_parity else value + piece
    return value


def compact_decision(method, checkpoint, n, bits, q, e, price, penalty, goal, replies):
    code = int.from_bytes(checkpoint,"little")
    if method == "raw" or (method == "parity" and bits >= n):
        return (code >> goal) & 1
    if method == "count":
        if penalty == 0:
            return 0  # oracle's lower-guess tie break
        if bits:
            if code > n-1:
                return 1  # zero target would exceed n-1 survivors
            if (code or (1 << bits)) > n:
                return 0  # no positive count has this residue
    if not bits or q <= e or penalty <= (e+1)*price:
        return 0
    for frame in replies:
        if frame[0] & 1:
            if method == "parity":
                return code ^ one_count(frame, True)
            return (code - one_count(frame, False)) % (1 << bits)
    raise AssertionError("guaranteed read did not arrive")


def physical_replay(output, binary):
    rows = list(csv.DictReader((output/"rows.csv").open()))
    indexed = {(tuple(int(r[k]) for k in ["n","B","Q","E","price","penalty","stale"]),r["method"]):r for r in rows}
    checked = 0
    native_bytes = 0
    native_rows = 0
    paired_decisions = 0
    spec = list(settings())
    for off in range(0,len(spec),40):
        chunk = spec[off:off+40]
        proc = subprocess.run([binary],input=b"".join((" ".join(map(str,x))+"\n").encode() for x in chunk),
                              capture_output=True,check=True)
        native_bytes += len(proc.stdout)
        lines = iter(proc.stdout.splitlines(keepends=True))
        for cfg in chunk:
            n,bits,q,e,p,L,stale = cfg
            h = hashlib.sha256()
            aggs = {m:Counter() for m in ["raw","count","parity"]}
            for w in range(1<<n):
                backing = wire(w,n)
                count = sum(ones_of_byte(b) for b in backing)
                caps = {"raw":w % (1 << bits), "count":count % (1 << bits),
                        "parity":w if bits>=n else (int(bool(bits)) * (count % 2))}
                for g in range(n):
                    goal = (w>>g)&1
                    masked = w & ~(1 << g)
                    if stale:
                        masked ^= 1 << (1 if g==0 else 0)
                    success = wire((masked<<1)|1,n+1)
                    for mask in range(1<<q):
                        if ones_of_byte(mask)>e:
                            continue
                        native_line = next(lines)
                        h.update(native_line)
                        native_code, native_guess, native_reads, _ = map(int, native_line.split())
                        native_rows += 1
                        for m,tot in aggs.items():
                            def replies():
                                for k in range(q):
                                    packet = wire(0,1) if mask>>k&1 else success
                                    tot["paid_reads"] += 1
                                    tot["return_bytes"] += len(packet)
                                    tot["framed_request_bytes"] += len(wire((g<<1)|1,1+(n-1).bit_length()))
                                    yield packet
                            before = tot["paid_reads"]
                            guess = compact_decision(m,wire(caps[m],bits),n,bits,q,e,p,L,g,replies())
                            assert guess in (0,1)
                            if m == "parity":
                                assert native_code == caps[m]
                                assert native_guess == guess and native_reads == tot["paid_reads"]-before
                                paired_decisions += 1
                            cost = p*(tot["paid_reads"]-before) + L*(guess != goal)
                            tot["wrong"] += int(guess != goal)
                            tot["sum_cost"] += cost
                            tot["max_cost"] = max(tot["max_cost"],cost)
                            checked += 1
            assert h.hexdigest() == indexed[cfg,"lean"]["native_sha256"]
            for m,tot in aggs.items():
                r = indexed[cfg,m]
                for key in ["wrong","paid_reads","return_bytes","framed_request_bytes","sum_cost","max_cost"]:
                    assert tot[key]==int(r[key]), (cfg,m,key,tot[key],r[key])
        assert next(lines,None) is None
    print(json.dumps({"all_native_setting_digests_reproduced": len(spec),
                      "native_vs_compact_parity_trace_matches":paired_decisions,
                      "native_result_lines":native_rows, "native_result_transport_bytes":native_bytes,
                      "compact_packed_baseline_cases":checked,
                      "source_sha256":hashlib.sha256(Path(__file__).read_bytes()).hexdigest()},indent=2))


if __name__ == "__main__":
    physical_replay(Path(sys.argv[1]), ROOT/".lake/build/bin/f2audit")
