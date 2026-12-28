// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"
#include "miot/applications/coap/CoapEndpointBase.h"
#include "miot/applications/coap/CoapHeaderSerializer.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include <sstream>

namespace inet::thread {

using namespace inet::coap;

namespace {

constexpr uint64_t PREFIX = 0xfd123456789a0001ULL;
constexpr int DATA_PORT = 30001;

Ipv6Address rloc(uint16_t locator)
{
    return Ipv6Address(PREFIX, 0x000000fffe000000ULL | locator);
}

void append(Bytes& packet, uint64_t value, int width)
{
    while (width)
        packet.push_back(value >> (8 * --width));
}

uint64_t read(const Bytes& data, size_t offset, int width)
{
    uint64_t value = 0;
    while (width--)
        value = (value << 8) | data.at(offset++);
    return value;
}

bool pathMatches(const CoapHeader& header, const std::string& path)
{
    std::string result;
    for (size_t i = 0; i < header.getOptionsArraySize(); ++i) {
        auto& option = header.getOptions(i);
        if (option.getNumber() == COAP_OPT_URI_PATH) {
            result += '/';
            for (size_t j = 0; j < option.getValueArraySize(); ++j)
                result += char(option.getValue(j));
        }
    }
    return result == path;
}

} // namespace

// Keep the TMF CoAP endpoint independent of the MLE and data sockets.
// This profile holds up to eight datagrams for one target at a time.
class ThreadResolver : public CoapEndpointBase
{
    ThreadDiscovery *mle = nullptr;
    NetworkInterface *nic = nullptr;
    UdpSocket data;
    uint64_t target = 0;
    uint16_t cached = 0;
    simtime_t cacheUntil, lookupUntil;
    uint32_t lastAge = 0;
    std::vector<int> sizes;
    size_t produced = 0;
    std::deque<Packet *> waiting;
    cMessage *sample = nullptr, *timeout = nullptr, *notify = nullptr;
    Ipv6Address requester;
    uint64_t requested = 0;
    int queries = 0, hits = 0, expired = 0, released = 0, accepted = 0, older = 0, notices = 0, acks = 0;

    void onEndpointStart() override
    {
        mle = getModuleFromPar<ThreadDiscovery>(par("mleModule"), this);
        nic = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
        socket.joinMulticastGroup(Ipv6Address("ff03::2"), nic->getInterfaceId());
        socket.setMulticastLoop(false);
        data.setOutputGate(gate("socketOut"));
        data.bind(DATA_PORT);
        data.setTimeToLive(checked_int_cast<int>(par("dataHopLimit").intValue()));
        if (par("targetId").intValue() <= 0 || par("probeInterval").doubleValue() <= 0 ||
            par("lookupLifetime").doubleValue() <= 0 || par("cacheLifetime").doubleValue() <= 0 ||
            par("notifyDelay").doubleValue() < 0 || par("scriptedAge").intValue() < -1)
            throw cRuntimeError("Invalid Thread resolver parameters");
        target = par("targetId").intValue();
        std::istringstream input(par("payloadSizes").stdstringValue());
        sizes.clear();
        int length;
        while (input >> length) {
            if (length < 2 || length > 1232 || sizes.size() >= 255)
                throw cRuntimeError("Expected 2..1232 bytes and at most 255 probes");
            sizes.push_back(length);
        }
        if (!input.eof() || sizes.empty())
            throw cRuntimeError("Invalid Thread probe sizes");
        produced = cached = 0;
        if (par("firstProbe").doubleValue() >= 0)
            scheduleAfter(par("firstProbe"), sample);
    }

    void clearLookup()
    {
        for (auto event : {sample, timeout, notify})
            cancelEvent(event);
        for (auto packet : waiting)
            delete packet;
        waiting.clear();
    }

    void onEndpointStop() override { clearLookup(); data.destroy(); }
    void onEndpointCrash() override { onEndpointStop(); }

    void sendCoapPacket(Packet *packet, const L3Address& destination, int port) override
    {
        packet->addTag<L3AddressReq>()->setSrcAddress(rloc(mle->routerLocator()));
        packet->addTag<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
        if (!destination.isMulticast())
            packet->addTag<NextHopAddressReq>()->setNextHopAddress(destination);
        CoapEndpointBase::sendCoapPacket(packet, destination, port);
    }

    void post(bool query, uint64_t iid, uint32_t age = 0)
    {
        Bytes body{0, 16};
        append(body, PREFIX, 8);
        append(body, iid, 8);
        if (!query) {
            body.insert(body.end(), {3, 8});
            append(body, iid, 8);
            body.insert(body.end(), {2, 2});
            append(body, mle->routerLocator(), 2);
            body.insert(body.end(), {6, 4});
            append(body, age, 4);
        }
        auto header = makeShared<CoapHeader>();
        header->setVersion(1);
        header->setCode(COAP_CODE_POST);
        header->setMessageType(query ? COAP_TYPE_NON : COAP_TYPE_CON);
        addCoapOptionString(header, COAP_OPT_URI_PATH, "a");
        addCoapOptionString(header, COAP_OPT_URI_PATH, query ? "aq" : "an");
        // Query and notification are distinct requests. A notification
        // completes at the message layer with an empty ACK.
        CoapPeerEndpoint peer{query ? Ipv6Address("ff03::2") : requester, localPort};
        if (!submitOutboundMessage(peer, query, !query, false, 0, {},
                query ? "AddressQuery" : "AddressNotification", header, body))
            throw cRuntimeError("TMF outbound queue full");
        if (query)
            ++queries;
        else
            ++notices;
        EV_INFO << (query ? "Address Query NON" : "Address Notification CON") << " target="
                << Ipv6Address(PREFIX, iid) << " peer=" << peer.address << " age=" << age << endl;
    }

    void release(Packet *packet)
    {
        int sequence = packet->peekDataAsBytes()->getBytes().front();
        packet->addTag<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
        packet->addTag<L3AddressReq>()->setSrcAddress(mle->meshEndpoint());
        packet->addTag<NextHopAddressReq>()->setNextHopAddress(rloc(cached));
        ++released;
        EV_INFO << "Release sequence=" << sequence << " parent=" << cached << " target=" << Ipv6Address(PREFIX, target)
                << " bytes=" << packet->getByteLength() << endl;
        data.sendTo(packet, Ipv6Address(PREFIX, target), DATA_PORT);
    }

    void offer()
    {
        Bytes bytes(sizes.at(produced++));
        for (size_t i = 0; i < bytes.size(); ++i)
            bytes[i] = uint8_t(produced + i);
        auto packet = new Packet("RoutedProbe");
        packet->insertAtBack(makeShared<BytesChunk>(bytes));
        if (cached && simTime() < cacheUntil && mle->hasPath(cached)) {
            ++hits;
            release(packet);
        }
        else {
            if (waiting.size() == 8) {
                delete packet;
                throw cRuntimeError("Thread pending datagram capacity exceeded");
            }
            waiting.push_back(packet);
            if (!timeout->isScheduled()) {
                cached = 0;
                lookupUntil = simTime() + par("lookupLifetime").doubleValue();
                scheduleAt(lookupUntil, timeout);
                post(true, target);
            }
        }
        if (produced < sizes.size())
            scheduleAfter(par("probeInterval"), sample);
    }

    void handleSubclassSelfMessage(cMessage *msg) override
    {
        if (msg == sample)
            offer();
        else if (msg == timeout) {
            EV_INFO << "Address Query expired target=" << Ipv6Address(PREFIX, target) << " waiting=" << waiting.size() << endl;
            expired += waiting.size();
            for (auto packet : waiting)
                delete packet;
            waiting.clear();
        }
        else if (msg == notify) {
            auto age = mle->childAge(Ipv6Address(PREFIX, requested));
            if (par("scriptedAge").intValue() >= 0)
                age = checked_int_cast<uint32_t>(par("scriptedAge").intValue());
            if (age && mle->hasPath(requester.words()[3] & 0xffff))
                post(false, requested, *age);
        }
        else
            CoapEndpointBase::handleSubclassSelfMessage(msg);
    }

    void handleInboundRequest(const CoapPeerEndpoint& peer, bool multicast,
            const Ptr<const CoapHeader>& header, const Bytes& body) override
    {
        if (header->getCode() != COAP_CODE_POST || peer.port != localPort || peer.address.getType() != L3Address::IPv6 ||
                body.size() < 18 || body[0] != 0 || body[1] != 16 || read(body, 2, 8) != PREFIX)
            return;
        auto src = peer.address.toIpv6();
        uint16_t sender = src.words()[3];
        uint64_t iid = read(body, 10, 8);
        if (!iid || !mle->hasPath(sender) || src != rloc(sender))
            return;
        if (multicast && header->getMessageType() == COAP_TYPE_NON && pathMatches(*header, "/a/aq") && body.size() == 18) {
            if (notify->isScheduled() || (!mle->childAge(Ipv6Address(PREFIX, iid)) && par("scriptedAge").intValue() < 0))
                return;
            requester = src;
            requested = iid;
            scheduleAfter(par("notifyDelay"), notify);
            return;
        }
        if (multicast || header->getMessageType() != COAP_TYPE_CON || !pathMatches(*header, "/a/an") ||
                iid != target || body.size() != 38 || body[18] != 3 || body[19] != 8 || read(body, 20, 8) != iid ||
                body[28] != 2 || body[29] != 2 || read(body, 30, 2) != sender || body[32] != 6 || body[33] != 4 ||
                (waiting.empty() ? !cached || simTime() >= cacheUntil : simTime() >= lookupUntil))
            return;
        uint32_t age = read(body, 34, 4);
        sendEmptyMessageAndCacheDuplicate(COAP_TYPE_ACK, header->getMessageId(), peer);
        if (cached && age >= lastAge) {
            ++older;
            EV_INFO << "Keep fresher registration parent=" << cached << " ignored=" << sender << " age=" << age << endl;
            return;
        }
        ++accepted;
        cached = sender;
        lastAge = age;
        cacheUntil = simTime() + par("cacheLifetime").doubleValue();
        cancelEvent(timeout);
        EV_INFO << "Resolved target=" << Ipv6Address(PREFIX, target) << " parent=" << cached << " age=" << age << endl;
        while (!waiting.empty()) {
            release(waiting.front());
            waiting.pop_front();
        }
    }

    void onOutboundItemAcknowledged(uint64_t) override { ++acks; }

    void finish() override
    {
        recordScalar("addressQueries", queries);
        recordScalar("addressNotifications", notices);
        recordScalar("notificationAcks", acks);
        recordScalar("acceptedNotifications", accepted);
        recordScalar("olderNotifications", older);
        recordScalar("cacheHits", hits);
        recordScalar("lastSelectedParent", cached);
        recordScalar("expiredDatagrams", expired);
        recordScalar("releasedDatagrams", released);
        recordScalar("pendingDatagrams", waiting.size());
        CoapEndpointBase::finish();
    }

  public:
    ThreadResolver() : sample(new cMessage("routeProbe")), timeout(new cMessage("queryTimeout")),
                       notify(new cMessage("sendNotification")) {}
    ~ThreadResolver() override
    {
        for (auto event : {sample, timeout, notify})
            cancelAndDelete(event);
        for (auto packet : waiting)
            delete packet;
    }
};

Define_Module(ThreadResolver);

} // namespace inet::thread
