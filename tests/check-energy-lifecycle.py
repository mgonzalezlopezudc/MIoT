# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run fixed-seed lifecycle and matched-control examples."""
import argparse
import json
import math
import re
import subprocess
import tempfile
from decimal import Decimal
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ENERGY = ROOT / 'examples' / 'energy'
CASES = ('Depletion', 'Harvest', 'TransmissionControl', 'RetryPending', 'RetryControl')


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def close(actual, expected):
    require(math.isclose(actual, expected, abs_tol=1e-8), f'expected {expected}, got {actual}')


def run(directory, mode, config):
    directory.mkdir()
    with (directory / 'log').open('w') as stream:
        subprocess.run([str(ROOT / 'bin/miot'), '--' + mode, '-u', 'Cmdenv', '-f', 'lifecycle.ini',
                        '-c', config, '-r', '0', '--result-dir=' + str(directory),
                        '--cmdenv-express-mode=false',
                        '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: '],
                       cwd=ENERGY, stdout=stream, stderr=subprocess.STDOUT, check=True, timeout=240)
    log = (directory / 'log').read_text()
    require('Simulation time limit reached -- at t=24s' in log, f'{config}: incomplete')
    require('undisposed object:' not in log, f'{config}: undisposed object')
    result = json.loads(subprocess.check_output(
        ['python3', str(ENERGY / 'lifecycle_summary.py'), str(directory)], text=True))
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    require(result['config'] == config and result['run'] == run_id, f'{config}: result identity')
    path, = directory.glob('*.sca')
    lines = path.read_text().splitlines()
    require(lines[:2] == ['version 3', 'run ' + run_id], f'{config}: scalar identity')
    for key, value in [('configname', config), ('network', 'miot.examples.energy.LifecycleNetwork'),
                       ('runnumber', '0'), ('seedset', '0'), ('inifile', 'lifecycle.ini')]:
        require([line for line in lines if line.startswith(f'attr {key} ')] == [f'attr {key} {value}'], key)
    return log, result


def scalar(directory, name):
    path, = directory.glob('*.sca')
    matches = re.findall(r'^scalar LifecycleNetwork\.sender\.app\[0\] ' + re.escape(name) + r' (\S+)$', path.read_text(), re.M)
    require(len(matches) == 1, f'{name}: missing or duplicate scalar')
    return float(matches[0])


def check(base, mode):
    runs = {c: run(base / c, mode, c) for c in CASES}
    depletion_log, depletion = runs['Depletion']
    harvest_log, harvest = runs['Harvest']
    _, control = runs['TransmissionControl']
    for result in (depletion, harvest):
        close(result['first_outage_s'], 8.000000000001)
    close(depletion['consumed_J'], .8)
    close(depletion['final_J'], .2)
    close(depletion['node_unavailable_s'], 16.)
    close(harvest['node_unavailable_s'], 17. / 3.)
    close(harvest['generated_J'], 3.6)
    close(harvest['consumed_J'], 11. / 6.)
    close(harvest['spilled_J'], 53. / 30.)
    close(harvest['final_J'], 1.)
    close(harvest['initial_J'] + harvest['accepted_harvest_J'] - harvest['consumed_J'], harvest['final_J'])
    require((harvest['offered'], harvest['delivered'], harvest['timely_250ms']) == (19, 19, 19), 'harvest UDP outcomes')
    require(control['first_outage_s'] is None, 'transmission control unexpectedly stopped')
    stopped = '8.000000000001'
    restarted = '13.666666666668'
    shutdown = [(stopped, 'shutting down'), (stopped, 'shut down')]
    recovery = shutdown + [(restarted, 'starting up'), (restarted, 'started')]
    for config, (log, _) in runs.items():
        events = re.findall(r'time=(\S+) module=LifecycleNetwork\.sender\.status: LifecycleNetwork\.sender (.+)$', log, re.M)
        expected = {'Depletion': shutdown, 'Harvest': recovery, 'RetryPending': recovery}.get(config, [])
        require(events == expected, f'{config}: lifecycle {events}')
        tx = [Decimal(t) for t in re.findall(
            r'time=(\S+) module=LifecycleNetwork\.sender\.wlan\[0\]\.radio: Transmission started:', log)]
        require(tx, f'{config}: no sender transmissions')
        if expected:
            end = Decimal(restarted if expected == recovery else '24')
            require(not any(Decimal(stopped) <= t < end for t in tx), f'{config}: new transmission during outage')
            if config == 'Harvest':
                require(any(t >= end for t in tx), 'no traffic after restart')
        if config.startswith('Retry'):
            continue
        frame = r' module=LifecycleNetwork\.sender\.wlan\[0\]\.radio: Transmission (\w+): ' \
                r'\(inet::physicallayer::WirelessSignal\)UdpBasicAppData-7 .*startTime = 7\.997, endTime = 8\.005704,'
        trace = re.findall(r'time=(\S+)' + frame, log)
        require(trace == [('7.997', 'started'), (stopped, 'aborted')] if expected else
                trace == [('7.997', 'started'), ('8.005704', 'ended')], f'{config}: radio frame 7 {trace}')
        if expected:
            require(f'time={stopped} module=LifecycleNetwork.sender.wlan[0].radio: '
                    'Aborting ongoing transmissions is not supported' in log, 'missing medium limitation')
        require(log.count('time=8.005704003336 module=LifecycleNetwork.receiver.app[0]: Received packet: '
                          '(inet::Packet)UdpBasicAppData-7 ') == 1, f'{config}: in-flight frame 7 delivery')
    require((depletion['offered'], depletion['delivered']) == (8, 8), 'in-flight packet delivery changed')
    for config, sent, aborted in (('RetryPending', 1, 1), ('RetryControl', 2, 0)):
        require(scalar(base / config, 'requestStarted:count') == 1, f'{config}: starts')
        require(scalar(base / config, 'requestAborted:count') == aborted, f'{config}: aborts')
        require(scalar(base / config, 'packetSent:count') == sent, f'{config}: sends')
        require(scalar(base / config, 'retransmission:count') == sent - 1, f'{config}: retransmissions')
        # UDP logs each application dispatch in both simulator builds.
        times = re.findall(r'time=(\S+) module=LifecycleNetwork\.sender\.udp: '
                           r'Sending app packet CoapRequest over ipv4\.$', runs[config][0], re.M)
        require(times == (['7'] if aborted else ['7', '14.118129343144']), f'{config}: CoAP schedule {times}')
    print('E4 lifecycle and controls passed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=('debug', 'release'), default='debug')
    parser.add_argument('--out', type=Path, help='fresh output directory to retain')
    args = parser.parse_args()
    if args.out:
        args.out.mkdir(parents=True, exist_ok=False)
        check(args.out.resolve(), args.mode)
    else:
        with tempfile.TemporaryDirectory(prefix='miot-e4-') as name:
            check(Path(name), args.mode)


if __name__ == '__main__':
    main()
