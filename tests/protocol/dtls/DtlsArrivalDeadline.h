// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSARRIVALDEADLINE_H
#define __INET_PROTOCOLTEST_DTLS_DTLSARRIVALDEADLINE_H

#include "DtlsTestUtils.h"
#include "inet/transportlayer/common/L4PortTag_m.h"

namespace inet::protocoltest::dtls {

inline ProtocolTest arrivalDeadline(const char *name, int retryType, int skewNs)
{
    auto responseTree = std::make_shared<long>(-1);
    auto first = std::make_shared<simtime_t>();
    auto competing = std::make_shared<bool>(false);
    auto initial = [](const MatchContext& c) {
        return handshake(c, 1) && findChunk<inet::dtls::DtlsHandshakeHeader>(c.event.packet)->getMessageSequence() == 0;
    };
    auto fullHello = [](const MatchContext& c, int port) {
        auto ports = c.event.packet->findTag<L4PortInd>();
        auto h = findChunk<inet::dtls::DtlsHandshakeHeader>(c.event.packet);
        return ports && ports->getSrcPort() == port && ports->getDestPort() == 4433 &&
               h && !h->getFragmentOffset() && h->getFragmentLength() == h->getMessageLength() &&
               findChunk<inet::dtls::DtlsClientHello>(c.event.packet);
    };
    return ProtocolTest(name)
        .meanwhile(never(on("host2.app[0].dtls").signal("packetSentToLower").filterEvent([competing](const MatchContext&) {
            return !*competing;
        }).within(2.5)))
        .meanwhile(never(on("host1.app[0].dtls").signal("packetReceivedFromLower").filterEvent([](const MatchContext& c) {
            return handshake(c, 2) || handshake(c, 3);
        }).within(2.5)))
        .once(on("host2.app[0].dtls").signal("packetReceivedFromLower").filterEvent(initial).assertEvent([=](const MatchContext& c) {
            *first = c.event.time;
            return fullHello(c, 4434);
        }).within(0.5))
        .once(on("host2.app[0].dtls").signal("processingDelay").assertValue(2).assertEvent([first](const MatchContext& c) {
            return c.event.time == *first;
        }).within(0.1))
        .once(on("host2.app[0].dtls").signal("packetReceivedFromLower").filterEvent(initial).assertEvent([=](const MatchContext& c) {
            *competing = true;
            return fullHello(c, 4436) && c.event.time == *first + SimTime(1) + SimTime(skewNs, SIMTIME_NS);
        }).within(1.2))
        .once(on("host2.app[0].dtls").signal("packetSentToLower").assertEvent([=](const MatchContext& c) {
            // A queued hello waits for expiry. A later one gets immediate service.
            *responseTree = c.event.packet->getTreeId();
            return handshake(c, retryType) && c.event.time == *first + SimTime(1) + SimTime(std::max(0, skewNs), SIMTIME_NS);
        }).within(0.01))
        .once(on("host1.app[1].dtls").signal("packetReceivedFromLower").assertEvent([retryType, responseTree](const MatchContext& c) {
            auto ports = c.event.packet->findTag<L4PortInd>();
            return ports && ports->getSrcPort() == 4433 && ports->getDestPort() == 4436 &&
                   c.event.packet->getTreeId() == *responseTree && handshake(c, retryType);
        }).within(0.01))
        .once(on("host2.app[0].driver").signal("controlStateChanged").filterValue(DtlsTestDriver::ESTABLISHED).within(0.1))
        .act(action().after(1).run<DtlsTestDriver>("host2.app[0].driver", [](DtlsTestDriver& app) {
            require(app.establishedCount == 1 && app.acceptedEndpoints.size() == 1 &&
                    app.acceptedEndpoints.front().peerPort == 4436 && app.establishedHandles.size() == 1 &&
                    app.establishedHandles.front() == app.acceptedEndpoints.front().id, "only the second peer established");
        }));
}

} // namespace inet::protocoltest::dtls

#endif
