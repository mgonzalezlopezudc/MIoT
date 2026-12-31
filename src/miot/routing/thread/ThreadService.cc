// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/NetworkInterface.h"
#include "inet/networklayer/contract/ipv6/Ipv6Address.h"
#include "inet/transportlayer/common/L4PortTag_m.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"

#include <memory>
#include <algorithm>
#include <vector>

namespace inet::thread {
namespace {
using Bytes = std::vector<uint8_t>;
constexpr int PORT = 5353;
const std::string zone = "default.service.arpa";
const Ipv6Address mdnsGroup("ff02::fb");
void put(Bytes& b, uint32_t v, int n) { while (n) b.push_back(v >> (8 * --n)); }
uint32_t get(const Bytes& b, size_t& p, int n) {
    if (p + n > b.size()) throw cRuntimeError("Truncated DNS message");
    uint32_t v = 0; while (n--) v = (v << 8) | b[p++]; return v;
}
void dnsName(Bytes& b, const std::string& value) {
    size_t from = 0;
    while (from < value.size()) {
        auto end = value.find('.', from);
        if (end == std::string::npos) end = value.size();
        if (end == from || end - from > 63) throw cRuntimeError("Invalid DNS label");
        b.push_back(end - from); b.insert(b.end(), value.begin() + from, value.begin() + end); from = end + 1;
    }
    b.push_back(0);
}
std::string readName(const Bytes& b, size_t& p) {
    std::string result;
    while (true) {
        auto n = get(b, p, 1);
        if (!n) return result;
        if (n > 63 || p + n > b.size() || result.size() + n + 1 > 253) throw cRuntimeError("Invalid DNS name");
        if (!result.empty()) result += '.';
        result.append(b.begin() + p, b.begin() + p + n); p += n;
    }
}
void header(Bytes& b, int flags, int qd, int an, int ns, int ar, int id = 1) {
    put(b, id, 2); put(b, flags, 2); put(b, qd, 2); put(b, an, 2); put(b, ns, 2); put(b, ar, 2);
}
void question(Bytes& b, const std::string& n, int type) { dnsName(b, n); put(b, type, 2); put(b, 1, 2); }
void record(Bytes& b, const std::string& owner, int type, int ttl, const Bytes& data) {
    dnsName(b, owner); put(b, type, 2); put(b, 1, 2); put(b, ttl, 4); put(b, data.size(), 2);
    b.insert(b.end(), data.begin(), data.end());
}
Bytes addressBytes(const Ipv6Address& address) {
    Bytes b; for (int i = 0; i < 4; ++i) put(b, address.words()[i], 4); return b;
}
}

class ThreadService : public ApplicationBase, public UdpSocket::ICallback
{
    UdpSocket socket;
    NetworkInterface *nic = nullptr;
    Ipv6Address local, registrar, registered;
    cMessage *timer = nullptr;
    simtime_t expires;
    std::string role, instance, host, service, publishedHost;
    bool multicast = false;
    int servicePort = 0, registrations = 0, answers = 0, received = 0, rejected = 0;
    void sendDns(const Ipv6Address& destination, const Bytes& bytes) {
        auto packet = new Packet("ThreadDns");
        packet->insertAtBack(makeShared<BytesChunk>(bytes));
        packet->addTag<L3AddressReq>()->setSrcAddress(local);
        if (destination == mdnsGroup) {
            packet->addTag<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
            packet->addTag<HopLimitReq>()->setHopLimit(255);
        }
        // Let IPv6 and the Thread address service select an interface and next hop.
        socket.sendTo(packet, destination, PORT);
    }
    Bytes makeUpdate() {
        Bytes b; header(b, 0x2800, 1, 0, 1, 0); question(b, zone, 6);
        Bytes data = addressBytes(local); record(b, host, 28, int(par("lease").doubleValue()), data); return b;
    }
    Bytes makeQuery() { Bytes b; header(b, 0, 1, 0, 0, 0, multicast ? 0 : 1); question(b, service, 12); return b; }
    Bytes makeAnswer() {
        Bytes b, data; header(b, 0x8400, multicast ? 0 : 1, 1, 0, 3, multicast ? 0 : 1);
        if (!multicast) question(b, service, 12);
        int ttl = std::min<int64_t>(30, (expires - simTime()).inUnit(SIMTIME_S));
        dnsName(data, instance); record(b, service, 12, ttl, data);
        data.clear(); put(data, 0, 2); put(data, 0, 2); put(data, servicePort, 2); dnsName(data, publishedHost);
        record(b, instance, 33, ttl, data);
        record(b, instance, 16, ttl, Bytes{0});
        record(b, publishedHost, 28, ttl, addressBytes(registered)); return b;
    }
  protected:
    void initialize(int stage) override {
        ApplicationBase::initialize(stage); if (stage != INITSTAGE_LOCAL) return;
        nic = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
        local = Ipv6Address(par("localAddress").stringValue());
        registrar = Ipv6Address(par("registrarAddress").stringValue());
        role = par("role").stdstringValue();
        auto label = par("instance").stdstringValue();
        if (label.empty() || label.size() > 63 || label.find('.') != std::string::npos || local.isUnspecified() ||
            registrar.isUnspecified() || par("servicePort").intValue() < 1 || par("servicePort").intValue() > 65535 ||
            par("startTime").doubleValue() < 0 || par("lease").doubleValue() < 1 || par("lease").doubleValue() > 86400)
            throw cRuntimeError("Invalid Thread service parameters");
        multicast = par("multicastBrowse").boolValue() && role != "provider";
        service = "_matter._tcp." + (multicast ? std::string("local") : zone);
        instance = label + "." + service;
        host = label + "." + zone;
        publishedHost = multicast ? label + ".local" : host;
        servicePort = par("servicePort").intValue(); timer = new cMessage("serviceStart");
    }
    void handleStartOperation(LifecycleOperation *) override {
        socket.setOutputGate(gate("socketOut")); socket.setCallback(this); socket.bind(PORT);
        if (multicast) {
            socket.joinMulticastGroup(mdnsGroup, nic->getInterfaceId());
            socket.setMulticastOutputInterface(nic->getInterfaceId());
            socket.setMulticastLoop(false);
        }
        if (role != "registrar") scheduleAfter(par("startTime"), timer);
    }
    void handleStopOperation(LifecycleOperation *) override {
        cancelEvent(timer);
        registered = Ipv6Address();
        socket.destroy();
    }
    void handleCrashOperation(LifecycleOperation *op) override { handleStopOperation(op); }
    void handleMessageWhenUp(cMessage *msg) override {
        if (msg == timer) {
            if (role == "registrar") {
                if (simTime() < expires) {
                    sendDns(mdnsGroup, makeAnswer());
                    ++answers;
                }
            }
            else sendDns(multicast ? mdnsGroup : registrar, role == "provider" ? makeUpdate() : makeQuery());
        }
        else socket.processMessage(msg);
    }
    void socketDataArrived(UdpSocket *, Packet *packet) override {
        std::unique_ptr<Packet> owner(packet);
        auto addresses = packet->getTag<L3AddressInd>();
        bool group = multicast && addresses->getDestAddress() == mdnsGroup;
        if ((group && (packet->getTag<InterfaceInd>()->getInterfaceId() != nic->getInterfaceId() ||
                       packet->getTag<HopLimitInd>()->getHopLimit() != 255)) ||
                (!group && addresses->getDestAddress() != local) || packet->getTag<L4PortInd>()->getSrcPort() != PORT ||
                (role != "registrar" && packet->getTag<InterfaceInd>()->getInterfaceId() != nic->getInterfaceId())) {
            EV_WARN << "Rejected DNS transport source=" << addresses->getSrcAddress() << " destination="
                    << addresses->getDestAddress() << " sourcePort=" << packet->getTag<L4PortInd>()->getSrcPort() << endl;
            ++rejected; return;
        }
        auto source = addresses->getSrcAddress().toIpv6();
        auto bytes = packet->peekDataAsBytes();
        const auto& b = bytes->getBytes();
        try {
            size_t p = 0; auto id = get(b, p, 2), flags = get(b, p, 2);
            auto qd = get(b, p, 2), an = get(b, p, 2), ns = get(b, p, 2), ar = get(b, p, 2);
            if (role == "provider" && source == registrar && id == 1 && flags == 0xa800 &&
                    !qd && !an && !ns && !ar && p == b.size()) return;
            bool multicastAnswer = group && flags == 0x8400;
            // RFC 6762 §18.1 requires receivers to ignore the ID in multicast responses.
            if ((!multicastAnswer && id != (group ? 0u : 1u)) || qd != (multicastAnswer ? 0u : 1u))
                throw cRuntimeError("Unexpected DNS header");
            auto qname = multicastAnswer ? service : readName(b, p);
            auto qtype = multicastAnswer ? 12u : get(b, p, 2);
            if (!multicastAnswer && get(b, p, 2) != 1) throw cRuntimeError("Unexpected DNS class");
            if (role == "registrar" && !group && flags == 0x2800 && qname == zone && qtype == 6 && !an && ns == 1 && !ar) {
                auto ownerName = readName(b, p); auto type = get(b, p, 2), cls = get(b, p, 2), ttl = get(b, p, 4), len = get(b, p, 2);
                if (ownerName != host || type != 28 || cls != 1 || !ttl || len != 16 || p + len != b.size() ||
                        !std::equal(b.begin() + p, b.end(), addressBytes(source).begin()))
                    throw cRuntimeError("Invalid DNS update");
                registered = source; expires = simTime() + SimTime(ttl); ++registrations;
                Bytes reply; header(reply, 0xa800, 0, 0, 0, 0); sendDns(source, reply);
                EV_INFO << "Registered " << instance << " address=" << registered << " until=" << expires << endl;
            }
            else if (role == "registrar" && group == multicast && flags == 0 && qname == service && qtype == 12 && !an && !ns && !ar && p == b.size()) {
                // A well-formed browse of an empty directory needs no reply.
                if (registered.isUnspecified() || simTime() >= expires) return;
                if (group) {
                    if (!timer->isScheduled()) scheduleAfter(SimTime(uniform(0.020, 0.120)), timer);
                }
                else { sendDns(source, makeAnswer()); ++answers; }
            }
            else if (role == "browser" && group == multicast && (group || source == registrar) && flags == 0x8400 && qname == service && qtype == 12 && an == 1 && !ns && ar == 3) {
                auto rrname = readName(b, p); auto type = get(b, p, 2), cls = get(b, p, 2); get(b, p, 4); auto len = get(b, p, 2);
                size_t end = p + len; auto value = readName(b, p);
                if (rrname != service || type != 12 || cls != 1 || value != instance || p != end) throw cRuntimeError("Invalid DNS PTR");
                rrname = readName(b, p); type = get(b, p, 2); cls = get(b, p, 2); get(b, p, 4); len = get(b, p, 2); end = p + len;
                if (get(b, p, 2) || get(b, p, 2) || get(b, p, 2) != unsigned(servicePort) || readName(b, p) != publishedHost ||
                        rrname != instance || type != 33 || cls != 1 || p != end) throw cRuntimeError("Invalid DNS SRV");
                rrname = readName(b, p); type = get(b, p, 2); cls = get(b, p, 2); get(b, p, 4); len = get(b, p, 2);
                if (rrname != instance || type != 16 || cls != 1 || len != 1 || get(b, p, 1) != 0) throw cRuntimeError("Invalid DNS TXT");
                rrname = readName(b, p); type = get(b, p, 2); cls = get(b, p, 2); get(b, p, 4); len = get(b, p, 2);
                if (rrname != publishedHost || type != 28 || cls != 1 || len != 16 || p + len != b.size()) throw cRuntimeError("Invalid DNS AAAA");
                uint64_t high = uint64_t(get(b, p, 4)) << 32; high |= get(b, p, 4);
                uint64_t low = uint64_t(get(b, p, 4)) << 32; low |= get(b, p, 4);
                Ipv6Address endpoint(high, low);
                if (endpoint.isUnspecified() || endpoint.isMulticast())
                    throw cRuntimeError("Invalid service address");
                if (servicePort == 5540)
                    emit(registerSignal("matterServiceAddress"), endpoint.str().c_str());
                ++received; EV_INFO << "Discovered " << instance << " host=" << publishedHost << " address="
                                    << Ipv6Address(high, low) << " port=" << servicePort << endl;
            }
            else throw cRuntimeError("Unexpected DNS message");
        }
        catch (const cRuntimeError& error) { EV_WARN << "Rejected DNS message: " << error.what() << endl; ++rejected; }
    }
    void socketErrorArrived(UdpSocket *, Indication *error) override { delete error; }
    void socketClosed(UdpSocket *) override {}
    void finish() override {
        recordScalar("registrations", registrations); recordScalar("answers", answers);
        recordScalar("discoveries", received); recordScalar("rejected", rejected); ApplicationBase::finish();
    }
  public:
    ~ThreadService() override { cancelAndDelete(timer); }
};
Define_Module(ThreadService);
} // namespace inet::thread
