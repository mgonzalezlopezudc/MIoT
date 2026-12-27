# SPDX-License-Identifier: LGPL-3.0-or-later
"""Generate Scapy 2.6.1 LoRaWAN field vectors and check them with TShark 4.6.4."""

import subprocess

from scapy.contrib.loraphy2wan import (
    FCtrl_DownLink,
    FCtrl_UpLink,
    Join_Request,
    MHDR,
    RXTimingSetupReq_Settings,
)

DEVADDR = 0x26758411
JOINEUI = 0x0102AB04CD060708
DEVEUI = 0x80607050E0302010
ROOT = 0x10203040
NETWORK = 0x31415926
APPLICATION = 0x53589793


def le(value, width):
    return value.to_bytes(width, "little")


def simulation_marker(body, context, counter=0):
    # MIoT test adapter. Only the four-octet model trailer depends on this.
    value = 2166136261
    for octet in le(context, 4) + le(counter, 4) + body:
        value = ((value ^ octet) * 16777619) % (1 << 32)
    return le(value, 4)


vectors = {}


def join(name, nonce, body_edit=lambda body: body):
    # Scapy exposes AppEUI and DevEUI as octet strings. Supply them in 1.0.4 wire order.
    body = body_edit(
        bytes(MHDR(MType=0)) + bytes(Join_Request(AppEUI=le(JOINEUI, 8), DevEUI=le(DEVEUI, 8), DevNonce=nonce))
    )
    vectors[name] = body + simulation_marker(body, ROOT)


def data(
    name,
    ftype,
    counter,
    *,
    adr=0,
    adr_ack_req=0,
    ack=0,
    pending=0,
    options=b"",
    port=None,
    payload=b"",
    options_length=None,
    major=0,
):
    foptslen = len(options) if options_length is None else options_length
    if ftype in (3, 5):
        ctrl = FCtrl_DownLink(ADR=adr, ACK=ack, FPending=pending, FOptsLen=foptslen)
    else:
        ctrl = FCtrl_UpLink(ADR=adr, ADRACKReq=adr_ack_req, ACK=ack, FOptsLen=foptslen)
    body = bytes(MHDR(MType=ftype, Major=major)) + le(DEVADDR, 4) + bytes(ctrl) + le(counter, 2) + options
    if port is not None:
        body += bytes([port]) + payload
    context = NETWORK
    if port is not None and port > 0:
        context ^= int.from_bytes(simulation_marker(body, APPLICATION), "little")
    vectors[name] = body + simulation_marker(body, context, counter)


def timing(delay):
    return b"\x08" + bytes(RXTimingSetupReq_Settings(Del=delay))


join("join-zero", 0)
join("join-asymmetric", 0x1234)
join("join-last", 65535)
join("join-short", 0, lambda body: body[:-1])
join("join-long", 0, lambda body: body + b"\x00")
join("join-wrong-type", 0, lambda body: b"\x20" + body[1:])
data("unconfirmed-up-empty", 2, 0x1256)
data("confirmed-up-app", 4, 0x59AD, adr=1, adr_ack_req=1, ack=1, port=7, payload=b"\x00\x91\xff")
data("unconfirmed-down-opts", 3, 0x2345, pending=1, options=timing(0))
data("confirmed-down-app-opts", 5, 0x789A, adr=1, ack=1, options=timing(15), port=223, payload=b"\xb3\x00")
data("unconfirmed-down-command-port", 3, 0x2345, pending=1, port=0, payload=timing(0))
data("unconfirmed-down-duplicate", 3, 0x2345, pending=1, options=timing(0), port=0, payload=timing(0))
data("unconfirmed-down-option-overrun", 3, 0x2345, pending=1, options=timing(0), options_length=3)
data("unconfirmed-down-port-only", 3, 0x2345, port=5)
data("unconfirmed-down-command-short", 3, 0x2345, options=b"\x08")
data("unconfirmed-up-rfu-major", 2, 0x1256, major=1)

expected = {
    # MType, Major, JoinEUI, DevEUI, DevNonce, DevAddr, FCtrl, FCnt, FPort, FRMPayload, RXTiming delay.
    "join-zero": ("0", "0", "01:02:ab:04:cd:06:07:08", "80:60:70:50:e0:30:20:10", "0", "", "", "", "", "", ""),
    "join-asymmetric": (
        "0",
        "0",
        "01:02:ab:04:cd:06:07:08",
        "80:60:70:50:e0:30:20:10",
        "4660",
        "",
        "",
        "",
        "",
        "",
        "",
    ),
    "join-last": (
        "0",
        "0",
        "01:02:ab:04:cd:06:07:08",
        "80:60:70:50:e0:30:20:10",
        "65535",
        "",
        "",
        "",
        "",
        "",
        "",
    ),
    "unconfirmed-up-empty": ("2", "0", "", "", "", "0x26758411", "0x00", "4694", "", "", ""),
    "confirmed-up-app": ("4", "0", "", "", "", "0x26758411", "0xe0", "22957", "0x07", "0091ff", ""),
    "unconfirmed-down-opts": ("3", "0", "", "", "", "0x26758411", "0x12", "9029", "", "", "0"),
    "confirmed-down-app-opts": ("5", "0", "", "", "", "0x26758411", "0xa2", "30874", "0xdf", "b300", "15"),
    "unconfirmed-down-command-port": ("3", "0", "", "", "", "0x26758411", "0x10", "9029", "0x00", "0800", ""),
}
fields = (
    "mhdr.ftype",
    "mhdr.major",
    "join_request.joineui",
    "join_request.deveui",
    "join_request.devnonce",
    "fhdr.devaddr",
    "fhdr.fctrl",
    "fhdr.fcnt",
    "fport",
    "frmpayload",
    "rx_timing_request.delay",
)
packet_dump = "".join(f"000000 {vectors[name].hex(' ')}\n\n" for name in expected)
pcap = subprocess.run(
    ["text2pcap", "-q", "-l", "147", "-", "-"], input=packet_dump.encode(), capture_output=True, check=True
).stdout
result = subprocess.run(
    [
        "tshark",
        "-r",
        "-",
        "-o",
        'uat:user_dlts:"User 0 (DLT=147)","lorawan","0","","0",""',
        "-T",
        "fields",
        *(item for field in fields for item in ("-e", "lorawan." + field)),
    ],
    input=pcap,
    capture_output=True,
    check=True,
).stdout.decode()
observed = [tuple(line.split("\t")) for line in result.splitlines()]
if observed != list(expected.values()):
    raise ValueError(f"TShark decoded {observed}, expected {list(expected.values())}")
for name, wire in vectors.items():
    print(name, wire.hex())
