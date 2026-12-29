#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the E5 matched workloads and verify delivery, metering and controls."""

import argparse
import csv
import math
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from decimal import Decimal
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ENERGY = ROOT / 'examples' / 'energy'
sys.path.insert(0, str(ENERGY))
import calibration_summary as summary


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def near(label, observed, expected):
    if not math.isclose(observed, expected, rel_tol=0, abs_tol=1e-10):
        raise ValueError(f'{label}: expected {expected:.12g}, observed {observed:.12g}')


def simulate(output, mode, kind, config, meter=True):
    target = output / f'{kind}-{config}' if meter else output / f'{kind}-NoMeter'
    target.mkdir()
    print(target.name, flush=True)
    command = [ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', f'calibration/{kind}.ini',
               '-c', config, '-r', '0', '--result-dir=' + str(target)]
    # Use the same network and recording configuration while removing the consumer and store.
    if not meter:
        command.extend(['--**.energyConsumer.typename=""', '--**.energyStorage.typename=""'])
    with (target / 'log').open('w') as stream:
        subprocess.run(command, cwd=ENERGY, stdout=stream, stderr=subprocess.STDOUT, check=True, timeout=240)


def check_no_meter(output, kind):
    measured, measured_attrs, measured_log = summary.read_run(output / f'{kind}-Reading')
    control, control_attrs, control_log = summary.read_run(output / f'{kind}-NoMeter')
    network = summary.NODES[kind][0]
    for attrs in (measured_attrs, control_attrs):
        expect(f'{kind} network, configuration and seed',
               tuple(attrs[key] for key in ('network', 'configname', 'seedset')), (network, 'Reading', '0'))
    expect(f'{kind} control has no power vectors', sum(name == 'powerConsumption:vector' for _, name in control), 0)
    expected_signals = ('radioMode:vector', 'receptionState:vector', 'transmissionState:vector',
                        'packetSent:vector(packetBytes)', 'packetReceived:vector(packetBytes)', 'threadPoll:vector')
    traces = [{key: value for key, value in records.items() if key[1] in expected_signals}
              for records in (measured, control)]
    if traces[0] != traces[1]:
        mismatched = [key for key in traces[0].keys() | traces[1].keys() if traces[0].get(key) != traces[1].get(key)]
        raise ValueError(f'{kind} metering changed {mismatched}')
    root = network.rsplit('.', 1)[-1]
    expect(f'{kind} metering and sensor delivery', summary.traffic(control, control_log, kind, root),
           summary.traffic(measured, measured_log, kind, root))


def check_results(output, runs):
    by_case = {(row['protocol'], row['config']): row for row in runs}
    expect('complete comparison', set(by_case), {
        ('thread', 'Reading'), ('thread', 'Empty'), ('thread', 'Listening'), ('thread', 'ListeningEmpty'),
        ('ble', 'Reading'), ('ble', 'Empty'), ('lorawan', 'Reading'), ('lorawan', 'Empty'),
        ('sixtisch', 'Reading'), ('sixtisch', 'Empty'),
    })
    for (kind, config), row in by_case.items():
        count = int(config in ('Reading', 'Listening'))
        expect(f'{kind} {config} deliveries',
               tuple(row[key] for key in ('offered', 'delivered', 'timely', 'duplicates', 'outstanding', 'late')),
               (count, count, count, 0, 0, 0))
        expect(f'{kind} {config} ratio', row['sensor_J_per_timely'], row['sensor_J'] if count else None)
        expect(f'{kind} {config} peer measured', row['peer_J'] is not None, kind != 'lorawan')
        if not 0 < row['sensor_post_offer_J'] < row['sensor_J']:
            raise ValueError(f'{kind} {config}: invalid full-run and post-offer energy')

    reading = by_case['lorawan', 'Reading']
    records, _, _ = summary.read_run(output / 'lorawan-Reading')
    mode_entries = records['LoRaNetwork.device[0].radio', 'radioMode:vector']
    # The 29 B PHY payload at DR5 has a 66.816 ms airtime. Each receive
    # interval begins 1 ms before its nominal window center.
    expected_rx = [(Decimal('3.065816'), Decimal('3.076008')),
                   (Decimal('4.065816'), Decimal('4.329960'))]
    expect('LoRaWAN empty RX intervals', [(a, b) for (a, m), (b, _) in zip(mode_entries, mode_entries[1:])
                                          if m == 2 and a < b], expected_rx)
    listening = sum(float(end - start) for start, end in expected_rx)
    transmit = 0.066816
    switching = 0.002
    sleep = 6 - transmit - listening - switching
    near('SX1272 joules from measured-state currents', reading['sensor_J'],
         3.3 * (0.069 * transmit + 0.010 * listening + 0.005 * switching + 0.000001 * sleep))
    near('SX1272 empty control is entirely asleep', by_case['lorawan', 'Empty']['sensor_J'], 6 * 3.3e-6)

    with (output / 'sensitivity.csv').open(newline='') as stream:
        estimates = {(r['protocol'], r['config'], r['window'], r['profile']): float(r['sensor_J'])
                     for r in csv.DictReader(stream)}
    for perturbation, increment in [('rx_0.5x', -0.5 * listening * 0.033), ('rx_2x', listening * 0.033),
                                    ('tx_0.5x', -0.5 * transmit * 0.2277), ('tx_2x', transmit * 0.2277)]:
        near(f'LoRaWAN {perturbation}', estimates['lorawan', 'Reading', 'full', perturbation],
             reading['sensor_J'] + increment)
    with (output / 'states.csv').open(newline='') as stream:
        states = {(r['protocol'], r['config'], r['role'], r['window'], r['state']): Decimal(r['seconds'])
                  for r in csv.DictReader(stream)}
    for state, difference in [('rx_idle', '-0.000184'), ('tx_frame', '0.000184')]:
        loaded = states['ble', 'Reading', 'sensor', 'full', state]
        baseline = states['ble', 'Empty', 'sensor', 'full', state]
        expect(f'BLE notification change in {state}', loaded - baseline, Decimal(difference))
    near('BLE nominal energy change with a notification', by_case['ble', 'Reading']['sensor_J_above_empty'], 0)

    sleepy, listening = (by_case['thread', case]['sensor_J'] for case in ('Reading', 'Listening'))
    if not sleepy < listening:
        raise ValueError('the Thread sleepy sender did not draw less than the listening sender')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--reuse', type=Path, help='verify results from an existing output directory')
    args = parser.parse_args()
    if args.reuse is None:
        (ROOT / 'out').mkdir(exist_ok=True)
        output = Path(tempfile.mkdtemp(prefix=f'energy-calibration-{args.mode}-', dir=ROOT / 'out'))
        print(output, flush=True)
        with ThreadPoolExecutor(max_workers=2) as pool:
            jobs = [pool.submit(simulate, output, args.mode, kind, config)
                    for kind, configs in summary.CASES.items() for config in configs]
            jobs.extend(pool.submit(simulate, output, args.mode, kind, 'Reading', meter=False)
                        for kind in summary.CASES)
            for job in jobs:
                job.result()
    else:
        output = args.reuse
    check_results(output, summary.analyze(output))
    for kind in summary.CASES:
        check_no_meter(output, kind)
    print('PASS measured-profile energy comparison')


if __name__ == '__main__':
    main()
