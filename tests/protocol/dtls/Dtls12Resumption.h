// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLS12RESUMPTION_H
#define __INET_PROTOCOLTEST_DTLS_DTLS12RESUMPTION_H

#include "DtlsHelloChecks.h"
#include "miot/transportlayer/dtls/Dtls12HelloVerifyRequest_m.h"

namespace inet::protocoltest::dtls {

struct Dtls12Resumption {
    using Bytes = DtlsHelloChecks::Bytes;
    struct Ticket {
        Bytes bytes;
        uint16_t message;
        uint64_t record;
    };

    static Ticket readTicket(const Packet *packet)
    {
        auto record = findChunk<inet::dtls::DtlsPlaintextHeader>(packet);
        auto hs = findChunk<inet::dtls::DtlsHandshakeHeader>(packet);
        auto ticket = findChunk<inet::dtls::Dtls12NewSessionTicket>(packet);
        require(record && record->getEpoch() == 0 && record->getContentType() == 22 &&
                hs && hs->getMessageType() == 4 && ticket, "expected a legacy epoch-zero ticket");
        Ticket result{{}, hs->getMessageSequence(), record->getSequenceNumber()};
        for (size_t i = 0; i < ticket->getTicketArraySize(); ++i)
            result.bytes.push_back(ticket->getTicket(i));
        return result;
    }

    int unchecked = 0;
    int done = 0, exchanges = 0, certificates = 0, changes = 0;
    std::vector<Ticket> tickets;

    bool observe(const MatchContext& c, bool server)
    {
        // A filter exception can become a non-match. Check the balance outside it.
        ++unchecked;
        auto record = findChunk<inet::dtls::DtlsPlaintextHeader>(c.event.packet);
        require(record && !findChunk<inet::dtls::DtlsCiphertextHeader>(c.event.packet), "expected legacy record");
        if (record->getContentType() == 20)
            ++changes;
        if (handshake(c, 14)) {
            require(server, "server sends ServerHelloDone");
            ++done;
        }
        if (handshake(c, 16)) {
            require(!server, "client sends ClientKeyExchange");
            ++exchanges;
        }
        if (handshake(c, 11))
            ++certificates;
        if (handshake(c, 4)) {
            auto ticket = readTicket(c.event.packet);
            require(server && ticket.bytes.size() == 16, "expected 16-byte ticket at server output");
            tickets.push_back(ticket);
        }
        --unchecked;
        return false;
    }

    void check(int full, int ccs, size_t sends) const
    {
        require(!unchecked && done == full && exchanges == full && !certificates, "unexpected PSK handshake messages");
        require(changes == ccs && tickets.size() == sends, "unexpected cipher change or ticket count");
        if (sends > 1)
            require(tickets[0].bytes != tickets[1].bytes, "expected a new ticket");
    }
};

} // namespace inet::protocoltest::dtls

#endif
