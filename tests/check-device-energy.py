# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check the E3 device energy examples and the matched E1 Fixed control."""
import argparse
import csv
import math
import re
import subprocess
import sys
import tempfile
from decimal import Decimal
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ENERGY = ROOT / 'examples' / 'energy'
NETWORK = 'JoinNetwork'
SECONDS = 18

# Delivered, timely, and the per-radio joules from the seed-0 E3 fixtures.
CASES = {
    'Fixed': (20, 1, 0.04575244136776, 0.01484480133440),
    'Hopping': (40, 1, 0.04514304270216, 0.02153780266880),
    'Adaptive': (40, 40, 0.04138816290232, 0.03037640306912),
    'EmptyFixed': (0, 0, 0.00573784003336, 0.00645680000000),
    'OverlapFixed': (20, 1, 0.04575244136776, 0.01484480133440),
}


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def run(directory, mode, ini, config):
    directory.mkdir()
    print(f'{ini} {config}', flush=True)
    with (directory / 'log').open('w') as stream:
        subprocess.run(
            [ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', ini,
             '-c', config, '-r', '0', '--result-dir=' + str(directory)],
            cwd=ENERGY, stdout=stream, stderr=subprocess.STDOUT, check=True, timeout=240,
        )


def check_recording(directory, ini, config):
    log = (directory / 'log').read_text()
    version, = re.findall(r'^Version: (6\.5\.0, build: [^,]+),', log, re.M)
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    expect('normal time limit', log.count(f'Simulation time limit reached -- at t={SECONDS}s,'), 1)
    expect('finish', log.count('Calling finish() at end of Run #0...'), 1)
    expect('end of log', log.rstrip().endswith('\nEnd.'), True)
    expect('undisposed objects', log.count('undisposed object:'), 0)

    expected_attributes = {'inifile': ini, 'configname': config, 'runnumber': '0',
                           'repetition': '0', 'seedset': '0', 'network': f'miot.examples.sixtisch.{NETWORK}'}
    scalar, = directory.glob('*.sca')
    vector, = directory.glob('*.vec')
    scalar_lines = scalar.read_text().splitlines()
    vector_lines = vector.read_text().splitlines()
    for lines in (scalar_lines, vector_lines):
        expect('result format and run ID', lines[:2], ['version 3', f'run {run_id}'])
        header = lines[:lines.index('')]
        for key, value in expected_attributes.items():
            expect(key, [line for line in header if line.startswith(f'attr {key} ')],
                   [f'attr {key} {value}'])
        expect('configured time limit', [line for line in header if line.startswith('config sim-time-limit ')],
               [f'config sim-time-limit {SECONDS}s'])
        for line in header:
            if line.startswith('config warmup-period '):
                expect('warmup', line, 'config warmup-period 0s')
    return version, log, scalar_lines, vector_lines


def packet_trace(log, scalar_lines, vector_lines, node, direction, length):
    app = f'{NETWORK}.node[{node}].app[0]'
    statistic = f'packet{direction}'
    timestamps = []
    declaration, = [line.split() for line in vector_lines
                    if line.startswith('vector ') and line.split()[2:4] ==
                    [app, f'{statistic}:vector(packetBytes)']]
    expect('packet vector format', declaration[4:], ['ETV'])
    prefix = declaration[1] + '\t'
    for line in vector_lines:
        if line.startswith(prefix):
            _, _, time, size = line.split()
            expect(f'{app} {statistic} packet length', int(size), length)
            timestamps.append(Decimal(time))
    scalar_prefix = f'scalar {app} {statistic}:count '
    expect(f'{app} {statistic} sample count',
           [line for line in scalar_lines if line.startswith(scalar_prefix)],
           [scalar_prefix + str(len(timestamps))])

    dispatcher = re.escape(f'{NETWORK}.node[{node}].at')
    log_prefix = rf'^\[INFO\] event=\d+ time=([\d.]+) module={dispatcher} '
    trace = []
    if direction == 'Sent':
        records = re.findall(log_prefix + r'Dispatching packet to service, .*? <-- app\[0\]\.socketOut,'
                             rf' .*?\(Packet\)UdpBasicAppData-(\d+) \({length} B\) ApplicationPacket,'
                             r' sequenceNumber = (\d+)\.$', log, re.M)
        for time, name_sequence, sequence in records:
            expect(f'{app} packet name sequence', name_sequence, sequence)
            trace.append((Decimal(time), int(sequence)))
    else:
        records = re.findall(log_prefix + r'Dispatching packet to socket, .*? --> app\[0\]\.socketIn,'
                             rf' .*? \({length} B\) BytesChunk, bytes = \{{([\d, ]+)\}}\.$', log, re.M)
        for time, payload in records:
            octets = bytes(map(int, payload.split(', ')))
            expect(f'{app} payload length', len(octets), length)
            expect(f'{app} application length field', int.from_bytes(octets[:4], 'big'), length)
            trace.append((Decimal(time), int.from_bytes(octets[4:8], 'big')))
    expect(f'{app} {statistic} dispatch timestamps', [time for time, _ in trace], timestamps)
    return trace


def check_traffic(log, scalar_lines, vector_lines, config):
    source = packet_trace(log, scalar_lines, vector_lines, 0, 'Sent', 16)
    sink = packet_trace(log, scalar_lines, vector_lines, 1, 'Received', 16)
    interferer = packet_trace(log, scalar_lines, vector_lines, 2, 'Sent', 32)
    offered = 0 if config == 'EmptyFixed' else 40
    expect('sender workload', source, [(1 + n * Decimal('0.2'), n) for n in range(offered)])
    expect('interferer workload', interferer, [(1 + n * Decimal('0.34'), n) for n in range(50)])
    send_times = {sequence: time for time, sequence in source}
    arrivals = {}
    for time, sequence in sink:
        if sequence not in send_times or not send_times[sequence] <= time <= SECONDS:
            raise ValueError(f'invalid sink delivery {sequence} at {time}s')
        arrivals.setdefault(sequence, time)
    delivered = len(arrivals)
    timely = sum(time - send_times[sequence] <= Decimal('0.25') for sequence, time in arrivals.items())
    duplicates = len(sink) - delivered
    expect('delivered, timely and duplicate counts', (delivered, timely, duplicates), (*CASES[config][:2], 0))
    return (source, sink, interferer), (offered, delivered, timely, delivered - timely, offered - delivered, duplicates)


def check_energy(output, directories, outcomes):
    summary = output / 'device.csv'
    subprocess.run([sys.executable, ENERGY / 'device_summary.py', '--output', summary, *directories.values()],
                   check=True, timeout=180)
    with summary.open(newline='') as stream:
        rows = list(csv.DictReader(stream))
    expect('summary configuration, seed and elapsed time',
           [(row['config'], row['seed'], row['elapsed_s']) for row in rows],
           [(config, '0', str(SECONDS)) for config in directories])
    for row in rows:
        config = row['config']
        offered, delivered, timely, *_ = outcomes[config]
        fields = ('offered', 'delivered', 'timely', 'late', 'outstanding', 'duplicates')
        expect(f'{config} summary outcomes', tuple(int(row[field]) for field in fields), outcomes[config])
        _, _, source_radio, sink_radio = CASES[config]
        idle = SECONDS * 0.001
        # The 250 ms windows overlap at a 200 ms send period, covering 1 to 9.05 s.
        source_active = 8.05 if config == 'OverlapFixed' else offered * 0.010
        source_cpu = idle + source_active * 0.019
        sink_cpu = idle + delivered * 0.010 * 0.019
        source_sensor = offered * 0.005 * 0.005
        source_total = source_radio + source_cpu + source_sensor
        sink_total = sink_radio + sink_cpu
        pair = source_total + sink_total
        expected = {
            'source_radio_J': source_radio, 'source_cpu_J': source_cpu, 'source_sensor_J': source_sensor,
            'sink_radio_J': sink_radio, 'sink_cpu_J': sink_cpu,
            'source_total_J': source_total, 'source_storage_J': source_total,
            'sink_total_J': sink_total, 'sink_storage_J': sink_total, 'pair_J': pair,
        }
        for field, count in [('J_per_delivered', delivered), ('J_per_timely', timely)]:
            if count:
                expected[field] = pair / count
            else:
                expect(f'{config} {field}', row[field], 'undefined')
        for field, joules in expected.items():
            if not math.isclose(float(row[field]), joules, rel_tol=0, abs_tol=1e-10):
                raise ValueError(f'{config} {field}: expected {joules:.12g}, observed {row[field]}')


def check_runs(output, directories, control):
    traces = {}
    outcomes = {}
    versions = set()
    for config, directory in directories.items():
        version, *recording = check_recording(directory, 'device.ini', config)
        versions.add(version)
        traces[config], outcomes[config] = check_traffic(*recording, config)
    version, *recording = check_recording(control, 'energy.ini', 'Fixed')
    expect('simulator version and build across runs', versions, {version})
    control_traces, _ = check_traffic(*recording, 'Fixed')
    for label, device_trace, control_trace in zip(('sender', 'sink', 'interferer'), traces['Fixed'], control_traces):
        expect(f'Fixed {label} trace with and without processor and sensor loads', device_trace, control_trace)
    check_energy(output, directories, outcomes)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    args = parser.parse_args()
    (ROOT / 'out').mkdir(exist_ok=True)
    output = Path(tempfile.mkdtemp(prefix=f'device-energy-{args.mode}-', dir=ROOT / 'out'))
    print(output, flush=True)
    directories = {config: output / config for config in CASES}
    for config, directory in directories.items():
        run(directory, args.mode, 'device.ini', config)
    control = output / 'RadioOnlyFixed'
    run(control, args.mode, 'energy.ini', 'Fixed')
    check_runs(output, directories, control)
    print('PASS device energy')
