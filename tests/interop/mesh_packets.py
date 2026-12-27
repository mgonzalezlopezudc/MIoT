# SPDX-License-Identifier: LGPL-3.0-or-later
"""Produce offline capture packets from independently specified test vectors."""

from ipaddress import IPv6Address
from pathlib import Path
import argparse
import struct
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("output", type=Path, help="New directory for packet captures and dissections")
output = parser.parse_args().output
output.mkdir(parents=True)
PREFIX = "20 01 0d b8 00 00 00 00 00 00 00 00 00 00"


def pcap(name, link_type, packets):
    header = struct.pack("<IHHIIII", 0xA1B2C3D4, 2, 4, 0, 0, 65535, link_type)
    with (output / name).open("wb") as file:
        file.write(header)
        for index, packet in enumerate(packets):
            file.write(struct.pack("<IIII", 0, index, len(packet), len(packet)))
            file.write(packet)


def ipv6_rpl(code, body):
    source = IPv6Address("fe80::201:203:405:607").packed
    destination = IPv6Address("fe80::201:203:405:608").packed
    icmp = bytes((155, code, 0, 0)) + bytes.fromhex(body)
    pseudoheader = source + destination + struct.pack(">I3xB", len(icmp), 58)
    checksum_input = pseudoheader + icmp
    checksum_input += bytes(len(checksum_input) % 2)
    checksum = sum(word[0] for word in struct.iter_unpack(">H", checksum_input))
    while checksum >> 16:
        checksum = (checksum & 0xFFFF) + (checksum >> 16)
    icmp = icmp[:2] + struct.pack(">H", checksum ^ 0xFFFF) + icmp[4:]
    print("RPL", code, icmp.hex(" "))
    return struct.pack(">IHBB", 0x60000000, len(icmp), 58, 255) + source + destination + icmp


def wpan_ietf(payload):
    # Version 2, ext source, short destination, PAN compression,
    # IEs, suppressed sequence and ACK requested. LINKTYPE_IEEE802_15_4_NOFCS.
    header = bytes.fromhex("61 eb 34 12 78 56 08 06 05 04 03 02 01 02 00 3f")
    return header + struct.pack("<H", 0xA800 + len(payload)) + payload


pcap(
    "rpl.pcap",
    229,
    [
        ipv6_rpl(1, f"2a f0 01 23 88 71 00 00 {PREFIX} 00 01 04 0e 00 08 0c 0a 00 00 01 00 00 01 00 1e 01 2c"),
        ipv6_rpl(0, f"00 00 07 13 2a e0 {PREFIX} 00 01 f0"),
        ipv6_rpl(2, f"2a 80 00 be 05 12 00 80 {PREFIX} ab cd 06 14 00 80 f9 5a {PREFIX} 00 01"),
        ipv6_rpl(3, "2a 00 be 00"),
        ipv6_rpl(7, f"2a 80 00 b1 05 12 00 80 {PREFIX} ab cd 06 04 00 80 f9 00"),
        ipv6_rpl(8, "2a 00 b1 81"),
        ipv6_rpl(
            2,
            f"2a 80 00 bf 05 1a 41 80 {PREFIX} ab cd "
            "dc 71 30 9d ca 00 a5 5a 06 14 80 80 fa 3c 20 01 0d b8 00 00 00 00 00 00 00 00 00 00 00 01",
        ),
    ],
)
beacon = bytes.fromhex(
    "40 eb 34 12 ff ff 07 06 05 04 03 02 01 02 00 3f 1a 88 "
    "06 1a 9a 78 56 34 12 09 01 1c 00 01 c8 01 "
    "0a 1b 01 00 23 01 01 00 00 00 00 0f"
)
ack_prefix = bytes.fromhex("02 22 7d 02 0f")
pcap(
    "tsch.pcap",
    230,
    [beacon] + [ack_prefix + bytes.fromhex(body) for body in ("ff 07", "00 08", "23 81", "ed 8f")],
)
add = bytes.fromhex("01 00 01 00 00 00 00 01 01 63 00 0b 00 02 01 02 00 03 01 03 00 04 01 04 00 05 01 05 00")
join = bytes.fromhex("02 c7 ea bc 39 02 12 34 56 78 9a bc de") + b"sixteen-byte-net"
join_beacon = beacon + struct.pack("<H", 0xA800 + len(join)) + join
pcap(
    "sixtisch.pcap",
    230,
    [
        wpan_ietf(add),
        wpan_ietf(bytes.fromhex("01 10 00 00 00 02 01 02 00")),
        wpan_ietf(bytes.fromhex("01 00 04 00 01 00 00 01")),
        wpan_ietf(bytes.fromhex("01 10 00 00 01 01 00")),
        wpan_ietf(bytes.fromhex("01 00 07 00 71 00 00")),
        wpan_ietf(bytes.fromhex("01 10 00 00 71")),
        join_beacon,
    ],
)

for capture in ("rpl", "tsch", "sixtisch"):
    with (
        (output / f"{capture}.pcap").open("rb") as source,
        (output / f"{capture}-tshark.txt").open("w") as dissection,
    ):
        subprocess.run(["tshark", "-n", "-r", "-", "-V"], stdin=source, stdout=dissection, check=True)
