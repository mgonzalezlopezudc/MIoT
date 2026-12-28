# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check the ten live SCHC Class A echo scenarios at seed zero."""
import argparse
from dataclasses import dataclass
from decimal import Decimal
import hashlib
import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
NETWORK = 'LiveSchcNetwork'
SERVER = 'server.networkServer'
SINK = 'server.sink'
DESTINATION = 'destination.app[0]'
SOURCES = ('source.app[0]', 'source2.app[0]')
MACS = ('device[0].mac', 'device[1].mac')
DEVADDR = 0x26011BAD
SAMPLE = '000102030405060708090a0b'
PREFIX = '[%l] event=%e time=%t module=%M: '
TICK = Decimal('0.000000000001')


@dataclass(frozen=True)
class Case:
    stop: int
    echo_delay: str
    # (device index, uplink counter, chosen receive window)
    downlinks: tuple = ()
    uplinks: tuple = (1,)
    lifetime: int = 30
    boundary: tuple = ()


CASES = {
    'LiveEcho': Case(8, '0', ((0, 0, 1),)),
    'LiveEchoRx2': Case(8, '1', ((0, 0, 2),)),
    'LiveEchoMiss': Case(8, '3', lifetime=1),
    'LiveEchoDeferred': Case(18, '3', ((0, 1, 1),), (2,)),
    'LiveEchoTwoDevices': Case(16, '0', ((0, 0, 1), (1, 0, 1)), (1, 1)),
    'LiveEchoSessionReplacement': Case(30, '3', uplinks=(1, 1)),
    'LiveEchoRx1Deadline': Case(10, '0.944988', ((0, 0, 1),), boundary=(1, 0)),
    'LiveEchoRx1Late': Case(10, '0.944988000001', ((0, 0, 2),), boundary=(1, 1)),
    'LiveEchoRx2Deadline': Case(10, '1.944988', ((0, 0, 2),), boundary=(2, 0)),
    'LiveEchoRx2Late': Case(10, '1.944988000001', boundary=(2, 1)),
}


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def ordered(label, *times):
    if any(first >= second for first, second in zip(times, times[1:])):
        raise ValueError(f'{label}: expected strictly increasing times, observed {times!r}')


class Result:
    def __init__(self, path, config, stop):
        self.log = (path / 'log').read_text()
        scalar_file, = path.glob('*.sca')
        lines = scalar_file.read_text().splitlines()
        expect('scalar version', lines[0], 'version 3')
        expect('OMNeT++ version', re.findall(r'^Version: ([^,]+),', self.log, re.M), ['6.5.0'])
        run_ids = re.findall(r'^Assigned runID=(\S+)$', self.log, re.M)
        expect('scalar run identity', [line[4:] for line in lines if line.startswith('run ')], run_ids)
        run_id, = run_ids
        expect('run ID prefix', run_id.startswith(f'{config}-0-'), True)
        expect('termination', re.findall(r'Simulation time limit reached -- at t=(\S+),', self.log),
               [f'{stop}s'])
        expect('finish', self.log.count('Calling finish() at end of Run #0...'), 1)
        expect('clean exit', self.log.rstrip().endswith('End.'), True)
        expect('undisposed objects', self.log.count('undisposed object:'), 0)

        self.settings = {}
        self.values = {'par': {}, 'scalar': {}}
        metadata = {}
        in_header = True
        modules = {f'{NETWORK}.{module}' for module in
                   (SERVER, DESTINATION, *SOURCES, *MACS, 'server.pppg$o[0].channel', 'gatewayA.forwarder')}
        for line in lines[2:]:
            if line.startswith(('par ', 'scalar ')):
                in_header = False
                kind, module, remainder = line.split(maxsplit=2)
                if module not in modules:
                    continue
                name, value = shlex.split(remainder)
                key = (module, name)
                if key in self.values[kind]:
                    raise ValueError(f'duplicate {kind} {module} {name}')
                self.values[kind][key] = value
            elif line.startswith('config '):
                _, key, value = shlex.split(line)
                # The result lists matching INI entries in precedence order.
                self.settings.setdefault(key, value)
            elif line.startswith('attr ') and in_header:
                _, key, value = shlex.split(line)
                if key in metadata:
                    raise ValueError(f'duplicate run attribute {key}')
                metadata[key] = value
        for key, value in {'configname': config, 'network': f'miot.examples.schc.{NETWORK}',
                           'inifile': 'omnetpp.ini', 'runnumber': '0', 'repetition': '0',
                           'seedset': '0'}.items():
            expect(key, metadata.get(key), value)
        expect('effective time limit', self.settings.get('sim-time-limit'), f'{stop}s')
        expect('warmup', self.settings.get('warmup-period', '0s'), '0s')
        expect('simulation resolution', self.settings.get('simtime-resolution'), 'ps')

    def param(self, module, name):
        return self.values['par'][f'{NETWORK}.{module}', name]

    def count(self, module, name, expected):
        value = self.values['scalar'][f'{NETWORK}.{module}', name]
        expect(f'{module} {name}', Decimal(value), expected)

    def trace(self, module, message):
        pattern = rf'^\[INFO\] event=\d+ time=(\d+(?:\.\d+)?) module={re.escape(NETWORK)}\.{module}: {message}$'
        return [(Decimal(match[1]), *match.groups()[1:]) for match in re.finditer(pattern, self.log, re.M)]


def echo_datagrams(two_devices):
    sample = '000102' if two_devices else SAMPLE
    length = '000b' if two_devices else '0014'
    checksums = ('c0fd', 'c0fb') if two_devices else ('a4c8',)
    prefix = '20010db800010000000000000000000'
    return [
        f'60000000{length}1140{prefix}2{prefix}{peer}f0b1f0b0{length}{checksum}{sample}'
        for peer, checksum in zip((1, 3), checksums)
    ]


def check_deadline(result, case, reply_at, application):
    window, ticks = case.boundary
    expect('gateway B budget', result.param(SERVER, 'dutyB'), '0')
    expect('gateway A budget', result.param(SERVER, 'dutyA'), '1')
    report, = result.trace(SERVER, r'Report id=0 end=(\S+) arrival=\S+ wire=[0-9a-f]+')
    uplink_end = Decimal(report[1])
    channel = 'server.pppg$o[0].channel'
    preparation = Decimal(result.param('gatewayA.forwarder', 'preparation').removesuffix('s'))
    propagation = Decimal(result.param(channel, 'delay').removesuffix('s'))
    link_rate = Decimal(result.param(channel, 'datarate').removesuffix('bps'))
    # The 28 radio bytes contain the 15-byte SCHC residue, FPort and 12-byte MAC framing.
    frame_bytes = 28
    # The backhaul command adds 20 envelope, 7 PPP, 20 IPv4 and 8 UDP bytes.
    serialization = Decimal(8 * (frame_bytes + 55)) / link_rate
    transmit_window = case.downlinks[0][2] if case.downlinks else window
    for candidate_window in range(window, transmit_window + 1):
        target = uplink_end + candidate_window
        deadline = target - preparation - propagation - serialization
        if candidate_window == window:
            expect('echo arrival relative to deadline', reply_at, deadline + TICK * ticks)
        candidate, = result.trace(
            SERVER, rf'RX{candidate_window} gateway=0 deadline=(\S+) decision=(\S+) target=(\S+)')
        expect(f'gateway A RX{candidate_window} candidate', tuple(map(Decimal, candidate)),
               (reply_at, deadline, reply_at, target))
    transmit_target = uplink_end + transmit_window
    for tx_at, gateway, gateway_id, local_start, wire in application:
        expect('boundary frame size', len(wire) // 2, frame_bytes)
        expect('gateway A transmission at selected window target',
               (tx_at, gateway, gateway_id, Decimal(local_start)),
               (transmit_target, 'gatewayA.forwarder', '0', transmit_target))


def check_case(result, config, case):
    replacement = config == 'LiveEchoSessionReplacement'
    devices = len(case.uplinks)
    addresses = (DEVADDR, DEVADDR if replacement else DEVADDR + 1)[:devices]
    sample = SAMPLE if devices == 1 else '000102'
    datagrams = echo_datagrams(devices == 2)
    expect('application return enabled', result.param(SERVER, 'applicationDownlink'), 'true')
    expect('canned replies disabled', result.param(SERVER, 'replyCount'), '0')
    # OMNeT++ writes time parameters as floating point values in scalar files.
    echo_delay = Decimal(result.param(DESTINATION, 'echoDelay').removesuffix('s')).quantize(TICK)
    expect('application echo delay', echo_delay, Decimal(case.echo_delay))
    expect('queue lifetime', result.param(SERVER, 'applicationQueueLifetime'), f'{case.lifetime}s')

    replies = result.trace(SINK, r'Live IPv6 downlink input=([0-9a-f]+) address=(\d+)')
    inputs = [(datagrams[index], str(addresses[index])) for index, count in enumerate(case.uplinks)
              for _ in range(count)]
    expect('return submissions by IPv6 and radio address', [row[1:] for row in replies], inputs)
    deliveries = result.trace(DESTINATION.replace('[0]', r'\[0\]'), r'Verified live UDP delivery=(\S+)')
    expect('verified uplink payloads', [row[1] for row in deliveries], [sample] * sum(case.uplinks))
    result.count(DESTINATION, 'verifiedDatagrams', sum(case.uplinks))
    for (delivered_at, _), (reply_at, *_rest) in zip(deliveries, replies):
        ordered('endpoint delivery, application delay and echo arrival',
                delivered_at + echo_delay, reply_at)

    reservations = result.trace(SERVER, r'Application downlink address=(\d+) session=(\d+) uplink=(\d+) downlink=(\d+)')
    expect('reservation address, session and counters', [tuple(map(int, row[1:])) for row in reservations],
           [(addresses[index], index + 1, uplink, 0) for index, uplink, _ in case.downlinks])
    radio = result.trace(r'(gateway[AB]\.forwarder)', r'Gateway TX id=(\d+) localStart=(\S+) wire=([0-9a-f]+)')
    application = [tx for tx in radio if tx[-1].startswith('60')]
    if len(radio) != len(application) + replacement:
        raise ValueError(f'unexpected gateway transmissions {radio!r}')
    if replacement:
        expect('one join accept transmission', [wire[:2] for *_, wire in radio], ['20'])

    expected_wires = []
    for index, _, _ in case.downlinks:
        # Downlink header has no FOpts and starts at counter zero. Check all bytes up to the MIC.
        residue = ('1e40a4c8' + SAMPLE) if devices == 1 else ('1e40c0fd000102' if index == 0 else '16' + datagrams[1])
        address = addresses[index].to_bytes(4, 'little').hex()
        expected_wires.append(f'60{address}000000{residue}')
    expect('gateway application frame bytes', [wire[:-8] for *_, wire in application], expected_wires)

    expired = config == 'LiveEchoMiss'
    for name, value in {'applicationScheduled': len(case.downlinks), 'applicationExpired': int(expired),
                        'applicationDropped': int(replacement), 'scheduled': len(radio),
                        'confirmedSessions': int(replacement), 'nextUp': case.uplinks[0],
                        'nextDown': sum(index == 0 for index, _, _ in case.downlinks)}.items():
        result.count(SERVER, name, value)
    expiry = result.trace(SERVER, r'Application expired address=(\d+) at=(\S+)')
    expires_at = replies[0][0] + case.lifetime
    expect('expiry trace', [(time, int(address), Decimal(reported)) for time, address, reported in expiry],
           [(expires_at, DEVADDR, expires_at)] if expired else [])

    sent = []
    accepted = []
    for index, count in enumerate(case.uplinks):
        mac, source = MACS[index], SOURCES[index]
        # Check both sources use the same ports in the two-device cases.
        expect(f'{source} ports', (result.param(source, 'localPort'), result.param(source, 'peerPort')),
               ('61616', '61617'))
        expect(f'{mac} address', result.param(mac, 'address'), str(addresses[index]))
        mac_pattern, source_pattern = re.escape(mac), re.escape(source)
        uplinks = result.trace(mac_pattern, r'Uplink counter=(\d+) attempt=(\d+) ack=(\d+) options=\S*')
        expect(f'{mac} uplink counters and attempts', [row[1:] for row in uplinks],
               [(str(up), '1', '0') for up in range(count)])
        sent.extend(row[0] for row in uplinks)
        downlinks = result.trace(mac_pattern, r'Downlink counter=(\d+) RX([12]) ack=(\d+) end=\S+')
        windows = [window for device, _, window in case.downlinks if device == index]
        expect(f'{mac} accepted downlinks', [row[1:] for row in downlinks],
               [('0', str(window), '0') for window in windows])
        accepts = len(windows)
        for name, value in {'attempts': count, 'nextUp': count, 'nextDown': accepts, 'accepted': accepts,
                            'emptyWindows': 2 * (count - accepts) + windows.count(2),
                            'joins': int(replacement and index == 1)}.items():
            result.count(mac, name, value)
        echoed = result.trace(source_pattern, r'Verified live UDP delivery=(\S+)')
        expect(f'{source} delivered reply payload', [row[1] for row in echoed], [sample] * accepts)
        result.count(source, 'verifiedDatagrams', accepts)
        accepted.extend((entry[0], echo[0]) for entry, echo in zip(downlinks, echoed))

    for (reserved_at, *_), (tx_at, *_wire), (accepted_at, echoed_at) in zip(reservations, application, accepted):
        ordered('reservation, radio transmission, device reception and socket delivery',
                reserved_at, tx_at, accepted_at, echoed_at)
    if config == 'LiveEchoDeferred':
        ordered('original echo, next uplink, reservation, next echo',
                replies[0][0], sent[1], reservations[0][0], replies[1][0])
    elif replacement:
        (installed_at,), = result.trace(re.escape(MACS[1]), r'Session installed joinNonce=0 time=\S+')
        (replaced_at, address, generation, discarded), = result.trace(
            SERVER, r'Session replacement address=(\d+) generation=(\d+) discarded=(\d+)')
        expect('replacement generation and discarded replies', (address, generation, discarded),
               (str(DEVADDR), '2', '1'))
        ordered('old echo, OTAA install, server session replacement, new echo',
                replies[0][0], installed_at, replaced_at, replies[1][0])
    if case.boundary:
        check_deadline(result, case, replies[0][0], application)


def run(output, mode):
    launcher = ROOT / 'bin/miot'
    with (output / 'launch.txt').open('w') as stream:
        # The launcher selects and checks INET 4.8.0. Capture its resolved executable
        # and library arguments in addition to the simulator build banner in each log.
        print(f'MIoT {mode}, INET 4.8.0', file=stream, flush=True)
        command = subprocess.check_output([launcher, '--' + mode, '-h'], cwd=ROOT / 'examples/schc',
                                          env=dict(os.environ, TOOL='echo'), text=True, timeout=30)
        if ' -l ' not in command:
            raise ValueError(f'launcher did not report library arguments: {command.strip()}')
        stream.write(command)
        suffix = '_dbg' if mode == 'debug' else ''
        library = ROOT / f'src/libMIoT{suffix}.so'
        print(f'{hashlib.sha256(library.read_bytes()).hexdigest()}  {library}', file=stream)
    for config in CASES:
        target = output / config
        target.mkdir()
        with (target / 'log').open('w') as stream:
            subprocess.run([launcher, '--' + mode, '-u', 'Cmdenv', '-f', 'omnetpp.ini',
                            '-c', config, '-r', '0', '--cmdenv-express-mode=false',
                            '--cmdenv-log-prefix=' + PREFIX, '--result-dir=' + str(target)],
                           cwd=ROOT / 'examples/schc', stdout=stream, stderr=subprocess.STDOUT,
                           check=True, timeout=240)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--verify-results', type=Path, help='check an existing directory of ten runs')
    args = parser.parse_args()
    output = args.verify_results
    if output is None:
        (ROOT / 'out').mkdir(exist_ok=True)
        output = Path(tempfile.mkdtemp(prefix=f'schc-downlinks-{args.mode}-', dir=ROOT / 'out'))
        print(output, flush=True)
        run(output, args.mode)
    for config, case in CASES.items():
        try:
            check_case(Result(output / config, config, case.stop), config, case)
        except (ValueError, KeyError) as error:
            raise SystemExit(f'{config}: {error}') from error
        print('PASS', config, flush=True)


if __name__ == '__main__':
    main()
