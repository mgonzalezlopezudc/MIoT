// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/matter/MatterTlv.h"

#include <algorithm>
#include <memory>
#include <sstream>

#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NetworkInterface.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/transportlayer/common/L4PortTag_m.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"

namespace inet::matter {

namespace {
using Bytes = std::vector<uint8_t>;
constexpr int PORT = 5540;
constexpr size_t HEADER = 14, TRAILER = 16;
constexpr uint8_t REQUEST = 0x05; // Initiator, needs acknowledgment
constexpr uint8_t REPLY = 0x02; // Carries acknowledgment

void append(Bytes& bytes, uint32_t value, unsigned width)
{
    for (unsigned i = 0; i < width; ++i)
        bytes.push_back(uint8_t(value >> (8 * i)));
}

uint32_t readLittle(const Bytes& bytes, size_t offset, unsigned width)
{
    uint32_t value = 0;
    for (unsigned i = 0; i < width; ++i)
        value |= uint32_t(bytes[offset + i]) << (8 * i);
    return value;
}

// Unicast session without optional node IDs or extensions. The zero trailer
// accounts for the authentication tag's size without simulating encryption.
Bytes frame(const Interaction& interaction, uint16_t session, uint32_t counter,
            uint16_t exchange, uint32_t acknowledged = 0)
{
    Bytes result{0};
    append(result, session, 2);
    result.push_back(0);
    append(result, counter, 4);
    result.push_back(acknowledged ? REPLY : REQUEST);
    result.push_back(uint8_t(interaction.op));
    append(result, exchange, 2);
    append(result, 1, 2); // Interaction Model protocol
    if (acknowledged)
        append(result, acknowledged, 4);
    auto body = encode(interaction);
    result.insert(result.end(), body.begin(), body.end());
    result.resize(result.size() + TRAILER);
    return result;
}
} // namespace

class MatterEndpoint : public ApplicationBase, public UdpSocket::ICallback, public cListener
{
    UdpSocket socket;
    Ipv6Address local, peer, nextHop;
    NetworkInterface *nic = nullptr;
    bool controller = false, on = false;
    uint16_t localSession = 0, peerSession = 0, endpoint = 0;
    uint32_t sentCounter = 0, receivedCounter = 0, version = 0;
    std::vector<Interaction> actions;
    size_t index = 0;
    cMessage *timer = nullptr;
    int attempts = 0, completed = 0, retries = 0, timeouts = 0;
    int commands = 0, duplicates = 0, rejected = 0;
    Bytes request, response;

    bool discover = false;
    using cListener::finish;
    void receiveSignal(cComponent *, simsignal_t, const char *address, cObject *) override {
        Enter_Method_Silent();
        if (!discover || !peer.isUnspecified() || index == actions.size()) return;
        Ipv6Address candidate(address);
        if (candidate.isUnspecified() || candidate.isMulticast() || candidate == local) return;
        peer = candidate;
        EV_INFO << "Matter controller discovered " << peer << endl;
        scheduleAt(std::max(simTime(), SimTime(par("startTime"))), timer);
    }
    void initialize(int stage) override;
    void handleStartOperation(LifecycleOperation *) override;
    void handleStopOperation(LifecycleOperation *) override;
    void handleCrashOperation(LifecycleOperation *operation) override { handleStopOperation(operation); }
    void handleMessageWhenUp(cMessage *msg) override;
    void socketDataArrived(UdpSocket *, Packet *packet) override;
    void socketErrorArrived(UdpSocket *, Indication *error) override { delete error; }
    void socketClosed(UdpSocket *) override {}
    void transmit(const Bytes& bytes);
    bool receiveFrame(const Bytes& bytes);
    void serve(const Interaction& action, uint16_t exchange);
    void finish() override;

  public:
    ~MatterEndpoint() override { cancelAndDelete(timer); }
};

Define_Module(MatterEndpoint);

void MatterEndpoint::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage != INITSTAGE_LOCAL)
        return;
    nic = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
    local = Ipv6Address(par("localAddress").stringValue());
    peer = Ipv6Address(par("peerAddress").stringValue());
    nextHop = Ipv6Address(par("nextHopAddress").stringValue());
    controller = par("role").stdstringValue() == "controller";
    discover = *par("discoveryModule").stringValue();
    if (discover && (!controller || !peer.isUnspecified() || !par("resolvePeer").boolValue()))
        throw cRuntimeError("Discovery requires a controller with peer :: and route resolution");
    localSession = checked_int_cast<uint16_t>(par("localSessionId").intValue());
    peerSession = checked_int_cast<uint16_t>(par("peerSessionId").intValue());
    endpoint = checked_int_cast<uint16_t>(par("endpoint").intValue());
    if (!localSession || !peerSession || !endpoint || endpoint == 0xffff || local == peer ||
        local.isUnspecified() || (!discover && peer.isUnspecified()) || local.isMulticast() || peer.isMulticast() ||
        (!discover && nextHop.isUnspecified()) || nextHop.isMulticast() || nextHop == local ||
        (!controller && par("role").stdstringValue() != "light"))
        throw cRuntimeError("Invalid Matter role, peer addresses, endpoint or session IDs");
    on = par("initiallyOn");
    if (controller) {
        if (par("startTime").doubleValue() < 0 || par("interval").doubleValue() < 0 ||
            par("retryTimeout").doubleValue() <= 0 || par("maxRetries").intValue() < 0 ||
            par("maxRetries").intValue() >= INT_MAX)
            throw cRuntimeError("Invalid Matter timing or retry budget");
        std::istringstream input(par("actions").stringValue());
        for (std::string verb; input >> verb; ) {
            if (verb == "read")
                actions.push_back({Op::Read, endpoint});
            else if (verb == "off" || verb == "on" || verb == "toggle")
                actions.push_back({Op::Invoke, endpoint, uint8_t(verb == "off" ? 0 : verb == "on" ? 1 : 2)});
            else
                throw cRuntimeError("Unknown Matter action '%s'", verb.c_str());
        }
        if (actions.empty() || actions.size() > UINT16_MAX)
            throw cRuntimeError("Specify 1 to 65535 Matter actions");
        timer = new cMessage("MatterRequest");
    }
}

void MatterEndpoint::handleStartOperation(LifecycleOperation *)
{
    socket.setOutputGate(gate("socketOut"));
    socket.setCallback(this);
    socket.bind(PORT);
    if (discover)
        getModuleFromPar<cModule>(par("discoveryModule"), this)->subscribe(registerSignal("matterServiceAddress"), this);
    else if (controller && index < actions.size())
        scheduleAt(std::max(simTime(), SimTime(par("startTime"))), timer);
    else if (!controller)
        emit(registerSignal("onOff"), on);
}

void MatterEndpoint::handleStopOperation(LifecycleOperation *)
{
    if (timer)
        cancelEvent(timer);
    if (discover) {
        getModuleFromPar<cModule>(par("discoveryModule"), this)->unsubscribe(registerSignal("matterServiceAddress"), this);
        peer = Ipv6Address();
    }
    socket.destroy();
}

void MatterEndpoint::transmit(const Bytes& bytes)
{
    auto packet = new Packet(controller ? "MatterRequest" : "MatterResponse");
    packet->insertAtBack(makeShared<BytesChunk>(bytes));
    packet->addTag<L3AddressReq>()->setSrcAddress(local);
    if (!par("routeViaIp").boolValue())
        packet->addTag<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
    if (!par("resolvePeer").boolValue())
        packet->addTag<NextHopAddressReq>()->setNextHopAddress(nextHop);
    emit(packetSentSignal, packet);
    socket.sendTo(packet, peer, PORT);
}

void MatterEndpoint::handleMessageWhenUp(cMessage *msg)
{
    if (msg != timer) {
        socket.processMessage(msg);
        return;
    }
    if (!attempts)
        request = frame(actions[index], peerSession, ++sentCounter, uint16_t(index + 1));
    else if (attempts > par("maxRetries").intValue()) {
        ++timeouts;
        EV_WARN << "Matter exchange " << index + 1 << " timed out, stopping script" << endl;
        index = actions.size();
        return;
    }
    else
        ++retries;
    ++attempts;
    transmit(request);
    scheduleAfter(par("retryTimeout"), timer);
}

void MatterEndpoint::socketDataArrived(UdpSocket *, Packet *packet)
{
    std::unique_ptr<Packet> owner(packet);
    emit(packetReceivedSignal, packet);
    auto addresses = packet->getTag<L3AddressInd>();
    if (addresses->getSrcAddress() != peer || addresses->getDestAddress() != local ||
        packet->getTag<L4PortInd>()->getSrcPort() != PORT ||
        packet->getTag<InterfaceInd>()->getInterfaceId() != nic->getInterfaceId() ||
        !receiveFrame(packet->peekDataAsBytes()->getBytes()))
        ++rejected;
}

bool MatterEndpoint::receiveFrame(const Bytes& bytes)
{
    size_t offset = HEADER + (controller ? 4 : 0);
    if (bytes.size() <= offset + TRAILER || bytes[0] || readLittle(bytes, 1, 2) != localSession ||
        bytes[3] || bytes[8] != (controller ? REPLY : REQUEST) || readLittle(bytes, 12, 2) != 1)
        return false;
    auto counter = readLittle(bytes, 4, 4);
    auto exchange = uint16_t(readLittle(bytes, 10, 2));
    if (!counter || counter < receivedCounter || !exchange)
        return false;
    // Only one exchange can be outstanding. Replay the cached response for
    // a byte-identical retry, without applying a Toggle a second time.
    if (!controller && bytes == request) {
        ++duplicates;
        transmit(response);
        return true;
    }
    if (counter == receivedCounter)
        return false;
    auto action = decode(Op(bytes[9]), Bytes(bytes.begin() + offset, bytes.end() - TRAILER));
    if (!action || action->endpoint != endpoint)
        return false;
    if (!controller) {
        if (action->op != Op::Read && action->op != Op::Invoke)
            return false;
        receivedCounter = counter;
        request = bytes;
        serve(*action, exchange);
        return true;
    }
    if (!attempts || index >= actions.size() || exchange != index + 1 || readLittle(bytes, HEADER, 4) != sentCounter)
        return false;
    const auto& expected = actions[index];
    if (expected.op == Op::Read ? action->op != Op::Report :
            action->op != Op::Response || action->command != expected.command)
        return false;
    if (action->op == Op::Report)
        EV_INFO << "Matter report on=" << int(action->on) << " version=" << action->dataVersion << endl;
    receivedCounter = counter;
    ++completed;
    cancelEvent(timer);
    attempts = 0;
    if (++index < actions.size())
        scheduleAfter(par("interval"), timer);
    return true;
}

void MatterEndpoint::serve(const Interaction& action, uint16_t exchange)
{
    Interaction reply{Op::Report, endpoint, 0, on, version};
    if (action.op == Op::Invoke) {
        ++commands;
        bool next = action.command == 2 ? !on : action.command == 1;
        if (on != next) {
            on = next;
            ++version;
            emit(registerSignal("onOff"), on);
        }
        EV_INFO << "Matter command=" << int(action.command) << " on=" << int(on) << " version=" << version << endl;
        reply = {Op::Response, endpoint, action.command};
    }
    response = frame(reply, peerSession, ++sentCounter, exchange, receivedCounter);
    if (sentCounter != 1 || !par("dropFirstResponse").boolValue())
        transmit(response);
}

void MatterEndpoint::finish()
{
    recordScalar("rejected", rejected);
    if (controller) {
        recordScalar("completed", completed);
        recordScalar("retries", retries);
        recordScalar("timeouts", timeouts);
    }
    else {
        recordScalar("commands", commands);
        recordScalar("duplicates", duplicates);
        recordScalar("finalOn", on);
    }
    ApplicationBase::finish();
}

} // namespace inet::matter
