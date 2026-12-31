// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANNATIVELINKDOMAIN_H
#define __INET_LOWPANNATIVELINKDOMAIN_H
#include "inet/common/SimpleModule.h"
#include "miot/linklayer/lowpan/wire/LowpanAddress.h"
#include "inet/networklayer/common/NetworkInterface.h"
#include "inet/networklayer/contract/ipv6/Ipv6Address.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
namespace inet { namespace lowpan {
class INET_API LowpanNativeLinkDomain : public SimpleModule
{
  public:
    struct Peer {
        NetworkInterface *networkInterface = nullptr;
        physicallayer::IRadio *radio = nullptr;
        LowpanAddress address;
        simtime_t maximumPropagationDelay = SIMTIME_ZERO;
    };
    struct DynamicNeighbor {
        LowpanAddress address;
        simtime_t validUntil;
        const cObject *owner = nullptr;
    };
  protected:
    uint16_t panId = 0xffff;
    const physicallayer::IRadioMedium *medium = nullptr;
    std::map<int, Peer> peers;
    bool fixedPropagationReady = false;
    std::map<std::pair<int, Ipv6Address>, LowpanAddress> neighbors;
    std::map<std::pair<int, Ipv6Address>, DynamicNeighbor> dynamicNeighbors;
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    void validateParticipants(cModule *module) const;
  public:
    uint16_t getPanId() const { return panId; }
    const Peer& getPeer(const NetworkInterface *networkInterface) const;
    const LowpanAddress *resolveNeighbor(int interfaceId, const Ipv6Address& nextHop) const;
    const LowpanAddress *resolveStaticNeighbor(int interfaceModuleId, const Ipv6Address& nextHop) const;
    // Interface keys are module IDs, not IPv6 InterfaceReq/InterfaceInd IDs.
    bool installDynamicNeighbor(int interfaceModuleId, const Ipv6Address& nextHop,
            const LowpanAddress& address, simtime_t validUntil, const cObject *owner);
    bool removeDynamicNeighbor(int interfaceModuleId, const Ipv6Address& nextHop, const cObject *owner);
    bool contains(const LowpanAddress& address) const;
    simtime_t getMaximumPropagationDelay(const NetworkInterface *sender) const;
};
} }
#endif
