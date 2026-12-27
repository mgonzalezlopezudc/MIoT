// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_DTLS_PATHMTUCHECKS_H
#define __INET_PROTOCOLTEST_DTLS_PATHMTUCHECKS_H

#include "DtlsHeartbeatTestUtils.h"

namespace inet::protocoltest::dtls {

// The pair has one DTLS socket on each host and no other UDP traffic.
struct Ipv4Datagrams {
    std::vector<int> sent, observed;

    void recordFrame(const Packet *packet, int sourcePort)
    {
        auto ip = findChunk<Ipv4Header>(packet);
        if (!ip || ip->getProtocolId() != IP_PROT_UDP)
            return;
        // Record failure before looking for a UDP header. A later fragment
        // need not contain one, and a filter exception alone cannot fail a test.
        observed.push_back(-1);
        if (!ip->getDontFragment() || ip->getMoreFragments() || ip->getFragmentOffset() != 0)
            return;
        auto udp = findChunk<UdpHeader>(packet);
        if (udp && udp->getSourcePort() == sourcePort && ip->getTotalLengthField() == ip->getHeaderLength() + udp->getTotalLengthField())
            observed.back() = (udp->getTotalLengthField() - B(8)).get();
    }

    bool matches() const { return !sent.empty() && sent == observed; }
};

// Each endpoint owns its own handle and callback history. Only inspect the
// suffix recorded after both endpoints have reached their original budgets.
struct MigrationBudget {
    size_t start = 0;
    DtlsTestDriver::AssociationId handle = 0;

    void snapshot(DtlsTestDriver& app, size_t original)
    {
        require(app.maximumDatagramSize() == original && !app.maximumDatagramSizes.empty()
                && app.maximumDatagramSizes.back() == original, "old path budget before migration");
        start = app.maximumDatagramSizes.size();
        handle = app.lastHandle();
        require(handle != 0, "established handle before migration");
    }

    void check(DtlsTestDriver& app, size_t base, size_t ceiling) const
    {
        const auto& sizes = app.maximumDatagramSizes;
        require(app.lastHandle() == handle && sizes.size() >= start + 2 && sizes[start] == base
                && sizes.back() == ceiling && app.maximumDatagramSize() == ceiling,
                "new path must start at base before confirming its own ceiling");
        for (size_t i = start; i < sizes.size(); ++i)
            require(app.maximumDatagramHandles.at(i) == handle && sizes[i] >= base && sizes[i] <= ceiling,
                    "budget update on the original handle within the new path range");
    }
};

} // namespace inet::protocoltest::dtls

#endif
