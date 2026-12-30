# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise the native job matrix and each worker against committed Git trees."""
import hashlib
import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


class ShardTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.tests = self.root / "tests"
        runner = self.tests / "runner"
        runner.mkdir(parents=True)
        for script in ("check_selection.py", "check_shards.py"):
            shutil.copyfile(Path(__file__).with_name(script), runner / script)
        self.git("init", "-q")
        (self.tests / "integration-tests.txt").write_text("tests/C.test\n")
        for name in ("A space", "B", "C", "D", "E"):
            (self.tests / f"{name}.test").touch()
        self.commit()

    def git(self, *args):
        subprocess.check_call(["git", "-c", "user.name=Tester", "-c", "user.email=test@example.org",
                               *args], cwd=self.root)

    def commit(self):
        self.git("add", "-A")
        self.git("commit", "-qm", "snapshot")

    def invoke(self, *args, check=True):
        return subprocess.run([sys.executable, "tests/runner/check_shards.py", *args], cwd=self.root,
                              capture_output=True, check=check)

    def verify(self, expected, *args):
        plan = json.loads(self.invoke("--plan", *args).stdout)
        self.assertEqual([item["name"] for item in plan], list(expected))
        for item in plan:
            stream = expected[item["name"]]
            self.assertEqual(item["sha256"], hashlib.sha256(stream).hexdigest())
            result = self.invoke("--shard", item["name"], item["sha256"], *args)
            self.assertEqual(result.stdout, stream)

    def test_smoke_and_changed_subset(self):
        self.verify({"single": b"tests/C.test\0"})
        (self.tests / "A space.test").write_text("changed")
        self.commit()
        self.verify({"single": b"tests/A space.test\0tests/C.test\0"}, "--base", "HEAD^")

    def test_full_and_unavailable_base(self):
        expected = {"first": b"tests/A space.test\0tests/C.test\0tests/E.test\0",
                    "second": b"tests/B.test\0tests/D.test\0"}
        self.verify(expected, "--full")
        self.verify(expected, "--base", "unavailable")
        (self.tests / "E.test").unlink()
        self.commit()
        workflow = self.root / ".github/workflows/verification.yml"
        workflow.parent.mkdir(parents=True)
        workflow.touch()
        self.commit()
        self.verify({"first": b"tests/A space.test\0tests/C.test\0", "second": expected["second"]},
                    "--base", "HEAD^")

    def test_single_fixture_inventory(self):
        for path in self.tests.glob("*.test"):
            if path.name != "C.test":
                path.unlink()
        self.commit()
        self.verify({"single": b"tests/C.test\0"}, "--full")

    def test_worker_rejects_mismatch_before_output(self):
        first, second = json.loads(self.invoke("--plan", "--full").stdout)
        for name, checksum in (("absent", first["sha256"]), ("first", second["sha256"])):
            failed = self.invoke("--shard", name, checksum, "--full", check=False)
            self.assertNotEqual(failed.returncode, 0)
            self.assertEqual(failed.stdout, b"")
