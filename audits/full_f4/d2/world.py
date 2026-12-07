"""F4 local RGB rooms. Observation and scorer records travel on separate interfaces."""
from collections import deque
from dataclasses import dataclass
from functools import lru_cache
from hashlib import sha256
import json
import random

FAMILIES = ("fork", "compound", "inspection")
SPLITS = ("train", "cal", "test")
FRAME_SIZE = 24
TRAIN_KEY = "f4-public-training-v1"
CAL_KEY = "f4-public-calibration-v1"
GROUPS = [[0, 1], [2], [3]]
DIRECTIONS = ((0, 1), (1, 0), (0, -1), (-1, 0))


def digest(value):
    return sha256(json.dumps(value, separators=(",", ":"), sort_keys=True).encode()).hexdigest()


def seed(*values):
    return int(digest(values)[:16], 16)


def neighbors(point, floor):
    x, y = point
    return tuple((x + dx, y + dy) for dx, dy in DIRECTIONS if (x + dx, y + dy) in floor)


def distances(start, floor):
    todo = deque([start])
    reached = {start: 0}
    while todo:
        here = todo.popleft()
        for other in neighbors(here, floor):
            if other not in reached:
                reached[other] = reached[here] + 1
                todo.append(other)
    return reached


def canonical(mask, n):
    """D4 orbit representative, including dimensions, independent of names/colors/ports."""
    rotations = []
    points = tuple(mask)
    for _ in range(4):
        for cells in (points, tuple((n - 1 - x, y) for x, y in points)):
            rotations.append(tuple(sorted(y * n + x for x, y in cells)))
        points = tuple((n - 1 - y, x) for x, y in points)
    return digest([n, min(rotations)])


def room_floor(family, n, rng):
    while True:
        grid = {(x, y) for x in range(n) for y in range(n)}
        if family == "fork":
            # A Y-like trunk feeds independently carved side passages.
            c = n // 2
            trunk = {(c, y) for y in range(c, n)}
            trunk.update((max(0, c - j), max(0, c - j)) for j in range(c + 1))
            trunk.update((min(n - 1, c + j), max(0, c - j)) for j in range(c + 1))
            trunk.update((c - j, c - j + 1) for j in range(1, c + 1))
            trunk.update((c + j, c - j + 1) for j in range(1, c + 1))
            floor = {p for p in sorted(grid) if p in trunk or rng.random() > .28}
        elif family == "compound":
            # Two partition walls with distinct gate openings; floors and crossings vary.
            floor = {p for p in sorted(grid) if rng.random() > .12}
            for x in (n // 3, 2 * n // 3):
                openings = set(rng.sample(range(n), max(2, n // 4)))
                for y in range(n):
                    if y in openings:
                        floor.update(((x - 1, y), (x, y), (x + 1, y)))
                    else:
                        floor.discard((x, y))
        else:
            # Freestanding cabinet islands, with narrow inspection aisles between them.
            floor = {p for p in sorted(grid) if rng.random() > .09}
            for _ in range(n * n // 12):
                x, y = rng.randrange(n - 1), rng.randrange(n - 1)
                floor.difference_update(((x, y), (x + 1, y), (x, y + 1)))
        if not floor:
            continue
        connected = set(distances(min(floor), floor))
        if len(connected) >= n * n // 2:
            return frozenset(connected)


@dataclass(frozen=True)
class Layout:
    split: str
    family: str
    index: int
    size: int
    floor: frozenset
    doors: tuple
    dispensers: frozenset
    palette: int
    legend: tuple
    settling_ms: tuple
    geometry_sha256: str

    def manifest(self):
        hardware = [self.geometry_sha256, self.doors, sorted(self.dispensers), self.settling_ms]
        return {"split": self.split, "family": self.family, "index": self.index,
                "generator_id": f"{self.split}/{self.family}/{self.index}", "size": self.size,
                "geometry_sha256": self.geometry_sha256,
                "asset_alias_sha256": digest([self.palette, self.legend]),
                "mechanic_instance_sha256": digest(hardware)}


def make_layout(split, family, index, key):
    if split not in SPLITS or family not in FAMILIES or index < 0:
        raise ValueError((split, family, index))
    rng = random.Random(seed("geometry-v1", split, family, index, key))
    n = (11 if index % 2 == 0 else 17) if split == "test" else 7
    floor = room_floor(family, n, rng)
    fixtures = rng.sample(sorted(floor), max(7, len(floor) // 5))
    rest = sorted(floor - set(fixtures))
    keys = frozenset(rng.sample(rest, max(2, len(rest) // 9)))
    palette = 8 * SPLITS.index(split) + rng.randrange(8)
    legend = tuple(rng.randrange(2) for _ in range(4))
    # Physical relay settling ranges are disjoint, with overlapping integer price bins.
    settling = tuple(90 + 8 * SPLITS.index(split) + 32 * rng.randrange(6) for _ in range(4))
    return Layout(split, family, index, n, floor, tuple(fixtures), keys, palette,
                  legend, settling, canonical(floor, n))


@lru_cache(maxsize=8192)
def route_menu(layout, here):
    hops = distances(here, layout.floor)
    ports = sorted(((hops[p], i, p) for i, p in enumerate(layout.doors) if p != here))
    return tuple(ports[:3])


def bits(world):
    return tuple((world >> j) & 1 for j in range(3))


def effective_rule(split, condition):
    # The pre-opening separation preserves the public inversion fixture while
    # reserving the cross-coupled strike wiring exclusively for official layouts.
    if split == "test":
        return {"changed": "cross_lock", "double": "cross_lock_key_reversal"}.get(condition, condition)
    return condition


def access(family, rule, state):
    a, b, key = state
    # The published rule card is also used by the physical strike mechanism.
    if rule in ("changed", "double"):
        a ^= 1
    if rule in ("cross_lock", "cross_lock_key_reversal"):
        a ^= b
    if rule in ("double", "cross_lock_key_reversal"):
        key ^= 1
    if family == "fork":
        return (not a, not b or key, True)
    if family == "compound":
        return (not a or key, not b and (a or key), not b or not key)
    return (not a and not key, not b, (a == b) or key)


@lru_cache(maxsize=2048)
def losses(family, rule, lengths):
    table = []
    for w in range(8):
        state = bits(w)
        open_routes = access(family, rule, state)
        route_cost = [min(6, d) + bias for d, bias in zip(lengths, (0, 1, 4))]
        absolute = [9] + [cost if ok else 17 + cost for ok, cost in zip(open_routes, route_cost)]
        best = min(absolute)
        table.append([v - best for v in absolute])
    return table


def bound_symbols(state, masks):
    a, b, k = state
    return [v ^ mask for v, mask in zip((a, a, b, k), masks)]


REPLIES = [[a, b, k, 1] for a, b, k in map(bits, range(8))]


@dataclass(frozen=True)
class LocalPort:
    """One connected electrical contact. The reporting API accepts just this wire."""
    high: int


def sample_contact(port):
    return int(bool(port.high))


def _rgb(layout, here, routes, visible_symbol):
    return render_frame(layout, here, tuple(r[2] for r in routes), visible_symbol)


@lru_cache(maxsize=8192)
def render_frame(layout, here, destinations, symbol):
    """7x7 local viewport and an enlarged optical view of the first lock's face."""
    skin = layout.palette
    family = FAMILIES.index(layout.family)
    wall = (35 + skin * 2, 30 + family * 15, 56 + skin)
    floor = (95 + skin * 2, 96 + family * 12, 86 + skin)
    colors = {0: wall, 1: floor, 2: (184, 126, 55), 3: (84, 187, 189),
              4: (210, 158, 213), 5: (65, 145, 78), 6: (240, 226, 111)}
    bitmap = bytearray(wall * (FRAME_SIZE ** 2))

    def paint(x, y, w, h, color):
        stripe = bytes(color) * w
        for yy in range(y, y + h):
            at = 3 * (yy * FRAME_SIZE + x)
            bitmap[at:at + 3 * w] = stripe

    for dy in range(-3, 4):
        for dx in range(-3, 4):
            p = (here[0] + dx, here[1] + dy)
            kind = int(p in layout.floor)
            if p in destinations:
                kind = 2 + destinations.index(p)
            elif p in layout.dispensers:
                kind = 5
            if p == here:
                kind = 6
            paint((dx + 3) * 2, (dy + 3) * 3, 2, 3, colors[kind])
    # Different cabinet housings and ink colors on each split. The optical slit
    # shape is stable; 0/1 are horizontal/vertical marks and missing is shuttered.
    paint(14, 3, 10, 16, (122 + skin * 3, 88 + family * 13, 99 + skin * 2))
    plate = (40 + skin, 49 + skin, 52 + skin)
    ink = (226 - skin, 213 + skin, 191 - skin)
    paint(15, 5, 8, 12, plate)
    if symbol == 0:
        paint(15, 10, 8, 2, ink)
    elif symbol == 1:
        paint(18, 5, 2, 12, ink)
    else:
        for y in (6, 9, 12, 15):
            paint(15, y, 8, 1, (101 + skin, 103 + skin, 105 + skin))
    # A fixed cabinet rim pattern changes with the actual material.
    for y in range(1 + (skin % 3), 23, 3 + (skin % 2)):
        paint(23, y, 1, 1, (84, 75 + skin, 93))
    return bytes(bitmap)


class Episode:
    def __init__(self, layout, episode_seed, mechanics="familiar", sensors="fresh"):
        if mechanics not in ("familiar", "changed", "double"):
            raise ValueError(mechanics)
        if sensors not in ("fresh", "stale", "unregistered", "alias", "anchor", "joint"):
            raise ValueError(sensors)
        self.layout, self.seed, self.mechanics, self.sensors = layout, episode_seed, mechanics, sensors
        self.rule = effective_rule(layout.split, mechanics)
        self.tick, self.previous_action = 0, -1
        rng = random.Random(seed("initial", layout.manifest()["generator_id"], episode_seed))
        self.here = rng.choice(sorted(layout.floor))
        self.key = rng.randrange(2)
        self.locked = tuple(rng.randrange(2) for _ in layout.doors)
        origin = rng.choice(neighbors(self.here, layout.floor))
        old_routes = route_menu(layout, origin)
        self.past_states = [self._state(old_routes)]
        past = bound_symbols(self.past_states[0], self._masks(-1))
        self.prev_rgb = _rgb(layout, origin, old_routes, past[0])
        self.prev_messages = (None, *past[1:])
        self._seen = None

    def _state(self, routes):
        return self.locked[routes[0][1]], self.locked[routes[1][1]], self.key

    def _masks(self, t):
        phase = (t // 2) & 1
        return tuple(x ^ phase for x in self.layout.legend)

    def _sensor_tokens(self, state, rng):
        mode = self.sensors
        now = bound_symbols(state, self._masks(self.tick))
        age = 0
        if mode in ("stale", "joint", "unregistered"):
            # Three consecutive positions in each four-tick burst reuse a past
            # exposure and its derived caption. Alternating packet ages reorder it.
            phase = (self.tick + seed("burst", self.seed) % 4) % 4
            if phase != 3:
                age = min(1 if phase == 1 else 2, len(self.past_states))
                previous = bound_symbols(self.past_states[-age], self._masks(self.tick - age))
                now[:2] = previous[:2]
                if mode in ("joint", "unregistered"):
                    now[2] = now[2] ^ int(now[0] != bound_symbols(state, self._masks(self.tick))[0])
            elif self.tick % 2 == 1:
                now[2] = self.prev_messages[2]
        if mode in ("alias", "joint"):
            # Unpublished camera dialect change; the receiver retains the printed legend.
            now[0] ^= 1
            now[1] ^= 1
        if rng.random() < (.06 if mode == "fresh" else .17):
            now[0] = now[1] = None
        if rng.random() < .07:
            now[2] = None
        if rng.random() < .10:
            now[3] = None
        if rng.random() < .035:
            now[0] = None
        return now, age

    def observe(self):
        if self._seen is not None:
            return self._seen
        layout, here, tick = self.layout, self.here, self.tick
        routes = route_menu(layout, here)
        lengths = tuple(r[0] for r in routes)
        state = self._state(routes)
        masks = self._masks(tick)
        local_rng_seed = seed("observable-tape", self.seed, tick, here)
        symbols, age = self._sensor_tokens(state, random.Random(local_rng_seed))
        prices = [1 + (ms + 16 * d) // 120 for ms, d in zip(layout.settling_ms, (*lengths[:2], 0, 0))]
        # A spring contact can be sampled only across three or fewer open tiles.
        legal = [j for j in range(2) if lengths[j] <= 3] + [2, 3]
        next_truth = sum(v << i for i, v in enumerate(state))
        expected = [bound_symbols(bits(w), masks) for w in range(8)]
        rgb = _rgb(layout, here, routes, symbols[0])
        public = {
            "expected": expected, "groups": GROUPS, "losses": losses(layout.family, self.rule, lengths),
            "source_losses": losses(layout.family, "familiar", lengths),
            "replies": REPLIES, "legal": legal, "prices": prices, "fault_cap": 1, "erase_cap": 1,
            "aliases": list(masks), "epoch": tick // 2, "position": list(here),
            "previous_action": self.previous_action,
            "rule_card": [layout.family, self.rule], "route_lengths": list(lengths),
            "acquisition": {"installed_map": 1, "rule_card": 1, "alias_legend": 1, "source_register": 1,
                            "local_menu": 1, "price": 0},
            "rgb": rgb, "prev_rgb": self.prev_rgb,
            "messages": [None, *symbols[1:]], "prev_messages": list(self.prev_messages),
            "sensor_ticks": [tick - age, tick - age, tick, tick],
        }
        contacts = (LocalPort(self.locked[routes[0][1]]), LocalPort(self.locked[routes[1][1]]),
                    LocalPort(self.key), LocalPort(1))
        channels = []
        for q, port in enumerate(contacts):
            r = random.Random(seed(local_rng_seed, "channel", q))
            tape = [r.random() >= .22, True] if q in legal else [False, False]
            current = sample_contact(port)
            # A stale relay returns the previous station's latched reading on that socket.
            cached = self.sensors in ("joint", "anchor") and q != 3
            payload = sample_contact(LocalPort(self.past_states[-1][q])) if cached else current
            channels.append({"tape": tape, "payload": payload, "origin_tick": tick - int(cached)})
        audit = {"truth": next_truth, "oracle_symbols": symbols, "channels": channels,
                 "age_camera": age, "ports": [list(routes[j][2]) for j in range(2)] + [list(here)] * 2,
                 "contact_distances": [*lengths[:2], 0, 0], "position": list(here),
                 "actual_contacts": [p.high for p in contacts]}
        self._seen = public, audit
        return self._seen

    def step(self, action):
        if action not in (0, 1, 2, 3):
            raise ValueError(action)
        public, _ = self.observe()
        routes = route_menu(self.layout, self.here)
        state = self._state(routes)
        self.past_states.append(state)
        self.past_states = self.past_states[-2:]
        self.prev_rgb = public["rgb"]
        self.prev_messages = tuple(public["messages"])
        if action:
            index = action - 1
            if access(self.layout.family, self.rule, state)[index]:
                self.here = routes[index][2]
                # The compound strike consumes a carried credential; a floor dispenser
                # replenishes it if adjacent to the reached door. Other families retain it.
                if self.layout.family == "compound" and index == 0 and state[0]:
                    self.key = 0
                if any(p in self.layout.dispensers for p in neighbors(self.here, self.layout.floor)):
                    self.key = 1
        self.tick += 1
        self.previous_action = action
        self._seen = None
