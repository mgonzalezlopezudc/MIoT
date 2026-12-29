#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Summarize the matched E5 workloads and check their energy accounting."""

import argparse
import csv
import io
import math
import re
import subprocess
import sys
from decimal import Decimal
from pathlib import Path

from summary import run_id

STOP = Decimal(6)
OFFER = Decimal(2)
DEADLINE = Decimal('0.250')
PAYLOAD = '0102030405060708090a0b0c0d0e0f10'
STATE_NAMES = ('off', 'sleep', 'switching', 'rx_idle', 'rx_busy', 'rx_frame', 'tx_idle', 'tx_frame')
# Values as currents at the source's voltage, independently of the INI's powers.
PROFILES = {
    'thread': (3.0, (0.00265, 0.00265, 6.53, 6.53, 6.53, 6.53, 6.40, 6.40)),
    'ble': (3.0, (0.001, 0.001, 7.4, 17.5, 17.5, 17.5, 11.0, 17.5)),
    'lorawan': (3.3, (0.001, 0.001, 5.0, 10.0, 10.0, 10.0, 5.7, 69.0)),
    'sixtisch': (3.0, (0.00156, 0.00156, 13.97, 31.14, 31.14, 26.94, 13.97, 31.47)),
}
# Network, transmitting sensor and optional local application peer.
NODES = {
    'thread': ('miot.examples.lowpan.LowpanNetwork', 'node[0]', 'node[1]'),
    'ble': ('miot.examples.ble.BleNetwork', 'scanner[0]', 'advertiser'),
    'lorawan': ('miot.examples.lorawan.LoRaNetwork', 'device[0]', None),
    'sixtisch': ('miot.examples.sixtisch.JoinNetwork', 'node[0]', 'node[1]'),
}
CASES = {
    'thread': ('Reading', 'Empty', 'Listening', 'ListeningEmpty'),
    'ble': ('Reading', 'Empty'),
    'lorawan': ('Reading', 'Empty'),
    'sixtisch': ('Reading', 'Empty'),
}


def powers(profile):
    voltage, milliamps = PROFILES[profile]
    return {state: voltage * current / 1000 for state, current in zip(STATE_NAMES, milliamps)}


def read_run(directory):
    vector, = directory.glob('*.vec')
    scalar, = directory.glob('*.sca')
    identifier = run_id(vector)
    if identifier != run_id(scalar):
        raise ValueError(f'{directory}: scalar and vector run IDs differ')
    log = (directory / 'log').read_text()
    if (re.findall(r'Simulation time limit reached -- at t=([\d.]+)s', log) != [str(STOP)] or
            f'Assigned runID={identifier}\n' not in log or 'Calling finish() at end of Run #0...' not in log or
            'undisposed object:' in log or not log.rstrip().endswith('\nEnd.')):
        raise ValueError(f'{directory}: incomplete or mismatched run log')
    names = ('powerConsumption:vector', 'radioMode:vector', 'receptionState:vector', 'transmissionState:vector',
             'packetSent:vector(packetBytes)', 'packetReceived:vector(packetBytes)', 'threadPoll:vector')
    selection = ' OR '.join(f'name =~ "{name}"' for name in names)
    exported = subprocess.check_output(['opp_scavetool', 'export', '-F', 'CSV-R', '-f', f'({selection})',
                                        '-o', '-', str(vector)], text=True)
    records, attrs = {}, {}
    for row in csv.DictReader(io.StringIO(exported)):
        if row['type'] == 'runattr':
            attrs[row['attrname']] = row['attrvalue']
        elif row['type'] == 'vector':
            key = row['module'], row['name']
            times = list(map(Decimal, row['vectime'].split()))
            values = list(map(float, row['vecvalue'].split()))
            if (key in records or len(times) != len(values) or
                    any(not time.is_finite() or not 0 <= time <= STOP for time in times) or times != sorted(times) or
                    any(not math.isfinite(value) or value < 0 for value in values)):
                raise ValueError(f'{directory}: invalid vector for {key}')
            records[key] = list(zip(times, values))
    return records, attrs, log


def state_name(mode, reception, transmission):
    if mode in (0, 1, 5):
        return {0: 'off', 1: 'sleep', 5: 'switching'}[mode]
    if mode == 2 and reception in (1, 2, 3):
        return {1: 'rx_idle', 2: 'rx_busy', 3: 'rx_frame'}[reception]
    if mode == 3 and transmission in (1, 2):
        return {1: 'tx_idle', 2: 'tx_frame'}[transmission]
    raise ValueError(f'unsupported radio/reception/transmission state ({mode}, {reception}, {transmission})')


def meter(records, node, radio, watts):
    mode, reception, transmission = ((radio, signal + ':vector') for signal in
                                      ('radioMode', 'receptionState', 'transmissionState'))
    consumer = radio + '.energyConsumer', 'powerConsumption:vector'
    storage = node + '.energyStorage', 'powerConsumption:vector'
    streams = {key: dict(records.get(key, ())) for key in (mode, reception, transmission, consumer, storage)}
    boundaries = sorted({STOP, OFFER, *(time for samples in streams.values() for time in samples)})
    if any(0 not in streams[key] for key in (mode, consumer, storage)):
        raise ValueError(f'{radio}: missing initial radio, consumer or storage sample')
    # Undefined substates need not be emitted before the first active period.
    values = {reception: 0, transmission: 0}
    for start, end in zip(boundaries, boundaries[1:]):
        values.update((key, samples[start]) for key, samples in streams.items() if start in samples)
        state = state_name(values[mode], values[reception], values[transmission])
        for measured in (consumer, storage):
            if not math.isclose(values[measured], watts[state], rel_tol=1e-8, abs_tol=1e-12):
                raise ValueError(f'{measured}: {values[measured]} W in {state} at {start}s, expected {watts[state]} W')
        yield start, end, state, values[consumer]


def traffic(records, log, kind, root):
    def message(module, pattern):
        return [(Decimal(time), identity) for time, identity in re.findall(
            rf'^\[INFO\] event=\d+ time=([\d.]+) module={re.escape(module)} {pattern}$', log, re.M)]

    if kind == 'ble':
        sent = message(root + '.scanner[0].host', r'BLE updated=([\da-f]+) cccd=\d+')
        received = message(root + '.advertiser.host', r'BLE sample=([\da-f]+)')
    elif kind == 'lorawan':
        starts = re.findall(r'^\*\* Event #\d+\s+t=([\d.]+)\s+on reading \(omnetpp::cMessage\)  in '
                            rf'{re.escape(root)}\.device\[0\]\.sensor \(', log, re.M)
        sent = [(Decimal(time), PAYLOAD) for time in starts]
        received = message(root + '.server.sink', r'Delivery port=10 bytes=([\da-f]+) counter=\d+ time=[\d.]+')
    else:
        app = 'app[1]' if kind == 'thread' else 'app[0]'
        sender, peer = root + '.node[0]', root + '.node[1]'
        sent = message(sender + '.at', rf'Dispatching packet to service, .* <-- {re.escape(app)}\.socketOut, '
                       r'.* \(Packet\)UdpBasicAppData-\d+ \(16 B\) ApplicationPacket, sequenceNumber = (\d+)\.')
        packets = message(peer + '.at', rf'Dispatching packet to socket, .* --> {re.escape(app)}\.socketIn, '
                          r'.* \(16 B\) BytesChunk, bytes = \{([\d, ]+)\}\.')
        received = []
        for time, text in packets:
            data = bytes(map(int, text.split(', ')))
            if len(data) != 16 or int.from_bytes(data[:4], 'big') != 16:
                raise ValueError(f'{peer}: invalid UDP payload length')
            received.append((time, str(int.from_bytes(data[4:8], 'big'))))
        observations = ((sent, sender, 'packetSent'), (received, peer, 'packetReceived'))
        for trace, node, signal in observations:
            if [(time, 16) for time, _ in trace] != records.get((node + '.' + app, signal + ':vector(packetBytes)'), []):
                raise ValueError(f'{node}: payload trace and application vector disagree')
    if any(identity != (PAYLOAD if kind in ('ble', 'lorawan') else '0') for _, identity in sent + received):
        raise ValueError(f'{kind}: unexpected sample identity')
    if sent and sent != [(OFFER, sent[0][1])]:
        raise ValueError(f'{kind}: expected exactly one sample offered at {OFFER}s')
    if any(not sent or not sent[0][0] <= time <= STOP for time, _ in received):
        raise ValueError(f'{kind}: unoffered reading or invalid arrival time')
    delay = received[0][0] - sent[0][0] if received else None
    delivered = int(bool(received))
    timely = int(delay is not None and delay <= DEADLINE)
    counts = dict(offered=len(sent), delivered=delivered, timely=timely, late=delivered - timely,
                  outstanding=len(sent) - delivered, duplicates=len(received) - delivered)
    return counts, delay


def duration(segments, start, end):
    durations = dict.fromkeys(STATE_NAMES, Decimal(0))
    for begin, finish, state, _ in segments:
        elapsed = min(end, finish) - max(start, begin)
        if elapsed > 0:
            durations[state] += elapsed
    if sum(durations.values()) != end - start:
        raise ValueError('incomplete radio-state coverage')
    return durations


def joules(durations, watts):
    return math.fsum(float(seconds) * watts[state] for state, seconds in durations.items())


def sensitivity(kind, durations):
    nominal = powers(kind)
    yield 'nominal', joules(durations, nominal)
    for group in ('rx', 'tx'):
        for factor in (0.5, 2.0):
            adjusted = {state: power * factor if state.startswith(group + '_') else power
                        for state, power in nominal.items()}
            yield f'{group}_{factor:g}x', joules(durations, adjusted)
    if kind in ('thread', 'sixtisch'):
        alternate = 'sixtisch' if kind == 'thread' else 'thread'
        yield alternate + '_profile', joules(durations, powers(alternate))


def summarize(directory, kind, config):
    network, sensor, peer = NODES[kind]
    records, attrs, log = read_run(directory)
    if (attrs['network'], attrs['configname'], attrs['seedset']) != (network, config, '0'):
        raise ValueError(f'{directory}: unexpected network, configuration or seed')
    root = network.rsplit('.', 1)[-1]
    outcomes, delay = traffic(records, log, kind, root)
    if outcomes['offered'] != int(config in ('Reading', 'Listening')):
        raise ValueError(f'{directory}: wrong number of offered readings')
    row = dict(protocol=kind, config=config, seed=attrs['seedset'], elapsed_s=STOP, **outcomes,
               delay_s=delay, poll_mean_uC=None)
    state_rows, sensitivity_rows = [], []
    for role, name in [('sensor', sensor), ('peer', peer)]:
        row.update({role + '_J': None, role + '_post_offer_J': None})
        if name is None:
            continue
        node = root + '.' + name
        radio = node + ('.wlan[0].radio' if kind in ('thread', 'sixtisch') else '.radio')
        watts = powers(kind)
        segments = list(meter(records, node, radio, watts))
        for window, start, suffix in [('full', Decimal(0), '_J'), ('post_offer', OFFER, '_post_offer_J')]:
            durations = duration(segments, start, STOP)
            row[role + suffix] = math.fsum(float(end - max(begin, start)) * power
                                           for begin, end, _, power in segments if end > start)
            for state, seconds in durations.items():
                state_rows.append(dict(protocol=kind, config=config, role=role, window=window,
                                       state=state, seconds=seconds, watts=watts[state]))
            if role == 'sensor':
                for scenario, energy in sensitivity(kind, durations):
                    sensitivity_rows.append(dict(protocol=kind, config=config, window=window,
                                                 profile=scenario, sensor_J=energy))
        if (kind, config, role) == ('thread', 'Empty', 'sensor'):
            poll_times = [time for time, _ in records[node + '.app[0]', 'threadPoll:vector']][1:]
            if len(poll_times) < 3 or any(right - left != 1 for left, right in zip(poll_times, poll_times[1:])):
                raise ValueError(f'{directory}: no regular 1 s steady polling intervals')
            start, end = poll_times[0], poll_times[-1]
            excess = joules(duration(segments, start, end), watts) - watts['sleep'] * float(end - start)
            row['poll_mean_uC'] = 1e6 * excess / PROFILES[kind][0] / (len(poll_times) - 1)
    row['sensor_J_per_delivered'] = row['sensor_J'] / outcomes['delivered'] if outcomes['delivered'] else None
    row['sensor_J_per_timely'] = row['sensor_J'] / outcomes['timely'] if outcomes['timely'] else None
    return row, state_rows, sensitivity_rows


def write_csv(path, rows):
    with path.open('w', newline='') as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0].keys())
        writer.writeheader()
        writer.writerows(rows)


def analyze(output):
    runs, states, estimates = [], [], []
    for kind, configs in CASES.items():
        for config in configs:
            row, state_rows, sensitivity_rows = summarize(output / f'{kind}-{config}', kind, config)
            runs.append(row)
            states.extend(state_rows)
            estimates.extend(sensitivity_rows)
    controls = {(row['protocol'], row['config']): row for row in runs}
    for row in runs:
        key = row['protocol'], 'ListeningEmpty' if row['config'] == 'Listening' else 'Empty'
        row['sensor_J_above_empty'] = row['sensor_J'] - controls[key]['sensor_J'] if row['offered'] else None
    write_csv(output / 'runs.csv', runs)
    write_csv(output / 'states.csv', states)
    write_csv(output / 'sensitivity.csv', estimates)
    return runs


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, help='directory containing the named E5 runs')
    args = parser.parse_args()
    try:
        analyze(args.output)
    except (ValueError, KeyError, OSError, subprocess.CalledProcessError) as exc:
        sys.exit(f'calibration summary: {exc}')
