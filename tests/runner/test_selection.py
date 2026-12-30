# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise native CI selection with real Git trees and no simulator."""
import runpy
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SELECTOR = Path(__file__).with_name("check_selection.py")
select = runpy.run_path(str(SELECTOR))["select"]


class SelectionTest(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.git("init", "-q")
        self.tests = self.root / "tests"
        (self.tests / "quality").mkdir(parents=True)
        for name in ("Smoke", "Changed", "Removed", "Previous", "Claim", "Untouched"):
            (self.tests / f"{name}.test").write_text("before")
        (self.tests / "integration-tests.txt").write_text("tests/Smoke.test\n")
        self.register = self.tests / "quality/claims.csv"
        self.register.write_text("id,file,claim\nx,tests/Claim.test,before\n")
        self.commit()

    def git(self, *args):
        subprocess.run(["git", "-c", "user.name=Tester", "-c", "user.email=test@example.org",
                        *args], cwd=self.root, check=True)

    def commit(self):
        self.git("add", "-A")
        self.git("commit", "-qm", "snapshot")

    def test_committed_sources_and_claims(self):
        (self.tests / "Added.test").touch()
        (self.tests / "Changed.test").write_text("after")
        (self.tests / "Previous.test").rename(self.tests / "New name.test")
        (self.tests / "Removed.test").unlink()
        self.register.write_text("id,file,claim\nx,tests/Claim.test,after\n")
        self.commit()
        (self.tests / "Untouched.test").write_text("uncommitted")
        self.assertEqual(select(self.root, None, False), {"tests/Smoke.test"})
        self.assertEqual(select(self.root, "HEAD^", False),
                         {f"tests/{name}.test" for name in ("Smoke", "Added", "Changed", "New name", "Claim")})

    def test_queue_order(self):
        script = self.tests / "runner/check_selection.py"
        script.parent.mkdir()
        shutil.copyfile(SELECTOR, script)
        slow = "tests/protocol/mqtt/MqttIdentifierExhaustion.test"
        (self.root / slow).parent.mkdir(parents=True)
        (self.root / slow).touch()
        (self.tests / "MqttIdentifierExhaustion.test").touch()
        (self.tests / "A new case.test").touch()
        self.commit()

        def output(*args):
            return subprocess.check_output([sys.executable, script, *args], cwd=self.root)

        self.assertEqual(output(), b"tests/Smoke.test\0")
        self.assertEqual(output("--base", "HEAD^"),
                         b"tests/protocol/mqtt/MqttIdentifierExhaustion.test\0"
                         b"tests/A new case.test\0tests/MqttIdentifierExhaustion.test\0tests/Smoke.test\0")
        rest = sorted(f"tests/{path.name}" for path in self.tests.glob("*.test"))
        self.assertEqual(output("--full"), b"".join(path.encode() + b"\0" for path in [slow, *rest]))

    def test_production_and_runtime_inputs(self):
        all_files = {f"tests/{path.name}" for path in self.tests.glob("*.test")}
        for name in ("src/miot/model.cc", "bin/miot", "Makefile", "setenv", ".nedfolders",
                     "examples/topology.ned", "showcases/run.ini", "examples/resources.xml"):
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            with self.subTest(name=name):
                path.touch()
                self.commit()
                self.assertEqual(select(self.root, "HEAD^", False), all_files)
                path.unlink()
                self.commit()
                self.assertEqual(select(self.root, "HEAD^", False), all_files)
        (self.root / "examples/README.md").touch()
        self.commit()
        self.assertEqual(select(self.root, "HEAD^", False), {"tests/Smoke.test"})

    def test_shared_inputs_and_full_selection(self):
        all_files = {f"tests/{path.name}" for path in self.tests.glob("*.test")}
        self.assertEqual(select(self.root, None, True), all_files)
        for path in ("helper.h", "peer.cc", "Network.ned", "run-test", "profile.ini",
                     "data.pcap", "exchanges.json", "serializer/tools/generate.py"):
            (self.tests / path).parent.mkdir(parents=True, exist_ok=True)
            with self.subTest(path=path):
                (self.tests / path).touch()
                self.commit()
                self.assertEqual(select(self.root, "HEAD^", False), all_files)
                (self.tests / path).unlink()
                self.commit()
                self.assertEqual(select(self.root, "HEAD^", False), all_files)
