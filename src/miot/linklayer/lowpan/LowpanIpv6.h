// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANIPV6_H
#define __INET_LOWPANIPV6_H

#include <map>
#include <memory>
#include <tuple>

#include "inet/common/packet/ReassemblyBuffer.h"
#include "inet/networklayer/ipv6/Ipv6.h"

namespace inet { namespace lowpan {

// Native next-hop resolution is performed by the adaptation link contract.
class INET_API LowpanIpv6 : public Ipv6
{
  public:
    ~LowpanIpv6() override;
    bool isNativeSourceUsable(NetworkInterface *interface, const Ipv6Address& source) const;
    bool hasPolicyHooks() const { return !hooks.empty(); }
  protected:
    struct Assembly {
        ReassemblyBuffer data;
        std::unique_ptr<Packet> first;
        simtime_t deadline;
    };
    using FragmentKey = std::tuple<Ipv6Address, Ipv6Address, uint32_t>;
    std::map<FragmentKey, Assembly> assemblies;
    cMessage *expiry = nullptr;
    void clearAssemblies();
    void flush() override;
    void handleMessageWhenUp(cMessage *msg) override;
    Packet *reassemble(Packet *packet, b offset, const Ipv6FragmentHeader& fragment);

    Ipv6Address fragmentNextHop;
    uint8_t threadMplSequence = 0;
    std::map<std::pair<Ipv6Address, uint8_t>, simtime_t> threadMplSeen;
    std::map<std::pair<Ipv6Address, uint8_t>, simtime_t> rplMplSeen;
    uint8_t rplMplSequence = 0;
    bool rememberRplMpl(const Ipv6Address& source, uint8_t sequence);
    bool rememberThreadMpl(const Ipv6Address& source, uint8_t sequence);
    bool isThreadMplInterface(const NetworkInterface *interface) const;
    virtual void routeMulticastPacket(Packet *packet, const NetworkInterface *destIE,
            const NetworkInterface *fromIE, bool fromHL) override;
    bool isNativeNdControl(const Packet *packet) const;
    virtual void resolveMACAddressAndSendPacket(Packet *packet, int interfaceId, Ipv6Address nextHop, bool fromHL) override;
    virtual void routePacket(Packet *packet, const NetworkInterface *destIE, const NetworkInterface *fromIE,
            Ipv6Address requestedNextHopAddress, bool fromHL) override;
    virtual void fragmentAndSend(Packet *packet) override;
    virtual void sendDatagramToOutput(Packet *packet, const NetworkInterface *destIE, const MacAddress& macAddr) override;
    virtual void localDeliver(Packet *packet) override;
    virtual void localDeliverFinish(Packet *packet) override;
    virtual void handleReceivedIcmp(Packet *packet) override;
};

} } // namespace inet::lowpan
#endif
