"""Fresh-exec line client for the native Lean WindowAdapter."""
from contextlib import contextmanager
import hashlib
import os
from pathlib import Path
import select
import subprocess
import tempfile
import time


def sha(b):
    return hashlib.sha256(b).hexdigest()


def payload(bits, votes):
    return " ".join([bits] + [(w.replace("?", "E") or "-") for w in votes])


class Native:
    def __init__(self, proc, record):
        self.p = proc
        self.record = record

    def query(self, command):
        self.p.stdin.write((command + "\n").encode("ascii"))
        self.p.stdin.flush()
        if not select.select([self.p.stdout], [], [], 5)[0]:
            raise TimeoutError(f"native read timed out on {command!r}")
        reply = self.p.stdout.readline(1024).decode("ascii").rstrip("\r\n")
        self.record["exchanges"] += 1
        return reply

    def state(self, command):
        parts = self.query(command).split(" ")
        if len(parts) != 7 or parts[0] != "STATE":
            raise ValueError(f"bad native reply {parts!r} to {command!r}")
        bits, v0, v1 = parts[1:4]
        assert len(bits) == 3 and all(v in "01" for v in bits)
        signs = tuple(map(int, parts[4:]))
        assert signs == tuple(2 * int(b) - 1 for b in bits)
        votes = tuple(("" if x == "-" else x.replace("E","?")) for x in (v0,v1))
        assert all(ch in "01?" for w in votes for ch in w)
        return bits, votes, signs

    def load(self, width, snapshot):
        assert "\n" not in snapshot
        return self.state(f"L {width} {snapshot}")

    def step(self, events):
        x = ["N" if a == "-" else "E" if a == "?" else a for a in events]
        return self.state("S " + " ".join(x))

    def forward(self,bits):
        parts = self.query("F " + bits).split(" ")
        assert len(parts)==4 and parts[0]=="FORWARD"
        return tuple(map(int,parts[1:]))


@contextmanager
def launch(binary, label, launches):
    with tempfile.TemporaryDirectory(prefix="f1-independent-") as cwd:
        p = subprocess.Popen([str(binary)], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE, cwd=cwd, close_fds=True,
                             env={"LC_ALL":"C","TZ":"UTC","PATH":"/usr/bin:/bin"})
        receipt = {"label":label, "pid":p.pid, "cwd_initially_empty":not os.listdir(cwd),
                   "exchanges":0, "started_ns":time.time_ns()}
        launches.append(receipt)
        try:
            yield Native(p,receipt)
        finally:
            try:
                p.stdin.close()
                p.wait(timeout=5)
            except (BrokenPipeError, subprocess.TimeoutExpired):
                if p.poll() is None:
                    p.kill()
                    p.wait(timeout=5)
            receipt.update(exit_code=p.returncode, ended_ns=time.time_ns(),
                           stderr=p.stderr.read(4096).decode(errors="replace"))
            p.stdout.close()
            p.stderr.close()
            if p.returncode:
                raise RuntimeError(f"native child failed {receipt}")


def native_trace(binary, width, initial, tape, cuts, label, launches, resets):
    start = 0
    trace = []
    snapshot = initial
    prev_pid = None
    for stop in list(cuts) + [len(tape)]:
        assert start <= stop <= len(tape)
        with launch(binary, f"{label}/{start}-{stop}", launches) as cli:
            bits, votes, signs = cli.load(width, snapshot)
            assert payload(bits, votes) == snapshot
            if prev_pid is not None:
                assert cli.p.pid != prev_pid
                assert (bits,votes,signs) == trace[-1]
                resets.append({"label":label, "cut_after_decision":start-1, "old_pid":prev_pid,
                               "new_pid":cli.p.pid, "snapshot":snapshot,
                               "sha256":sha(snapshot.encode("ascii")), "wire_bytes":len(snapshot),
                               "weight_ascii_bytes":3, "windows_ascii_bytes":sum(len(v) or 1 for v in votes),
                               "field_separators":2})
            for events in tape[start:stop]:
                state = cli.step(events)
                trace.append(state)
                assert max(map(len,state[1])) <= width
            prev_pid = cli.p.pid
        if stop>start:
            snapshot = payload(trace[-1][0], trace[-1][1])
        start = stop
    return trace
