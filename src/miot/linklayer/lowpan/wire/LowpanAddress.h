// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_LOWPANADDRESS_H
#define __INET_LOWPANADDRESS_H

#include "inet/common/INETDefs.h"

namespace inet {

/** Native IEEE 802.15.4 address; PAN scope is carried separately by the link metadata. */
class INET_API LowpanAddress
{
  public:
    enum Mode : int { UNSPECIFIED = 0, SHORT = 2, EXTENDED = 3 };

  protected:
    Mode mode = UNSPECIFIED;
    uint64_t value = 0;

  public:
    LowpanAddress() = default;
    LowpanAddress(Mode mode, uint64_t value);
    explicit LowpanAddress(const char *text);
    Mode getMode() const { return mode; }
    uint64_t getInt() const { return value; }
    bool isUnspecified() const { return mode == UNSPECIFIED; }
    bool isBroadcast() const { return mode == SHORT && value == 0xffff; }
    std::string str() const;
    bool operator==(const LowpanAddress& other) const { return mode == other.mode && value == other.value; }
    bool operator!=(const LowpanAddress& other) const { return !(*this == other); }
    bool operator<(const LowpanAddress& other) const { return mode != other.mode ? mode < other.mode : value < other.value; }
};

inline std::ostream& operator<<(std::ostream& stream, const LowpanAddress& address) { return stream << address.str(); }
void INET_API doParsimPacking(cCommBuffer *buffer, const LowpanAddress& address);
void INET_API doParsimUnpacking(cCommBuffer *buffer, LowpanAddress& address);

} // namespace inet

#endif
