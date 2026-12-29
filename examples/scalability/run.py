#!/usr/bin/env python3
"""Run the LoRaWAN scaling sweep sequentially; retain only the summary CSV."""
import argparse
import csv
import os
from pathlib import Path
import re
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--sizes', type=int, nargs='+', default=[10, 100, 500, 1000])
    parser.add_argument('--repeats', type=int, default=3)
    parser.add_argument('--output', type=Path, default=HERE / 'measurements.csv')
    args = parser.parse_args()
    if args.repeats < 1 or any(n < 1 for n in args.sizes):
        parser.error('sizes and repeats must be positive')
    if not os.environ.get('INET_ROOT') or os.environ.get('MIOT_ROOT') != str(ROOT):
        parser.error('source this checkout\'s setenv before running')
    output = args.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    template = (HERE / 'omnetpp.ini').read_text()
    fields = ['devices', 'repeat', 'simulated_seconds', 'events', 'elapsed_seconds',
              'peak_rss_kib', 'gateway_reports', 'unique_readings', 'sink_deliveries']
    with output.open('w', newline='') as stream, tempfile.TemporaryDirectory(prefix='miot-scale-') as tmp:
        writer = csv.DictWriter(stream, fieldnames=fields, lineterminator="\n")
        writer.writeheader()
        for n in args.sizes:
            for repeat in range(1, args.repeats + 1):
                work = Path(tmp) / f'{n}-{repeat}'
                work.mkdir()
                ini = work / 'omnetpp.ini'
                ini.write_text(template.replace('${N=10}', '${N=' + str(n) + '}'))
                timing = work / 'time.txt'
                cmd = ['/usr/bin/time', '-f', '%e %M', '-o', str(timing),
                       str(ROOT / 'bin/miot'), '--release', '-u', 'Cmdenv', '-f', str(ini),
                       '--result-dir=' + str(work)]
                result = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
                match = re.search(r'Simulation time limit reached -- at t=([^,]+), event #(\d+)', result.stdout)
                if result.returncode or not match:
                    raise RuntimeError(f'run {n}/{repeat} failed (status {result.returncode}):\n{result.stdout[-5000:]}')
                scalars = list(work.glob('*.sca'))
                if len(scalars) != 1:
                    raise RuntimeError(f'expected one scalar file in {work}, found {len(scalars)}')
                values = {}
                for line in scalars[0].read_text().splitlines():
                    parts = line.split()
                    if len(parts) == 4 and parts[0] == 'scalar':
                        values[(parts[1], parts[2])] = parts[3]
                elapsed, rss = timing.read_text().split()
                row = dict(devices=n, repeat=repeat, simulated_seconds=match.group(1).removesuffix('s'),
                           events=match.group(2), elapsed_seconds=elapsed, peak_rss_kib=rss,
                           gateway_reports=values[('LoRaNetwork.server.networkServer', 'reports')],
                           unique_readings=values[('LoRaNetwork.server.networkServer', 'uniqueReadings')],
                           sink_deliveries=values[('LoRaNetwork.server.sink', 'deliveries')])
                writer.writerow(row)
                stream.flush()
                print(row, flush=True)
                for file in work.iterdir():
                    file.unlink()
                work.rmdir()


if __name__ == '__main__':
    main()
