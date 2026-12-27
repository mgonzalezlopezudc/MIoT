#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Integrate E2 radio and storage vectors, rejecting incomplete runs."""
import argparse
import csv
import math
import re
import sys
from pathlib import Path
from summary import export, intervals

RADIOS = {
    'lorawan': [('device', 'LoRaNetwork.device[0].radio', 'LoRaNetwork.device[0].energyStorage')],
    'ble': [('advertiser', 'BleNetwork.advertiser.radio', 'BleNetwork.advertiser.energyStorage'),
            ('scanner', 'BleNetwork.scanner[0].radio', 'BleNetwork.scanner[0].energyStorage')],
    'tsch': [(str(i), f'JoinNetwork.node[{i}].wlan[0].radio', f'JoinNetwork.node[{i}].energyStorage') for i in range(2)],
}
POWERS = {
    'tsch': {'off': 0, 'sleep': 0.00128, 'rx': 0.0564, 'tx': 0.0522, 'switching': 0.00128},
    'lorawan': {'off': 0, 'sleep': 0.00000066, 'rx': 0.03399, 'tx': 0.297, 'switching': 0.00528},
    'ble': {'off': 0, 'sleep': 0, 'rx': 0.0162, 'tx': 0.0159, 'switching': 0},
}
MODES = {0: 'off', 1: 'sleep', 2: 'rx', 3: 'tx', 5: 'switching'}


def summarize(kind, directory):
    records, attrs = export(directory)
    match = re.search(r'Simulation time limit reached -- at t=([\d.]+)s', (directory / 'log').read_text())
    if not match:
        raise ValueError(f'{directory}: no normal time-limit termination')
    stop = float(match[1])
    if kind == 'lorawan' and attrs['configname'] in {'FirstWindow', 'SecondWindow', 'TooLate'} and stop != 6:
        raise ValueError(f'{directory}: expected the six-second Class A comparison')
    for node, radio, storage in RADIOS[kind]:
        def measure(module, name, start=0, end=stop):
            return list(intervals(*records[module, name], start, end))
        energy = sum(v * d for v, d in measure(radio + '.energyConsumer', 'powerConsumption:vector'))
        stored = sum(v * d for v, d in measure(storage, 'powerConsumption:vector'))
        if not math.isclose(energy, stored, rel_tol=1e-8, abs_tol=1e-12):
            raise ValueError(f'{directory}: consumer and storage disagree: {energy}, {stored}')
        durations = dict.fromkeys(MODES.values(), 0.0)
        for mode in records[radio, 'radioMode:vector'][1]:
            if mode not in MODES:
                raise ValueError(f'{directory}: unsupported radio mode {mode}')
        for mode, duration in measure(radio, 'radioMode:vector'):
            durations[MODES[mode]] += duration
        predicted = sum(durations[mode] * watts for mode, watts in POWERS[kind].items())
        if not math.isclose(energy, predicted, rel_tol=1e-8, abs_tol=1e-12):
            raise ValueError(f'{directory}: mode and consumer integrals disagree: {predicted}, {energy}')
        row = dict(config=attrs['configname'], seed=attrs['seedset'], node=node, seconds=stop, joules=energy, **durations)
        if kind == 'lorawan' and stop == 6:
            # This example transmits at 1 s; both windows occur within these intervals.
            for label, start, end in [('before_rx1', 0, 2), ('rx1', 2, 3), ('rx2_and_after', 3, stop)]:
                row[label + '_joules'] = sum(v * d for v, d in measure(radio + '.energyConsumer', 'powerConsumption:vector', start, end))
                row[label + '_rx_seconds'] = sum(d for v, d in measure(radio, 'radioMode:vector', start, end) if v == 2)
        yield row


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kind', choices=RADIOS)
    parser.add_argument('directories', nargs='+', type=Path)
    args = parser.parse_args()
    rows = [row for directory in args.directories for row in summarize(args.kind, directory)]
    writer = csv.DictWriter(sys.stdout, fieldnames=rows[0].keys())
    writer.writeheader()
    writer.writerows(rows)


if __name__ == '__main__':
    main()
