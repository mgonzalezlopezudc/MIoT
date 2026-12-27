// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSHELLOCHECKS_H
#define __INET_PROTOCOLTEST_DTLS_DTLSHELLOCHECKS_H

#include "DtlsTestUtils.h"
#include <optional>

namespace inet::protocoltest::dtls {

struct DtlsHelloChecks {
    using Bytes = std::vector<uint8_t>;

    // Distinguish an empty indication (such as early_data) from no extension.
    template<typename Hello>
    static std::optional<Bytes> extension(const Hello& hello, int type)
    {
        std::optional<Bytes> value;
        for (size_t i = 0; i < hello.getExtensionsArraySize();) {
            require(i + 4 <= hello.getExtensionsArraySize(), "truncated extension header");
            int current = (hello.getExtensions(i) << 8) | hello.getExtensions(i + 1);
            size_t length = (hello.getExtensions(i + 2) << 8) | hello.getExtensions(i + 3);
            i += 4;
            require(i + length <= hello.getExtensionsArraySize(), "truncated extension body");
            if (current == type) {
                require(!value, "duplicate requested extension");
                value.emplace();
                for (size_t j = 0; j < length; ++j)
                    value->push_back(hello.getExtensions(i + j));
            }
            i += length;
        }
        return value;
    }

    // The ticket may precede an external PSK in the same offer.
    static Bytes firstIdentity(const inet::dtls::DtlsClientHello& hello)
    {
        auto offer = extension(hello, 41);
        require(offer && offer->size() >= 4, "missing PSK offer");
        size_t identities = ((*offer)[0] << 8) | (*offer)[1];
        size_t length = ((*offer)[2] << 8) | (*offer)[3];
        require(length && length + 6 <= identities && 2 + identities <= offer->size(), "invalid first PSK identity");
        return Bytes(offer->begin() + 4, offer->begin() + 4 + length);
    }

    template<typename Hello>
    static Bytes receiveCid(const Hello& hello)
    {
        auto cid = extension(hello, 54);
        require(cid && cid->size() == 9 && cid->front() == 8, "expected eight-byte receive CID");
        return Bytes(cid->begin() + 1, cid->end());
    }
};

} // namespace inet::protocoltest::dtls

#endif
