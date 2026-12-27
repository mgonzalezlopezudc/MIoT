// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSTICKETCHECKS_H
#define __INET_PROTOCOLTEST_DTLS_DTLSTICKETCHECKS_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

struct DtlsTicketChecks {
    using Bytes = std::vector<uint8_t>;

    static Bytes issued(const Packet *packet)
    {
        auto ticket = findChunk<inet::tls::TlsNewSessionTicket>(packet);
        require(ticket && ticket->getTicketArraySize() == 16, "expected a 16-byte ticket");
        Bytes result;
        for (size_t i = 0; i < 16; ++i)
            result.push_back(ticket->getTicket(i));
        return result;
    }

    template<typename Hello>
    static size_t extension(const Hello& hello, int type, size_t length)
    {
        size_t start = 0;
        for (size_t i = 0; i < hello.getExtensionsArraySize();) {
            require(i + 4 <= hello.getExtensionsArraySize(), "truncated extension header");
            int current = (hello.getExtensions(i) << 8) | hello.getExtensions(i + 1);
            size_t size = (hello.getExtensions(i + 2) << 8) | hello.getExtensions(i + 3);
            i += 4;
            require(i + size <= hello.getExtensionsArraySize(), "truncated extension data");
            if (current == type) {
                require(!start && size == length, "expected one extension of the configured size");
                start = i;
            }
            i += size;
        }
        require(start != 0, "missing hello extension");
        return start;
    }

    template<typename Hello>
    static unsigned word(const Hello& hello, size_t i)
    {
        return (hello.getExtensions(i) << 8) | hello.getExtensions(i + 1);
    }

    // One 16-byte identity, four bytes of age and one binder (RFC 8446 §4.2.11).
    static size_t checkOffer(const inet::dtls::DtlsClientHello& hello, const Bytes& expected, unsigned binderLength)
    {
        size_t i = extension(hello, 41, 27 + binderLength);
        require(word(hello, i) == 22 && word(hello, i + 2) == 16 && expected.size() == 16,
                "expected one ticket identity");
        for (size_t j = 0; j < expected.size(); ++j)
            require(hello.getExtensions(i + 4 + j) == expected[j], "unexpected ticket identity");
        require(word(hello, i + 24) == 1 + binderLength && hello.getExtensions(i + 26) == binderLength,
                "expected one binder of the configured size");
        return i + 4;
    }

    // Each profile offers a single group. Compare framing and lengths only.
    template<typename Hello>
    static void checkShare(const Hello& hello, bool client, unsigned group)
    {
        unsigned length = group == 29 ? 32 : 65;
        size_t i = extension(hello, 51, length + (client ? 6 : 4));
        if (client) {
            require(word(hello, i) == length + 4, "expected one client key share");
            i += 2;
        }
        require(word(hello, i) == group && word(hello, i + 2) == length, "unexpected key share group or size");
    }

    static void checkClient(const Packet *packet, const Bytes& expected, unsigned binderLength, unsigned group)
    {
        auto hello = findChunk<inet::dtls::DtlsClientHello>(packet);
        require(hello != nullptr, "expected ClientHello");
        checkOffer(*hello, expected, binderLength);
        require(word(*hello, extension(*hello, 45, 2)) == 0x0101, "expected psk_dhe_ke only");
        checkShare(*hello, true, group);
    }

    static void checkServer(const Packet *packet, unsigned suite, unsigned group)
    {
        auto hello = findChunk<inet::tls::TlsServerHello>(packet);
        require(hello && hello->getCipherSuite() == suite, "unexpected ServerHello suite");
        require(word(*hello, extension(*hello, 41, 2)) == 0, "expected selected_identity zero");
        checkShare(*hello, false, group);
    }
};

} // namespace inet::protocoltest::dtls

#endif
