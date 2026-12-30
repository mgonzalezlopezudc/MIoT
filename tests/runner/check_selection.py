#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""List the committed native fixtures to run in each CI build."""
import argparse
import csv
import io
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
REGISTER = "tests/quality/claims.csv"
MQTT_EXHAUSTION = "tests/protocol/mqtt/MqttIdentifierExhaustion.test"


def git(root, *args):
    return subprocess.check_output(["git", *args], cwd=root)


def claims(root, revision):
    data = git(root, "show", f"{revision}:{REGISTER}").decode()
    return {row["id"]: row for row in csv.DictReader(io.StringIO(data))}


def select(root, base, full):
    files = git(root, "ls-tree", "-r", "--name-only", "-z", "HEAD", "--", "tests").decode().split("\0")
    native = {path for path in files if path.endswith(".test")}
    if full:
        return native
    smoke = set(git(root, "show", "HEAD:tests/integration-tests.txt").decode().splitlines())
    if not smoke or not smoke <= native:
        raise ValueError("Invalid native smoke selection")
    if not base:
        return smoke
    try:
        # Keep both paths of a rename and include the PR's tested merge tree.
        changed = set(git(root, "diff", "--no-renames", "--name-only", "-z", base, "HEAD", "--",
                          "tests", "src", "bin", "Makefile", "setenv", ".nedfolders",
                          "examples", "showcases").decode().split("\0"))
        if REGISTER in changed:
            before, after = claims(root, base), claims(root, "HEAD")
            for key in before.keys() | after.keys():
                if before.get(key) != after.get(key):
                    changed.update(data[key]["file"] for data in (before, after) if key in data)
    except (subprocess.CalledProcessError, KeyError, UnicodeError, csv.Error):
        print("No comparable base inventory. Selecting all native fixtures.", file=sys.stderr)
        return native

    # Includes, NED imports and runtime paths can cross suite boundaries.
    # An entire run avoids relying on an incomplete static dependency graph.
    for path in changed:
        if path.startswith(("src/", "bin/")) or path in {"Makefile", "setenv", ".nedfolders"}:
            return native
        if path.startswith(("examples/", "showcases/")) and Path(path).suffix in {".ned", ".ini", ".xml"}:
            return native
        if path in {"tests/run-test", "tests/build-protocol-lib", "tests/runner/check_runs.py"}:
            return native
        if path.startswith(("tests/serializer/tools/", "tests/protocol/")) and path.endswith(".py"):
            return native
        if path.startswith("tests/") and Path(path).suffix in {
            ".h", ".hpp", ".cc", ".cpp", ".ned", ".ini", ".xml", ".patch", ".pcap", ".json"
        }:
            return native
    return smoke | (changed & native)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", help="previous push tip or pull request base")
    parser.add_argument("--full", action="store_true")
    args = parser.parse_args()
    selected = select(ROOT, args.base, args.full)
    if not selected:
        raise SystemExit("No native fixtures selected")
    # This fixture fills and retransmits all 65,535 identifiers. Queue it
    # early so the other workers can finish shorter tests alongside it.
    for path in sorted(selected, key=lambda path: (path != MQTT_EXHAUSTION, path)):
        sys.stdout.buffer.write(path.encode() + b"\0")
