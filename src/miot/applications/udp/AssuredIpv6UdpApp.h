// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_ASSUREDIPV6UDPAPP_H
#define __MIOT_ASSUREDIPV6UDPAPP_H

#include "inet/applications/udpapp/UdpBasicApp.h"

namespace inet::miot {

class AssuredIpv6UdpApp : public UdpBasicApp
{
  protected:
    void processStart() override;
    void sendPacket() override;
};

}
#endif
