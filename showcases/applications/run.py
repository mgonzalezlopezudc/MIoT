#!/usr/bin/env python3
"""Run the application experiments and extract the measurements used by the replay."""
import argparse
import importlib.util
import json
import math
from pathlib import Path
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parent
SCENES = ("stadium", "fire", "port", "conveyor", "greenhouse", "drone", "blackout",
          "firmware", "river", "parking", "cadence", "espresso", "baggage",
          "alpine", "ramen", "observatory", "fireworks", "manta", "finish")


class Run:
    """Read MIoT's OMNeT++ text results for a single run, keyed relative to the network."""
    def __init__(self, directory, config):
        self.directory = directory
        self.config = config
        self.elog, = directory.glob("*.elog")
        scalar_file, = directory.glob("*.sca")
        self.scalars = {}
        self.parameters = {}
        with scalar_file.open() as stream:
            for line in stream:
                if line.startswith("par "):
                    _, module, name, value = line.split(maxsplit=3)
                    self.parameters[module.partition(".")[2], name] = value.strip()
                elif line.startswith("scalar "):
                    _, module, measurement = line.split(maxsplit=2)
                    name, value = measurement.rsplit(maxsplit=1)
                    name = name.strip('"')
                    self.scalars[module.partition(".")[2], name] = float(value)
        self.vectors = {}
        for file in directory.glob("*.vec"):
            data = {}
            with file.open() as stream:
                for line in stream:
                    if line.startswith("vector "):
                        _, number, module, name, columns = line.split()
                        if columns not in ("ETV", "TV"):
                            raise ValueError(f"{file}: unsupported columns {columns}")
                        data[number] = self.vectors[module.partition(".")[2], name] = []
                    elif line[0].isdigit():
                        number, *_, seconds, value = line.split()
                        data[number].append((float(seconds), float(value)))

    def vector(self, module, name):
        matches = [values for (path, key), values in self.vectors.items()
                   if path == module and (key == name or key.partition(":")[0] == name)]
        if len(matches) != 1:
            raise ValueError(f"{self.config}: expected one {module}.{name}, got {len(matches)}")
        return matches[0]

    def payloads(self, module):
        """Decode -1 separators followed by zero or more bytes at the same instant."""
        deliveries = []
        for time, value in self.vector(module, "deliveredOctet"):
            if value == -1:
                deliveries.append((time, bytearray()))
            elif not deliveries or time != deliveries[-1][0] or not value.is_integer() or not 0 <= value <= 255:
                raise ValueError(f"{self.config}: invalid payload sample at {time} on {module}")
            else:
                deliveries[-1][1].append(int(value))
        return [(time, bytes(data)) for time, data in deliveries]

    def scalar(self, module, name):
        return self.scalars[module, name]


def simulate(scene, config, directory):
    # Old scalars and event logs could mask an incomplete simulation.
    directory.mkdir(parents=True)
    command = [ROOT.parents[1] / "bin/miot", "--release", "-u", "Cmdenv", "-c", config, "-r", "0",
               f"--result-dir={directory}", "--record-eventlog=true",
               "--eventlog-options=message,module"]
    result = subprocess.run(command, cwd=ROOT / scene, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT, text=True, timeout=120)
    (directory / "simulation.log").write_text(result.stdout)
    if result.returncode or "undisposed object:" in result.stdout:
        raise RuntimeError(result.stdout)
    return Run(directory, config)


def experiment(scene, output):
    spec = importlib.util.spec_from_file_location(scene, ROOT / scene / "scenario.py")
    scenario = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(scenario)
    runs = [simulate(scene, config, output / scene / config) for config in scenario.CONFIGS]
    traces = scenario.analyze(runs)
    if len(traces) != 2:
        raise ValueError(f"{scene}: need two traces")
    for run, trace in zip(runs, traces, strict=True):
        trace["config"] = run.config
        times = [time for time, _ in trace["events"]]
        if not (times and times == sorted(times) and 0 <= times[0] <= times[-1] <= trace["duration"]
                and math.isfinite(trace["duration"]) and trace["duration"] > 0):
            raise ValueError(f"{scene}/{run.config}: invalid event timeline {times}")
        print(f"{scene}/{run.config}  " + "   ".join(f"{k} {v}" for k, v in trace["metrics"]), flush=True)
    (output / f"{scene}.json").write_text(json.dumps(traces, allow_nan=False, indent=2) + "\n")
    return traces


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("scenes", nargs="*", metavar="SCENE", help=", ".join(SCENES))
    parser.add_argument("--output", type=Path, help="keep results and JSON here (each scene/config directory must be new)")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--refresh", action="store_true", help="regenerate the gallery from all runs")
    group.add_argument("--check", action="store_true", help="compare all measurements with the gallery")
    args = parser.parse_args()
    if not __debug__:
        parser.error("Use Python without -O so all measurement checks run.")
    if (args.check or args.refresh) and args.scenes:
        parser.error("The gallery requires all experiments. Omit the scene names.")
    if set(args.scenes) - set(SCENES):
        parser.error("Choose from " + ", ".join(SCENES))
    with tempfile.TemporaryDirectory(prefix="miot-apps-") as tmp:
        output = args.output.resolve() if args.output else Path(tmp)
        traces = {}
        for scene in args.scenes or SCENES:
            traces[scene] = experiment(scene, output)
            if not args.output:
                shutil.rmtree(output / scene)
        if args.check or args.refresh:
            target = ROOT / "replay/traces.js"
            # Keep each run on a separate line so a single changed result is easy to locate.
            entries = []
            for name, pair in traces.items():
                rows = [json.dumps(run, allow_nan=False, ensure_ascii=False, separators=(",", ":")) for run in pair]
                entries.append(f'  "{name}": [\n    {rows[0]},\n    {rows[1]}\n  ]')
            data = "{\n" + ",\n".join(entries) + "\n}"
            script = "// Generated by run.py --refresh from MIoT run 0.\nconst traces = " + data + ";\n"
            if args.refresh:
                target.write_text(script)
            elif target.read_text() != script:
                raise SystemExit("Measurements differ from the replay. Inspect --output before refreshing.")
            else:
                print(f"All {2 * len(traces)} traces match the replay.")


if __name__ == "__main__":
    main()
