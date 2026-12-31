# SPDX-License-Identifier: LGPL-3.0-or-later
"""Round-trip captured Block1 uploads through aiocoap and simulated MIoT clients."""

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
                block = response.opt.block1
                if (response.payload or len(list(response.opt.option_list())) != 1
                        or block != (index // 2, index < 4, 2)):
                    raise ValueError(f"Unexpected Block1 option or payload in reply {index}: {answer.hex()}")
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
    peer_ned = (peer.ROOT / "tests/protocol/coap/ned/CoapTestPeer.ned").read_text(encoding="utf-8")
    fixture = REPLY_PROBE.replace("PEER_NED", peer_ned.replace("package inet.protocoltest.coap;\n", ""))
    for index, body in enumerate(peer.BODIES):
        fixture = fixture.replace(f"UPLOAD_BODY_{index}", body.decode("ascii"))
    probe.write_text(fixture, encoding="utf-8")
    subprocess.run(
        ["tests/run-test", probe],
        cwd=peer.ROOT,
        env=dict(os.environ, MODE=mode, MIOT_COAP_UPLOAD_PAIRS=str(directory)),
        check=True,
        timeout=180,
    )
    print(f"PASS {mode}: aiocoap assembled both uploads and both MIoT clients completed")


REPLY_PROBE = r"""
%description:
Send aiocoap's raw UDP replies through the simulated network, waiting for the
first client to complete while the second client's final reply is held back.

%includes:
#include <cstdlib>
#include <fstream>
#include <iterator>
#include "inet/networklayer/common/L3AddressResolver.h"
#include "miot/applications/coap/CoapClient.h"
#include "protocol/coap/CoapTestPeer.cc"

%global:
using namespace inet;
using namespace inet::coap;
using namespace inet::protocoltest;
using Bytes = std::vector<uint8_t>;

class UploadReplyPeer : public CoapTestPeer
{
    size_t matchedRequests = 0;
    bool delayedReplySent = false;

    static Bytes load(const std::string& path) {
        std::ifstream input(path, std::ios::binary);
        if (!input)
            throw cRuntimeError("Missing wire input %s", path.c_str());
        return Bytes(std::istreambuf_iterator<char>(input), {});
    }

    void expectClient(int index, bool completed) {
        auto* host = getParentModule()->getParentModule()->getSubmodule("client");
        auto* client = check_and_cast<CoapClient *>(host->getSubmodule("app", index));
        const auto& responses = client->getCompletedResponses();
        if (client->getFailedCount() != 0 || client->getAbortedCount() != 0 ||
                responses.size() != size_t(completed) ||
                (completed && (responses.front().code != COAP_CODE_CHANGED ||
                               responses.front().messageType != COAP_TYPE_CON ||
                               !responses.front().payload.empty())))
            throw cRuntimeError("Unexpected client %d response state (expected %s)", index,
                                completed ? "separate Changed response" : "pending");
    }

  protected:
    void initialize(int stage) override {
        CoapTestPeer::initialize(stage);
        if (stage != INITSTAGE_LOCAL)
            return;
        const char* directory = std::getenv("MIOT_COAP_UPLOAD_PAIRS");
        if (!directory || !*directory)
            throw cRuntimeError("Run tests/check-coap-aiocoap.py to supply the wire pairs");
        setInboundCallback([this, directory = std::string(directory)](CoapTestPeer&, const ReceivedDatagram& datagram) {
            if (matchedRequests >= 6)
                throw cRuntimeError("Unexpected extra upload datagram");
            const auto base = directory + "/" + std::to_string(matchedRequests);
            if (datagram.srcPort != 5683 || datagram.srcAddr != L3AddressResolver().resolve("updater") ||
                    datagram.bytes != load(base + ".out"))
                throw cRuntimeError("Datagram %zu differs from the request answered by aiocoap", matchedRequests);

            if (matchedRequests == 4) {
                expectClient(0, false);
                expectClient(1, false);
            }
            const auto reply = load(base + ".in");
            // The proxy permits one active upstream CON. Delay the last ACK
            // so the hold does not prevent the sixth request from being sent.
            if (matchedRequests == 5)
                scheduleRawSend(simTime() + SimTime(250, SIMTIME_MS), "updater", datagram.srcPort, reply, "DelayedAiocoapReply");
            else
                sendRawNow(datagram.srcAddr, datagram.srcPort, reply, "AiocoapReply");
            ++matchedRequests;
        });
    }

    void handleMessageWhenUp(cMessage* msg) override {
        if (msg == sendTimer) {
            expectClient(0, true);
            expectClient(1, false);
            delayedReplySent = true;
        }
        CoapTestPeer::handleMessageWhenUp(msg);
    }

    void finish() override {
        if (matchedRequests != 6 || !delayedReplySent)
            throw cRuntimeError("Expected five immediate aiocoap replies and one delayed aiocoap reply");
        expectClient(0, true);
        expectClient(1, true);
        EV << "Both CoAP clients completed with aiocoap replies\n";
    }
};

Define_Module(UploadReplyPeer);

%activity:
EV << "aiocoap reply peer compiled\n";

%file: UploadReplyPeer.ned
PEER_NED

simple UploadReplyPeer extends CoapTestPeer
{
    parameters:
        @class(UploadReplyPeer);
}

%inifile: omnetpp.ini
[General]
network = miot.examples.coap.CoapNetwork
sim-time-limit = 5s
seed-set = 0
**.arp.typename = "GlobalArp"
**.checksumMode = "computed"
**.fcsMode = "computed"
*.server.numApps = 1
*.server.app[0].typename = "UploadReplyPeer"
*.server.app[0].localPort = 5683
*.updater.numApps = 1
*.updater.app[0].typename = "CoapProxy"
*.updater.app[0].upstreamAddress = "server"
*.updater.app[0].nstart = 1
*.client.numApps = 2
*.client.app[*].typename = "CoapClient"
*.client.app[0].localPort = 16000
*.client.app[1].localPort = 16001
*.client.app[*].peerAddress = "updater"
*.client.app[*].peerPort = 5683
*.client.app[*].preferredBlockSize = 64B
*.client.app[*].confirmable = true
*.client.app[*].requestMethod = "PUT"
*.client.app[*].requestUri = "/firmware/image"
*.client.app[*].useRequestTag = true
*.client.app[*].contentFormat = 0
*.client.app[0].requestBody = "UPLOAD_BODY_0"
*.client.app[1].requestBody = "UPLOAD_BODY_1"
*.client.app[*].startTime = 1s
*.client.app[*].numRequests = 1

%contains: stdout
Both CoAP clients completed with aiocoap replies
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
