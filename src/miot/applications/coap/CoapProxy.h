// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_COAP_COAPPROXY_H
#define __INET_COAP_COAPPROXY_H

#include "miot/applications/coap/CoapEndpointBase.h"

namespace inet { namespace coap {

// Separate message IDs and tokens on each leg. Blockwise transfers
// preserve block boundaries, while subscriptions retain their token mapping.
class INET_API CoapProxy : public CoapEndpointBase
{
  protected:
    struct Downstream {
        CoapPeerEndpoint peer;
        std::vector<uint8_t> token;
        std::string key;
        bool confirmable = false;
        uint8_t method = COAP_CODE_GET;
        uint64_t cacheGeneration = 0;
        bool block = false;
        int observe = -1;
        std::vector<uint8_t> upstreamToken, validator;
        CoapPeerEndpoint upstream;
        uint32_t lastSerial = 0;
        simtime_t lastNotification;
    };
    struct Cached {
        Ptr<const CoapHeader> header;
        std::vector<uint8_t> payload;
        simtime_t expires;
    };
    std::map<uint64_t, Downstream> requests;
    std::map<std::vector<uint8_t>, Downstream> observations;
    bool handleUnsolicitedResponse(const CoapPeerEndpoint&, bool, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&) override;
    std::map<std::string, Cached> cache;
    uint64_t cacheGeneration = 0;
    // Keep an endpoint's suffix stable across blocks, even when tokens change.
    std::map<CoapPeerEndpoint, uint32_t> uploadClients;
    uint32_t nextUploadClient = 0;
    std::string upstreamAddress;
    int upstreamPort = 5683;
    bool forwardMode = false;
    bool cacheEnabled = true;
    int maxCacheEntries = 64;

    virtual void parseAndValidateParameters() override;
    virtual void handleInboundRequest(const CoapPeerEndpoint&, bool, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&) override;
    virtual void onRequestCompleted(uint64_t, const CoapPeerEndpoint&, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&) override;
    virtual void onRequestFailed(uint64_t, const char *, uint8_t) override;
    virtual void onRequestAborted(uint64_t) override;
    virtual void onEndpointStop() override;
    virtual void onEndpointCrash() override;
    void respond(const Downstream&, uint8_t, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&, int64_t = -1);
};
}}
#endif
