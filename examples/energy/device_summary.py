#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Reconcile E3 device energy and first deliveries at the 18 s cutoff."""
import argparse
import csv
import math
import re
import subprocess
import sys
from decimal import Decimal
from pathlib import Path

import summary as base

STOP = 18
DEADLINE = Decimal('0.250')


def summarize(directory):
    records, attrs = base.export(directory)
    log = (directory / 'log').read_text()
    match = re.search(r'Simulation time limit reached -- at t=([\d.]+)s', log)
    if not match or Decimal(match[1]) != STOP:
        raise ValueError(f'{directory}: expected normal termination at 18 s')
    config = attrs['configname']
    if config not in {'Fixed', 'Hopping', 'Adaptive', 'EmptyFixed', 'OverlapFixed'}:
        raise ValueError(f'{directory}: unsupported configuration {config}')
    sequences, _, _, _ = base.comparison.observations(log)
    scalar_file, = directory.glob('*.sca')
    scalars = scalar_file.read_text()

    def packet_times(node, name):
        module = node + '.app[0]'
        times = records.get((module, name), ([], []))[0]
        signal = name.split(':')[0]
        counts = re.findall(rf'^scalar {re.escape(module)} {signal}:count (\d+)$', scalars, re.M)
        if counts != [str(len(times))]:
            raise ValueError(f'{directory}: missing or inconsistent {module} {signal} count')
        return times

    sent = packet_times(base.comparison.SOURCE, 'packetSent:vector(packetBytes)')
    received = packet_times(base.comparison.SINK, 'packetReceived:vector(packetBytes)')
    if len(sent) != (0 if config == 'EmptyFixed' else 40) or len(received) != len(sequences):
        raise ValueError(f'{directory}: unexpected sends or unmatched delivery timestamps')
    for times in (sent, received):
        if any(not t.is_finite() or not 0 <= t <= STOP for t in times) or times != sorted(times):
            raise ValueError(f'{directory}: invalid application timestamps')
    first = {}
    duplicates = 0
    for seq, arrival in zip(sequences, received):
        if seq < 0 or seq >= len(sent) or arrival < sent[seq]:
            raise ValueError(f'{directory}: invalid identity or arrival time')
        if seq in first:
            duplicates += 1
        else:
            first[seq] = arrival
    timely = sum(arrival - sent[seq] <= DEADLINE for seq, arrival in first.items())
    delivered = len(first)
    row = dict(config=config, seed=attrs['seedset'], elapsed_s=STOP, offered=len(sent),
               delivered=delivered, timely=timely, late=delivered - timely,
               outstanding=len(sent) - delivered, duplicates=duplicates)

    def integrate(module):
        values = base.intervals(*records[module, 'powerConsumption:vector'], 0, STOP)
        return sum(power * duration for power, duration in values)

    pair = 0
    for role, node in [('source', base.comparison.SOURCE), ('sink', base.comparison.SINK)]:
        components = {'radio': node + base.comparison.RADIO + '.energyConsumer', 'cpu': node + '.app[2]'}
        if role == 'source':
            components['sensor'] = node + '.app[3]'
        total = 0
        for component, module in components.items():
            energy = integrate(module)
            row[f'{role}_{component}_J'] = energy
            total += energy
        storage = integrate(node + '.energyStorage')
        if not math.isclose(total, storage, rel_tol=1e-8, abs_tol=1e-10):
            raise ValueError(f'{directory}: {role} component sum {total} != storage {storage}')
        row[f'{role}_total_J'] = total
        row[f'{role}_storage_J'] = storage
        pair += total
    row['pair_J'] = pair
    row['J_per_delivered'] = pair / delivered if delivered else 'undefined'
    row['J_per_timely'] = pair / timely if timely else 'undefined'
    return row


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directories', nargs='+', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    rows = [summarize(path) for path in args.directories]
    keys = [(r['config'], r['seed']) for r in rows]
    if len(keys) != len(set(keys)):
        raise ValueError('duplicate configuration and seed')
    # Components absent on a node are not physical zero-valued measurements.
    fields = list(dict.fromkeys(key for row in rows for key in row))
    with args.output.open('w', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=fields)
        writer.writeheader()
        writer.writerows(rows)


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, OSError, subprocess.CalledProcessError) as exc:
        sys.exit(f'device energy summary: {exc}')
