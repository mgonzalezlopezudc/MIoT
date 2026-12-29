#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the four field studies from the MIoT checkout after sourcing setenv."""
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

def workloads():
    for variant in ["RoutedLight", "RoutedSleepyLight", "RoutedReparent"]:
        yield "Building", "matter", variant, variant, {}
    yield "Building", "access", "S1gWake", "HaLow echo", {}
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
            yield "Farm", directory, config, f"{name} · {distance} m", options
    for variant in ["Fixed", "Hopping", "Adaptive"]:
        yield "Factory", "sixtisch", variant, "6TiSCH · " + variant, {}
    for variant in ["RootFailover", "MulticastTree"]:
        yield "Factory", "rpl", variant, "RPL · " + variant, {}
    for variant in ["MeshRadio", "MeshRadioCollision"]:
        yield "Factory", "ble", variant, variant, {}
    for enabled in ["false", "true"]:
        yield "Telemetry", "coap", "ReverseProxyCache", "Cache " + enabled, {
            "*.client.app[0].numRequests": 100, "*.client.app[0].sendInterval": "100ms",
            "*.updater.app[0].cacheEnabled": enabled, "sim-time-limit": "15s"}
    for proto, node, topic in [("mqtt", "publisher", "factory/line1/temperature"),
                               ("mqttsn", "sensor", "sensor/temperature")]:
        messages = "".join(f"<publish at='{1000+50*i}ms' topic='{topic}' payload='{i:08x}'/>"
                           for i in range(100))
        yield "Telemetry", proto, "General", proto.upper(), {
            f"*.{node}.app[0].workload": f'xml("<{proto}>{messages}</{proto}>")'}
    for variant in ["AlwaysReachable", "TimelyWake", "Expired"]:
        yield "Telemetry", "lwm2m", variant, variant, {}

    for variant in ["BorderMatter", "BorderMatterRetry", "BorderMatterExpired"]:
        yield "Building", "thread", variant, variant, {}
    for variant in ["MeshRadioSegments", "MeshRadioRecovery", "MeshRadioIncomplete"]:
        yield "Factory", "ble", variant, variant, {}


def simulate(path, case):
    study, directory, config, label, options = case
    ini = {"sixtisch": "comparison.ini", "thread": "border.ini"}.get(directory, "omnetpp.ini")
    args = [ROOT / "bin/miot", "--release", "-u", "Cmdenv", "-f", ini, "-c", config,
            "-r", "0", f"--result-dir={path}", "--cmdenv-event-banners=false",
            "--cmdenv-express-mode=" + ("false" if directory == "sixtisch" else "true")]
    args.extend(f"--{key}={value}" for key, value in options.items())
    path.mkdir()
    with (path / "log").open("w") as log:
        subprocess.run(args, cwd=EXAMPLES / directory, stdout=log, stderr=subprocess.STDOUT, check=True)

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


def summarize(path, case):
    study, directory, config, label, options = case
    log = (path / "log").read_text()
    scalar, = path.glob("*.sca")
    lines = scalar.read_text().splitlines()
    run_id, = re.findall(r"^Assigned runID=(\S+)", log, re.M)
    stop, = re.findall(r"Simulation time limit reached -- at t=([\d.]+)s", log)
    seed, = [line.split()[2] for line in lines if line.startswith("attr seedset ")]
    if not {f"run {run_id}", f"attr configname {config}", "attr runnumber 0"}.issubset(lines):
        raise ValueError(f"Unmatched scalar file at {path}")

    def count(module, name):
        value, = [float(line.split()[3]) for line in lines if line.startswith(f"scalar {module} {name} ")]
        if not value.is_integer():
            raise ValueError(name)
        return int(value)

    if directory == "matter":
        metrics = {"Completed": count("ThreadLine.node[3].app[2]", "completed"),
                   "Retries": count("ThreadLine.node[3].app[2]", "retries"),
                   "Commands": count("ThreadLine.node[0].app[2]", "commands")}
    elif study == "Farm":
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
        summary = compare.summarize(path)
        metrics = {"Offered": summary["offered"], "Received": summary["received"],
                   "By 250 ms": summary["within250ms"]}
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
                run=run_id, seed=seed, seconds=float(stop), metrics=metrics)


def publish(root):
    data = [summarize(root / str(i), case) for i, case in enumerate(workloads())]
    (HERE / "results.js").write_text("const results = " + json.dumps(data, indent=2) + ";\n")


if __name__ == "__main__":
    root = Path(tempfile.mkdtemp(dir=ROOT / "out", prefix="field."))
    print(root, flush=True)
    for i, case in enumerate(workloads()):
        print(i, case[3], flush=True)
        simulate(root / str(i), case)
    publish(root)
