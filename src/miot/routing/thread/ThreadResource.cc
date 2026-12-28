// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"
#include "miot/applications/coap/CoapEndpointBase.h"
#include "inet/common/ModuleAccess.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"

namespace inet::thread {

using namespace inet::coap;

// The location returned by /parent is sampled when the child processes
// the request. A cached location at the requester cannot supply this value.
class ThreadResource : public CoapEndpointBase
{
    ThreadDiscovery *mle = nullptr;
    NetworkInterface *nic = nullptr;
    int requests = 0;

    void onEndpointStart() override
    {
        mle = getModuleFromPar<ThreadDiscovery>(par("mleModule"), this);
        nic = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
    }

    void sendCoapPacket(Packet *packet, const L3Address& destination, int port) override
    {
        auto parent = mle->parentRloc();
        if (!parent) {
            delete packet;
            return;
        }
        packet->addTag<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
        packet->addTag<L3AddressReq>()->setSrcAddress(mle->meshEndpoint());
        packet->addTag<NextHopAddressReq>()->setNextHopAddress(
                Ipv6Address(UINT64_C(0xfd123456789a0001), UINT64_C(0x000000fffe000000) | parent));
        CoapEndpointBase::sendCoapPacket(packet, destination, port);
    }

    void handleInboundRequest(const CoapPeerEndpoint& peer, bool multicast,
            const Ptr<const CoapHeader>& header, const Bytes& body) override
    {
        if (multicast || header->getMessageType() != COAP_TYPE_NON || header->getCode() != COAP_CODE_GET ||
                header->getTokenArraySize() != 1 || !body.empty() || !mle->parentRloc() || header->getOptionsArraySize() != 1)
            return;
        auto& option = header->getOptions(0);
        std::string path;
        for (size_t i = 0; i < option.getValueArraySize(); ++i)
            path.push_back(char(option.getValue(i)));
        if (option.getNumber() != COAP_OPT_URI_PATH || path != "parent")
            return;
        auto reply = makeShared<CoapHeader>();
        reply->setVersion(1);
        reply->setMessageType(COAP_TYPE_NON);
        reply->setCode(COAP_CODE_CONTENT);
        reply->setTokenArraySize(1);
        reply->setToken(0, header->getToken(0));
        auto parent = mle->parentRloc();
        Bytes payload{uint8_t(parent >> 8), uint8_t(parent)};
        if (!submitOutboundMessage(peer, false, false, false, 0, {}, "ParentContent", reply, payload))
            throw cRuntimeError("Thread parent response queue full");
        ++requests;
        EV_INFO << "Child GET token=" << int(header->getToken(0)) << " endpoint=" << mle->meshEndpoint()
                << " parent=" << parent << " at=" << simTime() << endl;
    }

    void finish() override
    {
        recordScalar("receivedGets", requests);
        CoapEndpointBase::finish();
    }
};

Define_Module(ThreadResource);

} // namespace inet::thread
