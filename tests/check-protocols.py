# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the four protocol experiments and compare application and protocol observations."""

import argparse
import re
import shlex
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def expect(observed, expected):
    if observed != expected:
        raise ValueError(f"Expected {expected!r}, observed {observed!r}")


def run(directory, config, mode, run_number=0):
    output = Path(tempfile.mkdtemp(prefix=f"{config}-{mode}-", dir=ROOT / "out"))
    print(f"{directory} {config} #{run_number}  {output}", flush=True)
    args = [
        ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", "omnetpp.ini",
        "-c", config, "-r", str(run_number), "--result-dir=" + str(output),
        "--cmdenv-express-mode=false", "--cmdenv-event-banners=false",
        "--cmdenv-log-prefix=[%l] time=%t module=%M ",
    ]
    with (output / "log").open("w") as stream:
        subprocess.run(args, cwd=ROOT / "examples" / directory, timeout=120,
                       stdout=stream, stderr=subprocess.STDOUT, check=True)
    log = (output / "log").read_text()
    if "Simulation time limit reached" not in log or "undisposed object:" in log:
        raise ValueError(f"Unexpected termination, see {output}/log")
    path, = output.glob("*.sca")
    scalars = {}
    for line in path.read_text().splitlines():
        if line.startswith("scalar "):
            _, module, name, value = shlex.split(line)
            scalars[module, name] = float(value)
    return log, scalars


def check_mqtt(mode):
    receiver = "MqttNetwork.subscriber.app[0]"
    for config, resumed, deliveries in [
        ("History", "1", [("3", "0"), ("9", "0"), ("4", "0")]),
        ("FreshOnly", "1", [("3", "0"), ("4", "0")]),
        ("LostSession", "0", [("3", "0"), ("4", "1")]),
    ]:
        log, data = run("mqtt5", config, mode)
        expect(data[receiver, "deliveredMessages:count"], len(deliveries))
        # Match both endpoints on one timeline. Separate totals cannot
        # distinguish a queued delivery from one made before reconnect.
        events = re.findall(r"MQTT 5 client monitor session present=(\d+)|" + re.escape(receiver) +
                            r" MQTT delivered topic=port/container/temperature bytes=(\d+) retained=(\d) qos=1", log)
        expect(events, [("0", "", ""), ("", *deliveries[0]), (resumed, "", ""),
                        *(("", *delivery) for delivery in deliveries[1:])])
        expect(log.count("MQTT subscribe client=monitor filter=port/+/temperature grant=1"),
               1 if resumed == "1" else 2)
        if config == "FreshOnly":
            expect(log.count("MQTT expired client=monitor bytes=9"), 1)
            expect(re.findall(r"MQTT send client=monitor type=3 .*?payload=(\d+)", log), ["3", "4"])


def check_tsch(mode):
    for config, count in (("Pair", 2), ("Disjoint", 0)):
        log, data = run("wireless/tsch", config, mode, 1)
        expect(data["LowpanNetwork.node[1].app[0]", "packetReceived:count"], count)
        starts = re.findall(r"TSCH PHY ASN=(\d+) DATA start=([\d.]+) ", log)
        expected = [("1", "0.01212"), ("6", "0.06212")]
        if not count:
            expected += [("11", "0.11212"), ("16", "0.16212")]
        expect(starts, expected)
        for asn, channel in [(1, 25), (6, 11)]:
            expect(log.count(f"TSCH ASN={asn} slotframe=0 channel={channel} role=TX "), 1)
        expect(re.findall(r"TSCH PHY ASN=(\d+) ACK start=", log), ["1", "6"] if count else [])


def check_sixtisch(mode):
    log, data = run("sixtisch", "Adaptive", mode)
    commits = re.findall(
        r"module=LowpanNetwork\.node\[(\d)\]\.wlan\[0\]\.mac 6P committed command=(\d+) "
        r"peer=\S+ slot=(\d+) channel=(\d+) tx=(\d) nextSeq=(\d+)", log)
    tx = [(cmd, slot, channel, seq) for node, cmd, slot, channel, role, seq in commits
          if (node, role) == ("0", "1")]
    rx = [(cmd, slot, channel, seq) for node, cmd, slot, channel, role, seq in commits
          if (node, role) == ("1", "0")]
    expect(tx, rx)
    expect(len(commits), 14)
    expect([(cmd, seq) for cmd, _, _, seq in tx],
           [("1" if i <= 4 else "2", str(i)) for i in range(1, 8)])
    cells = set()
    for command, slot, channel, _ in tx:
        if command == "1":
            cells.add((slot, channel))
        else:
            cells.remove((slot, channel))
    expect(len(cells), 1)
    expect(data["LowpanNetwork.node[1].app[0]", "packetReceived:count"], 14)


def check_rpl(mode):
    for config, targets in (("Storing", [3, 2, 1]), ("NonStoring", [3, 0, 0])):
        _, data = run("rpl", config, mode)
        expect(data["RplNetwork.node[0].app[0]", "requestCompleted:count"], 4)
        expect([data[f"RplNetwork.node[{i}].ipv6.rpl", "known targets"] for i in range(3)], targets)


def check_lwm2m(mode):
    server = "CoapDtlsNetwork.server.app[0]"
    for config in ("AlwaysReachable", "TimelyWake", "Expired"):
        log, data = run("lwm2m", config, mode)
        expired = config == "Expired"
        expect(data[server, "commandsSucceeded"], 1 if expired else 2)
        expect(data[server, "commandsDiscarded"], int(expired))
        expect(data[server, "registrationsExpired"], int(expired))
        expect(data["CoapDtlsNetwork.client.app[0]", "registrationsCreated"], 2 if expired else 1)
        pattern = (r"time=([\d.]+) module=" + re.escape(server)
                   + r" LwM2M downlink ep=node7 location=/rd/a1 op=2 uri=/3/0/0 ")
        sent = re.findall(pattern, log)
        issued, = re.findall(r"time=([\d.]+) module=" + re.escape(server)
                             + r" LwM2M enqueue location=/rd/a1 op=2\b", log)
        if expired:
            expect(sent, [])
            expect(log.count("LwM2M downlink ep=node7 "), 1)
            expect(log.count("LwM2M retire ep=node7 location=/rd/a1 queued=1 pending=0"), 1)
            expect(log.count("LwM2M client response id=2 code=132 "), 1)
            expect(log.count("LwM2M Register ep=node7 location=/rd/a2 "), 1)
        else:
            actual, = sent
            wait = float(actual) - float(issued)
            if config == "TimelyWake":
                if not 60 <= wait < 60.01:
                    raise ValueError(f"Unexpected queue delay {wait}")
            else:
                expect(wait, 0)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=("release", "debug"), default="debug")
    args = parser.parse_args()
    for check in (check_mqtt, check_tsch, check_sixtisch, check_rpl, check_lwm2m):
        check(args.mode)
        print(f"PASS {check.__name__}", flush=True)
