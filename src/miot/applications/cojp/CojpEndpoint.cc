// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/cojp/JoinContext.h"
#include <memory>
#include "miot/applications/coap/CoapHeaderSerializer.h"
#include "miot/applications/coap/CoapProtocol.h"
#include "miot/linklayer/ieee802154/Ieee802154StandardMac.h"
#include "miot/linklayer/ieee802154/TschJoinTag_m.h"
#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/networklayer/common/DscpTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/transportlayer/common/L4PortTag_m.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"

namespace inet::cojp {

using namespace inet::coap;

namespace {
constexpr int COAP_PORT = 5683;
constexpr int PLEDGE_PORT = 5684;
constexpr int OSCORE = 9;
constexpr uint64_t LINK_LOCAL = UINT64_C(0xfe80000000000000);

Ipv6Address linkLocal(const Ieee802154Address& address)
{
    return Ipv6Address(LINK_LOCAL, address.getExtended() ^ UINT64_C(0x0200000000000000));
}

Bytes token(const CoapHeader& header)
{
    Bytes result(header.getTokenArraySize());
    for (size_t i = 0; i < result.size(); ++i)
        result[i] = header.getToken(i);
    return result;
}

Ptr<CoapHeader> message(CoapMessageType type, uint8_t code, uint16_t mid, const Bytes& token)
{
    auto header = makeShared<CoapHeader>();
    header->setMessageType(type);
    header->setCode(code);
    header->setMessageId(mid);
    header->setTokenArraySize(token.size());
    for (size_t i = 0; i < token.size(); ++i)
        header->setToken(i, token[i]);
    header->setPayloadMarkerPresent(true);
    return header;
}

std::optional<Bytes> option(const CoapHeader& header, size_t index, int number)
{
    if (index >= header.getOptionsArraySize() || header.getOptions(index).getNumber() != number)
        return {};
    auto& field = header.getOptions(index);
    Bytes value(field.getValueArraySize());
    for (size_t i = 0; i < value.size(); ++i)
        value[i] = field.getValue(i);
    return value;
}

// RFC 9031 section 7.1. The source prefix is always fe80::/64.
// The token travels to the registrar and back. No proxy lookup table.
Bytes wrapState(const Ipv6Address& address, int port, const CoapHeader& request)
{
    MemoryOutputStream state;
    state.writeUint32Be(address.words()[2]);
    state.writeUint32Be(address.words()[3]);
    state.writeUint16Be(port);
    state.writeUint16Be(request.getMessageId());
    state.writeBytes(token(request));
    state.writeUint32Be(simulationMarker(state.getData(), 0x4a50));
    return state.getData();
}

bool validState(const Bytes& state)
{
    if (state.size() < 16 || state.size() > 24)
        return false;
    Bytes data(state.begin(), state.end() - 4);
    uint32_t marker = simulationMarker(data, 0x4a50);
    for (size_t i = 0; i < 4; ++i)
        if (state[data.size() + i] != uint8_t(marker >> (24 - 8 * i)))
            return false;
    return true;
}
}

class CojpEndpoint : public ApplicationBase, public UdpSocket::ICallback
{
    enum class Role { PLEDGE, PROXY, REGISTRAR } role;
    enum class Phase { DISCOVERY, REQUEST, NEGOTIATION, SENT, FAILED } phase = Phase::DISCOVERY;
    UdpSocket socket;
    Ieee802154StandardMac *mac = nullptr;
    cMessage *timer = nullptr;
    L3Address proxy, registrar;
    JoinContext context;
    JoinContext::Keys keys;
    JoinContext::Request request;
    uint16_t nextMid = 1, requestMid = 0;
    Bytes clientToken;
    simtime_t deadline, retryInterval, nextForward;
    int attempts = 0, starts = 0, forwarded = 0, rejected = 0, replays = 0, responses = 0;
    bool enrolled = false;

    void notifyTimer();
    void fail();
    void transmit(const char *name, const L3Address& address, int port, const Ptr<CoapHeader>& header,
            const Bytes& payload, int dscp = 0);
    void forward(const L3Address& peer, int port, const CoapHeader& header, const Bytes& payload);
    void registerPledge(const L3Address& local, const CoapHeader& header, const Bytes& payload);
    void receiveResponse(const CoapHeader& header, const Bytes& payload);

  protected:
    void initialize(int stage) override;
    void finish() override;
    void handleStartOperation(LifecycleOperation *operation) override;
    void handleStopOperation(LifecycleOperation *operation) override;
    void handleCrashOperation(LifecycleOperation *operation) override;
    void handleMessageWhenUp(cMessage *msg) override;
    void socketDataArrived(UdpSocket *, Packet *packet) override;
    void socketErrorArrived(UdpSocket *, Indication *error) override { delete error; }
    void socketClosed(UdpSocket *) override {}

  public:
    ~CojpEndpoint() override { cancelAndDelete(timer); }
};

Define_Module(CojpEndpoint);

void CojpEndpoint::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage != INITSTAGE_LOCAL)
        return;
    mac = getModuleFromPar<Ieee802154StandardMac>(par("macModule"), this);
    auto name = par("role").stdstringValue();
    if (name == "proxy") {
        role = Role::PROXY;
        registrar = Ipv6Address(par("registrarAddress"));
        return;
    }

    Ieee802154Address identity;
    if (name == "pledge") {
        role = Role::PLEDGE;
        identity = Ieee802154Address(mac->par("extendedAddress"));
        if (!mac->par("tschRequireJoin").boolValue() ||
                par("ackTimeout").doubleValue() <= 0 || par("maxRetransmit").intValue() < 0 ||
                par("discoveryTimeout").doubleValue() <= 0)
            throw cRuntimeError("A pledge needs join gating and valid timeout settings");
        timer = new cMessage("CoJP-join");
    }
    else if (name == "registrar") {
        role = Role::REGISTRAR;
        proxy = Ipv6Address(par("proxyAddress"));
        identity = Ieee802154Address(par("pledgeId"));
        keys = {checked_int_cast<uint8_t>(par("beaconKey").intValue()), checked_int_cast<uint8_t>(par("dataKey").intValue())};
        if (!keys.beacon || !keys.data || keys.beacon == keys.data)
            throw cRuntimeError("CoJP requires distinct, nonzero K1 and K2 indices");
    }
    else
        throw cRuntimeError("Unknown CoJP role %s", name.c_str());
    context.provision(identity.getExtended(), checked_int_cast<uint32_t>(par("contextGeneration").intValue()),
            checked_int_cast<uint16_t>(mac->par("panId").intValue()));
}

void CojpEndpoint::handleStartOperation(LifecycleOperation *)
{
    socket.setOutputGate(gate("socketOut"));
    socket.setCallback(this);
    socket.bind(role == Role::PLEDGE ? PLEDGE_PORT : COAP_PORT);
    ++starts;
    if (role == Role::PLEDGE) {
        phase = Phase::DISCOVERY;
        attempts = 0;
        enrolled = false;
        deadline = simTime() + par("discoveryTimeout");
        scheduleAt(simTime(), timer);
    }
    if (role == Role::REGISTRAR)
        EV_INFO << "CoJP registrar started, persistent sequence=" << context.lastAccepted() << endl;
}

void CojpEndpoint::handleStopOperation(LifecycleOperation *)
{
    if (timer) {
        cancelEvent(timer);
        context.cancel();
        if (!enrolled)
            mac->cancelJoin();
    }
    socket.destroy();
}

void CojpEndpoint::handleCrashOperation(LifecycleOperation *operation)
{
    handleStopOperation(operation);
}

void CojpEndpoint::handleMessageWhenUp(cMessage *msg)
{
    if (msg == timer)
        notifyTimer();
    else
        socket.processMessage(msg);
}

void CojpEndpoint::fail()
{
    phase = Phase::FAILED;
    cancelEvent(timer);
    context.cancel();
    mac->cancelJoin();
    EV_WARN << "CoJP enrollment failed, ordinary service remains disabled" << endl;
}

void CojpEndpoint::notifyTimer()
{
    if (phase == Phase::DISCOVERY) {
        if (!mac->joinAdvertised()) {
            if (simTime() >= deadline)
                fail();
            else
                scheduleAt(std::min(deadline, simTime() + SimTime(10, SIMTIME_MS)), timer);
            return;
        }
        // RFC 9031 section 6. The JP uses an EUI-derived link-local IID.
        proxy = linkLocal(mac->getJoinProxy());
        request = context.start();
        requestMid = nextMid++;
        clientToken = {uint8_t(requestMid >> 8), uint8_t(requestMid)};
        retryInterval = par("ackTimeout").doubleValue() * uniform(1.0, 1.5);
        phase = Phase::REQUEST;
    }
    if (phase == Phase::REQUEST) {
        if (attempts > par("maxRetransmit").intValue()) {
            fail();
            return;
        }
        // A CoAP retransmission carries exactly the same protected request.
        auto header = message(COAP_TYPE_CON, COAP_CODE_POST, requestMid, clientToken);
        addCoapOptionString(header, COAP_OPT_URI_HOST, "6tisch.arpa");
        addCoapOption(header, OSCORE, request.option);
        addCoapOptionString(header, COAP_OPT_PROXY_SCHEME, "coap");
        transmit("CoJP-join", proxy, COAP_PORT, header, request.payload);
        ++attempts;
        scheduleAfter(retryInterval, timer);
        retryInterval *= 2;
    }
    else if (phase == Phase::NEGOTIATION) {
        if (!mac->negotiatedServiceReady()) {
            scheduleAfter(SimTime(10, SIMTIME_MS), timer);
            return;
        }
        auto packet = new Packet("FirstReading");
        packet->insertAtBack(makeShared<BytesChunk>(Bytes{0, 1}));
        emit(packetSentSignal, packet);
        socket.sendTo(packet, proxy, par("readingPort"));
        phase = Phase::SENT;
        EV_INFO << "CoJP submitted ordinary UDP reading after 6P ADD" << endl;
    }
}

void CojpEndpoint::transmit(const char *name, const L3Address& address, int port, const Ptr<CoapHeader>& header,
        const Bytes& payload, int dscp)
{
    MemoryOutputStream wire;
    CoapHeaderSerializer::serializeExtended(wire, *header);
    wire.writeBytes(payload);
    auto packet = new Packet(name);
    packet->insertAtBack(makeShared<BytesChunk>(wire.getData()));
    packet->addTag<PacketProtocolTag>()->setProtocol(&getCoapProtocol());
    if (role == Role::PLEDGE)
        packet->addTag<TschJoinTag>();
    // Reply from the address the pledge targeted. IPv6 would otherwise
    // prefer the proxy's global address, changing the CoAP peer identity.
    if (role == Role::PROXY && address.isLinkLocal())
        packet->addTag<L3AddressReq>()->setSrcAddress(linkLocal(Ieee802154Address(mac->par("extendedAddress"))));
    if (dscp)
        packet->addTag<DscpReq>()->setDifferentiatedServicesCodePoint(dscp);
    EV_INFO << name << " to " << address << " MID=" << header->getMessageId()
            << " tokenBytes=" << header->getTokenArraySize() << " bytes=" << wire.getData().size() << endl;
    emit(packetSentSignal, packet);
    socket.sendTo(packet, address, port);
}

void CojpEndpoint::socketDataArrived(UdpSocket *, Packet *packet)
{
    std::unique_ptr<Packet> owner(packet);
    emit(packetReceivedSignal, packet);
    auto& addresses = packet->getTag<L3AddressInd>();
    auto peer = addresses->getSrcAddress();
    int port = packet->getTag<L4PortInd>()->getSrcPort();
    Ptr<CoapHeader> header;
    Bytes payload;
    if (!parseExtendedCoapDatagramBytes(packet->peekDataAsBytes()->getBytes(), header, payload) || payload.empty())
        return;
    if (role == Role::PROXY)
        forward(peer, port, *header, payload);
    else if (peer == proxy && port == COAP_PORT) {
        if (role == Role::REGISTRAR)
            registerPledge(addresses->getDestAddress(), *header, payload);
        else
            receiveResponse(*header, payload);
    }
}

void CojpEndpoint::forward(const L3Address& peer, int port, const CoapHeader& header, const Bytes& payload)
{
    if (peer == registrar && port == COAP_PORT) {
        auto state = token(header);
        if (header.getMessageType() != COAP_TYPE_NON || header.getCode() != COAP_CODE_CHANGED ||
                header.getOptionsArraySize() != 1 || option(header, 0, OSCORE) != Bytes{} || !validState(state))
            return;
        MemoryInputStream stream(state);
        Ipv6Address destination(LINK_LOCAL, stream.readUint64Be());
        int originalPort = stream.readUint16Be();
        auto mid = stream.readUint16Be();
        auto reply = message(COAP_TYPE_ACK, COAP_CODE_CHANGED, mid, Bytes(state.begin() + 12, state.end() - 4));
        addCoapOption(reply, OSCORE, {});
        transmit("CoJP-response", destination, originalPort, reply, payload);
        ++responses;
        return;
    }
    auto oscore = option(header, 1, OSCORE);
    if (!peer.isLinkLocal() || port != PLEDGE_PORT || header.getMessageType() != COAP_TYPE_CON ||
            header.getCode() != COAP_CODE_POST || header.getTokenArraySize() > 8 || header.getOptionsArraySize() != 3 ||
            option(header, 0, COAP_OPT_URI_HOST) != Bytes{'6','t','i','s','c','h','.','a','r','p','a'} ||
            !oscore || oscore->empty() || option(header, 2, COAP_OPT_PROXY_SCHEME) != Bytes{'c','o','a','p'} ||
            simTime() < nextForward)
        return;
    nextForward = simTime() + SimTime(3, SIMTIME_S);
    auto upstream = message(COAP_TYPE_NON, COAP_CODE_POST, nextMid++, wrapState(peer.toIpv6(), port, header));
    addCoapOption(upstream, OSCORE, *oscore);
    transmit("CoJP-forward", registrar, COAP_PORT, upstream, payload, 38); // AF43
    ++forwarded;
}

void CojpEndpoint::registerPledge(const L3Address& local, const CoapHeader& header, const Bytes& payload)
{
    auto oscore = option(header, 0, OSCORE);
    if (header.getMessageType() != COAP_TYPE_NON || header.getCode() != COAP_CODE_POST ||
            header.getOptionsArraySize() != 1 || !oscore)
        return;
    auto result = context.accept(*oscore, payload);
    if (result != JoinContext::Result::ACCEPTED) {
        if (result == JoinContext::Result::REPLAY)
            ++replays;
        else
            ++rejected;
        EV_INFO << "CoJP silent discard, replay=" << (result == JoinContext::Result::REPLAY) << endl;
        return;
    }
    EV_INFO << "CoJP accepted pledge, persistent sequence=" << context.lastAccepted() << endl;
    if (par("withholdResponse").boolValue())
        return;
    MemoryOutputStream address;
    address.writeIpv6Address(local.toIpv6());
    auto reply = message(COAP_TYPE_NON, COAP_CODE_CHANGED, nextMid++, token(header));
    addCoapOption(reply, OSCORE, {});
    transmit("CoJP-configuration", proxy, COAP_PORT, reply, context.response(keys, address.getData()), 36); // AF42
    ++responses;
}

void CojpEndpoint::receiveResponse(const CoapHeader& header, const Bytes& payload)
{
    if (phase != Phase::REQUEST || header.getMessageType() != COAP_TYPE_ACK ||
            header.getCode() != COAP_CODE_CHANGED || header.getMessageId() != requestMid ||
            token(header) != clientToken || header.getOptionsArraySize() != 1 || option(header, 0, OSCORE) != Bytes{})
        return;
    auto configuration = context.verify(payload);
    if (!configuration) {
        ++rejected;
        return;
    }
    ++responses;
    MemoryInputStream address(configuration->registrarAddress);
    auto jrc = address.readIpv6Address();
    if (!jrc.isGlobal() || !mac->completeJoin(configuration->keys.beacon, configuration->keys.data)) {
        fail();
        return;
    }
    registrar = jrc;
    enrolled = true;
    phase = Phase::NEGOTIATION;
    EV_INFO << "CoJP enrolled with registrar=" << registrar << ", awaiting negotiated cell" << endl;
    rescheduleAfter(SimTime(10, SIMTIME_MS), timer);
}

void CojpEndpoint::finish()
{
    recordScalar("CoJP starts", starts);
    recordScalar("CoJP responses", responses);
    if (role == Role::PLEDGE) {
        recordScalar("CoJP request transmissions", attempts);
        recordScalar("CoJP enrolled", enrolled);
        recordScalar("CoJP failed", phase == Phase::FAILED);
        recordScalar("CoJP ordinary readings submitted", phase == Phase::SENT);
    }
    if (role == Role::PROXY)
        recordScalar("CoJP requests forwarded", forwarded);
    else
        recordScalar("CoJP invalid contexts", rejected);
    if (role == Role::REGISTRAR) {
        recordScalar("CoJP replay drops", replays);
        recordScalar("CoJP highest accepted sequence", context.lastAccepted());
    }
    ApplicationBase::finish();
}

} // namespace inet::cojp
