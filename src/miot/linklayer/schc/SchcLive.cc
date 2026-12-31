// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/schc/SchcContext.h"
#include "miot/linklayer/schc/MulticastReceiver.h"
#include "miot/linklayer/schc/DownlinkFragment.h"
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
using lorawan::PortSessionEstablished;

static uint64_t bigEndian64(const Bytes& bytes)
{
    uint64_t result = 0;
    for (auto byte : bytes) result = (result << 8) | byte;
    return result;
}

// One live rule per endpoint. The MAC and server announce their own
// installation events independently. Neither supplies the synthetic key.
static void renewContext(cSimpleModule& owner, Context& context, const PortSessionEstablished& session)
{
    auto dev = lorawan::fromHex(owner.par("iidDevEui").stdstringValue());
    auto key = lorawan::fromHex(owner.par("iidNextAppSKey").stdstringValue());
    if (dev.size() != 8 || bigEndian64(dev) != session.deviceEui ||
        owner.par("iidNextJoinNonce").intValue() != session.joinNonce || key.size() != 16 ||
        key == lorawan::fromHex(owner.par("iidAppSKey").stdstringValue()))
        throw cRuntimeError("SCHC session requires a matching DevEUI, JoinNonce and new application key");
    Rule rule = sessionRule(dev, key);
    uint64_t prefix = 0, iid = 0;
    for (const auto& field : rule.fields) {
        if (field.direction != Direction::Uplink) continue;
        if (field.field == Field::DevicePrefix) prefix = bigEndian64(field.target);
        if (field.field == Field::DeviceIid) iid = bigEndian64(field.target);
    }
    context = Context({rule});
    auto address = Ipv6Address(prefix, iid).str();
    owner.emit(cComponent::registerSignal("schcDeviceAddressChanged"), address.c_str());
}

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
    // Keep ACK-Always separate from the port 20 uplink transaction.
    Bits received;
    Bytes lastAck;
    int downWindow = 0, ackAttempts = 0;
    bool finalReceived = false;
    std::optional<uint64_t> ackRequest;
    cMessage *opportunity = nullptr, *receiverExpiry = nullptr;
    simtime_t opportunityInterval;
    MulticastReceiver multicast;
    int multicastGroup = -1;
    cMessage *multicastExpiry = nullptr;

    void receiveMulticast(const PortData& data) {
        // RFC 9011 §5.6.1 permits only one transfer on this FPort. Bind
        // it to the link service's group until completion or expiry.
        if (data.port != 21) {
            if (data.port != 20) deliverDownlink(data.port, data.bytes);
            return;
        }
        int group = data.getArrivalGate()->getIndex();
        if (!received.empty() || (multicastGroup >= 0 && multicastGroup != group)) return;
        auto before = multicast.bufferedBits();
        auto packet = multicast.receive(data.bytes);
        if (!multicast.bufferedBits()) {
            cancelEvent(multicastExpiry);
            multicastGroup = -1;
        } else if (multicast.bufferedBits() > before) {
            multicastGroup = group;
            rescheduleAt(simTime() + simtime_t(par("receiverInactivity")), multicastExpiry);
        }
        if (packet)
            deliverDownlink(packet->front(), Bytes(packet->begin() + 1, packet->end()));
    }

    void deliverDownlink(int port, const Bytes& residue) {
        auto bytes = context->decompress(port, residue, Direction::Downlink);
        if (!bytes) { EV_WARN << "Invalid SCHC downlink" << endl; return; }
        EV_INFO << "Live IPv6 downlink output=" << lorawan::hex(*bytes) << endl;
        auto packet = new Packet("reconstructed IPv6 downlink");
        packet->insertAtBack(makeShared<BytesChunk>(*bytes));
        auto header = makeShared<PppHeader>();
        header->setProtocol(ProtocolGroup::getPppProtocolGroup()->getProtocolNumber(&Protocol::ipv6));
        packet->insertAtFront(header); packet->insertAtBack(makeShared<PppTrailer>()); send(packet, "ipOut");
    }
    void resetReceiver() {
        cancelEvent(receiverExpiry);
        cancelEvent(opportunity);
        received.clear();
        lastAck.clear();
        ackAttempts = downWindow = 0;
        finalReceived = false;
        ackRequest.reset();
    }
    void abortReceiver() {
        EV_INFO << "SCHC downlink Receiver-Abort attempts=" << ackAttempts << endl;
        resetReceiver();
        send(new PortData(21, {0xff, 0xff}), "out");
    }
    void acknowledge() {
        if (ackAttempts >= maxDownlinkRequests) { abortReceiver(); return; }
        auto ack = new PortData(21, lastAck);
        // The MAC reports completion after RX2 or an accepted downlink.
        // A newly received fragment supersedes the earlier request ID.
        ack->requestStatus = !finalReceived;
        ack->requestId = (uint64_t(1) << 63) | nextRequestId++;
        ackRequest = ack->requestId;
        ++ackAttempts;
        EV_INFO << "SCHC downlink ACK attempt=" << ackAttempts << " bytes=" << lorawan::hex(lastAck) << endl;
        send(ack, "out");
    }
    void receiveFragment(const Bytes& wire) {
        if (multicastGroup >= 0) return;
        auto f = DownlinkFragment::decode(wire);
        if (!f) return;
        EV_INFO << "SCHC device received port=21 bytes=" << lorawan::hex(wire) << endl;
        if (f->kind == DownlinkFragment::SenderAbort) { abortReceiver(); return; }
        if (f->kind == DownlinkFragment::AckReq) {
            if (!lastAck.empty() && f->window == downWindow) {
                if (!finalReceived) rescheduleAt(simTime() + simtime_t(par("receiverInactivity")), receiverExpiry);
                acknowledge();
            }
            return;
        }
        if (finalReceived) {
            // A repeated All-1 in clean-up cannot deliver the packet again.
            if (f->kind == DownlinkFragment::All1 && f->window == downWindow) { acknowledge(); return; }
            resetReceiver();
        }
        if (received.empty() && f->window != 0) return;
        rescheduleAt(simTime() + simtime_t(par("receiverInactivity")), receiverExpiry);
        if (!received.empty() && downWindow == f->window) {
            if (f->kind == DownlinkFragment::Regular) acknowledge();
            return;
        }
        if (received.size() + f->tile.size() > 8 * maxDownlinkBytes + 7) { abortReceiver(); return; }
        received.insert(received.end(), f->tile.begin(), f->tile.end());
        downWindow = f->window;
        ackAttempts = 0;
        // C=0, bitmap=1 means the single tile arrived. Only a passing
        // integrity check changes this to C=1, with no bitmap.
        lastAck = {uint8_t((downWindow << 7) | 0x20)};
        if (f->kind == DownlinkFragment::All1) {
            Bytes packet = packBits(received);
            if (uplinkRcs(packet) == f->rcs) {
                // The live compressor outputs whole bytes. Any incomplete
                // octet belongs to the All-1 padding.
                packet.resize(received.size() / 8);
                deliverDownlink(packet.front(), Bytes(packet.begin() + 1, packet.end()));
                lastAck = {uint8_t((downWindow << 7) | 0x40)};
                cancelEvent(receiverExpiry);
                finalReceived = true;
                received.clear();
                scheduleAt(simTime() + opportunityInterval, opportunity);
            } else EV_WARN << "SCHC downlink RCS failure" << endl;
        }
        acknowledge();
    }
    void initialize() override {
        context = std::make_unique<Context>(configuredContext(*this));
        if (par("retransmissionTime").doubleValue() <= 0)
            throw cRuntimeError("SCHC retransmission timer must be positive");
        if (gateSize("multicastIn")) {
            multicastExpiry = new cMessage("SCHC multicast inactivity");
            multicastExpiry->setSchedulingPriority(-1);
        }
        opportunity = new cMessage("SCHC opportunity");
        receiverExpiry = new cMessage("SCHC receiver inactivity");
        int factor = par("opportunityFactor");
        if (factor <= 1 || par("receiverInactivity").doubleValue() <= 0)
            throw cRuntimeError("Invalid SCHC device timer settings");
        opportunityInterval = simtime_t(par("gatewayInactivity")) / (maxDownlinkRequests + 1) / maxDownlinkRequests / factor;
        if (opportunityInterval <= SIMTIME_ZERO) throw cRuntimeError("Invalid opportunity interval");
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
            active = false; pending.clear(); awaiting = false; cancelEvent(timeout);
            // The final SCHC ACK consumed this Class A opportunity. Ask the MAC
            // for a fresh one, subject to the same duty limit as a data frame.
            if (par("pollAfterUplink").boolValue())
                send(new lorawan::OpportunityUplink(), "out");
            return;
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
        if (msg == opportunity) {
            send(new lorawan::OpportunityUplink(), "out");
            scheduleAt(simTime() + opportunityInterval, opportunity);
            return;
        }
        if (msg == receiverExpiry) { abortReceiver(); return; }
        if (msg == timeout) {
            if (!active) return;
            if (inFlight) { retryDue = true; EV_INFO << "SCHC timeout deferred until MAC completion" << endl; }
            else retry();
            return;
        }
        if (msg == multicastExpiry) {
            multicast.reset();
            multicastGroup = -1;
            return;
        }
        if (msg->arrivedOn("multicastIn")) {
            receiveMulticast(*check_and_cast<PortData *>(msg));
            delete msg;
            return;
        }
        if (!msg->arrivedOn("ipIn")) {
            if (auto session = dynamic_cast<PortSessionEstablished *>(msg)) {
                cancelEvent(timeout);
                resetReceiver();
                if (multicastExpiry) cancelEvent(multicastExpiry);
                multicast.reset();
                multicastGroup = -1;
                pending.clear();
                active = inFlight = probing = awaiting = retryDue = false;
                renewContext(*this, *context, *session);
            } else if (auto started = dynamic_cast<lorawan::PortDataStarted *>(msg)) {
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
                if (result->requestId >> 63) {
                    if (ackRequest == result->requestId) acknowledge();
                    delete msg; return;
                }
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
                } else if (data->port == 21 && par("fragmentDownlink").boolValue())
                    receiveFragment(data->bytes);
                else if (par("downlink").boolValue())
                    deliverDownlink(data->port, data->bytes);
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
    ~LiveSensor() override {
        cancelAndDelete(multicastExpiry);
        cancelAndDelete(timeout);
        cancelAndDelete(opportunity);
        cancelAndDelete(receiverExpiry);
    }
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
    struct Transfer {
        std::vector<Bytes> fragments;
        size_t index = 0;
        int requests = 0;
        simtime_t retry, expires;
    };
    std::map<Key, Transfer> downlinks;
    cMessage *downTimer = nullptr;
    simtime_t gatewayInactivity;
    int droppedRegular = 0, droppedFinal = 0;

    void scheduleDownlinks() {
        cancelEvent(downTimer);
        simtime_t first = SIMTIME_MAX;
        for (auto& [key, t] : downlinks)
            first = std::min({first, t.retry, t.expires});
        if (first != SIMTIME_MAX) scheduleAt(first, downTimer);
    }
    void submit(const Key& key, const Bytes& wire) {
        auto data = new PortData(21, wire);
        data->deviceAddress = key.first;
        data->sessionGeneration = key.second;
        EV_INFO << "SCHC gateway submitted port=21 address=" << key.first << " session=" << key.second
                << " bytes=" << lorawan::hex(wire) << endl;
        send(data, "out");
    }
    void sendTile(const Key& key, Transfer& t) {
        t.requests = 0;
        t.expires = simTime() + gatewayInactivity;
        t.retry = simTime() + gatewayInactivity / (maxDownlinkRequests + 1);
        submit(key, t.fragments[t.index]);
        scheduleDownlinks();
    }
    void startDownlink(const Key& key, const Encoded& encoded, int budget) {
        if (downlinks.count(key) || encoded.bytes.size() >= maxDownlinkBytes) {
            EV_WARN << "SCHC downlink busy or too large" << endl; return;
        }
        Bytes packet{uint8_t(encoded.port)};
        packet.insert(packet.end(), encoded.bytes.begin(), encoded.bytes.end());
        auto& t = downlinks[key];
        t.fragments = fragmentDownlink(packet, budget);
        if (par("corruptDownlinkRcs").boolValue()) t.fragments.back()[0] ^= 0x20;
        sendTile(key, t);
    }
    void downlinkTimeout() {
        for (auto it = downlinks.begin(); it != downlinks.end();) {
            auto& t = it->second;
            if (t.expires <= simTime() || (t.retry <= simTime() && t.requests >= maxDownlinkRequests)) {
                submit(it->first, {0xc0});
                it = downlinks.erase(it);
                continue;
            }
            if (t.retry <= simTime()) {
                ++t.requests;
                t.retry = simTime() + gatewayInactivity / (maxDownlinkRequests + 1);
                submit(it->first, {uint8_t((t.index % 2) << 7)});
            }
            ++it;
        }
        scheduleDownlinks();
    }
    void downlinkAck(const Key& key, const Bytes& wire) {
        EV_INFO << "SCHC gateway received port=21 bytes=" << lorawan::hex(wire) << endl;
        auto it = downlinks.find(key);
        if (it == downlinks.end()) return;
        auto& t = it->second;
        if (wire == Bytes{0xff, 0xff}) {
            EV_INFO << "SCHC gateway received Receiver-Abort" << endl;
            downlinks.erase(it);
            scheduleDownlinks(); return;
        }
        if (wire.size() != 1 || size_t(wire.front() >> 7) != t.index % 2) return;
        bool last = t.index + 1 == t.fragments.size();
        int flags = wire.front() & 0x7f;
        if (flags != 0x20 && !(last && flags == 0x40)) return;
        int& dropped = last ? droppedFinal : droppedRegular;
        if (dropped < par(last ? "dropFinalDownlinkAcks" : "dropRegularAcks").intValue()) {
            ++dropped;
            EV_INFO << "SCHC gateway discarded ACK final=" << last << endl;
            return;
        }
        if (!last) {
            ++t.index;
            sendTile(key, t);
        } else {
            if (flags == 0x40) EV_INFO << "SCHC downlink complete" << endl;
            else submit(key, {0xc0});
            downlinks.erase(it);
            scheduleDownlinks();
        }
    }
    std::map<Key, Assembly> assemblies;
    cMessage *expiry = nullptr;
    int regularCount = 0;
    bool expiredOnce = false;
    void initialize() override {
        context = std::make_unique<Context>(configuredContext(*this));
        if (par("inactivityTime").doubleValue() <= 0 || par("inactivityAfterExpiry").doubleValue() < 0)
            throw cRuntimeError("Invalid SCHC inactivity timer");
        gatewayInactivity = par("gatewayInactivity");
        if (gatewayInactivity / (maxDownlinkRequests + 1) <= SIMTIME_ZERO)
            throw cRuntimeError("Invalid SCHC gateway timer");
        downTimer = new cMessage("SCHC downlink retry");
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
        // A nonempty All-1 uses part of the same packet budget as the
        // numbered tiles. Check the combined size before joining the bytes.
        if (++a.requests > 8 || a.tiles.size() * uplinkTileBytes + a.last.size() > maxUplinkBytes) {
            ack(key, {a.lastWindow, false, {}, true});
            assemblies.erase(key);
            scheduleExpiry();
            return;
        }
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
        if (auto session = dynamic_cast<PortSessionEstablished *>(msg)) {
            // Retire old mappings and timers before processing the first
            // application packet authenticated under the new session.
            for (auto it = devices.begin(); it != devices.end(); )
                if (it->second.address == session->address) it = devices.erase(it); else ++it;
            for (auto it = assemblies.begin(); it != assemblies.end(); )
                if (it->first.first == session->address) it = assemblies.erase(it); else ++it;
            for (auto it = downlinks.begin(); it != downlinks.end(); )
                if (it->first.first == session->address) it = downlinks.erase(it); else ++it;
            scheduleExpiry();
            scheduleDownlinks();
            renewContext(*this, *context, *session);
            delete session;
            return;
        }
        if (msg == downTimer) { downlinkTimeout(); return; }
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
            EV_INFO << "Live IPv6 downlink input=" << lorawan::hex(bytes) << " address=" << device->second.address << endl;
            // The example uses DR0 in both windows, with no FOpts on application replies.
            int budget = lorawan::Settings::applicationLimit(0, 0);
            if (par("fragmentDownlink").boolValue() && encoded->bytes.size() > size_t(budget)) {
                startDownlink({device->second.address, device->second.generation}, *encoded, budget);
                return;
            }
            auto data = new PortData(encoded->port, encoded->bytes);
            data->deviceAddress = device->second.address; data->sessionGeneration = device->second.generation;
            send(data, "out"); return;
        }
        auto data = check_and_cast<PortData *>(msg);
        if (data->port == 21 && par("fragmentDownlink").boolValue())
            downlinkAck({data->deviceAddress, data->sessionGeneration}, data->bytes);
        else if (data->port == 20 && par("fragmentation").boolValue()) fragment(data);
        else {
            Bytes full{uint8_t(data->port)}; full.insert(full.end(), data->bytes.begin(), data->bytes.end());
            deliver(full, {data->deviceAddress, data->sessionGeneration});
        }
        delete data;
    }
  public:
    ~LiveSink() override { cancelAndDelete(expiry); cancelAndDelete(downTimer); }
};
Define_Module(LiveSink);

class LiveUdp : public cSimpleModule, public cListener, public UdpSocket::ICallback {
    UdpSocket socket;
    NetworkInterface *iface = nullptr;
    Ipv6RoutingTable *routing = nullptr;
    Ipv6Route *peerRoute = nullptr;
    Ipv6Address local, peer;
    bool sessionAddressEnabled = false;
    using cListener::finish;

    Ipv6Route *addPeerRoute(const Ipv6Address& address) {
        auto route = new Ipv6Route(address, 128, IRoute::MANUAL);
        route->setInterface(iface);
        route->setNextHop(Ipv6Address::UNSPECIFIED_ADDRESS);
        route->setMetric(10);
        route->setAdminDist(Ipv6Route::dStatic);
        route->setSource(this);
        routing->addRoutingProtocolRoute(route);
        return route;
    }
    void removePeerRoute() {
        // Delete only the route installed by this application. The table may
        // also contain other routes for the same destination.
        for (int i = 0; i < routing->getNumRoutes(); ++i)
            if (routing->getRoute(i) == peerRoute) {
                routing->deleteRoute(peerRoute);
                break;
            }
        peerRoute = nullptr;
    }
    void receiveSignal(cComponent *, simsignal_t, const char *address, cObject *) override {
        Enter_Method_Silent();
        Ipv6Address updated(address);
        if (updated.isUnspecified() || updated.isMulticast())
            throw cRuntimeError("Invalid SCHC session IPv6 address");
        if (par("sender").boolValue()) {
            if (updated == local) return;
            auto data = iface->getProtocolDataForUpdate<Ipv6InterfaceData>();
            data->removeAddress(local);
            data->assignAddress(updated, false, SIMTIME_ZERO, SIMTIME_ZERO);
            local = updated;
            // Udp::bind rejects rebinding a bound socket; destroy removes the
            // old descriptor without generating a delayed closed indication.
            socket.destroy();
            socket.bind(L3Address(local), par("localPort"));
        } else {
            if (updated == peer) return;
            removePeerRoute();
            peer = updated;
            peerRoute = addPeerRoute(peer);
            // Echoes queued for the old session must not leak into the new one.
            for (auto event : echoes) cancelAndDelete(event);
            echoes.clear();
        }
    }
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
            iface = table->findInterfaceByName("ppp0");
            if (!iface) throw cRuntimeError("Live SCHC requires ppp0");
            local = Ipv6Address(par("localAddress").stringValue());
            peer = Ipv6Address(par("peerAddress").stringValue());
            iface->getProtocolDataForUpdate<Ipv6InterfaceData>()->assignAddress(local, false, SIMTIME_ZERO, SIMTIME_ZERO);
            routing = check_and_cast<Ipv6RoutingTable *>(host->getSubmodule("ipv6")->getSubmodule("routingTable"));
            const char *sourcePath = par("iidSourceModule").stringValue();
            if (*sourcePath && !par("sender").boolValue())
                peerRoute = addPeerRoute(peer);
            else
                routing->addStaticRoute(peer, 128, iface->getInterfaceId(), Ipv6Address::UNSPECIFIED_ADDRESS);
            if (*par("secondPeerAddress").stringValue())
                routing->addStaticRoute(Ipv6Address(par("secondPeerAddress").stringValue()), 128, iface->getInterfaceId(), Ipv6Address::UNSPECIFIED_ADDRESS);
            socket.setOutputGate(gate("socketOut")); socket.setCallback(this);
            socket.bind(L3Address(local), par("localPort"));
            if (*sourcePath) {
                auto source = getModuleByPath(sourcePath);
                if (!source) throw cRuntimeError("Cannot find iidSourceModule '%s'", sourcePath);
                sessionAddressEnabled = true;
                source->subscribe(cComponent::registerSignal("schcDeviceAddressChanged"), this);
            }
            if (par("sender").boolValue()) { timer = new cMessage("send"); scheduleAt(par("startTime"), timer); }
        }
    }
    void handleMessage(cMessage *msg) override {
        if (msg == timer) {
            auto packet = new Packet("reading");
            packet->insertAtBack(makeShared<BytesChunk>(lorawan::fromHex(par("payload").stdstringValue())));
            socket.sendTo(packet, L3Address(peer), par("peerPort"));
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
        if (sessionAddressEnabled) {
            auto addresses = packet->getTag<L3AddressInd>();
            // Discard packets queued for a retired sender or local address.
            if ((par("sender").boolValue() && addresses->getDestAddress() != L3Address(local)) ||
                (!par("sender").boolValue() && addresses->getSrcAddress() != L3Address(peer))) {
                delete packet;
                return;
            }
        }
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
