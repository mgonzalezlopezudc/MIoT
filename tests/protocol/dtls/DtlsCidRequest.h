// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSCIDREQUEST_H
#define __INET_PROTOCOLTEST_DTLS_DTLSCIDREQUEST_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

// Track a single pair with no key updates. Distinguish the ACK of the
// request from the separate NewConnectionId carrying the requested spares.
struct DtlsCidRequest {
    uint64_t client = 0, server = 0;
    simtime_t start;
    int requests = 0, timeouts = 0, dropped = 0, received = 0, applied = 0;
    int unchecked = 0;
    uint64_t number = 0;
    bool timedOut = false;

    bool sent(const MatchContext& c)
    {
        if (handshake(c, 9)) {
            ++unchecked;
            auto header = findChunk<inet::dtls::DtlsCiphertextHeader>(c.event.packet);
            auto request = findChunk<inet::dtls::DtlsRequestConnectionId>(c.event.packet);
            require(header && header->getEpochBits() == 3 && request, "expected a protected CID request");
            require(request->getNumCids() == (requests ? 1 : 2), "unexpected CID count");
            if (++requests == 1)
                number = header->getSequenceNumber();
            --unchecked;
        }
        return false;
    }

    bool acknowledged(const MatchContext& c) const
    {
        auto ack = findChunk<inet::dtls::DtlsAck>(c.event.packet);
        if (!ack || requests != 1 || ack->getEpochsArraySize() != ack->getSequenceNumbersArraySize())
            return false;
        for (size_t i = 0; i < ack->getEpochsArraySize(); ++i)
            if (ack->getEpochs(i) == 3 && ack->getSequenceNumbers(i) == number)
                return true;
        return false;
    }

    bool replacement(const MatchContext& c)
    {
        if (handshake(c, 10)) {
            ++unchecked;
            auto body = findChunk<inet::dtls::DtlsNewConnectionId>(c.event.packet);
            require(timedOut && body && body->getUsage() == 1, "expected a late spare update");
            if (++received == 1)
                require(body->getConnectionIdsArraySize() == 18 && body->getConnectionIds(0) == 8 &&
                        body->getConnectionIds(9) == 8, "expected two eight-byte spares");
            --unchecked;
        }
        return false;
    }

    void check(const DtlsTestDriver& app, bool fulfilled) const
    {
        require(!unchecked && dropped > 0 && timedOut && timeouts == 1 && requests == 1, "one timed-out request and no retry");
        require(received == int(fulfilled) && applied == int(fulfilled), "unexpected replacement history");
        require(app.lastHandle() == client && app.establishedCount == 1 && !app.closedCount && !app.errorCount,
                "original client association still open");
    }
};

inline ProtocolTest unansweredRequest(const char *name, const std::shared_ptr<DtlsCidRequest>& trace, bool allowLate)
{
    return establish(name)
        .meanwhile(tap("tap").from("host2").filterPacket([trace, allowLate](const Packet *p) {
            if (!packetHandshake(p, 10) || (allowLate && simTime() >= SimTime(2.5)))
                return false;
            ++trace->dropped;
            return true;
        }).drop())
        .meanwhile(anyNumberOfTimes(on("host1.app[0].dtls").signal("packetSentToLower").filterEvent([trace](const MatchContext& c) {
            return trace->sent(c);
        }).within(5)))
        .meanwhile(anyNumberOfTimes(on("host1.app[0].dtls").signal("packetReceivedFromLower").filterEvent([trace](const MatchContext& c) {
            return trace->replacement(c);
        }).within(5)))
        .meanwhile(anyNumberOfTimes(on("host1.app[0].dtls").signal("connectionIdsReceived").filterEvent([trace](const MatchContext& c) {
            if (!trace->applied && (trace->received != 1 || c.event.value != 2))
                ++trace->unchecked;
            ++trace->applied;
            return false;
        }).within(5)))
        .meanwhile(anyNumberOfTimes(on("host1.app[0].dtls").signal("connectionIdRequestTimeout").filterEvent([trace](const MatchContext&) {
            ++trace->timeouts;
            return false;
        }).within(5)))
        .act(action().after(0.1).run<DtlsTestDriver>("host2.app[0].driver", [trace](DtlsTestDriver& app) {
            trace->server = app.lastHandle();
        }).run<DtlsTestDriver>("host1.app[0].driver", [trace](DtlsTestDriver& app) {
            trace->client = app.lastHandle();
            trace->start = simTime();
            app.requestCids(2);
        }))
        .once(on("host1.app[0].dtls").signal("packetReceivedFromLower").filterEvent([trace](const MatchContext& c) {
            return trace->acknowledged(c);
        }).within(0.5))
        .once(on("host1.app[0].dtls").signal("connectionIdRequestTimeout").assertEvent([trace](const MatchContext& c) {
            trace->timedOut = true;
            return c.event.value == trace->client && c.event.time == trace->start + SimTime(2);
        }).within(2.1))
        .act(action().after(0.3).run<DtlsTestDriver>("host1.app[0].driver", [trace](DtlsTestDriver& app) {
            trace->check(app, false);
            app.requestCids(1);
            app.sendMarker(7);
        }))
        .once(on("host2.app[0].driver").signal("packetSentToUpper").within(0.1))
        .act(action().run<DtlsTestDriver>("host2.app[0].driver", [trace](DtlsTestDriver& app) {
            require(app.receivedMarkers == std::vector<int>{7} && app.receivedHandles.size() == 1 &&
                    app.receivedHandles.front() == trace->server && app.establishedCount == 1 && !app.closedCount && !app.errorCount,
                    "marker on original server association after timeout");
        }));
}

} // namespace inet::protocoltest::dtls

#endif
