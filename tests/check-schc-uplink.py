# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run and check the fixed-seed live SCHC uplink demonstrations."""
import argparse
import binascii
from decimal import Decimal
import hashlib
import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
PREFIX = '[%l] event=%e time=%t module=%M: '
CASES = {
    'LiveFragment': (300, 1),
    'LiveFragmentFast': (120, 1),
    'LiveFragmentRepair': (120, 1),
    'LiveFragmentLostAck': (120, 1),
    'LiveFragmentTimerInsideWindow': (120, 1),
    'LiveFragmentAbort': (120, 1),
    'LiveFragmentBadRcs': (120, 0),
    'LiveFragmentReuse': (120, 2),
    'LiveFragmentExpiry': (120, 0),
    'LiveFragmentWindow': (300, 1),
    'LiveFragmentWindowRepair': (300, 1),
    'LiveFragmentWindowEnd': (300, 1),
    'LiveFragmentWindowEndRepair': (300, 1),
    'LiveFragmentAbortReuse': (120, 2),
    'LiveFragmentExpiryReuse': (120, 1),
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def run(root, mode):
    launcher = ROOT / 'bin/miot'
    with (root / 'launch.txt').open('w') as stream:
        command = subprocess.check_output([launcher, '--' + mode, '-h'], cwd=ROOT / 'examples/schc',
                                          env=dict(os.environ, TOOL='echo'), text=True, timeout=30)
        require(' -l ' in command, 'launcher did not report library arguments')
        stream.write(command)
        lib = ROOT / ('src/libMIoT_dbg.so' if mode == 'debug' else 'src/libMIoT.so')
        print(hashlib.sha256(lib.read_bytes()).hexdigest(), lib, file=stream)
    for case in CASES:
        target = root / case
        target.mkdir()
        with (target / 'log').open('w') as stream:
            subprocess.run([launcher, '--' + mode, '-u', 'Cmdenv', '-f', 'omnetpp.ini', '-c', case,
                            '-r', '0', '--cmdenv-express-mode=false', '--cmdenv-log-prefix=' + PREFIX,
                            '--result-dir=' + str(target)], cwd=ROOT / 'examples/schc',
                           stdout=stream, stderr=subprocess.STDOUT, check=True, timeout=240)


def check(root, case, stop, deliveries):
    path = root / case
    log = (path / 'log').read_text()
    require('Version: 6.5.0,' in log, 'unexpected simulator version')
    require(f'Simulation time limit reached -- at t={stop}s,' in log, 'wrong termination')
    require(log.rstrip().endswith('End.') and 'undisposed object:' not in log, 'unclean run')
    runid, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    require(runid.startswith(case + '-0-'), 'wrong run identity')
    scalar, = path.glob('*.sca')
    lines = scalar.read_text().splitlines()
    require('run ' + runid in lines, 'scalar run identity differs')
    for key, value in [('configname', case), ('network', 'miot.examples.schc.LiveSchcNetwork'),
                       ('runnumber', '0'), ('seedset', '0'), ('inifile', 'omnetpp.ini')]:
        require([line for line in lines if line.startswith(f'attr {key} ')] == [f'attr {key} {value}'], key)
    matches = []
    for line in lines:
        if line.startswith('scalar LiveSchcNetwork.destination.app[0] '):
            _, _, name, value = shlex.split(line)
            if name == 'verifiedDatagrams': matches.append(int(value))
    require(matches == [deliveries], f'UDP deliveries {matches}, expected {deliveries}')
    fragments = re.findall(r'time=([0-9.]+) module=LiveSchcNetwork\.device\[0\]\.sensor: SCHC uplink kind=(\d+) window=(\d+) fcn=(\d+) bytes=([0-9a-f]+)', log)
    require(fragments, 'no SCHC fragments observed')
    frames = re.findall(r'time=(\S+) module=LiveSchcNetwork\.device\[0\]\.mac: Access band=.* wire=([0-9a-f]+)$', log, re.M)
    require(len(frames) == len(fragments), 'sensor and MAC frame counts differ')
    for index, ((_, data), fragment) in enumerate(zip(frames, fragments)):
        wire = bytes.fromhex(data)
        # Fixed ABP device, no MAC options. Exclude the four-byte integrity marker.
        require(wire[0] == 0x40 and wire[5] & 15 == 0 and int.from_bytes(wire[6:8], 'little') == index
                and wire[8] == 20 and wire[9:-4].hex() == fragment[4], f'unexpected MAC frame {index}')
    if case == 'LiveFragment':
        # Independent literal input and standard-library CRC oracle; the wire
        # does not carry the inner RuleID a second time outside these bytes.
        full = bytes.fromhex('1e682d' + ''.join(f'{i:02x}' for i in range(50)))
        expected = ['3e' + full[:50].hex(), '3f' + f'{binascii.crc32(full):08x}' + full[50:].hex()]
        require([entry[4] for entry in fragments] == expected, f'fragment bytes differ: {fragments}')
        times = [Decimal(entry[0]) for entry in fragments]
        # Enqueue time precedes duty deferral; use the MAC access trace below
        # for actual on-air transmission time.
        access = re.findall(r'time=([0-9.]+) module=LiveSchcNetwork\.device\[0\]\.mac: Access band=.* wire=', log)
        require(len(access) == 2, f'expected two MAC transmissions, got {len(access)}')
        require(re.findall(r'Validated up=(\d+) attempt=1 copies=(\d+)', log) == [('0', '2'), ('1', '2')],
                'two gateway copies were not validated for each uplink')
        require(Decimal(access[0]) == Decimal('1.0000084') and Decimal(access[1]) - Decimal(access[0]) >= Decimal('279.3472'),
                f'unexpected duty times: {access}, enqueue times {times}')
    if case in ('LiveFragmentRepair', 'LiveFragmentWindowRepair', 'LiveFragmentWindowEndRepair'):
        report = re.search(r'event=(\d+) time=([0-9.]+) module=LiveSchcNetwork\.server\.networkServer: Validated up=1 attempt=1 copies=2\b', log)
        fault = re.search(r'event=(\d+) time=([0-9.]+) module=LiveSchcNetwork\.server\.sink: SCHC fault dropped regular fragment window=0 fcn=57', log)
        require(report and fault and int(report[1]) < int(fault[1]) and report[2] == fault[2],
                'two gateway copies were not deduplicated before dropping the selected fragment')
        bitmap = re.findall(r'SCHC ACK window=0 bitmap=([01]{63})\b', log)
        expected = '1111100000' + ('1' * (53 if case != 'LiveFragmentRepair' else 6))
        if case == 'LiveFragmentRepair': expected += '0' * 46 + '1'
        require(bitmap and bitmap[0] == expected, f'wrong first missing-tile bitmap: {bitmap}')
        require('SCHC repair tiles=5' in log, 'missing five-tile repair')
        dropped = bytes.fromhex(fragments[1][4])
        repair = [bytes([57-i]) + dropped[1+10*i:11+10*i] for i in range(5)]
        wires = [bytes.fromhex(f[4]) for f in fragments]
        request = b'\x40' if case == 'LiveFragmentWindowEndRepair' else b'\x00'
        require(any(wires[i:i+6] == repair + [request] for i in range(len(wires)-5)),
                'repair does not retransmit the five missing tiles and an empty ACK request')
    if case in ('LiveFragmentWindow', 'LiveFragmentWindowRepair', 'LiveFragmentWindowEnd', 'LiveFragmentWindowEndRepair'):
        require(any(int(f[2]) == 1 for f in fragments), 'second window absent')
        require(any(int(f[1]) == 0 and int(f[3]) == 0 and len(bytes.fromhex(f[4])) > 1
                    for f in fragments), 'data-bearing All-0 absent')
        if case in ('LiveFragmentWindow', 'LiveFragmentWindowRepair'):
            require(0 < log.find('SCHC ACK window=0') < log.index('SCHC uplink kind=0 window=1'),
                    'expected feedback before advancing to window 1')
        elif case == 'LiveFragmentWindowEnd':
            require('SCHC ACK window=0' not in log, 'unexpected first-window feedback')
    if case in ('LiveFragmentLostAck', 'LiveFragmentTimerInsideWindow', 'LiveFragmentAbort', 'LiveFragmentAbortReuse'):
        expected = 1 if case in ('LiveFragmentLostAck', 'LiveFragmentTimerInsideWindow') else 8
        require(log.count('SCHC fault dropped final ACK') == expected, 'wrong dropped ACK count')
        require(sum(int(f[1]) in (1, 2) for f in fragments) >= 2, 'no ACK retry')
    if case in ('LiveFragmentTimerInsideWindow', 'LiveFragmentAbort', 'LiveFragmentAbortReuse'):
        attempts = 2 if case == 'LiveFragmentTimerInsideWindow' else 8
        transfer = fragments[:attempts + 1]
        require([int(f[1]) for f in transfer] == [0] + [1] * attempts, 'unexpected fragment order')
        for fragment in transfer[1:]:
            data = bytes.fromhex(fragment[4])
            require(len(data) >= 5 and data[0] == 0x3f and int(fragment[3]) == 63,
                    'expected window-zero All-1 with RCS')
    if case == 'LiveFragmentTimerInsideWindow':
        starts = [Decimal(t) for t, _ in frames[1:]]
        deferred = re.findall(r'time=(\S+) module=LiveSchcNetwork\.device\[0\]\.sensor: SCHC timeout deferred', log)
        require([Decimal(t) for t in deferred] == [t + Decimal('0.2') for t in starts], 'timer expiry')
        require(log.count('SCHC transfer complete window=0') == 1 and len(fragments) == 3, 'deferred retry outcome')
        require(sum(int(f[1]) == 1 for f in fragments) == 2, 'successful late ACK did not cancel retry')
    if case in ('LiveFragmentAbort', 'LiveFragmentAbortReuse'):
        require('SCHC Sender-Abort after attempts=8' in log, 'missing eight-attempt abort')
        abort_index = next((i for i, f in enumerate(fragments) if int(f[1]) == 3), -1)
        require(abort_index == 9 and [int(f[1]) for f in fragments[:abort_index]] == [0] + [1] * 8,
                'expected eight All-1 transmissions followed by Sender-Abort')
    if case in ('LiveFragmentBadRcs', 'LiveFragmentAbort', 'LiveFragmentAbortReuse'):
        require([f[4] for f in fragments if f[1] == '3'] == ['ff']
                and log.count('SCHC receiver observed Sender-Abort') == 1, 'missing sender abort on wire or at sink')
    if case == 'LiveFragmentBadRcs':
        require('SCHC fault corrupted RCS' in log and 'SCHC transfer complete' not in log,
                'RCS fault did not prevent success')
    if case in ('LiveFragmentExpiry', 'LiveFragmentExpiryReuse'):
        require('SCHC inactivity expired' in log and 'complete=0 abort=1 bytes=ffff' in log,
                'no receiver abort after inactivity')
    require(log.count('Verified live UDP delivery=') == deliveries, 'delivery trace disagrees with scalar')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--verify-results', type=Path)
    args = parser.parse_args()
    output = args.verify_results
    if output is None:
        (ROOT / 'out').mkdir(exist_ok=True)
        output = Path(tempfile.mkdtemp(prefix='schc-uplink-', dir=ROOT / 'out'))
        print(output, flush=True)
        run(output, args.mode)
    for case, (stop, deliveries) in CASES.items():
        try:
            check(output, case, stop, deliveries)
        except (ValueError, KeyError) as error:
            raise SystemExit(f'{case}: {error}') from error
        print('PASS', case, flush=True)


if __name__ == '__main__':
    main()
