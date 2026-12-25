// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_LOWPANPAYLOADMAC_H
#define __MIOT_LOWPANPAYLOADMAC_H

#include "inet/linklayer/ieee802154/Ieee802154Mac.h"

namespace inet { namespace lowpan {

// The legacy MAC normally dispatches by EtherType. A dedicated LoWPAN link
// has one configured protocol and must also report the receiving address.
class LowpanPayloadMac : public Ieee802154Mac
{
  protected:
    const Protocol *upperLayerProtocol = nullptr;
    virtual void initialize(int stage) override;
    virtual void encapsulate(Packet *packet) override;
    virtual void decapsulate(Packet *packet) override;
};

} } // namespace inet::lowpan
#endif
