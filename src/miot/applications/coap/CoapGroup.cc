// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/coap/CoapGroup.h"

#include "inet/networklayer/common/L3AddressResolver.h"
#include "miot/applications/coap/CoapHeaderSerializer.h"

namespace inet {
namespace coap {

Define_Module(CoapGroupClient);
Define_Module(CoapGroupServer);
simsignal_t CoapGroupClient::groupResponseSignal = cComponent::registerSignal("groupResponse");

CoapGroupClient::~CoapGroupClient()
{
    cancelAndDelete(sendTimer);
}

void CoapGroupClient::parseAndValidateParameters()
{
    CoapEndpointBase::parseAndValidateParameters();
    groupAddress = par("groupAddress").stdstringValue();
    groupPort = par("groupPort");
    uri = par("requestUri").stdstringValue();
    startTime = par("startTime");
    if (isDtlsMode() || groupPort < 1 || groupPort > 65535 || startTime < SIMTIME_ZERO ||
            CoapClient::parseCoapUri(uri).hasAuthority)
        throw cRuntimeError("Invalid CoapGroupClient configuration");
    sendTimer = new cMessage("groupRequest");
}

void CoapGroupClient::onEndpointStart()
{
    scheduleAt(std::max(simTime(), startTime), sendTimer);
}

void CoapGroupClient::onEndpointStop()
{
    cancelEvent(sendTimer);
    responders.clear();
}

void CoapGroupClient::onEndpointCrash()
{
    cancelEvent(sendTimer);
    responders.clear();
}

void CoapGroupClient::handleSubclassSelfMessage(cMessage *msg)
{
    if (msg != sendTimer) {
        CoapEndpointBase::handleSubclassSelfMessage(msg);
        return;
    }
    auto group = L3AddressResolver().resolve(groupAddress.c_str());
    if (!group.isMulticast())
        throw cRuntimeError("groupAddress must be multicast");
    auto parsed = CoapClient::parseCoapUri(uri);
    CoapPeerEndpoint peer{group, groupPort, 0};
    std::vector<uint8_t> token;
    uint64_t id = 0;
    auto method = par("method").stdstringValue();
    auto body = par("body").stdstringValue();
    auto code = method == "GET" ? COAP_CODE_GET : method == "PUT" ? COAP_CODE_PUT :
                method == "POST" ? COAP_CODE_POST : COAP_CODE_DELETE;
    if ((code == COAP_CODE_GET || code == COAP_CODE_DELETE) && !body.empty())
        throw cRuntimeError("GET and DELETE group profiles require an empty body");
    if (!allocateToken(token) || !registerPendingRequest(peer, true, false, code, token, id))
        return;
    auto header = makeShared<CoapHeader>();
    header->setCode(code);
    header->setMessageType(COAP_TYPE_NON);
    header->setTokenArraySize(token.size());
    for (size_t i = 0; i < token.size(); ++i)
        header->setToken(i, token[i]);
    for (const auto& segment : parsed.pathSegments)
        addCoapOptionString(header, COAP_OPT_URI_PATH, segment);
    for (const auto& segment : parsed.querySegments)
        addCoapOptionString(header, COAP_OPT_URI_QUERY, segment);
    if (!body.empty()) addCoapOptionUint(header, COAP_OPT_CONTENT_FORMAT, 0);
    responders[id] = {};
    if (!submitOutboundMessage(peer, true, false, true, id, token, "CoapGroupRequest", header, std::vector<uint8_t>(body.begin(), body.end()))) {
        removePendingRequest(token);
        responders.erase(id);
    }
}

void CoapGroupClient::handleMatchedResponse(const CoapPendingRequest& request, const CoapPeerEndpoint& peer,
        const Ptr<const CoapHeader>& header, const std::vector<uint8_t>& payload)
{
    if (!request.peerIsMulticast) {
        CoapEndpointBase::handleMatchedResponse(request, peer, header, payload);
        return;
    }
    if (responders[request.requestId].insert(peer).second) {
        EV_INFO << "Group response from " << peer.address << ":" << peer.port << " code="
                << int(header->getCode()) << " bytes=" << payload.size() << "\n";
        emit(groupResponseSignal, 1L);
    }
}

void CoapGroupClient::onRequestFailed(uint64_t id, const char *, uint8_t)
{
    responders.erase(id);
}

void CoapGroupServer::parseAndValidateParameters()
{
    CoapServer::parseAndValidateParameters();
    groupAddress = par("groupAddress").stdstringValue();
    leisure = par("leisure");
    if (isDtlsMode() || leisure <= SIMTIME_ZERO)
        throw cRuntimeError("CoapGroupServer needs UDP and positive leisure");
}

void CoapGroupServer::onEndpointStart()
{
    CoapServer::onEndpointStart();
    auto address = L3AddressResolver().resolve(groupAddress.c_str());
    if (!address.isMulticast())
        throw cRuntimeError("groupAddress must be multicast");
    socket.joinMulticastGroup(address);
}

void CoapGroupServer::handleInboundRequest(const CoapPeerEndpoint& peer, bool multicast,
        const Ptr<const CoapHeader>& header, const std::vector<uint8_t>& payload)
{
    if (!multicast) {
        CoapServer::handleInboundRequest(peer, multicast, header, payload);
        return;
    }
    // Suppress errors and avoid unsupported multi-block group transfers.
    if (header->getMessageType() != COAP_TYPE_NON || payload.size() > size_t(preferredBlockSize))
        return;
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i)
        if (header->getOptions(i).getNumber() != COAP_OPT_URI_PATH &&
                header->getOptions(i).getNumber() != COAP_OPT_CONTENT_FORMAT)
            return;
    auto it = resources.find(extractPathFromHeader(*header));
    if (it == resources.end() || !it->second.exists)
        return;
    const auto& resource = it->second;
    switch (header->getCode()) {
        case COAP_CODE_GET:
            if (!resource.allowGet || !payload.empty() || resource.payload.size() > size_t(preferredBlockSize)) return;
            break;
        case COAP_CODE_PUT: if (!resource.allowPut) return; break;
        case COAP_CODE_POST: if (!resource.allowPost) return; break;
        case COAP_CODE_DELETE: if (!resource.allowDelete || !payload.empty()) return; break;
        default: return;
    }
    auto oldDelay = responseDelay;
    responseDelay = SimTime(uniform(0, leisure.dbl()));
    CoapServer::handleInboundRequest(peer, true, header, payload);
    responseDelay = oldDelay;
}

} // namespace coap
} // namespace inet
