# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare the RPL study's indexed and CSV summaries of the same failover run."""
import argparse
import importlib.util
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
EXAMPLE = ROOT / 'examples/rpl'
spec = importlib.util.spec_from_file_location('study', EXAMPLE / 'recovery_study.py')
study = importlib.util.module_from_spec(spec)
spec.loader.exec_module(study)


def check(mode):
    with tempfile.TemporaryDirectory(dir=ROOT / 'out', prefix='rpl-report-') as name:
        directory = Path(name)
        log = directory / 'events.log'
        with log.open('w') as stream:
            subprocess.run([
                ROOT / 'bin/miot', '--' + mode, '-u', 'Cmdenv', '-c', 'RankedRootFailover', '-r', '0',
                '--seed-set=0', '--*.node[1].ipv6.rpl.parentLifetime=2s', '--warmup-period=0s',
                '--cmdenv-express-mode=false', '--cmdenv-event-banners=false', '--**.cmdenv-log-level=warn',
                '--result-dir=' + name,
            ], cwd=EXAMPLE, stdout=stream, stderr=subprocess.STDOUT, check=True)
        text = log.read_text()
        run_id, = re.findall(r'^Assigned runID=(\S+)$', text, re.M)
        if text.count('Simulation time limit reached -- at t=20s, event #') != 1:
            raise RuntimeError('Expected one completed 20 s run')
        vector, = directory.glob('*.vec')
        index = vector.with_suffix('.vci')
        csv = directory / 'samples.csv'
        if not index.is_file() or csv.exists():
            raise RuntimeError('Expected indexed results without a CSV export')
        indexed = study.summarize(directory, 0, 2, fast=True)
        if csv.exists() or indexed['run_id'] != run_id or indexed['received'] != 43:
            raise RuntimeError(f'Unexpected indexed result for {run_id}: {indexed}')
        default = study.summarize(directory, 0, 2)
        if default != indexed or not csv.stat().st_size:
            raise RuntimeError(f'CSV result differs from indexed result: {default}')
        csv.unlink()
        index.unlink()
        fallback = study.summarize(directory, 0, 2, fast=True)
        if fallback != default or not csv.stat().st_size:
            raise RuntimeError(f'Report with missing index differs from default: {fallback}')
    print('PASS RPL indexed and CSV reports', mode)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--mode', choices=['debug', 'release'], required=True)
    check(parser.parse_args().mode)
