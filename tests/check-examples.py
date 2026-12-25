"""Run representative networks and check the receiver's OMNeT++ scalars."""

import argparse
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = [
    ("mqtt", "omnetpp.ini", "General", 0, {
        ("MqttNetwork.subscriber.app[0]", "deliveredMessages:count"): 3,
    }),
    ("mqttsn", "omnetpp.ini", "General", 0, {
        ("MqttSnNetwork.observer.app[0]", "deliveredMessages:count"): 2,
        ("MqttSnNetwork.sensor.app[0]", "deliveredMessages:count"): 1,
    }),
    ("coap", "omnetpp.ini", "General", 0, {
        ("CoapNetwork.client.app[0]", "requestCompleted:count"): 1,
    }),
    ("dtls", "omnetpp.ini", "Basic", 0, {
        ("DtlsNetwork.server.app[0].dtls", "associationEstablished:count"): 1,
        ("DtlsNetwork.server.app[0].dtls", "packetReceived:count"): 20,
    }),
    ("coapdtls", "omnetpp.ini", "PskBasic", 0, {
        ("CoapDtlsNetwork.client.app[0].dtls", "associationEstablished:count"): 1,
        ("CoapDtlsNetwork.client.app[0].coap", "requestCompleted:count"): 3,
    }),
    ("lowpan", "omnetpp.ini", "General", 0, {
        ("LowpanNetwork.node[0].app[0]", "pingRxSeq:count"): 1,
    }),
    ("lowpan", "route.ini", "General", 0, {
        ("LowpanRouteNetwork.node[2].app[0]", "packetReceived:count"): 1,
    }),
    ("lowpan", "telemetry.ini", "Gateway", 0, {
        ("LowpanNetwork.node[0].app[0]", "requestCompleted:count"): 2,
        ("LowpanNetwork.node[1].app[3]", "deliveredMessages:count"): 1,
    }),
    ("lowpan", "telemetry.ini", "AssociatedGateway", 1, {
        ("LowpanNetwork.management[0]", "associations"): 1,
        ("LowpanNetwork.node[0].app[0]", "requestCompleted:count"): 2,
        ("LowpanNetwork.node[1].app[3]", "deliveredMessages:count"): 1,
    }),
    ("lowpan", "secure.ini", "AssociatedGateway", 1, {
        ("LowpanNetwork.management[0]", "associations"): 1,
        ("LowpanNetwork.node[0].app[0].dtls", "associationEstablished:count"): 1,
        ("LowpanNetwork.node[0].app[0].coap", "requestCompleted:count"): 2,
        ("LowpanNetwork.node[1].app[3]", "deliveredMessages:count"): 1,
    }),
    ("lowpan", "omnetpp.ini", "Managed", 1, {
        ("LowpanNetwork.node[0].app[0]", "pingRxSeq:count"): 1,
        ("LowpanNetwork.node[0].wlan[0].lowpan", "nativeFrameTransmissionSucceeded:count"): 13,
        ("LowpanNetwork.node[1].wlan[0].lowpan", "nativeFrameTransmissionSucceeded:count"): 13,
    }),
    ("lowpan", "omnetpp.ini", "Expired", 0, {
        ("LowpanNetwork.node[0].wlan[0].lowpan", "fragmentSent:count"): 13,
        ("LowpanNetwork.node[0].wlan[0].lowpan", "nativeFrameTransmissionFailed:count"): 13,
        ("LowpanNetwork.node[0].wlan[0].bridge", "packetDropped:count"): 13,
        ("LowpanNetwork.node[1].wlan[0].lowpan", "fragmentReceived:count"): 0,
    }),
]

# Check both endpoints after the handshake has crossed a fragmented IPv6 link.
for native, associated, reassembled in (("General", "Associated", 2), ("Legacy", "AssociatedLegacy", 1)):
    expected = {("LowpanNetwork.node[0].app[0].coap", "requestCompleted:count"): 2}
    for node in ("LowpanNetwork.node[0]", "LowpanNetwork.node[1]"):
        expected[node + ".app[0].dtls", "associationEstablished:count"] = 1
        expected[node + ".app[0].dtls", "recordDropped:count"] = 0
        expected[node + ".wlan[0].lowpan", "reassemblyCompleted:count"] = reassembled
        expected[node + ".wlan[0].lowpan", "nativeFrameTransmissionFailed:count"] = 0
    CASES.append(("lowpan", "secure.ini", native, 0, expected))
    for run in (0, 1):
        CASES.append(("lowpan", "secure.ini", associated, run, {
            **expected,
            ("LowpanNetwork.management[0]", "associations"): 1,
            ("LowpanNetwork.node[0].wlan[0].bridge", "packetDropped:count"): 0,
            ("LowpanNetwork.node[1].wlan[0].bridge", "packetDropped:count"): 0,
        }))

for run in (0, 1):  # Typed frames, then serialized frames.
    CASES.append(("wireless/ieee802154managed", "omnetpp.ini", "General", run, {
        ("ManagedPan.device.app", "completedCycles"): 2,
        ("ManagedPan.coordinator.app", "receivedMsdus"): 2,
        ("ManagedPan.device.app", "receivedMsdus"): 2,
    }))


def check(mode, directory, ini, config, run, expected):
    label = f"{directory}/{ini} {config} #{run}"
    with tempfile.TemporaryDirectory(prefix="miot-") as results:
        process = subprocess.run(
            [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", ini, "-c", config,
             "-r", str(run), "--result-dir=" + results, "--cmdenv-express-mode=true"],
            cwd=ROOT / "examples" / directory, text=True, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT, timeout=120)
        if process.returncode or "undisposed object:" in process.stdout:
            raise SystemExit(f"{label} failed\n{process.stdout}")
        actual = {}
        for path in Path(results).glob("*.sca"):
            for line in path.read_text().splitlines():
                if line.startswith("scalar "):
                    _, module, statistic, value = line.split(maxsplit=3)
                    if (module, statistic) in expected:
                        actual[module, statistic] = float(value)
        if actual != expected:
            raise SystemExit(f"{label} failed\nExpected {expected}\nObserved {actual}")
    print(f"PASS {label}", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=("release", "debug"), default="release")
    options = parser.parse_args()
    for case in CASES:
        check(options.mode, *case)
