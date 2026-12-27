# SPDX-License-Identifier: LGPL-3.0-or-later
"""Generate two CoAP Read requests and the Manufacturer response with aiocoap."""

from aiocoap import Message, CON, ACK, GET, CONTENT

for resource in ["0", "65534"]:
    request = Message(
        mtype=CON,
        code=GET,
        mid=0x1183 if resource == "0" else 0x1184,
        token=bytes([0, 36 if resource == "0" else 37]),
        uri_path=("3", "0", resource),
    )
    print(request.encode().hex())
print(
    Message(mtype=ACK, code=CONTENT, mid=0x1183, token=b"\0$", content_format=0, payload=b"Field Devices")
    .encode()
    .hex()
)
