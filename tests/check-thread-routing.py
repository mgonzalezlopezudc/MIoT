# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise the three-router Thread line, lookup and forwarding controls."""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ('RouterLine', 'UnknownEndpoint', 'ExpiredLookup', 'AgedRoute', 'OlderFirst', 'FresherFirst',
         'PayloadSweep', 'ExtendedMeshBudget', 'MissingFragment', 'ShortMeshBudget', 'ShortIpBudget',
         'ShortQueryBudget')
PREFIX = 'fd12:3456:789a:1:'
SENDER, CHILD = PREFIX + ':4', PREFIX + ':1'
SOURCE_RLOC = PREFIX + '0:ff:fe00:c00'


def expect(label, observed, expected):
    if observed != expected:
        raise ValueError(f'{label}: expected {expected!r}, observed {observed!r}')


def run(directory, mode, config):
    directory.mkdir()
    with (directory / 'log').open('w') as stream:
        subprocess.run([ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-f', 'routing.ini', '-c', config,
                        '-r', '1', '--result-dir=' + str(directory)], cwd=ROOT / 'examples/thread',
                       timeout=240, check=True, stdout=stream, stderr=subprocess.STDOUT)


def check(directory, cfg):
    log = (directory / 'log').read_text()
    path, = directory.glob('*.sca')
    lines = path.read_text().splitlines()
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    expect('scalar run', lines[:2], ['version 3', 'run ' + run_id])
    for key, value in [('configname', cfg), ('inifile', 'routing.ini'), ('network', 'miot.examples.thread.ThreadLine'),
                       ('runnumber', '1'), ('seedset', '0'), ('iterationvars', '$raw=true')]:
        expect(key, [line for line in lines if line.startswith(f'attr {key} ')], [f'attr {key} {value}'])
    for marker in ('Simulation time limit reached -- at t=11s,', 'Calling finish() at end of Run #1...'):
        expect(marker, log.count(marker), 1)
    expect('undisposed objects', log.count('undisposed object:'), 0)
    expect('end of log', log.rstrip().endswith('\nEnd.'), True)

    def scalar(node, name, value, module='app[0]'):
        prefix = f'scalar ThreadLine.node[{node}].{module} {name} '
        expect(prefix, [line[len(prefix):] for line in lines if line.startswith(prefix)], [str(value)])

    def lookup(name, value, node=3):
        scalar(node, name, value, 'app[1]')

    def adaptation(node, name, value):
        scalar(node, name, value, 'wlan[0].lowpan')

    moved = cfg in ('OlderFirst', 'FresherFirst')
    parent = 2048 if moved else 1024
    scalar(0, 'attached', 1)
    scalar(0, 'childRloc16', parent + 1)
    scalar(1, 'liveChildren', int(not moved))
    scalar(2, 'liveChildren', int(moved))
    scalar(3, 'routeToLeader', 0 if cfg == 'AgedRoute' else 2048)
    for node in range(4):
        scalar(node, 'stableDataVersion', 2)
        scalar(node, 'networkDataVersion', 2 if node == 0 or (cfg == 'AgedRoute' and node == 3) else 3)
    if cfg == 'RouterLine':
        for marker in ('Thread accepted link locator=2048 inbound=2 outbound=3',
                       'Thread accepted link locator=1024 inbound=3 outbound=2',
                       'Thread route final=1024 next=2048 cost=3',
                       'Thread Network Data learned version=2 stable=2 stableOnly=1'):
            expect(marker, marker in log, True)
        expect('relay hop limits', re.findall(rf'Thread MPL relay source={SOURCE_RLOC} sequence=0 hopLimit=(\d+)', log),
               ['7', '6'])
        expect('repeated MPL packets', log.count(f'Thread MPL duplicate or cache full source={SOURCE_RLOC} sequence=0'), 2)
    if cfg == 'AgedRoute':
        expect('stale advertisement', log.count('Thread route expired final=1024'), 1)
    if cfg == 'ShortQueryBudget':
        expect('query hop limit', log.count(f'Thread MPL no relay source={SOURCE_RLOC} sequence=0 hopLimit=1 router=1'), 1)
        expect('query relays', log.count('Thread MPL relay source='), 0)

    queries = 2 if cfg == 'ExpiredLookup' else 1
    target = PREFIX + ':63' if cfg == 'UnknownEndpoint' else CHILD
    expect('query targets', re.findall(r'Address Query NON target=(\S+) peer=ff03::2', log), [target] * queries)
    lookup('addressQueries', queries)
    lookup('pendingDatagrams', 0)
    unresolved = cfg in ('UnknownEndpoint', 'AgedRoute', 'ShortQueryBudget')
    lookup('expiredDatagrams', int(unresolved))
    if unresolved:
        expect('expiry', log.count(f'Address Query expired target={target} waiting=1'), 1)
        lookup('releasedDatagrams', 0)
        lookup('acceptedNotifications', 0)
        expect('release', log.count('Release sequence='), 0)
        expect('delivery', log.count('Routed delivery'), 0)
        scalar(0, 'routedDeliveries', 0)
        return

    sizes = {'PayloadSweep': [75, 76, 80, 81, 220], 'ExtendedMeshBudget': [75],
             'MissingFragment': [220], 'ShortIpBudget': [12]}.get(cfg, [12, 12])
    lookup('releasedDatagrams', len(sizes))
    lookup('lastSelectedParent', parent)
    lookup('cacheHits', len(sizes) - queries)
    lookup('acceptedNotifications', 2 if cfg == 'OlderFirst' else queries)
    lookup('olderNotifications', int(cfg == 'FresherFirst'))
    if cfg != 'ShortMeshBudget':
        for node, count in [(1, queries), (2, int(moved))]:
            lookup('addressNotifications', count, node)
            lookup('notificationAcks', count, node)

    parents = [parent] * len(sizes)
    if cfg in ('RouterLine', 'ExpiredLookup'):
        query = ['Address Query NON', 'Address Notification CON', 'Resolved target']
        expected = query + ['Release sequence=1'] + (query if queries == 2 else []) + ['Release sequence=2']
        expect('query and cache order', re.findall(r'Address Query NON|Address Notification CON|Resolved target|Release sequence=\d+', log),
               expected)
    if moved:
        first = cfg == 'OlderFirst'
        ages = re.findall(rf'Address Notification CON target={CHILD} peer={SOURCE_RLOC} age=(\d+)', log)
        order = re.findall(r'Address Query NON|Address Notification CON|Resolved target|Keep fresher registration|Release sequence=\d+', log)
        expect('lookup and fresh probe order', order,
               ['Address Query NON', 'Address Notification CON', 'Resolved target', 'Release sequence=1',
                'Address Notification CON', 'Resolved target' if first else 'Keep fresher registration', 'Release sequence=2'])
        expect('notification order', ages, ['20', '1'] if first else ['1', '20'])
        selected = re.findall(rf'Resolved target={CHILD} parent=(\d+) age=(\d+)', log)
        expect('selection order', selected, ([('1024', '20')] if first else []) + [('2048', '1')])
        if first:
            parents[0] = 1024
        else:
            expect('ignore old mapping', log.count('Keep fresher registration parent=2048 ignored=1024 age=20'), 1)
    releases = re.findall(r'Release sequence=(\d+) parent=(\d+) target=(\S+) bytes=(\d+)', log)
    expect('released probes', releases, [(str(i), str(p), CHILD, str(size))
                                        for i, (p, size) in enumerate(zip(parents, sizes), 1)])

    # Match the ML-EID pair so the separate CoAP notification and ACK
    # (both also sent over the mesh) cannot supply a missing data transfer.
    hops = []
    deliveries = []
    for sequence, (size, selected) in enumerate(zip(sizes, parents), 1):
        deep = cfg == 'ExtendedMeshBudget'
        mesh = 0 if selected == 2048 else 6 if deep else 5
        limit = 1 if cfg == 'ShortIpBudget' else 32
        encoded = size + (25 if limit == 1 else 26)
        count = 3 if size == 220 else 1 + int(encoded > 106 - mesh)
        hops.append(f'link=0c00 next=0800 hopLimit={limit} ipv6Bytes={48 + size} meshBytes={mesh} '
                    f'budget={106 - mesh} encoded={encoded} frames={count}')
        if cfg in ('ShortMeshBudget', 'ShortIpBudget') or selected != parent:
            continue
        last_count = 3 if size == 220 else 1 + int(encoded > 106)
        hops.append(f'link={parent:04x} next={parent + 1:04x} hopLimit=31 ipv6Bytes={48 + size} '
                    f'meshBytes=0 budget=106 encoded={encoded} frames={last_count}')
        if cfg != 'MissingFragment':
            deliveries.append(f'sequence={sequence} bytes={size} from {SENDER} to {CHILD} via={parent} hopLimit=31')
    expect('per-hop adaptations', re.findall(rf'Thread unicast from={SENDER} to={CHILD} (.+)', log), hops)
    expect('application deliveries', re.findall(r'Routed delivery (.+)', log), deliveries)
    scalar(0, 'routedDeliveries', len(deliveries))

    if cfg in ('PayloadSweep', 'MissingFragment', 'ExtendedMeshBudget'):
        count = {'PayloadSweep': 9, 'ExtendedMeshBudget': 2, 'MissingFragment': 3}[cfg]
        adaptation(3, 'fragmentSent:count', count)
        adaptation(1, 'fragmentSent:count', {'PayloadSweep': 5, 'ExtendedMeshBudget': 0, 'MissingFragment': 3}[cfg])
        adaptation(0, 'reassemblyExpired:sum', int(cfg == 'MissingFragment'))
        adaptation(0, 'reassemblyCompleted:count', 2 if cfg == 'PayloadSweep' else 0)
        offsets = {'PayloadSweep': [0, 112] * 3 + [0, 112, 208],
                   'ExtendedMeshBudget': [0, 112], 'MissingFragment': [0, 112, 208]}[cfg]
        for stage, next_hop in [('source', '0800'), ('forward', '0400'), ('receive', '0400')]:
            hops_left = (15 if cfg == 'ExtendedMeshBudget' else 8) - int(stage != 'source')
            matches = re.findall(rf'Thread mesh {stage} origin=0c00 next={next_hop} final=0400 '
                                 rf'hops={hops_left} offset=(\d+)', log)
            expect(stage + ' fragment offsets', list(map(int, matches)), offsets)
        suppressions = re.findall(r'Thread fragment suppressed (.+)', log)
        expect('suppression', suppressions, ['origin=0400 final=0401 offset=120'] if cfg == 'MissingFragment' else [])
    if cfg == 'ShortMeshBudget':
        expect('no remaining mesh hop', log.count('Thread mesh forward origin=0c00'), 0)
        expect('one-hop mesh source', 'Thread mesh source origin=0c00 next=0800 final=0400 hops=1 offset=-1' in log, True)
    if cfg == 'ShortIpBudget':
        expect('exhausted IPv6 hop limit', log.count('datagram hopLimit reached zero'), 1)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='debug')
    parser.add_argument('--verify-results', type=Path, help='check a previously collected set of twelve runs')
    args = parser.parse_args()
    output = args.verify_results or Path(tempfile.mkdtemp(prefix='thread-routing-' + args.mode + '-', dir=ROOT / 'out'))
    print(output, flush=True)
    for config in CASES:
        if args.verify_results is None:
            run(output / config, args.mode, config)
        check(output / config, config)
        print('PASS', config, flush=True)
