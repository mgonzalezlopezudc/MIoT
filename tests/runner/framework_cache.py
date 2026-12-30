# SPDX-License-Identifier: LGPL-3.0-or-later
"""Identify a compatible CI framework archive and report which inputs vary."""
import hashlib
import os
import subprocess
from pathlib import Path

# At a699c471 the v1 key included the checksum line for the entire workflow.
# Preserve those exact keys only for its original four commands. Never update
# this pair when editing the recipe. A new recipe gets its own v2 key.
ORIGINAL_RECIPE = "9fb2bb5da6441e4755f4e4e6a498e7991cd7d93f4b6a8755b25929e82c85bb28"
ORIGINAL_WORKFLOW = "91ec988ab75c22ee9ba2ba6a1a872a6ffea8ea30bb728f8d51211a8b3b5cabcb"
COMMANDS = ("INSTALL_DEPS", "BUILD_FRAMEWORKS", "PACK_FRAMEWORKS", "UNPACK_FRAMEWORKS")
BUILD_FLAGS = ("CC", "CXX", "CFLAGS", "CPPFLAGS", "CXXFLAGS", "LDFLAGS", "MAKEFLAGS")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def inputs():
    env = os.environ
    # The configured trees refer to absolute paths under the runner workspace.
    for name in ("omnetpp", "inet"):
        if env[name.upper() + "_ROOT"] != str(Path(env["GITHUB_WORKSPACE"]) / name):
            raise ValueError(f"Unexpected {name} checkout path")

    def read(*args):
        return subprocess.check_output(args)

    runner = ("GITHUB_WORKSPACE", "ImageOS", "ImageVersion", "RUNNER_ARCH", "MODE")
    packages = read("dpkg-query", "-W", r"-f=${binary:Package}=${Version}\n")
    return {
        "runner": b"".join(env[name].encode() + b"\n" for name in runner),
        "sources": b"".join(read("git", "-C", env[name], "rev-parse", "HEAD")
                            for name in ("OMNETPP_ROOT", "INET_ROOT")),
        "recipe": b"\0".join(env[name].encode() for name in COMMANDS),
        "flags": b"\0".join(f"{name}={env[name]}".encode() for name in BUILD_FLAGS if name in env),
        "toolchain": read("clang++", "--version") + read("ld.lld", "--version"),
        "packages": b"".join(sorted(packages.splitlines(keepends=True))),
    }


def cache_key(parts):
    if digest(parts["recipe"]) == ORIGINAL_RECIPE and not parts["flags"]:
        checksum = f"{ORIGINAL_WORKFLOW}  miot/.github/workflows/verification.yml\n".encode()
        data = parts["runner"] + parts["sources"] + checksum + parts["toolchain"] + parts["packages"]
        return "framework-v1-" + digest(data)
    manifest = "".join(f"{name}={digest(data)}\n" for name, data in parts.items())
    return "framework-v2-" + digest(manifest.encode())


if __name__ == "__main__":
    parts = inputs()
    for name, data in parts.items():
        print(f"Framework input {name}: {digest(data)}")
    with open(os.environ["GITHUB_OUTPUT"], "a") as output:
        print(f"key={cache_key(parts)}", file=output)
