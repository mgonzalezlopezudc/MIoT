# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check Thread indirect transactions and stock INET UDP applications on a managed PAN."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = ('SleepySimultaneousPolls', 'SleepyRemovalInFlight', 'SleepyReuseInFlight',
         'SleepyDelayedCallback', 'SleepyReparent', 'SleepyExpiryBefore',
         'SleepyExpiryBoundary', 'SleepyExpiryAfter', 'ThreadUdp', 'ThreadUdpSleepy', 'ThreadUdpUnknown')
PREFIX = 'fd12:3456:789a:1::'
MAC = 'wlan[0].mac'
BRIDGE = 'wlan[0].bridge'
MLE = 'app[0]'


def expect(label, actual, wanted):
    if actual != wanted:
        raise ValueError(f'{label}: got {actual!r}, expected {wanted!r}')


def one(label, rows):
    expect(label + ' count', len(rows), 1)
    return rows[0]


def check(directory, case, run):
    udp = case.startswith('ThreadUdp')
    concurrent = case == 'SleepySimultaneousPolls'
    reparent = case == 'SleepyReparent'
    boundary = case.startswith('SleepyExpiry')
    reuse = case in ('SleepyReuseInFlight', 'SleepyDelayedCallback')
    network = 'ThreadLine' if reparent or udp else 'ThreadTrio' if concurrent or reuse else 'LowpanNetwork'
    limit = '11' if udp else '45' if reparent else '5' if concurrent else '7.5'
    log = (directory / 'log').read_text()
    scalars = one('sca', list(directory.glob('*.sca'))).read_text().splitlines()
    vectors = one('vec', list(directory.glob('*.vec'))).read_text().splitlines()
    run_id = one('run', re.findall(r'^Assigned runID=(\S+)$', log, re.M))
    for lines in (scalars, vectors):
        expect('result identity', lines[:2], ['version 3', 'run ' + run_id])
    for key, value in {'inifile': 'services.ini', 'runnumber': run, 'configname': case, 'seedset': 0}.items():
        expect(key, [s for s in scalars if s.startswith('attr ' + key + ' ')], [f'attr {key} {value}'])
    expect('limit', re.findall(r'Simulation time limit reached -- at t=(\S+),', log), [limit + 's'])
    expect('finish', f'Calling finish() at end of Run #{run}...' in log and log.rstrip().endswith('\nEnd.'), True)
    expect('errors', re.findall('undisposed object:|<!> Error:', log), [])

    def module(node, name):
        return f'{network}.node[{node}].{name}'

    def value(node, name, key, expected, kind='par'):
        start = f'{kind} {module(node, name)} {key} '
        expect(start, [s[len(start):] for s in scalars if s.startswith(start)], [str(expected)])

    def series(node, name, key):
        suffix = f' {module(node, name)} {key}:vector ETV'
        index = one(suffix, [s.split()[1] for s in vectors if s.startswith('vector ') and s.endswith(suffix)])
        return [(Decimal(t), int(v)) for i, event, t, v in
                (s.split() for s in vectors if s.startswith(index + '\t'))]

    def events(node, name, pattern):
        prefix = rf'^\[INFO\] event=\d+ time=([\d.]+) module={re.escape(module(node, name))}: '
        return [(Decimal(m[1]), *m.groups()[1:]) for m in re.finditer(prefix + pattern + '$', log, re.M)]

    def times(node, name, message):
        pattern = rf'^\*\* Event #\d+ +t=([\d.]+) +on {message} .*? +in {re.escape(module(node, name))} '
        return [Decimal(t) for t in re.findall(pattern, log, re.M)]

    def polls(parent=1):
        return events(parent, MAC, r'Thread child poll child=short:(\w+) pending=(\d+)')

    def attachment(node, address, iid):
        return one('attachment', events(node, MLE,
                   rf'Child attached locator={address} endpoint={PREFIX}{iid} .*'))[0]

    def echo(node, source, target):
        value(node, MLE, 'echoesReceived', 1, 'scalar')
        return one('addressed echo', events(node, MLE, rf'Echo sequence=1 from {PREFIX}{source} to {PREFIX}{target}'))[0]

    def transactions(parent, count, units):
        admitted = events(parent, MAC, r'Thread indirect admission id=(\d+) child=short:(\w+) expires=([\d.]+) persistence=(\d+)')
        outcomes = events(parent, MAC, r'Indirect completion id=(\d+) (\w+=\d+)')
        expect('admissions and completions', (len(admitted), len(outcomes)), (count, count))
        expect('unique IDs', len({r[1] for r in admitted}), count)
        result = []
        for start, token, peer, end, lifetime in admitted:
            expect('lifetime', (int(lifetime), Decimal(end)), (units, start + Decimal('0.01536') * units))
            finish, _, status = one('terminal result ' + token, [r for r in outcomes if r[1] == token])
            expect('terminal time', start < finish <= Decimal(end), True)
            result.append((start, token, peer, finish, status, Decimal(end)))
        return result

    for node in range({'LowpanNetwork': 2, 'ThreadTrio': 3, 'ThreadLine': 4}[network]):
        value(node, 'wlan[0].radio', 'sendRawBytes', str(bool(run)).lower())
    value(0, MLE, 'sleepy', str(not udp or case == 'ThreadUdpSleepy').lower())
    if not concurrent:
        joined = attachment(0, 1025, 1)
    if concurrent:
        entries = transactions(1, 2, 128)
        expect('both children', sorted(r[2] for r in entries), ['0401', '0402'])
        starts = []
        for node, peer in [(0, '0402'), (2, '0401')]:
            value(node, MLE, 'sleepy', 'true')
            joined = attachment(node, int(peer, 16), node + 1)
            issued = series(node, MLE, 'threadPoll')
            expect('poll count', len(issued), 4)
            callbacks = events(node, MLE, r'Thread poll (\d+) result=(-?\d+)')
            expect('callbacks', [(int(i), int(status)) for _, i, status in callbacks],
                   list(zip([i for _, i in issued], [25, 0, 25, 25])))
            arrivals = [(t, pending) for t, child, pending in polls() if child == peer]
            expect('pending sequence', [p for _, p in arrivals], ['0', '1', '0', '0'])
            for (sent, _), (arrival, _), (callback, *_) in zip(issued, arrivals, callbacks):
                expect('poll exchange', sent < arrival < callback, True)
            start, _, _, finish, status, end = one('admission', [r for r in entries if r[2] == peer])
            expect('success', status, 'status=0')
            starts.append(issued[1][0])
            expect('delivery after poll', joined < arrivals[0][0] < start < starts[-1] < arrivals[1][0]
                   < echo(node, 2, node + 1) <= finish < end, True)
        expect('simultaneous poll starts', starts[0], starts[1])
    elif boundary:
        start, _, peer, finish, status, end = transactions(1, 1, 64)[0]
        offset = {'SleepyExpiryBefore': -1, 'SleepyExpiryBoundary': 0, 'SleepyExpiryAfter': 1}[case]
        expect('expiry', (peer, finish, status), ('0401', end, 'status=7'))
        expect('poll offset', polls()[1][0] - end, Decimal('0.000001') * offset)
        expect('queue at six polls', [p[1:] for p in polls()],
               [('0401', str(int(i == 1 and offset < 0))) for i in range(6)])
        expect('first poll and admission', joined < polls()[0][0] < start, True)
        value(0, MLE, 'echoesReceived', 0, 'scalar')
    elif reparent:
        start, _, peer, abort, status, deadline = transactions(1, 1, 2000)[0]
        expect('old transaction', (peer, status), ('0401', 'abort=4'))
        retired, = one('retirement', events(0, MLE, 'Retiring child locator=1025 pending=1'))
        expired, = one('old child expiry', events(1, MLE, r'Expired child \S+ locator=1025'))
        replacement = attachment(0, 2049, 1)
        new, _, address, success, result, _ = transactions(2, 2, 2000)[0]
        expect('new transaction', (address, result), ('0801', 'status=0'))
        arrival, child, pending = polls(2)[1]
        expect('new parent poll', (child, pending), ('0801', '1'))
        expect('two parents', joined < polls()[-1][0] < start < retired < replacement < new < arrival
               < echo(0, 3, 1) <= success < expired == abort < deadline, True)
        expect('one echo submission per parent', [times(i, 'udp', 'ThreadEcho') for i in (1, 2)], [[start], [new]])
    elif not udp:
        entries = transactions(1, 2 if reuse else 1, 500 if reuse else 300)
        start, token, peer, abort, status, end = entries[0]
        expect('old transaction', (peer, status), ('0401', 'abort=4'))
        expired, = one('child expiry', events(1, MLE, r'Expired child \S+ locator=1025'))
        expect('old and replacement polls', [p[1:] for p in polls()], [('0401', '0'), ('0401', '1')] * len(entries))
        # Both occupants use 0401. Correlate each pair with its own local poll handles.
        for index, node in enumerate([0, 2] if reuse else [0]):
            issued = series(node, MLE, 'threadPoll')
            callbacks = events(node, MLE, r'Thread poll (\d+) result=(-?\d+)')
            expect('poll count', len(issued), 2)
            expect('poll outcomes', [(int(handle), int(result)) for _, handle, result in callbacks],
                   [(issued[0][1], 25), (issued[1][1], 0)])
            for (sent, _), (arrival, *_), (callback, *_) in zip(issued, polls()[2 * index:2 * index + 2], callbacks):
                expect('child poll exchange', sent < arrival < callback, True)
        poll = polls()[1][0]
        signal = one('downlink signal in flight', [t for t in times(0, 'wlan[0].radio', 'IEEE802154-DATA') if poll < t < abort])
        ack = one('late ACK signal', [t for t in times(1, 'wlan[0].radio', 'IEEE802154-ACK') if abort < t < abort + Decimal('.01')])
        expect('expiry before ACK', joined < start < poll < signal < expired == abort < ack < end, True)
        value(0, MLE, 'echoesReceived', 0, 'scalar')
        bridge = events(1, BRIDGE, r'Thread bridge confirmation id=(\d+) correlation=(\d+) matched=(\d+)')
        completions = events(1, BRIDGE, r'Thread bridge completion correlation=(\d+) lease=(\d+) success=(\d+)')
        expect('one bridge completion per transaction', len(completions), len(entries))
        expect('distinct leases', len({r[2] for r in completions}), len(entries))
        expect('distinct correlations', len({r[1] for r in completions}), len(entries))
        for i, (_, request, _, finish, _, _) in enumerate(entries):
            callback, _, correlation, match = one('bridge confirmation', [r for r in bridge if r[1] == request])
            delay = Decimal('1.6') if case == 'SleepyDelayedCallback' and i == 0 else 0
            expect('callback identity and timing', (match, callback), ('1', finish + delay))
            expect('bridge outcome', (completions[i][0], completions[i][1], completions[i][3]), (callback, correlation, str(i)))
        if reuse:
            new, _, address, success, result, _ = entries[1]
            expect('new transaction', (address, result), ('0401', 'status=0'))
            replacement = attachment(2, 1025, 3)
            probe, = one('new child probe', events(1, MLE, f'Probe sequence=1 from {PREFIX}3 to {PREFIX}2'))
            expect('reuse', abort < replacement < polls()[2][0] < probe == new < polls()[3][0]
                   < echo(2, 2, 3) <= success < end, True)
            if case == 'SleepyDelayedCallback':
                expect('old callback during new submission', new < completions[0][0] < polls()[3][0], True)
    else:
        unknown = case == 'ThreadUdpUnknown'
        expected = 0 if unknown else 2
        for node in range(4):
            value(node, MLE, 'typename', r'"\"miot.routing.thread.ThreadMle\""')
            value(node, 'app[1]', 'typename', r'"\"miot.routing.thread.ThreadAddressService\""')
        for node, app in [(0, 'UdpEchoApp'), (3, 'UdpBasicApp')]:
            value(node, 'app[2]', 'typename', rf'"\"inet.applications.udpapp.{app}\""')
            value(node, 'app[2]', 'localPort', 30001)
        value(3, 'app[2]', 'destPort', 30001)
        for key, count in [('addressQueries', 2 if unknown else 1), ('acceptedNotifications', 0 if unknown else 1),
                           ('cacheHits', 0 if unknown else 1), ('releasedDatagrams', expected),
                           ('expiredDatagrams', 2 - expected), ('pendingDatagrams', 0), ('refusedDatagrams', 0)]:
            value(3, 'app[1]', key, count, 'scalar')
        for node, key, count in [(0, 'echoedPk', expected), (3, 'packetReceived', expected), (3, 'packetSent', 2)]:
            value(node, 'app[2]', key + ':count', count, 'scalar')
            value(node, 'app[2]', key + ':sum(packetBytes)', count * 12, 'scalar')
        sent = [Decimal('4.4'), Decimal('5.4')]
        expect('offered packets', times(3, 'udp', r'UdpBasicAppData-\d+'), sent)
        expect('attachment before traffic', joined < sent[0], True)
        target = PREFIX + ('99' if unknown else '1')
        expect('queries', events(3, 'app[1]', r'Address Query NON target=(\S+) .*'),
               [(t, target) for t in sent[:2 if unknown else 1]])
        if unknown:
            expect('lookup timeout', events(3, 'app[1]', r'Address Query expired target=(\S+) waiting=(\d+)'),
                   [(t + Decimal('.75'), target, '1') for t in sent])
            return
        resolved, = one('notification', events(3, 'app[1]', rf'Resolved target={target} parent=1024 age=\d+'))
        expect('first resolution', sent[0] < resolved < sent[1], True)
        path = r'Thread unicast from=fd12:3456:789a:1:0:ff:fe00:c00 to=' + target
        source = events(3, 'wlan[0].lowpan', path + r' link=0c00 next=0800 .* ipv6Bytes=60 .* frames=1')
        forward = events(2, 'wlan[0].lowpan', 'Thread mesh forward origin=0c00 next=0400 final=0400 hops=7 offset=-1')
        final = events(1, 'wlan[0].lowpan', path + r' link=0400 next=0401 .* ipv6Bytes=60 .* frames=1')
        echoed = times(0, 'app[2]', 'MCPS-DATA.indication')
        replies = times(3, 'app[2]', 'MCPS-DATA.indication')
        reverse = events(0, 'wlan[0].lowpan', rf'Thread unicast from={target} to=fd12:3456:789a:1:0:ff:fe00:c00 '
                         r'link=0401 next=0400 .* ipv6Bytes=60 .* frames=1')
        expect('path counts', list(map(len, [source, final, echoed, reverse, replies])), [2] * 5)
        expect('resolution then cache hit', source, [(resolved,), (sent[1],)])
        for i in range(2):
            # The TMF acknowledgment traverses the same relay, after the first data packet.
            one('mesh relay during downlink', [t for t, in forward if source[i][0] < t < final[i][0]])
            expect('ordered delivery', sent[i] <= source[i][0] < final[i][0] < echoed[i] == reverse[i][0] < replies[i], True)
        if case == 'ThreadUdpSleepy':
            pending = [t for t, peer, count in polls() if (peer, count) == ('0401', '1')]
            expect('pending polls', len(pending), 2)
            for i, (start, _, peer, finish, status, _) in enumerate(transactions(1, 2, 128)):
                expect('child delivery', (start, peer, status), (final[i][0], '0401', 'status=0'))
                expect('poll before echo', start < pending[i] < echoed[i] <= finish, True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=('debug', 'release'), default='debug')
    parser.add_argument('--verify-results', type=Path)
    args = parser.parse_args()
    (ROOT / 'out').mkdir(exist_ok=True)
    output = args.verify_results or Path(tempfile.mkdtemp(prefix='thread-services-' + args.mode + '-', dir=ROOT / 'out'))
    print(output, flush=True)
    for run in (0, 1):
        for case in CASES:
            directory = output / f'{case}-{run}'
            if args.verify_results is None:
                directory.mkdir()
                with (directory / 'log').open('w') as stream:
                    subprocess.run([ROOT / 'bin/miot', '--' + args.mode, '-u', 'Cmdenv', '-f', 'services.ini',
                                    '-c', case, '-r', str(run), '--cmdenv-express-mode=false',
                                    '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ',
                                    '--result-dir=' + str(directory)], cwd=ROOT / 'examples/thread',
                                   timeout=120, check=True, stdout=stream, stderr=subprocess.STDOUT)
            check(directory, case, run)
            print('PASS', case, run, flush=True)


if __name__ == '__main__':
    main()
