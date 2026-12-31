// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_IEEE802154TSCH_H
#define __INET_IEEE802154TSCH_H

#include "miot/linklayer/sixtisch/JoinInformation.h"
#include <map>
#include <memory>
#include <optional>
#include <unordered_map>
#include "inet/common/clock/ClockUserModuleMixin.h"
#include "miot/linklayer/ieee802154/Ieee802154Frame_m.h"
#include "miot/linklayer/ieee802154/Ieee802154InformationElements.h"

namespace inet {

class Ieee802154StandardMac;
namespace sixtisch { class SixTop; }

/** The queue keeps ownership until a particular destination wins a cell. */
class INET_API ITschQueue
{
  public:
    virtual ~ITschQueue() = default;
    virtual std::vector<Ieee802154Address> pendingDestinations() const = 0;
    virtual void reportAttempt(bool success) = 0;
    virtual void requestFrame(const Ieee802154Address& peer) = 0;
};

class INET_API Ieee802154TschSchedule
{
  public:
    struct Link {
        int handle, offset, channel;
        bool tx, rx, shared;
        Ieee802154Address peer; // NONE binds any destination.
        bool negotiated = false;
    };
    struct Selection { Link link; bool transmit; int channel; };
  private:
    std::map<int,int> lengths;
    std::vector<Link> links;
    // Indices preserve configuration order within a cell, including after a schedule copy.
    std::unordered_map<int,std::vector<size_t>> linksByCell;
    void rebuildCellIndex();
    std::vector<int> hopping;

  public:
    void setChannels(const std::vector<int>& channels);
    void setSlotframe(int handle, int length);
    void removeSlotframe(int handle);
    void addLink(const Link& link);
    void removeLink(int handle, int offset, const Ieee802154Address& peer);
    const auto& getLinks() const { return links; }
    const auto& getSlotframes() const { return lengths; }
    const auto& getChannels() const { return hopping; }
    std::optional<Selection> select(uint64_t asn, const Ieee802154Address& destination, bool& skippedShared) const;
};

/** One local clock and one radio. All PHY requests are correlated by the owning MAC. */
class INET_API Ieee802154Tsch
{
  private:
    Ieee802154StandardMac& mac;
    Ieee802154TschSchedule schedule;
    ITschQueue *queue = nullptr;
    cMessage *prepare = nullptr, *ackOpen = nullptr;
    ClockEvent *slot = nullptr;
    cMessage *listen = nullptr, *close = nullptr, *assess = nullptr, *expiry = nullptr;
    std::optional<Ieee802154TschSchedule::Selection> active;
    simtime_t start, receiveEnd;
    clocktime_t origin;
    uint64_t asn = 0;
    int remaining = 0, exponent = 1;
    std::map<Ieee802154Address,std::pair<int,simtime_t>> lastDsn;
    bool useCca = false;
    bool skipEmptySlots = false;
    simtime_t epoch;
    uint8_t beaconKey = 0, dataKey = 0;
    std::optional<uint64_t> lastTransmission, beaconAsn;
    uint32_t marker(uint64_t index, uint8_t key) const;
    int beaconInterval = 0;
    Ieee802154Address timeSource;
    bool synchronized = false;
    simtime_t syncTimeout, lastSync;
    std::unique_ptr<sixtisch::SixTop> sixTop;
    Ieee802154Address configuredParent;
    int sampleSize = 100;
    bool transmitted = false, acknowledged = false;
    long attempts = 0, ackCount = 0, ackLosses = 0, duplicateCount = 0, busyCount = 0;
    long beaconCount = 0, controlCount = 0, controlBytes = 0, skippedCount = 0, syncCount = 0;
    int joinMetric = 0;
    int proxyPriority = -1;
    Ieee802154Address joinPeer;
    bool requireJoin = false, admitted = true, joinCancelled = false, peerEnrolled = false;
    bool parentSelected = false;
    struct PendingFrame {
        uint64_t asn;
        uint8_t key;
        uint32_t marker;
    };
    std::vector<PendingFrame> pendingFrames;
    uint8_t panPriority = 0;
    std::string networkId;
    std::optional<sixtisch::JoinInformation> joinInfo;
    Ieee802154Address receivedFrom;
    void createControl(const Ieee802154Address& peer);
    void createBeacon(uint64_t current);
    void realign(simtime_t adjustment);
    std::vector<uint8_t> linkDescriptor() const;
    void boundary();
    void transmit();
    void turnOff();

  public:
    explicit Ieee802154Tsch(Ieee802154StandardMac& mac);
    ~Ieee802154Tsch();
    void begin();
    void stop();
    void finish();
    void ackFinished();
    bool admit(const Ieee802154Address& peer, bool joinRequest) const;
    bool completeJoin(int beacon, int data);
    void cancelJoin();
    bool negotiatedServiceReady() const;
    bool hasJoinProxy() const { return synchronized && joinInfo && joinInfo->priority < 127; }
    Ieee802154Address getJoinProxy() const { return hasJoinProxy() ? timeSource : Ieee802154Address(); }
    const auto& getJoinInformation() const { return joinInfo; }
    const auto& getSchedule() const { return schedule; }
    bool handle(cMessage *msg);
    void offReady();
    void channelReady();
    void ccaResult(bool idle);
    void openAckWindow();
    void receptionStarted(simtime_t first, simtime_t end);
    bool accepts(const Ieee802154Frame& frame, simtime_t first) const;
    bool duplicate(const Ieee802154Frame& frame);
    void queued();
    void timeout();
    void completed();
    Ieee802154InformationElements::Header correction(simtime_t first) const;
    int overhead() const { return dataKey ? 6 : 0; }
    uint8_t keyIndex() const { return dataKey; }
    Ptr<Ieee802154Frame> wireFrame(const Ptr<Ieee802154Frame>& clear);
    bool unwrap(Ieee802154Frame& frame);
    void sentControl(bool success);
    bool receiveControl(const Ieee802154Address& peer, const std::vector<Ieee802154InformationElements::Payload>& payloads, bool ackSent);
    void receiveBeacon(const Ieee802154Frame& frame, simtime_t first);
    void receiveAck(const Ieee802154Frame& frame);
    static bool validAck(const Ieee802154Frame& frame, simtime_t delay);
    void radioStarted(simtime_t first, bool ack);
};

}
#endif
