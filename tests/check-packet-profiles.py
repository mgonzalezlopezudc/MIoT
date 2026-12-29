# SPDX-License-Identifier: LGPL-3.0-or-later
"""Fixed-run scalar regressions for packet-level access and routing profiles."""
import argparse
from pathlib import Path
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


def check(directory, config, mode, expectations):
    with tempfile.TemporaryDirectory() as output:
        run = subprocess.run([ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", "omnetpp.ini",
                              "-c", config, "-r", "0", "--result-dir=" + output,
                              "--cmdenv-express-mode=true"], cwd=ROOT / "examples" / directory,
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
        print(config, "passed", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    mode = parser.parse_args().mode
    for (directory, config), expectations in CASES.items():
        check(directory, config, mode, expectations)
