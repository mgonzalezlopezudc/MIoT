# SPDX-License-Identifier: LGPL-3.0-or-later
"""Generate ACK and UDP headers with Scapy and capture a DTLS header on loopback."""

import socket, subprocess
from scapy.layers.dot15d4 import Dot15d4FCS
from scapy.layers.sixlowpan import LoWPAN_NHC_UDP

for dsn in (0, 92, 255):
    print(bytes(Dot15d4FCS(fcf_frametype=2, seqnum=dsn)).hex())
for mode, src, dst in [(0, 5683, 5684), (1, 5683, 9), (2, 23, 5684), (3, 4, 12)]:
    print(bytes(LoWPAN_NHC_UDP(P=mode, udpSourcePort=src, udpDestPort=dst, udpChecksum=0x9AE7)).hex())
with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as receiver:
    receiver.bind(("127.0.0.1", 0))
    receiver.settimeout(4)
    with subprocess.Popen(
        [
            "openssl",
            "s_client",
            "-dtls1_2",
            "-connect",
            "127.0.0.1:" + str(receiver.getsockname()[1]),
            "-noservername",
            "-cipher",
            "AES128-SHA",
        ],
        stdin=subprocess.PIPE,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    ) as client:
        try:
            data = receiver.recv(2048)
            print(len(data), data[:25].hex())
        finally:
            client.terminate()
