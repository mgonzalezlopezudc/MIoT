#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the five field studies from the MIoT checkout after sourcing setenv."""
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
EXAMPLES = ROOT / "examples"
sys.path.insert(0, str(EXAMPLES / "sixtisch"))
import compare
sys.path.insert(0, str(ROOT / "showcases/lorawan/environment"))
import results as environment


def workloads():
    for variant in ["RoutedLight", "RoutedSleepyLight", "RoutedReparent"]:
        yield "Smart home", "matter", variant, variant, {}
    yield "Smart home", "access", "S1gWake", "HaLow echo", {}
    for distance in [100, 1000]:
        for config, name in [("FirstWindow", "LoRaWAN"), ("NbRadio", "NB-IoT"),
                             ("LteRadio", "LTE-M"), ("S1g", "HaLow")]:
            if config == "FirstWindow":
                directory = "lorawan"
                options = {"**.vector-recording": "true", "*.gateway*.mobility.initialX": f"{distance}m",
                           "*.device[0].sensor.payload": '"' + bytes(range(40)).hex() + '"'}
            else:
                directory = "access"
                options = {"*.device[0].mobility.initialX": f"{distance}m",
                           "*.device[0].app[0].startTime": "1s", "*.device[0].app[0].stopTime": "1100ms"}
            yield "City", directory, config, f"{name} · {distance} m", options
    for variant in ["Fixed", "Hopping", "Adaptive"]:
        yield "Industry", "sixtisch", variant, "6TiSCH · " + variant, {}
    for variant in ["RootFailover", "MulticastTree"]:
        yield "Industry", "rpl", variant, "RPL · " + variant, {}
    for variant in ["MeshRadio", "MeshRadioCollision"]:
        yield "Industry", "ble", variant, variant, {}
    for enabled in ["false", "true"]:
        yield "Connected building", "coap", "ReverseProxyCache", "Cache " + enabled, {
            "*.client.app[0].numRequests": 100, "*.client.app[0].sendInterval": "100ms",
            "*.updater.app[0].cacheEnabled": enabled, "sim-time-limit": "15s"}
    for proto, node, topic in [("mqtt", "publisher", "factory/line1/temperature"),
                               ("mqttsn", "sensor", "sensor/temperature")]:
        messages = "".join(f"<publish at='{1000+50*i}ms' topic='{topic}' payload='{i:08x}'/>"
                           for i in range(100))
        yield "Connected building", proto, "General", proto.upper(), {
            f"*.{node}.app[0].workload": f'xml("<{proto}>{messages}</{proto}>")'}
    for variant in ["AlwaysReachable", "TimelyWake", "Expired"]:
        yield "Connected building", "lwm2m", variant, variant, {}

    for variant in ["BorderMatter", "BorderMatterRetry", "BorderMatterExpired"]:
        yield "Smart home", "thread", variant, variant, {}
    for variant in ["MeshRadioSegments", "MeshRadioRecovery", "MeshRadioIncomplete"]:
        yield "Industry", "ble", variant, variant, {}

    for config, label in [("EnvironmentalNative", "Native"), ("EnvironmentalUdp", "IPv6/UDP"),
                          ("EnvironmentalSchc", "SCHC")]:
        yield "Agriculture", "environment", config, label, {}


def simulate(path, case, run=0):
    study, directory, config, label, options = case
    ini = {"sixtisch": "comparison.ini", "thread": "border.ini"}.get(directory, "omnetpp.ini")
    args = [ROOT / "bin/miot", "--release", "-u", "Cmdenv", "-f", ini, "-c", config,
            "-r", str(run), f"--result-dir={path}", "--cmdenv-event-banners=false",
            "--cmdenv-express-mode=" + ("false" if directory == "sixtisch" else "true")]
    folder = EXAMPLES / directory
    if directory == "environment":
        folder = ROOT / "showcases/lorawan/environment"
        args[-2:] = ["--cmdenv-event-banners=true", "--cmdenv-express-mode=false"]
    args.extend(f"--{key}={value}" for key, value in options.items())
    path.mkdir()
    with (path / "log").open("w") as log:
        subprocess.run(args, cwd=folder, stdout=log, stderr=subprocess.STDOUT, check=True)

def energy(path, radio):
    # A common sensitivity assumption in mW, indexed by INET IRadio::RadioMode.
    power = [0, .01, 20, 50, 70, 20]
    vec, = path.glob("*.vec")
    lines = vec.read_text().splitlines()
    key, = [line.split()[1] for line in lines if line.startswith("vector ") and
            line.endswith(f" {radio} radioMode:vector ETV")]
    events = [(float(t), int(mode)) for row in lines if row.startswith(key + "\t")
              for _, _, t, mode in [row.split()] if float(t) <= 4]
    if not events or events[0][0] != 0:
        raise ValueError(f"{path} lacks the initial radio mode")
    return round(sum((end - start) * power[mode] for (start, mode), (end, _) in
                     zip(events, events[1:] + [(4, 0)])), 3)


def summarize(path, case, run=0):
    study, directory, config, label, options = case
    log = (path / "log").read_text()
    scalar, = path.glob("*.sca")
    lines = scalar.read_text().splitlines()
    run_id, = re.findall(r"^Assigned runID=(\S+)", log, re.M)
    stop, = re.findall(r"Simulation time limit reached -- at t=([\d.]+)s", log)
    seed, = [line.split()[2] for line in lines if line.startswith("attr seedset ")]
    if not {f"run {run_id}", f"attr configname {config}", f"attr runnumber {run}"}.issubset(lines):
        raise ValueError(f"Unmatched scalar file at {path}")

    def count(module, name):
        value, = [float(line.split()[3]) for line in lines if line.startswith(f"scalar {module} {name} ")]
        if not value.is_integer():
            raise ValueError(name)
        return int(value)

    extra = {}
    if directory == "environment":
        reading = environment.summarize(path)
        metrics = {"Airtime (ms)": round(1000 * reading["airtime_s"], 3),
                   "PHY bytes": reading["phy_bytes"], "Radio mJ": round(reading["radio_mJ"], 3),
                   "Delivered": reading["delivered"]}
    elif directory == "matter":
        metrics = {"Completed": count("ThreadLine.node[3].app[2]", "completed"),
                   "Retries": count("ThreadLine.node[3].app[2]", "retries"),
                   "Commands": count("ThreadLine.node[0].app[2]", "commands")}
    elif study == "City":
        if directory == "lorawan":
            received = count("LoRaNetwork.server.sink", "deliveries")
            radio = "LoRaNetwork.device[0].radio"
        else:
            received = count("PacketAccess.base[0].app[0]", "packetReceived:count")
            radio = "PacketAccess.device[0].wlan[0].radio"
        metrics = {"Delivered": received, "Estimated mJ": energy(path, radio)}
    elif directory == "access":
        metrics = {"Echoes at UDP": count("PacketAccess.device[0].udp", "packetReceived:count"),
                   "At application": count("PacketAccess.device[0].app[0]", "packetReceived:count")}
    elif directory == "sixtisch":
        # Missing deliveries stay in sequence order so changing the display
        # deadline never changes the denominator or imputes arrival times.
        records = compare.read_results(path)
        sent, _ = records[compare.SOURCE + ".app[0]", "packetSent:vector(packetBytes)"]
        received, _ = records[compare.SINK + ".app[0]", "packetReceived:vector(packetBytes)"]
        sequences, *_ = compare.observations(log)
        delays = [None] * len(sent)
        for seq, arrival in zip(sequences, received, strict=True):
            if not 0 <= seq < len(sent) or delays[seq] is not None or arrival < sent[seq]:
                raise ValueError(f"Unmatched arrival for reading {seq} at {path}")
            delays[seq] = round(1000 * (arrival - sent[seq]), 9)
        extra["delayMs"] = delays
        metrics = {"Offered": len(sent), "Received": len(received),
                   "By 250 ms": sum(ms is not None and ms <= 250 for ms in delays)}
    elif directory == "thread":
        metrics = {"Completed": count("ThreadBorder.backbone.app[1]", "completed"),
                   "Discovered": count("ThreadBorder.backbone.app[0]", "discoveries"),
                   "Commands": count("ThreadBorder.node[0].app[3]", "commands")}
    elif directory == "ble" and config not in ("MeshRadio", "MeshRadioCollision"):
        metrics = {"Delivered": count("BleMeshRadioNetwork.node[1].mesh", "delivered"),
                   "Retries": count("BleMeshRadioNetwork.node[0].mesh", "segmentRetries"),
                   "Expired": count("BleMeshRadioNetwork.node[1].mesh", "incompleteExpired")}
    elif directory == "ble":
        destination = 2 if config == "MeshRadioCollision" else 1
        metrics = {"Delivered": count(f"BleMeshRadioNetwork.node[{destination}].mesh", "delivered"),
                   "Relayed": count("BleMeshRadioNetwork.node[2].mesh", "relayed")}
    elif directory == "rpl":
        source = 1 if config == "RootFailover" else 0
        metrics = {"Sent": count(f"RplNetwork.node[{source}].app[0]", "packetSent:count"),
                   "At node 3": count("RplNetwork.node[3].app[0]", "packetReceived:count")}
    elif directory == "coap":
        metrics = {"Completed": count("CoapNetwork.client.app[0]", "requestCompleted:count"),
                   "At origin": count("CoapNetwork.server.app[0]", "packetReceived:count")}
    elif directory == "lwm2m":
        server = "CoapDtlsNetwork.server.app[0]"
        metrics = {"Succeeded": count(server, "commandsSucceeded"),
                   "Discarded": count(server, "commandsDiscarded")}
    else:
        observer = "MqttNetwork.subscriber" if directory == "mqtt" else "MqttSnNetwork.observer"
        metrics = {"Delivered": count(observer + ".app[0]", "deliveredMessages:count")}
    return dict(study=study, label=label, config=config, directory=directory,
                run=run_id, seed=seed, seconds=float(stop), metrics=metrics, **extra)


def publish(root):
    data = [summarize(root / str(i), case) for i, case in enumerate(workloads())]
    for run in range(1, 5):
        for i, case in enumerate(workloads()):
            if case[1] == "sixtisch":
                data.append(summarize(root / f"{i}-{run}", case, run))
    (HERE / "results.js").write_text("const results = " + json.dumps(data, indent=2) + ";\n")


if __name__ == "__main__":
    (ROOT / "out").mkdir(exist_ok=True)
    root = Path(tempfile.mkdtemp(dir=ROOT / "out", prefix="field."))
    print(root, flush=True)
    for i, case in enumerate(workloads()):
        print(i, case[3], flush=True)
        simulate(root / str(i), case)
        if case[1] == "sixtisch":
            for run in range(1, 5):
                simulate(root / f"{i}-{run}", case, run)
    publish(root)
