# SPDX-License-Identifier: LGPL-3.0-or-later
"""Fixed-run regressions for packet-level access and routing profiles."""
import argparse
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
UE = "PacketAccess.device[0].wlan[0].mac"
BASE = "PacketAccess.base[0]"
CASES = {
    ("access", "S1gRetry"): [
        (UE, "retries", 1), (UE, "acknowledged", 6),
        (BASE + ".wlan[0].mac", "duplicates", 1), (BASE + ".app[0]", "packetReceived:count", 6)],
    ("access", "NbHarq"): [
        (UE, "retries", 1), (UE, "acknowledged", 6), (UE, "grants", 7),
        (BASE + ".wlan[0].mac", "duplicates", 1), (BASE + ".app[0]", "packetReceived:count", 6)],
    ("access", "LteRadio"): [
        (UE, "grants", 6), (UE, "psmEntries", 1), (BASE + ".app[0]", "packetReceived:count", 6)],
    ("ble", "MeshRadio"): [
        ("BleMeshRadioNetwork.node[1].mesh", "delivered", 1),
        ("BleMeshRadioNetwork.node[2].mesh", "relayed", 1)],
    ("rpl", "MulticastTree"): [
        ("RplNetwork.node[0].app[0]", "packetSent:count", 36),
        ("RplNetwork.node[3].app[0]", "packetReceived:count", 36)],
    ("matter", "RoutedReparent"): [
        ("ThreadLine.node[0].app[2]", "commands", 1),
        ("ThreadLine.node[3].app[2]", "completed", 3),
        ("ThreadLine.node[3].app[2]", "retries", 1)],
}


def check(directory, config, mode, expectations, *overrides):
    with tempfile.TemporaryDirectory() as output:
        run = subprocess.run([ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", "omnetpp.ini",
                              "-c", config, "-r", "0", "--result-dir=" + output,
                              "--cmdenv-express-mode=true", *overrides], cwd=ROOT / "examples" / directory,
                             text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if run.returncode or "Simulation time limit reached" not in run.stdout:
            raise RuntimeError(f"{config} did not reach the time limit\n{run.stdout[-2000:]}")
        scalar, = Path(output).glob("*.sca")
        lines = scalar.read_text().splitlines()
        if f"attr configname {config}" not in lines or "attr runnumber 0" not in lines:
            raise ValueError(f"{config} run identity mismatch")
        for module, name, expected in expectations:
            key = f"scalar {module} {name} "
            values = [float(line[len(key):]) for line in lines if line.startswith(key)]
            if values != [expected]:
                raise ValueError(f"{config} {key}expected {expected}, found {values}")
        return run.stdout


def check_raw_ack_fit(mode):
    radio = r"PacketAccess\.device\[0\]\.wlan\[0\]\.radio"
    timestamp = r"(\d+(?:\.\d+)?)"
    for slot_us, distance, delivered in ((5180, 12, 0), (5288, 12, 0), (5300, 12, 1), (5288, 0, 1)):
        label = f"S1gRawGroup slot {slot_us} us at {distance} m"
        log = check("access", "S1gRawGroup", mode, [
            (UE, "associations", 1), (UE, "slotDeferrals", 1 - delivered),
            (UE, "acknowledged", delivered), (BASE + ".app[0]", "packetReceived:count", delivered),
            ("PacketAccess.device[0].app[0]", '"packets sent"', 1)],
            "--*.stations=1", f"--*.device[0].mobility.initialX={distance}m",
            "--*.device[0].app[0].stopTime=500ms", "--sim-time-limit=500ms",
            f"--**.wlan[0].mac.slotDuration={slot_us}us", "--cmdenv-express-mode=false",
            "--cmdenv-event-banners=false", "--cmdenv-log-prefix=%t %M: ")
        transmissions = re.findall(
            rf"(?m)^{timestamp} {radio}: Transmission started: .*Signal\)UdpBasicAppData-(\d+) ", log)
        acknowledgments = re.findall(
            rf"(?m)^{timestamp} {radio}: Reception ended: successfully for .*Signal\)DataAck ", log)
        if [sequence for _, sequence in transmissions] != ["0"] * delivered or len(acknowledgments) != delivered:
            raise ValueError(f"{label}: unexpected radio data {transmissions} or ACK {acknowledgments}")

        beacons = re.findall(
            rf"(?m)^{timestamp} {radio}: Reception ended: successfully for .*Signal\)S1gBeacon "
            rf".* startTime = {timestamp},", log)
        if len(beacons) != 5 or "Simulation time limit reached -- at t=0.5s" not in log:
            raise ValueError(f"{label}: expected five received beacons through 500 ms")
        if delivered:
            # The fifth beacon advertises offset 0. AID 65 uses slot 1 of 4,
            # with the first slot opening 20 ms after the received beacon starts.
            beacon_start = Decimal(beacons[-1][1])
            slot_length = Decimal(slot_us) / 1_000_000
            opens = beacon_start + Decimal("0.02") + slot_length
            closes = opens + slot_length
            data_start = Decimal(transmissions[0][0])
            ack_end = Decimal(acknowledgments[0])
            if not opens <= data_start < ack_end <= closes or (distance == 0 and ack_end != closes):
                raise ValueError(f"{label}: data at {data_start}, ACK at {ack_end}, slot {opens} to {closes}")
        print(label, "passed", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    mode = parser.parse_args().mode
    for (directory, config), expectations in CASES.items():
        check(directory, config, mode, expectations)
        print(config, "passed", flush=True)
    check_raw_ack_fit(mode)
