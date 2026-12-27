// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLS12DELIVERY_H
#define __INET_PROTOCOLTEST_DTLS_DTLS12DELIVERY_H

#include "DtlsTestUtils.h"
#include "miot/transportlayer/dtls/Dtls12HelloVerifyRequest_m.h"

namespace inet::protocoltest::dtls {

// These profiles send one record per observed packet. The typed chunks expose
// the simulated inner type, not a byte-level view of encrypted traffic.
struct Dtls12Delivery {
    int ccs = 0, finished = 0, requests = 0, done = 0, certificates = 0;
    int clientData = 0, serverData = 0;
    int unchecked = 0;

    void observe(const Packet *packet, bool useCid, bool client)
    {
        // An exception inside a pattern filter can become a non-match.
        // Only a fully checked event balances this counter.
        ++unchecked;
        auto plain = findChunk<inet::dtls::DtlsPlaintextHeader>(packet);
        auto cid = findChunk<inet::dtls::Dtls12CidHeader>(packet);
        require((plain != nullptr) != (cid != nullptr) && !findChunk<inet::dtls::DtlsCiphertextHeader>(packet),
                "expected a legacy DTLS record");
        auto epoch = plain ? plain->getEpoch() : cid->getEpoch();
        auto hs = findChunk<inet::dtls::DtlsHandshakeHeader>(packet);
        require((cid != nullptr) == (useCid && epoch != 0), "CID only for protected records of the CID profile");
        uint8_t type;
        if (cid) {
            auto inner = findChunk<inet::dtls::DtlsInnerContentType>(packet);
            require(cid->getContentType() == 25 && cid->getConnectionIdArraySize() == 8 && inner,
                    "expected tls12_cid with eight-byte CID and inner content type");
            type = inner->getContentType();
        }
        else
            type = plain->getContentType();

        if (type == 20) {
            require(plain && epoch == 0 && plain->getLength() == 1, "CCS remains in the old epoch");
            ++ccs;
        }
        if (hs) {
            require(type == 22, "handshake content type");
            auto message = hs->getMessageType();
            require(message != 8 && message != 24 && message != 26, "unexpected DTLS 1.3 message");
            if (message == 3)
                ++requests;
            if (message == 14) {
                require(hs->getMessageLength() == 0, "ServerHelloDone is empty");
                ++done;
            }
            if (message == 11)
                ++certificates;
            if (message == 20) {
                require(epoch == 1 && hs->getMessageLength() == 12, "epoch-one Finished with twelve verification bytes");
                ++finished;
            }
        }
        if (type == 23) {
            require(epoch == 1, "epoch-one application data");
            ++(client ? clientData : serverData);
        }
        --unchecked;
    }
};

inline ProtocolTest checkDtls12Delivery(const char *name, bool useCid, int expectedCertificates)
{
    auto records = std::make_shared<Dtls12Delivery>();
    auto watch = [records, useCid](const char *sender, bool client) {
        return anyNumberOfTimes(on(sender).signal("packetSentToLower").filterEvent([=](const MatchContext& c) {
            records->observe(c.event.packet, useCid, client);
            return true;
        }).within(6));
    };
    auto delivery = [](const char *receiver, uint8_t marker, int length) {
        return on(receiver).signal("packetSentToUpper").assertEvent([=](const MatchContext& c) {
            auto packet = c.event.packet;
            return packet && packet->getDataLength() == B(length)
                    && packet->peekDataAsBytes()->getBytes() == std::vector<uint8_t>(length, marker);
        }).within(1);
    };
    return ProtocolTest(name)
        .meanwhile(watch("host1.app[0].dtls", true))
        .meanwhile(watch("host2.app[0].dtls", false))
        .unordered({on("host1.app[0].driver").signal("controlStateChanged").filterValue(DtlsTestDriver::ESTABLISHED).within(3),
                    on("host2.app[0].driver").signal("controlStateChanged").filterValue(DtlsTestDriver::ESTABLISHED).within(3)})
        .act(action().run<DtlsTestDriver>("host1.app[0].driver", [=](DtlsTestDriver& app) {
            require(app.establishedCount == 1 && app.errorCount == 0 && app.maximumDatagramSize() == (useCid ? 1154 : 1163),
                    "client datagram budget for the configured profile");
            require(records->unchecked == 0 && records->ccs == 2 && records->finished == 2 && records->requests == 1
                    && records->done == 1 && records->certificates == expectedCertificates, "full handshake counts");
            app.sendMarker(101, 1100);
        }))
        .once(delivery("host2.app[0].driver", 101, 1100))
        .act(action().run<DtlsTestDriver>("host2.app[0].driver", [](DtlsTestDriver& app) {
            require(app.receivedMarkers == std::vector<int>{101} && app.establishedCount == 1 && app.errorCount == 0,
                    "one forward delivery");
            app.sendMarker(102, 700);
        }))
        .once(delivery("host1.app[0].driver", 102, 700))
        .act(action().run<DtlsTestDriver>("host1.app[0].driver", [records](DtlsTestDriver& app) {
            require(app.receivedMarkers == std::vector<int>{102} && app.errorCount == 0, "one reverse delivery");
            require(records->unchecked == 0 && records->clientData == 1 && records->serverData == 1,
                    "checked records with one application send per direction");
        }));
}

} // namespace inet::protocoltest::dtls

#endif
