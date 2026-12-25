// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANLINKADDRESSMAP_H
#define __INET_LOWPANLINKADDRESSMAP_H

#include <map>
#include "inet/linklayer/common/MacAddress.h"
#include "miot/linklayer/lowpan/wire/LowpanAddress.h"
#include "inet/networklayer/contract/ipv6/Ipv6Address.h"

namespace inet { namespace lowpan {

/** One delivery domain's validated configuration; no address bits are truncated. */
class INET_API LowpanLinkAddressMap
{
  protected:
    std::map<LowpanAddress, MacAddress> aliases;
    std::map<MacAddress, LowpanAddress> identities;
    std::map<std::pair<int, Ipv6Address>, LowpanAddress> neighbors;

  public:
    void addPeer(const LowpanAddress& nativeAddress, const MacAddress& alias);
    void bind(int interfaceModuleId, const Ipv6Address& nextHop, const LowpanAddress& nativeAddress);
    const MacAddress *findAlias(const LowpanAddress& nativeAddress) const;
    const LowpanAddress *findIdentity(const MacAddress& alias) const;
    const LowpanAddress *findNeighbor(int interfaceModuleId, const Ipv6Address& nextHop) const;
};

} } // namespace inet::lowpan
#endif
