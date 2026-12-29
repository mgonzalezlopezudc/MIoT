// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_COAP_COAPFORWARDPROXYCLIENT_H
#define __INET_COAP_COAPFORWARDPROXYCLIENT_H
#include "miot/applications/coap/CoapClient.h"
namespace inet { namespace coap {
class INET_API CoapForwardProxyClient : public CoapClient
{
  protected:
    uint64_t submitConfiguredRequest() override;
};
}}
#endif
