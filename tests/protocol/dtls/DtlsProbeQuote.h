// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_PROBEQUOTE_H
#define __INET_PROTOCOLTEST_DTLS_PROBEQUOTE_H

#include "DtlsHeartbeatTestUtils.h"
#include "inet/networklayer/ipv4/IcmpHeader_m.h"

namespace inet::protocoltest::dtls {

// In this topology a 896-byte UDP payload exceeds the router's 828-byte MTU.
// Match ICMP feedback to the actual IPv4 identification field at client egress.
struct DtlsProbeQuote {
    struct Attempt {
        uint16_t identification;
        uint64_t number;
        simtime_t sent;
    };
    std::vector<Attempt> attempts;
    size_t matches = 0;
    int incomplete = 0;

    static uint64_t recordNumber(const Packet *packet)
    {
        if (auto h = findChunk<inet::dtls::Dtls12CidHeader>(packet))
            return h->getSequenceNumber();
        auto h = findChunk<inet::dtls::DtlsCiphertextHeader>(packet);
        require(h != nullptr, "expected DTLS record number");
        return h->getSequenceNumber();
    }

    bool sent(const MatchContext& c)
    {
        auto packet = c.event.packet;
        auto udp = findChunk<UdpHeader>(packet);
        if (!udp || udp->getTotalLengthField() != B(904) || !heartbeat(c, 1))
            return false;
        ++incomplete;
        auto ip = findChunk<Ipv4Header>(packet);
        require(ip && ip->getTotalLengthField() == B(924) && udp->getSourcePort() == 4434
                && udp->getDestinationPort() == 4433, "oversized client heartbeat");
        attempts.push_back({ip->getIdentification(), recordNumber(packet), c.event.time});
        --incomplete;
        return true;
    }

    bool received(const MatchContext& c, int quotedBytes, bool delayed)
    {
        auto packet = c.event.packet;
        auto ptb = findChunk<IcmpPtb>(packet);
        if (!ptb)
            return false;
        ++incomplete;
        // Outer IPv4 (20), ICMP (8), original IPv4 (20), then the quote
        // starting at the UDP header. Eight quoted bytes leave no DTLS body.
        auto outer = packet->peekAtFront<Ipv4Header>();
        auto ip = packet->peekDataAt<Ipv4Header>(B(28));
        auto udp = packet->peekDataAt<UdpHeader>(B(48));
        require(outer->getHeaderLength() == B(20) && ptb->getChunkLength() == B(8)
                && ptb->getType() == 3 && ptb->getCode() == 4 && ptb->getMtu() == 828
                && packet->getDataLength() == B(48 + quotedBytes), "expected IPv4 Packet Too Big quote size");
        require(ip->getHeaderLength() == B(20) && ip->getTotalLengthField() == B(924)
                && udp->getTotalLengthField() == B(904) && udp->getSourcePort() == 4434
                && udp->getDestinationPort() == 4433, "original client probe dimensions");
        size_t index = delayed ? 0 : matches;
        require(index < attempts.size() && ip->getIdentification() == attempts[index].identification,
                "quote corresponds to the expected client datagram");
        if (quotedBytes > 8)
            require(recordNumber(packet) == attempts[index].number, "quoted DTLS record number");
        if (delayed)
            require(attempts.size() >= 2 && attempts.back().number != attempts.front().number
                    && attempts.back().sent < c.event.time && c.event.time - attempts.front().sent >= SimTime(1400, SIMTIME_MS),
                    "first quote must arrive after a new record was sent");
        ++matches;
        --incomplete;
        return true;
    }
};

inline std::vector<uint8_t> heartbeatPayload(const MatchContext& c)
{
    auto body = findChunk<inet::dtls::DtlsHeartbeat>(c.event.packet);
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < body->getPayloadArraySize(); ++i)
        bytes.push_back(body->getPayload(i));
    return bytes;
}

} // namespace inet::protocoltest::dtls

#endif
