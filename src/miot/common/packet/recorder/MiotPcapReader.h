// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_MIOTPCAPREADER_H
#define __MIOT_MIOTPCAPREADER_H

#include "inet/common/packet/recorder/PcapReader.h"

namespace inet {

// Opt-in reader for classic, microsecond PCAP from INET 4.8. The caller
// owns each returned packet. Incomplete chunks contain only captured bytes.
class INET_API MiotPcapReader final : public PcapReader
{
  public:
    MiotPcapReader() = default;
    MiotPcapReader(const MiotPcapReader&) = delete;
    MiotPcapReader& operator=(const MiotPcapReader&) = delete;
    ~MiotPcapReader() { closePcap(); }

    std::pair<PcapRecordTime, Packet *> readPacket() override;
};

} // namespace inet

#endif
