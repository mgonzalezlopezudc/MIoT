// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef INET_PROTOCOLTEST_DTLSOFFERCHECKS_H
#define INET_PROTOCOLTEST_DTLSOFFERCHECKS_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

// Use in verdict-bearing actions or assertions. An exception in a packet
// filter can be treated as a non-match by the protocol test framework.
inline std::vector<uint8_t> offeredExtension(const inet::dtls::DtlsClientHello& hello, int type)
{
    std::vector<uint8_t> bytes;
    bool found = false;
    for (size_t i = 0; i < hello.getExtensionsArraySize();) {
        require(i + 4 <= hello.getExtensionsArraySize(), "complete extension header");
        int current = (hello.getExtensions(i) << 8) | hello.getExtensions(i + 1);
        size_t length = (hello.getExtensions(i + 2) << 8) | hello.getExtensions(i + 3);
        i += 4;
        require(i + length <= hello.getExtensionsArraySize(), "complete extension body");
        if (current == type) {
            require(!found, "unique requested extension");
            found = true;
            for (size_t j = 0; j < length; ++j)
                bytes.push_back(hello.getExtensions(i + j));
        }
        i += length;
    }
    require(found, "requested extension present");
    return bytes;
}

inline bool offersFirstIdentity(const inet::dtls::DtlsClientHello& hello, const std::vector<uint8_t>& ticket)
{
    auto bytes = offeredExtension(hello, 41);
    if (bytes.size() < 4 || ticket.empty())
        return false;
    size_t listSize = (bytes[0] << 8) | bytes[1];
    size_t idSize = (bytes[2] << 8) | bytes[3];
    return listSize + 2 <= bytes.size() && listSize >= 2 + idSize + 4 &&
           idSize == ticket.size() && std::equal(ticket.begin(), ticket.end(), bytes.begin() + 4);
}

} // namespace inet::protocoltest::dtls
#endif
