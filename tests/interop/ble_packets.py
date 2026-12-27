# SPDX-License-Identifier: LGPL-3.0-or-later
"""Generate unwhitened LE 1M packet vectors with Scapy 2.6.1."""

from scapy.layers.bluetooth import EIR_Hdr, EIR_Manufacturer_Specific_Data
from scapy.layers.bluetooth4LE import (
    BTLE,
    BTLE_ADV,
    BTLE_CONNECT_REQ,
    BTLE_DATA,
    BTLE_SCAN_REQ,
    BTLE_SCAN_RSP,
)
from scapy.packet import Raw

INITIATOR = "c1:23:45:67:89:ab"
ADVERTISER = "d2:34:56:78:9a:bc"
ACCESS = 0x9A328371
CRC_INIT = 0x123456


def show(label, packet, preamble=0xAA):
    print(label, (bytes([preamble]) + bytes(packet)).hex())


scan_req = BTLE_SCAN_REQ(ScanA=INITIATOR, AdvA=ADVERTISER)
show("scan-request", BTLE() / BTLE_ADV(TxAdd=1, RxAdd=1) / scan_req)
for n in (11, 13):
    pdu = bytes(scan_req)[:n].ljust(n, b"\x00")
    show(f"scan-request-{n}", BTLE() / BTLE_ADV(PDU_type=3, TxAdd=1, RxAdd=1) / Raw(pdu))
for n in (0, 31, 32):
    data = (
        []
        if not n
        else [EIR_Hdr() / EIR_Manufacturer_Specific_Data(company_id=0x1234) / Raw(bytes(range(n - 4)))]
    )
    show(f"scan-response-data-{n}", BTLE() / BTLE_ADV(TxAdd=1) / BTLE_SCAN_RSP(AdvA=ADVERTISER, data=data))
show(
    "scan-response-short",
    BTLE() / BTLE_ADV(PDU_type=4, TxAdd=1) / Raw(bytes(BTLE_SCAN_RSP(AdvA=ADVERTISER))[:5]),
)
show("scan-response-length-mismatch", BTLE() / BTLE_ADV(Length=7, TxAdd=1) / BTLE_SCAN_RSP(AdvA=ADVERTISER))


def connect(label, **overrides):
    fields = dict(
        InitA=INITIATOR,
        AdvA=ADVERTISER,
        # These two Scapy CONNECT_REQ fields emit their supplied integer MSB first.
        AA=int.from_bytes(ACCESS.to_bytes(4, "little"), "big"),
        crc_init=int.from_bytes(CRC_INIT.to_bytes(3, "little"), "big"),
        win_size=2,
        win_offset=0,
        interval=40,
        latency=0,
        timeout=11,
        chM=0x1000000010,
        SCA=0,
        hop=5,
    )
    fields.update(overrides)
    show(label, BTLE() / BTLE_ADV(TxAdd=1, RxAdd=1, ChSel=1) / BTLE_CONNECT_REQ(**fields))


connect("connect")
connect("interval-minimum", interval=6, timeout=10)
connect("interval-below", interval=5, timeout=10)
connect("interval-maximum", interval=3200, timeout=3200)
connect("interval-above", interval=3201, timeout=3200)
connect("timeout-equal", timeout=10)
connect("timeout-below", interval=6, timeout=9)
connect("timeout-above", timeout=3201)
connect("hop-below", hop=4)
connect("hop-maximum", hop=16)
connect("hop-above", hop=17)
connect("map-one", chM=0x1000000000)
connect("map-reserved-bit", chM=0x3000000010)


def data(label, llid, length):
    pdu = BTLE_DATA(LLID=llid, NESN=1, MD=1 if length else 0)
    if length:
        pdu /= Raw(bytes(range(length)))
    # Scapy's register argument reverses bits within each octet, across octets
    # the caller supplies the reversed order of the conventional numeric CRCInit.
    crc = BTLE.compute_crc(bytes(pdu), int.from_bytes(CRC_INIT.to_bytes(3, "little"), "big"))
    show(label, BTLE(access_addr=ACCESS, crc=int.from_bytes(crc, "big")) / pdu, preamble=0x55)


data("data-empty", 1, 0)
data("data-max", 1, 27)
data("data-over", 1, 28)
data("data-reserved-llid", 0, 27)
