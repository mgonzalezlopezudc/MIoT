# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check Thread downlink delivery and expiry against actual polls and radio modes."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = ('SleepyDelivery', 'SleepyExpiry', 'AlwaysListening', 'SleepyMultiple',
         'SleepyPollAckLoss', 'SleepyDataAckLoss', 'SleepyRemoval', 'SleepyCapacity', 'SleepyPollExhaustion', 'SleepyReuse',
         'SleepyConcurrent', 'SleepyConcurrentExpiry')
CHILD = 'node[0].app[0]'
MAC = 'node[1].wlan[0].mac'
PREFIX = 'fd12:3456:789a:1::'


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def one(label, rows):
    expect(label + ' count', len(rows), 1)
    return rows[0]


def check(directory, config, run):
    concurrent = config in ('SleepyConcurrent', 'SleepyConcurrentExpiry')
    limited = config == 'SleepyCapacity'
    multiple = concurrent or limited or config == 'SleepyMultiple'
    reuse = config == 'SleepyReuse'
    exhausted = config == 'SleepyPollExhaustion'
    removal = config == 'SleepyRemoval' or reuse
    poll_loss = config == 'SleepyPollAckLoss'
    data_loss = config == 'SleepyDataAckLoss'
    frames = 2 if multiple and not limited else 1
    direct = config == 'AlwaysListening'
    expiry = config == 'SleepyExpiry'
    net = 'ThreadTrio' if multiple or reuse else 'LowpanNetwork'
    log = (directory / 'log').read_text()
    scalars = one('scalar file', list(directory.glob('*.sca'))).read_text().splitlines()
    vectors = one('vector file', list(directory.glob('*.vec'))).read_text().splitlines()
    run_id = one('run ID', re.findall(r'^Assigned runID=(\S+)$', log, re.M))
    for lines in (scalars, vectors):
        expect('result identity', lines[:2], ['version 3', 'run ' + run_id])
    for key, value in {'configname': config, 'runnumber': run, 'seedset': 0, 'inifile': 'omnetpp.ini'}.items():
        expect(key, [s for s in scalars if s.startswith(f'attr {key} ')], [f'attr {key} {value}'])
    expect('limit', re.findall(r'Simulation time limit reached -- at t=(\S+),', log), ['5s' if concurrent else '7.5s'])
    expect('normal finish', log.rstrip().endswith('\nEnd.') and f'Calling finish() at end of Run #{run}...' in log, True)
    expect('errors', re.findall('undisposed object:|<!> Error:', log), [])

    def value(module, name, wanted, kind='par'):
        start = f'{kind} {net}.{module} {name} '
        expect(start, [s[len(start):] for s in scalars if s.startswith(start)], [str(wanted)])

    def series(module, name):
        suffix = f' {net}.{module} {name}:vector ETV'
        key = one(name, [s.split()[1] for s in vectors if s.startswith('vector ') and s.endswith(suffix)])
        return [(Decimal(t), int(v)) for i, event, t, v in
                (s.split() for s in vectors if s.startswith(key + '\t'))]

    def events(module, pattern):
        prefix = rf'^\[INFO\] event=\d+ time=([\d.]+) module={net}\.{re.escape(module)}: '
        return [(Decimal(m[1]), *m.groups()[1:]) for m in re.finditer(prefix + pattern + '$', log, re.M)]

    value(CHILD, 'sleepy', str(not direct).lower())
    value(MAC, 'isPanCoordinator', 'false')
    value('node[0].wlan[0].radio', 'sendRawBytes', str(bool(run)).lower())
    attach, locator = one('attached child', events(CHILD, r'Child attached locator=(\d+) endpoint=fd12:3456:789a:1::1 .*'))
    address = f'short:{int(locator):04x}'
    radio = series('node[0].wlan[0].radio', 'radioMode')
    sends = [Decimal(t) for t in re.findall(
        rf'^\*\* Event #\d+ +t=([\d.]+) +on ThreadEcho \(inet::Packet\) +in {net}\.node\[1\]\.udp ', log, re.M)]
    if reuse:
        expect('one submission per child', len(sends), 2)
        sent, replacement_sent = sends
    else:
        sent = one('downlink instant', sorted(set(sends)))
    expect('parent UDP submissions', len(sends), 3 if multiple else 2 if reuse else 1)
    # INET's sample-and-hold radioMode vector uses OFF=0 and RECEIVER=2.
    expect('radio mode at enqueue', [v for t, v in radio if t <= sent][-1], 2 if direct else 0)

    def deliveries(node, endpoint, count):
        app = f'node[{node}].app[0]'
        value(app, 'echoesReceived', count, 'scalar')
        received = events(app, r'Echo sequence=(\d+) from (\S+) to (\S+)')
        expect('received probes', [r[1:] for r in received],
               [(str(i + 1), PREFIX + '2', PREFIX + str(endpoint)) for i in range(count)])
        return [r[0] for r in received]

    polls = events(MAC, r'Thread child poll child=(\S+) pending=(\d+)')
    admissions = events(MAC, r'Thread indirect admission id=(\d+) child=(\S+) expires=([\d.]+) persistence=(\d+)')
    completed = events(MAC, r'Indirect completion id=(\d+) (\w+)=(\d+)')
    expect('MAC queue admission vector', series(MAC, 'threadIndirectAdmission'),
           [(time, int(token)) for time, token, *_ in admissions])
    if concurrent:
        expect('MAC poll vector', series(MAC, 'threadChildPoll'),
               [(t, int(peer.split(':')[1], 16) + (65536 if int(count) else 0)) for t, peer, count in polls])
        # The second endpoint is also sleepy. Both queues must be occupied
        # before either child can retrieve a frame.
        units = 80 if config == 'SleepyConcurrentExpiry' else 128
        deadline = sent + units * Decimal('0.01536')
        value(MAC, 'threadPendingPerChild', 1)
        value(MAC, 'threadTransactionPersistenceTime', units, 'scalar')
        value('node[1].app[0]', 'sleepyProbeFrames', 2)
        value('node[1].app[0]', 'directProbeEndpointId', 1)
        expect('concurrent admissions', len(admissions), 2)
        expect('distinct transaction IDs', len({r[1] for r in admissions}), 2)
        expect('two terminal results', len(completed), 2)
        expect('all parent polls', len(polls), 7)
        peers = set()
        delivery_order = []
        for node, endpoint, period, cycles in [(0, 1, '1', 4), (2, 3, '1.5', 3)]:
            app = f'node[{node}].app[0]'
            wlan = f'node[{node}].wlan[0].radio'
            value(app, 'sleepy', 'true')
            value(app, 'pollPeriod', period + 's')
            value(wlan, 'sendRawBytes', str(bool(run)).lower())
            joined, short = one('child attachment', events(app,
                rf'Child attached locator=(\d+) endpoint={PREFIX}{endpoint} .*'))
            peer = f'short:{int(short):04x}'
            peers.add(peer)
            admitted, token, _, end, persistence = one('admission for ' + peer, [r for r in admissions if r[2] == peer])
            expect('admission and lifetime', (admitted, Decimal(end), int(persistence)), (sent, deadline, units))
            terminal, _, kind, status = one('completion for ' + peer, [r for r in completed if r[1] == token])
            expires = node == 2 and units == 80
            expect('terminal status', (kind, status), ('status', '7' if expires else '0'))
            starts = series(app, 'threadPoll')
            expect('poll cadence', [t for t, _ in starts],
                   [joined + Decimal('0.1') + i * Decimal(period) for i in range(cycles)])
            expect('unique child poll IDs', len({i for _, i in starts}), cycles)
            callbacks = events(app, r'Thread poll (\d+) result=(-?\d+)')
            expect('matching callbacks', [int(i) for _, i, _ in callbacks], [i for _, i in starts])
            arrivals = [r for r in polls if r[1] == peer]
            expect('child poll count', len(arrivals), cycles)
            modes = series(wlan, 'radioMode')
            expect('sleeping at enqueue', [v for t, v in modes if t <= sent][-1], 0)
            expect('queued between polls', callbacks[0][0] < sent < starts[1][0], True)
            for i, ((start, _), (arrival, _, pending), (finish, _, result)) in enumerate(zip(starts, arrivals, callbacks)):
                success = i == 1 and not expires
                expect('child queue and result', (pending, result), ('1', '0') if success else ('0', '25'))
                expect('poll interval', start < arrival < finish < start + Decimal(period), True)
            echoes = deliveries(node, endpoint, 0 if expires else 1)
            if expires:
                expect('slow queue expiry', completed[0][0] < terminal == deadline < starts[1][0], True)
            else:
                delivery_order.append(echoes[0])
                expect('delivery on own poll', arrivals[1][0] < echoes[0] <= terminal < min(deadline, starts[2][0]), True)
                expect('fast child completes first', completed[0][1] == token, node == 0)
        expect('different child locators', len(peers), 2)
        if units == 128:
            expect('fast child receives first', delivery_order[0] < delivery_order[1], True)
        return sent - attach
    expect('MAC poll vector', series(MAC, 'threadChildPoll'),
           [(time, int(locator) + (65536 if int(count) else 0)) for time, peer, count in polls])
    received = deliveries(0, 1, 0 if expiry or removal else frames)
    if direct:
        value(CHILD, 'sleepyPolls', 0, 'scalar')
        expect('indirect activity', polls + admissions + completed, [])
        expect('direct response within 100 ms', sent < received[0] < sent + Decimal('0.1'), True)
        return sent - attach

    value('node[1].wlan[0].bridge', 'maxLowerDeliveryLifetime', '9s' if reuse else '6s' if removal else '3s')
    value('node[1].wlan[0].bridge', 'threadIndirectSupport', 'true')
    value(CHILD, 'pollPeriod', '4s' if removal else '1s')
    if multiple:
        value(MAC, 'threadPendingPerChild', 1 if limited else 8)
    starts = series(CHILD, 'threadPoll')
    results = events(CHILD, r'Thread poll (\d+) result=(-?\d+)')
    cycles = 1 if removal else 6
    expect('poll cadence', [t for t, _ in starts], [attach + Decimal('0.1') + i for i in range(cycles)])
    expect('unique poll IDs', len(set(i for t, i in starts)), cycles)
    expect('poll callbacks', [int(i) for t, i, status in results], [i for t, i in starts])
    value(CHILD, 'sleepyPolls', cycles, 'scalar')
    expect('parent polls', len(polls), cycles + int(poll_loss) - int(exhausted) + 2 * int(reuse))
    expect('empty first poll', polls[0][1:], (address, '0'))
    expect('delay after empty poll', sent - polls[0][0], Decimal('0.1'))
    units = 500 if reuse else 300 if removal else 32 if expiry else 128
    value(MAC, 'threadTransactionPersistenceTime', units, 'scalar')
    deadline = sent + units * Decimal('0.01536')
    if reuse:
        # Keep the new lease separate even though the MAC address is identical.
        replacement = 'node[2].app[0]'
        value(replacement, 'sleepy', 'true')
        joined, = one('replacement attachment', events(replacement,
                      rf'Child attached locator={locator} endpoint={PREFIX}3 .*'))
        probe, = one('replacement probe', events('node[1].app[0]',
                     rf'Probe sequence=1 from {PREFIX}3 to {PREFIX}2'))
        echo = one('replacement echo', deliveries(2, 3, 1))
        expect('two leases', (len(admissions), len(completed)), (2, 2))
        admitted, token, peer, end, lifetime = admissions.pop()
        success, *outcome = completed.pop()
        expect('new transaction', (admitted, peer, Decimal(end), int(lifetime)),
               (replacement_sent, address, replacement_sent + units * Decimal('0.01536'), units))
        expect('distinct admission ID', token != admissions[0][1], True)
        expect('replacement completion', outcome, [token, 'status', '0'])
        expect('replacement polls', [p[1:] for p in polls[1:]], [(address, '0'), (address, '1')])
        replacement_starts = series(replacement, 'threadPoll')
        callbacks = events(replacement, r'Thread poll (\d+) result=(-?\d+)')
        expect('replacement poll starts', len(replacement_starts), 2)
        expect('replacement callbacks', [(int(i), int(status)) for _, i, status in callbacks],
               [(replacement_starts[0][1], 25), (replacement_starts[1][1], 0)])
        for (start, _), (arrival, *_), (finish, *_) in zip(replacement_starts, polls[1:], callbacks):
            expect('replacement poll order', joined < start < arrival < finish, True)
        expect('reuse before original deadline',
               completed[0][0] < joined < polls[1][0] < probe == admitted < polls[2][0] < echo <= success < deadline, True)
        polls = polls[:1]

    ids = [row[1] for row in admissions]
    expect('admission count', len(ids), frames)
    expect('unique transaction IDs', len(set(ids)), len(ids))
    for time, token, peer, end, persistence in admissions:
        expect('MAC admission', (time, peer, Decimal(end), int(persistence)), (sent, address, deadline, units))
    terminal = ('abort', '4') if removal else ('status', '7' if expiry else '0')
    expect('terminal transactions', [row[1:] for row in completed], [(token, *terminal) for token in ids])
    if removal:
        expired, = one('child expiry', events('node[1].app[0]', rf'Expired child fe80::23:4567:89ab:cdef locator={locator}'))
        expect('retirement before MAC expiry', sent < expired == completed[0][0] < deadline, True)
    else:
        expect('child stays off until next scheduled poll', [v for t, v in radio if sent < t < starts[1][0]], [])
    if expiry:
        expect('expiry before second poll', completed[0][0] == deadline < polls[1][0], True)
    if multiple:
        other = deliveries(2, 3, 1)
        expect('direct delivery during wait', sent < other[0] < polls[1][0], True)
    if poll_loss or data_loss or exhausted:
        # A dropped ACK still arrives as a weak radio signal. Its recipient
        # must time out instead of receiving an ACK packet from the radio.
        node = 0 if poll_loss else 1
        windows = {'SleepyPollAckLoss': ('2.8655', '2.8656'), 'SleepyDataAckLoss': ('2.8704', '2.8705'),
                   'SleepyPollExhaustion': ('2.85', '3')}
        begin, end = windows[config]
        for name, setting in [('sensor', 0), ('primary', 1), ('breakAt', begin + 's'), ('restoreAt', end + 's')]:
            value('radioMedium.pathLoss', name, setting)

        def times(name, layer, receiver=node):
            pattern = (rf'^\*\* Event #\d+ +t=([\d.]+) +on {name} .*? +in '
                       rf'{net}\.node\[{receiver}\]\.wlan\[0\]\.{layer} ')
            return [Decimal(t) for t in re.findall(pattern, log, re.M)]

        if exhausted:
            signals = [t for t in times('IEEE802154-DATA', 'radio', 1) if Decimal(begin) <= t < Decimal(end)]
            timeouts = times('ackTimer', 'mac', 0)
            expect('four attempts and timeouts', (len(signals), len(timeouts)), (4, 4))
            previous = starts[1][0]
            for signal, timeout in zip(signals, timeouts):
                expect('attempt before timeout', previous < signal < timeout, True)
                previous = timeout
            expect('poll exhaustion', (results[1][0], results[1][2]), (timeouts[-1], '5'))
            expect('recovery on later poll', timeouts[-1] < starts[2][0] < polls[1][0] < received[0] <= completed[0][0] < deadline, True)
            starts.pop(1)
            results.pop(1)
            cycles -= 1
        else:
            signal = one('target ACK', [t for t in times('IEEE802154-ACK', 'radio') if Decimal(begin) <= t < Decimal(end)])
            timeout = one('ACK timeout', times('ackTimer', 'mac'))
            expect('timeout after ACK signal', polls[1][0] < signal < timeout < polls[2][0], True)
            expect('no accepted ACK', [t for t in times('IEEE802154-ACK', 'phy') if signal <= t <= timeout], [])
            downlinks = [t for t in times('IEEE802154-DATA', 'phy', 0) if sent <= t < deadline]
            expect('child PHY downlinks', len(downlinks), 1 if poll_loss else 2)
            expect('original DATA before application delivery', polls[1][0] < downlinks[0] < received[0], True)
            if poll_loss:
                # The MAC repeats the command within the same application poll.
                retry, peer, pending = polls.pop(2)
                expect('retry after delivery', timeout < received[0] <= completed[0][0] < retry < results[1][0], True)
                expect('empty retry', (peer, pending), (address, '0'))
            else:
                expect('one delivery, completion after new poll',
                       polls[1][0] < received[0] < timeout < polls[2][0] < downlinks[1] < completed[0][0] < deadline, True)
    successes = 0 if poll_loss else len(received) + int(data_loss)
    value(CHILD, 'sleepyEmptyPolls', cycles - successes, 'scalar')
    for i, ((start, token), (arrival, peer, pending), (end, _, result)) in enumerate(zip(starts, polls, results)):
        count = max(0, len(received) - i + 1) if i else 0
        if data_loss and i == 2:
            count = 1
        expect('parent queue at poll', (peer, int(pending)), (address, count))
        expect('poll order', start < arrival < end < start + 1, True)
        expect('poll result', int(result), 0 if count and not poll_loss else 25)  # SUCCESS or NO_DATA
        if count and not data_loss:
            expect('delivery and completion before expiry',
                   arrival < received[i - 1] <= completed[i - 1][0] < min(start + 1, deadline), True)
    return sent - attach


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=('debug', 'release'), default='debug')
    parser.add_argument('--verify-results', type=Path)
    args = parser.parse_args()
    (ROOT / 'out').mkdir(exist_ok=True)
    output = args.verify_results or Path(tempfile.mkdtemp(prefix='thread-sleepy-' + args.mode + '-', dir=ROOT / 'out'))
    print(output, flush=True)
    for run in (0, 1):
        offsets = {}
        for case in CASES:
            directory = output / f'{case}-{run}'
            if args.verify_results is None:
                directory.mkdir()
                with (directory / 'log').open('w') as stream:
                    subprocess.run([ROOT / 'bin/miot', '--' + args.mode, '-u', 'Cmdenv', '-f', 'omnetpp.ini',
                                    '-c', case, '-r', str(run), '--cmdenv-express-mode=false',
                                    '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ',
                                    '--result-dir=' + str(directory)], cwd=ROOT / 'examples/thread',
                                   timeout=120, check=True, stdout=stream, stderr=subprocess.STDOUT)
            offsets[case] = check(directory, case, run)
            print('PASS', case, run, flush=True)
        expect('matched attachment offsets', len(set(offsets[c] for c in CASES[:3])), 1)


if __name__ == '__main__':
    main()
