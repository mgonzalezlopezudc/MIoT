# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check live SCHC IID renewal over a LoRaWAN session replacement."""
import argparse
from ipaddress import IPv6Address
from pathlib import Path
import re
import shlex
import struct
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
CONFIG = 'LiveEchoRenewal'
NETWORK = 'LiveSchcNetwork'
PREFIX = '[%l] event=%e time=%t module=%M: '
SOURCE, DESTINATION = 'source.app[0]', 'destination.app[0]'
SENSOR, MAC = 'device[0].sensor', 'device[0].mac'
SINK, SERVER = 'server.sink', 'server.networkServer'
DEVADDR = 0x26011BAD
ADDRESS = DEVADDR.to_bytes(4, 'little').hex()
FORMER = IPv6Address('2001:db8:1:0:4e82:2d97:75b2:6499')  # RFC 9011 Figure 6
RENEWED = IPv6Address('2001:db8:1:0:7190:b84f:818e:5a72')  # Same vector with the final key bit flipped
PEER = IPv6Address('2001:db8:1::2')
PAYLOAD = bytes.fromhex('000102030405060708090a0b')


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def ordered(label, *positions):
    if any(first >= second for first, second in zip(positions, positions[1:])):
        raise ValueError(f'{label}: observations out of order at log offsets {positions}')


def datagram(source, destination, source_port, destination_port):
    addresses = source.packed + destination.packed
    length = 8 + len(PAYLOAD)
    udp = struct.pack('!HHHH', source_port, destination_port, length, 0) + PAYLOAD
    pseudoheader = addresses + struct.pack('!I3xB', length, 17)
    words = struct.iter_unpack('!H', pseudoheader + udp)
    total = sum(word for word, in words)
    while total >> 16:
        total = (total & 0xFFFF) + (total >> 16)
    checksum = struct.pack('!H', (~total & 0xFFFF) or 0xFFFF)
    header = struct.pack('!IHBB', 0x60000000, length, 17, 64) + addresses
    return (header + udp[:6] + checksum + PAYLOAD).hex(), (checksum + PAYLOAD).hex()


def trace(log, module, message):
    pattern = (rf'^\[INFO\] event=\d+ time=\S+ module={NETWORK}\.(?:{module}): '
               rf'{message}$')
    return [(match.start(), *match.groups()) for match in re.finditer(pattern, log, re.M)]


def check_result(path, renew):
    log = (path / 'log').read_text()
    scalar_file, = path.glob('*.sca')
    lines = scalar_file.read_text().splitlines()
    expect('scalar version', lines[0], 'version 3')
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    expect('scalar run identity', lines[1], 'run ' + run_id)
    expect('run ID prefix', run_id.startswith(f'{CONFIG}-0-'), True)
    expect('time limit termination', re.findall(r'Simulation time limit reached -- at t=(\S+),', log), ['30s'])
    expect('finish', log.count('Calling finish() at end of Run #0...'), 1)
    expect('clean exit', log.rstrip().endswith('End.'), True)
    metadata = [tuple(shlex.split(line)) for line in lines[2:] if line.startswith(('attr ', 'par ', 'scalar '))]
    for key, value in {'configname': CONFIG, 'network': f'miot.examples.schc.{NETWORK}',
                       'inifile': 'omnetpp.ini', 'runnumber': '0', 'repetition': '0', 'seedset': '0'}.items():
        expect(f'run {key}', [entry[2] for entry in metadata if entry[:2] == ('attr', key)], [value])
    config = {}
    for line in lines[2:]:
        if line.startswith('config '):
            _, name, value = shlex.split(line)
            config.setdefault(name, value)
    expect('effective time limit', config.get('sim-time-limit'), '30s')
    expect('warmup', config.get('warmup-period', '0s'), '0s')

    def recorded(kind, module, name, value):
        values = [entry[3] for entry in metadata if entry[:3] == (kind, f'{NETWORK}.{module}', name)]
        expect(f'{module} {name}', values, [value])

    recorded('par', MAC, 'otaa', 'false')
    recorded('par', MAC, 'rejoinAt', '7s' if renew else '-1s')
    for name, value in {'startTime': '1s', 'sendInterval': '20s', 'sendCount': '2'}.items():
        recorded('par', SOURCE, name, value)
    for module in (SOURCE, DESTINATION):
        recorded('scalar', module, 'verifiedDatagrams', '2')
    recorded('scalar', MAC, 'joins', str(int(renew)))
    recorded('scalar', SERVER, 'confirmedSessions', str(int(renew)))
    return log


def check_packets(log, renew):
    uplink = trace(log, re.escape(SENSOR), r'Live IPv6 input=(\w+) port=(\d+) residue=(\w+)')
    reconstructed_up = trace(log, re.escape(SINK), r'Live IPv6 output=(\w+)')
    downlink = trace(log, re.escape(SINK), r'Live IPv6 downlink input=(\w+) address=(\d+)')
    reconstructed_down = trace(log, re.escape(SENSOR), r'Live IPv6 downlink output=(\w+)')
    destinations = trace(log, re.escape(DESTINATION), r'Verified live UDP delivery=(\w+)')
    sources = trace(log, re.escape(SOURCE), r'Verified live UDP delivery=(\w+)')
    up_wire = trace(log, re.escape(MAC), r'Access band=.* wire=(\w+)')
    down_wire = trace(log, r'gateway[AB]\.forwarder', r'Gateway TX id=\d+ localStart=\S+ wire=(\w+)')
    data_up = [(pos, wire[:-8]) for pos, wire in up_wire if wire.startswith('40') and len(wire) > 24]
    data_down = [(pos, wire[:-8]) for pos, wire in down_wire if wire.startswith('60')]
    for label, events in [('device input', uplink), ('gateway uplink reconstruction', reconstructed_up),
                          ('gateway echo input', downlink), ('device echo reconstruction', reconstructed_down),
                          ('destination socket', destinations), ('source socket', sources),
                          ('radio uplink', data_up), ('radio downlink', data_down)]:
        expect(f'{label} observations', len(events), 2)

    for index, device in enumerate((FORMER, RENEWED if renew else FORMER)):
        up, up_residue = datagram(device, PEER, 61616, 61617)
        down, down_residue = datagram(PEER, device, 61617, 61616)
        expect('device input, FPort and residue', uplink[index][1:], (up, '30', up_residue))
        expect('gateway IPv6 reconstruction', reconstructed_up[index][1], up)
        expect('gateway echo input and device address', downlink[index][1:], (down, str(DEVADDR)))
        expect('device echo reconstruction', reconstructed_down[index][1], down)
        expect('destination UDP delivery', destinations[index][1], PAYLOAD.hex())
        expect('source UDP delivery', sources[index][1], PAYLOAD.hex())
        # Compare the MAC frame through the compressed payload, before its integrity marker.
        expect('uplink frame', data_up[index][1], f'40{ADDRESS}80{index:02x}001e{up_residue}')
        down_counter = 0 if renew else index
        expect('downlink frame', data_down[index][1], f'60{ADDRESS}00{down_counter:02x}001e40{down_residue}')
        ordered(f'exchange {index + 1}', uplink[index][0], data_up[index][0], reconstructed_up[index][0],
                destinations[index][0], downlink[index][0], data_down[index][0], reconstructed_down[index][0],
                sources[index][0])
    ordered('two consecutive exchanges', sources[0][0], uplink[1][0])

    requests = trace(log, re.escape(MAC), r'Join request devNonce=(\d+)')
    installs = trace(log, re.escape(MAC), r'Session installed joinNonce=(\d+) time=\S+')
    replacements = trace(log, re.escape(SERVER), r'Session replacement address=(\d+) generation=(\d+) discarded=\d+')
    expect('uplink types', [wire[:2] for _, wire in up_wire], ['40', '00', '40', '40'] if renew else ['40', '40'])
    expect('downlink types', [wire[:2] for _, wire in down_wire], ['60', '20', '60'] if renew else ['60', '60'])
    expect('join requests', [row[1] for row in requests], ['0'] if renew else [])
    expect('join installs', [row[1] for row in installs], ['0'] if renew else [])
    expect('server session replacements', [row[1:] for row in replacements], [(str(DEVADDR), '2')] if renew else [])
    if renew:
        expect('no-FPort session confirmation', up_wire[2][1][:-8], f'40{ADDRESS}800000')
        ordered('activation between the two UDP exchanges', sources[0][0], requests[0][0], up_wire[1][0],
                down_wire[1][0], installs[0][0], up_wire[2][0], replacements[0][0], uplink[1][0])


def run(path, mode, renew):
    path.mkdir()
    command = [str(ROOT / 'bin/miot'), '--' + mode, '-u', 'Cmdenv', '-f', 'omnetpp.ini', '-c', CONFIG,
               '-r', '0', f'--result-dir={path}', '--cmdenv-express-mode=false',
               '--cmdenv-event-banners=false', '--cmdenv-log-prefix=' + PREFIX]
    if not renew:
        command.append('--*.device[0].mac.rejoinAt=-1s')
    (path / 'launch.txt').write_text(shlex.join(command) + '\n')
    with (path / 'log').open('w') as stream:
        subprocess.run(command, cwd=ROOT / 'examples/schc', stdout=stream, stderr=subprocess.STDOUT,
                       timeout=120, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--verify-results', type=Path, help='check an existing directory of two runs')
    args = parser.parse_args()
    output = args.verify_results
    if output is None:
        scratch = ROOT / 'out'
        scratch.mkdir(exist_ok=True)
        output = Path(tempfile.mkdtemp(prefix=f'schc-renewal-{args.mode}-', dir=scratch))
    print(output, flush=True)
    for name, renew in [('renewal', True), ('control', False)]:
        path = output / name
        if args.verify_results is None:
            run(path, args.mode, renew)
        check_packets(check_result(path, renew), renew)
        print(f'PASS {name}', flush=True)


if __name__ == '__main__':
    main()
