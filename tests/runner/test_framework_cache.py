# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exercise the hosted cache-key CLI with fixed runner and package records."""
import hashlib
import io
import os
import runpy
import subprocess
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path
from unittest.mock import patch

SCRIPT = Path(__file__).with_name("framework_cache.py")

# Fixed v1 inputs from a699c471, independent of the current CI recipe.
ENV = {
    "GITHUB_WORKSPACE": "/work", "OMNETPP_ROOT": "/work/omnetpp", "INET_ROOT": "/work/inet",
    "ImageOS": "ubuntu24", "ImageVersion": "1", "RUNNER_ARCH": "X64", "MODE": "debug",
    "INSTALL_DEPS": 'COVERAGE=false HIT=false SNAPSHOT="$RUNNER_TEMP/apt" inet/_scripts/github/install-packages.sh install\n'
                    'sudo apt-get install -y --no-install-recommends patch ripgrep\n',
    "BUILD_FRAMEWORKS": 'source "$INET_ROOT/_scripts/github/build-omnetpp.sh"\ncd "$INET_ROOT"\n'
                        'source ./setenv -q\nopp_featuretool enable -f VisualizationOsg\nmake -j"$(nproc)" MODE="$MODE"\n',
    "PACK_FRAMEWORKS": 'tar --exclude=.git --exclude=inet/out --exclude=omnetpp/out -cf "$RUNNER_TEMP/frameworks.tar" omnetpp inet',
    "UNPACK_FRAMEWORKS": 'tar -xf "$RUNNER_TEMP/frameworks.tar"',
}
TOOLS = {
    ("git", "-C", "/work/omnetpp", "rev-parse", "HEAD"): b"omnet-sha\n",
    ("git", "-C", "/work/inet", "rev-parse", "HEAD"): b"inet-sha\n",
    ("clang++", "--version"): b"clang\n",
    ("ld.lld", "--version"): b"lld\n",
    ("dpkg-query", "-W", r"-f=${binary:Package}=${Version}\n"): b"z=1\na=2\n",
}


class FrameworkCacheTest(unittest.TestCase):
    def key(self, tools=TOOLS, **changes):
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "output"
            env = dict(ENV, GITHUB_OUTPUT=str(output), **changes)
            with patch.dict(os.environ, env, clear=True), redirect_stdout(io.StringIO()), \
                    patch.object(subprocess, "check_output", side_effect=lambda args: tools[args]):
                runpy.run_path(str(SCRIPT), run_name="__main__")
            lines = output.read_text().splitlines()
            self.assertEqual(len(lines), 1)
            line = lines[0]
            self.assertRegex(line, r"^key=framework-v[12]-[0-9a-f]{64}$")
            return line

    def test_exact_v1_record(self):
        record = (b"/work\nubuntu24\n1\nX64\ndebug\nomnet-sha\ninet-sha\n"
                  b"91ec988ab75c22ee9ba2ba6a1a872a6ffea8ea30bb728f8d51211a8b3b5cabcb  "
                  b"miot/.github/workflows/verification.yml\nclang\nlld\na=2\nz=1\n")
        expected = "key=framework-v1-" + hashlib.sha256(record).hexdigest()
        self.assertEqual(self.key(), expected)
        self.assertEqual(self.key(GITHUB_SHA="other"), expected)
        self.assertEqual(self.key(GITHUB_RUN_ID="42"), expected)
        packages = next(args for args in TOOLS if args[0] == "dpkg-query")
        self.assertEqual(self.key({**TOOLS, packages: b"a=2\nz=1\n"}), expected)

    def test_recipe_and_flags(self):
        for name in ("INSTALL_DEPS", "BUILD_FRAMEWORKS", "PACK_FRAMEWORKS", "UNPACK_FRAMEWORKS",
                     "CC", "CXX", "CFLAGS", "CPPFLAGS", "CXXFLAGS", "LDFLAGS", "MAKEFLAGS"):
            with self.subTest(name=name):
                first = self.key(**{name: ENV.get(name, "") + " first"})
                second = self.key(**{name: ENV.get(name, "") + " second"})
                self.assertTrue(first.startswith("key=framework-v2-"))
                self.assertTrue(second.startswith("key=framework-v2-"))
                self.assertNotEqual(first, second)
        self.assertTrue(self.key(CXXFLAGS="").startswith("key=framework-v2-"))

    def test_environment_and_tools(self):
        for recipe in ({}, {"BUILD_FRAMEWORKS": "new build"}):
            key = self.key(**recipe)
            for name in ("ImageOS", "ImageVersion", "RUNNER_ARCH", "MODE"):
                with self.subTest(recipe=recipe, name=name):
                    self.assertNotEqual(key, self.key(**recipe, **{name: "different"}))
            for args, record in TOOLS.items():
                with self.subTest(recipe=recipe, args=args):
                    changed = {**TOOLS, args: record.replace(b"1", b"2") if args[0] == "dpkg-query" else b"other\n"}
                    self.assertNotEqual(key, self.key(changed, **recipe))

    def test_unexpected_checkout(self):
        with self.assertRaisesRegex(ValueError, "Unexpected inet checkout path"):
            self.key(INET_ROOT="/other/inet")
