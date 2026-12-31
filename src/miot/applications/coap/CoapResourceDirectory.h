// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_COAP_COAPRESOURCEDIRECTORY_H
#define __INET_COAP_COAPRESOURCEDIRECTORY_H
#include "miot/applications/coap/CoapServer.h"
namespace inet { namespace coap {
class INET_API CoapResourceDirectory : public CoapServer
{
  protected:
    using Attributes = std::map<std::string, std::vector<std::string>>;
    struct Link {
        std::string target, attributes, type, interfaceName;
    };
    struct Registration {
        std::string endpoint, sector, base;
        Attributes attributes;
        std::vector<Link> links;
        simtime_t expires;
        uint32_t lifetime;
        CoapPeerEndpoint owner;
    };
    std::map<std::string, Registration> registrations;
    uint64_t nextRegistration = 1;
    int maxRegistrations = 64;
    int maxRegistrationBytes = 1024;
    virtual void parseAndValidateParameters() override;
    virtual void handleInboundRequest(const CoapPeerEndpoint&, bool, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&) override;
    virtual void onEndpointStop() override;
    virtual void onEndpointCrash() override;
};
}}
#endif
