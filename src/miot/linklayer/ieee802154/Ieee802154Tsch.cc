// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/ieee802154/Ieee802154Tsch.h"
#include "miot/linklayer/ieee802154/Ieee802154StandardMac.h"
#include "miot/linklayer/ieee802154/Ieee802154MacServiceTag.h"

#include "miot/linklayer/ieee802154/Ieee802154FrameCodec.h"
#include "miot/linklayer/sixtisch/SixTop.h"
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/routing/rpl/Rpl.h"
#include <set>

namespace inet {

using Mac = Ieee802154StandardMac;
using State = physicallayer::Ieee802154PhyState;
using Channel = physicallayer::Ieee802154PhyChannel;
using Admission = physicallayer::Ieee802154PhyServiceAdmission;
using Ies = Ieee802154InformationElements;

static simtime_t microseconds(int value) { return SimTime(value,SIMTIME_US); }

void Ieee802154TschSchedule::setChannels(const std::vector<int>& channels)
{
    std::set<int> unique;
    if (channels.empty())
        throw cRuntimeError("TSCH requires at least one channel");
    for (auto channel : channels)
        if (channel < 11 || channel > 26 || !unique.insert(channel).second)
            throw cRuntimeError("Invalid or repeated O-QPSK channel %d",channel);
    hopping = channels;
}

void Ieee802154TschSchedule::setSlotframe(int handle, int length)
{
    if (handle < 0 || handle > 255 || length < 1 || length > 65535)
        throw cRuntimeError("Invalid TSCH slotframe");
    for (auto& link : links)
        if (link.handle == handle && link.offset >= length)
            throw cRuntimeError("Slotframe cannot truncate an active link");
    lengths[handle] = length;
}

// Slotframe handles are 8 bits and timeslot offsets are 16 bits.
static int cellKey(int handle, int offset) { return (handle << 16) | offset; }

void Ieee802154TschSchedule::rebuildCellIndex()
{
    linksByCell.clear();
    for (size_t i = 0; i < links.size(); ++i)
        linksByCell[cellKey(links[i].handle,links[i].offset)].push_back(i);
}

void Ieee802154TschSchedule::removeSlotframe(int handle)
{
    if (!lengths.erase(handle))
        throw cRuntimeError("Unknown TSCH slotframe");
    links.erase(std::remove_if(links.begin(),links.end(),[&](const auto& link) { return link.handle == handle; }),links.end());
    rebuildCellIndex();
}

void Ieee802154TschSchedule::addLink(const Link& link)
{
    if (!lengths.count(link.handle) || link.offset < 0 || link.offset >= lengths.at(link.handle) ||
            link.channel < 0 || link.channel > 65535 || !(link.tx || link.rx) || (link.shared && !link.tx))
        throw cRuntimeError("Invalid TSCH link");
    auto& cell = linksByCell[cellKey(link.handle,link.offset)];
    for (auto index : cell)
        if (links[index].peer == link.peer)
            throw cRuntimeError("Duplicate TSCH link");
    cell.push_back(links.size());
    links.push_back(link);
}

void Ieee802154TschSchedule::removeLink(int handle, int offset, const Ieee802154Address& peer)
{
    auto it = std::find_if(links.begin(),links.end(),[&](const auto& link) {
        return link.handle == handle && link.offset == offset && link.peer == peer;
    });
    if (it == links.end())
        throw cRuntimeError("Unknown TSCH link");
    links.erase(it);
    rebuildCellIndex();
}

std::optional<Ieee802154TschSchedule::Selection> Ieee802154TschSchedule::select(uint64_t asn,
        const Ieee802154Address& destination, bool& skippedShared) const
{
    std::optional<Selection> best;
    if (hopping.empty())
        throw cRuntimeError("Cannot select a link without a TSCH hopping sequence");
    bool backoff = skippedShared;
    skippedShared = false;
    auto consider = [&](const Link& link) {
        bool tx = link.tx && !destination.isNone() && (link.peer.isNone() || link.peer == destination);
        if (tx && link.shared && backoff) {
            skippedShared = true;
            tx = false;
        }
        if (!tx && !link.rx)
            return;
        // IEEE 802.15.4-2024 10.3.2.3.4. Equal-priority ties retain configuration order.
        if (!best || (tx != best->transmit ? tx : link.handle < best->link.handle))
            best = Selection{link,tx,hopping.at((asn + link.channel) % hopping.size())};
    };
    if (links.size() <= 2 * lengths.size()) {
        for (auto& link : links)
            if (asn % lengths.at(link.handle) == uint64_t(link.offset))
                consider(link);
    }
    else {
        for (auto [handle,length] : lengths) {
            auto cell = linksByCell.find(cellKey(handle,asn % length));
            if (cell != linksByCell.end())
                for (auto index : cell->second)
                    consider(links[index]);
        }
    }
    return best;
}

Ieee802154Tsch::Ieee802154Tsch(Mac& owner) : mac(owner)
{
    if (!mac.phy || !mac.par("enableEnhancedFrames").boolValue() || mac.superframe || mac.par("enableManagement").boolValue() ||
            mac.getInteger("macPanId") == 65535 || SimTime(mac.par("initialCcaDuration")) != microseconds(128))
        throw cRuntimeError("TSCH requires a radio, enhanced frames, a configured PAN, 128 us CCA and no legacy management or superframe");
    if (mac.par("modelTschSecurity").boolValue()) {
        beaconKey = checked_int_cast<uint8_t>(mac.par("tschBeaconKeyIndex").intValue());
        dataKey = checked_int_cast<uint8_t>(mac.par("tschDataKeyIndex").intValue());
        if (!beaconKey || !dataKey || beaconKey == dataKey)
            throw cRuntimeError("TSCH requires separate nonzero beacon and DATA key indices");
    }
    requireJoin = mac.par("tschRequireJoin");
    if (*mac.par("tschJoinPeer").stringValue())
        joinPeer = Ieee802154Address(mac.par("tschJoinPeer"));
    if ((requireJoin || !joinPeer.isNone()) && (!dataKey || !mac.par("enableMsf").boolValue()))
        throw cRuntimeError("Enrollment requires modeled TSCH security and MSF");
    auto& ack = mac.enhancedAckResponse;
    if (Ies::encode(ack.headerIes,ack.payloadIes,ack.payload).size() + overhead() > 40)
        throw cRuntimeError("TSCH enhanced ACK exceeds 2400 us with Time Correction IE");
    auto array = [&](const char *name) { return check_and_cast<cValueArray *>(mac.par(name).objectValue()); };
    auto channels = array("tschChannels");
    std::vector<int> sequence;
    for (int i = 0; i < channels->size(); ++i)
        sequence.push_back(checked_int_cast<int>(channels->get(i).intValue()));
    schedule.setChannels(sequence);
    auto field = [](cValueMap *item, const char *name) { return checked_int_cast<int>(item->get(name).intValue()); };
    auto frames = array("tschSlotframes");
    for (int i = 0; i < frames->size(); ++i) {
        auto frame = check_and_cast<cValueMap *>(frames->get(i).objectValue());
        int handle = field(frame,"handle");
        if (schedule.getSlotframes().count(handle))
            throw cRuntimeError("Duplicate TSCH slotframe handle");
        schedule.setSlotframe(handle,field(frame,"length"));
    }
    auto links = array("tschLinks");
    for (int i = 0; i < links->size(); ++i) {
        auto link = check_and_cast<cValueMap *>(links->get(i).objectValue());
        std::string option = link->get("options").stringValue();
        std::string peer = link->get("peer").stringValue();
        bool shared = option == "shared";
        schedule.addLink({field(link,"handle"),field(link,"offset"),field(link,"channel"),
                shared || option == "tx",shared || option == "rx",shared,peer == "*" ? Ieee802154Address() : Ieee802154Address(peer.c_str())});
    }
    if (schedule.getLinks().empty())
        throw cRuntimeError("TSCH requires a link");
    useCca = mac.par("tschCca");
    epoch = mac.par("tschEpoch");
    if (epoch < SIMTIME_ZERO)
        throw cRuntimeError("TSCH epoch must be nonnegative");
    beaconInterval = checked_int_cast<int>(mac.par("tschBeaconInterval").intValue());
    proxyPriority = checked_int_cast<int>(mac.par("tschProxyPriority").intValue());
    panPriority = checked_int_cast<uint8_t>(mac.par("tschPanPriority").intValue());
    networkId = mac.par("tschNetworkId").stringValue();
    if (proxyPriority < -1 || proxyPriority > 127 || networkId.size() > 16)
        throw cRuntimeError("Invalid TSCH proxy priority or network ID");
    syncTimeout = mac.par("tschSyncTimeout");
    if (*mac.par("tschTimeSource").stringValue())
        timeSource = Ieee802154Address(mac.par("tschTimeSource"));
    // A clock adjustment, beacon or synchronization timeout may need a slot
    // with no scheduled link. Negotiated schedules are excluded at run time.
    skipEmptySlots = mac.par("tschSkipEmptySlots").boolValue() && schedule.getLinks().size() == 1 &&
            !beaconInterval && timeSource.isNone() && !*mac.par("clockModule").stringValue();
    if (beaconInterval < 0 || syncTimeout <= SIMTIME_ZERO || (!timeSource.isNone() && (!timeSource.isExtended() || timeSource.isExtendedGroup())))
        throw cRuntimeError("Invalid TSCH time source or beacon parameters");
    if (beaconInterval || !timeSource.isNone()) {
        auto& link = schedule.getLinks().front();
        if (link.handle || link.offset || link.channel || !link.shared || !link.peer.isNone())
            throw cRuntimeError("TSCH beacons require a shared bootstrap cell at slotframe 0, offset 0, channel offset 0");
    }
    if (*mac.par("tschParent").stringValue()) {
        configuredParent = Ieee802154Address(mac.par("tschParent"));
        if (!configuredParent.isExtended() || configuredParent.isExtendedGroup())
            throw cRuntimeError("MSF requires an individual EUI-64 parent");
    }
    sampleSize = checked_int_cast<int>(mac.par("msfSampleSize").intValue());
    queue = dynamic_cast<ITschQueue *>(mac.getParentModule()->getSubmodule("bridge"));
    prepare = new cMessage("tschPrepare");
    ackOpen = new cMessage("tschAckOpen");
    prepare->setSchedulingPriority(100); // Deliver the selected DATA request through the adapter first.
    slot = new ClockEvent("tschSlot");
    listen = new cMessage("tschRxOpen");
    close = new cMessage("tschRxClose");
    close->setSchedulingPriority(100); // Accept reception starts at the inclusive upper bound.
    assess = new cMessage("tschCca");
    expiry = new cMessage("tschExpiry");
}

Ieee802154Tsch::~Ieee802154Tsch()
{
    mac.cancelAndDeleteClockEvent(slot);
    mac.cancelAndDelete(prepare);
    mac.cancelAndDelete(ackOpen);
    mac.cancelAndDelete(listen);
    mac.cancelAndDelete(close);
    mac.cancelAndDelete(assess);
    mac.cancelAndDelete(expiry);
}

void Ieee802154Tsch::begin()
{
    if (!mac.started || !mac.phyAvailable || mac.isScheduledClockEvent(slot))
        return;
    if (mac.phy->getTimingParameters().turnaroundTime > microseconds(192) || mac.phy->getTimingParameters().symbolPeriod != microseconds(16))
        throw cRuntimeError("The TSCH template requires 2.4 GHz O-QPSK and at most 192 us turnaround");
    std::string commands = mac.par("sixPCommands").stringValue();
    if (mac.par("enableMsf").boolValue() && !commands.empty())
        throw cRuntimeError("Select either MSF or the scripted 6P scheduling function");
    if (mac.par("enableMsf").boolValue() || !commands.empty()) {
        auto local = std::get<Ieee802154Address>(*mac.pib->get("macExtendedAddress").value);
        sixTop = std::make_unique<sixtisch::SixTop>(schedule,local,sampleSize,
                checked_int_cast<int>(mac.par("msfMaxTx").intValue()),SimTime(mac.par("msfCheckInterval")),
                mac.getInteger("macMaxFrameRetries"),commands);
    }
    admitted = !requireJoin;
    joinCancelled = peerEnrolled = parentSelected = false;
    pendingFrames.clear();
    synchronized = timeSource.isNone();
    auto now = std::max(SIMTIME_ZERO,CLOCKTIME_AS_SIMTIME(mac.getClockTime()) - epoch);
    asn = (now.raw() + microseconds(10000).raw() - 1) / microseconds(10000).raw();
    if (lastTransmission)
        asn = std::max(asn,*lastTransmission + 1);
    origin = SIMTIME_AS_CLOCKTIME(epoch + microseconds(10000) * int64_t(asn));
    mac.scheduleClockEventAt(origin,slot);
}

void Ieee802154Tsch::stop()
{
    mac.cancelClockEvent(slot);
    for (auto timer : {prepare,ackOpen,listen,close,assess,expiry})
        mac.cancelEvent(timer);
    active.reset();
    if (sixTop) {
        sixTop.reset();
        schedule.removeSlotframe(1);
        schedule.removeSlotframe(2);
    }
    lastDsn.clear();
    joinInfo.reset();
    remaining = 0;
    exponent = 1;
}

bool Ieee802154Tsch::handle(cMessage *msg)
{
    if (msg == slot)
        boundary();
    else if (msg == prepare) {
        if (mac.phyOperation || !active)
            return true;
        if (mac.phyState != State::OFF)
            mac.requestState(State::OFF,Mac::PhyPurpose::TSCH_OFF);
        else
            offReady();
    }
    else if (msg == ackOpen) {
        if (mac.transaction && mac.transaction->phase == Mac::Phase::WAIT_ACK && !mac.phyOperation)
            mac.requestState(State::RECEIVE,Mac::PhyPurpose::ACK_LISTEN);
    }
    else if (msg == listen)
        mac.requestState(State::RECEIVE,Mac::PhyPurpose::IDLE);
    else if (msg == close) {
        if (receiveEnd <= simTime() && !mac.ackExchange)
            turnOff();
    }
    else if (msg == assess) {
        if (!mac.transaction || mac.phyOperation)
            return true;
        auto id = mac.allocatePhyId();
        mac.phyOperation = Mac::PhyOperation{id,Mac::PhyPurpose::CCA};
        if (mac.phy->submitCca(id) != Admission::ACCEPTED) {
            mac.phyOperation.reset();
            turnOff();
        }
    }
    else if (msg == expiry) {
        if (mac.transaction && mac.transaction->phase == Mac::Phase::WAIT_IFS)
            mac.completeData(Ieee802154MacStatus::TRANSACTION_EXPIRED);
    }
    else
        return false;
    return true;
}

void Ieee802154Tsch::boundary()
{
    if (sixTop && asn && synchronized)
        sixTop->observe(asn - 1,active,transmitted,acknowledged,receivedFrom);
    transmitted = acknowledged = false;
    receivedFrom = {};
    uint64_t current = asn++;
    origin += SIMTIME_AS_CLOCKTIME(microseconds(10000));
    mac.scheduleClockEventAt(origin,slot);
    if (synchronized && !timeSource.isNone() && simTime() - lastSync >= syncTimeout) {
        synchronized = false;
        joinInfo.reset();
        EV_INFO << "TSCH synchronization lost ASN=" << current << endl;
    }
    if (!synchronized && active && !active->transmit && mac.phyState == State::RECEIVE &&
            current % schedule.getSlotframes().at(0) != 0)
        return;
    active.reset();
    if (!mac.phyAvailable || mac.phyOperation || mac.ackExchange || mac.resetRequest)
        return;
    start = simTime();
    receiveEnd = SIMTIME_ZERO;
    if (!synchronized) {
        // Passive scan. Dwell for a slotframe, with one extra dwell on each
        // channel cycle so a periodic advertiser cannot stay in lockstep.
        const auto& channels = schedule.getChannels();
        auto index = current / schedule.getSlotframes().at(0);
        active = Ieee802154TschSchedule::Selection{schedule.getLinks().front(),false,
                channels[(index + index / channels.size()) % channels.size()]};
        mac.scheduleAt(simTime(),prepare);
        return;
    }
    auto host = mac.getParentModule()->getParentModule();
    auto ipv6 = host ? host->getSubmodule("ipv6") : nullptr;
    auto routing = ipv6 ? dynamic_cast<rpl::Rpl *>(ipv6->getSubmodule("rpl")) : nullptr;
    joinMetric = routing ? routing->getRank() == rpl::INFINITE_RANK ? 255 :
            std::clamp(routing->getRank() / routing->getMinHopRankIncrease() - 1,0,254) : 0;
    auto destination = mac.transaction && mac.transaction->phase == Mac::Phase::WAIT_IFS ?
            mac.transaction->frame->getDestinationAddress() : Ieee802154Address();
    auto destinations = queue && !mac.transaction ? queue->pendingDestinations() : std::vector<Ieee802154Address>{};
    if (sixTop) {
        auto parent = configuredParent;
        if (routing && queue && !routing->getPreferredParent().isUnspecified()) {
            auto boundary = check_and_cast<lowpan::LowpanNativeBoundary *>(mac.getParentModule()->getSubmodule("boundary"));
            auto next = boundary->resolveNeighbor(routing->getPreferredParent());
            if (next)
                parent = Ieee802154Address::fromExtended(next->getInt());
        }
        auto demand = destinations;
        if (!destination.isNone())
            demand.push_back(destination);
        // Before enrollment only autonomous cells are allowed. A parent would
        // start a 6P transaction, so supply just the queued destinations.
        parentSelected = admitted && !parent.isNone();
        sixTop->update(admitted ? parent : Ieee802154Address(), demand);
        auto control = sixTop->nextDestination();
        if (!mac.transaction && !control.isNone()) {
            bool backoff = false;
            auto cell = schedule.select(current,control,backoff);
            if (cell && cell->transmit && cell->link.handle != 0) {
                createControl(control);
                destination = control;
            }
        }
        if (current % schedule.getSlotframes().at(0) == 0) {
            if (!destination.isBroadcast())
                destination = {};
            destinations.erase(std::remove_if(destinations.begin(),destinations.end(),[&](auto& peer) {
                return !peer.isBroadcast() || !sixTop->ready();
            }),destinations.end());
        }
    }
    if (admitted && beaconInterval && joinMetric < 255 && !mac.transaction && (!sixTop || sixTop->ready()) &&
            current % (uint64_t(beaconInterval) * schedule.getSlotframes().at(0)) == 0) {
        createBeacon(current);
        destination = Ieee802154Address::SHORT_BROADCAST_ADDRESS;
    }
    bool skip = remaining > 0;
    active = schedule.select(current,destination,skip);
    if (queue && !mac.transaction) {
        for (auto& peer : destinations) {
            bool backoff = false;
            auto cell = schedule.select(current,peer,backoff);
            if (cell && cell->transmit && (!active || !active->transmit || cell->link.handle < active->link.handle)) {
                destination = peer;
                active = cell;
            }
        }
        if (!destination.isNone())
            queue->requestFrame(destination);
    }
    if (skip) {
        remaining--;
        skippedCount++;
    }
    if (!active) {
        turnOff();
        if (skipEmptySlots && !sixTop && mac.phyState == State::OFF && !mac.phyOperation) {
            const auto& link = schedule.getLinks().front();
            const int length = schedule.getSlotframes().at(link.handle);
            // asn and origin already point to the next tick. Wake one tick
            // before the cell so it is scheduled at the usual time relative
            // to simultaneous arrivals and delivery deadlines.
            int distance = (link.offset + length - int(asn % length)) % length;
            if (distance > 1) {
                auto advance = microseconds(10000) * (distance - 1);
                if (advance <= SIMTIME_MAX - CLOCKTIME_AS_SIMTIME(origin)) {
                    asn += distance - 1;
                    origin += SIMTIME_AS_CLOCKTIME(advance);
                    mac.rescheduleClockEventAt(origin,slot);
                }
            }
        }
        return;
    }
    EV_INFO << "TSCH ASN=" << current << " slotframe=" << active->link.handle << " channel=" << active->channel
            << " role=" << (active->transmit ? "TX" : "RX") << " backoff=" << remaining << endl;
    mac.scheduleAt(simTime(),prepare);
}

void Ieee802154Tsch::offReady()
{
    if (!active || !mac.started)
        return;
    Channel channel{Channel::Phy::O_QPSK,Channel::Band::MHZ_2450,active->channel};
    auto id = mac.allocatePhyId();
    mac.phyOperation = Mac::PhyOperation{id,Mac::PhyPurpose::TSCH_CHANNEL};
    if (mac.phy->submitSet(id,{"phyCurrentChannelInfo",channel}) != Admission::ACCEPTED)
        mac.phyOperation.reset();
}

void Ieee802154Tsch::channelReady()
{
    if (!active || simTime() > start + microseconds(1020) - mac.phy->getTimingParameters().turnaroundTime)
        return;
    if (!synchronized)
        mac.requestState(State::RECEIVE,Mac::PhyPurpose::IDLE);
    else if (!active->transmit) {
        mac.scheduleAt(start + microseconds(1020) - mac.phy->getTimingParameters().turnaroundTime,listen);
        mac.scheduleAt(start + microseconds(3220),close);
    }
    else if (useCca) {
        mac.requestState(State::RECEIVE,Mac::PhyPurpose::IDLE);
        mac.scheduleAt(start + microseconds(1800),assess);
    }
    else
        transmit();
}

void Ieee802154Tsch::ccaResult(bool idle)
{
    if (idle)
        transmit();
    else {
        busyCount++;
        EV_INFO << "TSCH busy CCA ASN=" << asn - 1 << endl;
        if (mac.transaction && mac.transaction->kind == Mac::Transaction::Kind::AUTO_BEACON)
            mac.completeData(Ieee802154MacStatus::CHANNEL_ACCESS_FAILURE);
        turnOff();
    }
}

void Ieee802154Tsch::transmit()
{
    if (!mac.transaction || !active || !active->transmit)
        return;
    mac.transaction->phase = Mac::Phase::WAIT_TX;
    mac.transaction->accessStartAt = start + microseconds(2120);
    mac.requestState(State::TRANSMIT,Mac::PhyPurpose::TX_READY);
}

void Ieee802154Tsch::turnOff()
{
    if (mac.started && mac.phyAvailable && !mac.phyOperation && !mac.ackExchange && mac.phyState != State::OFF)
        mac.requestState(State::OFF,Mac::PhyPurpose::IDLE);
}

void Ieee802154Tsch::openAckWindow()
{
    turnOff();
    mac.scheduleAt(mac.transaction->transmittedEnd + microseconds(800) - mac.phy->getTimingParameters().turnaroundTime,ackOpen);
}

void Ieee802154Tsch::ackFinished()
{
    turnOff();
}

void Ieee802154Tsch::receptionStarted(simtime_t first, simtime_t end)
{
    if (active && !active->transmit && first >= start + microseconds(1020) && first <= start + microseconds(3220))
        receiveEnd = end;
}

bool Ieee802154Tsch::accepts(const Ieee802154Frame& frame, simtime_t first) const
{
    if (!synchronized || !active || frame.getFrameVersion() != 2 ||
            (frame.getFrameType() == 1 && !receivedFrom.isNone()))
        return false;
    if (frame.getFrameType() == 2)
        return active->transmit;
    return frame.getFrameType() == 1 && !active->transmit && first >= start + microseconds(1020) && first <= start + microseconds(3220) &&
            (active->link.peer.isNone() || frame.getSourceAddress() == active->link.peer);
}

bool Ieee802154Tsch::duplicate(const Ieee802154Frame& frame)
{
    if (frame.getSequenceSuppressed())
        return false;
    auto it = lastDsn.find(frame.getSourceAddress());
    if (it != lastDsn.end() && it->second.first == frame.getDsn() && simTime() - it->second.second < SimTime(60)) {
        duplicateCount++;
        return true;
    }
    lastDsn[frame.getSourceAddress()] = {frame.getDsn(),simTime()};
    return false;
}

void Ieee802154Tsch::queued()
{
    mac.transaction->phase = Mac::Phase::WAIT_IFS;
    if (!mac.transaction->msdu)
        return;
    if (auto limit = mac.transaction->msdu->findTag<Ieee802154DeliveryDeadlineReq>())
        mac.rescheduleAt(std::max(simTime(),limit->deadline),expiry);
}

void Ieee802154Tsch::timeout()
{
    ackLosses++;
    if (queue && mac.transaction->kind == Mac::Transaction::Kind::DATA)
        queue->reportAttempt(false);
    if (active && active->link.shared) {
        remaining = mac.intuniform(0,(1 << exponent) - 1);
        exponent = std::min(exponent + 1,7);
    }
    turnOff();
}

void Ieee802154Tsch::completed()
{
    mac.cancelEvent(ackOpen);
    mac.cancelEvent(expiry);
    remaining = 0;
    exponent = 1;
    turnOff();
}

Ies::Header Ieee802154Tsch::correction(simtime_t first) const
{
    return Ies::timeCorrection((start + microseconds(2120) - first).inUnit(SIMTIME_US),false);
}

bool Ieee802154Tsch::validAck(const Ieee802154Frame& frame, simtime_t delay)
{
    if (delay < microseconds(800) || delay > microseconds(1200))
        return false;
    auto parsed = Ies::inspect(frame);
    auto view = std::get_if<Ies::View>(&parsed);
    if (!view)
        return false;
    auto value = Ies::readTimeCorrection(view->headers);
    return value && !value->negativeAck;
}

// Deliberately transparent simulation marker in the space of a 32-bit MIC.
// This checks profile and ASN agreement only. Payload bytes remain clear.
uint32_t Ieee802154Tsch::marker(uint64_t index, uint8_t key) const
{
    return uint32_t(index) ^ (uint32_t(index >> 32) << 16) ^ (uint32_t(key) << 24);
}

bool Ieee802154Tsch::admit(const Ieee802154Address& peer, bool joinRequest) const
{
    if (!requireJoin) return true;
    if (admitted) return !joinRequest;
    return !joinCancelled && joinRequest && hasJoinProxy() && peer == getJoinProxy();
}

void Ieee802154Tsch::cancelJoin()
{
    if (!admitted) {
        joinCancelled = true;
        pendingFrames.clear();
    }
}

bool Ieee802154Tsch::completeJoin(int beacon, int data)
{
    // Model validation of the saved link-layer envelope after CoJP provides
    // the key identifiers. No application may treat the beacon clock as trusted
    // or negotiate cells until the proxy's response passes this check.
    if (!requireJoin || admitted || joinCancelled || !hasJoinProxy() || pendingFrames.empty() ||
            beacon != beaconKey || data != dataKey) return false;
    for (const auto& saved : pendingFrames)
        if (saved.key != data || saved.marker != marker(saved.asn, data)) return false;
    admitted = true;
    pendingFrames.clear();
    EV_INFO << "TSCH enrollment verified ASN=" << asn << endl;
    return true;
}

bool Ieee802154Tsch::negotiatedServiceReady() const
{
    return synchronized && admitted && parentSelected && sixTop && sixTop->ready();
}

Ptr<Ieee802154Frame> Ieee802154Tsch::wireFrame(const Ptr<Ieee802154Frame>& clear)
{
    if (!dataKey || !admitted)
        return clear;
    uint64_t current = asn - 1;
    if (current >= (uint64_t(1) << 40) || (lastTransmission && *lastTransmission >= current))
        throw cRuntimeError("TSCH key context cannot reuse an ASN");
    lastTransmission = current;
    bool beacon = clear->getFrameType() == 0;
    uint8_t key = beacon ? beaconKey : dataKey;
    auto wire = makeShared<Ieee802154Frame>(*clear);
    auto n = clear->getPayloadArraySize();
    wire->setSecurityEnabled(true);
    wire->setPayloadArraySize(n + overhead());
    wire->setPayload(0,beacon ? 0x69 : 0x6d);
    wire->setPayload(1,key);
    for (size_t i = 0; i < n; ++i)
        wire->setPayload(2 + i,clear->getPayload(i));
    for (int i = 0; i < 4; ++i)
        wire->setPayload(n + 2 + i,marker(current,key) >> (8 * i));
    // The forensic codec already serializes an opaque protected remainder.
    wire->setComputeFcs(false);
    auto bytes = Ieee802154FrameCodec::encode(*wire);
    wire->setChunkLength(B(bytes.size()));
    bytes.resize(bytes.size() - 2);
    wire->setFcs(Ieee802154FrameCodec::calculateFcs(bytes));
    return wire;
}

bool Ieee802154Tsch::unwrap(Ieee802154Frame& frame)
{
    if (!dataKey)
        return !frame.getSecurityEnabled();
    bool beacon = frame.getFrameType() == 0;
    bool ack = frame.getFrameType() == 2;
    bool addressed = !beacon && frame.getDestinationAddress() ==
            std::get<Ieee802154Address>(*mac.pib->get("macExtendedAddress").value) &&
            frame.getDestinationPanId() == mac.getInteger("macPanId");
    if (!frame.getSecurityEnabled()) {
        // RFC 9031 sections 4–5. Only the configured pledge may send its
        // unprotected first-hop join request and response ACKs to this JP.
        bool allowed = !joinPeer.isNone() && !peerEnrolled && frame.getFrameVersion() == 2 &&
                frame.getSourceAddress() == joinPeer && (ack || frame.getFrameType() == 1) &&
                addressed && simTime() < SimTime(mac.par("tschJoinUntil"));
        if (allowed)
            EV_INFO << "TSCH join exception " << (ack ? "ACK" : "DATA") << " ASN=" << asn - 1 << endl;
        return allowed;
    }
    if (!admitted && !beacon && (!addressed || joinCancelled || !hasJoinProxy() || frame.getSourceAddress() != getJoinProxy()))
        return false;
    uint8_t key = beacon ? beaconKey : dataKey;
    auto size = frame.getPayloadArraySize();
    if (frame.getFrameVersion() != 2 || !frame.getSecurityEnabled() || size < 6 ||
            frame.getPayload(0) != (beacon ? 0x69 : 0x6d) || (admitted && frame.getPayload(1) != key))
        return false;
    uint32_t value = 0;
    for (size_t i = 0; i < 4; ++i)
        value |= uint32_t(frame.getPayload(size - 4 + i)) << (8 * i);
    if (!admitted && !beacon && !ack) {
        if (pendingFrames.size() >= 64) return false;
        pendingFrames.push_back({asn - 1, frame.getPayload(1), value});
    }
    else if (admitted && !beacon && value != marker(asn - 1,key))
        return false;
    if (addressed && !joinPeer.isNone() && frame.getSourceAddress() == joinPeer)
        peerEnrolled = true;
    for (size_t i = 0; i < size - 6; ++i)
        frame.setPayload(i,frame.getPayload(i + 2));
    frame.setPayloadArraySize(size - 6);
    frame.setSecurityEnabled(false);
    auto parsed = Ies::inspect(frame);
    auto view = std::get_if<Ies::View>(&parsed);
    if (!view)
        return false;
    if (beacon) {
        if (view->payloads.empty())
            return false;
        auto nested = Ies::inspectNested(view->payloads[0]);
        auto elements = std::get_if<std::vector<Ies::Nested>>(&nested);
        if (!elements)
            return false;
        for (auto& ie : *elements)
            if (!ie.longForm && ie.id == 0x1a && ie.content.size() == 6) {
                uint64_t advertised = 0;
                for (int i = 4; i >= 0; --i)
                    advertised = (advertised << 8) | ie.content[i];
                return (!admitted || value == marker(advertised,key)) && (!beaconAsn || advertised > *beaconAsn) &&
                        (!lastTransmission || advertised > *lastTransmission);
            }
        return false;
    }
    return true;
}

void Ieee802154Tsch::createControl(const Ieee802154Address& peer)
{
    auto content = Ies::encode({},{{5,sixTop->takeMessage()}},{});
    auto frame = makeShared<Ieee802154Frame>();
    frame->setFrameVersion(2);
    frame->setSourceAddress(std::get<Ieee802154Address>(*mac.pib->get("macExtendedAddress").value));
    frame->setDestinationAddress(peer);
    frame->setDestinationPanId(mac.getInteger("macPanId"));
    frame->setSourcePanId(mac.getInteger("macPanId"));
    frame->setDsn(mac.getInteger("macDsn"));
    mac.pib->set("macDsn",uint64_t((frame->getDsn() + 1) & 255));
    frame->setAckRequest(true);
    frame->setInformationElementsPresent(true);
    frame->setPayloadArraySize(content.size());
    for (size_t i = 0; i < content.size(); ++i)
        frame->setPayload(i,content[i]);
    Ieee802154FrameCodec::finalize(*frame);
    mac.transaction = Mac::Transaction{0,nullptr,0,frame};
    mac.transaction->kind = Mac::Transaction::Kind::SIXP;
    mac.transaction->phase = Mac::Phase::WAIT_IFS;
}

void Ieee802154Tsch::sentControl(bool success)
{
    if (sixTop)
        sixTop->sent(success);
}

bool Ieee802154Tsch::receiveControl(const Ieee802154Address& peer, const std::vector<Ies::Payload>& payloads, bool ackSent)
{
    receivedFrom = peer;
    for (auto& ie : payloads)
        if (ie.group == 5 && !ie.content.empty() && ie.content[0] == 1) {
            if (sixTop && admitted && (peer != joinPeer || peerEnrolled))
                sixTop->receive(peer,ie.content,ackSent);
            return true;
        }
    return false;
}

std::vector<uint8_t> Ieee802154Tsch::linkDescriptor() const
{
    auto length = schedule.getSlotframes().at(0);
    return {1,0,uint8_t(length),uint8_t(length >> 8),1,0,0,0,0,0x0f};
}

void Ieee802154Tsch::createBeacon(uint64_t current)
{
    std::vector<uint8_t> synchronization;
    for (int i = 0; i < 5; ++i)
        synchronization.push_back(current >> (8 * i));
    synchronization.push_back(joinMetric);
    // IEEE 802.15.4-2024 10.16. An ID-only hopping IE denotes the
    // preconfigured sequence (ID 1). The timeslot template is default.
    auto nested = Ies::encodeNested({{false,0x1a,synchronization},{false,0x1c,{0}},
            {true,0x09,{1}},{false,0x1b,linkDescriptor()}});
    std::vector<Ies::Payload> payloads{{1,nested}};
    if (proxyPriority >= 0) {
        sixtisch::JoinInformation info;
        info.priority = proxyPriority;
        info.rankPriority = joinMetric;
        info.panPriority = panPriority;
        info.network = networkId;
        payloads.push_back(info.encode());
    }
    auto content = Ies::encode({},payloads,{});
    auto frame = makeShared<Ieee802154Frame>();
    frame->setFrameVersion(2);
    frame->setFrameType(0);
    frame->setSequenceSuppressed(true);
    frame->setSourceAddress(std::get<Ieee802154Address>(*mac.pib->get("macExtendedAddress").value));
    frame->setDestinationAddress(Ieee802154Address::SHORT_BROADCAST_ADDRESS);
    frame->setPanCompression(true);
    frame->setDestinationPanId(mac.getInteger("macPanId"));
    frame->setInformationElementsPresent(true);
    frame->setPayloadArraySize(content.size());
    for (size_t i = 0; i < content.size(); ++i)
        frame->setPayload(i,content[i]);
    Ieee802154FrameCodec::finalize(*frame);
    mac.transaction = Mac::Transaction{0,nullptr,0,frame};
    mac.transaction->kind = Mac::Transaction::Kind::AUTO_BEACON;
    mac.transaction->phase = Mac::Phase::WAIT_IFS;
}

void Ieee802154Tsch::realign(simtime_t adjustment)
{
    auto target = origin + SIMTIME_AS_CLOCKTIME(adjustment);
    if (target <= mac.getClockTime())
        return;
    origin = target;
    mac.rescheduleClockEventAt(origin,slot);
    synchronized = true;
    syncCount++;
    lastSync = simTime();
    EV_INFO << "TSCH synchronized nextASN=" << asn << " adjustment=" << adjustment << endl;
}

void Ieee802154Tsch::receiveBeacon(const Ieee802154Frame& frame, simtime_t first)
{
    if (!active || active->transmit || timeSource.isNone() || frame.getSourceAddress() != timeSource ||
            frame.getFrameVersion() != 2 || frame.getSecurityEnabled() || frame.getAckRequest() ||
            !frame.getDestinationAddress().isShortBroadcast() || frame.getDestinationPanId() != mac.getInteger("macPanId") ||
            (synchronized && (first < start + microseconds(1020) || first > start + microseconds(3220))))
        return;
    auto parsed = Ies::inspect(frame);
    auto view = std::get_if<Ies::View>(&parsed);
    if (!view || view->payloads.empty() || view->payloads.size() > 2)
        return;
    std::optional<sixtisch::JoinInformation> advertisedProxy;
    if (view->payloads.size() == 2) {
        advertisedProxy = sixtisch::JoinInformation::decode(view->payloads.back());
        if (!advertisedProxy || (!networkId.empty() && advertisedProxy->network != networkId))
            return;
    }
    else if (!networkId.empty())
        return;
    auto nested = Ies::inspectNested(view->payloads.front());
    auto elements = std::get_if<std::vector<Ies::Nested>>(&nested);
    if (!elements || elements->size() != 4)
        return;
    bool hopping = false, timing = false, cell = false;
    std::optional<uint64_t> advertised;
    for (auto& ie : *elements) {
        if (!ie.longForm && ie.id == 0x1a && ie.content.size() == 6 && ie.content[5] != 255) {
            uint64_t value = 0;
            for (int i = 4; i >= 0; --i)
                value = (value << 8) | ie.content[i];
            advertised = value;
        }
        else if (ie.longForm && ie.id == 9)
            hopping = ie.content == std::vector<uint8_t>{1};
        else if (!ie.longForm && ie.id == 0x1c)
            timing = ie.content == std::vector<uint8_t>{0};
        else if (!ie.longForm && ie.id == 0x1b)
            cell = ie.content == linkDescriptor();
    }
    if (!advertised || !hopping || !timing || !cell || *advertised % schedule.getSlotframes().at(0) ||
            active->channel != schedule.getChannels()[*advertised % schedule.getChannels().size()] ||
            (synchronized && *advertised != asn - 1))
        return;
    joinInfo = advertisedProxy;
    if (joinInfo)
        EV_INFO << "TSCH proxy advertisement from=" << timeSource.str() << " priority=" << int(joinInfo->priority) << endl;
    beaconAsn = advertised;
    asn = *advertised + 1;
    auto target = mac.getClockTime() + SIMTIME_AS_CLOCKTIME(first + microseconds(7880) - simTime());
    realign(CLOCKTIME_AS_SIMTIME(target - origin));
    turnOff();
}

void Ieee802154Tsch::receiveAck(const Ieee802154Frame& frame)
{
    acknowledged = true;
    if (queue && mac.transaction->kind == Mac::Transaction::Kind::DATA)
        queue->reportAttempt(true);
    if (timeSource.isNone() || frame.getSourceAddress() != timeSource)
        return;
    auto view = std::get<Ies::View>(Ies::inspect(frame));
    auto correction = Ies::readTimeCorrection(view.headers);
    if (correction)
        realign(microseconds(correction->microseconds));
}

void Ieee802154Tsch::radioStarted(simtime_t first, bool ack)
{
    transmitted = !ack;
    bool beacon = mac.transaction && mac.transaction->frame->getFrameType() == 0;
    bool control = mac.transaction && mac.transaction->kind == Mac::Transaction::Kind::SIXP;
    if (ack)
        ackCount++;
    else if (beacon)
        beaconCount++;
    else if (control) {
        controlCount++;
        controlBytes += mac.transaction->frame->getChunkLength().get<B>() + overhead();
    }
    else
        attempts++;
    EV_INFO << "TSCH PHY ASN=" << asn - 1 << " " << (ack ? "ACK" : beacon ? "EB" : control ? "6P" : "DATA") << " start=" << first
            << " offset=" << first - start << endl;
}

void Ieee802154Tsch::finish()
{
    mac.recordScalar("TSCH DATA attempts",attempts);
    mac.recordScalar("TSCH ACK sent",ackCount);
    mac.recordScalar("TSCH ACK timeouts",ackLosses);
    mac.recordScalar("TSCH duplicate frames",duplicateCount);
    mac.recordScalar("TSCH busy assessments",busyCount);
    mac.recordScalar("TSCH shared cells skipped",skippedCount);
    mac.recordScalar("TSCH beacons sent",beaconCount);
    mac.recordScalar("TSCH clock updates",syncCount);
    mac.recordScalar("6P frames sent",controlCount);
    mac.recordScalar("6P frame bytes",controlBytes);
}

} // namespace inet
