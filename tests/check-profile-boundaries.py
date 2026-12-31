# SPDX-License-Identifier: LGPL-3.0-or-later
"""Observe protocol fields and timing at the boundary of four example profiles."""
import argparse
from bisect import bisect_right
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
TIME = r"([0-9]+(?:\.[0-9]+)?)"


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def run(mode, example, config, output, *overrides):
    output.mkdir()
    with (output / "simulation.log").open("w+") as stream:
        result = subprocess.run(
            [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-c", config,
             "-r", "0", f"--result-dir={output}", "--cmdenv-express-mode=false",
             "--cmdenv-event-banners=false", "--cmdenv-log-prefix=%t %M: ",
             *overrides], cwd=ROOT / "examples" / example, text=True,
            stdout=stream, stderr=subprocess.STDOUT, timeout=120)
        stream.seek(0)
        log = stream.read()
    require(result.returncode == 0 and "Simulation time limit reached" in log,
            f"{config} failed\n{log[-1800:]}")
    scalar, = output.glob("*.sca")
    rows = scalar.read_text().splitlines()
    require({f"attr configname {config}", "attr runnumber 0"} <= set(rows),
            f"{config}: wrong simulation identity")

    def expect(module, **metrics):
        for metric, value in metrics.items():
            prefix = f"scalar {module} {metric} "
            values = [line[len(prefix):] for line in rows if line.startswith(prefix)]
            require(values == [str(value)], f"{config}: {prefix}{values}, expected {value}")

    return log, expect


def check_proxy_tags(mode, output):
    run(mode, "coap", "ConcurrentProxyUploads", output,
        "--*.updater.numPcapRecorders=1", '--**.checksumMode="computed"',
        '--**.fcsMode="computed"')
    capture, = output.glob("*CoapNetwork.updater.pcap")
    fields = ("ip.src", "ip.dst", "udp.srcport", "udp.dstport", "coap.opt.uri_path",
              "coap.opt.block_number", "coap.opt.block_mflag", "coap.opt.block_size",
              "coap.opt.opt_request_tag", "coap.block_payload")
    with capture.open("rb") as stream:
        lines = subprocess.check_output(
            ["tshark", "-r", "-", "-Y", "coap.code==3", "-T", "fields",
             *(argument for name in fields for argument in ("-e", name))],
            stdin=stream, text=True, timeout=30).splitlines()
    expected = {
        "16000": (b"FW-UPDATE-PAYLOAD-" + b"0123456789ABCDEF" * 10, "01,01"),
        "16001": (b"SECOND-IMAGE-" + b"abcdefghij" * 16, "01,02"),
    }
    ingress = {port: [] for port in expected}
    egress = {port: [] for port in expected}
    pending = {}
    for line in lines:
        src, dst, port, dest_port, path, number, more, size, tags, payload = line.split("\t")
        require((dest_port, path, size) == ("5683", "firmware,image", "2"), line)
        block = (int(number), int(more), bytes.fromhex(payload))
        key = (block[0], block[2])
        if (src, dst) == ("10.0.0.1", "10.0.0.2"):
            require(port in expected and tags == "01" and key not in pending, line)
            ingress[port].append(block)
            pending[key] = (port, block)
        else:
            require((src, dst, port) == ("10.0.0.2", "10.0.0.3", "5683")
                    and key in pending, line)
            client, original = pending.pop(key)
            require(block == original and tags == expected[client][1], line)
            egress[client].append(block)
    require(not pending, "Missing forwarded blocks")
    for port, (body, _) in expected.items():
        blocks = [(index, int(index < 2), body[offset:offset + 64])
                  for index, offset in enumerate(range(0, len(body), 64))]
        require(ingress[port] == egress[port] == blocks, f"Incomplete upload for {port}")
    print("Proxy PUTs: ingress tags 01 and 01, egress tags 01,01 and 01,02")


def ble_signaling(log):
    messages = []
    for time, receiver, wire in re.findall(
            rf"(?m)^{TIME} BleNetwork\.(advertiser|scanner\[0\])\.controller: "
            r"BLE rx event=\d+ result=valid bytes=([0-9a-f]+)$", log):
        frame = bytes.fromhex(wire)
        # Preamble, access address and LL header precede the L2CAP basic header.
        l2cap = frame[7:-3]
        if (frame[5] & 3) != 2 or l2cap[2:4] != b"\x05\x00":
            continue
        command = l2cap[4:]
        if command[0] not in (0x17, 0x18, 0x19, 0x1a):
            continue
        require(frame[6] == len(l2cap) and int.from_bytes(l2cap[:2], "little") == len(command)
                and int.from_bytes(command[2:4], "little") == len(command) - 4,
                f"Invalid enhanced signaling length: {wire}")
        messages.append((Decimal(time), receiver, command))
    return messages


def ble_transmission_start(reception, command):
    # These colocated radios use LE 1M and a single fragment. Add the L2CAP
    # header (4 octets) and the Link Layer overhead (10) to the command length.
    return reception - Decimal((14 + len(command)) * 8) / 1_000_000


def check_ble_timers(mode, output):
    request = bytes.fromhex("17011200800000054000010040004100420043004400")
    pending = bytes.fromhex("180112000000000000000d0000000000000000000000")
    accepted = bytes.fromhex("18011200000540000100000050005100520053005400")
    reconfigure = bytes.fromhex("19020e000005600040004100420043004400")
    reconfigured = bytes.fromhex("1a0202000000")
    for config in ("EnhancedTimeout", "EnhancedPending", "EnhancedPendingExpiry"):
        log, expect = run(mode, "ble", config, output / config)
        events = ble_signaling(log)
        expected = [("advertiser", request)]
        if config != "EnhancedTimeout":
            expected.extend([("scanner[0]", pending), ("scanner[0]", accepted)])
        if config == "EnhancedPending":
            expected.extend([("advertiser", reconfigure), ("scanner[0]", reconfigured)])
        require([(receiver, command) for _, receiver, command in events] == expected, config)

        connected, = re.findall(rf"(?m)^{TIME} BleNetwork\.scanner\[0\]\.controller: BLE established ", log)
        request_time = events[0][0]
        request_sent = ble_transmission_start(request_time, request)
        require(Decimal(connected) < request_sent < request_time, (connected, request_sent, request_time))
        original_deadline = request_sent + 1
        expiry = re.findall(
            rf"(?m)^{TIME} BleNetwork\.scanner\[0\]\.host: "
            r"Enhanced L2CAP (E?RTX) expired for identifier (\d+)$", log)
        opened = int(config == "EnhancedPending")
        expect("BleNetwork.scanner[0].host", enhancedOpened=5 * opened,
               enhancedTimeouts=1 - opened, reconfigured=opened)
        expect("BleNetwork.advertiser.host", creditSduReceived=5 * opened)
        if config == "EnhancedTimeout":
            require(expiry == [(str(original_deadline), "RTX", "1")], expiry)
            print(f"{config}: identifier 1 RTX at {original_deadline} s")
            continue

        pending_time, final_time = [event[0] for event in events[1:3]]
        extended_deadline = pending_time + 60
        require(request_time < pending_time < original_deadline < final_time,
                (request_time, pending_time, final_time))
        if opened:
            require(final_time < extended_deadline and not expiry, (final_time, expiry))
            print(f"{config}: identifier 1 Pending at {pending_time} s, final at {final_time} s")
        else:
            require(expiry == [(str(extended_deadline), "ERTX", "1")]
                    and extended_deadline < final_time, (expiry, final_time))
            print(f"{config}: identifier 1 Pending at {pending_time} s, "
                  f"ERTX at {extended_deadline} s, late final at {final_time} s")


def check_rpl_recovery(mode, output):
    for alternative, relay, rank in ((4, 4, 256), (3, 2, 512)):
        overrides = []
        if alternative == 3:
            overrides = ["--*.node[4].ipv6.rpl.root=false",
                         '--*.node[1].app[0].destAddresses="2001:db8:1:0:211:2233:4455:6604"']
        log, expect = run(mode, "rpl", "RankedRootFailover", output / str(alternative), *overrides)
        prefix = rf"(?m)^{TIME} RplRankedNetwork\."
        router = r"node\[1\]\.ipv6\.rpl: RPL "
        crash, = re.findall(prefix + r"scenario: processing <crash> command", log)
        loss, = re.findall(prefix + router + r"parent fe80::211:2233:4455:6601 -> <unspec>", log)
        chosen, = re.findall(
            prefix + router + rf"selecting alternative DODAG=2001:db8:1:0:211:2233:4455:660{alternative + 1} "
            rf"via=fe80::211:2233:4455:660{relay + 1} advertised rank={rank}$", log)
        installed, = re.findall(
            prefix + router + rf"parent <unspec> -> fe80::211:2233:4455:660{relay + 1} "
            rf"rank={rank + 256} cause=DIO$", log)
        candidates = re.findall(prefix + router + r"alternative DODAG=.* advertised rank=(\d+)$", log)
        pre_failure_ranks = {int(advertised) for time, advertised in candidates if Decimal(time) < Decimal(crash)}
        require(pre_failure_ranks == ({256, 512} if alternative == 4 else {512, 768}), pre_failure_ranks)
        arrivals = re.findall(
            prefix + rf"node\[{alternative}\]\.app\[0\]: Received packet: "
            r"\(inet::Packet\)UdpBasicAppData-\d+ .*2001:db8:1:0:211:2233:4455:6602:\d+ --> "
            rf"2001:db8:1:0:211:2233:4455:660{alternative + 1}:61631 ", log)
        expect(f"RplRankedNetwork.node[{alternative}].app[0]", **{"packetReceived:count": 35})
        expect(f"RplRankedNetwork.node[{7 - alternative}].app[0]", **{"packetReceived:count": 0})
        require(len(arrivals) == 35, arrivals)
        first = Decimal(arrivals[0])
        crash_time, loss_time, install_time = map(Decimal, (crash, loss, installed))
        require(crash_time == 7 and 0 < loss_time - crash_time < Decimal("0.1")
                and chosen == installed and 3 < install_time - loss_time < 5
                and 0 < first - install_time < Decimal("0.25"),
                (crash, loss, chosen, installed, first))
        if alternative == 4:
            check_rpl_radio(log, loss_time, install_time)
        print(f"RPL root {alternative}: crash {crash_time} s, parent loss {loss_time} s, "
              f"installation {install_time} s, first sink delivery {first} s")


def check_rpl_radio(log, loss, installation):
    prefix = r"RplRankedNetwork\.node\[([14])\]\.wlan\[0\]\.radio: "
    senders = {packet: node for node, packet in re.findall(
        r"(?m)^[0-9.]+ " + prefix + r"Transmission started: .*Signal\)DIO .*Transmission, id = (\d+),",
        log)}
    power_by_direction = {}
    for time, receiver, packet, power, unit in re.findall(
            rf"(?m)^{TIME} " + prefix + r"Reception ended: successfully for .*Signal\)DIO "
            r".*transmissionId = (\d+), .*power = ([0-9.]+) (\w+),", log):
        sender = senders.get(packet)
        if sender and sender != receiver and loss < Decimal(time) < installation:
            power_by_direction.setdefault((sender, receiver), set()).add((Decimal(power), unit))
    require(power_by_direction == {("1", "4"): {(Decimal("8.49567"), "nW")},
                                   ("4", "1"): {(Decimal("8.49567"), "nW")}}, power_by_direction)


def check_raw_groups(mode, output):
    for first, last in ((65, 65), (65, 66), (66, 66), (2113, 2114)):
        # PcapRecorder logs packet chunks even when its filter excludes them.
        # These private MAC frames do not have a PCAP link type.
        log, expect = run(
            mode, "access", "S1gRawGroup", output / f"{first}-{last}",
            "--*.base[0].numPcapRecorders=1",
            '--*.base[0].pcapRecorder[*].sendingSignalNames="packetSentToLower"',
            '--*.base[0].pcapRecorder[*].receivingSignalNames=""',
            '--*.base[0].pcapRecorder[*].packetFilter="NoPacketsShouldMatchThisName"',
            f"--*.base[0].wlan[0].mac.rawGroupStart={first}",
            f"--*.base[0].wlan[0].mac.rawGroupEnd={last}")
        recorder = r"PacketAccess\.base\[0\]\.pcapRecorder\[0\]: Recording packet, .*packet = "
        beacons = re.findall(
            rf"(?m)^{TIME} " + recorder + r"\(Packet\)S1gBeacon \(40 B\) "
            r".*srcModuleId = (\d+), networkProtocol = -1 \| BytesChunk, bytes = \{(\d+), (\d+), (\d+)\}\]\.$",
            log)
        sent = re.findall(
            rf"(?m)^{TIME} PacketAccess\.base\[0\]\.wlan\[0\]\.radio: "
            r"Transmission started: .*Signal\)S1gBeacon ", log)
        require(len(beacons) == 40 and [beacon[0] for beacon in beacons] == sent, sent)
        assignments = {(mac, int(info) & 8191) for mac, info in re.findall(
            recorder + r"\(Packet\)AssociationResponse \(24 B\) .*dest = ([\dA-F-]+), "
            r"srcModuleId = (\d+), networkProtocol = -3\.", log)}
        require(assignments == {("0A-AA-00-00-00-02", 65), ("0A-AA-00-00-00-03", 66)}, assignments)
        schedule = [Decimal(beacon[0]) for beacon in beacons]
        offsets = []
        for index, (_, info, low, middle, high) in enumerate(beacons):
            group = int(low) | int(middle) << 8 | int(high) << 16
            page = group & 3
            start_aid = (page << 11) | ((group >> 2) & 2047)
            end_aid = (page << 11) | (group >> 13)
            require((start_aid, end_aid) == (first, last), (start_aid, end_aid))
            encoded_offset = int(info) >> 20
            require(encoded_offset == 64 + index % 4, encoded_offset)
            offsets.append(encoded_offset & 63)

        for node, aid in enumerate((65, 66)):
            admitted = first <= aid <= last
            expect(f"PacketAccess.device[{node}].wlan[0].mac", associations=1,
                   acknowledged=6 if admitted else 0, rawGroupExclusions=0 if admitted else 18)
            transmissions = re.findall(
                rf"(?m)^{TIME} PacketAccess\.device\[{node}\]\.wlan\[0\]\.radio: "
                r"Transmission started: .*Signal\)UdpBasicAppData-(\d+) .* endTime = ([0-9.]+),", log)
            require([int(packet) for _, packet, _ in transmissions] ==
                    (list(range(6)) if admitted else []), transmissions)
            for start, _, end in transmissions:
                index = bisect_right(schedule, Decimal(start)) - 1
                require(index >= 0, start)
                slot = (aid + offsets[index]) % 4
                opens = schedule[index] + Decimal("0.02") + Decimal("0.0185") * slot
                require(opens <= Decimal(start) < Decimal(end) < opens + Decimal("0.0185"),
                        (start, end, opens, slot))
        print(f"HaLow RAW: transmitted group {first}–{last} with matching station access")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], required=True)
    mode = parser.parse_args().mode
    with tempfile.TemporaryDirectory(prefix="profile-boundaries-") as directory:
        output = Path(directory)
        check_proxy_tags(mode, output / "proxy")
        (output / "ble").mkdir()
        check_ble_timers(mode, output / "ble")
        (output / "rpl").mkdir()
        check_rpl_recovery(mode, output / "rpl")
        (output / "raw").mkdir()
        check_raw_groups(mode, output / "raw")
