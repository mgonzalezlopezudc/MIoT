#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Summarize one matched showcase run per directory; requires opp_scavetool."""
import argparse
import csv
import math
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / 'examples' / 'energy'))
from profiles_summary import summarize as energy_summary

DATAGRAM = ('60000000000b114020010db8000100000000000000000001'
            '20010db8000100000000000000000002f0b0f0b1000bc0fd000102')
CASES = {'EnvironmentalNative': (10, '000102'),
         'EnvironmentalUdp': (22, DATAGRAM),
         'EnvironmentalSchc': (30, 'c0fd000102')}


def summarize(directory):
    energy, = energy_summary('lorawan', directory)
    config = energy['config']
    port, payload = CASES[config]
    if energy['seconds'] != 8:
        raise ValueError(f'{directory}: expected 8 second observation')
    log = (directory / 'log').read_text()
    events = re.split(r'^\*\* Event #\d+  t=', log, flags=re.M)[1:]
    sent = []
    deliveries = []
    transmissions = []
    for event in events:
        head, _, body = event.partition('\n')
        when = float(head.split()[0])
        if 'in LoRaNetwork.device[0].sensor ' in head and (' on reading ' in head or ' on datagram ' in head):
            sent.append(when)
        if 'in LoRaNetwork.server.sink ' in head:
            if config == 'EnvironmentalNative':
                match = re.search(r'Delivery port=(\d+) bytes=([0-9a-f]+)', body)
                if match and (int(match[1]), match[2]) == (port, payload):
                    deliveries.append(when)
            elif re.search(rf'Verified IPv6 UDP delivery={DATAGRAM}$', body, re.M):
                deliveries.append(when)
        match = re.search(r'Transmission started:.*?LoRa uplink \(([\d.]+) s (\d+) B\)', body)
        if match and 'in LoRaNetwork.device[0].radio ' in head:
            transmissions.append((float(match[1]), int(match[2])))
    scalars = list(directory.glob('*.sca'))
    if len(scalars) != 1:
        raise ValueError(f'{directory}: expected one scalar file')
    data = scalars[0].read_text()

    def scalar(module, name):
        values = re.findall(rf'^scalar {re.escape(module)} {re.escape(name)} (\d+)$', data, re.M)
        if len(values) != 1:
            raise ValueError(f'{directory}: missing or duplicate {module} {name}')
        return int(values[0])

    delivered = scalar('LoRaNetwork.server.sink', 'deliveries' if config == 'EnvironmentalNative' else 'verifiedDatagrams')
    if len(sent) != 1 or len(transmissions) != 1 or delivered != len(deliveries) or delivered > 1:
        raise ValueError(f'{directory}: inconsistent offered, transmitted or delivery counts')
    if config != 'EnvironmentalNative':
        encodings = re.findall(r'SCHC input=(\w+) port=(\d+) residue=(\w+)$', log, re.M)
        if encodings != [(DATAGRAM, str(port), payload)]:
            raise ValueError(f'{directory}: unexpected SCHC encoding')
    airtime, phy_bytes = transmissions[0]
    latency = deliveries[0] - sent[0] if delivered else None
    if latency is not None and (not math.isfinite(latency) or latency < 0):
        raise ValueError(f'{directory}: invalid delivery latency')
    return dict(config=config, port=port, payload_bytes=len(payload) // 2, phy_bytes=phy_bytes,
                offered=len(sent), delivered=delivered, airtime_s=airtime,
                latency_s=latency if latency is not None else 'undefined',
                radio_mJ=energy['joules'] * 1000,
                radio_mJ_per_delivery=energy['joules'] * 1000 / delivered if delivered else 'undefined')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directories', nargs='+', type=Path)
    args = parser.parse_args()
    rows = [summarize(path) for path in args.directories]
    if len({r['config'] for r in rows}) != len(rows):
        raise ValueError('duplicate configuration')
    writer = csv.DictWriter(sys.stdout, fieldnames=rows[0].keys())
    writer.writeheader()
    writer.writerows(rows)


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, OSError) as exc:
        sys.exit(f'results: {exc}')
