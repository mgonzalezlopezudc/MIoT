# SPDX-License-Identifier: LGPL-3.0-or-later
"""Replay captured Block1 uploads to aiocoap and check its replies in MIoT."""

import argparse
import asyncio
import importlib.util
import os
from pathlib import Path
import socket
import subprocess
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


async def replay(datagrams, directory):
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
                (directory / f"{index}.out").write_bytes(data)
                (directory / f"{index}.in").write_bytes(answer)
                print(index, response.code, [len(body) for body in firmware.bodies])
    finally:
        await server.shutdown()


def check(mode, directory):
    asyncio.run(replay(peer.capture(mode, directory), directory))
    probe = directory / "CoapUploadReplies.test"
    probe.write_text(REPLY_PROBE, encoding="utf-8")
    subprocess.run(
        ["tests/run-test", probe],
        cwd=peer.ROOT,
        env=dict(os.environ, MODE=mode, MIOT_COAP_UPLOAD_PAIRS=str(directory)),
        check=True,
        timeout=180,
    )
    print(f"PASS {mode}: aiocoap assembled both uploads and MIoT decoded all six replies")


REPLY_PROBE = r"""
%description:
Check the wire replies from the aiocoap upload replay. Run through
tests/check-coap-aiocoap.py, which supplies the captured PUTs and UDP replies.

%includes:
#include <cstdlib>
#include <fstream>
#include <iterator>
#include "miot/applications/coap/CoapHeaderSerializer.h"

%activity:
using namespace inet;
using namespace inet::coap;
using Bytes = std::vector<uint8_t>;

const char *directory = std::getenv("MIOT_COAP_UPLOAD_PAIRS");
if (!directory || !*directory)
    throw cRuntimeError("Run tests/check-coap-aiocoap.py to supply the wire pairs");

auto load = [](const std::string& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input)
        throw cRuntimeError("Missing wire input %s", path.c_str());
    return Bytes(std::istreambuf_iterator<char>(input), {});
};

const std::vector<uint32_t> expectedBlock1{0x0a, 0x0a, 0x1a, 0x1a, 0x22, 0x22};
for (size_t i = 0; i < expectedBlock1.size(); ++i) {
    const auto base = std::string(directory) + "/" + std::to_string(i);
    const auto request = load(base + ".out");
    const auto reply = load(base + ".in");
    if (request.size() < 4)
        throw cRuntimeError("Short captured request %zu", i);
    const size_t tokenLength = request[0] & 15;
    if (tokenLength > 8 || request.size() < 4 + tokenLength)
        throw cRuntimeError("Invalid token length in captured request %zu", i);

    Ptr<CoapHeader> header;
    Bytes payload;
    const auto expectedCode = i < 4 ? COAP_CODE_CONTINUE : COAP_CODE_CHANGED;
    const auto expectedMessageId = (request[2] << 8) | request[3];
    if (!parseCoapDatagramBytes(reply, header, payload) ||
            header->getMessageType() != COAP_TYPE_ACK || header->getCode() != expectedCode ||
            header->getMessageId() != expectedMessageId || header->getTokenArraySize() != tokenLength ||
            !payload.empty())
        throw cRuntimeError("Unexpected ACK or payload in peer reply %zu", i);
    for (size_t j = 0; j < tokenLength; ++j) {
        if (header->getToken(j) != request[4 + j])
            throw cRuntimeError("Unexpected token in peer reply %zu", i);
    }

    uint32_t block = 0;
    if (header->getOptionsArraySize() != 1 || header->getOptions(0).getNumber() != COAP_OPT_BLOCK1 ||
            !decodeCoapUintValue(header->getOptions(0), block, 1) || block != expectedBlock1[i])
        throw cRuntimeError("Unexpected Block1 option in peer reply %zu", i);
}
EV << "Checked six aiocoap upload replies\n";

%contains: stdout
Checked six aiocoap upload replies
"""


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["release", "debug"], default="release")
    parser.add_argument("--output-dir", type=Path, help="new directory in which to keep captures and UDP pairs")
    args = parser.parse_args()
    if args.output_dir is None:
        scratch = peer.ROOT / "out"
        scratch.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=scratch) as output:
            check(args.mode, Path(output))
    else:
        directory = args.output_dir.resolve()
        directory.mkdir()
        check(args.mode, directory)
