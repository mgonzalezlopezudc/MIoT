// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include "Rule30.h"
#include "miot/linklayer/lorawan/LoRaWan.h"

namespace inet::schc {
inline Context configuredContext(omnetpp::cComponent& owner)
{
    auto rules = owner.par("rules").stdstringValue();
    auto devEui = owner.par("iidDevEui").stdstringValue();
    auto appSKey = owner.par("iidAppSKey").stdstringValue();
    if (devEui.empty() && appSKey.empty())
        return rules.empty() ? defaultContext() : Context::parse(rules);
    if (!rules.empty())
        throw omnetpp::cRuntimeError("SCHC session IID parameters cannot override explicit rules");
    if (devEui.size() != 16 || appSKey.size() != 32)
        throw omnetpp::cRuntimeError("Set both iidDevEui (16 hex digits) and iidAppSKey (32 hex digits)");
    return Context({sessionRule(lorawan::fromHex(devEui), lorawan::fromHex(appSKey))});
}
} // namespace inet::schc
