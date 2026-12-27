// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSCERTIFICATEPROFILE_H
#define __INET_PROTOCOLTEST_DTLS_DTLSCERTIFICATEPROFILE_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

struct CertificateProfile {
    unsigned suite, group, scheme, signatureBytes, finishedBytes;
    bool selected = false, verified = false, finished = false;
    int message = -1;
    unsigned certificateBytes = 0, fragments = 0;

    bool matches(const inet::tls::TlsServerHello& hello) const
    {
        if (hello.getCipherSuite() != suite)
            return false;
        bool found = false;
        for (size_t i = 0; i < hello.getExtensionsArraySize();) {
            if (i + 4 > hello.getExtensionsArraySize())
                return false;
            auto read16 = [&](size_t k) { return 256 * hello.getExtensions(k) + hello.getExtensions(k + 1); };
            auto type = read16(i);
            size_t size = read16(i + 2);
            i += 4;
            if (i + size > hello.getExtensionsArraySize())
                return false;
            if (type == 51) {
                unsigned length = group == 23 ? 65 : 32;
                if (found || size != length + 4 || read16(i) != group || read16(i + 2) != length ||
                    (group == 23 && hello.getExtensions(i + 4) != 4))
                    return false;
                found = true;
            }
            i += size;
        }
        return found;
    }

    bool invalid(const Packet *p, bool fragmented)
    {
        if (p->getByteLength() > (fragmented ? 512 : 1200))
            return true;
        if (auto hello = findChunk<inet::tls::TlsServerHello>(p)) {
            if (!hasHelloExtension(*hello, 44)) {
                if (!matches(*hello))
                    return true;
                selected = true;
            }
        }
        if (auto h = findChunk<inet::dtls::DtlsHandshakeHeader>(p)) {
            if (fragmented && h->getMessageType() == 11) {
                auto part = findChunk<BytesChunk>(p);
                if (!fragments)
                    message = h->getMessageSequence();
                if (!part || !h->getFragmentLength() || h->getMessageSequence() != message ||
                    h->getMessageLength() != 521 || h->getFragmentOffset() != certificateBytes ||
                    h->getFragmentLength() != part->getBytes().size() ||
                    p->getByteLength() != 34 + h->getFragmentLength())
                    return true;
                certificateBytes += h->getFragmentLength();
                ++fragments;
                return certificateBytes > 521;
            }
        }
        if (auto cv = findChunk<inet::tls::TlsCertificateVerify>(p)) {
            if (!selected || cv->getSignatureScheme() != scheme || cv->getSignatureArraySize() != signatureBytes)
                return true;
            verified = true;
        }
        if (auto f = findChunk<inet::tls::TlsFinished>(p)) {
            if (!verified || f->getVerifyDataArraySize() != finishedBytes)
                return true;
            finished = true;
        }
        return false;
    }
};

inline ProtocolTest certificateProfiles(const char *name, bool fragmented)
{
    auto profiles = std::make_shared<std::vector<CertificateProfile>>(std::initializer_list<CertificateProfile>{
        {0x1302, 23, 0x0804, 256, 48},
        {0x1303, 29, 0x0403, 64, 32},
        {0x1301, 23, 0x0804, 256, 32}
    });
    ProtocolTest test(name);
    for (int i = 0; i < 3; ++i) {
        auto module = "host2.app[" + std::to_string(i) + "].dtls";
        test.meanwhile(never(on(module.c_str()).signal("packetSentToLower").filterEvent([=](const MatchContext& c) {
            try {
                return profiles->at(i).invalid(c.event.packet, fragmented);
            }
            catch (const std::exception&) {
                return true;
            }
        }).within(2)));
    }
    int size = fragmented ? 32 : 1178;
    auto send = [=](int i) {
        return [=](DtlsTestDriver& app) {
            const auto& profile = profiles->at(i);
            require(profile.finished && app.establishedCount == 1, "matching server selection, CertificateVerify and Finished");
            if (fragmented)
                require(profile.fragments >= 2 && profile.certificateBytes == 521, "complete fragmented server Certificate");
            else
                require(app.maximumDatagramSize() == size && !app.sendErrorCount, "expected application budget");
            app.sendMarker(51 + i, size);
        };
    };
    auto delivery = [=](int marker) {
        return [=](const MatchContext& c) {
            return c.event.packet->peekDataAsBytes()->getBytes() == std::vector<uint8_t>(size, marker);
        };
    };
    auto received = [](int marker) {
        return [=](DtlsTestDriver& app) {
            require(app.establishedCount == 1 && app.receivedMarkers == std::vector<int>{marker}, "one datagram on the expected profile");
        };
    };
    auto oversize = [=](DtlsTestDriver& app) {
        require(!app.sendErrorCount, "all in-budget sends succeeded before probing the limit");
        if (!fragmented)
            app.sendMarker(99, size + 1);
    };
    auto errors = [=](DtlsTestDriver& app) {
        require(app.sendErrorCount == int(!fragmented) && !app.errorCount && !app.closedCount, "only the oversize send fails");
        if (!fragmented)
            require(app.lastError == "DTLS application record size or epoch limit exceeded", "record limit diagnostic");
    };
    return test.act(action().after(1)
            .run<DtlsTestDriver>("host1.app[0].driver", send(0))
            .run<DtlsTestDriver>("host1.app[1].driver", send(1))
            .run<DtlsTestDriver>("host1.app[2].driver", send(2)))
        .unordered({
            on("host2.app[0].driver").signal("packetSentToUpper").assertEvent(delivery(51)).within(0.5),
            on("host2.app[1].driver").signal("packetSentToUpper").assertEvent(delivery(52)).within(0.5),
            on("host2.app[2].driver").signal("packetSentToUpper").assertEvent(delivery(53)).within(0.5)
        })
        .act(action()
            .run<DtlsTestDriver>("host1.app[0].driver", oversize)
            .run<DtlsTestDriver>("host1.app[1].driver", oversize)
            .run<DtlsTestDriver>("host1.app[2].driver", oversize))
        .act(action().after(0.1)
            .run<DtlsTestDriver>("host2.app[0].driver", received(51))
            .run<DtlsTestDriver>("host2.app[1].driver", received(52))
            .run<DtlsTestDriver>("host2.app[2].driver", received(53))
            .run<DtlsTestDriver>("host1.app[0].driver", errors)
            .run<DtlsTestDriver>("host1.app[1].driver", errors)
            .run<DtlsTestDriver>("host1.app[2].driver", errors));
}

} // namespace inet::protocoltest::dtls

#endif
