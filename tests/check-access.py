# SPDX-License-Identifier: LGPL-3.0-or-later
"""Fixed-seed packet accounting for the shared uplink examples."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CELLULAR = {
    # attempts, colliding attempts, connections, access drops, grants, delivered
    'NbIot': (75, 32, 43, 0, 96, 48),
    'LteM': (54, 6, 48, 0, 48, 48),
    'Coverage': (41, 25, 16, 0, 96, 48),
    'Contention': (6, 6, 0, 2, 0, 0),
}
HALOW = {
    # attempts, collisions, slot deferrals, queued, delivered
    'Halow': (56, 4, 0, 0, 48),
    'Robust': (56, 4, 12, 0, 48),
    'ShortSlots': (0, 0, 200, 48, 0),
}


def check(config, mode):
    with tempfile.TemporaryDirectory(dir=ROOT / 'out', prefix='access-') as directory:
        log = subprocess.check_output([
            ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-c', config,
            '-r', '0', '--result-dir=' + directory,
        ], cwd=ROOT / 'examples/access', text=True, stderr=subprocess.STDOUT)
        path, = Path(directory).glob('*.sca')
        lines = path.read_text().splitlines()
    run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)
    if 'Simulation time limit reached -- at t=4s,' not in log:
        raise RuntimeError(f'{config} did not reach 4 s')
    network = 'CellularUplink' if config in CELLULAR else 'HalowUplink'
    for line in (f'run {run_id}', f'attr configname {config}', 'attr runnumber 0',
                 'attr seedset 1', f'attr network miot.examples.access.{network}',
                 'config sim-time-limit 4s'):
        if lines.count(line) != 1:
            raise RuntimeError(f'{config} missing or repeated {line}')

    def expect(module, name, value):
        prefix = f'scalar {network}.{module} {name} '
        actual = [line[len(prefix):] for line in lines if line.startswith(prefix)]
        if actual != [str(value)]:
            raise RuntimeError(f'{config} expected {prefix}{value}, got {actual}')

    if config in CELLULAR:
        attempts, collisions, connections, drops, grants, delivered = CELLULAR[config]
        expect('access', 'accessAttempts', attempts)
        expect('access', 'collidingAttempts', collisions)
        expect('access', 'connections', connections)
        expect('access', 'accessDrops', drops)
        expect('access', 'uplinkGrants', grants)
        expect('access', 'queued', 0)
    else:
        attempts, collisions, deferrals, queued, delivered = HALOW[config]
        expect('access', 'attempts', attempts)
        expect('access', 'collisions', collisions)
        expect('access', 'slotDeferrals', deferrals)
        expect('access', 'queued', queued)
        expect('access', 'retryDrops', 0)
    expect('access', 'queueDrops', 0)
    expect('collector', 'delivered', delivered)
    print('PASS', config, mode, flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], required=True)
    args = parser.parse_args()
    for case in (*CELLULAR, *HALOW):
        check(case, args.mode)
