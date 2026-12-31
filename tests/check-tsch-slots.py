# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare periodic and sparse TSCH operation at the same cell boundary."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def trace(mode, start, skip):
    with tempfile.TemporaryDirectory(dir=ROOT / 'out', prefix='tsch-slots-') as directory:
        log = subprocess.check_output([
            ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-c', 'Pair', '-r', '0',
            '--result-dir=' + directory, '--sim-time-limit=4s',
            '--*.node[*].wlan[0].mac.tschSlotframes=[{handle: 0, length: 101}]',
            '--*.node[*].wlan[0].bridge.maxLowerDeliveryLifetime=3s',
            '--*.node[*].wlan[0].mac.tschSkipEmptySlots=' + skip,
            f'--*.node[0].app[0].startTime={start}s',
            '--*.node[0].app[0].stopTime=1.1s', '--*.node[0].app[0].sendInterval=2s',
        ], cwd=ROOT / 'examples/wireless/tsch', text=True, stderr=subprocess.STDOUT)
        scalar, = Path(directory).glob('*.sca')
        vector, = Path(directory).glob('*.vec')
        records = scalar.read_text().splitlines()
        samples = vector.read_text().splitlines()
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    events, = re.findall(r'Simulation time limit reached -- at t=4s, event #(\d+)', log)
    for line in (f'run {run_id}', 'attr configname Pair', 'attr runnumber 0', 'attr seedset 0'):
        if records.count(line) != 1 or samples.count(line) != 1:
            raise RuntimeError(f'Missing or repeated {line}')
    for node in range(2):
        mac = f'LowpanNetwork.node[{node}].wlan[0].mac'
        for line in (f'par {mac} tschSkipEmptySlots {skip}',
                     f'par {mac} tschSlotframes "[{{handle: 0, length: 101}}]"',
                     f'par LowpanNetwork.node[{node}].wlan[0].radio sendRawBytes false'):
            if records.count(line) != 1:
                raise RuntimeError(f'Missing or repeated {line}')

    def packet_time(node, signal):
        suffix = f' LowpanNetwork.node[{node}].app[0] {signal}:vector(packetBytes) ETV'
        key, = [line.split()[1] for line in samples if line.startswith('vector ') and line.endswith(suffix)]
        sample, = [line.split() for line in samples if line.startswith(key + '\t')]
        if int(sample[3]) != 16:
            raise RuntimeError(f'Unexpected packet size in {sample}')
        return Decimal(sample[2])

    if packet_time(0, 'packetSent') != start:
        raise RuntimeError(f'Expected application send at {start}')
    counters = [line for line in records if line.startswith('scalar ') and '.mac "TSCH ' in line]
    for node, counter in ((0, 'DATA attempts'), (1, 'ACK sent')):
        if counters.count(f'scalar LowpanNetwork.node[{node}].wlan[0].mac "TSCH {counter}" 1') != 1:
            raise RuntimeError(f'Expected one {counter} event at node {node}')
    return int(events), counters, packet_time(1, 'packetReceived')


def check(mode):
    # With offset 1 and 101 slots, cells start at 1.02 and 2.03 seconds.
    # The exact delivery times below are local Pair regression values.
    for offset in (-1, 0, 1):
        start = Decimal('1.02') + Decimal(offset).scaleb(-12)
        periodic, reference, arrival = trace(mode, start, 'false')
        sparse, counters, actual = trace(mode, start, 'true')
        expected = Decimal('1.025904003336') if offset < 0 else Decimal('2.035904003336')
        if sparse >= periodic or counters != reference or arrival != expected or actual != expected:
            raise RuntimeError(f'Send at {start} s, expected arrival {expected}, got {arrival} and {actual}, '
                               f'events {periodic} and {sparse}, counters {reference} and {counters}')
    print('PASS TSCH cell boundary', mode)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], required=True)
    check(parser.parse_args().mode)
