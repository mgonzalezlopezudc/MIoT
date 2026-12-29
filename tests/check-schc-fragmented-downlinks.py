# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check Class A ACK-Always exchanges over the simulated radio and live UDP sockets."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import runpy
import subprocess
import tempfile
import zlib

# Reuse the Class A suite's run identity, scalar and timestamped trace checks.
echo = runpy.run_path(str(Path(__file__).with_name('check-schc-downlinks.py')))
ROOT, Result, expect, ordered = (echo[key] for key in ('ROOT', 'Result', 'expect', 'ordered'))
MAC, SENSOR = r'device\[0\].mac', r'device\[0\].sensor'
SERVER, SINK = 'server.networkServer', 'server.sink'
SAMPLE = bytes(range(49)).hex()
PACKET = '1e406860' + SAMPLE
IP = ('600000000039114020010db800010000000000000000000220010db8000100000000000000000001'
      'f0b1f0b000396860' + SAMPLE)
# The first 406 of 424 bits fit beside W and FCN. All-1 carries the
# remaining 18 bits and four pad bits. Zero-extend those four for CRC32.
FIRST = (int(PACKET, 16) >> 18).to_bytes(51, 'big').hex()
CRC = zlib.crc32(bytes.fromhex(PACKET + '00'))


def final(corrupt=False):
    return ((3 << 54) | ((CRC ^ (int(corrupt) << 31)) << 22)
            | ((int(PACKET, 16) & 0x3ffff) << 4)).to_bytes(7, 'big').hex()


CASES = {
    'LiveDownlink': 500, 'LiveDownlinkRetry': 1000, 'LiveDownlinkAbort': 1500,
    'LiveDownlinkBadRcs': 700, 'LiveDownlinkLostFinal': 15000, 'LiveDownlinkReuse': 1600,
}


def check(path, name, stop):
    result = Result(path, name, stop)
    scalar_file, = path.glob('*.sca')
    settings = scalar_file.read_text()

    def parameter(module, key):
        value, = re.findall(rf'^par LiveSchcNetwork\.{re.escape(module)} {key} (\S+)$', settings, re.M)
        return value

    for module in (SINK, 'device[0].sensor'):
        expect('fragmentation enabled', parameter(module, 'fragmentDownlink'), 'true')
        expect('gateway inactivity', parameter(module, 'gatewayInactivity'), '129600s')
    expect('opportunity factor', parameter('device[0].sensor', 'opportunityFactor'), '2')
    retry, abort = name == 'LiveDownlinkRetry', name == 'LiveDownlinkAbort'
    corrupt, lost = name == 'LiveDownlinkBadRcs', name == 'LiveDownlinkLostFinal'
    cycles = 2 if name == 'LiveDownlinkReuse' else 1
    dropped = 8 if abort else 2 if retry else 0
    deliveries = 0 if abort or corrupt else cycles
    expect('regular loss setting', parameter(SINK, 'dropRegularAcks'), str(dropped))
    expect('final loss setting', parameter(SINK, 'dropFinalDownlinkAcks'), str(int(lost)))
    expect('RCS fault', parameter(SINK, 'corruptDownlinkRcs'), str(corrupt).lower())
    expect('duty fraction', result.param('device[0].mac', 'bandDuty'), '0.01')
    expect('data rate', result.param('device[0].mac', 'dataRate'), '0')
    expect('native responses', result.param(SERVER, 'replyCount'), '0')
    # Each tuple identifies the uplink that opens the corresponding RX1.
    up = ['1e6860' + SAMPLE] + ['1520'] * min(8, dropped + 1)
    down = [(0, FIRST)]
    if abort:
        up.append('15ffff')
    else:
        down.append((len(up) - 1, final(corrupt)))
        if corrupt:
            down.append((len(up), 'c0'))
            up.extend(['15a0', '15ffff'])
        else:
            up.append('15c0')
    if lost:
        up.extend([''] * 16)
        down.append((len(up) - 1, '80'))
        up.append('15c0')
    if cycles == 2:
        down += [(n + len(up), wire) for n, wire in down]
        up *= 2

    def counters(items, header):
        return [header + i.to_bytes(2, 'little').hex() + payload for i, payload in enumerate(items)]

    uplinks = result.trace(MAC, r'Access band=\d+ bandFree=(\S+) aggregateFree=\S+ backoffFree=\S+ wire=(\w+)')
    expected = counters(up, '40ad1b012680')
    expect('unconfirmed device frames before MIC', [x[-1][:-8] for x in uplinks], expected)
    reports = result.trace(SERVER, r'Report id=0 end=(\S+) arrival=\S+ wire=(\w+)')
    expect('gateway A reports', [x[-1] for x in reports], [x[-1] for x in uplinks])
    tx = result.trace(r'gateway[AB].forwarder', r'Gateway TX id=\d+ localStart=\S+ wire=(\w+)')
    expect('gateway frames before MIC', [x[-1][:-8] for x in tx],
           counters(['15' + wire for _, wire in down], '60ad1b012600'))
    reservations = result.trace(SERVER, r'Application downlink address=637606829 session=1 uplink=(\d+) downlink=(\d+)')
    expect('reserved counter pairs', [(int(u), int(d)) for _, u, d in reservations],
           [(u, d) for d, (u, _) in enumerate(down)])
    rx = result.trace(MAC, r'Downlink counter=(\d+) RX(\d) ack=(\d) end=\S+')
    expect('RX1 with MAC ACK clear', [x[1:] for x in rx], [(str(i), '1', '0') for i in range(len(down))])
    for i, (n, _) in enumerate(down):
        expect('RX1 target', tx[i][0], Decimal(reports[n][1]) + 1)
        ordered('uplink, reservation, gateway, MAC', uplinks[n][0], reservations[i][0], tx[i][0], rx[i][0])
    result.count('device[0].mac', 'emptyWindows', 2 * (len(up) - len(down)))
    for module in (SERVER, 'device[0].mac'):
        result.count(module, 'nextUp', len(up))
        result.count(module, 'nextDown', len(down))
    for module, pattern, wanted in (
        (SINK, r'SCHC gateway received port=21 bytes=(\w+)', [x[2:] for x in up if x.startswith('15')]),
        (SENSOR, r'SCHC device received port=21 bytes=(\w+)', [x for _, x in down]),
        (SINK, r'Live IPv6 downlink input=(\w+) address=637606829', [IP] * cycles),
        (SENSOR, r'Live IPv6 downlink output=(\w+)', [IP] * deliveries),
        (SINK, r'SCHC gateway discarded ACK final=(\d)', ['0'] * dropped + ['1'] * lost),
    ):
        expect(pattern, [x[1] for x in result.trace(module, pattern)], wanted)
    completions = result.trace(SINK, 'SCHC downlink complete')
    expect('gateway completion', len(completions), deliveries)
    if completions:
        ordered('last positive ACK, gateway completion', uplinks[-1][0], completions[-1][0])
    for endpoint, count in (('destination.app[0]', cycles), ('source.app[0]', deliveries)):
        result.count(endpoint, 'verifiedDatagrams', count)
        verified = result.trace(re.escape(endpoint), r'Verified live UDP delivery=(\w+)')
        expect(endpoint, [x[1] for x in verified], [SAMPLE] * count)
        if endpoint.startswith('source'):
            for i, (at, _) in enumerate(verified):
                ordered('All-1 reception, delivery and final ACK',
                        rx[2 * i + 1][0], at, uplinks[down[2 * i + 1][0] + 1][0])
    if retry or abort:
        windows = result.trace(MAC, r'RX2 ready=\S+ latest=\S+ deadline=(\S+) hz=\d+ dr=0')
        repeats = result.trace(SENSOR, r'SCHC downlink ACK attempt=(\d+) bytes=20')
        expect('regular ACK numbers', [int(x[1]) for x in repeats], list(range(1, min(8, dropped + 1) + 1)))
        decisions = repeats[1:] + result.trace(SENSOR, 'SCHC downlink Receiver-Abort attempts=8')
        expect('retry or abort at RX2 deadline', [x[0] for x in decisions],
               [Decimal(x[1]) for x in windows[:dropped]])
        for i in range(1, dropped + 1):
            ordered('ACK, RX2, decision, next uplink',
                    uplinks[i][0], windows[i - 1][0], decisions[i - 1][0], uplinks[i + 1][0])
            expect('next uplink at duty release', uplinks[i + 1][0], Decimal(uplinks[i][1]))
    if lost:
        expect('empty frame spacing', [x[0] for x in uplinks[3:19]],
               [rx[1][0] + 900 * i for i in range(1, 17)])
        submits = result.trace(SINK, r'SCHC gateway submitted port=21 address=637606829 session=1 bytes=(\w+)')
        expect('gateway submissions', [x[1] for x in submits], [FIRST, final(), '80'])
        expect('ACK request four hours after All-1 submission', submits[2][0] - submits[1][0], 14400)
        ordered('ACK request, empty opportunity, reception, repeat', submits[2][0], uplinks[18][0], rx[2][0], uplinks[19][0])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--verify-results', type=Path)
    args = parser.parse_args()
    output = args.verify_results
    if output is None:
        (ROOT / 'out').mkdir(exist_ok=True)
        output = Path(tempfile.mkdtemp(prefix=f'schc-down-fragments-{args.mode}-', dir=ROOT / 'out'))
        print(output, flush=True)
        for config in CASES:
            target = output / config
            target.mkdir()
            with (target / 'log').open('w') as stream:
                subprocess.run([ROOT / 'bin/miot', '--' + args.mode, '-u', 'Cmdenv', '-f', 'omnetpp.ini',
                                '-c', config, '-r', '0', '--cmdenv-express-mode=false',
                                '--cmdenv-log-prefix=' + echo['PREFIX'], '--result-dir=' + str(target)],
                               cwd=ROOT / 'examples/schc', stdout=stream, stderr=subprocess.STDOUT,
                               check=True, timeout=240)
    for config, stop in CASES.items():
        check(output / config, config, stop)
        print('PASS', config, flush=True)


if __name__ == '__main__':
    main()
