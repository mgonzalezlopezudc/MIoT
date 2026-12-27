# SPDX-License-Identifier: LGPL-3.0-or-later
"""Transcript controls for the native test runner."""

import runpy
import tempfile
import unittest
from pathlib import Path

check = runpy.run_path(str(Path(__file__).with_name("check_runs.py")))["check"]
START = "Preparing for running configuration General, run #{}...\n"
PASS = "PROTOCOLTEST sample: PASS\n"
RANGE = "%extraargs: -r 0..1\n"


class RunChecks(unittest.TestCase):
    def replay(self, source, output, errors="", name="Sample.test"):
        with tempfile.TemporaryDirectory() as work:
            fixture = Path(work) / name
            stdout = Path(work) / "test.out"
            stderr = Path(work) / "test.err"
            fixture.write_text(source)
            stdout.write_text(output)
            stderr.write_text(errors)
            check(fixture, stdout, stderr)

    def test_protocol(self):
        source = "%contains: stdout\n" + PASS
        first = START.format(0) + PASS
        second = START.format(1) + PASS
        self.replay(source, first)
        self.replay(RANGE + source, first + second)
        for transcript in (
            first,
            first + first,
            second + first,
            first + START.format(2) + PASS,
            first + second + START.format(2) + PASS,
            first + PASS + START.format(1),
            PASS + first + second,
            first + second + PASS,
            first + second + "PROTOCOLTEST sample: FAIL\n",
            first + second.replace("sample", "unrelated"),
        ):
            with self.subTest(transcript=transcript), self.assertRaises(ValueError):
                self.replay(RANGE + source, transcript)

    def test_ordered_probe_markers(self):
        source = RANGE + "%contains: stdout\nsmall\n\n%contains: stdout\nlarge\n"
        self.replay(source, START.format(0) + "small\n" + START.format(1) + "large\n")
        with self.assertRaises(ValueError):
            self.replay(
                source, START.format(0) + "large\n" + START.format(1) + "small\n"
            )

    def test_shared_markers(self):
        source = RANGE + "%contains: stdout\ndone\n"
        one = START.format(0) + "done\n" + START.format(1) + "done\n"
        two = one.replace("done\n", "done\ndone\n")
        native = "Ieee802154NativeGate_1.test"
        self.replay(source, two, name=native)
        with self.assertRaises(ValueError):
            self.replay(source, one, name=native)
        route = "LowpanQueuedRouteOver.test"
        source += "\n%contains: stdout\nPOSTROUTING -> QUEUE\n"
        trace = "PROBE POSTROUTING -> QUEUE, packet 1\n"
        self.replay(source, one.replace("done", trace + "done"), name=route)
        for missing in (0, 1):
            transcript = trace + "".join(START.format(i) + ("" if i == missing else trace * 2)
                                         + "done\n" for i in (0, 1))
            with self.assertRaisesRegex(ValueError, f"run #{missing} has no post-routing"):
                self.replay(source, transcript, name=route)

    def test_negative_batch(self):
        source = RANGE + "%exitcode: 1\n%contains: stderr\ninvalid configuration\n"
        both = START.format(0) + START.format(1)
        error = "<!> Error: invalid configuration in module x\n"
        self.replay(source, both, error * 2)
        for output, errors in (
            (START.format(0), error),
            (START.format(0), error * 2),
            (both, error),
            (both, error * 3),
            (both, error + "<!> Error: unrelated\n"),
        ):
            with self.subTest(errors=errors), self.assertRaises(ValueError):
                self.replay(source, output, errors)
