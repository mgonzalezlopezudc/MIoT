// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_DTLSAUTHRESPONSE_H
#define __INET_PROTOCOLTEST_DTLS_DTLSAUTHRESPONSE_H

#include "DtlsTestUtils.h"

namespace inet::protocoltest::dtls {

// Compare typed Certificate fields on both sides of the tap.
struct DtlsAuthResponse {
    std::vector<uint8_t> context;
    std::vector<uint8_t> list;

    bool request(const Packet *packet)
    {
        auto request = findChunk<inet::tls::TlsCertificateRequest>(packet);
        if (!request || !request->getRequestContextArraySize())
            return false;
        for (size_t i = 0; i < request->getRequestContextArraySize(); ++i)
            context.push_back(request->getRequestContext(i));
        return true;
    }

    bool matches(const Packet *packet) const
    {
        auto cert = findChunk<inet::tls::TlsCertificate>(packet);
        if (!cert || context.empty() || cert->getRequestContextArraySize() != context.size() ||
                cert->getCertificateListArraySize() != list.size())
            return false;
        for (size_t i = 0; i < context.size(); ++i)
            if (cert->getRequestContext(i) != context[i])
                return false;
        for (size_t i = 0; i < list.size(); ++i)
            if (cert->getCertificateList(i) != list[i])
                return false;
        return true;
    }

    bool capture(const Packet *packet)
    {
        auto cert = findChunk<inet::tls::TlsCertificate>(packet);
        if (!cert || cert->getCertificateListArraySize() <= 3)
            return false;
        for (size_t i = 0; i < cert->getCertificateListArraySize(); ++i)
            list.push_back(cert->getCertificateList(i));
        return matches(packet);
    }
};

} // namespace inet::protocoltest::dtls

#endif
