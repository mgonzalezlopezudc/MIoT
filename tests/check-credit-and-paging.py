# SPDX-License-Identifier: LGPL-3.0-or-later
"""Fixed-seed L2CAP signaling and radio power-state experiments."""
import argparse
import re
import struct
from pathlib import Path
from runpy import run_path

run = run_path(str(Path(__file__).with_name("check-field-delivery.py")))["run"]


def signal(code, identifier, fields):
    body = struct.pack("<" + "H" * len(fields), *fields)
    return struct.pack("<HHBBH", 4 + len(body), 5, code, identifier, len(body)) + body


def check_credit(mode):
    for config, count, initial, requested, result in [
            ("EnhancedChannels", 5, 64, 96, 0), ("EnhancedLimited", 2, 64, 96, 0),
            ("EnhancedReduction", 5, 96, 64, 2), ("EnhancedQueue", 5, 64, 96, 0)]:
        expect, log = run(mode, "ble", config)
        local = list(range(64, 69))
        remote = list(range(80, 80 + count))
        responses = remote + [0] * (5-count)
        frames = [bytes.fromhex(value) for value in re.findall(
            r"BLE host event=\d+ llid=2 bytes=([0-9a-fA-F]+)", log)]
        wanted = [
            signal(0x17, 1, [128, 1280, initial, 1, *local]),
            signal(0x18, 1, [1280, 64, 1, 4 if count < 5 else 0, *responses]),
            signal(0x19, 2, [1280, requested, *local[:count]]),
            signal(0x1a, 2, [result]),
        ]
        if frames[:4] != wanted:
            raise ValueError(f"{config} unexpected initial signaling {frames[:4]}")
        for role in ["scanner[0]", "advertiser"]:
            expect(f"BleNetwork.{role}.host", enhancedOpened=count, enhancedRefused=5-count,
                   reconfigured=int(result == 0), reconfigureFailed=int(result != 0))
        expect("BleNetwork.advertiser.host", creditSduReceived=count)
        deliveries = [(int(cid), bytes.fromhex(payload)) for payload, cid in
                      re.findall(r"BLE credit-sdu bytes=(\w+) cid=(\d+)", log)]
        if sorted(deliveries) != [(cid, bytes(range(80))) for cid in remote]:
            raise ValueError(f"{config} unexpected channel or payload {deliveries}")
        closed = sorted(map(int, re.findall(r"BLE credit-close localCid=(\d+)", log)))
        if closed != local[:count] + remote or "BLE truncated" in log:
            raise ValueError(f"{config} incomplete frame or channel closure {closed}")


def check_paging(mode):
    for config, pages, uplinks, received in [
            ("NbPaging", 1, 1, 1), ("LtePaging", 1, 1, 1),
            ("NbPsmBuffer", 0, 2, 1), ("NbPsmSilent", 0, 1, 0)]:
        expect, _ = run(mode, "access", config)
        base = "PacketAccess.base[0]"
        device = "PacketAccess.device[0]"
        expect(base + ".app[1]", **{"packetSent:count": 1})
        expect(base + ".app[0]", **{"packetReceived:count": uplinks})
        expect(device + ".app[1]", **{"packetReceived:count": received})
        expect(base + ".wlan[0].mac", pagingAttempts=pages, acknowledged=received)
        expect(device + ".wlan[0].mac", pagingResponses=pages, psmEntries=uplinks)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    mode = parser.parse_args().mode
    check_credit(mode)
    check_paging(mode)
