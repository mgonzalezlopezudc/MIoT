// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSRETRYCHECKS_H
#define __INET_PROTOCOLTEST_DTLS_DTLSRETRYCHECKS_H

#include "DtlsHelloChecks.h"

namespace inet::protocoltest::dtls {

inline DtlsHelloChecks::Bytes retryCookie(const MatchContext& c)
{
    // RFC 8446 section 4.1.3 distinguishes HelloRetryRequest from ServerHello.
    static constexpr uint8_t random[] = {
        0xcf, 0x21, 0xad, 0x74, 0xe5, 0x9a, 0x61, 0x11, 0xbe, 0x1d, 0x8c, 0x02, 0x1e, 0x65, 0xb8, 0x91,
        0xc2, 0xa2, 0x11, 0x16, 0x7a, 0xbb, 0x8c, 0x5e, 0x07, 0x9e, 0x09, 0xe2, 0xc8, 0xa8, 0x33, 0x9c
    };
    auto hello = findChunk<inet::tls::TlsServerHello>(c.event.packet);
    require(handshake(c, 2) && hello && hello->getRandomArraySize() == sizeof(random), "expected a retry random");
    for (size_t i = 0; i < sizeof(random); ++i)
        require(hello->getRandom(i) == random[i], "expected HelloRetryRequest");
    auto version = DtlsHelloChecks::extension(*hello, 43);
    require(version && *version == DtlsHelloChecks::Bytes{0xfe, 0xfc}, "retry selects DTLS 1.3");
    auto cookie = DtlsHelloChecks::extension(*hello, 44);
    require(cookie && cookie->size() > 2 && (*cookie)[0] * 256 + (*cookie)[1] == cookie->size() - 2,
            "nonempty length-prefixed cookie");
    return *cookie;
}

} // namespace inet::protocoltest::dtls

#endif
