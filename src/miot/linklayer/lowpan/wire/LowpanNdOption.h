// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_LOWPANNDOPTION_H
#define __MIOT_LOWPANNDOPTION_H

#include "inet/networklayer/icmpv6/Ipv6NdMessage_m.h"

namespace inet {

// INET 4.8 uses an unfixed enum for its known option types. Keep extension
// codes in a full wire octet instead of casting them outside the enum range.
class LowpanNdOption : public Ipv6NdOption
{
  private:
    uint8_t wireType;

  public:
    explicit LowpanNdOption(uint8_t type) : wireType(type) {}
    LowpanNdOption(uint8_t type, const Ipv6NdOption& fields) : Ipv6NdOption(fields), wireType(type) {}
    virtual LowpanNdOption *dup() const override { return new LowpanNdOption(*this); }
    uint8_t getWireType() const { return wireType; }
};

inline uint8_t getNdOptionType(const Ipv6NdOption *option)
{
    auto extension = dynamic_cast<const LowpanNdOption *>(option);
    return extension ? extension->getWireType() : static_cast<uint8_t>(option->getType());
}

} // namespace inet
#endif
