// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSFRAGMENTEDOFFER_H
#define __INET_PROTOCOLTEST_DTLS_DTLSFRAGMENTEDOFFER_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

// This lossless profile sends one fragment per record in increasing order.
struct HelloFragments {
    std::vector<uint8_t> bytes;
    unsigned total = 0;
    int message = -1;
    unsigned parts = 0;

    void append(const Packet *p, int limit)
    {
        auto r = findChunk<inet::dtls::DtlsPlaintextHeader>(p);
        auto h = findChunk<inet::dtls::DtlsHandshakeHeader>(p);
        auto part = findChunk<BytesChunk>(p);
        require(r && r->getEpoch() == 0 && r->getContentType() == 22 && h && part, "plaintext hello fragment");
        if (!parts) {
            total = h->getMessageLength();
            message = h->getMessageSequence();
        }
        auto count = part->getBytes().size();
        require(h->getMessageSequence() == message && h->getMessageLength() == total &&
                h->getFragmentOffset() == bytes.size() && count && h->getFragmentLength() == count &&
                bytes.size() + count <= total, "contiguous hello fragment with consistent lengths and sequence");
        require(r->getLength() == 12 + count && p->getByteLength() == 25 + count && 25 + count <= limit,
                "one fragment in a UDP payload within budget");
        bytes.insert(bytes.end(), part->getBytes().begin(), part->getBytes().end());
        ++parts;
    }

    bool complete() const { return parts > 1 && bytes.size() == total; }
};

inline void checkInitialOffer(const std::vector<uint8_t>& bytes, const std::string& identity)
{
    size_t i = 0;
    auto read16 = [&]() {
        require(i + 2 <= bytes.size(), "two-byte ClientHello field");
        unsigned value = bytes[i] * 256 + bytes[i + 1];
        i += 2;
        return value;
    };
    require(read16() == 0xfefd && bytes.size() >= 36, "DTLS 1.2 legacy version and random");
    i += 32;
    require(bytes[i] == 0 && bytes[i + 1] == 0, "empty initial session ID and cookie");
    i += 2;
    unsigned suites = read16();
    require(suites >= 2 && suites % 2 == 0 && i + suites + 2 <= bytes.size(), "cipher suite vector");
    i += suites;
    require(bytes[i] == 1 && bytes[i + 1] == 0, "null compression");
    i += 2;
    unsigned extensions = read16();
    require(i + extensions == bytes.size(), "complete extension vector");
    bool versions = false, psk = false;
    while (i < bytes.size()) {
        auto type = read16();
        auto size = read16();
        auto end = i + size;
        require(end <= bytes.size(), "complete extension");
        if (type == 43) {
            require(!versions && size == 5 && bytes[i] == 4, "one two-version offer");
            ++i;
            require(read16() == 0xfefc && read16() == 0xfefd, "offer DTLS 1.3 then DTLS 1.2");
            versions = true;
        }
        if (type == 41) {
            require(end == bytes.size() && size >= identity.size() + 8, "pre_shared_key is last");
            require(read16() == identity.size() + 6 && read16() == identity.size(), "one PSK identity");
            require(std::equal(identity.begin(), identity.end(), bytes.begin() + i), "expected PSK identity bytes");
            psk = true;
        }
        i = end;
    }
    require(versions && psk, "both versions and PSK identity are present");
}

inline ProtocolTest fragmentedOffer(const char *name, const std::string& identity, bool challenge, int limit = 57)
{
    struct Trace {
        HelloFragments sent, received, reply, retry, exchange;
        bool challenged = false;
        int clientCcs = 0, serverCcs = 0;

        void output(const Packet *p, bool client, int limit)
        {
            require(p->getByteLength() <= limit && !findChunk<inet::dtls::DtlsCiphertextHeader>(p), "legacy UDP budget and header");
            auto r = findChunk<inet::dtls::DtlsPlaintextHeader>(p);
            if (r && r->getContentType() == 20)
                ++(client ? clientCcs : serverCcs);
        }
    };
    auto trace = std::make_shared<Trace>();
    // A throwing event filter is a nonmatch. Turn any failed observation
    // into a forbidden event so the guard cannot silently skip a bad fragment.
    enum Direction { CLIENT_SEND, SERVER_RECEIVE, SERVER_SEND };
    auto invalid = [trace, limit](Direction direction) {
        return [=](const MatchContext& c) {
            auto p = c.event.packet;
            try {
                auto h = findChunk<inet::dtls::DtlsHandshakeHeader>(p);
                if (direction != SERVER_RECEIVE)
                    trace->output(p, direction == CLIENT_SEND, limit);
                if (direction == SERVER_SEND) {
                    if (handshake(c, 3))
                        trace->challenged = true;
                    if (handshake(c, 2)) {
                        if (auto hello = findChunk<inet::tls::TlsServerHello>(p)) {
                            require(trace->reply.bytes.empty(), "one complete ServerHello");
                            Packet body("server-hello", hello);
                            trace->reply.bytes = body.peekDataAsBytes()->getBytes();
                            trace->reply.total = h->getMessageLength();
                            require(!h->getFragmentOffset() && h->getFragmentLength() == trace->reply.total,
                                    "complete ServerHello header");
                        }
                        else
                            trace->reply.append(p, limit);
                    }
                }
                else if (handshake(c, 1) && h->getMessageSequence() == 0)
                    (direction == CLIENT_SEND ? trace->sent : trace->received).append(p, limit);
                else if (direction == SERVER_RECEIVE && handshake(c, 1) && h->getMessageSequence() == 1) {
                    require(trace->challenged, "retry follows HelloVerifyRequest");
                    trace->retry.append(p, limit);
                }
                else if (direction == SERVER_RECEIVE && handshake(c, 16) && trace->challenged)
                    trace->exchange.append(p, limit);
                return false;
            }
            catch (const std::exception&) {
                return true;
            }
        };
    };
    return ProtocolTest(name)
        .meanwhile(never(on("host1.app[0].dtls").signal("packetSentToLower").filterEvent(invalid(CLIENT_SEND)).within(5)))
        .meanwhile(never(on("host2.app[0].dtls").signal("packetReceivedFromLower").filterEvent(invalid(SERVER_RECEIVE)).within(5)))
        .meanwhile(never(on("host2.app[0].dtls").signal("packetSentToLower").filterEvent(invalid(SERVER_SEND)).within(5)))
        .unordered({
            on("host1.app[0].driver").signal("controlStateChanged").filterValue(DtlsTestDriver::ESTABLISHED).within(3),
            on("host2.app[0].driver").signal("controlStateChanged").filterValue(DtlsTestDriver::ESTABLISHED).within(3)
        })
        .act(action().run<DtlsTestDriver>("host1.app[0].driver", [=](DtlsTestDriver& app) {
            require(trace->sent.parts > 1 && trace->received.parts > 1 && trace->sent.bytes == trace->received.bytes &&
                    trace->sent.total == trace->received.total && trace->challenged == challenge, "matching initial fragments and cookie policy");
            if (challenge) {
                // A cookie challenge can interrupt the first offer. The legacy
                // ClientKeyExchange carries the full PSK identity in this run.
                const auto& key = trace->exchange.bytes;
                require(trace->retry.complete() && trace->exchange.complete() && key.size() == identity.size() + 2 &&
                        key[0] * 256 + key[1] == identity.size() && std::equal(identity.begin(), identity.end(), key.begin() + 2),
                        "complete retry and expected legacy PSK identity");
            }
            else {
                require(trace->sent.complete() && trace->received.complete(), "complete initial ClientHello");
                checkInitialOffer(trace->received.bytes, identity);
            }
            const auto& reply = trace->reply.bytes;
            const uint8_t sentinel[] = {'D','O','W','N','G','R','D',1};
            require(reply.size() == trace->reply.total && reply.size() >= 34 && reply[0] == 0xfe && reply[1] == 0xfd &&
                    !std::equal(std::begin(sentinel), std::end(sentinel), reply.begin() + 26), "DTLS 1.2-only server reply");
            require(trace->clientCcs == 1 && trace->serverCcs == 1 && app.establishedAt < SimTime(1) &&
                    app.maximumDatagramSize() == limit - 37 && app.establishedCount == 1, "legacy changeover and payload budget");
            app.sendMarker(111, 16);
        }))
        .once(on("host2.app[0].driver").signal("packetSentToUpper").within(1))
        .act(action().run<DtlsTestDriver>("host2.app[0].driver", [](DtlsTestDriver& app) {
            require(app.receivedMarkers == std::vector<int>{111} && !app.errorCount, "forward delivery");
            app.sendMarker(112, 16);
        }))
        .once(on("host1.app[0].driver").signal("packetSentToUpper").within(1))
        .act(action().run<DtlsTestDriver>("host1.app[0].driver", [](DtlsTestDriver& app) {
            require(app.receivedMarkers == std::vector<int>{112} && !app.errorCount, "return delivery");
        }));
}

} // namespace inet::protocoltest::dtls

#endif
