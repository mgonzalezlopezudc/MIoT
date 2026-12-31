# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check RPL parent migration, BLE signaling and the private S1G RAW profile."""

import argparse
from bisect import bisect_right
from decimal import Decimal
import importlib.util
from pathlib import Path
import re
import tempfile

spec = importlib.util.spec_from_file_location("profiles", Path(__file__).with_name("check-profile-boundaries.py"))
profiles = importlib.util.module_from_spec(spec)
spec.loader.exec_module(profiles)
require = profiles.require
TIME = profiles.TIME

BLE_SCANNER = "BleNetwork.scanner[0]"
BLE_ADVERTISER = "BleNetwork.advertiser"
SETUP = bytes.fromhex("17011200800000054000010040004100420043004400")
PENDING = bytes.fromhex("180112000000000000000d0000000000000000000000")
ACCEPT = bytes.fromhex("18011200000540000100000050005100520053005400")


def ble_frames(log):
    return [(Decimal(time), role, bytes.fromhex(wire)) for time, role, wire in re.findall(
        rf"(?m)^{TIME} BleNetwork\.(advertiser|scanner\[0\])\.controller: "
        r"BLE rx event=\d+ result=valid bytes=([0-9a-f]+)$", log)]


def ble_commands(log, *codes):
    observed = {"advertiser": [], "scanner[0]": []}
    for time, receiver, frame in ble_frames(log):
        l2cap = frame[7:-3]
        if frame[5] & 3 != 2 or l2cap[2:4] != b"\x05\x00" or len(l2cap) < 5 or l2cap[4] not in codes:
            continue
        command = l2cap[4:]
        require(frame[6] == len(l2cap) and int.from_bytes(l2cap[:2], "little") == len(command)
                and len(command) >= 4 and int.from_bytes(command[2:4], "little") == len(command) - 4,
                (receiver, l2cap.hex()))
        observed[receiver].append((time, command))
    return observed


def l2cap_signal(command):
    return "2:" + (len(command).to_bytes(2, "little") + b"\x05\x00" + command).hex()


def check_pending(mode, output, case):
    # The advertiser does not process enhanced signaling in EnhancedTimeout.
    # Its scripted fragments arrive one per 750 ms connection event.
    filler = "2:010004001e"
    script = [l2cap_signal(PENDING), filler, l2cap_signal(PENDING)]
    if case != "early-success":
        script += [filler] * 78
    script.append(l2cap_signal(ACCEPT))
    overrides = ["--sim-time-limit=63s", "--*.scanner[0].controller.intervalUnits=600",
                 "--*.scanner[0].controller.timeoutUnits=500", "--*.scanner[0].host.reconfigureMps=0",
                 "--*.advertiser.controller.queueCapacity=100"]
    if case == "link-loss":
        overrides.append("--*.scanner[0].host.disconnectEvent=4")
    log, expect = profiles.run(mode, "ble", "EnhancedTimeout", output, *overrides,
                               f'--*.advertiser.host.fragments="{" ".join(script)}"')
    require("Simulation time limit reached -- at t=63s," in log, "did not watch through 63 s")
    events = profiles.ble_signaling(log)
    expected = [("advertiser", SETUP), ("scanner[0]", PENDING), ("scanner[0]", PENDING)]
    if case != "link-loss":
        expected.append(("scanner[0]", ACCEPT))
    require([(role, command) for _, role, command in events] == expected, events)
    for time, role, command in events:
        l2cap = len(command).to_bytes(2, "little") + b"\x05\x00" + command
        require(re.search(rf"(?m)^{re.escape(str(time))} BleNetwork\.{re.escape(role)}\.host: "
                          rf"BLE host event=\d+ llid=2 bytes={l2cap.hex()}$", log), (time, role, command))

    request, first, second = [time for time, _, _ in events[:3]]
    rtx = profiles.ble_transmission_start(request, SETUP) + 1
    deadline = first + 60
    require(request < first < rtx < second < deadline < second + 60 < 63, (request, first, rtx, second, deadline))
    expiry = re.findall(rf"(?m)^{TIME} {re.escape(BLE_SCANNER)}\.host: "
                        r"Enhanced L2CAP (E?RTX) expired for identifier (\d+)$", log)
    expected_expiry = [(str(deadline), "ERTX", "1")] if case == "late-success" else []
    require(expiry == expected_expiry, expiry)
    closed = [(Decimal(time), role, reason) for time, role, reason in re.findall(
        rf"(?m)^{TIME} BleNetwork\.(advertiser|scanner\[0\])\.controller: BLE closed reason=(\S+)", log)]
    if case == "link-loss":
        termination, = [time for time, role, frame in ble_frames(log)
                        if role == "advertiser" and frame[5] & 3 == 3 and frame[7:-3] == b"\x02\x13"]
        require({(role, reason) for _, role, reason in closed} ==
                {("advertiser", "terminated"), ("scanner[0]", "terminated")} and len(closed) == 2, closed)
        require(second < termination <= min(time for time, _, _ in closed)
                <= max(time for time, _, _ in closed) < deadline, (termination, closed))
    else:
        final = events[-1][0]
        require(not closed, closed)
        if case == "early-success":
            require(second < final < deadline, final)
        else:
            require(deadline < final < second + 60, (deadline, final, second + 60))
    expect(BLE_SCANNER + ".host", connections=1, enhancedTimeouts=int(case == "late-success"),
           pendingResponses=1, enhancedOpened=5 if case == "early-success" else 0)
    expect(BLE_ADVERTISER + ".host", connections=1, creditSduReceived=0)
    print(f"BLE {case}: Pending at {first} and {second} s, first ERTX deadline {deadline} s")


def check_disconnect(mode, output):
    log, expect = profiles.run(mode, "ble", "EnhancedChannels", output)
    request, accept, _, _ = profiles.ble_signaling(log)
    require((request[1:], accept[1:]) == (("advertiser", SETUP), ("scanner[0]", ACCEPT)), (request, accept))
    commands = ble_commands(log, 0x06, 0x07)
    requests = commands["scanner[0]"]
    responses = commands["advertiser"]
    require(len(requests) == len(responses) == 5, commands)
    closed = {}
    for receiver in commands:
        closed[receiver] = [(Decimal(time), int(cid)) for time, cid in re.findall(
            rf"(?m)^{TIME} BleNetwork\.{re.escape(receiver)}\.host: BLE credit-close localCid=(\d+)$", log)]
        require(len(closed[receiver]) == 5, closed)
    received = [(Decimal(time), int(cid), bytes.fromhex(wire)) for time, wire, cid in re.findall(
        rf"(?m)^{TIME} {re.escape(BLE_ADVERTISER)}\.host: BLE credit-sdu bytes=([0-9a-f]+) cid=(\d+)$", log)]
    require(len(received) == 5, received)
    for offset, ((request_time, request), (reply_time, reply)) in enumerate(zip(requests, responses)):
        scanner_cid, advertiser_cid = 0x40 + offset, 0x50 + offset
        cid_fields = bytes([scanner_cid, 0, advertiser_cid, 0])
        require(request[0] == 0x06 and request[1] != 0 and request[4:] == cid_fields
                and reply == b"\x07" + request[1:], commands)
        delivered, cid, sdu = received[offset]
        require(accept[0] < delivered < request_time < reply_time and cid == advertiser_cid
                and sdu == bytes(range(80)), (received[offset], request_time, reply_time))
        require((request_time, scanner_cid) == closed["scanner[0]"][offset]
                and (reply_time, advertiser_cid) == closed["advertiser"][offset], closed)
    expect(BLE_ADVERTISER + ".host", enhancedOpened=5, creditSduReceived=5)
    expect(BLE_SCANNER + ".host", enhancedOpened=5)
    print("BLE: five enhanced channels exchanged matching disconnection requests and responses after delivery")


def check_invalid_disconnect(mode, output):
    # Open a five-channel bundle before testing three requests on the same link.
    # The third request has the valid pair for the first channel.
    unknown_destination = bytes.fromhex("0611040070005000")
    wrong_source = bytes.fromhex("0612040040006000")
    valid = bytes.fromhex("0613040040005000")
    commands = (unknown_destination, wrong_source, valid)
    script = " ".join(l2cap_signal(command) for command in (ACCEPT, *commands))
    log, expect = profiles.run(mode, "ble", "EnhancedTimeout", output,
                               "--*.scanner[0].host.reconfigureMps=0",
                               f'--*.advertiser.host.fragments="{script}"')
    setup, accepted = profiles.ble_signaling(log)
    require((setup[1:], accepted[1:]) == (("advertiser", SETUP), ("scanner[0]", ACCEPT)), (setup, accepted))
    observed = ble_commands(log, 0x01, 0x06, 0x07)
    require([command for _, command in observed["scanner[0]"]] == list(commands), observed)
    requests = [time for time, _ in observed["scanner[0]"]]
    require(accepted[0] < requests[0] < requests[1] < requests[2], (accepted, requests))
    for time, command in observed["scanner[0]"]:
        prefix = rf"(?m)^{re.escape(str(time))} {re.escape(BLE_SCANNER)}\.host: "
        require(re.search(prefix + r"BLE host event=\d+ llid=2 bytes=08000500" + command.hex() + "$", log),
                (time, command))
    closed = [(Decimal(time), int(cid)) for time, cid in re.findall(
        rf"(?m)^{TIME} {re.escape(BLE_SCANNER)}\.host: BLE credit-close localCid=(\d+)$", log)]
    require(closed == [(requests[2], 0x40)], closed)
    replies = observed["advertiser"]
    require([command for _, command in replies] ==
            [bytes.fromhex("01110600020070005000"), bytes.fromhex("0713040040005000")],
            f"expected Invalid CID rejection for identifier 17 and a valid response for identifier 19: {replies}")
    require(requests[0] < replies[0][0] and requests[2] < replies[1][0], (requests, replies))
    expect(BLE_SCANNER + ".host", connections=1, enhancedOpened=5)
    print("BLE: unknown DCID rejected, no rejection or disconnect response observed for wrong SCID, valid pair acknowledged")


def check_rpl(mode, output):
    root, other_root = "2001:db8:1:0:211:2233:4455:6601", "2001:db8:1:0:211:2233:4455:6604"
    ll = "fe80::211:2233:4455:660"
    preferred, alternate = ll + "2", ll + "5"
    # Node 1 initially connects root 0 to child 2. Only node 1 can reach
    # alternate root 3. Node 4 remains connected to root 0 and child 2.
    # Both links from node 1 to nodes 0 and 2 fail together so the child
    # first hears the migrated relay after the outage and misses its poison.
    positions = ((0, 0), (0, 10), (10, 10), (-10, 10), (10, 0))
    location = [f"--*.node[{node}].mobility.initial{axis}={value}m"
                for node, position in enumerate(positions) for axis, value in zip("XY", position)]
    log, expect = profiles.run(
        mode, "rpl", "RankedRootFailover", output, *location,
        '--*.node[*].ipv6.rpl.objective="OF0"', '--*.node[2].ipv6.rpl.dodagId=""',
        "--*.node[4].ipv6.rpl.root=false", f'--*.node[4].ipv6.rpl.dodagId="{root}"',
        "--*.node[1].ipv6.rpl.parentLifetime=4s", "--*.node[1].ipv6.rpl.probeInterval=500ms",
        "--*.node[2].ipv6.rpl.parentLifetime=16s", "--*.node[2].ipv6.rpl.probeInterval=6s",
        "--*.radioMedium.pathLoss.primary=0", "--*.radioMedium.pathLoss.alternate=2",
        "--*.radioMedium.pathLoss.partition=true",
        "--*.radioMedium.pathLoss.breakAt=6.9s", "--*.radioMedium.pathLoss.restoreAt=12s",
        '--*.scenario.script=xml("<script/>")', "--*.node[1].numApps=0", "--*.node[2].numApps=1",
        f'--*.node[2].app[0].destAddresses="{root}"', "--*.node[2].app[0].startTime=13s",
        "--*.node[2].app[0].stopTime=19s")
    prefix = rf"(?m)^{TIME} RplRankedNetwork\."
    child = r"node\[2\]\.ipv6\.rpl: RPL "
    router = r"node\[1\]\.ipv6\.rpl: RPL "
    backup = r"node\[4\]\.ipv6\.rpl: RPL "

    def times(suffix):
        return [Decimal(time) for time in re.findall(prefix + suffix, log)]

    attached, switched = times(child + r"parent ")
    require(times(child + f"parent <unspec> -> {preferred} rank=768 cause=DIO$") == [attached]
            and times(child + f"parent {preferred} -> {alternate} rank=768 cause=DODAG change$") ==
            [switched], (attached, switched))
    require(not times(child + "selecting alternative DODAG="), "child changed DODAG")
    old_parent, = times(router + rf"parent <unspec> -> {ll}1 rank=512 cause=DIO$")
    new_parent, = times(router + rf"parent <unspec> -> {ll}4 rank=512 cause=DIO$")
    migrated, = times(router + f"selecting alternative DODAG={other_root} via={ll}4 advertised rank=256$")
    backup_parent, = times(backup + rf"parent <unspec> -> {ll}1 rank=512 cause=DIO$")
    require(times(backup + r"parent ") == [backup_parent]
            and old_parent < attached < backup_parent < Decimal("6.9")
            < migrated == new_parent < 12 < switched < 13, (old_parent, attached, backup_parent, migrated, switched))
    routes = [(Decimal(time), destination, next_hop) for time, destination, next_hop in re.findall(
        prefix + child + r"route target=(\S+) via=(\S+)$", log)]
    require(routes == [(attached, root, preferred), (switched, root, alternate)], routes)

    senders = {packet: int(node) for _, node, packet in re.findall(
        prefix + r"node\[(\d+)\]\.wlan\[0\]\.radio: Transmission started: .*Signal\)DIO .*Transmission, id = (\d+),",
        log)}
    receptions = [(Decimal(time), senders.get(packet)) for time, packet in re.findall(
        prefix + r"node\[2\]\.wlan\[0\]\.radio: Reception ended: successfully for .*Signal\)DIO "
        r".*transmissionId = (\d+),", log)]
    require(any(migrated < time < switched and node == 4 for time, node in receptions), receptions)
    heard_relay = [time for time, node in receptions if node == 1 and time >= Decimal("6.9")]
    require(heard_relay and heard_relay[0] == switched, heard_relay)
    require(switched in times(child + f"alternative DODAG={other_root} via={preferred} advertised rank=512$"), switched)
    ack = times(r"node\[2\]\.wlan\[0\]\.mac: RPL attempt peer=" + alternate + r" ack=1 cost=768$")
    require(any(migrated < time < switched for time in ack), ack)
    arrivals = re.findall(prefix + r"node\[0\]\.app\[0\]: Received packet: \(inet::Packet\)UdpBasicAppData-(\d+) "
                          rf".*2001:db8:1:0:211:2233:4455:6603:\d+ --> {root}:61631 ", log)
    require([int(sequence) for _, sequence in arrivals] == list(range(24))
            and switched < Decimal(arrivals[0][0]), arrivals)
    expect("RplRankedNetwork.node[2].app[0]", **{"packetSent:count": 24})
    expect("RplRankedNetwork.node[0].app[0]", **{"packetReceived:count": 24})
    expect("RplRankedNetwork.node[3].app[0]", **{"packetReceived:count": 0})
    print(f"RPL: old relay migrated at {migrated} s, child changed next hop at {switched} s, 24 original-root deliveries")


def check_raw(mode, output, page, first, last):
    # PcapRecorder's text includes private beacon chunks before filtering.
    log, expect = profiles.run(
        mode, "access", "S1gRawGroup", output,
        "--*.stations=4", "--*.device[*].wlan[0].mac.stationId=ancestorIndex(2)+64",
        "--*.base[0].numPcapRecorders=1",
        '--*.base[0].pcapRecorder[*].sendingSignalNames="packetSentToLower"',
        '--*.base[0].pcapRecorder[*].receivingSignalNames=""',
        '--*.base[0].pcapRecorder[*].packetFilter="NoPacketsShouldMatchThisName"',
        f"--*.base[0].wlan[0].mac.rawGroupStart={(page << 11) + first}",
        f"--*.base[0].wlan[0].mac.rawGroupEnd={(page << 11) + last}")
    prefix = rf"(?m)^{TIME} PacketAccess\."
    recorder = r"base\[0\]\.pcapRecorder\[0\]: Recording packet, .*packet = "
    beacons = re.findall(prefix + recorder + r"\(Packet\)S1gBeacon \(40 B\) "
                         r".*srcModuleId = (\d+), networkProtocol = -1 \| BytesChunk, bytes = \{(\d+), (\d+), (\d+)\}\]\.$",
                         log)
    starts = re.findall(prefix + r"base\[0\]\.wlan\[0\]\.radio: Transmission started: .*Signal\)S1gBeacon "
                        r".*Transmission, id = (\d+),", log)
    require(len(beacons) == 40 and [item[0] for item in beacons] == [time for time, _ in starts], starts)
    schedule, offsets = [], []
    for time, info, *octets in beacons:
        field = int.from_bytes(bytes(map(int, octets)), "little")
        require((field & 3, (field >> 2) & 2047, field >> 13) == (page, first, last), field)
        offset = int(info) >> 20
        require(offset == 64 + len(schedule) % 4, offset)
        schedule.append(Decimal(time))
        offsets.append(offset & 63)
    assignments = {(mac, int(info) & 8191) for _, mac, info in re.findall(
        prefix + recorder + r"\(Packet\)AssociationResponse \(24 B\) .*dest = ([\dA-F-]+), "
        r"srcModuleId = (\d+), networkProtocol = -3\.", log)}
    require(assignments == {(f"0A-AA-00-00-00-{node + 2:02d}", aid)
                            for node, aid in enumerate(range(64, 68))}, assignments)

    beacon_ids = {packet for _, packet in starts}
    arrivals = re.findall(prefix + r"base\[0\]\.app\[0\]: Received packet: \(inet::Packet\)UdpBasicAppData-(\d+) "
                          r".*10\.0\.0\.(\d+):\d+ --> 10\.0\.0\.1:9000 ", log)
    expected_arrivals = set()
    for node, aid in enumerate(range(64, 68)):
        admitted = page == 0 and first <= aid <= last
        station = f"PacketAccess.device[{node}]"
        radio = rf"device\[{node}\]\.wlan\[0\]\.radio: "
        expect(station + ".app[0]", **{"packetSent:count": 6})
        expect(station + ".wlan[0].mac", associations=1, acknowledged=6 if admitted else 0)
        heard_after_offer = [packet for time, packet in re.findall(
            prefix + radio + r"Reception ended: successfully for .*Signal\)S1gBeacon .*transmissionId = (\d+),", log)
            if Decimal(time) >= Decimal("0.35") and packet in beacon_ids]
        require(heard_after_offer, (node, "no beacon received after the first offer"))
        transmissions = re.findall(prefix + radio + r"Transmission started: .*Signal\)UdpBasicAppData-(\d+) "
                                   r".* endTime = ([0-9.]+),", log)
        sequences = list(range(6)) if admitted else []
        require([int(sequence) for _, sequence, _ in transmissions] == sequences, (node, transmissions))
        expected_arrivals.update((str(sequence), str(node + 2)) for sequence in sequences)
        for start, _, end in transmissions:
            index = bisect_right(schedule, Decimal(start)) - 1
            require(index >= 0 and starts[index][1] in heard_after_offer, (start, index))
            slot = (aid + offsets[index]) % 4
            opens = schedule[index] + Decimal("0.02") + Decimal("0.0185") * slot
            require(opens <= Decimal(start) < Decimal(end) < opens + Decimal("0.0185"),
                    (aid, start, end, opens))
    require(len(arrivals) == len(expected_arrivals)
            and {(sequence, source) for _, sequence, source in arrivals} == expected_arrivals, arrivals)
    expect("PacketAccess.base[0].app[0]", **{"packetReceived:count": len(expected_arrivals)})
    print(f"HaLow: page {page}, bounds {first}–{last}, {len(arrivals)} deliveries from the four page-0 stations")


def run(mode, directory):
    check_rpl(mode, directory / "rpl")
    for case in ("early-success", "late-success", "link-loss"):
        check_pending(mode, directory / f"ble-{case}", case)
    check_disconnect(mode, directory / "ble-disconnect")
    for page, first, last in ((0, 64, 67), (0, 65, 66), (1, 65, 66)):
        check_raw(mode, directory / f"raw-{page}-{first}-{last}", page, first, last)
    check_invalid_disconnect(mode, directory / "ble-invalid-disconnect")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], required=True)
    parser.add_argument("--output", type=Path, help="retain logs and scalars in this new directory")
    args = parser.parse_args()
    if args.output:
        args.output.mkdir()
        run(args.mode, args.output.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix="radio-standards-") as directory:
            run(args.mode, Path(directory))
