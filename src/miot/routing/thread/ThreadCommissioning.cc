// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/transportlayer/common/L4PortTag_m.h"

#include <memory>
#include <climits>

namespace inet::thread {
namespace {
constexpr int PORT = 49191;
void put(Bytes& b, uint32_t v) { for (int s = 24; s >= 0; s -= 8) b.push_back(v >> s); }
uint32_t read(const Bytes& b, size_t p) {
    uint32_t v = 0; for (int i = 0; i < 4; ++i) v = (v << 8) | b[p + i]; return v;
}
}

class ThreadCommissioning : public ApplicationBase, public UdpSocket::ICallback
{
    UdpSocket socket;
    NetworkInterface *nic = nullptr;
    ThreadDiscovery *mle = nullptr;
    cMessage *timer = nullptr;
    bool commissioner = false, complete = false;
    uint32_t joiner = 0, challenge = 0, context = 0, seconds = 0;
    Bytes networkName;
    int requests = 0, grants = 0, accepted = 0, rejected = 0;
    void sendProvisioning(const Bytes& bytes) {
        auto packet = new Packet("ThreadProvisioning");
        packet->insertAtBack(makeShared<BytesChunk>(bytes));
        packet->addTag<L3AddressReq>()->setSrcAddress(nic->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress());
        packet->addTag<InterfaceReq>()->setInterfaceId(nic->getInterfaceId());
        socket.sendTo(packet, Ipv6Address::ALL_NODES_2, PORT);
    }
  protected:
    void initialize(int stage) override {
        ApplicationBase::initialize(stage); if (stage != INITSTAGE_LOCAL) return;
        nic = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
        commissioner = par("role").stdstringValue() == "commissioner";
        if (!commissioner) mle = getModuleFromPar<ThreadDiscovery>(par("mleModule"), this);
        joiner = checked_int_cast<uint32_t>(par("joinerId").intValue());
        context = checked_int_cast<uint32_t>(par("context").intValue());
        seconds = checked_int_cast<uint32_t>(par("activeSeconds").intValue());
        auto n = par("networkName").stdstringValue();
        if (!joiner || !context || !seconds || n.empty() || n.size() > 16 || par("startTime").doubleValue() < 0)
            throw cRuntimeError("Invalid simulated commissioning parameters");
        networkName.assign(n.begin(), n.end()); timer = new cMessage("commissioningStart");
    }
    void handleStartOperation(LifecycleOperation *) override {
        socket.setOutputGate(gate("socketOut")); socket.setCallback(this); socket.bind(PORT);
        socket.setTimeToLive(255); socket.setMulticastLoop(false);
        socket.joinMulticastGroup(Ipv6Address::ALL_NODES_2, nic->getInterfaceId());
        socket.setMulticastOutputInterface(nic->getInterfaceId());
        if (!commissioner) scheduleAfter(par("startTime"), timer);
    }
    void handleStopOperation(LifecycleOperation *) override { cancelEvent(timer); socket.destroy(); }
    void handleCrashOperation(LifecycleOperation *op) override { handleStopOperation(op); }
    void handleMessageWhenUp(cMessage *msg) override {
        if (msg != timer) { socket.processMessage(msg); return; }
        challenge = uint32_t(intuniform(1, INT_MAX));
        Bytes b{'J'}; put(b, joiner); put(b, challenge); sendProvisioning(b); ++requests;
    }
    void socketDataArrived(UdpSocket *, Packet *packet) override {
        std::unique_ptr<Packet> owner(packet);
        auto addresses = packet->getTag<L3AddressInd>();
        auto bytes = packet->peekDataAsBytes();
        const auto& b = bytes->getBytes();
        if (packet->getTag<InterfaceInd>()->getInterfaceId() != nic->getInterfaceId() ||
            packet->getTag<L4PortInd>()->getSrcPort() != PORT || !addresses->getSrcAddress().toIpv6().isLinkLocal() ||
            b.size() < 9 || read(b, 1) != joiner) {
            EV_WARN << "Rejected provisioning request source=" << addresses->getSrcAddress()
                    << " sourcePort=" << packet->getTag<L4PortInd>()->getSrcPort()
                    << " bytes=" << b.size() << endl;
            ++rejected; return;
        }
        if (commissioner && b[0] == 'J' && b.size() == 9) {
            Bytes reply{'G'}; put(reply, joiner); put(reply, read(b, 5)); put(reply, context); put(reply, seconds);
            reply.push_back(networkName.size()); reply.insert(reply.end(), networkName.begin(), networkName.end());
            sendProvisioning(reply); ++grants; EV_INFO << "Sent simulated provisioning grant to joiner " << joiner << endl;
        }
        else if (!commissioner && !complete && b[0] == 'G' && b.size() >= 19 && read(b, 5) == challenge &&
                b[17] >= 1 && b[17] <= 16 && b.size() == size_t(18 + b[17])) {
            Bytes receivedName(b.begin() + 18, b.end());
            if (mle->installProvisioned(read(b, 9), uint64_t(read(b, 13)) << 16, receivedName)) {
                ++accepted; complete = true; EV_INFO << "Accepted simulated provisioning grant" << endl;
            }
            else ++rejected;
        }
        else ++rejected;
    }
    void socketErrorArrived(UdpSocket *, Indication *error) override { delete error; }
    void socketClosed(UdpSocket *) override {}
    void finish() override {
        recordScalar("requests", requests); recordScalar("grants", grants);
        recordScalar("accepted", accepted); recordScalar("rejected", rejected); ApplicationBase::finish();
    }
  public:
    ~ThreadCommissioning() override { cancelAndDelete(timer); }
};
Define_Module(ThreadCommissioning);
} // namespace inet::thread
