#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Plan native CI jobs and verify each runner's NUL-separated fixture list."""
import argparse
import hashlib
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SELECTOR = "tests/runner/check_selection.py"
CI_INPUTS = (".github/workflows/verification.yml", SELECTOR, "tests/runner/check_shards.py")


def select(*args):
    data = subprocess.check_output([sys.executable, SELECTOR, *args], cwd=ROOT)
    paths = data.split(b"\0")
    if paths.pop() or not paths or b"" in paths or len(paths) != len(set(paths)):
        raise ValueError("Expected distinct nonempty fixture paths terminated by NUL")
    return paths


def queues(base, full):
    inventory = select("--full")
    # Exercise both workers on changes to the selection or CI machinery.
    # An unavailable comparison also retains the complete inventory.
    if not full and base:
        full = subprocess.run(["git", "diff", "--quiet", base, "HEAD", "--", *CI_INPUTS],
                              cwd=ROOT).returncode != 0
    selected = inventory if full else select("--base", base)
    if selected == inventory and len(selected) > 1:
        return {"first": selected[::2], "second": selected[1::2]}
    return {"single": selected}


def encode(paths):
    return b"\0".join(paths) + b"\0"


def digest(paths):
    return hashlib.sha256(encode(paths)).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", default="")
    parser.add_argument("--full", action="store_true")
    action = parser.add_mutually_exclusive_group(required=True)
    action.add_argument("--plan", action="store_true")
    action.add_argument("--shard", nargs=2, metavar=("NAME", "SHA256"))
    args = parser.parse_args()
    groups = queues(args.base, args.full)
    if args.plan:
        print(json.dumps([{"name": name, "sha256": digest(paths)} for name, paths in groups.items()]))
        return
    name, expected = args.shard
    if name not in groups or digest(groups[name]) != expected:
        raise SystemExit("Native fixture list disagrees with the review job")
    paths = groups[name]
    print(f"Native shard {name}: {len(paths)} fixtures, SHA256 {expected}", file=sys.stderr)
    sys.stdout.buffer.write(encode(paths))


if __name__ == "__main__":
    main()
