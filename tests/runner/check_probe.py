#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Require observable assertion side effects and a failing release probe."""
import os
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCE = """%description:
Release assertion control

%activity:
#ifndef NDEBUG
#error This control requires a release probe
#endif
int calls = 0;
ASSERT(++calls == 1);
ASSERT2(++calls == 2, "second evaluation");
if (calls != 2)
    throw omnetpp::cRuntimeError("Probe expressions did not each execute once");
std::cout << "probe executed" << std::endl;

%contains: stdout
probe executed
"""


def check():
    with tempfile.TemporaryDirectory() as work:
        fixture = Path(work) / "ProbeControl.test"
        for target in (1, 0):
            fixture.write_text(SOURCE.replace("++calls == 1", f"++calls == {target}"))
            result = subprocess.run([ROOT / "tests/run-test", fixture], cwd=ROOT, text=True,
                                    stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                    env=dict(os.environ, MODE="release"))
            if target == 1:
                ok = result.returncode == 0 and "Aggregate result: PASS" in result.stdout
            else:
                ok = (result.returncode != 0 and "Aggregate result: FAIL" in result.stdout
                      and "Probe assertion failed" in result.stdout and "++calls == 0" in result.stdout)
            if not ok:
                raise RuntimeError(result.stdout)
    print("Release probe evaluated both expressions and rejected the wrong assertion.")


if __name__ == "__main__":
    check()
