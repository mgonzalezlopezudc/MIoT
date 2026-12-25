// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_LOWPANADDRESSVALIDITY_H
#define __MIOT_LOWPANADDRESSVALIDITY_H

#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"

namespace inet { namespace lowpan {

// An expiry time of zero represents an address without a lifetime limit.
inline bool hasValidAddress(const Ipv6InterfaceData *data, const Ipv6Address& address, simtime_t now)
{
    for (int i = 0; i < data->getNumAddresses(); ++i)
        if (data->getAddress(i) == address && (data->getAddressExpiryTime(i) == SIMTIME_ZERO || data->getAddressExpiryTime(i) > now))
            return true;
    return false;
}

} } // namespace inet::lowpan
#endif
