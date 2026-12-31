# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check individual Matter interactions during Thread reparenting and discovery."""
import argparse
from dataclasses import dataclass
from decimal import Decimal
from pathlib import Path
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ENDPOINT = 'fd12:3456:789a:1::1'
CONTROLLER_RLOC = 'fd12:3456:789a:1:0:ff:fe00:c00'
CONTROLLER = 'ThreadLine.node[3].app[2]'
LIGHT = 'ThreadLine.node[0].app[2]'
RESOLVER = 'ThreadLine.node[3].app[1]'
CHILD = 'ThreadLine.node[0].app[0]'
OLD_PARENT = 'ThreadLine.node[1].app[0]'
CONTROLLER_LOWPAN = 'ThreadLine.node[3].wlan[0].lowpan'
BORDER_CONTROLLER = 'ThreadBorder.backbone.app[1]'
BORDER_LIGHT = 'ThreadBorder.node[0].app[3]'
BROWSER = 'ThreadBorder.backbone.app[0]'
REGISTRAR = 'ThreadBorder.node[1].app[2]'
LINK_CUT = Decimal(12)
UNCUT = ('--*.radioMedium.pathLoss.breakAt=900s',)
SHORT_BUDGET = ('--*.node[3].app[2].interval=4s', '--*.node[3].app[2].maxRetries=2')
LATE_RETRY = ('--*.node[3].app[2].actions="toggle read"', '--*.node[3].app[2].interval=1s',
              '--*.node[3].app[2].retryTimeout=40s', '--*.node[3].app[1].cacheLifetime=25s')
SUPPRESS_REPLY = ('--*.node[0].app[2].dropFirstResponse=true',)

# Inspect controller sends before UDP encapsulation. The recorder logs the
# packet before applying its filter, so these checks need no capture file.
CAPTURE = ('--*.node[3].numPcapRecorders=1', '--*.node[3].pcapRecorder[*].cmdenv-log-level=info',
           '--*.node[3].pcapRecorder[*].moduleNamePatterns="app[2]"',
           '--*.node[3].pcapRecorder[*].sendingSignalNames="packetSent"',
           '--*.node[3].pcapRecorder[*].receivingSignalNames=""',
           '--*.node[3].pcapRecorder[*].packetFilter="NoPacketsShouldMatchThisName"')

EVENT = re.compile(r'^\*\* Event #(\d+) +t=([\d.]+) +on (.+?) in (\S+) \(')
LOG = re.compile(r'^\[\w+\] event=(\d+) time=([\d.]+) module=(\S+): (.*)$')


def require(condition, context):
    if not condition:
        raise ValueError(context)


@dataclass(order=True, frozen=True)
class Event:
    number: int
    time: Decimal


class Evidence:
    def __init__(self, directory, config, run_number, limit):
        self.events = {}
        self.scalars = {}
        trace = (directory / 'trace.log').read_text()
        for line in trace.splitlines():
            banner = EVENT.match(line)
            message = LOG.match(line)
            if banner:
                number, time, body, module = banner.groups()
            elif message:
                number, time, module, body = message.groups()
            else:
                continue
            self.events.setdefault(module, []).append((body.rstrip(), Event(int(number), Decimal(time))))
        run_id, = re.findall(r'^Assigned runID=(\S+)$', trace, re.M)
        require(re.search(rf'^<!> Simulation time limit reached -- at t={limit}s,', trace, re.M),
                f'run did not reach {limit}s')
        scalar_file, = directory.glob('*.sca')
        lines = scalar_file.read_text().splitlines()
        for entry in (f'run {run_id}', f'attr configname {config}', f'attr runnumber {run_number}',
                      f'attr iterationvars $raw={str(bool(run_number)).lower()}', 'attr seedset 0',
                      f'config sim-time-limit {limit}s'):
            require(entry in lines, f'missing run metadata {entry}')
        for line in lines:
            if line.startswith('scalar '):
                _, module, name, value = line.split(maxsplit=3)
                self.scalars.setdefault((module, name), []).append(value)

    def find(self, module, prefix):
        return [(body, event) for body, event in self.events.get(module, ()) if body.startswith(prefix)]

    def one(self, module, prefix):
        matches = self.find(module, prefix)
        require(len(matches) == 1, f'{module} expected one {prefix!r}, found {matches}')
        return matches[0][1]

    def packet_events(self, module, packet):
        return [event for _, event in self.find(module, f'{packet} (inet::Packet)')]

    def scalar(self, module, name, value):
        actual = self.scalars.get((module, name))
        require(actual == [str(value)], f'{module} {name} expected {value}, got {actual}')

    def application(self, controller, light, *, completed, retries, timeouts=0, duplicates=0):
        for name, value in dict(completed=completed, retries=retries, timeouts=timeouts, rejected=0).items():
            self.scalar(controller, name, value)
        commands = int(completed >= 2)
        for name, value in dict(commands=commands, finalOn=commands, duplicates=duplicates, rejected=0).items():
            self.scalar(light, name, value)

    def requests(self, controller, count):
        parent = controller.rsplit('.', 1)[0]
        timers = [event for _, event in self.find(controller, 'MatterRequest (omnetpp::cMessage)')]
        sends = self.packet_events(parent + '.udp', 'MatterRequest')
        expected_timers = len(sends) + len(self.find(controller, 'Matter exchange '))
        require(len(sends) == count and len(timers) == expected_timers,
                f'{controller} request timers {timers}, UDP sends {sends}, expected {count} sends')
        for timer, send in zip(timers, sends):
            require(timer < send and timer.time == send.time, 'request timer and UDP send do not match')
        return sends

    def toggle_attempts(self, sends, count):
        # The local request has a 14-byte header and a 16-byte simulated trailer.
        # InvokeRequest on exchange 2, endpoint 1, On/Off cluster 6, command 2.
        toggle = bytes.fromhex("00010000 02000000 0508 0200 0100 "
                               "1528002801360215370024000124010624020218350118181824ff0118") + bytes(16)
        recorded = self.find('ThreadLine.node[3].pcapRecorder[0]',
                             f'Recording packet, source = {CONTROLLER}, direction = 1, packet = (Packet)MatterRequest ')
        require(len(recorded) == len(sends), 'missing controller request bytes')
        timers = self.find(CONTROLLER, 'MatterRequest (omnetpp::cMessage)')
        for i in range(1, count + 1):
            body, event = recorded[i]
            require(event == timers[i][1] and event < sends[i] and event.time == sends[i].time,
                    f'uncorrelated request at attempt {i}')
            match = re.search(r'MatterRequest \(59 B\) BytesChunk, bytes = \{([0-9, ]+)\}\.$', body)
            require(match and bytes(map(int, match[1].split(','))) == toggle,
                    f'expected exchange 2 Toggle at attempt {i}, got {body}')

    def responses(self, light, count):
        responses = self.packet_events(light.rsplit('.', 1)[0] + '.udp', 'MatterResponse')
        require(len(responses) == count, f'{light} expected {count} outgoing replies, got {responses}')
        return responses

    def paths(self, sends, parents):
        requests = self.packet_events(CONTROLLER_LOWPAN, 'MatterRequest')
        unicasts = {event: body for body, event in self.find(
            CONTROLLER_LOWPAN, f'Thread unicast from={CONTROLLER_RLOC} to={ENDPOINT} ')}
        mesh_sources = {event: body for body, event in self.find(CONTROLLER_LOWPAN, 'Thread mesh source ')}
        require(len(requests) == len(sends) == len(parents), 'missing Matter request at 6LoWPAN')
        for index, (send, request, parent) in enumerate(zip(sends, requests, parents)):
            require(send < request and (index + 1 == len(sends) or request < sends[index + 1]),
                    '6LoWPAN request outside its UDP send window')
            unicast = unicasts.get(request, '')
            mesh = mesh_sources.get(request, '')
            if parent == 1024:
                require(' next=0800 ' in unicast and ' final=0400 ' in mesh,
                        f'Matter request did not use router 2048 to reach router {parent}: {unicast} {mesh}')
            else:
                require(' next=0800 ' in unicast and ' meshBytes=0 ' in unicast and not mesh,
                        f'Matter request did not go directly to router {parent}: {unicast} {mesh}')

    def attachments(self, move):
        attachments = self.find(CHILD, 'Child attached locator=')
        expected = [1025, 2049] if move else [1025]
        require(len(attachments) == len(expected), f'unexpected attachments {attachments}')
        for (body, _), locator in zip(attachments, expected):
            require(body.startswith(f'Child attached locator={locator} endpoint={ENDPOINT} '), body)
        self.scalar(CHILD, 'childRloc16', expected[-1])
        return [event for _, event in attachments]


def check_routed(evidence, profile):
    unbroken = profile in {'unbroken', 'unbroken-short'}
    interrupted = profile == 'interrupted'
    replay = profile == 'reply-lost'
    reply_control = profile == 'reply-kept'
    late_retry = replay or reply_control
    stale = profile == 'stale'
    attached = evidence.attachments(move=not unbroken)
    expired = evidence.find(OLD_PARENT, 'Expired child fe80::23:4567:89ab:cdef locator=1025')
    if unbroken:
        require(not expired, 'old child registration expired with the original link intact')
    else:
        expiry, = [event for _, event in expired]
        require(attached[0].time < LINK_CUT < attached[1].time < expiry.time,
                'attachment and registration expiry do not bracket the link cut')

    sends = evidence.requests(CONTROLLER, 4 if stale or interrupted else 2 if reply_control else 3)
    require(attached[0] < sends[0] and sends[0].time == 9, 'first request did not start at 9s after attachment')
    initial = evidence.one(RESOLVER, f'Resolved target={ENDPOINT} parent=1024 ')
    require(sends[0] < initial, 'first request did not precede resolution via the original parent')

    if late_retry:
        evidence.paths(sends, (1024, 2048, 2048) if replay else (1024, 1024))
        toggle = evidence.one(LIGHT, f'Matter command=2 on=1 version=1 peer={CONTROLLER_RLOC}')
        final = evidence.one(CONTROLLER, 'Matter report on=1 version=1')
        require(initial < toggle and toggle.time < LINK_CUT, 'initial Toggle did not reach the original parent')
        responses = evidence.responses(LIGHT, 2)
        if replay:
            replacement = evidence.one(RESOLVER, f'Resolved target={ENDPOINT} parent=2048 ')
            duplicate = evidence.one(LIGHT, f'Matter duplicate from {CONTROLLER_RLOC}')
            require(expiry < sends[1] < replacement < duplicate < responses[0] < sends[2] < responses[1] < final
                    and sends[1].time - sends[0].time == 40 and duplicate.time == responses[0].time,
                    'reply loss did not lead to an answered duplicate after reparenting')
        else:
            require(toggle < responses[0] < sends[1] < responses[1] < final and final.time < LINK_CUT,
                    'without suppression, Toggle and Read did not finish before the cut')
        evidence.application(CONTROLLER, LIGHT, completed=2, retries=int(replay), duplicates=int(replay))
        print(f'Toggle at {toggle.time}s, final Read at {final.time}s')
        return

    evidence.toggle_attempts(sends, 3 if interrupted else 2 if stale else 1)
    first = evidence.one(CONTROLLER, 'Matter report on=0 version=0')
    interval = 4 if interrupted or profile == 'unbroken-short' else 40
    require(initial < first < sends[1] and first.time < LINK_CUT < sends[1].time
            and sends[1].time - first.time == interval, 'warm-up Read and second request timing')
    evidence.paths(sends, (1024, 1024, 2048, 2048) if stale else (1024,) * len(sends))
    evidence.scalar(RESOLVER, 'noRouteInvalidations', int(stale))
    errors = evidence.find('ThreadLine.node[3].ipv6.icmpv6', 'Thread no route code=0 ')
    if stale:
        error, = [event for body, event in errors if body.startswith(
            f'Thread no route code=0 from=fd12:3456:789a:1:0:ff:fe00:400 to={CONTROLLER_RLOC} '
            f'quoted={ENDPOINT} interface=wlan0 ')]
        replacement = evidence.one(RESOLVER, f'Resolved target={ENDPOINT} parent=2048 ')
        require(len(errors) == 1 and expiry < sends[1] < error < sends[2] < replacement
                and sends[2].time - sends[1].time == 2, 'stale route error did not precede retry resolution')
    else:
        require(not errors, f'unexpected no-route notifications {errors}')

    if interrupted:
        timeout = evidence.one(CONTROLLER, 'Matter exchange 2 timed out, stopping script')
        attempts = sends[1:] + [timeout]
        require(timeout < attached[1] and all(b.time - a.time == 2 for a, b in zip(attempts, attempts[1:])),
                'Toggle did not exhaust its retry budget before reattachment')
        require(len(evidence.find(CONTROLLER, 'Matter report ')) == 1, 'unexpected report after timeout')
        evidence.responses(LIGHT, 1)
        evidence.application(CONTROLLER, LIGHT, completed=1, retries=2, timeouts=1)
        print(f'Toggle timed out at {timeout.time}s, child reattached at {attached[1].time}s')
        return

    toggle = evidence.one(LIGHT, f'Matter command=2 on=1 version=1 peer={CONTROLLER_RLOC}')
    final = evidence.one(CONTROLLER, 'Matter report on=1 version=1')
    warm_reply, toggle_reply, final_reply = evidence.responses(LIGHT, 3)
    resolved = replacement if stale else sends[1]
    require(sends[0] < warm_reply < first and resolved < toggle < toggle_reply < sends[-1] < final_reply < final
            and toggle.time == toggle_reply.time, 'Read, Toggle and final Read did not complete in order')
    evidence.application(CONTROLLER, LIGHT, completed=3, retries=int(stale))
    print(f'initial Read at {first.time}s, Toggle at {toggle.time}s, final Read at {final.time}s')


def check_border(evidence, expired):
    registration, = evidence.find(REGISTRAR, f'Registered light._matter._tcp.local address={ENDPOINT} until=')
    body, registered = registration
    expiry = Decimal(body.rsplit('=', 1)[1])
    browse_start = evidence.one(BROWSER, 'serviceStart (omnetpp::cMessage)')
    browse, = [event for event in evidence.packet_events('ThreadBorder.backbone.udp', 'ThreadDns')
               if event.time == browse_start.time]
    browse_received, = [event for event in evidence.packet_events(REGISTRAR, 'ThreadDns') if event > browse]
    require(registered < browse_start < browse < browse_received and browse.time == 7
            and expiry - registered.time == (1 if expired else 60),
            'service registration and browse timing')
    require((expiry < browse_received.time) == expired, 'wrong registration validity when browse reached registrar')
    evidence.scalar(REGISTRAR, 'registrations', 1)
    evidence.scalar(REGISTRAR, 'answers', int(not expired))
    evidence.scalar(BROWSER, 'discoveries', int(not expired))
    sends = evidence.requests(BORDER_CONTROLLER, 0 if expired else 3)
    evidence.responses(BORDER_LIGHT, 0 if expired else 3)
    if not expired:
        discovered = evidence.one(BORDER_CONTROLLER, f'Matter controller discovered {ENDPOINT}')
        first = evidence.one(BORDER_CONTROLLER, 'Matter report on=0 version=0')
        toggle = evidence.one(BORDER_LIGHT, 'Matter command=2 on=1 version=1 peer=2001:db8:1::2')
        final = evidence.one(BORDER_CONTROLLER, 'Matter report on=1 version=1')
        require(browse_received < discovered < sends[0] < first < sends[1] < toggle < sends[2] < final,
                'discovery and Matter actions did not occur in order')
    evidence.application(BORDER_CONTROLLER, BORDER_LIGHT, completed=0 if expired else 3, retries=0)
    print(f'service lease ends at {expiry}s, browse reached registrar at {browse_received.time}s')


def run(directory, mode, scenario, ini, config, run_number, limit, overrides):
    directory.mkdir()
    command = [str(ROOT / 'bin/miot'), '--' + mode, '-u', 'Cmdenv', '-f', ini,
               '-c', config, '-r', str(run_number), '--result-dir=' + str(directory),
               '--cmdenv-express-mode=false', '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ',
               *overrides]
    (directory / 'command.txt').write_text(shlex.join(command) + '\n')
    with (directory / 'trace.log').open('w') as stream:
        subprocess.run(command, cwd=ROOT / 'examples' / scenario, stdout=stream, stderr=subprocess.STDOUT,
                       check=True, timeout=120)
    return Evidence(directory, config, run_number, limit)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], default='release')
    parser.add_argument('--output-root', type=Path, default=ROOT / 'out')
    args = parser.parse_args()
    args.output_root.mkdir(parents=True, exist_ok=True)
    output = Path(tempfile.mkdtemp(prefix=f'thread-continuity-{args.mode}-', dir=args.output_root)).resolve()
    print(output, flush=True)
    routed = {
        'stale': (), 'unbroken': UNCUT, 'interrupted': SHORT_BUDGET, 'unbroken-short': SHORT_BUDGET + UNCUT,
        'reply-lost': LATE_RETRY + SUPPRESS_REPLY, 'reply-kept': LATE_RETRY,
    }
    for run_number in (0, 1):
        for profile, overrides in routed.items():
            directory = output / f'{profile}-{run_number}'
            print(f'{profile} run {run_number}', end=' ', flush=True)
            check_routed(run(directory, args.mode, 'matter', 'omnetpp.ini', 'RoutedReparent',
                             run_number, 100, CAPTURE + overrides), profile)
        for config in ('BorderMatter', 'BorderMatterExpired'):
            directory = output / f'{config}-{run_number}'
            print(f'{config} run {run_number}', end=' ', flush=True)
            check_border(run(directory, args.mode, 'thread', 'border.ini', config, run_number, 14, ()),
                         expired=config == 'BorderMatterExpired')
    print(f'PASS {args.mode}', flush=True)


if __name__ == '__main__':
    main()
