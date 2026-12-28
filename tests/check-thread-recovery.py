# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check Thread reattachment, CoAP recovery and the stale-binding controls."""
import argparse
from collections import Counter, defaultdict
from dataclasses import dataclass
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = ('Reparent', 'Unbroken', 'StaleMapping', 'IdReuse')
PREFIX = 'fd12:3456:789a:1:'
SENDER = PREFIX + '0:ff:fe00:c00'
OLD_PARENT = PREFIX + '0:ff:fe00:400'
CHILD_PEER = 'fe80::23:4567:89ab:cdef'
OLD_PEER = 'fe80::a023:4567:89ab:cdef'
CUT, DEADLINE = 12, 132
LOG_PREFIX = r'^\[\w+\] event=(\d+) time=([\d.]+) module=\w+\.node\[(\d+)\]\.([^:]+): (.*)$'


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def one(label, rows):
    expect(f'{label} count', len(rows), 1)
    return rows[0]


def endpoint(target):
    return PREFIX + f':{target}'


@dataclass
class Entry:
    event: int
    time: Decimal
    node: int
    module: str
    body: str


class Evidence:
    def __init__(self, directory, config, controls):
        log = (directory / 'log').read_text()
        scalar_path = one('scalar file', list(directory.glob('*.sca')))
        self.lines = scalar_path.read_text().splitlines()
        self.network = 'ThreadControls' if controls else 'ThreadLine'
        self.limit = 80 if controls else DEADLINE
        run_id = one('assigned run ID', re.findall(r'^Assigned runID=(\S+)$', log, re.M))
        expect('scalar run header', self.lines[:2], ['version 3', f'run {run_id}'])
        expect('log configuration', log.count(f'Preparing for running configuration {config}, run #1...'), 1)
        for key, value in {
            'configname': config, 'inifile': 'recovery.ini', 'network': 'miot.examples.thread.' + self.network,
            'runnumber': '1', 'repetition': '0', 'seedset': '0', 'iterationvars': '$raw=true',
        }.items():
            expect(key, self.values(f'attr {key} '), [value])
        break_at = '900s' if config == 'Unbroken' else '12s'
        for key, value in {
            'sim-time-limit': f'{self.limit}s', '*.radioMedium.pathLoss.breakAt': break_at,
            '*.radioMedium.pathLoss.restoreAt': '1000s', '*.radioMedium.pathLoss.sensor': '0',
            '*.radioMedium.pathLoss.primary': '1', '*.radioMedium.pathLoss.alternate': '2',
            '*.node[0].app[0].childTimeout': '30s', '*.node[3].app[1].cacheLifetime': '150s',
        }.items():
            expect(key, self.values(f'config {key} ')[:1], [value])
        expect('termination time', re.findall(r'Simulation time limit reached -- at t=(\S+),', log),
               [f'{self.limit}s'])
        expect('finish', log.count('Calling finish() at end of Run #1...'), 1)
        expect('runtime errors', log.count('<!> Error:'), 0)
        expect('undisposed objects', log.count('undisposed object:'), 0)
        expect('end of log', log.rstrip().endswith('\nEnd.'), True)
        self.entries = [Entry(int(event), Decimal(time), int(node), module, body)
                        for event, time, node, module, body in re.findall(LOG_PREFIX, log, re.M)]
        self.module_entries = defaultdict(list)
        for entry in self.entries:
            self.module_entries[entry.node, entry.module].append(entry)

    def values(self, prefix):
        return [line[len(prefix):] for line in self.lines if line.startswith(prefix)]

    def scalar(self, node, name, value, module='app[0]'):
        key = f'scalar {self.network}.node[{node}].{module} {name} '
        expect(key, self.values(key), [str(value)])

    def find(self, pattern):
        return [(entry, match.groups()) for entry in self.entries
                if (match := re.fullmatch(pattern, entry.body))]

    def at(self, node, module, pattern):
        return [entry for entry in self.module_entries[node, module] if re.fullmatch(pattern, entry.body)]


def check_registration(evidence, node, router, target, locator, peer):
    binding = one(f'node {node} registration at router {router}', evidence.at(
        router, 'app[0]', rf'Registered child {peer} locator={locator} endpoint={endpoint(target)}'))
    attached = one(f'node {node} attachment at {locator}', evidence.at(
        node, 'app[0]', rf'Child attached locator={locator} endpoint={endpoint(target)} '
        rf'address={PREFIX}0:ff:fe00:{locator:x} SET=\d+ at=[\d.]+'))
    route = one(f'router {router} child route for target {target}', evidence.at(
        router, 'app[0]', rf'Thread child route added {endpoint(target)}'))
    expect('registration, attachment and route order', binding.event < attached.event < route.event, True)
    return attached, route


def check_lifecycle(evidence, config, controls):
    moved = config != 'Unbroken'
    first, _ = check_registration(evidence, 0, 1, 1, 1025, CHILD_PEER)
    expect('initial attachment before cut', first.time < CUT, True)
    evidence.scalar(0, 'attached', 1)
    evidence.scalar(0, 'childRloc16', 2049 if moved else 1025)
    evidence.scalar(1, 'liveChildren', 1 + (config == 'IdReuse') if controls else int(not moved))
    evidence.scalar(2, 'liveChildren', int(moved))
    evidence.scalar(1, 'expiredChildren', int(moved))
    evidence.scalar(1, 'tableFull', 0)
    evidence.scalar(3, 'routeToLeader', 2048)
    evidence.scalar(2, 'routeToLeader', 1024)
    replies = evidence.at(1, 'app[0]', rf'ChildUpdateResponse from {OLD_PEER} to {CHILD_PEER} .*')
    expect('initial Child Update reply before cut', any(first.time < row.time < CUT for row in replies), True)
    restarts = evidence.at(0, 'app[0]', 'Restarting parent discovery after Child Update failure')
    expired = evidence.at(1, 'app[0]', rf'Expired child {CHILD_PEER} locator=1025')
    removals = evidence.at(1, 'app[0]', rf'Thread child route removed {endpoint(1)}')
    expect('rediscovery, expiry and route removal count', [len(rows) for rows in (restarts, expired, removals)],
           [int(moved)] * 3)
    if not moved:
        expect('one attachment at the original parent',
               len(evidence.at(0, 'app[0]', r'Child attached .*')), 1)
        expect('old parent continues answering updates', any(row.time > CUT for row in replies), True)
        return None, None
    expect('no old-parent Child Update reply after cut', all(row.time < CUT for row in replies), True)
    restart, expiry, removal = restarts[0], expired[0], removals[0]
    retired = one('retirement of original locator', evidence.at(0, 'app[0]', 'Retiring child locator=1025 pending=1'))
    updates = [row for row in evidence.at(0, 'app[0]',
               rf'ChildUpdateRequest from {CHILD_PEER} to {OLD_PEER} .*') if row.time >= CUT]
    expect('failed Child Update attempts', len(updates), 3)
    expect('retry and restart intervals',
           [later.time - earlier.time for earlier, later in zip(updates, updates[1:] + [restart])], [1, 1, 1])
    expect('retirement during rediscovery', retired.event, restart.event)
    attached, _ = check_registration(evidence, 0, 2, 1, 2049, CHILD_PEER)
    expect('attachment count at the original and new parent',
           len(evidence.at(0, 'app[0]', r'Child attached .*')), 2)
    expect('rediscovery, reattachment and lease expiry order',
           CUT <= updates[0].time < restart.time < attached.time < expiry.time, True)
    expect('old route removed at expiry', removal.event, expiry.event)
    return attached, expiry


def check_gets(evidence, config, schedule):
    admitted, routed, delivered, matched = {}, {}, {}, {}
    for pattern, table in (
        (r'Admitted GET token=(\d+) target=(\d+) at=([\d.]+)', admitted),
        (r'Route GET token=(\d+) target=(\d+) parent=(\d+) at=([\d.]+)', routed),
        (r'Child GET token=(\d+) endpoint=(\S+) parent=(\d+) at=([\d.]+)', delivered),
        (r'Matched GET token=(\d+) peer=(\S+) parent=(\d+) issued=([\d.]+) received=([\d.]+)', matched),
    ):
        for row, (token, *fields, time) in evidence.find(pattern):
            token = int(token)
            expect(f'{pattern} timestamp for token {token}', Decimal(time), row.time)
            expect(f'{pattern} duplicate token {token}', token in table, False)
            table[token] = (row, fields)
    expect('scheduled GETs', [(row.time, int(fields[0])) for row, fields in admitted.values()], schedule)
    expect('unique GET tokens in schedule order', list(admitted), list(range(1, len(schedule) + 1)))
    expect('routed tokens', sorted(routed), sorted(admitted))
    expect('matched reply tokens', sorted(matched), sorted(delivered))
    expect('served token belongs to this run', set(delivered) <= set(admitted), True)
    for token, (sent, fields) in admitted.items():
        target = int(fields[0])
        sent_on, (routed_target, parent) = routed[token]
        expect(f'token {token} target when routed', int(routed_target), target)
        for row in (sent, sent_on):
            expect(f'token {token} sender', (row.node, row.module), (3, 'app[1]'))
        expect(f'token {token} admission before release', sent.event <= sent_on.event, True)
        if token not in matched:
            continue
        served, resource = delivered[token]
        reply, response = matched[token]
        child_node = {1: 0, 5: 4, 6: 5}[target]
        expect(f'token {token} server', (served.node, served.module, resource),
               (child_node, 'app[1]', [endpoint(target), parent]))
        peer, reported_parent, issued = response
        expect(f'token {token} reply', (reply.node, reply.module, peer, reported_parent, Decimal(issued)),
               (3, 'app[1]', endpoint(target), parent, sent.time))
        expect(f'token {token} request and reply order', sent_on.event < served.event < reply.event, True)
        expect(f'token {token} reply before horizon', reply.time <= evidence.limit, True)
        locator = int(parent) + (2 if target == 6 else 1)
        pattern = rf'Thread unicast from={SENDER} to={endpoint(target)} '
        hops = [
            (3, r'link=0c00 next=0800 .*'),
            (int(parent) // 1024, rf'link={int(parent):04x} next={locator:04x} .*'),
        ]
        last = sent_on
        for node, route in hops:
            hop = one(f'token {token} request adaptation at node {node}', [
                row for row in evidence.at(node, 'wlan[0].lowpan', pattern + route)
                if sent_on.event < row.event < served.event
            ])
            expect(f'token {token} hop order', last.event < hop.event, True)
            last = hop
    for name, count in {
        'admittedGets': len(schedule), 'matchedGets': len(matched), 'unansweredGets': len(schedule) - len(matched),
        'releasedDatagrams': len(schedule), 'pendingDatagrams': 0, 'expiredDatagrams': 0,
        'capacityRejected:count': 0, 'retransmission:count': 0,
    }.items():
        evidence.scalar(3, name, count, 'app[1]')
    counts = Counter(row.node for row, _ in delivered.values())
    resources = {'IdReuse': (0, 4, 5), 'StaleMapping': (0, 5)}.get(config, (0,))
    for node in resources:
        evidence.scalar(node, 'receivedGets', counts[node], 'app[1]')
    return admitted, routed, matched


def check_cache(evidence, schedule, routed, lookup_tokens):
    queries = evidence.find(r'Address Query NON target=(\S+) peer=(\S+) age=0')
    resolved = evidence.find(r'Resolved target=(\S+) parent=(\d+) age=\d+')
    notices = evidence.find(r'Address Notification CON target=(\S+) peer=(\S+) age=\d+')
    expect('query, notification, resolution counts',
           [len(rows) for rows in (queries, notices, resolved)], [len(lookup_tokens)] * 3)
    for token, query, notice, resolution in zip(lookup_tokens, queries, notices, resolved):
        time, target = schedule[token - 1]
        released, (_, parent) = routed[token]
        query_row, query_fields = query
        notice_row, notice_fields = notice
        resolved_row, resolved_fields = resolution
        want = endpoint(target)
        expect('query from client', (query_row.node, query_row.module, query_row.time, query_fields),
               (3, 'app[1]', time, (want, 'ff03::2')))
        expect('notification from parent', (notice_row.node, notice_row.module, notice_fields),
               (int(parent) // 1024, 'app[1]', (want, SENDER)))
        expect('resolution at client', (resolved_row.node, resolved_row.module, resolved_fields),
               (3, 'app[1]', (want, parent)))
        expect('lookup event order', query_row.event < notice_row.event < resolved_row.event <= released.event, True)
    for name, count in {
        'addressQueries': len(lookup_tokens), 'acceptedNotifications': len(lookup_tokens),
        'cacheHits': len(schedule) - len(lookup_tokens), 'lastSelectedParent': int(routed[len(schedule)][1][1]),
    }.items():
        evidence.scalar(3, name, count, 'app[1]')


def check_no_route(evidence, routed, token, expiry):
    error, _ = one('no-route reception', evidence.find(r'Thread no route .*'))
    expect('code-zero no-route reception quoting original endpoint', (error.node, error.module, error.body),
           (3, 'ipv6.icmpv6', f'Thread no route code=0 from={OLD_PARENT} to={SENDER} '
            f'quoted={endpoint(1)} interface=wlan0 at={error.time}'))
    rejected, fields = routed[token]
    expect('stale binding', fields, ['1', '1024'])
    expect('lease expiry, stale release and no-route reception', expiry.event < rejected.event < error.event, True)
    source = one('mesh source for stale request', [
        row for row in evidence.at(3, 'wlan[0].lowpan',
                                   rf'Thread unicast from={SENDER} to={endpoint(1)} link=0c00 next=0800 .*')
        if rejected.event < row.event < error.event
    ])
    stages = [
        (2, 'wlan[0].lowpan', r'Thread mesh forward origin=0c00 next=0400 final=0400 hops=7 offset=-1'),
        (1, 'wlan[0].lowpan', r'Thread mesh receive origin=0c00 next=0400 final=0400 hops=7 offset=-1'),
        (1, 'ipv6.ipv6', 'unroutable, sending ICMPv6_DESTINATION_UNREACHABLE'),
        (1, 'wlan[0].lowpan', rf'Thread unicast from={OLD_PARENT} to={SENDER} link=0400 next=0800 .*'),
        (2, 'wlan[0].lowpan', r'Thread mesh forward origin=0400 next=0c00 final=0c00 hops=7 offset=-1'),
        (3, 'wlan[0].lowpan', r'Thread mesh receive origin=0400 next=0c00 final=0c00 hops=7 offset=-1'),
    ]
    for node, module, pattern in stages:
        source = one(f'node {node} stale request or error path', [
            row for row in evidence.at(node, module, pattern) if source.event < row.event < error.event
        ])
    expect('original endpoint has no final hop after expiry', [
        row for row in evidence.at(1, 'wlan[0].lowpan',
                                   rf'Thread unicast from={SENDER} to={endpoint(1)} link=0400 next=0401 .*')
        if row.event > rejected.event
    ], [])
    evidence.scalar(3, 'noRouteInvalidations', 1, 'app[1]')
    return error


def check(directory, config):
    controls = config in ('StaleMapping', 'IdReuse')
    reuse = config == 'IdReuse'
    evidence = Evidence(directory, config, controls)
    attached, expiry = check_lifecycle(evidence, config, controls)
    stale_time = 61 if reuse else 45
    schedule = ([(8, 1), (10, 6), (stale_time, 1), (stale_time + 2, 1), (stale_time + 4, 6)]
                if controls else [(9, 1)] + [(time, 1) for time in range(13, DEADLINE, 2)])
    if reuse:
        schedule.append((67, 5))
    admitted, routed, matched = check_gets(evidence, config, schedule)
    replies = set(matched)
    if controls:
        control, _ = check_registration(evidence, 5, 1, 6, 1026, 'fe80::e023:4567:89ab:cdef')
        expect('unaffected child attached before initial GET', control.time < 10, True)
        evidence.scalar(5, 'attached', 1)
        evidence.scalar(5, 'childRloc16', 1026)
        evidence.scalar(4, 'attached', int(reuse))
        if reuse:
            replacement, replacement_route = check_registration(evidence, 4, 1, 5, 1025,
                                                                 'fe80::d023:4567:89ab:cdef')
            expect('old lease expires before address reuse and stale GET',
                   expiry.time < replacement.time < replacement_route.time < stale_time, True)
            evidence.scalar(4, 'childRloc16', 1025)
        error = check_no_route(evidence, routed, 3, expiry)
        expect('post-error requests', error.event < admitted[4][0].event < admitted[5][0].event, True)
        expect('stale request after reattachment', attached.time < stale_time, True)
        expect('control GET destinations by parent', [int(fields[-1]) for _, fields in routed.values()],
               [1024, 1024, 1024, 2048, 1024] + ([1024] if reuse else []))
        expect('control reply tokens', replies, set(admitted) - {3})
        check_cache(evidence, schedule, routed, [1, 2, 4] + ([6] if reuse else []))
        print(f'{config} code-zero no-route at {error.time}s, '
              f'repaired reply at {matched[4][0].time}s', flush=True)
        return
    expect('warm-up before the cut', 1 in replies and matched[1][0].time < CUT, True)
    if config == 'Unbroken':
        expect('all requests answered', replies, set(admitted))
        expect('every GET uses the old parent', {fields[-1] for _, fields in routed.values()}, {'1024'})
        expect('no cache invalidation', evidence.find(r'Thread no route .*'), [])
        evidence.scalar(3, 'noRouteInvalidations', 0, 'app[1]')
        check_cache(evidence, schedule, routed, [1])
        print('Unbroken answered the warm-up GET and all 60 measured GETs by 132s', flush=True)
        return
    first_stale = next((token for token, (row, _) in routed.items() if row.event > expiry.event), None)
    if first_stale is None or first_stale == len(schedule):
        raise ValueError('no post-expiry probe with a subsequent scheduled lookup')
    error = check_no_route(evidence, routed, first_stale, expiry)
    repair = first_stale + 1
    expect('cache invalidation before next send', error.event < admitted[repair][0].event, True)
    expect('parent switches after invalidation', [int(fields[-1]) for _, fields in routed.values()],
           [1024] * first_stale + [2048] * (len(schedule) - first_stale))
    check_cache(evidence, schedule, routed, [1, repair])
    post_cut = replies - {1}
    expect('no reply to a probe sent via the old parent after the cut', all(token >= repair for token in post_cut),
           True)
    if not post_cut:
        raise ValueError('recovery timed out after 120s without a matching post-reattachment reply')
    recovered = min(post_cut, key=lambda token: matched[token][0].event)
    expect('recovery GET issued after reattachment', admitted[recovered][0].time > attached.time, True)
    reply = matched[recovered][0]
    unanswered = len(schedule) - 1 - len(post_cut)
    print(f'Reparent attached at {attached.time}s, invalidated the old mapping at {error.time}s, '
          f'first post-reattachment reply at {reply.time}s ({reply.time - CUT}s after the cut). '
          f'{unanswered} of 60 post-cut GETs unanswered at {DEADLINE}s.', flush=True)


def run(directory, mode, config):
    directory.mkdir()
    with (directory / 'log').open('w') as stream:
        subprocess.run(
            [ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', 'recovery.ini', '-c', config, '-r', '1',
             '--cmdenv-express-mode=false', '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ',
             '--result-dir=' + str(directory)],
            cwd=ROOT / 'examples/thread', timeout=240, check=True, stdout=stream, stderr=subprocess.STDOUT,
        )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--verify-results', type=Path, help='check a previously collected set of four runs')
    args = parser.parse_args()
    output = args.verify_results
    if output is None:
        (ROOT / 'out').mkdir(exist_ok=True)
        output = Path(tempfile.mkdtemp(prefix=f'thread-recovery-{args.mode}-', dir=ROOT / 'out'))
    print(output, flush=True)
    for config in CASES:
        try:
            if args.verify_results is None:
                run(output / config, args.mode, config)
            check(output / config, config)
        except (ValueError, OSError, subprocess.SubprocessError) as error:
            parser.exit(1, f'{config}: {error}\n')
        print('PASS', config, flush=True)


if __name__ == '__main__':
    main()
