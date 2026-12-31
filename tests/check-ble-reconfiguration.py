# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check enhanced L2CAP request timers and the channels affected by reconfiguration."""

import argparse
from decimal import Decimal
import importlib.util
from pathlib import Path
import re
import tempfile

spec = importlib.util.spec_from_file_location("profiles", Path(__file__).with_name("check-profile-boundaries.py"))
profiles = importlib.util.module_from_spec(spec)
spec.loader.exec_module(profiles)


SETUP = bytes.fromhex("17011200800000054000010040004100420043004400")
ACCEPT = bytes.fromhex("18011200000540000100000050005100520053005400")
RECONFIGURE = bytes.fromhex("19020e000005600040004100420043004400")
LONG_INTERVAL = ("--*.scanner[0].controller.intervalUnits=600",
                 "--*.scanner[0].controller.timeoutUnits=500")


def check_expiry(log, expected):
    observed = re.findall(
        rf"(?m)^{profiles.TIME} BleNetwork\.scanner\[0\]\.host: "
        r"Enhanced L2CAP (E?RTX) expired for identifier (\d+)$", log)
    observed = [(Decimal(t), timer, identifier) for t, timer, identifier in observed]
    profiles.require(observed == expected, (observed, expected))
    profiles.require("Simulation time limit reached -- at t=5s," in log, "did not reach 5 s")


def check_reconfiguration(mode, directory, name, reply_ids, *overrides):
    # EnhancedTimeout disables the advertiser's enhanced signaling. Script
    # its LL fragments at connection time, including the L2CAP basic header.
    fragments = "2:16000500" + ACCEPT.hex()
    expected = [("advertiser", SETUP), ("scanner[0]", ACCEPT), ("advertiser", RECONFIGURE)]
    for reply_id in reply_ids:
        reply = bytes([0x1a, reply_id, 2, 0, 0, 0])
        fragments += " 2:06000500" + reply.hex()
        expected.append(("scanner[0]", reply))

    log, expect = profiles.run(mode, "ble", "EnhancedTimeout", directory / name, *overrides,
                               f'--*.advertiser.host.fragments="{fragments}"')
    events = profiles.ble_signaling(log)
    if [(receiver, pdu) for _, receiver, pdu in events] != expected:
        raise ValueError(f"{name}: unexpected enhanced signaling {events}")
    times = [event[0] for event in events]
    deadline = profiles.ble_transmission_start(times[2], RECONFIGURE) + 1
    if not all(a < b for a, b in zip(times, times[1:])) or not times[-1] < deadline < 5:
        raise ValueError(f"{name}: unexpected timing {times}")
    if name == "delayed-matching" and not times[1] + 1 < times[-1]:
        raise ValueError(f"{name}: matching reply did not cross the previous deadline {times}")
    success = 2 in reply_ids
    check_expiry(log, [] if success else [(deadline, "RTX", "2")])
    expect("BleNetwork.scanner[0].host", enhancedOpened=5, enhancedTimeouts=int(not success),
           reconfigured=int(success), reconfigureFailed=0)
    print(f"{name}: setup accepted at {times[1]} s, request received at {times[2]} s, "
          + (f"reply matched at {times[-1]} s" if success else f"RTX expired for identifier 2 at {deadline} s"))


def check_deferred_setup(mode, directory):
    log, expect = profiles.run(
        mode, "ble", "EnhancedTimeout", directory / "deferred-setup", *LONG_INTERVAL,
        "--*.scanner[0].controller.queueCapacity=1",
        '--*.scanner[0].host.fragments="2:010004001e 2:010004001e"',
        f'--*.advertiser.host.fragments="2:16000500{ACCEPT.hex()}"')
    events = profiles.ble_signaling(log)
    profiles.require([(receiver, pdu) for _, receiver, pdu in events] ==
                     [("scanner[0]", ACCEPT), ("advertiser", SETUP)], events)
    premature, received = (event[0] for event in events)
    connected, = re.findall(rf"(?m)^{profiles.TIME} BleNetwork\.scanner\[0\]\.controller: BLE established ", log)
    sent = profiles.ble_transmission_start(received, SETUP)
    profiles.require(premature < Decimal(connected) + 1 < sent, (premature, connected, sent))
    check_expiry(log, [(sent + 1, "RTX", "1")])
    expect("BleNetwork.scanner[0].host", admissionDeferrals=3, enhancedTimeouts=1, enhancedOpened=0)
    print(f"deferred-setup: premature reply at {premature} s, first request transmission at {sent} s, RTX at {sent + 1} s")


def check_setup_retry(mode, directory):
    log, expect = profiles.run(
        mode, "ble", "EnhancedTimeout", directory / "setup-link-retry", *LONG_INTERVAL,
        "--*.advertiser.controller.fullEvent=1")
    events = profiles.ble_signaling(log)
    profiles.require([(receiver, pdu) for _, receiver, pdu in events] == [("advertiser", SETUP)] * 2, events)
    first, retry = (profiles.ble_transmission_start(time, command) for time, _, command in events)
    profiles.require(first < retry < first + 1, (first, retry))
    profiles.require("BleNetwork.advertiser.controller: BLE full event=1" in log, "missing first frame rejection")
    check_expiry(log, [(first + 1, "RTX", "1")])
    expect("BleNetwork.scanner[0].host", enhancedTimeouts=1, enhancedOpened=0)
    print(f"setup-link-retry: first transmission at {first} s, Link Layer retry at {retry} s, RTX at {first + 1} s")


def l2cap_fragments(cid, pdu):
    frame = len(pdu).to_bytes(2, "little") + cid.to_bytes(2, "little") + pdu
    return [(1 if offset else 2, frame[offset:offset + 27]) for offset in range(0, len(frame), 27)]


def check_reconfiguration_targets(mode, directory, size):
    success = size > 1
    earlier = bytes.fromhex("17100a0080000005400001006000")
    acceptance = bytes.fromhex("18010a0000054000010000005100")
    later = bytes.fromhex("17110a0080000005400001006100")
    reply = bytes.fromhex("1a0202000000")
    filler = (4, bytes.fromhex("1e"))
    script = [(5, earlier), (5, acceptance), filler, (5, later), (5, reply) if success else filler, filler]
    # Exclude the two-byte SDU length from the K-frame information payload.
    # Only the earlier channel is listed in the request to raise MPS to 96.
    targeted = b"\xa0" * size
    unrelated = b"\xb1" * size
    probes = []
    for cid, sdu in ((0x50, targeted), (0x51, unrelated)):
        probes.extend(l2cap_fragments(cid, len(sdu).to_bytes(2, "little") + sdu))
    fragments = [fragment for cid, pdu in script for fragment in l2cap_fragments(cid, pdu)] + probes
    script_value = " ".join(f"{llid}:{frame.hex()}" for llid, frame in fragments)
    name = f"targeted-success-{size}" if success else "targeted-timeout"
    log, expect = profiles.run(
        mode, "ble", "EnhancedTimeout", directory / name,
        "--*.scanner[0].controller.intervalUnits=240", "--*.scanner[0].controller.timeoutUnits=500",
        "--*.scanner[0].host.creditChannels=1", "--*.advertiser.controller.queueCapacity=16",
        f'--*.advertiser.host.fragments="{script_value}"')
    request = bytes.fromhex("190208000005600040005000")
    expected = [
        ("advertiser", bytes.fromhex("17010a0080000005400001004000")),
        ("scanner[0]", earlier),
        ("advertiser", bytes.fromhex("18100a0000054000010000005000")),
        ("scanner[0]", acceptance),
        ("advertiser", request),
        ("scanner[0]", later),
        ("advertiser", bytes.fromhex("18110a0000054000010000005100")),
    ]
    if success:
        expected.append(("scanner[0]", reply))
    events = profiles.ble_signaling(log)
    profiles.require([(receiver, command) for _, receiver, command in events] == expected, events)
    sent = profiles.ble_transmission_start(events[4][0], request)
    check_expiry(log, [] if success else [(sent + 1, "RTX", "2")])

    host = rf"(?m)^{profiles.TIME} BleNetwork\.scanner\[0\]\.host: "
    receptions = re.findall(host + r"BLE host event=\d+ llid=(\d+) bytes=([0-9a-f]+)$", log)
    if size == 65:
        # The scripted peer never installs the channel it advertised. The
        # oversized frame triggers disconnect, then an Invalid CID reply.
        request = "080005000651040061005100"
        reject = "0a00050001510600020061005100"
        received, = re.findall(rf"(?m)^{profiles.TIME} BleNetwork\.advertiser\.host: "
                               rf"BLE host event=\d+ llid=2 bytes={request}$", log)
        rejected, llid, data = receptions.pop()
        profiles.require((llid, data) == ("2", reject)
                         and Decimal(receptions[-1][0]) < Decimal(received) < Decimal(rejected),
                         (receptions, received, rejected, llid, data))
    receptions = receptions[-len(probes):]
    profiles.require([(int(llid), bytes.fromhex(wire)) for _, llid, wire in receptions] == probes, receptions)
    boundary = events[-1][0] if success else sent + 1
    profiles.require(events[6][0] <= boundary < Decimal(receptions[0][0]), (events, boundary, receptions))
    delivered = re.findall(host + r"BLE credit-sdu bytes=([0-9a-f]+) cid=(\d+)$", log)
    expected_sdus = [(targeted, 0x50)] if success else []
    if size <= 64:
        expected_sdus.append((unrelated, 0x51))
    profiles.require([(bytes.fromhex(sdu), int(cid)) for _, sdu, cid in delivered] == expected_sdus, delivered)
    expect("BleNetwork.scanner[0].host", enhancedOpened=3, enhancedTimeouts=int(not success),
           reconfigured=int(success), creditSduReceived=len(expected_sdus))
    print(f"{name}: payload size {size}, delivered on {[hex(cid) for _, cid in expected_sdus]}")


def check_mixed_channels(mode, directory):
    # The advertiser requests an ordinary LE credit channel while the five
    # enhanced channels are pending, then leaves reconfiguration unanswered.
    fragments = "2:0e00050014100a0080006000000517000100 2:16000500" + ACCEPT.hex()
    fragments += " 2:010004001e" * 4 + " 2:030045000100c2"
    log, expect = profiles.run(
        mode, "ble", "EnhancedTimeout", directory / "mixed",
        "--*.scanner[0].controller.intervalUnits=240", "--*.scanner[0].controller.timeoutUnits=500",
        f'--*.advertiser.host.fragments="{fragments}"')
    events = profiles.ble_signaling(log)
    profiles.require([(receiver, command) for _, receiver, command in events] ==
                     [("advertiser", SETUP), ("scanner[0]", ACCEPT), ("advertiser", RECONFIGURE)], events)
    deadline = profiles.ble_transmission_start(events[2][0], RECONFIGURE) + 1
    check_expiry(log, [(deadline, "RTX", "2")])
    host = rf"(?m)^{profiles.TIME} BleNetwork\.scanner\[0\]\.host: "
    opened, = re.findall(host + r"BLE credit-open localCid=69 peerCid=96$", log)
    delivered, = re.findall(host + r"BLE credit-sdu bytes=c2 cid=69$", log)
    profiles.require(events[0][0] < Decimal(opened) < events[1][0] < events[2][0] < deadline < Decimal(delivered),
                     (events, opened, deadline, delivered))
    expect("BleNetwork.scanner[0].host", enhancedOpened=5, enhancedTimeouts=1, creditSduReceived=1)
    print(f"mixed: ordinary channel 0x45 delivered at {delivered} s after RTX at {deadline} s")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], required=True)
    mode = parser.parse_args().mode
    with tempfile.TemporaryDirectory(prefix="ble-reconfiguration-") as directory:
        directory = Path(directory)
        for name, reply_ids in (("silent", ()), ("wrong-id", (3,)), ("matching", (2,))):
            check_reconfiguration(mode, directory, name, reply_ids)
        check_reconfiguration(mode, directory, "delayed-matching", (3, 2), *LONG_INTERVAL)
        check_deferred_setup(mode, directory)
        check_setup_retry(mode, directory)
        for size in (1, 64, 65):
            check_reconfiguration_targets(mode, directory, size)
        check_mixed_channels(mode, directory)
