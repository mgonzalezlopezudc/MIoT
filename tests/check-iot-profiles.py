# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise the initial energy, SCHC and Thread examples in either build."""
import argparse
import csv
import math
import re
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def expect(value, expected):
    if value != expected:
        raise ValueError(f'expected {expected!r}, got {value!r}')


def run(output, mode, example, config, stop, number=0):
    directory = output / config
    directory.mkdir()
    ini = 'energy.ini' if example == 'energy' else 'omnetpp.ini'
    command = [ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', ini,
               '-c', config, '-r', str(number), '--result-dir=' + str(directory)]
    with (directory / 'log').open('w') as stream:
        subprocess.run(command, cwd=ROOT / 'examples' / example, stdout=stream,
                       stderr=subprocess.STDOUT, timeout=180, check=True)
    log = (directory / 'log').read_text()
    expect(log.count(f'Simulation time limit reached -- at t={stop}s,'), 1)
    expect(log.count('undisposed object:'), 0)
    path, = directory.glob('*.sca')
    contents = path.read_text().splitlines()
    for key, value in [('configname', config), ('runnumber', number), ('seedset', 0)]:
        expect([line for line in contents if line.startswith(f'attr {key} ')], [f'attr {key} {value}'])
    scalars = {}
    for line in contents:
        if line.startswith('scalar '):
            _, module, name, value = shlex.split(line)
            scalars[module, name] = float(value)
    return log, scalars


def check_energy(output, mode):
    run(output, mode, 'energy', 'Hopping', 18)
    run(output, mode, 'energy', 'Adaptive', 18)
    subprocess.run([sys.executable, ROOT / 'examples/energy/summary.py',
                    '--runs', output / 'runs.csv', '--pooled', output / 'pooled.csv',
                    output / 'Hopping', output / 'Adaptive'], check=True, timeout=120)
    with (output / 'pooled.csv').open() as stream:
        rows = list(csv.DictReader(stream))
    expect(sorted(r['config'] for r in rows), ['Adaptive', 'Hopping'])
    for row in rows:
        timely, sender, sink = {
            'Hopping': (1, 0.045143043, 0.021537803),
            'Adaptive': (40, 0.041388163, 0.030376403),
        }[row['config']]
        expect([int(row[key]) for key in ('runs', 'offered', 'received', 'within250ms')],
               [1, 40, 40, timely])
        for key, value in [('source_J', sender), ('sink_J', sink), ('pair_J', sender + sink),
                           ('pair_J_per_timely', (sender + sink) / timely)]:
            if not math.isclose(float(row[key]), value, rel_tol=0, abs_tol=2e-9):
                raise ValueError(f"{row['config']} {key} differs from {value} J")


def check_schc(output, mode):
    mac = 'LoRaNetwork.device[0].mac'
    sink = 'LoRaNetwork.server.sink'
    for config, size, port, checksum in [
        ('Native', 12, 10, ''), ('Udp', 12, 30, 'a4c8'), ('NoMatch', 3, 22, 'c0fb'),
        ('ExactFit', 49, 30, '6860'), ('SchcTooLarge', 50, 30, '682d'),
    ]:
        log, data = run(output, mode, 'schc', config, 6)
        payload = bytes(range(size)).hex()
        length = f'{size + 8:04x}'
        ports = 'f0b2f0b1' if config == 'NoMatch' else 'f0b0f0b1'
        packet = (f'60000000{length}1140' '20010db8000100000000000000000001'
                  '20010db8000100000000000000000002' + ports + length + checksum + payload)
        residue = packet if port == 22 else checksum + payload
        if config != 'Native':
            expect(log.count(f'SCHC input={packet} port={port} residue={residue}\n'), 1)
        sent = int(config != 'SchcTooLarge')
        expect([data[mac, key] for key in ('attempts', 'nextUp', 'oversized')], [sent, sent, 1 - sent])
        reports = re.findall(r'Report id=(\d+) .*?wire=([\da-f]+)', log)
        expect(sorted(gateway for gateway, _ in reports), ['0', '1'] * sent)
        for _, wire in reports:
            # This profile has a one-byte MHDR, seven-byte FHDR and four-byte marker.
            expect(wire[16:-8], f'{port:02x}' + residue)
        if config == 'Native':
            expect(data[sink, 'deliveries'], 1)
            expect(log.count(f'Delivery port=10 bytes={payload} counter=0 '), 1)
        else:
            expect(data[sink, 'verifiedDatagrams'], sent)
            expect(re.findall(r'Verified IPv6 UDP delivery=([\da-f]+)', log), [packet] * sent)


def check_thread(output, mode):
    child = 'LowpanNetwork.node[0].app[0]'
    leader = 'LowpanNetwork.node[1].app[0]'
    for config, requests, replies, rejects, expired, stale, candidates in [
        ('Discovery', 1, 1, 0, 0, 0, 1),
        ('DifferentContext', 1, 0, 1, 1, 0, 0),
        ('DelayedReply', 2, 1, 1, 2, 1, 0),
    ]:
        log, data = run(output, mode, 'thread', config, 3, 1)
        expect([data[child, key] for key in ('parentRequestsSent', 'expiredWindows', 'staleResponses',
                                            'parentCandidates', 'discoveryRejected')],
               [requests, expired, stale, candidates, 0])
        expect([data[leader, key] for key in ('parentResponsesSent', 'discoveryRejected')], [replies, rejects])
        expect(re.findall(r'ParentRequest from fe80::23:4567:89ab:cdef to ff02::2 counter=(\d+) bytes=36', log),
               [str(i) for i in range(requests)])
        expect(log.count('ParentResponse from fe80::a023:4567:89ab:cdef to fe80::23:4567:89ab:cdef counter=0 bytes=78'),
               replies)
        if candidates:
            expect(data[child, 'candidateRloc16'], 0x0400)
        if stale:
            expect(re.findall(r'Parent search window expired for attempt \d|Parent Response challenge mismatch on attempt \d', log),
                   ['Parent search window expired for attempt 1', 'Parent Response challenge mismatch on attempt 2',
                    'Parent search window expired for attempt 2'])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    args = parser.parse_args()
    output = Path(tempfile.mkdtemp(prefix=f'iot-profiles-{args.mode}-', dir=ROOT / 'out'))
    print(output, flush=True)
    check_schc(output, args.mode)
    check_thread(output, args.mode)
    check_energy(output, args.mode)
    print('All ten profile runs passed.')
