#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Challenge release oracles using temporary faults at protocol boundaries."""
import os
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
IP = "module/LowpanIpv6Errors.test"
SIX = "unit/SixTischProfile.test"

# Insert a fault before the comparison. A compile error or an unrelated
# runtime error gives no evidence that the specified oracle works.
FAULTS = [
    ("duplicate UDP delivery", IP, "deliveries.push_back(position);",
     "deliveries.push_back(position); deliveries.push_back(position);", "deliveries =="),
    ("wrong quoted identifier", IP, "errors.push_back(bytes);",
     "if (position == 3) bytes.at(95) ^= 1; errors.push_back(bytes);", "Bytes(e.begin() + 48"),
    ("timeout one tick late", IP, "times.push_back(simTime());",
     "times.push_back(simTime() + SimTime::fromRaw(1));", "times[3] =="),
    ("malformed ICMP pointer", IP, "errors.push_back(bytes);",
     "bytes.at(47) ^= 1; errors.push_back(bytes);", "e[47] == pointers[i]"),
    ("missing reassembly callback", IP, "received.push_back(bytes);",
     "{ if (position != 2) received.push_back(bytes); }", "received == inputs"),
    ("unacknowledged cell allocation", SIX, "receiver.sent(true);\nCHECK_6P(negotiated(schedule) == 1);",
     "receiver.sent(false);\nCHECK_6P(negotiated(schedule) == 1);", "negotiated(schedule) == 1"),
    ("missing relocation commit", SIX, "receiver.sent(true);\nCHECK_6P(!schedule.select(slot",
     "/* still waiting for completion */\nCHECK_6P(!schedule.select(slot", "!schedule.select(slot"),
]


def run(path):
    result = subprocess.run([ROOT / "tests/run-test", path], cwd=ROOT, env=dict(os.environ, MODE="release"),
                            text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=300)
    return result.returncode, result.stdout


def evaluate():
    with tempfile.TemporaryDirectory() as work:
        sources = {}
        for name in sorted({fault[1] for fault in FAULTS}):
            path = ROOT / "tests" / name
            sources[name] = path.read_text()
            code, log = run(path)
            if code or "Aggregate result: PASS" not in log:
                raise RuntimeError(f"Original fixture failed: {path}\n{log}")
        for label, name, old, new, marker in FAULTS:
            source = sources[name]
            if source.count(old) != 1:
                yield label, "stale mutation"
                continue
            path = Path(work) / Path(name).name
            path.write_text(source.replace(old, new))
            code, log = run(path)
            if code == 0 and "Aggregate result: PASS" in log:
                yield label, "survived"
            elif code and "Aggregate result: FAIL" in log and any(
                    "<!> Error:" in line and marker in line and
                    ("Probe assertion failed" in line or "6TiSCH check failed" in line)
                    for line in log.splitlines()):
                yield label, "detected"
            else:
                print(log)
                yield label, "inconclusive"


if __name__ == "__main__":
    results = list(evaluate())
    report = "\n".join(f"- {label} — {status}" for label, status in results)
    print(report)
    if os.getenv("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a") as summary:
            print("### Release mutation controls\n", report, sep="\n", file=summary)
    if not results or any(status != "detected" for _, status in results):
        raise SystemExit("Investigate surviving, stale or inconclusive controls")
