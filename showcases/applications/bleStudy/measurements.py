"""Summarize paired run results from run.sh, without changing the gallery."""
import csv
from collections import defaultdict
from itertools import product
from pathlib import Path
from statistics import mean
import subprocess
import sys


NAMES = ("names", "identified", "advertisements", "samples", "duplicatePDUs",
         "sentCount", "receivedCount", "rpm", "weighed", "displayed", "valveClosed", "finalGrams")
FILTER = "(type =~ scalar OR type =~ vector) AND (" + " OR ".join(f"name =~ {n}" for n in NAMES) + ")"


def read_batch(directory):
    files = sorted(directory.glob("*.sca")) + sorted(directory.glob("*.vec"))
    export = directory / "results.csv"
    subprocess.run(["opp_scavetool", "export", "-F", "CSV-R", "-f", FILTER, "-o", export, *files],
                   check=True, stdout=subprocess.DEVNULL)
    runs = defaultdict(dict)
    with export.open() as stream:
        for row in csv.DictReader(stream):
            run = runs[row["run"]]
            name = row["name"]
            if row["type"] == "runattr":
                run[row["attrname"]] = row["attrvalue"]
            elif row["type"] == "scalar":
                key = row["module"].partition(".")[2], name
                run[key] = float(row["value"])
            elif row["type"] == "vector":
                run[name] = list(zip(map(float, row["vectime"].split()),
                                     map(float, row["vecvalue"].split()), strict=True))
    return sorted(runs.values(), key=lambda run: int(run["seedset"]))


def measure(scene, run):
    if scene == "baggage":
        reads = run.get("identified", [])
        if len(reads) != run["reader.host", "names"]:
            raise ValueError("Incomplete tag recording")
        return dict(bags=len({bag for _, bag in reads}),
                    advertisements=int(sum(run[f"tag[{i}].controller", "advertisements"] for i in range(6))))

    # In these small FIFO workloads no sample overtakes another. A reading
    # awaiting its next connection event at the time limit is right-censored.
    bike = scene == "cadence"
    sensor, client = ("crank", "computer") if bike else ("scale", "machine")
    sent = run["sentCount" if bike else "weighed"]
    received = run.get("receivedCount" if bike else "displayed", [])
    if len(received) != run[client + ".host", "samples"]:
        raise ValueError("Incomplete subscriber recording")
    if [v for _, v in received] != [v for _, v in sent[:len(received)]]:
        raise ValueError("Cannot pair readings in order")
    delays = [(t - sent[i][0]) * 1000 for i, (t, _) in enumerate(received)]
    row = dict(first_sample_s=sent[0][0], sent=len(sent), delivered=len(received),
               mean_delay_ms=mean(delays) if delays else None,
               duplicates=int(sum(run[peer + ".controller", "duplicatePDUs"] for peer in (sensor, client))))
    if bike:
        rpm = run.get("rpm", [])
        row.update(peak_rpm=max((v for _, v in rpm), default=None),
                   sprint_seen=int(any(5.25 <= t < 7.25 and v == 120 for t, v in rpm)))
    else:
        closed = run.get(("cup", "valveClosed"))
        row.update(closed_s=closed, excess_g=run["cup", "finalGrams"] - 36 if closed and closed <= 28 else None)
    return row


def main(root):
    rows = []
    for scene, radio, air, rate in product(("cadence", "espresso", "baggage"),
                                           ("standard", "limited"), ("clear", "busy"), ("Slow", "Fast")):
        directory = root / scene / radio / air / rate
        runs = read_batch(directory)
        if [int(run["seedset"]) for run in runs] != list(range(50)):
            raise ValueError(f"{directory}: expected one result for each seed 0–49")
        for run in runs:
            rows.append(dict(scene=scene, radio=radio, air=air, rate=rate, seed=run["seedset"],
                             **measure(scene, run)))
    with (root / "measurements.csv").open("w") as stream:
        writer = csv.DictWriter(stream, lineterminator="\n", fieldnames=list(dict.fromkeys(k for row in rows for k in row)))
        writer.writeheader()
        writer.writerows(rows)


if __name__ == "__main__":
    main(Path(sys.argv[1]))
