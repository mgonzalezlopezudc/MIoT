# SPDX-License-Identifier: LGPL-3.0-or-later
"""Endpoint observations in the field-study configurations."""
import argparse
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def run(mode, directory, config, ini="omnetpp.ini", number=0):
    with tempfile.TemporaryDirectory() as output:
        result = subprocess.run([ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", ini,
                                 "-c", config, "-r", str(number), "--result-dir=" + output,
                                 "--cmdenv-express-mode=false", "--cmdenv-event-banners=false"],
                                cwd=ROOT / "examples" / directory, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log = result.stdout
        if result.returncode or "Simulation time limit reached" not in log:
            raise RuntimeError(f"{config} #{number} failed\n{log[-2000:]}")
        scalar, = Path(output).glob("*.sca")
        rows = scalar.read_text().splitlines()
        identity = {f"attr configname {config}", f"attr runnumber {number}"}
        if directory == "thread":
            identity.add("attr iterationvars $raw=" + ("true" if number else "false"))
        if not identity.issubset(rows):
            raise ValueError(f"{config} #{number} result identity mismatch")

    def expect(module, **metrics):
        for metric, expected in metrics.items():
            prefix = f"scalar {module} {metric} "
            values = [float(row[len(prefix):]) for row in rows if row.startswith(prefix)]
            if values != [expected]:
                raise ValueError(f"{config} #{number} {prefix}expected {expected}, found {values}")

    print(config, number, flush=True)
    return expect, log


def check(mode):
    for number in [0, 1]:
        expect, _ = run(mode, "thread", "AutoRole", "routing.ini", number)
        expect("ThreadLine.node[0].app[0]", roleChanges=2, attached=1)
        for config, discoveries, completed, retries in [
                ("BorderMatter", 1, 3, 0), ("BorderMatterExpired", 0, 0, 0),
                ("BorderMatterRetry", 1, 2, 1)]:
            expect, log = run(mode, "thread", config, "border.ini", number)
            expect("ThreadBorder.node[1].app[2]", registrations=1, answers=discoveries)
            expect("ThreadBorder.backbone.app[0]", discoveries=discoveries)
            expect("ThreadBorder.backbone.app[1]", completed=completed, retries=retries, timeouts=0)
            expect("ThreadBorder.node[0].app[3]", commands=discoveries, finalOn=discoveries, duplicates=retries)
            if log.count("Matter controller discovered fd12:3456:789a:1::1") != discoveries:
                raise ValueError(f"{config} #{number} unexpected controller discovery count")

    expect, _ = run(mode, "ble", "InetIpv6")
    expect("BleIpv6Network.node[0].app[0]", **{"pingTxSeq:count": 5, "pingRxSeq:count": 5})
    for i in [0, 1]:
        expect(f"BleIpv6Network.node[{i}].ble.adapter", iphcSent=9, iphcReceived=9, iphcRejected=0)

    for config, delivered, retries in [
            ("MeshRadioSegments", 1, 0), ("MeshRadioRecovery", 1, 1), ("MeshRadioIncomplete", 0, 0)]:
        expect, log = run(mode, "ble", config)
        expect("BleMeshRadioNetwork.node[0].mesh", segmentRetries=retries, segmentConfirmations=delivered)
        expect("BleMeshRadioNetwork.node[1].mesh", delivered=delivered, incompleteExpired=1-delivered)
        payload = bytes(range(32)).hex()
        lines = [line.split("Mesh deliver-segmented ", 1)[1] for line in log.splitlines()
                 if "Mesh deliver-segmented " in line]
        if lines != [f"src=1 payload={payload}"] * delivered:
            raise ValueError(f"{config} unexpected segmented delivery {lines}")

    for config, transfers, second in [("MovingLte", 1, 2), ("MovingNoTransfer", 0, 0)]:
        expect, _ = run(mode, "access", config)
        expect("MobileAccess.device[0].wlan[0].mac", cellChanges=transfers)
        expect("MobileAccess.base[0].wlan[0].mac", uniqueDeliveries=6-second)
        expect("MobileAccess.base[1].wlan[0].mac", uniqueDeliveries=second)
        expect("MobileAccess.sink.app[0]", **{"packetReceived:count": 6})

    for config, responses in [("ProxyDownload", 1), ("ProxyUpload", 1), ("ProxyObserve", 1), ("Revalidate", 2)]:
        expect, log = run(mode, "coap", config)
        client = "CoapNetwork.client.app[0]"
        expect(client, **{"requestCompleted:count": responses, "requestFailed:count": 0})
        if config == "ProxyObserve":
            expect(client, **{"notificationReceived:count": 2})
        if config == "Revalidate" and log.count("Proxy revalidated cached representation") != 1:
            raise ValueError("Expected one proxy revalidation log entry")
    expect, _ = run(mode, "coap", "GroupPut")
    expect("CoapNetwork.client.app[0]", **{"groupResponse:count": 2})


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    check(parser.parse_args().mode)
