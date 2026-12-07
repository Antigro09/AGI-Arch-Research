#!/usr/bin/env python3
"""Independently regenerate public I-v2 traces and integrate their posteriors.

Does not import the screen source. The reference vectorizes all 41,664 parent
sets and counts complete truth tables with integer mass. It checks every
complete terminal posterior, not an approximate sample. Censored/cap-exhausted
rows are checked as declared waits; cap counts are not independently certified.
"""
from __future__ import annotations
import argparse
from collections import defaultdict
import hashlib
import itertools
import json
import math
from pathlib import Path
import random
import resource
import time
import numpy as np

D, K, H, PRICE, BUDGET, R = 64, 3, 16, 2, 8, 12
SUPPORTS = np.asarray(list(itertools.combinations(range(D), K)), dtype=np.uint8)
SUPPORT_COUNT = len(SUPPORTS)
PRIOR_MODELS = SUPPORT_COUNT * 256


def mechanism_draw(rng):
    return tuple(sorted(rng.sample(range(D), K))), rng.randrange(256)


def evaluate(mechanism, x):
    parents, table = mechanism
    cell = 0
    for j, coordinate in enumerate(parents):
        cell |= ((x >> coordinate) & 1) << j
    return (table >> cell) & 1


def regenerate(family, mode, seed):
    rng = random.Random(891001 + 10007 * seed)
    mechanisms = (mechanism_draw(rng), mechanism_draw(rng))
    boundary = rng.randrange(6, 11) if family == 'switch' else None
    targets = [rng.getrandbits(D) for _ in range(H)]
    calibration = [rng.getrandbits(D) for _ in range(32)]
    channel_order = list(range(D))
    rng.shuffle(channel_order)
    tape = []
    for tick in range(H):
        attempts = []
        for index in range(2):
            inputs, missing = [], []
            for row in range(R):
                inputs.append(rng.getrandbits(D))
                missing.append(rng.random())
            attempts.append((inputs, missing, rng.random()))
        tape.append(attempts)
    return dict(family=family, mode=mode, laws=mechanisms, boundary=boundary,
                targets=targets, calibration=calibration, order=channel_order,
                tape=tape)


def expected_packet(world, tick, attempt, past_packets):
    xs, missing, stale = world['tape'][tick][attempt]
    if world['mode'] == 'stale' and past_packets and stale < 0.25:
        return {'attempt_time': tick, 'replayed': True,
                'rows': [dict(row) for row in past_packets[-1]['rows']]}
    switched = world['boundary'] is not None and tick >= world['boundary']
    law = world['laws'][int(switched)]
    rows = []
    for row_index, (x, missing_u) in enumerate(zip(xs, missing)):
        label = None if world['mode'] == 'erasure' and missing_u < 0.35 else evaluate(law, x)
        row = {'source_id': f'{tick}:{attempt}:{row_index}', 'timestamp': tick,
               'x': x, 'label': label}
        rows.append(row)
        if world['mode'] == 'duplicate':
            rows.extend([dict(row), dict(row)])
    return {'attempt_time': tick, 'replayed': False, 'rows': rows}


def source_events(rows):
    events = {}
    for row in rows:
        key = row['source_id']
        value = (row['timestamp'], row['x'], row['label'])
        if key in events:
            assert events[key] == value, ('source identity conflict', key)
        events[key] = value
    return [value for value in events.values() if value[2] is not None]


class ExactMass:
    def __init__(self, constraints):
        self.cache = {}
        self.prior = not constraints
        self.supports = None
        self.known = self.positive = self.completions = None
        if self.prior:
            self.mass = PRIOR_MODELS
            return
        n = len(constraints)
        assert n <= 64, ('reference bit width', n)
        mask_all = (1 << n) - 1
        pos = sum((label == 1) << row for row, (x, label) in enumerate(constraints))
        neg = mask_all ^ pos
        columns = np.asarray([sum(((x >> coordinate) & 1) << row
                                  for row, (x, label) in enumerate(constraints))
                              for coordinate in range(D)], dtype=np.uint64)
        indexed = columns[SUPPORTS]
        valid = np.ones(SUPPORT_COUNT, dtype=bool)
        known = np.zeros(SUPPORT_COUNT, dtype=np.uint8)
        positive = np.zeros(SUPPORT_COUNT, dtype=np.uint8)
        occupied = np.zeros(SUPPORT_COUNT, dtype=np.uint8)
        for cell in range(8):
            selected = np.full(SUPPORT_COUNT, mask_all, dtype=np.uint64)
            for bit in range(K):
                selected &= (indexed[:, bit] if (cell >> bit) & 1
                             else np.uint64(mask_all) ^ indexed[:, bit])
            positives = (selected & np.uint64(pos)) != 0
            negatives = (selected & np.uint64(neg)) != 0
            valid &= ~(positives & negatives)
            nonempty = selected != 0
            known |= nonempty.astype(np.uint8) << cell
            positive |= positives.astype(np.uint8) << cell
            occupied += nonempty
        self.supports = SUPPORTS[valid]
        self.known = known[valid]
        self.positive = positive[valid]
        self.completions = np.left_shift(np.int64(1), (8 - occupied[valid]).astype(np.int64))
        self.mass = int(self.completions.sum(dtype=np.int64))

    def positives(self, x):
        if x in self.cache:
            return self.cache[x]
        if self.prior:
            value = PRIOR_MODELS // 2
        elif not self.mass:
            value = 0
        else:
            sx = np.uint64(x)
            projections = np.bitwise_and(np.right_shift(sx, self.supports.astype(np.uint64)), np.uint64(1))
            cells = projections[:, 0] | (projections[:, 1] << np.uint64(1)) | (projections[:, 2] << np.uint64(2))
            flags = np.left_shift(np.uint8(1), cells.astype(np.uint8))
            observed = (self.known & flags) != 0
            positive = (self.positive & flags) != 0
            mass = np.where(observed, self.completions * positive, self.completions // 2)
            value = int(mass.sum(dtype=np.int64))
        self.cache[x] = value
        return value


class IndependentPosterior:
    def __init__(self):
        self.fits = {}
        self.posterior_queries = 0

    def integrate(self, events):
        # Repeated equal constraints have no extra likelihood in this noiseless model.
        constraints = tuple(sorted({(x, label) for timestamp, x, label in events}))
        if constraints not in self.fits:
            self.fits[constraints] = ExactMass(constraints)
        return self.fits[constraints]

    def probability(self, rows, family, tick, x):
        self.posterior_queries += 1
        events = source_events(rows)
        if family != 'switch':
            mass = self.integrate(events)
            assert mass.mass > 0, ('empty stationary reference posterior', tick)
            return mass.positives(x) / mass.mass
        denominator = numerator = 0
        for boundary in range(6, 11):
            previous = self.integrate([event for event in events if event[0] < boundary])
            if tick < boundary:
                denominator += previous.mass * PRIOR_MODELS
                numerator += previous.positives(x) * PRIOR_MODELS
            else:
                current = self.integrate([event for event in events if event[0] >= boundary])
                denominator += previous.mass * current.mass
                numerator += previous.mass * current.positives(x)
        assert denominator > 0, ('empty change-mixture reference posterior', tick)
        return numerator / denominator


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('directory', type=Path)
    parser.add_argument('--source', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    started = time.monotonic()
    manifest = json.loads((args.directory / 'manifest.json').read_text())
    assert sha(args.source) == manifest['source_sha256'], 'frozen source hash mismatch'
    records = [json.loads(line) for line in (args.directory / 'decisions.jsonl').read_text().splitlines()]
    episodes = defaultdict(list)
    for row in records:
        episodes[(row['family'], row['mode'], row['seed'], row['arm'])].append(row)
    expected_count = (len(manifest['families']) * len(manifest['modes']) *
                      len(manifest['seeds']) * len(manifest['arms']))
    assert len(episodes) == expected_count
    assert len(records) == expected_count * H
    posterior = IndependentPosterior()
    world_cache = {}
    schedules = {}
    aggregate = defaultdict(lambda: [0.0, 0, 0, 0])
    max_probability_error = 0.0
    complete_posteriors = censored_waits = masked_prior = 0
    attempts = charged = erased_rows = duplicates = replayed_packets = 0
    observations_checked = scoring_checks = 0
    by_episode = {}
    for episode_index, (key, rows) in enumerate(episodes.items()):
        family, mode, seed, arm = key
        world_key = key[:3]
        if world_key not in world_cache:
            world_cache[world_key] = regenerate(*world_key)
        world = world_cache[world_key]
        assert [row['tick'] for row in rows] == list(range(H))
        past_packets, history, schedule = [], [], []
        spend = 0
        total_cost = quality = coverage = 0
        previous_compute = {}
        for row in rows:
            t = row['tick']
            x = world['targets'][t]
            assert int(row['input_x'], 16) == x
            order = world['order'] if family == 'transfer' and t >= 8 else list(range(D))
            layout = {'channel_ids': order, 'values': [(x >> coordinate) & 1 for coordinate in order]}
            assert row['layout_observation'] == layout
            assert len(row['attempts']) <= 2
            for attempt, packet in enumerate(row['attempts']):
                assert spend + PRICE <= BUDGET
                expected = expected_packet(world, t, attempt, past_packets)
                assert packet == expected, ('observation mismatch', key, t, attempt)
                past_packets.append(packet)
                history.extend(packet['rows'])
                schedule.append((t, attempt))
                spend += PRICE
                attempts += 1
                charged += PRICE
                replayed_packets += int(packet['replayed'])
                erased_rows += sum(event['label'] is None for event in packet['rows'])
                duplicates += len(packet['rows']) - len({event['source_id'] for event in packet['rows']})
                observations_checked += len(packet['rows'])
                assert all(event['timestamp'] <= t for event in packet['rows'])
            assert row['cumulative_spend'] == spend
            assert row['probe_cost'] == PRICE * len(row['attempts'])
            assert spend <= BUDGET and len(past_packets) <= 4
            if arm == 'no_probe':
                assert not row['attempts'] and spend == 0
            if arm in ('no_probe', 'candidate_masked'):
                expected_probability = 0.5
                assert row['posterior_complete']
                masked_prior += 1
            elif not row['posterior_complete']:
                assert row['action'] == -1 and row['coverage'] == 0 and row['decision_loss'] == 5
                assert row['compute']['incomplete_fits'] > 0 or row['full_prefix_violation']
                expected_probability = 0.5
                censored_waits += 1
            else:
                expected_probability = posterior.probability(history, family, t, x)
                complete_posteriors += 1
            error = abs(row['probability'] - expected_probability)
            max_probability_error = max(max_probability_error, error)
            assert error < 1e-12, ('posterior mismatch', key, t, row['probability'], expected_probability)
            expected_action = int(row['probability'] >= 0.5) if row['posterior_complete'] else -1
            assert row['action'] == expected_action
            mechanism = world['laws'][int(world['boundary'] is not None and t >= world['boundary'])]
            truth = evaluate(mechanism, x)
            assert row['truth'] == truth
            correct = int(row['action'] == truth)
            covered = int(row['action'] != -1)
            loss = 5 if not covered else 0 if correct else 10
            cost = loss + PRICE * len(row['attempts'])
            assert row['decision_loss'] == loss and row['total_cost'] == cost
            assert row['quality'] == correct and row['coverage'] == covered
            assert abs(row['normalized_contribution'] - cost / (10 * H)) < 1e-15
            for name in ('fit_ops', 'prediction_ops', 'fits', 'incomplete_fits'):
                assert row['compute'][name] >= previous_compute.get(name, 0)
            previous_compute = row['compute']
            total_cost += cost
            quality += correct
            coverage += covered
            scoring_checks += 1
        schedules[key] = schedule
        if arm == 'candidate_masked':
            assert schedule == schedules[(*world_key, 'candidate')], ('mask charge mismatch', key)
        stats = aggregate[(family, arm)]
        stats[0] += total_cost / (10 * H)
        stats[1] += quality
        stats[2] += coverage
        stats[3] += 1
        by_episode[key] = {'cost': total_cost / (10 * H), 'quality': quality / H,
                           'coverage': coverage / H, 'spent': spend, 'attempts': len(past_packets)}
        if (episode_index + 1) % 48 == 0:
            print(json.dumps({'episodes_replayed': episode_index + 1,
                              'reference_fits': len(posterior.fits),
                              'elapsed_seconds': round(time.monotonic() - started, 3)}), flush=True)
    summary = json.loads((args.directory / 'summary.json').read_text())
    for reported in summary['episodes']:
        key = (reported['family'], reported['mode'], reported['seed'], reported['arm'])
        for metric, actual in by_episode[key].items():
            assert abs(reported[metric] - actual) < 1e-12
    table = []
    for reported in summary['aggregate']:
        cost, quality, coverage, count = aggregate[(reported['family'], reported['arm'])]
        actual = dict(family=reported['family'], arm=reported['arm'], episodes=count,
                      cost=cost / count, quality=quality / (count * H), coverage=coverage / (count * H))
        for metric in ('episodes', 'cost', 'quality', 'coverage'):
            assert abs(reported[metric] - actual[metric]) < 1e-12
        table.append(actual)
    output = {
        'status': 'passed',
        'scope': 'Independent public I-v2 regeneration/scoring and full finite posterior checks; no D1/D2/Lean/F4 PASS.',
        'screen_source_sha256': sha(args.source), 'replay_source_sha256': sha(__file__),
        'decisions_sha256': sha(args.directory / 'decisions.jsonl'),
        'manifest_sha256': sha(args.directory / 'manifest.json'),
        'summary_sha256': sha(args.directory / 'summary.json'),
        'episodes': len(episodes), 'decision_rows': len(records), 'scoring_checks': scoring_checks,
        'paid_attempts': attempts, 'charged_units': charged,
        'observation_wrapper_rows': observations_checked, 'erased_wrapper_rows': erased_rows,
        'dependent_copy_rows': duplicates, 'stale_replayed_packets': replayed_packets,
        'complete_terminal_posteriors_checked': complete_posteriors,
        'censored_terminal_waits_checked': censored_waits,
        'masked_or_no_probe_prior_decisions_checked': masked_prior,
        'maximum_probability_error': max_probability_error,
        'exact_reference_distinct_constraint_sets': len(posterior.fits),
        'parent_sets_per_reference': SUPPORT_COUNT, 'full_prior_models': PRIOR_MODELS,
        'reference_method': 'Independent NumPy packed projection; integer complete-table masses; exact five-boundary mixture.',
        'all_masked_schedules_match_candidate_charges': True,
        'all_episode_and_aggregate_scores_match': True,
        'aggregate': table,
        'limitations': [
            'Observed paid choices checked for legality/accounting, not independently reoptimized acquisition.',
            'Declared inference operation counts and cap exhaustion not independently reproduced.',
            'Shares the specified Python random.Random RNG, independently reproduces its draw order.',
            'Physical motion, original control portability, total compute/memory matching and holdout qualification remain outside this screen.'
        ],
        'replay_implementation_corrections': ['First invocation rejected before any rows: family/mode/seed tuple was passed to a family/seed/mode signature; corrected generator parameter order without changing pilot evidence.'],
        'elapsed_seconds': time.monotonic() - started,
        'peak_rss_kib': resource.getrusage(resource.RUSAGE_SELF).ru_maxrss,
    }
    args.out.write_text(json.dumps(output, indent=2, sort_keys=True) + '\n')
    print(json.dumps(output, sort_keys=True))
    print(json.dumps({'result_sha256': sha(args.out)}))


if __name__ == '__main__':
    main()
