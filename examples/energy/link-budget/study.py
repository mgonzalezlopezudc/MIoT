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
# Distance in metres and path loss exponent vary together within each data rate.
LINKS = [(10, 2), (100, 2)] + [(1000, alpha) for alpha in (2, 3, 3.5, 3.6, 3.8, 4, 4.1)]
FOCUSED_RECORDING = """**.param-recording=false
**.powerConsumption.statistic-recording=true
**.statistic-recording=false
*.server.sink.deliveries.scalar-recording=true
*.device[0].radio.airtime.scalar-recording=true
**.scalar-recording=false
"""


def integrate(vector, run_id, start, end):
    """Integrate the right-continuous power trace over the transmission."""
    meter = "LoRaNetwork.device[0].radio.energyConsumer"
    lines = vector.read_text().splitlines()
    if f"run {run_id}" not in lines:
        raise ValueError(f"Unexpected run ID in {vector}")
    identifier, = [line.split()[1] for line in lines if line.startswith("vector ")
                   and line.split()[2:4] == [meter, "powerConsumption:vector"]]
    points = [(float(t), float(p)) for line in lines if line.startswith(identifier + "\t")
              for _, _, t, p in [line.split()]]
    if not points or points[0][0] > start or points[-1][0] < end:
        raise ValueError(f"Incomplete power record in {vector}")
    return 1000 * sum(power * max(0, min(stop, end) - max(t, start))
                      for (t, power), (stop, _) in zip(points, points[1:]))


def sample(work, log, number, rate, distance, exponent):
    scalar, = work.glob("*.sca")
    vector, = work.glob("*.vec")
    run_id, = re.findall(r"Assigned runID=(\S+)", log)
    records = scalar.read_text()
    expected = {f"run {run_id}", "attr configname Reading", "attr seedset 0", f"attr runnumber {number}",
                f"itervar rate {rate}", f"itervar dist {distance}", f"itervar loss {exponent}"}
    if not expected.issubset(records.splitlines()):
        raise ValueError(f"Unexpected run identity or inputs in {scalar}")
    transmissions = re.findall(
        r"LoRa TX start=([\d.]+) end=([\d.]+) hz=(\d+) dr=(\d+) bytes=(\d+) dBm=([\d.-]+)", log)
    if len(transmissions) != 1:
        raise ValueError(f"Expected one transmission in {work}, found {len(transmissions)}")
    start, end, hz, dr, size, dbm = map(float, transmissions[0])
    if (dr, size, dbm, hz) != (rate, 29, 16, 868100000):
        raise ValueError("Unexpected transmission profile")
    energy = integrate(vector, run_id, start, end)
    airtime, = re.findall(r"^scalar LoRaNetwork\.device\[0\]\.radio airtime (\S+)", records, re.M)
    delivered, = re.findall(r"^scalar LoRaNetwork\.server\.sink deliveries (\d+)", records, re.M)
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


def sweep(work, mode, focused):
    # OMNeT++ advances loss in parallel with dist, keeping each pair intact.
    rates = ",".join(map(str, SENSITIVITY_DBM))
    distances = ",".join(str(distance) for distance, _ in LINKS)
    exponents = ",".join(str(alpha) for _, alpha in LINKS)
    ini = work / "study.ini"
    ini.write_text(f"""[Config Reading]
*.device[0].mac.dataRate=${{rate={rates}}}
*.gateway*.mobility.initialX=${{dist={distances}}}m
*.radioMedium.pathLoss.alpha=${{loss={exponents} ! dist}}
result-dir={work}/${{runnumber}}
{FOCUSED_RECORDING if focused else ""}include {HERE.parent / "calibration/lorawan.ini"}
""")
    cmd = [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", ini, "-c", "Reading"]
    result = subprocess.run(cmd, cwd=HERE.parent, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    if result.returncode:
        raise RuntimeError(f"Study failed (status {result.returncode}):\n{result.stdout[-5000:]}")
    logs = result.stdout.split("Preparing for running configuration Reading, run #")[1:]
    cases = [(rate, distance, alpha) for rate in SENSITIVITY_DBM for distance, alpha in LINKS]
    if len(logs) != len(cases):
        raise ValueError(f"Expected {len(cases)} runs, found {len(logs)}")
    rows = []
    for number, (log, case) in enumerate(zip(logs, cases)):
        if not log.startswith(f"{number}...") or "Simulation time limit reached -- at t=6s," not in log:
            raise ValueError(f"Run {number} did not complete as expected: {log[-1000:]}")
        rows.append(sample(work / str(number), log, number, *case))
    return rows


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    parser.add_argument("--output", type=Path, default=HERE / "observations.csv")
    parser.add_argument("--focused-recording", action="store_true",
                        help="record only the scalars and power vector used by this study")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=ROOT / "out", prefix="miot-link-budget-") as tmp:
        rows = sweep(Path(tmp), args.mode, args.focused_recording)
    with args.output.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=rows[0], lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


if __name__ == "__main__":
    main()
