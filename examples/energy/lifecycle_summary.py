#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Summarize one E4 run from its vectors and Cmdenv log."""
import argparse
import csv
import io
import json
import math
import re
import subprocess
from pathlib import Path


def summarize(directory):
    vectors = list(directory.glob('*.vec'))
    scalars = list(directory.glob('*.sca'))
    if len(vectors) != 1 or len(scalars) != 1:
        raise ValueError('expected exactly one vector and scalar file')
    def run_id(path):
        ids = [line[4:].strip() for line in path.read_text().splitlines() if line.startswith('run ')]
        if len(ids) != 1:
            raise ValueError('expected one run identity')
        return ids[0]
    if run_id(vectors[0]) != run_id(scalars[0]):
        raise ValueError('scalar and vector run identities differ')
    log = (directory / 'log').read_text()
    if not re.search(r'Simulation time limit reached -- at t=24s', log):
        raise ValueError('run did not reach the 24 s horizon')
    exported = subprocess.check_output(['opp_scavetool', 'export', '-F', 'CSV-R', '-o', '-', str(vectors[0])], text=True)
    rows = list(csv.DictReader(io.StringIO(exported)))
    attrs = {r['attrname']: r['attrvalue'] for r in rows if r['type'] == 'runattr'}
    records = {}
    for r in rows:
        if r['type'] == 'vector':
            key = (r['module'], r['name'])
            if key in records:
                raise ValueError(f'duplicate vector {key}')
            ts = list(map(float, r['vectime'].split()))
            vs = list(map(float, r['vecvalue'].split()))
            if not ts and not vs:
                continue
            if len(ts) != len(vs) or ts != sorted(ts) or any(not math.isfinite(x) for x in ts + vs):
                raise ValueError(f'invalid vector {key}')
            records[key] = (ts, vs)
    root = 'LifecycleNetwork'
    lifecycle = re.findall(r'time=([0-9.]+) module=LifecycleNetwork\.sender\.status: LifecycleNetwork\.sender (shutting down|shut down|starting up|started)', log)
    state, last, unavailable_node, first_outage = 'up', 0., 0., None
    for stamp, event in lifecycle:
        t = float(stamp)
        if state != 'up':
            unavailable_node += t - last
        expected = {'shutting down': ('up', 'stopping'), 'shut down': ('stopping', 'down'),
                    'starting up': ('down', 'starting'), 'started': ('starting', 'up')}
        before, after = expected[event]
        if state != before or t < last:
            raise ValueError(f'invalid lifecycle sequence at {t}s: {event}')
        if event == 'shutting down' and first_outage is None:
            first_outage = t
        state, last = after, t
    if state != 'up':
        unavailable_node += 24. - last
    config = attrs.get('configname')
    if config in ('Depletion', 'Harvest', 'RetryPending') and first_outage is None:
        raise ValueError('missing sender lifecycle events; enable the documented Cmdenv log')
    store = root + '.sender.energyStorage'
    radio = root + '.sender.wlan[0].radio'
    def get(module, name):
        return records[(module, name)]
    def steps(name):
        times, values = get(store, name + ':vector')
        if times[0] != 0:
            raise ValueError(f'{name} lacks initial value')
        if any(v < 0 for v in values):
            raise ValueError(f'negative {name}')
        return list(zip(times, values))
    loads = steps('powerConsumption')
    # With no generator, INET emits no generation vector; this configuration
    # explicitly has no generator, so its known power is identically zero.
    if attrs.get('configname') in ('Depletion', 'TransmissionControl'):
        generation = [(0., 0.)]
    else:
        generation = steps('powerGeneration')
    stored_t, stored_v = get(store, 'residualEnergyCapacity:vector')
    samples = list(zip(stored_t, stored_v))
    events = sorted({0., 24.} | {t for t, _ in loads + generation + samples if 0 <= t <= 24})
    def value_at(samples, t):
        return next(v for x, v in reversed(samples) if x <= t)
    capacity = 10. if attrs.get('configname') in ('TransmissionControl', 'RetryControl') else 1.
    residual, consumed, generated, spilled = capacity, 0., 0., 0.
    samples_by_time = {}
    for t, v in samples:
        samples_by_time.setdefault(t, []).append(v)
    for a, b in zip(events, events[1:]):
        if any(not math.isclose(residual, v, abs_tol=1e-8) for v in samples_by_time.get(a, [])):
            raise ValueError(f'storage balance disagrees with sample at {a}s')
        c, g = value_at(loads, a), value_at(generation, a)
        consumed += c * (b - a)
        generated += g * (b - a)
        raw = residual + (g - c) * (b - a)
        if raw < -1e-8:
            raise ValueError('unaccounted storage depletion')
        spilled += max(0., raw - capacity)
        residual = min(capacity, max(0., raw))
    if any(not math.isclose(residual, v, abs_tol=1e-8) for v in samples_by_time.get(24., [])):
        raise ValueError('storage balance disagrees with final sample')
    modes_t, modes_v = get(radio, 'radioMode:vector')
    if modes_t[0] != 0:
        raise ValueError('radio mode lacks initial value')
    unavailable = sum(max(0., min(b, 24.) - max(a, 0.)) for a, b, mode in zip(modes_t, modes_t[1:] + [24.], modes_v) if mode == 0)
    result = dict(config=attrs.get('configname'), run=run_id(vectors[0]), horizon_s=24,
                  initial_J=capacity, generated_J=generated, accepted_harvest_J=generated-spilled,
                  consumed_J=consumed, spilled_J=spilled, final_J=residual,
                  radio_off_s=unavailable, node_unavailable_s=unavailable_node,
                  first_outage_s=first_outage, lifecycle_events=lifecycle)
    if attrs.get('configname') not in ('RetryPending', 'RetryControl'):
        sent, _ = get(root + '.sender.app[0]', 'packetSent:vector(packetBytes)')
        arrived, _ = get(root + '.receiver.app[0]', 'packetReceived:vector(packetBytes)')
        seq_t, seq = get(root + '.receiver.app[0]', 'rcvdPkSeqNo:vector')
        if arrived != seq_t or len(set(seq)) != len(seq):
            raise ValueError('received packet identities missing or duplicated')
        delays = []
        for t, s in zip(arrived, seq):
            if s != int(s) or not 0 <= int(s) < len(sent) or t < sent[int(s)]:
                raise ValueError('invalid delivery identity or time')
            delays.append(t - sent[int(s)])
        timely = sum(d <= .250 for d in delays)
        result.update(offered=len(sent), delivered=len(delays), timely_250ms=timely,
                      fraction_timely=timely / len(sent) if sent else None,
                      late=sum(d > .250 for d in delays), outstanding=len(sent)-len(delays))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    args = parser.parse_args()
    print(json.dumps(summarize(args.directory), indent=2))


if __name__ == '__main__':
    main()
