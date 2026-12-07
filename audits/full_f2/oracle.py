"""Finite deterministic adaptive-channel oracle, independent of the Lean policies."""
from functools import lru_cache


def popcount(value):
    return bin(value).count("1")


def members(cell):
    while cell:
        low = cell & -cell
        yield low.bit_length() - 1
        cell ^= low


def encode(kind, n, bits, world):
    if kind == "raw":
        return world & ((1 << min(n, bits)) - 1)
    if kind == "count":
        return popcount(world) % (1 << bits)
    if kind == "parity":
        return world if bits >= n else (popcount(world) % 2 if bits else 0)
    raise ValueError(kind)


def cells_for(kind, n, bits):
    cells = {}
    for world in range(1 << n):
        code = encode(kind, n, bits, world)
        cells[code] = cells.get(code, 0) | (1 << world)
    return cells


@lru_cache(maxsize=None)
def canonical_partitions(n):
    # Construct every partition exactly once by canonical first occurrence.
    partitions = [(1,)]
    for world in range(1, 1 << n):
        flag = 1 << world
        next_partitions = []
        for part in partitions:
            next_partitions.append((*part, flag))
            for i, cell in enumerate(part):
                next_partitions.append((*part[:i], cell | flag, *part[i+1:]))
        partitions = next_partitions
    return partitions


class Oracle:
    def __init__(self, n, price, penalty):
        self.n = n
        self.price = price
        self.penalty = penalty
        self.solve = lru_cache(maxsize=None)(self._solve)
        self.branches = lru_cache(maxsize=None)(self._branches)
        self.targets = [sum(1 << w for w in range(1 << n) if (w >> g) & 1)
                        for g in range(n)]

    def _branches(self, cell, goal):
        by_reply = {}
        for world in members(cell):
            reply = world & ~(1 << goal)
            by_reply[reply] = by_reply.get(reply, 0) | (1 << world)
        return by_reply

    def _solve(self, cell, goal, remaining, erasures):
        """Return (minimax cost, optimal action), using 0,1 for guesses, 2 for read."""
        ones = cell & self.targets[goal]
        guess0 = self.penalty if ones else 0
        guess1 = self.penalty if cell != ones else 0
        best = min((guess0, 0), (guess1, 1))
        if remaining == 0 or best[0] == 0:
            return best
        costs = [self.solve(after, goal, remaining - 1, min(erasures, remaining - 1))[0]
                 for after in self.branches(cell, goal).values()]
        if erasures:
            costs.append(self.solve(cell, goal, remaining - 1, erasures - 1)[0])
        return min(best, (self.price + max(costs), 2))

    def peak(self, cells, q, e):
        return max(self.solve(cell, g, q, min(q, e))[0]
                   for cell in cells for g in range(self.n))

    def all_encoder_optima(self, q, e):
        """Minimize each checkpoint cap over all unlabeled deterministic encoders."""
        costs = {}
        best = {}
        for part in canonical_partitions(self.n):
            for cell in part:
                if cell not in costs:
                    costs[cell] = self.peak([cell], q, e)
            loss = max(costs[c] for c in part)
            used = len(part)
            best[used] = min(best.get(used, loss), loss)
        return {bits: min(loss for used, loss in best.items() if used <= 1 << bits)
                for bits in range(self.n + 2)}

    def recover(self, code_cell, goal, q, e, schedule, reply):
        cell = code_cell
        failures = 0
        for used in range(q + 1):
            action = self.solve(cell, goal, q - used, min(q - used, e - failures))[1]
            if action < 2:
                return action, used
            assert used < q
            if (schedule >> used) & 1:
                failures += 1
            else:
                cell = self.branches(cell, goal)[reply]
        raise AssertionError("unreachable")
