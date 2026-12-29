// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"
#include "miot/applications/coap/CoapEndpointBase.h"
#include "miot/applications/coap/CoapHeaderSerializer.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/icmpv6/Icmpv6.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"
#include "inet/networklayer/contract/INetfilter.h"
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
class ThreadAddressService : public CoapEndpointBase, public cListener, public NetfilterBase::HookBase
{
  protected:
    INetfilter *ipv6 = nullptr;
    ThreadDiscovery *mle = nullptr;
    NetworkInterface *nic = nullptr;
    uint64_t target = 0;
    struct Mapping {
        uint16_t parent = 0;
        simtime_t until;
        uint32_t age = 0;
    };
    std::map<uint64_t, Mapping> cache;
    simtime_t lookupUntil;
    int invalidations = 0, refused = 0;
    std::deque<Packet *> waiting;
    cMessage *timeout = nullptr, *notify = nullptr;
    Ipv6Address requester;
    uint64_t requested = 0;
    int queries = 0, hits = 0, expired = 0, released = 0, accepted = 0, older = 0, notices = 0, acks = 0;

    void startResolver()
    {
        mle = getModuleFromPar<ThreadDiscovery>(par("mleModule"), this);
        nic = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
        if (mle->isThreadRouter()) socket.joinMulticastGroup(Ipv6Address("ff03::2"), nic->getInterfaceId());
        socket.setMulticastLoop(false);
        if (par("lookupLifetime").doubleValue() <= 0 || par("cacheLifetime").doubleValue() <= 0 ||
                par("notifyDelay").doubleValue() < 0)
            throw cRuntimeError("Invalid Thread resolver parameters");
        cache.clear();
        getParentModule()->subscribe("threadNoRoute", this);
        mle->subscribe("threadRoleChanged", this);
    }

    void receiveSignal(cComponent *, simsignal_t, intval_t router, cObject *) override
    {
        Enter_Method_Silent();
        cancelEvent(timeout);
        cancelEvent(notify);
        for (auto packet : waiting) discard(packet);
        waiting.clear();
        cache.clear();
        if (router)
            socket.joinMulticastGroup(Ipv6Address("ff03::2"), nic->getInterfaceId());
        else
            socket.leaveMulticastGroup(Ipv6Address("ff03::2"));
    }

    void onEndpointStart() override
    {
        startResolver();
        ipv6 = check_and_cast<INetfilter *>(getParentModule()->getSubmodule("ipv6")->getSubmodule("ipv6"));
        ipv6->registerHook(0, this);
    }

    Result datagramLocalOutHook(Packet *packet) override
    {
        Enter_Method_Silent();
        auto output = packet->findTag<InterfaceReq>();
        if (packet->findTag<NextHopAddressReq>() || (output && output->getInterfaceId() != nic->getInterfaceId()))
            return ACCEPT;
        auto destination = packet->peekAtFront<Ipv6Header>()->getDestAddress();
        if (destination.getPrefix(64) != Ipv6Address(PREFIX, 0) || destination == mle->meshEndpoint() ||
                destination == rloc(mle->routerLocator()))
            return ACCEPT;
        uint64_t iid = (uint64_t(destination.words()[2]) << 32) | destination.words()[3];
        if (!iid) return DROP;
        if (!mle->isThreadRouter()) {
            auto parent = mle->parentRloc();
            if (!parent) return DROP;
            pin(packet, rloc(parent));
            return ACCEPT;
        }
        if (mle->childAge(destination) || (iid >> 16) == 0xfffe00) {
            pin(packet, destination);
            return ACCEPT;
        }
        if ((!waiting.empty() && target != iid) || waiting.size() >= 8) {
            ++refused;
            return DROP;
        }
        target = iid;
        if (resolveCached(packet)) return ACCEPT;
        // IPv6 retains ownership. Release or drop through the same hook queue.
        queueLookup(packet);
        return QUEUE;
    }

    Result datagramPreRoutingHook(Packet *) override { return ACCEPT; }
    Result datagramPostRoutingHook(Packet *) override { return ACCEPT; }
    Result datagramForwardHook(Packet *) override { return ACCEPT; }
    Result datagramLocalInHook(Packet *) override { return ACCEPT; }

    virtual void discard(Packet *packet) { ipv6->dropQueuedDatagram(packet); }
    virtual int64_t scriptedAge() const { return -1; }

    void clearLookup()
    {
        unsubscribeAll();
        for (auto event : {timeout, notify})
            cancelEvent(event);
        for (auto packet : waiting)
            discard(packet);
        waiting.clear();
    }

    void onEndpointStop() override
    {
        clearLookup();
        if (ipv6) ipv6->unregisterHook(this);
        ipv6 = nullptr;
    }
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

    void receiveSignal(cComponent *, simsignal_t, cObject *object, cObject *) override
    {
        auto packet = dynamic_cast<Packet *>(object);
        if (!packet)
            return;
        auto incoming = packet->findTag<InterfaceInd>();
        auto addresses = packet->findTag<L3AddressInd>();
        auto own = rloc(mle->routerLocator());
        if (!incoming || incoming->getInterfaceId() != nic->getInterfaceId() || !addresses ||
                addresses->getDestAddress() != own)
            return;
        // The ICMP module has verified the checksum. Validate the code, source
        // locator and quoted flow before removing exactly one endpoint binding.
        Ptr<const Ipv6Header> quote;
        try {
            auto error = packet->peekAtFront<Icmpv6DestUnreachableMsg>();
            if (error->getCode() != 0 || packet->getDataLength() < error->getChunkLength() + B(40))
                return;
            quote = packet->peekDataAt<Ipv6Header>(error->getChunkLength(), B(40));
        }
        catch (const cRuntimeError&) {
            return;
        }
        if (quote->getVersion() != 6 || quote->getSrcAddress() != own)
            return;
        for (auto it = cache.begin(); it != cache.end(); ++it) {
            const auto& binding = it->second;
            if (binding.parent && simTime() < binding.until && addresses->getSrcAddress() == rloc(binding.parent) &&
                    quote->getDestAddress() == Ipv6Address(PREFIX, it->first)) {
                EV_INFO << "Thread no route code=0 from=" << addresses->getSrcAddress() << " to=" << own
                        << " quoted=" << quote->getDestAddress() << " interface=" << nic->getInterfaceName()
                        << " at=" << simTime() << endl;
                ++invalidations;
                cache.erase(it);
                return;
            }
        }
    }

    void pin(Packet *packet, const Ipv6Address& nextHop)
    {
        packet->addTagIfAbsent<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
        packet->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(nextHop);
    }

    virtual void release(Packet *packet, bool queued)
    {
        pin(packet, rloc(cache.at(target).parent));
        ++released;
        if (queued) ipv6->reinjectQueuedDatagram(packet);
    }

    bool resolveCached(Packet *packet)
    {
        auto& binding = cache[target];
        if (!binding.parent || simTime() >= binding.until || !mle->hasPath(binding.parent))
            return false;
        ++hits;
        release(packet, false);
        return true;
    }

    void queueLookup(Packet *packet)
    {
        waiting.push_back(packet);
        if (!timeout->isScheduled()) {
            cache[target] = {};
            lookupUntil = simTime() + par("lookupLifetime").doubleValue();
            scheduleAt(lookupUntil, timeout);
            post(true, target);
        }
    }

    void handleSubclassSelfMessage(cMessage *msg) override
    {
        if (msg == timeout) {
            EV_INFO << "Address Query expired target=" << Ipv6Address(PREFIX, target) << " waiting=" << waiting.size() << endl;
            expired += waiting.size();
            for (auto packet : waiting)
                discard(packet);
            waiting.clear();
        }
        else if (msg == notify) {
            auto age = mle->childAge(Ipv6Address(PREFIX, requested));
            if (scriptedAge() >= 0)
                age = checked_int_cast<uint32_t>(scriptedAge());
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
            if (notify->isScheduled() || (!mle->childAge(Ipv6Address(PREFIX, iid)) && scriptedAge() < 0))
                return;
            requester = src;
            requested = iid;
            scheduleAfter(par("notifyDelay"), notify);
            return;
        }
        auto& binding = cache[target];
        if (multicast || header->getMessageType() != COAP_TYPE_CON || !pathMatches(*header, "/a/an") ||
                iid != target || body.size() != 38 || body[18] != 3 || body[19] != 8 || read(body, 20, 8) != iid ||
                body[28] != 2 || body[29] != 2 || read(body, 30, 2) != sender || body[32] != 6 || body[33] != 4 ||
                (waiting.empty() ? !binding.parent || simTime() >= binding.until : simTime() >= lookupUntil))
            return;
        uint32_t age = read(body, 34, 4);
        sendEmptyMessageAndCacheDuplicate(COAP_TYPE_ACK, header->getMessageId(), peer);
        if (binding.parent && age >= binding.age) {
            ++older;
            EV_INFO << "Keep fresher registration parent=" << binding.parent << " ignored=" << sender << " age=" << age << endl;
            return;
        }
        ++accepted;
        binding = {sender, simTime() + par("cacheLifetime").doubleValue(), age};
        cancelEvent(timeout);
        EV_INFO << "Resolved target=" << Ipv6Address(PREFIX, target) << " parent=" << binding.parent << " age=" << age << endl;
        while (!waiting.empty()) {
            release(waiting.front(), true);
            waiting.pop_front();
        }
    }

    void onOutboundItemAcknowledged(uint64_t) override { ++acks; }

    using cListener::finish;
    void finish() override
    {
        recordScalar("addressQueries", queries);
        recordScalar("addressNotifications", notices);
        recordScalar("notificationAcks", acks);
        recordScalar("acceptedNotifications", accepted);
        recordScalar("olderNotifications", older);
        recordScalar("cacheHits", hits);
        recordScalar("lastSelectedParent", cache.count(target) ? cache.at(target).parent : 0);
        recordScalar("noRouteInvalidations", invalidations);
        recordScalar("refusedDatagrams", refused);
        recordScalar("expiredDatagrams", expired);
        recordScalar("releasedDatagrams", released);
        recordScalar("pendingDatagrams", waiting.size());
        CoapEndpointBase::finish();
    }

  public:
    ThreadAddressService() : timeout(new cMessage("queryTimeout")), notify(new cMessage("sendNotification")) {}
    ~ThreadAddressService() override
    {
        unsubscribeAll();
        cancelAndDelete(timeout);
        cancelAndDelete(notify);
    }
};

Define_Module(ThreadAddressService);

// Legacy examples originate their own UDP probes or CoAP requests before
// IPv6 encapsulation. They own the held packets until the lookup completes.
class ThreadResolver : public ThreadAddressService
{
    UdpSocket data;
    cMessage *sample = nullptr;
    struct Get { simtime_t at; uint64_t iid; };
    std::vector<Get> gets;
    int admitted = 0, responses = 0;
    std::vector<int> sizes;
    size_t produced = 0;

    int64_t scriptedAge() const override { return par("scriptedAge").intValue(); }
    void discard(Packet *packet) override { delete packet; }

    void onEndpointStart() override
    {
        startResolver();
        data.setOutputGate(gate("socketOut"));
        data.bind(DATA_PORT);
        data.setTimeToLive(checked_int_cast<int>(par("dataHopLimit").intValue()));
        if (par("targetId").intValue() <= 0 || par("probeInterval").doubleValue() <= 0 ||
                par("scriptedAge").intValue() < -1)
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
        produced = 0;
        gets.clear();
        std::istringstream schedule(par("getSchedule").stdstringValue());
        double start, spacing;
        int count, iid;
        while (schedule >> std::ws && !schedule.eof()) {
            if (!(schedule >> start >> iid >> count >> spacing) || start < 0 || iid <= 0 ||
                    count <= 0 || spacing < 0 || gets.size() + count > 255)
                throw cRuntimeError("Expected groups of start, endpoint, count and spacing for up to 255 GETs");
            for (int i = 0; i < count; ++i) {
                simtime_t at = SimTime(start) + SimTime(spacing) * i;
                if (!gets.empty() && at <= gets.back().at)
                    throw cRuntimeError("Thread GETs must have increasing times");
                gets.push_back({at, uint64_t(iid)});
            }
        }
        if (!gets.empty()) {
            if (par("firstProbe").doubleValue() >= 0)
                throw cRuntimeError("Choose either UDP probes or a CoAP GET schedule");
            scheduleAt(gets.front().at, sample);
        }
        else if (par("firstProbe").doubleValue() >= 0)
            scheduleAfter(par("firstProbe"), sample);
    }

    void onEndpointStop() override
    {
        cancelEvent(sample);
        data.destroy();
        ThreadAddressService::onEndpointStop();
    }

    void sendCoapPacket(Packet *packet, const L3Address& destination, int port) override
    {
        if (port == 5683 && !gets.empty()) {
            if (destination != Ipv6Address(PREFIX, target))
                throw cRuntimeError("Unexpected Thread GET destination");
            resolve(packet);
            return;
        }
        ThreadAddressService::sendCoapPacket(packet, destination, port);
    }

    void resolve(Packet *packet)
    {
        if (resolveCached(packet)) return;
        if (waiting.size() == 8) {
            delete packet;
            throw cRuntimeError("Thread pending datagram capacity exceeded");
        }
        queueLookup(packet);
    }

    void release(Packet *packet, bool) override
    {
        auto parent = cache.at(target).parent;
        pin(packet, rloc(parent));
        ++released;
        if (!gets.empty()) {
            auto token = packet->peekAtFront<CoapHeader>()->getToken(0);
            packet->addTag<L3AddressReq>()->setSrcAddress(rloc(mle->routerLocator()));
            EV_INFO << "Route GET token=" << int(token) << " target=" << target << " parent=" << parent
                    << " at=" << simTime() << endl;
            CoapEndpointBase::sendCoapPacket(packet, Ipv6Address(PREFIX, target), 5683);
        }
        else {
            int sequence = packet->peekDataAsBytes()->getBytes().front();
            packet->addTag<L3AddressReq>()->setSrcAddress(mle->meshEndpoint());
            EV_INFO << "Release sequence=" << sequence << " parent=" << parent << " target=" << Ipv6Address(PREFIX, target)
                    << " bytes=" << packet->getByteLength() << endl;
            data.sendTo(packet, Ipv6Address(PREFIX, target), DATA_PORT);
        }
    }

    void offer()
    {
        if (gets.empty()) {
            Bytes bytes(sizes.at(produced++));
            for (size_t i = 0; i < bytes.size(); ++i)
                bytes[i] = uint8_t(produced + i);
            auto packet = new Packet("RoutedProbe");
            packet->insertAtBack(makeShared<BytesChunk>(bytes));
            resolve(packet);
            if (produced < sizes.size())
                scheduleAfter(par("probeInterval"), sample);
            return;
        }
        auto get = gets.at(produced++);
        if (!waiting.empty() && get.iid != target)
            throw cRuntimeError("Thread resolver supports one outstanding target");
        target = get.iid;
        CoapPeerEndpoint peer{Ipv6Address(PREFIX, target), 5683};
        Bytes token{uint8_t(produced)};
        uint64_t id;
        if (!registerPendingRequest(peer, false, false, COAP_CODE_GET, token, id))
            throw cRuntimeError("Thread GET capacity exhausted");
        auto header = makeShared<CoapHeader>();
        header->setVersion(1);
        header->setMessageType(COAP_TYPE_NON);
        header->setCode(COAP_CODE_GET);
        header->setTokenArraySize(1);
        header->setToken(0, token[0]);
        addCoapOptionString(header, COAP_OPT_URI_PATH, "parent");
        if (!submitOutboundMessage(peer, false, false, true, id, token, "ParentGet", header, {}))
            throw cRuntimeError("Thread GET outbound queue full");
        ++admitted;
        EV_INFO << "Admitted GET token=" << produced << " target=" << target << " at=" << simTime() << endl;
        if (produced < gets.size())
            scheduleAt(gets[produced].at, sample);
    }

    void onRequestCompleted(uint64_t, const CoapPeerEndpoint& peer, const Ptr<const CoapHeader>& response,
            const Bytes& payload) override
    {
        if (response->getCode() != COAP_CODE_CONTENT || response->getTokenArraySize() != 1 || payload.size() != 2)
            throw cRuntimeError("Invalid response to Thread parent GET");
        auto token = response->getToken(0);
        auto& get = gets.at(token - 1);
        ++responses;
        EV_INFO << "Matched GET token=" << int(token) << " peer=" << peer.address << " parent=" << read(payload, 0, 2)
                << " issued=" << get.at << " received=" << simTime() << endl;
    }

    void handleSubclassSelfMessage(cMessage *msg) override
    {
        if (msg == sample) offer();
        else ThreadAddressService::handleSubclassSelfMessage(msg);
    }

    void finish() override
    {
        if (!gets.empty()) {
            recordScalar("admittedGets", admitted);
            recordScalar("matchedGets", responses);
            recordScalar("unansweredGets", admitted - responses);
        }
        ThreadAddressService::finish();
    }

  public:
    ThreadResolver() : sample(new cMessage("routeProbe")) {}
    ~ThreadResolver() override
    {
        cancelAndDelete(sample);
        for (auto packet : waiting)
            delete packet;
    }
};

Define_Module(ThreadResolver);

} // namespace inet::thread
