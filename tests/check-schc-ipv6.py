# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check large SCHC exchanges and the next Class A receive opportunity."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import runpy
import subprocess
import tempfile

echo = runpy.run_path(str(Path(__file__).with_name('check-schc-downlinks.py')))
ROOT, Result, expect, ordered = (echo[k] for k in ('ROOT', 'Result', 'expect', 'ordered'))
SINK, SERVER = 'server.sink', 'server.networkServer'
SENSOR, MAC = r'device\[0\]\.sensor', r'device\[0\]\.mac'


def run(path, mode, name, size=1232, lifetime=600, poll=True):
    path.mkdir()
    # The 48 bytes of IPv6 and UDP headers are outside the application reading.
    payload = bytes(i % 256 for i in range(size)).hex()
    twin = name == 'overlap'
    control = name in ('no-poll', 'expired', 'reply')
    config = 'LiveEchoTwoDevices' if twin else 'LiveDownlink'
    stop = 2000 if size > 1232 else 12000
    duty = '1' if size > 1232 else '0.01'
    options = {
        'server.networkServer.applicationQueueLifetime': f'{lifetime}s',
        'server.sink.fragmentation': 'true',
        'server.sink.fragmentDownlink': 'true',
        'destination.app[0].payload': f'"{payload}"',
    }
    sources = ['source', 'source2'] if twin else ['source']
    for i, host in enumerate(sources):
        options[f'{host}.app[0].payload'] = f'"{payload}"'
        options[f'device[{i}].mac.bandDuty'] = duty
        options[f'device[{i}].sensor.fragmentation'] = 'true'
        options[f'device[{i}].sensor.fragmentDownlink'] = 'true'
        if poll:
            options[f'device[{i}].sensor.pollAfterUplink'] = 'true'
    if twin:
        options['source2.app[0].startTime'] = '33s'
    if name == 'repair':
        options.update({'server.sink.dropRegular': '2', 'device[0].sensor.dropFinalAcks': '1',
                        'device[0].sensor.retransmissionTime': '400s'})
    with (path / 'log').open('w') as stream:
        subprocess.run([ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', 'omnetpp.ini',
                        '-c', config, '-r', '0', f'--result-dir={path}', f'--sim-time-limit={stop}s',
                        '--cmdenv-express-mode=false', '--cmdenv-event-banners=false',
                        '--cmdenv-log-prefix=' + echo['PREFIX'],
                        *(f'--*.{key}={value}' for key, value in options.items())],
                       cwd=ROOT / 'examples/schc', stdout=stream, stderr=subprocess.STDOUT,
                       timeout=180, check=True)
    result = Result(path, config, stop)
    expect('queue lifetime', result.param(SERVER, 'applicationQueueLifetime'), f'{lifetime}s')
    uplinks = 0 if name == 'uplink-too-large' else len(sources)
    replies = len(sources) if name in ('reply', 'repair', 'overlap', 'downlink-limit') else 0
    destination = 'destination.app[0]'
    result.count(destination, 'verifiedDatagrams', uplinks)
    deliveries = result.trace(re.escape(destination), r'Verified live UDP delivery=(\w+)')
    expect('readings', [data for _, data in deliveries], [payload] * uplinks)
    inputs = []
    echoes = result.trace(SINK, r'Live IPv6 downlink input=(\w+) address=(\d+)')
    expect('echo addresses', [int(address) for _, _, address in echoes],
           [0x26011bad + i for i in range(uplinks)])
    for i, host in enumerate(sources):
        sensor = re.escape(f'device[{i}].sensor')
        expect('duty fraction', result.param(f'device[{i}].mac', 'bandDuty'), duty)
        expect('data rate', result.param(f'device[{i}].mac', 'dataRate'), '0')
        (start, packet), = result.trace(sensor, r'Live IPv6 input=(\w+) port=\d+ residue=\w+')
        expect('IPv6 size', len(bytes.fromhex(packet)), size + 48)
        expect('reading', packet[96:], payload)
        inputs.append(packet)
        endpoint = host + '.app[0]'
        verified = result.trace(re.escape(endpoint), r'Verified live UDP delivery=(\w+)')
        expect(host, [data for _, data in verified], [payload] if replies else [])
        result.count(endpoint, 'verifiedDatagrams', int(bool(replies)))
        received = result.trace(sensor, r'Live IPv6 downlink output=(\w+)')
        expect('return packet', [data for _, data in received], [echoes[i][1]] if replies else [])
        if uplinks:
            echo_at, reply, _ = echoes[i]
            expect('echo length', len(bytes.fromhex(reply)), size + 48)
            expect('reversed addresses and ports', reply[16:88],
                   packet[48:80] + packet[16:48] + packet[84:88] + packet[80:84])
            expect('echo payload', reply[96:], payload)
            ordered('input, application and echo', start, deliveries[i][0], echo_at)
        if replies:
            ordered('echo, reconstruction and UDP receipt', echo_at, received[0][0], verified[0][0])
        if twin and i == 1:
            ordered('overlapping uploads', first_access(result, 0), first_access(result, 1), deliveries[0][0])
            ordered('overlapping downloads', echoes[0][0], echo_at, result.trace(
                r'source\.app\[0\]', r'Verified live UDP delivery=\w+')[0][0])
    expect('forward packets', [data for _, data in result.trace(SINK, r'Live IPv6 output=(\w+)')],
           inputs[:uplinks])
    expect('completed downloads', len(result.trace(SINK, 'SCHC downlink complete')), replies)
    result.count(SERVER, 'applicationDropped', 0)
    result.count(SERVER, 'applicationExpired', int(name in ('expired', 'no-poll')))
    if control:
        check_opportunity(result, poll, lifetime, bool(replies))
    elif name == 'repair':
        check_repair(result, deliveries[0][0])
    elif name == 'uplink-too-large':
        expect('size rejection', result.log.count('SCHC fragmentation failed: SCHC uplink requires 1..2520 bytes'), 1)
        result.count('device[0].mac', 'nextUp', 0)
    elif name == 'downlink-too-large':
        expect('echo rejected', result.log.count('SCHC downlink busy or too large'), 1)
        expect('no submitted fragment', result.log.count('SCHC gateway submitted port=21'), 0)
    print(f'PASS {name}: {size + 48} bytes, {uplinks} uplinks, {replies} echoes', flush=True)


def first_access(result, i):
    return result.trace(re.escape(f'device[{i}].mac'), r'Access band=.* wire=\w+')[0][0]


def check_opportunity(result, poll, lifetime, success):
    frames = result.trace(MAC, r'Access band=\d+ bandFree=(\S+) .* wire=(\w+)')
    (complete,), = result.trace(SENSOR, r'SCHC transfer complete window=1')
    submissions = result.trace(SINK, r'SCHC gateway submitted port=21 address=637606829 session=1 bytes=(\w+)')
    expect('submitted tiles', len(submissions), 25 if success else 1)
    submit = submissions[0][0]
    reservations = result.trace(SERVER, r'Application downlink address=637606829 session=1 uplink=(\d+) downlink=(\d+)')
    expect('reserved counter pairs', [(int(u), int(d)) for _, u, d in reservations],
           [(26 + d, d) for d in range(26 if success else 1)])
    ordered('ACK reservation, first tile submission, ACK receipt', reservations[0][0], submit, complete)
    expect('uplink before ACK', bytes.fromhex(frames[26][2])[8:10], b'\x14\x7f')
    if poll:
        access, _, wire = frames[27]
        expect('empty frame before integrity marker', wire[:-8], '40ad1b0126801b00')
        expect('first available band time', access, Decimal(frames[26][1]))
        ordered('ACK then poll', complete, access)
    else:
        expect('no subsequent uplink', len(frames), 27)
    received = result.trace(SENSOR, r'SCHC device received port=21 bytes=(\w+)')
    expect('received tiles', [data for _, data in received], [data for _, data in submissions] if success else [])
    if success:
        ordered('poll, reservation, reception', access, reservations[1][0], received[0][0])
    else:
        (expiry, reported), = result.trace(SERVER, r'Application expired address=637606829 at=(\S+)')
        expect('expiry', (expiry, Decimal(reported)), (submit + lifetime,) * 2)
        ordered('ACK then expiry', complete, expiry)
        if poll:
            ordered('expired before poll', expiry, access)
            expect('no further traffic', len(frames), 28)


def check_repair(result, delivery):
    (drop,), = result.trace(SINK, 'SCHC fault dropped regular fragment window=0 fcn=57')
    (repair,), = result.trace(SENSOR, 'SCHC repair tiles=5 last=0')
    (lost,), = result.trace(SENSOR, 'SCHC fault dropped final ACK')
    frames = result.trace(MAC, r'Access band=.* wire=(\w+)')
    fragments = [(at, bytes.fromhex(wire)[9:-4]) for at, wire in frames if wire[16:18] == '14']
    original = fragments[1][1]
    expect('missing fragment', (original[0], len(original)), (57, 51))
    expect('repair sequence', [data for _, data in fragments[27:32]],
           [bytes([57 - i]) + original[1 + 10 * i:11 + 10 * i] for i in range(5)])
    expect('repeat final fragment', fragments[33][1], fragments[26][1])
    expect('final header', fragments[26][1][0], 0x7f)
    ordered('loss, repair, delivery, lost ACK and repeat', fragments[1][0], drop, repair,
            fragments[27][0], fragments[31][0], delivery, lost, fragments[33][0])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], required=True)
    mode = parser.parse_args().mode
    root = Path(tempfile.mkdtemp(prefix=f'schc-ipv6-{mode}-', dir=ROOT / 'out'))
    print(root, flush=True)
    run(root / 'no-poll', mode, 'no-poll', poll=False)
    run(root / 'expired', mode, 'expired', lifetime=30)
    for case in ('reply', 'repair', 'overlap'):
        run(root / case, mode, case)
    # Rule 30 adds three bytes on upload and four on return (the hop limit).
    for case, length in [('downlink-limit', 2516), ('downlink-too-large', 2517), ('uplink-too-large', 2518)]:
        run(root / case, mode, case, length)
