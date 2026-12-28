// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/schc/Rule30.h"
#include "miot/linklayer/lorawan/PortData.h"
#include "inet/common/InitStages.h"
#include "inet/common/ProtocolGroup.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/ppp/PppFrame_m.h"
#include "inet/networklayer/common/NetworkInterface.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/networklayer/ipv6/Ipv6RoutingTable.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include <memory>
#include <map>
#include <set>

namespace inet::schc {
using namespace omnetpp;
using lorawan::PortData;

// PPP is a local adapter to the INET host, never part of the radio payload.
class LiveSensor : public cSimpleModule {
    std::unique_ptr<Context> context;
    uint64_t nextRequestId = 0;
    void initialize() override {
        auto rules = par("rules").stdstringValue();
        context = std::make_unique<Context>(rules.empty() ? defaultContext() : Context::parse(rules));
    }
    void handleMessage(cMessage *msg) override {
        if (!msg->arrivedOn("ipIn")) {
            if (auto result = dynamic_cast<lorawan::PortDataResult *>(msg))
                EV_INFO << "SCHC MAC result request=" << result->requestId << " sizeRejected=" << result->sizeRejected
                        << " budget=" << result->applicationBudget << " counter=" << result->counter << endl;
            else if (auto data = dynamic_cast<PortData *>(msg); data && par("downlink").boolValue()) {
                auto bytes = context->decompress(data->port, data->bytes, Direction::Downlink);
                if (bytes) {
                    EV_INFO << "Live IPv6 downlink output=" << lorawan::hex(*bytes) << endl;
                    auto packet = new Packet("reconstructed IPv6 downlink");
                    packet->insertAtBack(makeShared<BytesChunk>(*bytes));
                    auto header = makeShared<PppHeader>();
                    header->setProtocol(ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6));
                    packet->insertAtFront(header);
                    packet->insertAtBack(makeShared<PppTrailer>());
                    send(packet, "ipOut");
                } else EV_WARN << "Invalid SCHC downlink" << endl;
            }
            delete msg; return;
        }
        auto p = check_and_cast<Packet *>(msg);
        auto h = p->popAtFront<PppHeader>();
        p->popAtBack<PppTrailer>(PPP_TRAILER_LENGTH);
        if (h->getProtocol() != ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6)) { delete p; return; }
        auto bytes = p->peekDataAsBytes()->getBytes();
        delete p;
        // Link-local discovery is outside this point-to-point profile.
        if (bytes.size() >= 40 && bytes[6] != 17) return;
        auto encoded = context->compress(bytes, Direction::Uplink);
        if (!encoded) { EV_WARN << "Invalid or unsupported IPv6 UDP packet" << endl; return; }
        if (par("uncompressed").boolValue()) encoded = Encoded{22, bytes};
        EV_INFO << "Live IPv6 input=" << lorawan::hex(bytes) << " port=" << encoded->port << " residue=" << lorawan::hex(encoded->bytes) << endl;
        auto request = new PortData(encoded->port, encoded->bytes);
        request->requestStatus = true;
        request->requestId = nextRequestId++;
        send(request, "out");
    }
};
Define_Module(LiveSensor);

class LiveSink : public cSimpleModule {
    std::unique_ptr<Context> context;
    struct Identity { uint32_t address; uint64_t generation; };
    std::map<lorawan::Bytes, Identity> devices;
    void initialize() override {
        auto rules = par("rules").stdstringValue();
        context = std::make_unique<Context>(rules.empty() ? defaultContext() : Context::parse(rules));
    }
    void handleMessage(cMessage *msg) override {
        if (msg->arrivedOn("ipIn")) {
            if (!par("downlink").boolValue()) { delete msg; return; }
            auto packet = check_and_cast<Packet *>(msg);
            auto header = packet->popAtFront<PppHeader>();
            packet->popAtBack<PppTrailer>(PPP_TRAILER_LENGTH);
            if (header->getProtocol() != ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6)) { delete packet; return; }
            auto bytes = packet->peekDataAsBytes()->getBytes();
            delete packet;
            if (bytes.size() < 40 || bytes[6] != 17) return;
            auto device = devices.find(lorawan::Bytes(bytes.begin() + 24, bytes.begin() + 40));
            auto encoded = context->compress(bytes, Direction::Downlink);
            if (device == devices.end() || !encoded) { EV_WARN << "Unknown device or invalid downlink" << endl; return; }
            auto data = new PortData(encoded->port, encoded->bytes);
            data->deviceAddress = device->second.address;
            data->sessionGeneration = device->second.generation;
            EV_INFO << "Live IPv6 downlink input=" << lorawan::hex(bytes) << " address=" << data->deviceAddress << endl;
            send(data, "out");
            return;
        }
        auto data = check_and_cast<PortData *>(msg);
        auto bytes = context->decompress(data->port, data->bytes, Direction::Uplink);
        if (par("downlink").boolValue() && bytes && bytes->size() >= 40)
            devices[lorawan::Bytes(bytes->begin() + 8, bytes->begin() + 24)] = {data->deviceAddress, data->sessionGeneration};
        delete data;
        if (!bytes) { EV_WARN << "Invalid SCHC packet" << endl; return; }
        EV_INFO << "Live IPv6 output=" << lorawan::hex(*bytes) << endl;
        auto packet = new Packet("reconstructed IPv6");
        packet->insertAtBack(makeShared<BytesChunk>(*bytes));
        auto header = makeShared<PppHeader>();
        header->setProtocol(ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6));
        packet->insertAtFront(header);
        packet->insertAtBack(makeShared<PppTrailer>());
        send(packet, "ipOut");
    }
};
Define_Module(LiveSink);

class LiveUdp : public cSimpleModule, public UdpSocket::ICallback {
    UdpSocket socket;
    cMessage *timer = nullptr;
    struct EchoEvent : cMessage {
        Packet *packet;
        L3Address destination;
        EchoEvent(Packet *packet, L3Address destination) : cMessage("echo delay"), packet(packet), destination(destination) {}
        ~EchoEvent() override { delete packet; }
    };
    std::set<EchoEvent *> echoes;
    int delivered = 0, sent = 0;
    int numInitStages() const override { return NUM_INIT_STAGES; }
    void initialize(int stage) override {
        if (stage == INITSTAGE_APPLICATION_LAYER) {
            if (par("sendCount").intValue() < 1 || par("sendInterval").doubleValue() <= 0 || par("echoDelay").doubleValue() < 0)
                throw cRuntimeError("Invalid live UDP timing");
            auto host = getParentModule();
            auto table = check_and_cast<IInterfaceTable *>(host->getSubmodule("interfaceTable"));
            auto iface = table->findInterfaceByName("ppp0");
            if (!iface) throw cRuntimeError("Live SCHC requires ppp0");
            Ipv6Address local(par("localAddress").stringValue()), peer(par("peerAddress").stringValue());
            iface->getProtocolDataForUpdate<Ipv6InterfaceData>()->assignAddress(local, false, SIMTIME_ZERO, SIMTIME_ZERO);
            auto routing = check_and_cast<Ipv6RoutingTable *>(host->getSubmodule("ipv6")->getSubmodule("routingTable"));
            routing->addStaticRoute(peer, 128, iface->getInterfaceId(), Ipv6Address::UNSPECIFIED_ADDRESS);
            if (*par("secondPeerAddress").stringValue())
                routing->addStaticRoute(Ipv6Address(par("secondPeerAddress").stringValue()), 128, iface->getInterfaceId(), Ipv6Address::UNSPECIFIED_ADDRESS);
            socket.setOutputGate(gate("socketOut")); socket.setCallback(this);
            socket.bind(L3Address(local), par("localPort"));
            if (par("sender").boolValue()) { timer = new cMessage("send"); scheduleAt(par("startTime"), timer); }
        }
    }
    void handleMessage(cMessage *msg) override {
        if (msg == timer) {
            auto packet = new Packet("reading");
            packet->insertAtBack(makeShared<BytesChunk>(lorawan::fromHex(par("payload").stdstringValue())));
            socket.sendTo(packet, L3Address(Ipv6Address(par("peerAddress").stringValue())), par("peerPort"));
            if (++sent < par("sendCount").intValue()) scheduleAt(simTime() + simtime_t(par("sendInterval")), timer);
        } else if (msg->isSelfMessage()) {
            auto event = check_and_cast<EchoEvent *>(msg);
            socket.sendTo(event->packet, event->destination, par("peerPort"));
            event->packet = nullptr;
            echoes.erase(event);
            delete event;
        } else socket.processMessage(msg);
    }
    void socketDataArrived(UdpSocket *, Packet *packet) override {
        auto bytes = packet->peekDataAsBytes()->getBytes();
        if (bytes != lorawan::fromHex(par("payload").stdstringValue())) throw cRuntimeError("Incorrect live UDP payload");
        ++delivered; EV_INFO << "Verified live UDP delivery=" << lorawan::hex(bytes) << endl;
        if (par("echo").boolValue()) {
            auto reply = new Packet("echo");
            reply->insertAtBack(makeShared<BytesChunk>(bytes));
            auto event = new EchoEvent(reply, packet->getTag<L3AddressInd>()->getSrcAddress());
            echoes.insert(event);
            scheduleAt(simTime() + simtime_t(par("echoDelay")), event);
        }
        delete packet;
    }
    void socketErrorArrived(UdpSocket *, Indication *indication) override { EV_WARN << "UDP error: " << indication->getName() << endl; delete indication; }
    void socketClosed(UdpSocket *) override {}
    void finish() override { recordScalar("verifiedDatagrams", delivered); }
  public:
    ~LiveUdp() override { cancelAndDelete(timer); for (auto event : echoes) cancelAndDelete(event); }
};
Define_Module(LiveUdp);
} // namespace inet::schc
