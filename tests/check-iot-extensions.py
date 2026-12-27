# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the second energy, SCHC and Thread examples with explicit checks in both builds."""
import argparse
import csv
import io
import math
import re
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def expect(observed, expected):
    if observed != expected:
        raise ValueError(f'expected {expected!r}, observed {observed!r}')


def run(output, mode, example, config, stop, number=0, ini='omnetpp.ini'):
    target = output / config
    target.mkdir()
    print(config, flush=True)
    with (target / 'log').open('w') as stream:
        subprocess.run([ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', ini,
                        '-c', config, '-r', str(number), '--result-dir=' + str(target)],
                       cwd=ROOT / 'examples' / example, stdout=stream, stderr=subprocess.STDOUT,
                       timeout=240, check=True)
    log = (target / 'log').read_text()
    expect(log.count(f'Simulation time limit reached -- at t={stop}s,'), 1)
    expect(log.count('undisposed object:'), 0)
    path, = target.glob('*.sca')
    lines = path.read_text().splitlines()
    for key, value in [('configname', config), ('runnumber', number), ('seedset', 0)]:
        expect([line for line in lines if line.startswith(f'attr {key} ')], [f'attr {key} {value}'])
    scalars = {}
    for line in lines:
        if line.startswith('scalar '):
            _, module, name, value = shlex.split(line)
            if (module, name) in scalars:
                raise ValueError(f'duplicate scalar {module} {name}')
            scalars[module, name] = float(value)
    return log, scalars


def energy(output, mode):
    # Per-radio joules from the seed-0 experiments. Compare before summing.
    cases = {
        'lorawan': {'FirstWindow': (6, [0.019767804598]), 'SecondWindow': (6, [0.057978733586]),
                    'TooLate': (6, [0.027662689539])},
        'ble': {'Active': (0.02, [0.000009594, 0.0003208692]), 'Passive': (0.02, [0.0000099012, 0.000324]),
                'Notify': (1, [0.000639432, 0.0007891632]), 'LostAck': (1, [0.000639432, 0.000789144])},
        'tsch': {'Fixed': (18, [0.030361457314, 0.035416956326]), 'Hopping': (18, [0.026924448840, 0.028928587852]),
                 'Adaptive': (18, [0.048512128369, 0.060963046110])},
    }
    for kind, configs in cases.items():
        for cfg, (stop, _) in configs.items():
            run(output, mode, 'energy', cfg, stop, ini=kind + '.ini')
        command = [sys.executable, ROOT / 'examples/energy/profiles_summary.py', kind]
        summary = subprocess.check_output(command + [output / cfg for cfg in configs], text=True, timeout=180)
        rows = list(csv.DictReader(io.StringIO(summary)))
        nodes = {'ble': ['advertiser', 'scanner'], 'lorawan': ['device'], 'tsch': ['0', '1']}[kind]
        expect([(row['config'], row['node']) for row in rows], [(cfg, node) for cfg in configs for node in nodes])
        for row in rows:
            stop, values = configs[row['config']]
            expect((float(row['seconds']), row['seed']), (stop, '0'))
            expected = values[nodes.index(row['node'])]
            if not math.isclose(float(row['joules']), expected, rel_tol=0, abs_tol=1e-10):
                raise ValueError(f'expected {expected} J for {row}')
        if kind == 'lorawan':
            expect([round(1e6 * float(row['rx2_and_after_rx_seconds'])) for row in rows], [0, 1156072, 264144])


def schc(output, mode):
    for cfg, port in [('LiveUdp', 30), ('LiveNoMatch', 22), ('LiveComparableCompressed', 30), ('LiveUncompressed', 22)]:
        log, data = run(output, mode, 'schc', cfg, 6)
        payload = '000102' if cfg == 'LiveNoMatch' else '000102030405060708090a0b'
        length, source, check = ('000b', 'f0b2', 'c0fb') if cfg == 'LiveNoMatch' else ('0014', 'f0b0', 'a4c8')
        packet = (f'60000000{length}1140' '20010db8000100000000000000000001'
                  '20010db8000100000000000000000002' + source + 'f0b1' + length + check + payload)
        residue = check + payload if port == 30 else packet
        expect(re.findall(r'Live IPv6 input=(\w+) port=(\d+) residue=(\w+)', log), [(packet, str(port), residue)])
        reports = re.findall(r'Report id=(\d+) .*?wire=([\da-f]+)', log)
        expect(sorted((gateway, wire[16:-8]) for gateway, wire in reports),
               [(gateway, f'{port:02x}' + residue) for gateway in ['0', '1']])
        expect(re.findall(r'Live IPv6 output=(\w+)', log), [packet])
        expect(re.findall(r'Verified live UDP delivery=(\w+)', log), [payload])
        expect(data['LiveSchcNetwork.destination.app[0]', 'verifiedDatagrams'], 1)
        expect(data['LiveSchcNetwork.device[0].mac', 'attempts'], 1)
    log, data = run(output, mode, 'schc', 'TwoOptionBytes', 15)
    expect(re.findall(r'Uplink application budget=(\d+) rate=(\d+) optionBytes=(\d+) requested=(\d+)', log),
           [('51', '0', '0', '14'), ('49', '0', '2', '51')])
    expect([data['LoRaNetwork.device[0].mac', k] for k in ('attempts', 'nextUp', 'oversized')], [1, 1, 1])
    expect(data['LoRaNetwork.server.sink', 'verifiedDatagrams'], 1)
    expect(re.findall(r'SCHC MAC result request=(\d+) sizeRejected=(\w+) budget=(\d+)', log),
           [('0', '0', '51'), ('1', '1', '49')])


def thread(output, mode):
    for cfg in ('Attach', 'StaleResponse', 'LostChildId', 'DifferentMacKey', 'Expire', 'TwoParents', 'FullTable', 'Reuse'):
        trio = cfg in ('TwoParents', 'FullTable', 'Reuse')
        log, data = run(output, mode, 'thread', cfg, 120 if cfg == 'LostChildId' else 20, 1)
        network = 'ThreadTrio' if trio else 'LowpanNetwork'

        def node(index, *keys):
            return [data[f'{network}.node[{index}].app[0]', key] for key in keys]

        if cfg in ('StaleResponse', 'DifferentMacKey'):
            expect(node(0, 'parentRequestsSent', 'childIdRequests', 'attached', 'probeBlocked', 'echoesReceived'),
                   [3, 0, 0, 1, 0])
            expect(node(1, 'parentResponsesSent', 'liveChildren', 'probesReceived'),
                   [3 if cfg == 'StaleResponse' else 0, 0, 0])
            expect(log.count('Parent Response challenge mismatch'), 3 if cfg == 'StaleResponse' else 0)
            continue
        if cfg in ('Expire', 'Reuse'):
            expect(node(0, 'attached', 'probeBlocked', 'echoesReceived'), [0, 1, 0])
            expect(node(1, 'expiredChildren'), [1])
            history = re.findall(r'(Registered|Expired) child (\S+) locator=(\d+)', log)
            first = 'fe80::23:4567:89ab:cdef'
            entries = [('Registered', first, '1025'), ('Expired', first, '1025')]
            if cfg == 'Reuse':
                entries.append(('Registered', 'fe80::b023:4567:89ab:cdef', '1025'))
            expect(history, entries)
            if cfg == 'Expire':
                expect(node(1, 'liveChildren', 'probesReceived'), [0, 0])
                continue
        parent = 2 if cfg == 'TwoParents' else 1
        child = 2 if cfg == 'Reuse' else 0
        attempts = 2 if cfg == 'LostChildId' else 1
        expect(node(child, 'childIdRequests', 'discardedResponses', 'attached', 'childRloc16', 'echoesReceived'),
               [attempts, attempts - 1, 1, parent * 1024 + 1, 1])
        expect(node(parent, 'liveChildren', 'probesReceived'), [1, 1])
        expect(node(child, 'eligibleResponses'), [2 if cfg == 'TwoParents' else attempts])
        updates, = node(child, 'childUpdates')
        if not math.isfinite(updates) or not updates.is_integer() or updates < 2:
            raise ValueError(f'{cfg} expected at least two recorded child updates')
        if cfg == 'Attach' and not 1 < node(0, 'attachedAt')[0] <= 15:
            raise ValueError('missed attachment window')
        if cfg == 'TwoParents':
            expect(node(1, 'liveChildren', 'probesReceived'), [0, 0])
        if cfg == 'FullTable':
            expect(node(1, 'tableFull'), [1])
            expect(log.count('Child table full for fe80::b023:4567:89ab:cdef'), 1)
            expect(node(2, 'attached', 'probeBlocked', 'echoesReceived'), [0, 1, 0])
        if cfg == 'LostChildId':
            expect(node(1, 'childIdResponses'), [2])
            expect(re.findall(r'Discarded complete Child ID response|Child ID response timeout|Child attached', log),
                   ['Discarded complete Child ID response', 'Child ID response timeout', 'Child attached'])
        prefix = 'fd12:3456:789a:1::'
        expect(log.count(f'Probe sequence=1 from {prefix}{child+1} to {prefix}{parent+1}'), 1)
        expect(log.count(f'Echo sequence=1 from {prefix}{parent+1} to {prefix}{child+1}'), 1)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    args = parser.parse_args()
    output = Path(tempfile.mkdtemp(prefix='iot-extensions-' + args.mode + '-', dir=ROOT / 'out'))
    print(output, flush=True)
    for check in (energy, schc, thread):
        check(output, args.mode)
        print('PASS', check.__name__, flush=True)
