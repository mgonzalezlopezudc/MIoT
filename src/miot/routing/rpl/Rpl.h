// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_RPL_H
#define __MIOT_RPL_H

#include <deque>
#include <set>
#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/networklayer/common/IpProtocolId_m.h"
#include "inet/networklayer/ipv6/Ipv6RoutingTable.h"
#include "miot/routing/rpl/RplMessage.h"

namespace inet::rpl {

struct ParentChange : cObject
{
    int interfaceId, instance;
    Ipv6Address previous, current;
    std::string cause;
};

class INET_API Rpl : public OperationalBase, public cListener
{
  protected:
    struct Neighbor {
        uint16_t rank = INFINITE_RANK;
        simtime_t seen, lastProbe, failedSince;
        std::deque<bool> attempts;
        static constexpr unsigned FAILURE_LIMIT = 4;
        unsigned failures = 0;
        bool unreachable() const { return failures >= FAILURE_LIMIT; }
        int cost(bool mrhof, int rankFactor) const;
    };
    struct Path {
        Ipv6Address next;
        uint8_t sequence;
        simtime_t expires;
        std::vector<uint8_t> rovr; // Nonempty for an external target.
    };
    struct Leaf {
        uint8_t tid;
        std::vector<uint8_t> rovr;
        simtime_t expires;
    };
    struct Pending {
        Ipv6Address destination;
        RplMessage message;
        simtime_t deadline;
        int retries;
    };
    NetworkInterface *interface = nullptr;
    Ipv6RoutingTable *table = nullptr;
    std::map<Ipv6Address, Neighbor> neighbors;
    struct Alternative { RplMessage dio; simtime_t seen; };
    std::map<Ipv6Address, Alternative> alternatives;
    std::map<Ipv6Address, Path> paths;
    // One entry per finite path. Ties follow the target order in paths.
    std::set<std::pair<simtime_t, Ipv6Address>> pathDeadlines;
    std::map<Ipv6Address, Leaf> leaves;
    struct MulticastBranch { uint8_t sequence; simtime_t expires; bool active; };
    std::map<Ipv6Address, MulticastBranch> multicastBranches;
    Ipv6Address multicastGroup;
    bool multicastAdvertised = false;
    uint8_t multicastSequence = 240;
    struct DaoResult {
        uint8_t sequence, status;
        Ipv6Address target;
    };
    std::map<Ipv6Address, DaoResult> lastDao;
    std::map<uint8_t, Pending> pending;
    Ipv6Address local, global, dodag, preferred;
    Ipv6Address configuredDodag;
    bool root = false, mrhof = false, advertiseSelf = true;
    int rank = INFINITE_RANK, minHop = 256, rankFactor = 1, consistent = 0;
    uint8_t configurationFlags = 0, cleanupSequence = 240;
    int lifetimeUnit = 1;
    uint8_t instance = 0, mode = 0, version = 240, sequence = 240, pathSequence = 240;
    simtime_t interval, minimum, maximum, refresh;
    cMessage *start = nullptr, *transmit = nullptr, *end = nullptr, *maintenance = nullptr;
    cMessage *repair = nullptr, *recompute = nullptr, *retry = nullptr, *expiry = nullptr;
    long sent[9] = {}, received[9] = {};
    long controlBytes = 0;
    std::deque<simtime_t> recentRouteErrors;
    long routeErrorsSent = 0, routeErrorsReceived = 0, udpRouteErrorsReceived = 0;
    long suppressed = 0, switches = 0, resets = 0, rejected = 0, rankErrors = 0;
    virtual bool isInitializeStage(int stage) const override { return stage == INITSTAGE_ROUTING_PROTOCOLS; }
    virtual bool isModuleStartStage(int stage) const override { return stage == ModuleStartOperation::STAGE_ROUTING_PROTOCOLS; }
    virtual bool isModuleStopStage(int stage) const override { return stage == ModuleStopOperation::STAGE_ROUTING_PROTOCOLS; }
    virtual void initialize(int stage) override;
    virtual void handleStartOperation(LifecycleOperation *) override;
    virtual void handleStopOperation(LifecycleOperation *) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override { handleStopOperation(operation); }
    virtual void handleMessageWhenUp(cMessage *msg) override;
    virtual void receiveSignal(cComponent *, simsignal_t, bool success, cObject *details) override;
    using cListener::finish;
    virtual void finish() override;
    void beginInterval(simtime_t length);
    void inconsistent();
    void maintain();
    void changeVersion(uint8_t newVersion);
    void selectParent(const char *cause);
    void setRoute(const Ipv6Address& target, const Ipv6Address& via);
    void clearRoutes();
    void sendControl(const RplMessage& message, const Ipv6Address& destination);
    void advertise(const Ipv6Address& destination);
    void announce(const Ipv6Address& target, uint8_t pathSeq, int lifetime);
    void scheduleRetry();
    void setPath(const Ipv6Address& target, Path path);
    void erasePath(std::map<Ipv6Address, Path>::iterator it);
    void expirePaths();
    void maintainMulticast();
    bool processMulticastDao(const RplMessage& dao, const Ipv6Address& source);
    bool processCleanup(const RplMessage& dco, const Ipv6Address& source);
    void completeLeaf(const RplMessage& dao, uint8_t status, bool cleanup);
    bool process(Packet *packet);
    enum class RouteError { MissingHop, InvalidHeader, HopLimit };
    void reportSourceRouteError(Packet *packet, B extensions, IpProtocolId protocol, RouteError reason, int problemOffset = 0);
    bool processSourceRouteError(Packet *packet, const Ipv6Address& sender);
    bool processDio(const RplMessage& dio, const Ipv6Address& source);
    bool processDao(const RplMessage& dao, const Ipv6Address& source);
    std::vector<Ipv6Address> sourceRoute(Ipv6Address target) const;

  public:
    virtual ~Rpl();
    bool proxiesEdar() const { return (configurationFlags & 0x40) != 0; }
    bool registerLeaf(const Ipv6Address& target, const std::vector<uint8_t>& rovr, uint8_t tid, int lifetimeMinutes,
            bool refresh = false);
    const Ipv6Address& getPreferredParent() const { return preferred; }
    uint8_t getRpiType() const { return (configurationFlags & 0x10) ? 0x23 : 0x63; }
    int getRank() const { return rank; }
    int getMinHopRankIncrease() const { return minHop; }
    uint8_t getInstanceId() const { return instance; }
    std::vector<Ipv6Address> getEligibleParents() const;
    const NetworkInterface *getInterface() const { return interface; }
    bool handlesMulticast(const Ipv6Address& group) const;
    std::vector<Ipv6Address> getMulticastNextHops(const Ipv6Address& group) const;
    bool receiveData(Packet *packet, const NetworkInterface *&out, Ipv6Address& next, bool fromHL);
    void prepareData(Packet *packet, const Ipv6Address& next);
};

} // namespace inet::rpl
#endif
