// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_DTLSRECORDBYTES_H
#define __MIOT_DTLSRECORDBYTES_H

#include "inet/common/packet/Packet.h"

namespace inet::dtls {

// Simulation-only representation for links that consume octets. The content
// is visible. The marker and CRC detect format mismatches and transmission
// errors. They provide no authentication or confidentiality.
class DtlsRecordBytes
{
  public:
    static void appendTag(Packet *packet);
    static bool hasValidTag(const Packet *packet);
};

} // namespace inet::dtls
#endif
