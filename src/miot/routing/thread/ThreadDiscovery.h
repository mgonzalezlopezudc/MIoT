// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include "inet/applications/base/ApplicationBase.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "miot/linklayer/ieee802154/Ieee802154MacServiceAdapter.h"
#include "miot/linklayer/ieee802154/contract/IIeee802154ManagementServiceClient.h"
#include "miot/linklayer/lowpan/LowpanNativeLinkDomain.h"
#include "miot/routing/thread/ParentDiscovery.h"

namespace inet::thread {

class ThreadDiscovery : public ApplicationBase, public UdpSocket::ICallback, public IIeee802154SetClient, public IIeee802154ManagementServiceClient
{
  protected:
    static constexpr int MLE_PORT = 19788;
    UdpSocket socket;
    NetworkInterface *radioInterface = nullptr;
    lowpan::LowpanNativeLinkDomain *domain = nullptr;
    cMessage *timer = nullptr, *poll = nullptr;
    bool receiverSleeping = false, restoreRxPending = false;
    int pollCount = 0, emptyPollCount = 0;
    void sendPoll();
    bool parentRole = false;
    uint32_t context = 0;
    uint64_t nextCounter = 0;
    std::map<Ipv6Address, uint32_t> lastCounter;
    Ipv6Address peer;
    std::optional<uint64_t> challenge;
    std::optional<DiscoveryMessage> candidate;
    simtime_t deadline;
    int attempts = 0;
    int requestsSent = 0, responsesSent = 0, rejected = 0, stale = 0, expired = 0;

    // Discovery-only configurations stop at the candidate. Attachment runs
    // collect all eligible responses until the search window closes.
    enum Phase { DETACHED, SEARCHING, WAIT_ID, SET_ADDRESS, ATTACHED, CLEAR_ADDRESS, PROMOTING, DEMOTING };
    Phase phase = DETACHED;
    bool attach = false;
    bool routing = false;
    struct Link {
        Ipv6Address address;
        simtime_t until;
        uint8_t in, out;
        std::array<uint8_t, 3> paths{};
        simtime_t pathsUntil;
    };
    struct Path { uint16_t next; int cost; simtime_t until; };
    std::map<uint16_t, Link> links;
    std::map<uint16_t, Path> paths;
    cMessage *requestLinks = nullptr, *advertise = nullptr, *acceptLink = nullptr;
    cMessage *roleChange = nullptr;
    int roleChanges = 0;
    std::map<uint16_t, simtime_t> heardRouters;
    simtime_t roleConditionSince = -1;
    Ipv6Address linkRequester;
    std::optional<DiscoveryMessage> linkReply;
    std::optional<uint64_t> linkChallenge;
    simtime_t linkDeadline;
    int advertisements = 0, acceptedLinks = 0, delivered = 0;
    uint8_t dataVersion = 1, stableVersion = 1;
    bool formPartitions = false;
    uint64_t activeTimestamp = 0x10000;
    Bytes networkName;
    int datasetUpdates = 0;
    cMessage *pendingActivation = nullptr;
    uint64_t pendingTimestamp = 0, pendingActiveTimestamp = 0;
    Bytes pendingNetworkName;
    simtime_t pendingDeadline = -1;
    uint32_t partition = 1;
    uint8_t leader = 1, weight = 64;
    simtime_t leaderExpiry;
    int partitionChanges = 0;
    void formPartition();
    bool routerIdInUse(uint16_t address) const;
    void changeRole();
    void evaluateRole();
    void startRouting();
    void stopRouting();
    void routingTimer(cMessage *msg);
    bool handleRouterMessage(const Ipv6Address& source, const DiscoveryMessage& message);
    void updatePaths();
    void populateData(DiscoveryMessage& message, bool stable) const;
    bool learnData(const DiscoveryMessage& message, bool stable);
    void recordRouting();
    void childRoute(uint64_t iid, bool add);
    void routerRoute(uint16_t target, bool add);
    struct Offer {
        uint64_t challenge;
        simtime_t until;
    };
    struct Child {
        uint16_t address;
        uint64_t endpoint;
        simtime_t until;
        simtime_t contact;
        bool reachable = false;
    };
    std::map<Ipv6Address, Offer> offers;
    std::map<Ipv6Address, Child> children;
    cMessage *expiry = nullptr, *update = nullptr;
    Ipv6Address endpoint;
    uint16_t locator = 0;
    uint32_t lifetime = 0;
    int capacity = 0, setAttempts = 0, updateAttempts = 0;
    int selections = 0, eligible = 0, idRequests = 0, idResponses = 0;
    int updates = 0, expirations = 0, full = 0;
    bool updatePending = false;
    simtime_t attachedAt = -1;
    void startAttachment();
    void stopAttachment();
    void selectParent();
    void submitAddress();
    void handlePurgeConfirm(uint64_t id, const Ieee802154MacPurgeConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handlePurgeConfirm"); }
    void handleStartConfirm(uint64_t id, const Ieee802154MacStartConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleStartConfirm"); }
    void handleStartSuperframeConfirm(uint64_t id, const Ieee802154MacStartSuperframeConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleStartSuperframeConfirm"); }
    void handleSyncConfirm(uint64_t id, const Ieee802154MacSyncConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleSyncConfirm"); }
    void handleScanConfirm(uint64_t id, const Ieee802154MacScanConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleScanConfirm"); }
    void handleBeaconNotifyIndication(const Ieee802154PanDescriptor& descriptor) override { throw cRuntimeError("Unexpected Thread management callback handleBeaconNotifyIndication"); }
    void handleBeaconConfirm(uint64_t id, const Ieee802154MacBeaconConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleBeaconConfirm"); }
    void handleBeaconRequestIndication(const Ieee802154MacBeaconRequestIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleBeaconRequestIndication"); }
    void handleAssociateResponseStatus(uint64_t id, const Ieee802154MacAssociateResponseStatus& status) override { throw cRuntimeError("Unexpected Thread management callback handleAssociateResponseStatus"); }
    void handleAssociateConfirm(uint64_t id, const Ieee802154MacAssociateConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleAssociateConfirm"); }
    void handleAssociateIndication(const Ieee802154MacAssociateIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleAssociateIndication"); }
    void handleDisassociateConfirm(uint64_t id, const Ieee802154MacDisassociateConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleDisassociateConfirm"); }
    void handleDisassociateIndication(const Ieee802154MacDisassociateIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleDisassociateIndication"); }
    void handleOrphanIndication(const Ieee802154MacOrphanIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleOrphanIndication"); }
    void handleOrphanResponseStatus(uint64_t id, const Ieee802154MacOrphanResponseStatus& status) override { throw cRuntimeError("Unexpected Thread management callback handleOrphanResponseStatus"); }
    void handleSyncLossIndication(const Ieee802154MacSyncLossIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleSyncLossIndication"); }
    void handleRxEnableConfirm(uint64_t id, const Ieee802154MacRxEnableConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleRxEnableConfirm"); }
    void handleRxEnableIndication(const Ieee802154MacRxEnableIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleRxEnableIndication"); }
    void handleGtsConfirm(uint64_t id, const Ieee802154MacGtsConfirm& confirm) override { throw cRuntimeError("Unexpected Thread management callback handleGtsConfirm"); }
    void handleGtsIndication(const Ieee802154MacGtsIndication& indication) override { throw cRuntimeError("Unexpected Thread management callback handleGtsIndication"); }
    void handlePollConfirm(uint64_t id, const Ieee802154MacPollConfirm& confirm) override;
    void handleAdapterSetConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacSetConfirm& confirm) override;
    bool handleAttachment(const Ipv6Address& source, const DiscoveryMessage& message);
    bool registerChild(const Ipv6Address& source, const DiscoveryMessage& message);
    void expireChildren();
    void sendUpdate();
    virtual bool discardIdResponse() { return false; }
    virtual bool corruptChallenge() const { return false; }
    virtual void onAttached() {}
    bool bindPeer(const Ipv6Address& address, simtime_t until);
    void recordAttachment();

    uint64_t newChallenge();
    void transmit(const Ipv6Address& destination, DiscoveryMessage message);
    void onTimer();
    void handleDiscovery(const Ipv6Address& source, const DiscoveryMessage& message);

  protected:
    void initialize(int stage) override;
    void finish() override;
    void handleStartOperation(LifecycleOperation *) override;
    void handleStopOperation(LifecycleOperation *) override;
    void handleCrashOperation(LifecycleOperation *operation) override { handleStopOperation(operation); }
    void handleMessageWhenUp(cMessage *msg) override;
    void socketDataArrived(UdpSocket *, Packet *packet) override;
    void socketErrorArrived(UdpSocket *, Indication *error) override { delete error; }
    void socketClosed(UdpSocket *) override {}

  public:
    bool installProvisioned(uint32_t newContext, uint64_t timestamp, const Bytes& name);
    uint16_t routerLocator() const { return locator; }
    bool isThreadRouter() const { return routing && parentRole; }
    uint16_t parentRloc() const { return !parentRole && phase == ATTACHED && candidate ? candidate->locator : 0; }
    Ipv6Address meshEndpoint() const { return endpoint; }
    bool hasPath(uint16_t target) const;
    std::optional<uint32_t> childAge(const Ipv6Address& target) const;
    ~ThreadDiscovery() override
    {
        for (auto event : {timer, expiry, update, requestLinks, advertise, acceptLink, poll, pendingActivation, roleChange})
            cancelAndDelete(event);
    }
};

} // namespace inet::thread
