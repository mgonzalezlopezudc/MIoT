// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef MIOT_APPLICATIONS_DELIVEREDPAYLOAD_H
#define MIOT_APPLICATIONS_DELIVEREDPAYLOAD_H

#include <cstdint>
#include <vector>
#include <omnetpp.h>

namespace inet {

// Opt-in application evidence. A separator also identifies empty and same-time deliveries.
inline void emitDeliveredPayload(omnetpp::cComponent& source, const std::vector<uint8_t>& bytes)
{
    static const auto signal = omnetpp::cComponent::registerSignal("deliveredOctet");
    if (source.hasListeners(signal)) {
        source.emit(signal, -1L);
        for (auto byte : bytes)
            source.emit(signal, static_cast<long>(byte));
    }
}

} // namespace inet

#endif
