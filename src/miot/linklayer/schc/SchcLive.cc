// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/schc/Rule30.h"
#include "miot/linklayer/schc/UplinkFragment.h"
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
#include <deque>
#include <map>
#include <set>

namespace inet::schc {
using namespace omnetpp;
using lorawan::PortData;

// PPP is a local adapter to the INET host, never part of the radio payload.
class LiveSensor : public cSimpleModule {
    std::unique_ptr<Context> context;
    uint64_t nextRequestId = 0;
    cMessage *timeout = nullptr;
    Bytes full;
    std::deque<UplinkFragment> pending;
    std::vector<UplinkFragment> initial;
    UplinkFragment current;
    bool active = false, inFlight = false, awaiting = false;
    int budget = 51, attempts = 0, lastWindow = 0;
    bool probing = false, gotAck = false, retryDue = false;
    int waitingWindow = 0, finalAcksDropped = 0;
    void initialize() override {
        auto rules = par("rules").stdstringValue();
        context = std::make_unique<Context>(rules.empty() ? defaultContext() : Context::parse(rules));
        if (par("retransmissionTime").doubleValue() <= 0)
            throw cRuntimeError("SCHC retransmission timer must be positive");
        timeout = new cMessage("SCHC retransmission timeout");
    }
    void request(int port, const Bytes& bytes) {
        auto req = new PortData(port, bytes);
        req->requestStatus = true; req->requestStart = active && !probing; req->requestId = nextRequestId++;
        inFlight = true;
        send(req, "out");
    }
    void pump() {
        if (!active || inFlight || awaiting || pending.empty()) return;
        current = pending.front(); pending.pop_front(); gotAck = false;
        EV_INFO << "SCHC uplink kind=" << int(current.kind) << " window=" << current.window
                << " fcn=" << current.fcn << " bytes=" << lorawan::hex(current.encode()) << endl;
        request(20, current.encode());
    }
    void queueFragments() {
        try { initial = fragmentUplink(full, budget); }
        catch (const std::exception& e) { EV_WARN << "SCHC fragmentation failed: " << e.what() << endl; active = false; return; }
        pending.assign(initial.begin(), initial.end());
        lastWindow = initial.back().window;
        pump();
    }
    void response(const UplinkAck& ack) {
        if (!active || probing || (!ack.abort && ack.window > lastWindow)) return;
        gotAck = true; retryDue = false;
        if (ack.abort) { EV_WARN << "SCHC Receiver-Abort" << endl; active = false; pending.clear(); cancelEvent(timeout); return; }
        if (ack.complete && ack.window == lastWindow) {
            EV_INFO << "SCHC transfer complete window=" << ack.window << endl;
            active = false; pending.clear(); awaiting = false; cancelEvent(timeout); return;
        }
        if (ack.complete || ack.received.size() != 63) return;
        cancelEvent(timeout); awaiting = false; attempts = 0;
        std::string bitmap; for (bool b : ack.received) bitmap += b ? '1' : '0';
        EV_INFO << "SCHC ACK window=" << ack.window << " bitmap=" << bitmap << endl;
        std::deque<UplinkFragment> repair;
        for (const auto& fragment : initial) {
            if (fragment.kind != UplinkFragment::Regular || fragment.window != ack.window) continue;
            int first = 62 - fragment.fcn;
            for (size_t j = 0; j < fragment.payload.size() / 10; ++j) {
                int tile = first + j;
                if (!ack.received.at(tile)) {
                    Bytes data(fragment.payload.begin() + 10*j, fragment.payload.begin() + 10*(j+1));
                    repair.push_back({UplinkFragment::Regular, ack.window, 62-tile, data, 0});
                }
            }
        }
        bool missingLast = ack.window == lastWindow && !ack.received[62];
        if (!repair.empty() || missingLast) {
            EV_INFO << "SCHC repair tiles=" << repair.size() << " last=" << missingLast << endl;
            if (missingLast) repair.push_back(initial.back());
            else {
                // Before the next window, request this window; once All-1
                // has been sent, request the packet's last window.
                int requested = pending.empty() ? lastWindow : ack.window;
                repair.push_back({UplinkFragment::AckReq, requested, 0, {}, 0});
            }
            pending.insert(pending.begin(), repair.begin(), repair.end());
        } else if (ack.window == lastWindow) {
            EV_WARN << "SCHC RCS failure with no missing regular tile; Sender-Abort" << endl;
            pending.clear(); pending.push_back({UplinkFragment::SenderAbort, lastWindow, 63, {}, 0});
        }
        pump();
    }
    void retry() {
        retryDue = false; awaiting = false;
        if (attempts >= 8) {
            EV_WARN << "SCHC Sender-Abort after attempts=" << attempts << endl;
            pending.clear(); pending.push_back({UplinkFragment::SenderAbort, lastWindow, 63, {}, 0});
        } else if (waitingWindow == lastWindow) pending.push_front(initial.back());
        else pending.push_front({UplinkFragment::AckReq, waitingWindow, 0, {}, 0});
        pump();
    }
    void handleMessage(cMessage *msg) override {
        if (msg == timeout) {
            if (!active) return;
            if (inFlight) { retryDue = true; EV_INFO << "SCHC timeout deferred until MAC completion" << endl; }
            else retry();
            return;
        }
        if (!msg->arrivedOn("ipIn")) {
            if (auto started = dynamic_cast<lorawan::PortDataStarted *>(msg)) {
                if (active && !probing && (current.kind == UplinkFragment::All1 || current.kind == UplinkFragment::AckReq ||
                    (par("ackEachWindow").boolValue() && current.kind == UplinkFragment::Regular &&
                     current.fcn - int(current.payload.size()/10) + 1 == 0))) {
                    if (current.kind != UplinkFragment::Regular) ++attempts;
                    waitingWindow = current.window; awaiting = true; retryDue = false;
                    cancelEvent(timeout);
                    scheduleAt(simTime() + simtime_t(par("retransmissionTime")), timeout);
                    EV_INFO << "SCHC timer started request=" << started->requestId << " attempts=" << attempts << endl;
                }
            } else if (auto result = dynamic_cast<lorawan::PortDataResult *>(msg)) {
                EV_INFO << "SCHC MAC result request=" << result->requestId << " sizeRejected=" << result->sizeRejected
                        << " budget=" << result->applicationBudget << " counter=" << result->counter << endl;
                inFlight = false;
                if (active && probing) {
                    probing = false;
                    if (result->sizeRejected) { budget = result->applicationBudget; queueFragments(); }
                    else active = false;
                } else if (active && result->sizeRejected) {
                    // Do not advance a tile on MAC rejection. Split this regular
                    // fragment against the newly reported transmission budget.
                    budget = result->applicationBudget;
                    if (current.kind == UplinkFragment::Regular && budget >= 11) {
                        int n = (budget - 1) / 10;
                        std::deque<UplinkFragment> split;
                        for (size_t pos = 0; pos < current.payload.size(); pos += n*10) {
                            size_t end = std::min(current.payload.size(), pos + n*10);
                            split.push_back({UplinkFragment::Regular, current.window, current.fcn-int(pos/10),
                                             Bytes(current.payload.begin()+pos, current.payload.begin()+end), 0});
                        }
                        pending.insert(pending.begin(), split.begin(), split.end());
                    } else { EV_WARN << "SCHC fragment cannot fit current budget=" << budget << endl; active = false; }
                    pump();
                } else if (active) {
                    if (current.kind == UplinkFragment::SenderAbort) active = false;
                    else if (retryDue && !gotAck) retry();
                    pump();
                }
            } else if (auto data = dynamic_cast<PortData *>(msg)) {
                if (data->port == 20 && par("fragmentation").boolValue()) {
                    auto ack = UplinkAck::decode(data->bytes);
                    if (ack && ack->complete && finalAcksDropped < par("dropFinalAcks").intValue()) {
                        ++finalAcksDropped; EV_INFO << "SCHC fault dropped final ACK" << endl;
                    } else if (ack) response(*ack);
                } else if (par("downlink").boolValue()) {
                    auto bytes = context->decompress(data->port, data->bytes, Direction::Downlink);
                    if (bytes) {
                        EV_INFO << "Live IPv6 downlink output=" << lorawan::hex(*bytes) << endl;
                        auto packet = new Packet("reconstructed IPv6 downlink");
                        packet->insertAtBack(makeShared<BytesChunk>(*bytes));
                        auto header = makeShared<PppHeader>();
                        header->setProtocol(ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6));
                        packet->insertAtFront(header); packet->insertAtBack(makeShared<PppTrailer>()); send(packet, "ipOut");
                    } else EV_WARN << "Invalid SCHC downlink" << endl;
                }
            }
            delete msg; return;
        }
        auto p = check_and_cast<Packet *>(msg);
        auto h = p->popAtFront<PppHeader>(); p->popAtBack<PppTrailer>(PPP_TRAILER_LENGTH);
        if (h->getProtocol() != ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6)) { delete p; return; }
        auto bytes = p->peekDataAsBytes()->getBytes(); delete p;
        if (bytes.size() >= 40 && bytes[6] != 17) return;
        auto encoded = context->compress(bytes, Direction::Uplink);
        if (!encoded) { EV_WARN << "Invalid or unsupported IPv6 UDP packet" << endl; return; }
        if (par("uncompressed").boolValue()) encoded = Encoded{22, bytes};
        EV_INFO << "Live IPv6 input=" << lorawan::hex(bytes) << " port=" << encoded->port << " residue=" << lorawan::hex(encoded->bytes) << endl;
        if (par("fragmentation").boolValue()) {
            if (active || inFlight) { EV_WARN << "SCHC transfer already active; datagram discarded" << endl; return; }
            active = true; probing = true; awaiting = false; retryDue = false; attempts = 0;
            full = Bytes{uint8_t(encoded->port)}; full.insert(full.end(), encoded->bytes.begin(), encoded->bytes.end());
        }
        request(encoded->port, encoded->bytes);
    }
  public:
    ~LiveSensor() override { cancelAndDelete(timeout); }
};
Define_Module(LiveSensor);

class LiveSink : public cSimpleModule {
    std::unique_ptr<Context> context;
    struct Identity { uint32_t address; uint64_t generation; };
    std::map<lorawan::Bytes, Identity> devices;
    struct Assembly {
        std::map<int, Bytes> tiles;
        Bytes last;
        uint32_t rcs = 0;
        bool haveAll1 = false, delivered = false;
        int lastWindow = 0, requests = 0;
        simtime_t expires;
    };
    using Key = std::pair<uint32_t, uint64_t>;
    std::map<Key, Assembly> assemblies;
    cMessage *expiry = nullptr;
    int regularCount = 0;
    bool expiredOnce = false;
    void initialize() override {
        auto rules = par("rules").stdstringValue();
        context = std::make_unique<Context>(rules.empty() ? defaultContext() : Context::parse(rules));
        if (par("inactivityTime").doubleValue() <= 0 || par("inactivityAfterExpiry").doubleValue() < 0)
            throw cRuntimeError("Invalid SCHC inactivity timer");
        expiry = new cMessage("SCHC inactivity");
    }
    void scheduleExpiry() {
        cancelEvent(expiry);
        simtime_t first = SimTime::getMaxTime();
        for (auto& item : assemblies) first = std::min(first, item.second.expires);
        if (first != SimTime::getMaxTime()) scheduleAt(first, expiry);
    }
    void ack(const Key& key, const UplinkAck& value) {
        auto data = new PortData(20, value.encode());
        data->deviceAddress = key.first; data->sessionGeneration = key.second;
        EV_INFO << "SCHC downlink ACK window=" << value.window << " complete=" << value.complete
                << " abort=" << value.abort << " bytes=" << lorawan::hex(data->bytes) << endl;
        send(data, "out");
    }
    void deliver(const Bytes& packet, const Key& key) {
        if (packet.empty()) return;
        auto bytes = context->decompress(packet.front(), Bytes(packet.begin()+1, packet.end()), Direction::Uplink);
        if (par("downlink").boolValue() && bytes && bytes->size() >= 40)
            devices[lorawan::Bytes(bytes->begin()+8, bytes->begin()+24)] = {key.first, key.second};
        if (!bytes) { EV_WARN << "Invalid SCHC packet" << endl; return; }
        EV_INFO << "Live IPv6 output=" << lorawan::hex(*bytes) << endl;
        auto p = new Packet("reconstructed IPv6"); p->insertAtBack(makeShared<BytesChunk>(*bytes));
        auto h = makeShared<PppHeader>();
        h->setProtocol(ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6));
        p->insertAtFront(h); p->insertAtBack(makeShared<PppTrailer>()); send(p, "ipOut");
    }
    void feedback(const Key& key, Assembly& a) {
        if (++a.requests > 8) { ack(key, {a.lastWindow, false, {}, true}); assemblies.erase(key); scheduleExpiry(); return; }
        if (a.delivered) { ack(key, {a.lastWindow, true, {}, false}); return; }
        Bytes candidate;
        int expected = 0; bool contiguous = true;
        for (auto& tile : a.tiles) {
            if (tile.first != expected++) contiguous = false;
            candidate.insert(candidate.end(), tile.second.begin(), tile.second.end());
        }
        candidate.insert(candidate.end(), a.last.begin(), a.last.end());
        if (a.haveAll1 && contiguous && uplinkRcs(candidate) == a.rcs) {
            a.delivered = true; deliver(candidate, key);
            ack(key, {a.lastWindow, true, {}, false}); return;
        }
        int window = 0;
        for (; window < a.lastWindow; ++window) {
            bool missing = false;
            for (int i=0; i<63; ++i) if (!a.tiles.count(window*63+i)) { missing = true; break; }
            if (missing) break;
        }
        std::vector<bool> received(63, false);
        for (int i=0; i<63; ++i) received[i] = a.tiles.count(window*63+i);
        // RFC 8724 section 8.2.2.1 assigns the rightmost bit in the
        // last window to the tile carried without an index in All-1.
        if (window == a.lastWindow && a.haveAll1) received[62] = true;
        ack(key, {window, false, received, false});
    }
    void fragment(PortData *data) {
        auto f = UplinkFragment::decode(data->bytes);
        if (!f) { EV_WARN << "Invalid SCHC fragment" << endl; return; }
        Key key{data->deviceAddress, data->sessionGeneration};
        // Fault injection is after the server has deduplicated gateway copies.
        if (f->kind == UplinkFragment::Regular && ++regularCount == par("dropRegular").intValue()) {
            EV_INFO << "SCHC fault dropped regular fragment window=" << f->window << " fcn=" << f->fcn << endl; return;
        }
        if (f->kind == UplinkFragment::SenderAbort) {
            EV_INFO << "SCHC receiver observed Sender-Abort" << endl;
            assemblies.erase(key); scheduleExpiry(); return;
        }
        auto it = assemblies.find(key);
        // A new first tile starts a subsequent serialized transfer after delivery.
        if (it != assemblies.end() && it->second.delivered && f->kind == UplinkFragment::Regular && f->window == 0 && f->fcn == 62)
            assemblies.erase(it);
        auto& a = assemblies[key];
        auto lifetime = expiredOnce && par("inactivityAfterExpiry").doubleValue() > 0
                      ? par("inactivityAfterExpiry").doubleValue() : par("inactivityTime").doubleValue();
        a.expires = simTime() + simtime_t(lifetime); scheduleExpiry();
        if (f->kind == UplinkFragment::Regular) {
            a.lastWindow = std::max(a.lastWindow, f->window);
            if (f->payload.empty() || f->payload.size()%10 || 62-f->fcn+int(f->payload.size()/10)>63) {
                EV_WARN << "Invalid SCHC regular tiles" << endl; return;
            }
            for (size_t j=0; j<f->payload.size()/10; ++j) {
                int index = f->window*63 + 62-f->fcn + j;
                Bytes tile(f->payload.begin()+10*j, f->payload.begin()+10*(j+1));
                auto [pos, inserted] = a.tiles.emplace(index, tile);
                if (!inserted && pos->second != tile) { EV_WARN << "Conflicting SCHC tile" << endl; assemblies.erase(key); scheduleExpiry(); return; }
            }
            if (par("ackEachWindow").boolValue() && f->fcn-int(f->payload.size()/10)+1 == 0) {
                a.lastWindow = f->window;
                feedback(key, a);
            }
        } else if (f->kind == UplinkFragment::All1) {
            a.haveAll1 = true; a.lastWindow = f->window; a.last = f->payload; a.rcs = f->rcs;
            if (par("corruptRcs").boolValue()) { a.rcs ^= 1; EV_INFO << "SCHC fault corrupted RCS" << endl; }
            feedback(key, a);
        } else if (f->kind == UplinkFragment::AckReq) feedback(key, a);
    }
    void handleMessage(cMessage *msg) override {
        if (msg == expiry) {
            for (auto it = assemblies.begin(); it != assemblies.end();) {
                if (it->second.expires <= simTime()) {
                    if (!it->second.delivered) {
                        expiredOnce = true; EV_WARN << "SCHC inactivity expired" << endl;
                        ack(it->first, {it->second.lastWindow, false, {}, true});
                    }
                    it = assemblies.erase(it);
                } else ++it;
            }
            scheduleExpiry(); return;
        }
        if (msg->arrivedOn("ipIn")) {
            if (!par("downlink").boolValue()) { delete msg; return; }
            auto packet = check_and_cast<Packet *>(msg);
            auto header = packet->popAtFront<PppHeader>(); packet->popAtBack<PppTrailer>(PPP_TRAILER_LENGTH);
            if (header->getProtocol() != ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6)) { delete packet; return; }
            auto bytes = packet->peekDataAsBytes()->getBytes(); delete packet;
            if (bytes.size() < 40 || bytes[6] != 17) return;
            auto device = devices.find(lorawan::Bytes(bytes.begin()+24, bytes.begin()+40));
            auto encoded = context->compress(bytes, Direction::Downlink);
            if (device == devices.end() || !encoded) { EV_WARN << "Unknown device or invalid downlink" << endl; return; }
            auto data = new PortData(encoded->port, encoded->bytes);
            data->deviceAddress = device->second.address; data->sessionGeneration = device->second.generation;
            EV_INFO << "Live IPv6 downlink input=" << lorawan::hex(bytes) << " address=" << data->deviceAddress << endl;
            send(data, "out"); return;
        }
        auto data = check_and_cast<PortData *>(msg);
        if (data->port == 20 && par("fragmentation").boolValue()) fragment(data);
        else {
            Bytes full{uint8_t(data->port)}; full.insert(full.end(), data->bytes.begin(), data->bytes.end());
            deliver(full, {data->deviceAddress, data->sessionGeneration});
        }
        delete data;
    }
  public:
    ~LiveSink() override { cancelAndDelete(expiry); }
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
