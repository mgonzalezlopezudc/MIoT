# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the field experiments and extract a browser replay from recorded events."""

import argparse
import csv
import json
from pathlib import Path
import re
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
SCENES = {"FastMeters": (2, 97260), "EdgeMeter": (2, 97260),
          "Periodic": (1, 2460), "LocalAlarm": (1, 2460),
          "FleetBurst": (12, 11160), "Staggered": (12, 11160)}
TX = re.compile(r"module=LoRaNetwork.device\[(\d+)\]\.radio: LoRa TX start=(\S+) end=(\S+) hz=(\d+) dr=(\d+) bytes=23 ")
FILTER = ('(type =~ vector AND (module =~ "**.sensor" OR module =~ "**.sink")) OR '
          '(type =~ scalar AND (module =~ "**.sink" OR name =~ "acknowledged" OR name =~ "reports" '
          'OR name =~ "overlap" OR name =~ "weak" OR name =~ "transmissions"))')


def expect(actual, expected):
    if actual != expected:
        raise ValueError(f"Expected {expected!r}, got {actual!r}")


def simulate(root, mode, config):
    directory = root / config
    directory.mkdir()
    count, end = SCENES[config]
    with (directory / "run.log").open("w") as log:
        subprocess.run(["miot", "--" + mode, "-u", "Cmdenv", "-c", config, "-r", "0",
                        "--result-dir=" + str(directory), "--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: "],
                       cwd=HERE, stdout=log, stderr=subprocess.STDOUT, check=True)
    trace = (directory / "run.log").read_text()
    if f"Simulation time limit reached -- at t={end}s," not in trace:
        raise ValueError(f"{config} did not reach {end} seconds")
    output = directory / "results.csv"
    subprocess.run(["opp_scavetool", "export", "-F", "CSV-R", "-f", FILTER, "-o", output,
                    *directory.glob("*.sca"), *directory.glob("*.vec")], check=True)
    attrs, scalars, vectors = {}, {}, {}
    with output.open() as stream:
        for row in csv.DictReader(stream):
            if row["type"] == "runattr":
                attrs[row["attrname"]] = row["attrvalue"]
            key = row["module"].removeprefix("LoRaNetwork."), row["name"]
            if row["type"] == "scalar":
                scalars[key] = float(row["value"])
            if row["type"] == "vector":
                vectors[key] = list(zip(map(float, row["vectime"].split()), map(int, row["vecvalue"].split()), strict=True))
    expect([attrs[k] for k in ("configname", "runnumber", "seedset")], [config, "0", "0"])

    def series(module, values, flags):
        points = []
        for (t, value), (other, flag) in zip(vectors[module, values], vectors[module, flags], strict=True):
            expect(t, other)
            points.append([round(t, 6), value, flag])
        return points

    sites = []
    for i in range(count):
        tx = [[round(float(start), 6), round(float(stop), 6), int(hz), int(dr)]
              for site, start, stop, hz, dr in TX.findall(trace) if int(site) == i]
        expect(len(tx), scalars[f"device[{i}].radio", "transmissions"])
        samples = series(f"device[{i}].sensor", "measurement", "alarm")
        rx = series("server.sink", f"received{i}", f"attention{i}") if ("server.sink", f"received{i}") in vectors else []
        sites.append(dict(samples=samples, tx=tx, rx=rx))
    expect(sum(len(site["rx"]) for site in sites), scalars["server.sink", "deliveries"])
    result = dict(sites=sites, end=end, reports=int(scalars["server.networkServer", "reports"]),
                  fresh=int(scalars["server.sink", "freshSites"]), actions=int(scalars["server.sink", "actionSites"]),
                  acks=sum(scalars[f"device[{i}].mac", "acknowledged"] for i in range(count)))
    for loss in ("weak", "overlap"):
        result[loss] = [sum(scalars[f"gateway{gateway}.radio[{j}]", loss] for j in range(3)) for gateway in "AB"]
    return result


def compare(runs):
    for left, right in (("FastMeters", "EdgeMeter"), ("Periodic", "LocalAlarm"), ("FleetBurst", "Staggered")):
        for a, b in zip(runs[left]["sites"], runs[right]["sites"], strict=True):
            expect(a["samples"], b["samples"])

    fast, edge = runs["FastMeters"], runs["EdgeMeter"]
    expect(fast["sites"][0], edge["sites"][0])
    expect(len(edge["sites"][0]["rx"]), 9)
    expect([p[2] for p in edge["sites"][0]["rx"]], [0] * 9)
    expect(fast["sites"][1]["rx"], [])
    expect((fast["weak"], edge["weak"]), ([9, 9], [0, 9]))
    for run, rate in ((fast, 5), (edge, 2)):
        expect([tx[3] for tx in run["sites"][1]["tx"]], [rate] * 9)
    remote = edge["sites"][1]
    expect([point[2] for point in remote["samples"]], [0] * 23 + [1] * 4)
    expect([point[1:] for point in remote["rx"]], [point[1:] for point in remote["samples"][2::3]])
    expect(remote["rx"][-2:], [[86412.405693, 47706, 1], [97212.405693, 47706, 1]])
    expect((fast["reports"], edge["reports"], edge["actions"]), (18, 27, 1))

    periodic, local = runs["Periodic"], runs["LocalAlarm"]
    baseline = [[1.148153, 39, 0], [1201.148153, 42, 0], [2401.148153, 39, 0]]
    expect(periodic["sites"][0]["rx"], baseline)
    expect(local["sites"][0]["rx"], baseline[:1] + [[601.148153, 98, 1], [841.148153, 75, 0]] + baseline[1:])
    expect([p[1:] for p in local["sites"][0]["samples"][8:11]], [[84, 0], [92, 0], [98, 1]])
    expect((periodic["acks"], local["acks"]), (0, 1))
    expect([len(r["sites"][0]["tx"]) for r in (periodic, local)], [3, 5])

    burst, spread = runs["FleetBurst"], runs["Staggered"]
    expect((burst["fresh"], burst["actions"], burst["overlap"]), (0, 0, [12, 12]))
    expect((spread["fresh"], spread["actions"], spread["overlap"]), (12, 6, [0, 0]))
    for i, (a, b) in enumerate(zip(burst["sites"], spread["sites"], strict=True)):
        expect(len(a["tx"]), 2)
        expect([t[2:] for t in a["tx"]], [t[2:] for t in b["tx"]])
        expect(a["rx"], b["rx"][:1])
        expect(a["rx"][0][1:], [a["samples"][0][1], 0])
        expect(b["samples"][1][0], 10801)
        expect(b["tx"][1][3], 3)
        expect(len(b["rx"]), 2)
        expect(b["rx"][1][1:], [b["samples"][1][1], int(i in {0, 2, 4, 5, 7, 9})])
        if not (10801 <= a["tx"][1][0] <= 10802 and 10801 <= b["tx"][1][0] <= 11101 and
                b["tx"][1][1] < b["rx"][1][0] < 11160):
            raise ValueError(f"Unexpected survey timing at bin {i}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    args = parser.parse_args()
    base = HERE.parents[1] / "out" / "lorawan"
    base.mkdir(parents=True, exist_ok=True)
    root = Path(tempfile.mkdtemp(dir=base, prefix="field-" + args.mode + "-"))
    print(root, flush=True)
    runs = {config: simulate(root, args.mode, config) for config in SCENES}
    compare(runs)
    (root / "traces.js").write_text("const runs = " + json.dumps(runs, separators=(",", ":")) + ";\n")
    print("PASS water meters, refrigerator and bin survey")


if __name__ == "__main__":
    main()
