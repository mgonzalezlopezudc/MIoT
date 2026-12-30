# SPDX-License-Identifier: LGPL-3.0-or-later
"""Compare silent, mismatched and matching replies to an enhanced L2CAP reconfiguration."""

import argparse
from decimal import Decimal
import importlib.util
from pathlib import Path
import re
import tempfile

spec = importlib.util.spec_from_file_location("profiles", Path(__file__).with_name("check-profile-boundaries.py"))
profiles = importlib.util.module_from_spec(spec)
spec.loader.exec_module(profiles)


def check(mode, directory, name, reply_id):
    setup = bytes.fromhex("17011200800000054000010040004100420043004400")
    accept = bytes.fromhex("18011200000540000100000050005100520053005400")
    request = bytes.fromhex("19020e000005600050005100520053005400")
    # EnhancedTimeout disables the advertiser's enhanced signaling. Script
    # its LL fragments at connection time, including the L2CAP basic header.
    fragments = "2:16000500" + accept.hex()
    expected = [("advertiser", setup), ("scanner[0]", accept), ("advertiser", request)]
    if reply_id is not None:
        reply = bytes([0x1a, reply_id, 2, 0, 0, 0])
        fragments += " 2:06000500" + reply.hex()
        expected.append(("scanner[0]", reply))

    log, expect = profiles.run(mode, "ble", "EnhancedTimeout", directory / name,
                               f'--*.advertiser.host.fragments="{fragments}"')
    events = profiles.ble_signaling(log)
    if [(receiver, pdu) for _, receiver, pdu in events] != expected:
        raise ValueError(f"{name}: unexpected enhanced signaling {events}")
    times = [event[0] for event in events]
    # The local deadline is measured from setup acceptance at the scanner,
    # before the advertiser receives the subsequent reconfiguration request.
    deadline = times[1] + 1
    if not all(a < b for a, b in zip(times, times[1:])) or not times[-1] < deadline < 5:
        raise ValueError(f"{name}: unexpected timing {times}")
    if "Simulation time limit reached -- at t=5s," not in log:
        raise ValueError(f"{name}: did not reach 5 s")
    expiry = re.findall(
        rf"(?m)^{profiles.TIME} BleNetwork\.scanner\[0\]\.host: "
        r"Enhanced L2CAP (E?RTX) expired for identifier (\d+)$", log)
    success = reply_id == 2
    observed = [(Decimal(t), timer, identifier) for t, timer, identifier in expiry]
    if observed != ([] if success else [(deadline, "RTX", "2")]):
        raise ValueError(f"{name}: expected deadline {deadline}, got {observed}")
    expect("BleNetwork.scanner[0].host", enhancedOpened=5, enhancedTimeouts=int(not success),
           reconfigured=int(success), reconfigureFailed=0)
    print(f"{name}: setup accepted at {times[1]} s, request received at {times[2]} s, "
          + (f"reply matched at {times[3]} s" if success else f"RTX expired for identifier 2 at {deadline} s"))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], required=True)
    mode = parser.parse_args().mode
    with tempfile.TemporaryDirectory(prefix="ble-reconfiguration-") as directory:
        for name, reply_id in (("silent", None), ("wrong-id", 3), ("matching", 2)):
            check(mode, Path(directory), name, reply_id)
