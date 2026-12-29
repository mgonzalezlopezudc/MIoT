# SPDX-License-Identifier: LGPL-3.0-or-later
"""Send six captured server-bound Block1 datagrams to one aiocoap resource."""

import argparse
import asyncio
import importlib.util
from pathlib import Path
import socket
import tempfile

import aiocoap
from aiocoap import resource

spec = importlib.util.spec_from_file_location("peer", Path(__file__).with_name("check-coap-peer.py"))
peer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(peer)


class Firmware(resource.Resource):
    def __init__(self):
        super().__init__()
        self.bodies = []

    async def render_put(self, request):
        self.bodies.append(request.payload)
        return aiocoap.Message(code=aiocoap.CHANGED)


async def replay(datagrams):
    site = resource.Site()
    firmware = Firmware()
    site.add_resource(("firmware", "image"), firmware)
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        probe.bind(("127.0.0.1", 0))
        endpoint = probe.getsockname()
    server = await aiocoap.Context.create_server_context(site, bind=endpoint, transports=["udp6"])
    try:
        loop = asyncio.get_running_loop()
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client:
            client.connect(endpoint)
            client.setblocking(False)
            for index, data in enumerate(datagrams):
                request = aiocoap.Message.decode(data)
                await loop.sock_sendall(client, data)
                answer = await asyncio.wait_for(loop.sock_recv(client, 65535), 5)
                response = aiocoap.Message.decode(answer)
                code = aiocoap.CONTINUE if index < 4 else aiocoap.CHANGED
                if (response.mtype != aiocoap.ACK or response.code != code
                        or response.mid != request.mid or response.token != request.token):
                    raise ValueError(f"Unexpected reply to datagram {index}: {answer.hex()}")
                if firmware.bodies != peer.BODIES[:max(0, index - 3)]:
                    raise ValueError(f"Unexpected assembled body history after datagram {index}")
                print(index, response.code, [len(body) for body in firmware.bodies])
    finally:
        await server.shutdown()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["release", "debug"], default="release")
    with tempfile.TemporaryDirectory() as output:
        asyncio.run(replay(peer.capture(parser.parse_args().mode, Path(output))))
