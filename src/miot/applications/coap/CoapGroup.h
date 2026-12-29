// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_COAP_COAPGROUP_H
#define __INET_COAP_COAPGROUP_H
#include "miot/applications/coap/CoapClient.h"
#include "miot/applications/coap/CoapServer.h"
namespace inet { namespace coap {
class INET_API CoapGroupClient : public CoapEndpointBase
{
  protected:
    cMessage *sendTimer = nullptr;
    std::string groupAddress, uri;
    int groupPort = 5683;
    simtime_t startTime;
    std::map<uint64_t, std::set<CoapPeerEndpoint>> responders;
    static simsignal_t groupResponseSignal;
    virtual void parseAndValidateParameters() override;
    virtual void onEndpointStart() override;
    virtual void onEndpointStop() override;
    virtual void onEndpointCrash() override;
    virtual void handleSubclassSelfMessage(cMessage *) override;
    virtual void handleMatchedResponse(const CoapPendingRequest&, const CoapPeerEndpoint&, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&) override;
    virtual void onRequestFailed(uint64_t, const char *, uint8_t) override;
  public:
    virtual ~CoapGroupClient();
};
class INET_API CoapGroupServer : public CoapServer
{
  protected:
    std::string groupAddress;
    simtime_t leisure;
    virtual void parseAndValidateParameters() override;
    virtual void onEndpointStart() override;
    virtual void handleInboundRequest(const CoapPeerEndpoint&, bool, const Ptr<const CoapHeader>&, const std::vector<uint8_t>&) override;
};
}}
#endif
