// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/coap/CoapForwardProxyClient.h"

#include "inet/networklayer/common/L3AddressResolver.h"

namespace inet {
namespace coap {

Define_Module(CoapForwardProxyClient);

uint64_t CoapForwardProxyClient::submitConfiguredRequest()
{
    CoapOption proxy;
    proxy.setNumber(COAP_OPT_PROXY_URI);
    proxy.setValueArraySize(requestUri.size());
    for (size_t i = 0; i < requestUri.size(); ++i)
        proxy.setValue(i, requestUri[i]);
    auto peer = L3AddressResolver().resolve(peerAddressStr.c_str());
    if (observeOption && requestMethodCode == COAP_CODE_GET)
        return subscribeObserve(peer, peerPort, "/", confirmable, acceptFormat, {proxy});
    return submitCoapRequest(peer, peerPort, requestMethodCode, confirmable, "/", requestBodyBytes,
            contentFormat, acceptFormat, {proxy});
}

} // namespace coap
} // namespace inet
