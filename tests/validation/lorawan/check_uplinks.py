#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare Class A frames with and without an RX1 downlink."""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
EXAMPLE = ROOT / "examples/lorawan"


def verify(log, case):
    # All three uplinks come from one ABP device. Inspect bytes as forwarded
    # by gateway A and independently require the server to accept each one.
    if log.count("Simulation time limit reached -- at t=23s,") != 1 or "<!> Error:" in log:
        raise ValueError("Missing or incomplete 23-second run")
    events = []
    for line in log.splitlines():
        if match := re.search(r"Forward id=0 .* wire=(\w+)$", line):
            frame = bytes.fromhex(match[1])
            if len(frame) != 25 or frame[:5] != bytes.fromhex("40ad1b0126"):
                raise ValueError("Unexpected uplink length, type or address")
            events.append(("up", frame[5], int.from_bytes(frame[6:8], "little")))
        elif match := re.search(r"Validated up=(\d+) attempt=1 copies=2 options= ack=([01])$", line):
            events.append(("accepted", int(match[1]), int(match[2])))
        elif match := re.search(r"Gateway TX id=\d+ .* wire=(\w+)$", line):
            frame = bytes.fromhex(match[1])
            if len(frame) < 12 or frame[1:5] != bytes.fromhex("ad1b0126"):
                raise ValueError("Unexpected downlink length or address")
            events.append(("down", frame[0]))
        elif match := re.search(r"Downlink counter=(\d+) RX(\d) ack=\d end=", line):
            events.append(("received", int(match[1]), int(match[2])))
        elif any(key in line for key in ("Forward id=0 ", "Validated up=", "Gateway TX id=", "Downlink counter=")):
            raise ValueError(f"Unrecognized frame event {line}")

    # TS001-1.0.4 §§4.3.1.1–2 and 4.3.1.5. ADR is enabled throughout.
    # FCtrl bit 6 requests a downlink and bit 5 acknowledges one.
    expected = []
    for i in range(3):
        flags = 0x80
        if case == "unanswered" and i >= 1:
            flags |= 0x40
        elif i == 1:
            flags |= {"confirmed": 0x20, "ordinary": 0, "adr": 0x40}[case]
        expected.extend([("up", flags, (65535 + i) % 65536),
                         ("accepted", 65535 + i, int(bool(flags & 0x20)))])
        if case != "unanswered" and i == (1 if case == "adr" else 0):
            expected.extend([("down", 0xa0 if case == "confirmed" else 0x60), ("received", 0, 1)])
    if events != expected:
        raise ValueError(f"{case} expected {expected}, observed {events}")


def run(mode, case, directory):
    directory.mkdir()
    args = [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", "omnetpp.ini", "-c", "General", "-r", "0",
            "--result-dir=" + str(directory), "--sim-time-limit=23s", "--*.device[0].sensor.count=3",
            "--*.device[0].mac.nextUp=65535", "--*.server.networkServer.nextUp=65535",
            "--*.device[0].mac.unanswered=" + ("63" if case in ("adr", "unanswered") else "0"),
            "--*.server.networkServer.replyCount=" + ("0" if case in ("adr", "unanswered") else "1"),
            "--*.server.networkServer.confirmed=" + ("true" if case == "confirmed" else "false")]
    if case == "unanswered":
        args.append("--*.returnDelay=2.2s")
    with (directory / "log").open("w") as stream:
        subprocess.run(args, cwd=EXAMPLE, stdout=stream, stderr=subprocess.STDOUT, check=True, timeout=180)
    log = (directory / "log").read_text()
    scalar, = directory.glob("*.sca")
    lines = scalar.read_text().splitlines()
    if not {"attr configname General", "attr runnumber 0", "attr seedset 0"}.issubset(lines):
        raise ValueError("Unexpected run identity")
    run_id, = [line[4:] for line in lines if line.startswith("run ")]
    if f"Assigned runID={run_id}\n" not in log:
        raise ValueError("Log and scalar run IDs differ")
    verify(log, case)
    print("PASS", mode, case)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["release", "debug"], default="debug")
    args = parser.parse_args()
    base = ROOT / "out" / "lorawan"
    base.mkdir(parents=True, exist_ok=True)
    results = Path(tempfile.mkdtemp(prefix="uplinks-", dir=base))
    print(results, flush=True)
    for case in ("confirmed", "ordinary", "adr", "unanswered"):
        run(args.mode, case, results / case)
