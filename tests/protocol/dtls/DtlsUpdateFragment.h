// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSUPDATEFRAGMENT_H
#define __INET_PROTOCOLTEST_DTLS_DTLSUPDATEFRAGMENT_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

inline ProtocolTest invalidUpdateFragment(const char *name, int total, int offset)
{
    struct Trace {
        int message = -1;
        std::vector<uint64_t> invalid;
        uint64_t valid = 0;
        bool received = false;
        simtime_t first;
    };
    auto trace = std::make_shared<Trace>();
    auto update = [](const MatchContext& c) { return handshake(c, 24); };
    auto malformed = [=](const MatchContext& c) {
        auto r = findChunk<inet::dtls::DtlsCiphertextHeader>(c.event.packet);
        auto h = findChunk<inet::dtls::DtlsHandshakeHeader>(c.event.packet);
        auto bytes = findChunk<BytesChunk>(c.event.packet);
        if (!r || r->getEpochBits() != 3 || h->getMessageSequence() != trace->message ||
            h->getMessageLength() != total || h->getFragmentOffset() != offset ||
            h->getFragmentLength() != 1 || !bytes || bytes->getBytes() != std::vector<uint8_t>{0})
            return false;
        if (trace->invalid.empty())
            trace->first = simTime();
        else if (trace->invalid.front() == r->getSequenceNumber())
            return false;
        trace->invalid.push_back(r->getSequenceNumber());
        return true;
    };
    return establish(name)
        .meanwhile(tap("tap").from("host1").filterPacket([trace](const Packet *p) {
            return trace->invalid.size() < 2 && packetHandshake(p, 24);
        }).mutate([=](Packet *p) { replaceProtectedFragment(p, total, offset, {0}); }))
        .meanwhile(never(on("host2.app[0].dtls").signal("packetSentToLower").filterEvent([trace](const MatchContext& c) {
            auto forbidden = [trace](const auto& self, const Ptr<const Chunk>& chunk) -> bool {
                if (auto ack = dynamicPtrCast<const inet::dtls::DtlsAck>(chunk)) {
                    if (!trace->received || ack->getEpochsArraySize() != ack->getSequenceNumbersArraySize())
                        return true;
                    for (size_t i = 0; i < ack->getEpochsArraySize(); ++i)
                        for (auto number : trace->invalid)
                            if (ack->getEpochs(i) == 3 && ack->getSequenceNumbers(i) == number)
                                return true;
                }
                else if (auto encrypted = dynamicPtrCast<const EncryptedChunk>(chunk))
                    return self(self, encrypted->getChunk());
                else if (auto sequence = dynamicPtrCast<const SequenceChunk>(chunk))
                    for (const auto& child : sequence->getChunks())
                        if (self(self, child)) return true;
                return false;
            };
            return trace->message >= 0 && forbidden(forbidden, c.event.packet->peekData());
        }).within(6)))
        .act(action().run<DtlsTestDriver>("host1.app[0].driver", [](DtlsTestDriver& app) { app.update(); }))
        .once(on("host1.app[0].dtls").signal("packetSentToLower").filterEvent(update).assertEvent([trace](const MatchContext& c) {
            trace->message = findChunk<inet::dtls::DtlsHandshakeHeader>(c.event.packet)->getMessageSequence();
            return true;
        }).within(0.1))
        .once(on("host2.app[0].dtls").signal("packetReceivedFromLower").filterEvent(update).assertEvent(malformed).within(0.1))
        .once(on("host2.app[0].dtls").signal("packetReceivedFromLower").filterEvent(update).assertEvent(malformed).within(1.2))
        .once(on("host2.app[0].dtls").signal("packetReceivedFromLower").filterEvent(update).assertEvent([trace](const MatchContext& c) {
            auto r = findChunk<inet::dtls::DtlsCiphertextHeader>(c.event.packet);
            auto h = findChunk<inet::dtls::DtlsHandshakeHeader>(c.event.packet);
            auto body = findChunk<inet::tls::TlsKeyUpdate>(c.event.packet);
            if (!r || r->getEpochBits() != 3 || h->getMessageSequence() != trace->message ||
                h->getMessageLength() != 1 || h->getFragmentOffset() != 0 || h->getFragmentLength() != 1 ||
                !body || body->getRequestUpdate() != 0 || simTime() - trace->first < SimTime(1.2))
                return false;
            trace->valid = r->getSequenceNumber();
            trace->received = true;
            return true;
        }).within(2.2))
        .once(on("host2.app[0].dtls").signal("packetSentToLower").filterEvent(acknowledgement).assertEvent([trace](const MatchContext& c) {
            auto ack = findChunk<inet::dtls::DtlsAck>(c.event.packet);
            for (size_t i = 0; i < ack->getEpochsArraySize(); ++i)
                if (ack->getEpochs(i) == 3 && ack->getSequenceNumbers(i) == trace->valid)
                    return true;
            return false;
        }).within(0.1))
        .act(action().run<DtlsTestDriver>("host1.app[0].driver", [](DtlsTestDriver& app) { app.sendMarker(90); }))
        .once(on("host2.app[0].driver").signal("packetSentToUpper").within(0.1))
        .act(action().run<DtlsTestDriver>("host2.app[0].driver", [](DtlsTestDriver& app) {
            require(app.receivedMarkers == std::vector<int>{90} && !app.errorCount && !app.closedCount,
                    "application delivery after the valid retry");
        }));
}

} // namespace inet::protocoltest::dtls

#endif
