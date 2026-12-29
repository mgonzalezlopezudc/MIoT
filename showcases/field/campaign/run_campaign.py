#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run controlled sweeps for the five field studies after sourcing setenv."""

import argparse
import csv
import hashlib
import json
import math
import re
import shutil
import statistics
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from decimal import Decimal
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import run as field

SEEDS = range(10)
DEADLINES_MS = (250, 500, 1000)
T_95_DF9 = 2.262157


@dataclass(frozen=True)
class Case:
    study: str
    directory: str
    configuration: str
    factors: dict
    options: dict
    run_number: int = 0

    @property
    def field_workload(self):
        study = "City" if self.study == "city" else self.study
        return study, self.directory, self.configuration, self.configuration, self.options


def home_cases():
    for lease in (1, 2, 3, 60):
        for suppress in (False, True):
            yield home_case(lease, suppress, 2)
    yield home_case(60, True, 0)


def home_case(lease, suppress, retries):
    return Case("home", "thread", "BorderMatter",
                dict(lease_s=lease, suppress_first_response=int(suppress), max_retries=retries), {
                    "*.node[0].app[2].lease": f"{lease}s",
                    "*.node[0].app[3].dropFirstResponse": str(suppress).lower(),
                    "*.backbone.app[1].actions": '"toggle read"',
                    "*.backbone.app[1].maxRetries": retries,
                })


def agriculture_cases():
    for dr in (0, 2, 5):
        for configuration in ("EnvironmentalNative", "EnvironmentalUdp", "EnvironmentalSchc"):
            yield Case("agriculture", "environment", configuration, dict(data_rate=dr),
                       {"*.device[0].mac.dataRate": dr})


def city_cases():
    for distance in (100, 1000, 3000, 10000, 30000, 100000):
        for directory, configuration, technology in (
                ("lorawan", "FirstWindow", "LoRaWAN"), ("access", "NbRadio", "NB-IoT"),
                ("access", "LteRadio", "LTE-M"), ("access", "S1g", "HaLow")):
            options = {"sim-time-limit": "6s"}
            if directory == "lorawan":
                options.update({
                    "*.gateway*.mobility.initialX": f"{distance}m",
                    "*.device[0].sensor.startTime": "1s",
                    "*.device[0].sensor.payload": '"' + bytes(range(40)).hex() + '"',
                    "*.server.networkServer.replyCount": 0,
                    "**.vector-recording": "true",
                })
            else:
                options.update({
                    "*.device[0].mobility.initialX": f"{distance}m",
                    "*.device[0].app[0].startTime": "1s",
                    "*.device[0].app[0].stopTime": "1100ms",
                })
            yield Case("city", directory, configuration, dict(technology=technology, distance_m=distance),
                       options)


def industry_cases():
    for interval, interferer in ((200, False), (100, True), (200, True), (400, True)):
        for configuration in ("Fixed", "Hopping", "Adaptive"):
            for seed in SEEDS:
                options = {"repeat": len(SEEDS), "*.node[0].app[0].sendInterval": f"{interval}ms"}
                if not interferer:
                    options["*.node[2].numApps"] = 0
                yield Case("industry", "sixtisch", configuration,
                           dict(offer_interval_ms=interval, multicast_load=int(interferer)), options, seed)


def building_cases():
    for interval in (1, 20, 75):
        for cache in (False, True):
            yield Case("building", "coap", "ReverseProxyCache",
                       dict(poll_interval_s=interval, cache_enabled=int(cache)), {
                           "*.client.app[0].numRequests": 20,
                           "*.client.app[0].sendInterval": f"{interval}s",
                           "*.updater.app[0].cacheEnabled": str(cache).lower(),
                           "**.vector-recording": "false",
                           "sim-time-limit": f"{10 + 19 * interval}s",
                       })


STUDIES = dict(home=home_cases, agriculture=agriculture_cases, city=city_cases,
               industry=industry_cases, building=building_cases)


def scalar(directory, module, name):
    result, = directory.glob("*.sca")
    prefix = f"scalar {module} {name} "
    value, = (line[len(prefix):] for line in result.read_text().splitlines() if line.startswith(prefix))
    return int(value)


def measure_agriculture(directory, configuration):
    log = (directory / "log").read_text()
    # Read the exact transmission timestamps. The pretty duration in the same
    # line switches units below 1 s and is rounded for some rates.
    (frame_bytes, start, end), = re.findall(
        r"Transmission started:.*?LoRa uplink (\d+) B:.*?\bstartTime = ([\d.]+), endTime = ([\d.]+),",
        log)
    port, payload = field.environment.CASES[configuration]
    datagram = field.environment.DATAGRAM
    if configuration == "EnvironmentalNative":
        name = "deliveries"
        delivery = rf"^\[INFO\]\s+Delivery port={port} bytes={payload} "
    else:
        name = "verifiedDatagrams"
        delivery = rf"Verified IPv6 UDP delivery={datagram}$"
        if re.findall(r"SCHC input=(\w+) port=(\d+) residue=(\w+)$", log, re.M) != [
                (datagram, str(port), payload)]:
            raise ValueError(f"{directory}: unexpected SCHC representation")
    delivered = scalar(directory, "LoRaNetwork.server.sink", name)
    if delivered > 1 or len(re.findall(delivery, log, re.M)) != delivered:
        raise ValueError(f"{directory}: inconsistent delivery observations")
    energy, = field.environment.energy_summary("lorawan", directory)
    run_id, = re.findall(r"^Assigned runID=(\S+)", log, re.M)
    result, = directory.glob("*.sca")
    if (energy["config"] != configuration or energy["seconds"] != 8
            or f"run {run_id}" not in result.read_text().splitlines()):
        raise ValueError(f"{directory}: inconsistent result identity or observation length")
    return dict(seed=energy["seed"], seconds=energy["seconds"], run=run_id,
                metrics={"Delivered": delivered, "PHY bytes": int(frame_bytes),
                         "Airtime (ms)": float(1000 * (Decimal(end) - Decimal(start))),
                         "Radio mJ": round(1000 * energy["joules"], 3)})


def measure(directory, case, observation):
    metrics = observation["metrics"]
    if case.study == "home":
        controller = "ThreadBorder.backbone.app[1]"
        light = "ThreadBorder.node[0].app[3]"
        return dict(actions=2, discovered=metrics["Discovered"], completed=metrics["Completed"],
                    retries=scalar(directory, controller, "retries"),
                    timeouts=scalar(directory, controller, "timeouts"),
                    toggle_commands=metrics["Commands"],
                    duplicates_at_light=scalar(directory, light, "duplicates"),
                    final_on=scalar(directory, light, "finalOn"))
    if case.study == "agriculture":
        return dict(offered=1, delivered=metrics["Delivered"], phy_bytes=metrics["PHY bytes"],
                    airtime_ms=metrics["Airtime (ms)"], radio_mj_0_to_8s=metrics["Radio mJ"])
    if case.study == "city":
        return dict(offered=1, delivered=metrics["Delivered"],
                    illustrative_radio_mj_0_to_4s=metrics["Estimated mJ"])
    if case.study == "industry":
        delays = observation["delayMs"]
        counts = {f"by_{deadline}_ms": sum(delay is not None and delay <= deadline for delay in delays)
                  for deadline in DEADLINES_MS}
        return dict(offered=metrics["Offered"], delivered=metrics["Received"], **counts)
    client = "CoapNetwork.client.app[0]"
    return dict(offered=scalar(directory, client, "requestStarted:count"), completed=metrics["Completed"],
                origin_receipts=metrics["At origin"])


def run_case(raw, indexed_case):
    index, case = indexed_case
    name = f"{case.study}-{index:03d}"
    directory = raw / name
    print(name, case.configuration, case.factors, f"run={case.run_number}", flush=True)
    try:
        field.simulate(directory, case.field_workload, case.run_number)
        observation = (measure_agriculture(directory, case.configuration) if case.study == "agriculture"
                       else field.summarize(directory, case.field_workload, case.run_number))
        if case.study == "industry" and int(observation["seed"]) != case.run_number:
            raise ValueError(f"{directory}: expected seed {case.run_number}")
        row = dict(case=name, configuration=case.configuration, **case.factors,
                   seed=int(observation["seed"]), run_id=observation["run"], seconds=observation["seconds"],
                   **measure(directory, case, observation))
    except Exception as exc:
        raise RuntimeError(f"Run outputs retained at {directory}") from exc
    packets = [dict(case=name, sequence=i, delay_ms=value)
               for i, value in enumerate(observation.get("delayMs", []))]
    inputs = dict(case=name, study=case.study, directory=case.directory,
                  configuration=case.configuration, run_number=case.run_number, options=case.options)
    shutil.rmtree(directory)
    return case.study, row, packets, inputs


def write_csv(path, rows):
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(rows[0]), lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def uncertainty(values):
    count = len(values)
    if count != len(SEEDS):
        raise ValueError(f"Expected {len(SEEDS)} seeds, found {count}")
    mean = statistics.mean(values)
    sd = statistics.stdev(values)
    half_width = T_95_DF9 * sd / math.sqrt(count)
    return dict(seeds=count, mean_pp=round(mean, 6), min_pp=round(min(values), 6),
                max_pp=round(max(values), 6), sample_sd_pp=round(sd, 6),
                ci95_low_pp=round(mean - half_width, 6) if sd else None,
                ci95_high_pp=round(mean + half_width, 6) if sd else None)


def industry_uncertainty(rows):
    groups = {}
    for row in rows:
        cell = row["offer_interval_ms"], row["multicast_load"]
        schedule = row["configuration"]
        groups.setdefault(cell, {}).setdefault(schedule, {})[row["seed"]] = row
    outcomes = ("delivered", *(f"by_{deadline}_ms" for deadline in DEADLINES_MS))
    for (interval, load), schedules in groups.items():
        for outcome in outcomes:
            percentages = {schedule: {seed: 100 * row[outcome] / row["offered"]
                                      for seed, row in by_seed.items()}
                           for schedule, by_seed in schedules.items()}
            for schedule, values in percentages.items():
                yield dict(offer_interval_ms=interval, multicast_load=load, outcome=outcome,
                           comparison=schedule, **uncertainty(list(values.values())))
            for treatment, control in (("Hopping", "Fixed"), ("Adaptive", "Hopping")):
                paired = [percentages[treatment][seed] - percentages[control][seed] for seed in SEEDS]
                yield dict(offer_interval_ms=interval, multicast_load=load, outcome=outcome,
                           comparison=f"{treatment} minus {control}", **uncertainty(paired))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True, help="directory for generated results")
    parser.add_argument("--jobs", type=int, choices=(1, 2), default=2)
    parser.add_argument("--study", action="append", choices=STUDIES,
                        help="run only the selected study; repeat to select multiple studies")
    args = parser.parse_args()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    # An unpacked release has no Git history. Keep its library digest.
    head = subprocess.run(["git", "rev-parse", "--verify", "HEAD"], cwd=field.ROOT,
                          text=True, capture_output=True)
    revision = head.stdout.strip() if head.returncode == 0 else None
    library = field.ROOT / "src/libMIoT.so"
    library_hash = hashlib.sha256(library.read_bytes()).hexdigest()
    work = field.ROOT / "out"
    work.mkdir(exist_ok=True)
    raw = Path(tempfile.mkdtemp(dir=work, prefix="field-campaign."))
    chosen = args.study or STUDIES
    cases = [case for generate in STUDIES.values() for case in generate()]
    jobs = [(index, case) for index, case in enumerate(cases) if case.study in chosen]
    results = {study: [] for study in STUDIES if study in chosen}
    packets = []
    inputs = []
    with ThreadPoolExecutor(max_workers=args.jobs) as executor:
        for study, row, packet_rows, run_inputs in executor.map(lambda job: run_case(raw, job), jobs):
            results[study].append(row)
            packets.extend(packet_rows)
            inputs.append(run_inputs)
    if hashlib.sha256(library.read_bytes()).hexdigest() != library_hash:
        raise RuntimeError(f"{library} changed during the campaign")
    for study, rows in results.items():
        write_csv(output / f"{study}.csv", rows)
    if "industry" in results:
        write_csv(output / "industry-packets.csv", packets)
        write_csv(output / "industry-uncertainty.csv", list(industry_uncertainty(results["industry"])))
    manifest = dict(git_head=revision, miot_release_sha256=library_hash, runs=inputs)
    (output / "inputs.json").write_text(json.dumps(manifest, indent=2) + "\n")
    raw.rmdir()
    print(f"Wrote {len(jobs)} runs to {output}")


if __name__ == "__main__":
    main()
