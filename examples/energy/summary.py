#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Integrate E1 power vectors and reconcile them with radio modes."""
import argparse
import csv
import importlib.util
import io
import math
import re
import subprocess
import sys
from collections import defaultdict
from decimal import Decimal
from pathlib import Path

spec = importlib.util.spec_from_file_location('comparison', Path(__file__).resolve().parents[1] / 'sixtisch' / 'compare.py')
comparison = importlib.util.module_from_spec(spec)
spec.loader.exec_module(comparison)

CONFIGS = {'Fixed', 'Hopping', 'Adaptive'}
# W, indexed by INET IRadio::RadioMode. Transceiver is deliberately absent
# because its load depends on concurrent reception and transmission states.
PROFILE = {0: ('off', 0.0), 1: ('sleep', .001), 2: ('rx', .01),
           3: ('tx', .2), 5: ('switching', .001)}
FILTER = ('type =~ vector AND (name =~ "powerConsumption:vector" OR name =~ "radioMode:vector" '
          'OR name =~ "packetSent:vector(packetBytes)" OR name =~ "packetReceived:vector(packetBytes)")')


def intervals(times, values, start, stop):
    """Yield held values and durations; the last sample at a timestamp wins."""
    if not math.isfinite(start) or not math.isfinite(stop) or start >= stop:
        raise ValueError('invalid measurement interval')
    if not times or len(times) != len(values):
        raise ValueError('missing or unequal vector samples')
    if any(not math.isfinite(t) for t in times) or any(b < a for a, b in zip(times, times[1:])):
        raise ValueError('vector times must be finite and nondecreasing')
    if any(not math.isfinite(v) or v < 0 for v in values):
        raise ValueError('vector values must be finite and nonnegative')
    if times[0] > start:
        raise ValueError('no state at measurement start')
    for i, (t, value) in enumerate(zip(times, values)):
        end = times[i + 1] if i + 1 < len(times) else stop
        duration = min(end, stop) - max(t, start)
        if duration > 0:
            yield value, duration


def run_id(path):
    # OMNeT++ result files contain one run header per recorded run.
    with path.open() as stream:
        headers = [line.strip()[4:] for line in stream if line.startswith('run ')]
    if len(headers) != 1 or not headers[0]:
        raise ValueError(f'{path}: expected exactly one run header')
    return headers[0]


def export(directory):
    vectors = list(directory.glob('*.vec'))
    scalars = list(directory.glob('*.sca'))
    if len(vectors) != 1 or len(scalars) != 1:
        raise ValueError(f'{directory}: expected one .vec and one .sca')
    if run_id(vectors[0]) != run_id(scalars[0]):
        raise ValueError(f'{directory}: scalar and vector run IDs differ')
    data = subprocess.check_output(['opp_scavetool', 'export', '-F', 'CSV-R', '-f', FILTER,
                                    '-o', '-', str(vectors[0])], text=True)
    rows = list(csv.DictReader(io.StringIO(data)))
    records, attrs = {}, {}
    for row in rows:
        if row['type'] == 'runattr':
            attrs[row['attrname']] = row['attrvalue']
        elif row['type'] == 'vector':
            key = row['module'], row['name']
            if key in records:
                raise ValueError(f'{directory}: duplicate vector {key}')
            # Keep application times exact at the inclusive 250 ms boundary.
            number = Decimal if row['name'].endswith('(packetBytes)') else float
            records[key] = (list(map(number, row['vectime'].split())), list(map(float, row['vecvalue'].split())))
    return records, attrs


def summarize(directory):
    records, attrs = export(directory)
    log = (directory / 'log').read_text()
    match = re.search(r'Simulation time limit reached -- at t=([\d.]+)s', log)
    if not match or float(match[1]) != 18:
        raise ValueError(f'{directory}: expected normal termination at 18 s')
    sequences, _, _, _ = comparison.observations(log)
    sent, _ = records[comparison.SOURCE + '.app[0]', 'packetSent:vector(packetBytes)']
    received, _ = records[comparison.SINK + '.app[0]', 'packetReceived:vector(packetBytes)']
    if len(received) != len(sequences) or len(sent) != 40:
        raise ValueError(f'{directory}: expected 40 sends and one sink timestamp per received sequence')
    if len(sequences) != len(set(sequences)) or any(seq < 0 or seq >= len(sent) for seq in sequences):
        raise ValueError(f'{directory}: duplicate or out-of-range received sequence')
    for times in (sent, received):
        if any(not t.is_finite() or not 0 <= t <= 18 for t in times) or times != sorted(times):
            raise ValueError(f'{directory}: invalid application timestamps')
    delays = [arrival - sent[seq] for arrival, seq in zip(received, sequences)]
    if any(delay < 0 for delay in delays):
        raise ValueError(f'{directory}: delivery precedes production')
    if attrs['configname'] not in CONFIGS:
        raise ValueError(f"{directory}: unsupported configuration {attrs['configname']}")
    row = dict(config=attrs['configname'], seed=attrs['seedset'],
               offered=len(sent), received=len(received), within250ms=sum(d <= Decimal('0.250') for d in delays))
    for role, node in [('source', comparison.SOURCE), ('sink', comparison.SINK)]:
        radio = node + comparison.RADIO
        def integrate(module, name):
            return list(intervals(*records[module, name], 0, 18))
        consumer = sum(v * d for v, d in integrate(radio + '.energyConsumer', 'powerConsumption:vector'))
        storage = sum(v * d for v, d in integrate(node + '.energyStorage', 'powerConsumption:vector'))
        durations = {name: 0.0 for name, _ in PROFILE.values()}
        mode_energy = 0.0
        # Validate even zero-duration samples, including those at the stop boundary.
        modes = records[radio, 'radioMode:vector'][1]
        if any(m not in PROFILE for m in modes):
            raise ValueError(f'{directory}: mode absent from profile: {set(modes) - PROFILE.keys()}')
        for mode, duration in integrate(radio, 'radioMode:vector'):
            name, power = PROFILE[mode]
            durations[name] += duration
            mode_energy += power * duration
        if not math.isclose(consumer, storage, rel_tol=1e-8, abs_tol=1e-10) or not math.isclose(consumer, mode_energy, rel_tol=1e-8, abs_tol=1e-10):
            raise ValueError(f'{directory}: {role} energy balance failed: consumer={consumer}, storage={storage}, modes={mode_energy} J')
        row.update({f'{role}_{name}_s': seconds for name, seconds in durations.items()})
        row.update({f'{role}_consumer_J': consumer, f'{role}_storage_J': storage, f'{role}_mode_J': mode_energy})
    row['pair_J'] = row['source_consumer_J'] + row['sink_consumer_J']
    return row


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directories', nargs='+', type=Path, help='one result directory per run')
    parser.add_argument('--runs', required=True, type=Path, help='per-run CSV output')
    parser.add_argument('--pooled', required=True, type=Path, help='per-configuration CSV output')
    args = parser.parse_args()
    rows = [summarize(path) for path in args.directories]
    identities = [(r['config'], r['seed']) for r in rows]
    if len(set(identities)) != len(identities):
        raise ValueError('duplicate configuration and seed')
    groups = defaultdict(list)
    for row in rows:
        groups[row['config']].append(row)
    seed_sets = [{row['seed'] for row in runs} for runs in groups.values()]
    if any(seeds != seed_sets[0] for seeds in seed_sets[1:]):
        raise ValueError('selected configurations must have matching seed sets')
    pooled = []
    for config, runs in sorted(groups.items()):
        total = sum(r['pair_J'] for r in runs)
        successes = sum(r['within250ms'] for r in runs)
        pooled.append(dict(config=config, runs=len(runs), offered=sum(r['offered'] for r in runs),
                           received=sum(r['received'] for r in runs), within250ms=successes,
                           source_J=sum(r['source_consumer_J'] for r in runs),
                           sink_J=sum(r['sink_consumer_J'] for r in runs), pair_J=total,
                           pair_J_per_timely=total / successes if successes else 'undefined'))
    for path, data in [(args.runs, rows), (args.pooled, pooled)]:
        with path.open('w', newline='') as stream:
            writer = csv.DictWriter(stream, fieldnames=data[0].keys())
            writer.writeheader()
            writer.writerows(data)


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, OSError, subprocess.CalledProcessError) as exc:
        sys.exit(f'energy summary: {exc}')
