"""Finite factorial grid. This module produces input cases only."""
from itertools import product

BUDGETS = (0, 1, 2, 3, 5, 6, 8, 9)
ALL_TYPES = 15
PARTIAL = 7
CONSTANT_INVALID = 129
NONE = 0
MISSING = (0,) * 5
PARITY_ZERO = (0, 0, 0, 0, 1)
LOW_ZERO = (1, 1, 0, 0, 0)
TWO_STALE = (2, 2, 2, 0, 0)


def local_values(world):
    return (0, world % 2, (world // 2) % 2, world % 4)


def round_data(group_count, epoch, goal, faults, erase, menu, clones, readings,
               world, tape_numbers, stale_mask=0):
    packed_tapes = sum(value * 8**q for q, value in enumerate(tape_numbers))
    replies = [(value + ((stale_mask >> q) & 1)) % 4
               for q, value in enumerate(local_values(world))]
    packed_replies = sum(value * 4**q for q, value in enumerate(replies))
    return (group_count, epoch, goal, faults, erase, menu, clones,
            *readings, world, packed_tapes, packed_replies)


def sensor_panel():
    for size, groups in ((4, 2), (6, 3), (8, 4)):
        for epoch, goal, readings, faults, world, budget in product(
                range(2), range(2), product(range(3), repeat=groups),
                (0, 2), range(size + 1), (0, 3)):
            x = (*readings[:1], *readings, *(0,) * (4 - groups))
            obs = round_data(groups, epoch, goal, faults, 0, ALL_TYPES, 0,
                             x, world, (1,) * 4)
            yield size, budget, (obs,)


def channel_panel():
    for (symbols, faults), goal, menu, erase, budget, world, stale in product(
            ((MISSING, 0), (PARITY_ZERO, 0), (TWO_STALE, 2)),
            range(2), (ALL_TYPES, PARTIAL, CONSTANT_INVALID, NONE), range(3),
            BUDGETS, range(9), (0, 15)):
        for tape in range(2 ** (erase + 1)):
            obs = round_data(4, 0, goal, faults, erase, menu, 0, symbols,
                             world, (tape,) * 4, stale)
            yield 8, budget, (obs,)


def independent_tape_panel():
    # Only q1 and q2 are legal. Enumerate independent tapes and payload errors
    # per type, including errors confined to unselected but legal types.
    for erase in range(3):
        choices = range(2 ** (erase + 1))
        for tape1, tape2, stale1, stale2, world in product(
                choices, choices, range(2), range(2), range(9)):
            obs = round_data(4, 0, 0, 0, erase, 6, 0, PARITY_ZERO, world,
                             (0, tape1, tape2, 0), 2*stale1 + 4*stale2)
            yield 8, erase + 1, (obs,)


def duplicate_panel():
    for epoch, a, b, c, faults, world, duplicate in product(
            range(2), range(3), range(3), range(3), range(3), range(9), (0, 2)):
        obs = round_data(2, epoch, 0, faults, 1, ALL_TYPES, duplicate,
                         (a, b, c, 0, 0), world, (2,) * 4)
        yield 8, 6, (obs,)


def tree_panel():
    for symbols, erase, budget, menu in product(
            (MISSING, PARITY_ZERO, LOW_ZERO), range(3), BUDGETS, (PARTIAL, ALL_TYPES)):
        obs = round_data(4, 0, 0, 0, erase, menu, 0, symbols, 0, (1,) * 4)
        yield 8, budget, (obs,)


def episode_panel():
    fixtures = (
        round_data(4, 0, 0, 0, 0, ALL_TYPES, 0, MISSING, 1, (1,)*4),
        round_data(4, 0, 1, 0, 1, ALL_TYPES, 0, MISSING, 3, (2,)*4),
        round_data(4, 0, 0, 0, 0, ALL_TYPES, 0, MISSING, 1, (1,)*4, 8),
        round_data(4, 0, 0, 0, 0, NONE, 0, TWO_STALE, 8, (1,)*4),
        round_data(4, 0, 0, 0, 1, ALL_TYPES, 0, MISSING, 2, (0,)*4),
    )
    for budget, rows in product((0, 2, 3, 4, 6, 9), product(fixtures, repeat=3)):
        yield 8, budget, rows


PANELS = {"sensors": sensor_panel, "channels": channel_panel,
          "independent": independent_tape_panel, "duplicates": duplicate_panel,
          "trees": tree_panel, "episodes": episode_panel}


def cases(public=False):
    if public:
        # A disjoint out-of-grid exercising nominal and malformed channels.
        for i in range(12):
            rows = tuple(round_data(3, 3, j % 2, 1, j % 3, (0, 6, 15)[j % 3], 1,
                                    (0, 1, 0, 2, 0), (j+i) % 6, (1, 2, 4, 3),
                                    (i+j) % 16) for j in range(4))
            yield "public", i, 5, i, rows
        return
    for panel, gen in PANELS.items():
        for i, (size, budget, rows) in enumerate(gen()):
            yield panel, i, size, budget, rows


if __name__ == "__main__":
    from collections import Counter
    import json
    counts, steps = Counter(), Counter()
    for panel, _, _, _, rows in cases():
        counts[panel] += 1
        steps[panel] += len(rows)
    print(json.dumps({"episodes": counts, "rounds": steps,
                      "total_episodes": sum(counts.values()),
                      "total_rounds": sum(steps.values())}, sort_keys=True))
