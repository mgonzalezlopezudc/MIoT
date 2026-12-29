#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Measure delivery to the replacement root across paired RPL runs."""
import csv
from pathlib import Path
import math
import re
import statistics
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
CONFIG = "RankedRootFailover"
FILTER = ('type =~ vector AND ((module =~ "**.node[4].app[0]" AND name =~ "packetReceived:vector(packetBytes)") '
          'OR (module =~ "**.node[1].app[0]" AND name =~ "packetSent:vector(packetBytes)") '
          'OR (module =~ "**.node[1].ipv6.rpl" AND name =~ "rank:vector"))')


def measure(directory, seed, lifetime):
    directory.mkdir()
    with (directory / "events.log").open("w") as log:
        subprocess.run(
            [ROOT / "bin/miot", "--release", "-u", "Cmdenv", "-c", CONFIG, "-r", "0",
             f"--seed-set={seed}", f"--*.node[1].ipv6.rpl.parentLifetime={lifetime}s",
             "--warmup-period=0s", "--cmdenv-express-mode=false", "--cmdenv-event-banners=false",
             "--**.cmdenv-log-level=warn", f"--result-dir={directory}"],
            cwd=HERE, stdout=log, stderr=subprocess.STDOUT, check=True)
    return summarize(directory, seed, lifetime)


def summarize(directory, seed, lifetime):
    log = (directory / "events.log").read_text()
    run_id, = re.findall(r"^Assigned runID=(\S+)", log, re.M)
    scalar, = directory.glob("*.sca")
    lines = scalar.read_text().splitlines()
    required = {f"run {run_id}", f"attr configname {CONFIG}", f"attr seedset {seed}", "attr runnumber 0",
                f"par RplRankedNetwork.node[1].ipv6.rpl parentLifetime {lifetime}s"}
    if not required <= set(lines) or "Simulation time limit reached -- at t=20s," not in log:
        raise ValueError(f"Check termination and inputs in {directory}: {required - set(lines)}")
    vector, = directory.glob("*.vec")
    output = directory / "samples.csv"
    subprocess.run(["opp_scavetool", "export", "-F", "CSV-R", "-f", FILTER,
                    "-o", output, vector], check=True, stdout=subprocess.DEVNULL)
    with output.open() as stream:
        samples = [row for row in csv.DictReader(stream) if row["type"] == "vector"]

    def timestamps(node, signal):
        module = f"RplRankedNetwork.node[{node}].app[0]"
        row, = [r for r in samples if r["module"] == module and r["run"] == run_id]
        times = list(map(float, row["vectime"].split()))
        if (row["name"] != signal + ":vector(packetBytes)" or
                list(map(float, row["vecvalue"].split())) != [32] * len(times) or
                f"scalar {module} {signal}:count {len(times)}" not in lines):
            raise ValueError(f"Missing or inconsistent {signal} samples in {directory}")
        return times

    if timestamps(1, "packetSent") != [3 + index / 4 for index in range(68)]:
        raise ValueError(f"Different offered workload in {directory}")
    arrivals = timestamps(4, "packetReceived")
    after = [t for t in arrivals if 7 <= t < 20]
    ranks, = [r for r in samples if r["module"] == "RplRankedNetwork.node[1].ipv6.rpl"
              and r["name"] == "rank:vector" and r["run"] == run_id]
    transitions = list(zip(map(float, ranks["vectime"].split()), map(int, ranks["vecvalue"].split()), strict=True))
    unavailable = next((t for t, rank in transitions if t >= 7 and rank == 65535), None)
    restored = next((t for t, rank in transitions
                     if unavailable is not None and t > unavailable and rank < 65535), None)
    return dict(seed=seed, lifetime_s=lifetime, offered=68, received=len(arrivals),
                receipts_before_7s=len(arrivals) - len(after), receipts_from_7s=len(after),
                first_receipt_delay_s=round(after[0] - 7, 12) if after else None,
                first_infinite_rank_s=unavailable, next_finite_rank_s=restored, run_id=run_id)


if __name__ == "__main__":
    directory = Path(tempfile.mkdtemp(prefix="rpl-study-", dir=ROOT / "out"))
    print(directory, flush=True)
    differences = []
    advances = []
    with (directory / "pairs.csv").open("w") as stream:
        for seed in range(12):
            pair = [measure(directory / f"seed-{seed}-{seconds}s", seed, seconds) for seconds in (2, 4)]
            if seed == 0:
                writer = csv.DictWriter(stream, fieldnames=pair[0], lineterminator="\n")
                writer.writeheader()
            writer.writerows(pair)
            stream.flush()
            delta = pair[0]["receipts_from_7s"] - pair[1]["receipts_from_7s"]
            differences.append(delta)
            if all(row["first_receipt_delay_s"] is not None for row in pair):
                advances.append(pair[1]["first_receipt_delay_s"] - pair[0]["first_receipt_delay_s"])
            print(f"Seed {seed}: {delta:+d} receipts in [7,20) s for 2 s versus 4 s", flush=True)
    print(f"Mean paired difference {statistics.mean(differences):.2f}, sample SD {statistics.stdev(differences):.2f}")
    if len(advances) == 12:
        # Two-sided Student t critical value for eleven degrees of freedom.
        margin = 2.201 * statistics.stdev(advances) / math.sqrt(12)
        mean = statistics.mean(advances)
        print(f"Mean first receipt advance {mean:.4f} s, paired 95% interval [{mean-margin:.4f}, {mean+margin:.4f}] s")
    else:
        print("At least one run had no receipt after the crash. No paired time interval computed.")
