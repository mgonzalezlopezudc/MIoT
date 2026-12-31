# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check MQTT 5 deliveries with overlapping filters, shared groups and retained updates."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def check(mode):
    # Both workers have the same ordinary subscriptions. Only the two shared
    # groups cover line017, with one delivery per group on each publication.
    filters = [f'+/+/line{i:03}/+/data' for i in range(64) if i != 17]
    filters += ['west/plant/line042/#', '$share/g/+/+/line017/+/data', '$share/g0/+/+/line017/+/data']
    subscriptions = ''.join(f"<subscribe at='0s' filter='{name}'/>" for name in filters)
    subscriptions += "<subscribe at='7s' filter='r/#'/><subscribe at='10s' filter='r/#'/>"
    publications = """<mqtt>
        <publish at='3s' topic='west/plant/line042/sensor/data' payload='01'/>
        <publish at='3.1s' topic='west//line002//data' payload='04'/>
        <publish at='3.2s' topic='west/plant/line017//data' payload='02'/>
        <publish at='3.3s' topic='west/plant/line017//data' payload='03'/>
        <publish at='3.4s' topic='$SYS/plant/line042/test/data' payload='05'/>
        <publish at='4s' topic='r/one' payload='11' retain='true' expiry='1'/>
        <publish at='4.1s' topic='r/two' payload='22' retain='true' expiry='1'/>
        <publish at='4.2s' topic='r/three' payload='33' retain='true' expiry='8'/>
        <publish at='4.3s' topic='r/four' payload='44' retain='true' expiry='1'/>
        <publish at='4.5s' topic='r/one' payload='55' retain='true' expiry='4'/>
        <publish at='4.6s' topic='r/two' payload='66' retain='true'/>
        <publish at='4.7s' topic='r/three' payload='' retain='true'/>
    </mqtt>"""
    with tempfile.TemporaryDirectory(dir=ROOT / 'out', prefix='mqtt-routing-') as directory:
        path = Path(directory)
        (path / 'publish.xml').write_text(publications)
        (path / 'subscribe.xml').write_text(f'<mqtt>{subscriptions}</mqtt>')
        log = subprocess.check_output([
            ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-c', 'General', '-r', '0',
            '--result-dir=' + directory, '--sim-time-limit=12s',
            '--*.broker.app[0].acceptLevel5=true', '--*.publisher.app[0].protocolLevel=5',
            f'--*.publisher.app[0].workload=xmldoc("{path}/publish.xml")',
            '--*.subscriber.numApps=2', '--*.subscriber.app[1].typename="MqttClient"',
            '--*.subscriber.app[0].clientIdentifier="worker0"', '--*.subscriber.app[1].clientIdentifier="worker1"',
            '--*.subscriber.app[1].connectAddress="broker"', '--*.subscriber.app[1].startTime=0.1s',
            '--*.subscriber.app[*].protocolLevel=5',
            '--*.subscriber.app[*].deliveredOctet.result-recording-modes=+vector',
            f'--*.subscriber.app[*].workload=xmldoc("{path}/subscribe.xml")',
        ], cwd=ROOT / 'examples/mqtt', text=True, stderr=subprocess.STDOUT)
        scalar, = path.glob('*.sca')
        vector, = path.glob('*.vec')
        records = scalar.read_text().splitlines()
        samples = vector.read_text().splitlines()
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    if log.count('Simulation time limit reached -- at t=12s, event #') != 1:
        raise RuntimeError('Expected one completed 12 s run')
    for line in (f'run {run_id}', 'attr configname General', 'attr runnumber 0', 'attr seedset 0'):
        if records.count(line) != 1 or samples.count(line) != 1:
            raise RuntimeError(f'Missing or repeated {line}')
    for worker, shared in enumerate((2, 3)):
        module = f'MqttNetwork.subscriber.app[{worker}]'
        if records.count(f'scalar {module} deliveredMessages:count 7') != 1:
            raise RuntimeError(f'Expected seven deliveries at {module}')
        suffix = f' {module} deliveredOctet:vector ETV'
        key, = [line.split()[1] for line in samples if line.startswith('vector ') and line.endswith(suffix)]
        trace = [line.split() for line in samples if line.startswith(key + '\t')]
        # The vector records -1 followed by payload bytes. Separate the two
        # retained replays by time so an extra early delivery cannot substitute.
        expected = [(3, 1), (3, 4), (3, shared), (3, shared), (7, 0x55), (7, 0x66), (10, 0x66)]
        actual = [(int(Decimal(row[2])), int(row[3])) for row in trace]
        if actual != [(t, byte) for t, payload in expected for byte in (-1, payload)]:
            raise RuntimeError(f'Unexpected deliveries at {module}: {actual}')
    print('PASS MQTT routing and retained replay', mode)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], required=True)
    check(parser.parse_args().mode)
