# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise the two-node Matter example with both radio representations."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def check(config, run, mode, reports, completed, retries, timeouts, commands, duplicates, rejected, on):
    with tempfile.TemporaryDirectory(dir=ROOT / 'out', prefix='matter-') as directory:
        log = subprocess.check_output([
            ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-c', config, '-r', str(run),
            '--result-dir=' + directory,
        ], cwd=ROOT / 'examples/matter', text=True, stderr=subprocess.STDOUT)
        path, = Path(directory).glob('*.sca')
        lines = path.read_text().splitlines()
        run_id, = re.findall(r'^Assigned runID=(\S+)$', log, re.M)

    for line in (f'run {run_id}', f'attr configname {config}', f'attr runnumber {run}',
                 'attr iterationvars $raw=' + ('true' if run else 'false'), 'attr seedset 0',
                 'config sim-time-limit 12s'):
        if line not in lines:
            raise RuntimeError(f'{config} run {run} missing {line}')
    if 'Simulation time limit reached' not in log:
        raise RuntimeError(log[-1000:])
    observed = re.findall(r'Matter report on=([01]) version=(\d+)', log)
    if observed != reports:
        raise RuntimeError(f'{config} run {run} reports {observed}, expected {reports}')
    for node, expected in enumerate((
        dict(completed=completed, retries=retries, timeouts=timeouts),
        dict(commands=commands, duplicates=duplicates, rejected=rejected, finalOn=on),
    )):
        for name, value in expected.items():
            prefix = f'scalar LowpanNetwork.node[{node}].app[1] {name} '
            values = [line[len(prefix):] for line in lines if line.startswith(prefix)]
            if values != [str(value)]:
                raise RuntimeError(f'{config} run {run} {prefix}got {values}, expected {value}')
    print(f'{config} run {run} {mode} passed')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--mode', choices=['release', 'debug'], default='release')
    mode = parser.parse_args().mode
    for run in (0, 1):
        check('Light', run, mode, [('0', '0'), ('1', '1'), ('0', '2'), ('1', '3')], 7, 0, 0, 3, 0, 0, 1)
        check('Retry', run, mode, [('1', '1')], 2, 1, 0, 1, 1, 0, 1)
        check('WrongSession', run, mode, [], 0, 2, 1, 0, 0, 3, 0)
