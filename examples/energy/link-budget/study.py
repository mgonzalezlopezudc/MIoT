#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare radio observations with a link budget and a measured current profile."""

import argparse
import csv
import math
from pathlib import Path
import re
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SENSITIVITY_DBM = {0: -137, 3: -129, 5: -123}


def integrate(vector, start, end):
    """Integrate the right-continuous power trace over the transmission."""
    meter = "LoRaNetwork.device[0].radio.energyConsumer"
    lines = vector.read_text().splitlines()
    identifier, = [line.split()[1] for line in lines if line.startswith("vector ")
                   and line.split()[2:4] == [meter, "powerConsumption:vector"]]
    points = [(float(t), float(p)) for line in lines if line.startswith(identifier + "\t")
              for _, _, t, p in [line.split()]]
    if not points or points[0][0] > start or points[-1][0] < end:
        raise ValueError(f"Incomplete power record in {vector}")
    return 1000 * sum(power * max(0, min(stop, end) - max(t, start))
                      for (t, power), (stop, _) in zip(points, points[1:]))


def sample(mode, rate, distance, exponent):
    with tempfile.TemporaryDirectory() as work:
        args = [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", "calibration/lorawan.ini",
                "-c", "Reading", "-r", "0", f"--result-dir={work}", f"--*.device[0].mac.dataRate={rate}",
                f"--*.gateway*.mobility.initialX={distance}m", f"--*.radioMedium.pathLoss.alpha={exponent}"]
        log = subprocess.check_output(args, cwd=HERE.parent, text=True, stderr=subprocess.STDOUT)
        scalar, = Path(work).glob("*.sca")
        vector, = Path(work).glob("*.vec")
        start, end, hz, dr, size, dbm = map(float, re.findall(
            r"LoRa TX start=([\d.]+) end=([\d.]+) hz=(\d+) dr=(\d+) bytes=(\d+) dBm=([\d.-]+)", log)[0])
        if (dr, size, dbm, hz) != (rate, 29, 16, 868100000):
            raise ValueError("Unexpected transmission profile")
        energy = integrate(vector, start, end)
        airtime, = re.findall(r"^scalar LoRaNetwork\.device\[0\]\.radio airtime (\S+)", scalar.read_text(), re.M)
        delivered, = re.findall(r"^scalar LoRaNetwork\.server\.sink deliveries (\d+)", scalar.read_text(), re.M)
        powers = re.findall(r"gateway[AB]\.forwarder Forward .*? power=([\d.-]+)", log)
        arrival = re.findall(r"time=([\d.]+) module=LoRaNetwork.server.sink Delivery port=", log)

    sf = 12 - rate
    # Explicit header, uplink CRC, CR 4/5, eight preamble symbols and 125 kHz.
    groups = math.ceil((8 * size - 4 * sf + 44) / (4 * (sf - 2 * (sf >= 11))))
    seconds = (8 + 4.25 + 8 + 5 * groups) * 2**sf / 125000
    power = dbm - 20 * math.log10(4 * math.pi * hz / 299792458) - 10 * exponent * math.log10(distance)
    return dict(dr=rate, metres=distance, exponent=exponent, budget_dBm=round(power, 5),
                gateway_reports=len(powers), first_report_dBm=powers[0] if powers else "",
                threshold_dBm=SENSITIVITY_DBM[rate], predicted_delivery=int(power >= SENSITIVITY_DBM[rate]),
                sink_deliveries=int(delivered), predicted_airtime_ms=round(seconds * 1000, 6),
                radio_airtime_ms=round(float(airtime) * 1000, 6),
                predicted_tx_mJ=round(seconds * 69 * 3.3, 7), metered_tx_mJ=round(energy, 7),
                sink_delay_ms=round((float(arrival[0]) - start) * 1000, 6) if arrival else "")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    parser.add_argument("--output", type=Path, default=HERE / "observations.csv")
    args = parser.parse_args()
    settings = [(10, 2), (100, 2)] + [(1000, alpha) for alpha in (2, 3, 3.5, 3.6, 3.8, 4, 4.1)]
    rows = [sample(args.mode, dr, distance, alpha) for dr in SENSITIVITY_DBM for distance, alpha in settings]
    with args.output.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


if __name__ == "__main__":
    main()
