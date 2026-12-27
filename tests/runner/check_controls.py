#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Challenge application checks with corrupted copies of successful measurements."""
import argparse
import importlib.util
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GALLERY = ROOT / "showcases/applications"


def load(path):
    spec = importlib.util.spec_from_file_location(path.stem, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def reject(label, check):
    try:
        check()
    except (ValueError, AssertionError):
        print(f"Detected {label}")
        return
    raise RuntimeError(f"Undetected negative control for {label}")


def check_gallery(output):
    driver = load(GALLERY / "run.py")
    for scene in ("fire", "port", "drone", "firmware", "greenhouse"):
        scenario = load(GALLERY / scene / "scenario.py")
        runs = [driver.Run(output / scene / config, config) for config in scenario.CONFIGS]
        scenario.analyze(runs)
        run = runs[1]
        if scene == "fire":
            with tempfile.TemporaryDirectory() as directory:
                bad = Path(directory) / "changed.elog"
                bad.write_text(run.elog.read_text().replace("alarm-11-0", "alarm-12-0"))
                run.elog = bad
                reject("alarm outside the sensor set", lambda: scenario.analyze(runs))
        elif scene == "port":
            readings = run.vector("subscriber.app[0]", "deliveredBytes")
            readings[1] = (5.0, readings[1][1])
            reject("spike received during disconnection", lambda: scenario.analyze(runs))
        else:
            module = {"drone": "drone.app[2]", "firmware": "node[0].app[0].coap",
                      "greenhouse": "client.app[0]"}[scene]
            values = run.vector(module, "deliveredOctet")
            if scene == "firmware":
                # Substitute the first 256 bytes for the second half.
                for i in range(1, 257):
                    values[i + 256] = values[i]
            else:
                # Duplicate the first two-byte reading at the second reading's time.
                for i in (1, 2):
                    values[i + 3] = (values[i + 3][0], values[i][1])
            reject(f"repeated {scene} data", lambda: scenario.analyze(runs))


def check_dtls(output):
    verify = load(ROOT / "examples/dtls/verify.py")
    for config in ("Reconnect", "Migration"):
        text = (output / config / "simulation.log").read_text()
        verify.check_callbacks(config, text)
        bad = text.replace(".server.app[0].dtls ", ".client.app[0].dtls ")
        reject(f"{config} callbacks on one endpoint", lambda: verify.check_callbacks(config, bad))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("gallery", type=Path)
    parser.add_argument("dtls", type=Path)
    args = parser.parse_args()
    if not __debug__:
        parser.error("Use Python without -O")
    check_gallery(args.gallery)
    check_dtls(args.dtls)
