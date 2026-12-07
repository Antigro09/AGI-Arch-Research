"""Independent fixture, statistical baselines and finite-law calibration for F1."""
from collections import defaultdict
from dataclasses import dataclass
from fractions import Fraction
import hashlib
import hmac
from itertools import product
from math import comb


@dataclass(frozen=True)
class Row:
    name: str
    stride: int
    delay: int
    width: int
    price: int
    channel: str
    horizon: int = 128


ROWS = (
    Row("primary", 4, 2, 3, 1, "iid"),
    Row("free", 4, 2, 3, 0, "iid"),
    Row("expensive", 4, 2, 3, 4, "iid"),
    Row("thin_delayed", 8, 4, 3, 1, "iid"),
    Row("width_one", 4, 2, 1, 1, "iid"),
    Row("clean", 4, 2, 3, 1, "clean"),
    Row("erasure", 4, 2, 3, 1, "erase"),
    Row("shock", 4, 2, 3, 1, "shock"),
    Row("stale", 4, 2, 3, 1, "stale"),
)
ARMS = ("candidate", "ordinary_majority", "ordinary_last", "frozen_no_buy", "frozen_subscribed")
NONE = "-"          # No arrival at this decision.
ERASED = "?"        # Scheduled report arrived but label missing.


def digest(keys, key, j, scope, k):
    msg = f"F1window1|{j}|{scope}|{k}".encode("ascii")
    return hmac.digest(keys[key], msg, hashlib.sha256)


def make_fixture(keys, j, row):
    protected = digest(keys, "initial", j, 2, 0)[0] & 1
    truths, receipts = [], []
    for s in range(2):
        first = digest(keys, "truth", j, s, 0)[0] & 1
        a = 20 + digest(keys, "truth", j, s, 1)[0] % 17
        b = 76 + digest(keys, "truth", j, s, 2)[0] % 17
        truth = [first ^ int(i >= a) ^ int(i >= b) for i in range(row.horizon)]
        reports = {}
        for i in range(0, row.horizon, row.stride):
            bit = truth[max(0, i - 32)] if row.channel == "stale" else truth[i]
            code = digest(keys, "erasures", j, s, i)[0] & 63
            if row.channel == "clean":
                rep = str(truth[i])
            elif row.channel == "erase":
                rep = ERASED
            elif row.channel == "shock" and 40 <= i < 72:
                rep = str(1 - truth[i])
            else:
                rep = ERASED if code == 0 else str(bit ^ int(code == 1))
            reports[i] = rep
        truths.append(truth)
        receipts.append(reports)
    return protected, truths, receipts


def arrivals(reports, row, t):
    i = t - row.delay - 1
    return tuple(rep.get(i, NONE) for rep in reports)


def statistical_step(weight, votes, event, width):
    if event == NONE:
        return weight, votes
    votes = (votes + event)[-width:]
    return (int(2 * votes.count("1") > width) if len(votes) == width else weight), votes


def index_oracle(report, row, t):
    visible = [i for i in range(t) if i % row.stride == 0 and i + row.delay < t]
    latest = visible[-row.width:]
    votes = "".join(report[i] for i in latest)
    pred = int(len(latest) == row.width and 2 * votes.count("1") > row.width)
    return latest, votes, pred


def scoped_prefix_bounds(truth, reports, row, predictions):
    full_bad = []
    for t in range(row.horizon):
        indices, _, _ = index_oracle(reports, row, t)
        if len(indices) == row.width:
            bad = sum(reports[i] != str(truth[i]) for i in indices)
            if 2 * bad >= row.width:
                full_bad.append(t)
    errors = switches = purchases = 0
    prefixes = []
    for t in range(row.horizon + 1):
        if t:
            i = t - 1
            errors += int(predictions[i] != truth[i])
            switches += int(i > 0 and truth[i] != truth[i - 1])
            purchases += int(i % row.stride == 0)
        value = errors + row.price * purchases
        bound = (row.delay + row.stride * row.width + 1) * (switches + 1) + row.price * (t // row.stride + 1)
        prefixes.append([errors, switches, purchases, value, bound])
    violations = [t for t, p in enumerate(prefixes) if p[3] > p[4]]
    return {"bad_clocks": full_bad, "qualifies": not full_bad, "prefixes": prefixes,
            "bound_exceeded_prefixes": violations}


def safe_mass(n, w):
    states = {(): 1}
    for _ in range(n):
        nxt = defaultdict(int)
        for tail, count in states.items():
            for bit, mult in ((0, 31), (1, 1)):
                window = tail + (bit,)
                if len(window) == w and 2 * sum(window) >= w:
                    continue
                suffix = window[-(w - 1):] if w > 1 else ()
                nxt[suffix] += count * mult
        states = nxt
    return Fraction(sum(states.values()), 32**n)


def calibration():
    checks = 0
    for n in range(9):
        for w in (1, 2, 3):
            good_mass = sum(
                31**(n-sum(bits)) for bits in product((0,1), repeat=n)
                if all(2 * sum(bits[i:i+w]) < w for i in range(n-w+1))
            )
            assert safe_mass(n,w) == Fraction(good_mass, 32**n)
            checks += 1
    row = ROWS[0]
    n = sum(i + row.delay + 1 < row.horizon for i in range(0, row.horizon, row.stride))
    w = row.width
    single = Fraction(sum(comb(w,b)*31**(w-b) for b in range((w+1)//2, w+1)), 32**w)
    windows = n - w + 1
    per_head = safe_mass(n,w)
    result = {"exact_enumeration_checks": checks, "arrivals": n, "distinct_windows": windows,
              "single_window_failure": str(single), "law": "iid bad 1/32 per scheduled scope report"}
    for heads in (1, 2, 16):
        failure = 1 - per_head**heads
        union = heads * windows * single
        assert 0 < failure < 1 and failure <= union
        result[str(heads)] = {"exact_failure": str(failure), "failure_decimal": float(failure),
                              "union_bound": str(union), "union_decimal": float(union)}
    return result
