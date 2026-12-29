#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Rebuild one faulty production source at a time in a private release tree."""

import hashlib
import os
import shutil
import subprocess
import tempfile
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parents[2]
IPV6 = "linklayer/lowpan/LowpanIpv6.cc"
ERRORS = "module/LowpanIpv6Errors.test"


class Fault(NamedTuple):
    name: str
    source: str
    original: str
    replacement: str
    fixture: str
    diagnostic: str


FAULTS = (
    Fault("late IPv6 expiry", IPV6, "simTime() + SimTime(60);",
          "simTime() + SimTime(60) + SimTime::fromRaw(1);", ERRORS, "times[3] =="),
    Fault("accept zero UDP checksum", IPV6, "if (next == IP_PROT_UDP && offset + B(8)",
          "if (false && next == IP_PROT_UDP && offset + B(8)", ERRORS, "deliveries =="),
    Fault("duplicate local UDP delivery", IPV6, "    Ipv6::localDeliverFinish(packet);",
          "    if (next == IP_PROT_UDP) Ipv6::localDeliverFinish(packet->dup());\n"
          "    Ipv6::localDeliverFinish(packet);", ERRORS, "deliveries =="),
    Fault("wrong ICMPv6 pointer", "linklayer/lowpan/LowpanIcmpv6.cc", "uint32_t selector = 6;",
          "uint32_t selector = 7;", ERRORS, "e[47] == pointers[i]"),
    Fault("wrong 6P conflict response", "linklayer/sixtisch/SixTop.cc",
          "!active.acknowledged ? 3 : 8", "!active.acknowledged ? 8 : 8",
          "unit/SixTischConcurrentRequest.test", "expected RC_RESET (3), got return code 8, SeqNum 0"),
    Fault("wrong MQTT 5 reason", "applications/mqtt/MqttPacketSerializer.cc",
          '0x81, "Malformed MQTT DISCONNECT flags"', '0x82, "Malformed MQTT DISCONNECT flags"',
          "protocol/mqtt/Mqtt5DisconnectFlags.test", "Unexpected stream at MqttTestNetwork.publisher.app[0], received 3 bytes, expected 3"),
    Fault("omit immediate ACK", "linklayer/ieee802154/Ieee802154StandardMac.cc",
          "bool acknowledge = frame->getAckRequest() &&", "bool acknowledge = false && frame->getAckRequest() &&",
          "protocol/ieee802154/Ieee802154ReceiveSecurity.test", "indication.ackSent == expected.ack"),
)


def stage(work):
    # tests/run-test locates the launcher, source headers and NED files
    # relative to itself. Do not copy any prebuilt library or object.
    for name in ("Makefile", "setenv", ".nedfolders"):
        shutil.copy2(ROOT / name, work / name)
    for name in ("bin", "src", "tests", "examples", "showcases", "images"):
        shutil.copytree(ROOT / name, work / name,
                        ignore=shutil.ignore_patterns(".miot-test.*", "results", "__pycache__", "*.so",
                                                      "*.o", "*_m.h", "*_m.cc", "Makefile"))


def execute(work, *command):
    result = subprocess.run(command, cwd=work, env=dict(os.environ, MODE="release"), timeout=1800,
                            text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    return result.returncode, result.stdout


def build(work):
    code, log = execute(work, "make", "-j" + os.environ.get("JOBS", "2"), "MODE=release")
    if code:
        raise RuntimeError(f"Release build failed\n{log[-4000:]}")
    return hashlib.sha256((work / "src/libMIoT.so").read_bytes()).hexdigest()


def run(work, fixture):
    return execute(work, "tests/run-test", "tests/" + fixture)


def passed(code, log):
    return code == 0 and log.count("Aggregate result: PASS") == 1


def evaluate(work):
    stage(work)
    original_library = build(work)
    for fixture in sorted({fault.fixture for fault in FAULTS}):
        code, log = run(work, fixture)
        if not passed(code, log):
            raise RuntimeError(f"Original {fixture} failed\n{log[-3000:]}")
    for fault in FAULTS:
        path = work / "src/miot" / fault.source
        source = path.read_text()
        if source.count(fault.original) != 1:
            yield fault.name, "stale"
            continue
        try:
            path.write_text(source.replace(fault.original, fault.replacement))
            if build(work) == original_library:
                yield fault.name, "unchanged library"
                continue
            code, log = run(work, fault.fixture)
            if passed(code, log):
                yield fault.name, "survived"
            elif code and "Aggregate result: FAIL" in log and any(
                "<!> Error:" in line and fault.diagnostic in line for line in log.splitlines()
            ):
                yield fault.name, "detected"
            else:
                print(log[-3000:])
                yield fault.name, "inconclusive"
        finally:
            # The next incremental build must also recompile this restored file.
            path.write_text(source)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(prefix="miot-mutations-") as directory:
        results = []
        for label, status in evaluate(Path(directory)):
            results.append(status)
            line = f"- {label} — {status}"
            print(line, flush=True)
            if os.getenv("GITHUB_STEP_SUMMARY"):
                with open(os.environ["GITHUB_STEP_SUMMARY"], "a") as summary:
                    print(line, file=summary)
        if not results or any(status != "detected" for status in results):
            raise SystemExit("Investigate surviving, stale or inconclusive production mutations")
