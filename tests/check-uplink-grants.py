# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare packet delivery and resource accounting on either side of a grant boundary."""
import argparse
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def check(mode, config, assigned, used, delivered):
    with tempfile.TemporaryDirectory() as output:
        result = subprocess.run(
            [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-c", config, "-r", "0",
             "--result-dir=" + output], cwd=ROOT / "examples/access",
            text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if result.returncode or "Simulation time limit reached" not in result.stdout:
            raise RuntimeError(f"{config} failed\n{result.stdout[-1800:]}")
        scalar, = Path(output).glob("*.sca")
        rows = scalar.read_text().splitlines()
        if not {f"attr configname {config}", "attr runnumber 0"} <= set(rows):
            raise ValueError(f"{config} result identity mismatch")

    def expect(module, metric, value):
        prefix = f"scalar PacketAccess.{module} {metric} "
        values = [float(row[len(prefix):]) for row in rows if row.startswith(prefix)]
        if values != [value]:
            raise ValueError(f"{config} {prefix}expected {value}, got {values}")

    expect("device[0].app[0]", "packetSent:count", 6)
    expect("base[0].app[0]", "packetReceived:count", delivered)
    for metric, value in {"grants": 6, "assignedResourceBlockMs": assigned, "resourceBlockMs": used,
                          "acknowledged": delivered, "slotDeferrals": 6 - delivered,
                          "retryDrops": 6 - delivered, "incompatibleGrants": 0}.items():
        expect("device[0].wlan[0].mac", metric, value)
    print(config, "passed", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    mode = parser.parse_args().mode
    check(mode, "NbExactUplink", 84, 84, 6)
    check(mode, "NbOneShort", 78, 0, 0)
    check(mode, "LteExactUplink", 72, 72, 6)
    check(mode, "LteOneShort", 36, 0, 0)
