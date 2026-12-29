// SPDX-License-Identifier: LGPL-3.0-or-later
#include <algorithm>
#include <cstdint>
#include <deque>
#include <iomanip>
#include <map>
#include <set>
#include <sstream>
#include <omnetpp.h>
#include "miot/linklayer/ble/BlePacket.h"
#include "miot/physicallayer/wireless/ble/BleRadio.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/Protocol.h"

namespace inet::ble {
using namespace omnetpp;
extern const Protocol bleProtocol;

// The AD data contains a plaintext Network PDU and a simulated NetMIC marker.
// It is deliberately not interoperable with encrypted Bluetooth Mesh PDUs.
class FloodMessage : public cMessage {
  public:
    Bytes ad;
    FloodMessage(const char *name) : cMessage(name) {}
    FloodMessage *dup() const override { return new FloodMessage(*this); }
};

struct FloodNetworkPdu {
    int source = 0, destination = 0, sequence = 0, ttl = 0;
    Bytes transport;
    bool control = false;
};

static Bytes makeAd(const FloodNetworkPdu& pdu)
{
    // AD type 0x2a, IVI/NID zero, CTL, TTL, SEQ, SRC, DST, TransportPDU,
    // and a fixed stand-in for NetMIC. Multi-octet mesh fields
    // are in network byte order. No encryption or privacy obfuscation occurs.
    Bytes ad = {uint8_t(1 + 13 + pdu.transport.size() + (pdu.control ? 4 : 0)), 0x2a, 0,
                uint8_t(pdu.ttl | (pdu.control ? 128 : 0)), uint8_t(pdu.sequence >> 16),
                uint8_t(pdu.sequence >> 8), uint8_t(pdu.sequence),
                uint8_t(pdu.source >> 8), uint8_t(pdu.source),
                uint8_t(pdu.destination >> 8), uint8_t(pdu.destination)};
    ad.insert(ad.end(), pdu.transport.begin(), pdu.transport.end());
    ad.insert(ad.end(), {0x4d, 0x49, 0x4f, 0x54}); // "MIOT", not an authenticator
    if (pdu.control) ad.insert(ad.end(), {0x4d, 0x49, 0x4f, 0x54});
    return ad;
}

static bool parseAd(const Bytes& ad, FloodNetworkPdu& pdu)
{
    if (ad.size() < 16 || ad.size() > 31 || ad[0] != ad.size() - 1 ||
            ad[1] != 0x2a || ad[2] != 0 ||
            !std::equal(ad.end() - 4, ad.end(), Bytes{0x4d, 0x49, 0x4f, 0x54}.begin()))
        return false;
    pdu.control = ad[3] & 128;
    if (pdu.control && (ad.size() != 26 || ad[11] != 0 ||
            !std::equal(ad.end() - 8, ad.end() - 4, ad.end() - 4))) return false;
    pdu.ttl = ad[3] & 127;
    pdu.sequence = (int(ad[4]) << 16) | (int(ad[5]) << 8) | ad[6];
    pdu.source = (int(ad[7]) << 8) | ad[8];
    pdu.destination = (int(ad[9]) << 8) | ad[10];
    pdu.transport.assign(ad.begin() + 11, ad.end() - (pdu.control ? 8 : 4));
    return pdu.source > 0 && pdu.source <= 0x7fff && pdu.destination != 0;
}

class BleMeshFlood : public cSimpleModule {
    std::map<int, int> lastSequence;
    std::set<int> subscriptions;
    struct Segments {
        int last = -1;
        std::map<int, Bytes> parts;
        uint32_t mask = 0;
        bool complete = false;
        cMessage *expiry = nullptr;
    };
    cMessage *retry = nullptr;
    std::vector<FloodNetworkPdu> pending;
    int attempts = 0, nextSequence = 0, segmentRetransmissions = 0, expired = 0, confirmed = 0;
    uint32_t acknowledged = 0;
    static uint32_t fullMask(int last) { return UINT32_MAX >> (31 - last); }

    void sendMissing()
    {
        if (attempts++ >= par("segmentRetries").intValue()) {
            pending.clear();
            return;
        }
        int sent = 0;
        for (size_t i = 0; i < pending.size(); ++i) {
            if (acknowledged & (UINT32_C(1) << i)) continue;
            auto& pdu = pending[i];
            lastSequence[pdu.source] = pdu.sequence = nextSequence++;
            advertise(pdu, SimTime(2 * sent++, SIMTIME_MS), 1);
            ++segmentRetransmissions;
        }
        scheduleAfter(par("segmentTimeout"), retry);
    }

    void acknowledge(const FloodNetworkPdu& segment, int seqZero, uint32_t mask)
    {
        if (nextSequence > 0xffffff) return;
        FloodNetworkPdu ack;
        ack.source = segment.destination;
        ack.destination = segment.source;
        ack.control = true;
        ack.ttl = par("ttl");
        lastSequence[ack.source] = ack.sequence = nextSequence++;
        ack.transport = {0, uint8_t(seqZero >> 6), uint8_t(seqZero << 2), uint8_t(mask >> 24),
                         uint8_t(mask >> 16), uint8_t(mask >> 8), uint8_t(mask)};
        advertise(ack, SimTime(600, SIMTIME_US), 1);
    }
    std::map<std::pair<int, int>, Segments> assemblies;
    physicallayer::BleRadio *radio = nullptr;
    cMessage *radioEnd = nullptr;
    bool provisioned = true;
    int radioBusy = 0;
    std::deque<FloodNetworkPdu> friendQueue;
    bool friendAwaitingAck = false, friendResponseBit = false;
    bool lowPowerBit = false, pollListening = false, omittedFriendResponse = false;
    int pollsSent = 0, friendAcknowledged = 0, friendResponses = 0, friendRetransmissions = 0;
    int delivered = 0, relayed = 0, duplicates = 0, transmissions = 0, invalid = 0;
    void advertise(const FloodNetworkPdu& pdu, simtime_t delay, int copies = 0) {
        Bytes ad = makeAd(pdu);
        // LE 1M legacy advertisement: 16 octets outside AdvData, including
        // AdvA, preamble, access address, link header and CRC. The explicit
        // links carry the AD at the end of this airtime, plus their delay.
        simtime_t airtime = SimTime(int64_t(16 + ad.size()) * 8, SIMTIME_US);
        simtime_t interval = par("retransmitInterval");
        for (int copy = 0; copy < (copies ? copies : par("transmitCount").intValue()); ++copy) {
            simtime_t start = delay + interval * copy;
            EV_INFO << "Mesh advertise start=" << simTime() + start << " airtime=" << airtime
                    << " ad=" << hex(ad) << endl;
            ++transmissions;
            if (radio) {
                auto packet = new FloodMessage("radio transmit");
                packet->ad = ad;
                scheduleAt(simTime() + start, packet);
                continue;
            }
            for (int i = 0; i < gateSize("out"); ++i) {
                if (!gate("out", i)->isConnected()) continue;
                auto packet = new FloodMessage("mesh advertisement");
                packet->ad = ad;
                sendDelayed(packet, start + airtime, "out", i);
            }
        }
    }
  protected:
    void initialize() override {
        if (par("radioBearer").boolValue()) {
            radio = check_and_cast<physicallayer::BleRadio *>(getParentModule()->getSubmodule("radio"));
            radioEnd = new cMessage("mesh radio end");
            radioEnd->setSchedulingPriority(1);
            auto startup = new cMessage("mesh radio startup");
            startup->setSchedulingPriority(-1);
            scheduleAt(SIMTIME_ZERO, startup);
        }
        int address = par("address"), ttl = par("ttl"), sequence = par("sequence");
        int source = par("source"), destination = par("destination");
        auto transport = parseHex(par("transportPdu").stdstringValue());
        std::istringstream input(par("subscriptions").stdstringValue());
        int group;
        while (input >> std::setbase(0) >> group) {
            if (group < 0xc000 || group > 0xfeff)
                throw cRuntimeError("Invalid Mesh group subscription");
            subscriptions.insert(group);
        }
        if (!input.eof())
            throw cRuntimeError("Invalid Mesh group subscription list");
        auto segmented = parseHex(par("segmentedPayload").stdstringValue());
        nextSequence = sequence;
        int retries = par("segmentRetries"), omitted = par("omitFirstSegment");
        if (par("segmentAcknowledgments").boolValue()) {
            if (destination > 0x7fff || retries < 0 || retries > 10 || omitted < -1 ||
                    par("segmentTimeout").doubleValue() <= 0.064 || par("incompleteTimeout").doubleValue() <= 0 ||
                    (address == source && (segmented.empty() || omitted >= int((segmented.size()+11)/12) ||
                    sequence + (1 + retries) * ((segmented.size()+11)/12) > 0x1000000)))
                throw cRuntimeError("Invalid segmented unicast parameters");
            retry = new cMessage("segment retry");
        }
        if (segmented.size() > 384 || (!segmented.empty() && sequence + (segmented.size() - 1) / 12 > 0xffffff))
            throw cRuntimeError("Mesh segmented payload or sequence exceeds modeled limit");
        if (address < 1 || address > 0x7fff || source < 1 || source > 0x7fff ||
                destination < 1 || destination > 0xffff || ttl < 0 || ttl > 127 ||
                sequence < 0 || sequence > 0xffffff || transport.empty() || transport.size() > 16 ||
                par("relayDelay").doubleValue() < 0 || par("startTime").doubleValue() < 0 ||
                par("transmitCount").intValue() < 1 || par("transmitCount").intValue() > 8 ||
                par("retransmitInterval").doubleValue() < 0.01)
            throw cRuntimeError("Invalid Mesh address, transport PDU, timing or transmission count");
        provisioned = !par("requiresProvisioning").boolValue();
        if (par("provisionTarget").intValue()) {
            if (!radio || par("provisionTarget").intValue() < 1 || par("provisionTarget").intValue() > 0x7fff || par("provisionTime").doubleValue() <= 0)
                throw cRuntimeError("Modeled provisioning requires a radio, target and positive start time");
            scheduleAt(par("provisionTime"), new cMessage("mesh provision invite"));
        }
        if (par("friendAddress").intValue()) {
            if (!radio || par("friendAddress").intValue() < 1 || par("friendAddress").intValue() > 0x7fff ||
                    par("pollTime").doubleValue() <= 0 || par("pollWindow").doubleValue() <= 0 ||
                    par("pollCount").intValue() < 1 || (par("pollCount").intValue() > 1 &&
                    par("pollInterval").doubleValue() <= par("pollWindow").doubleValue()))
                throw cRuntimeError("Low-power example requires a radio, Friend address and positive poll timing");
            scheduleAt(par("pollTime"), new cMessage("mesh friend poll"));
        }
        if (par("friendFor").intValue() < 0 || par("friendFor").intValue() > 0x7fff)
            throw cRuntimeError("Invalid modeled Friend destination");
        if (address == source)
            scheduleAt(par("startTime"), new cMessage("originate"));
    }
    void handleMessage(cMessage *msg) override {
        if (msg == retry) { sendMissing(); return; }
        if (msg->isSelfMessage() && msg->getKind() == 101) {
            for (auto it = assemblies.begin(); it != assemblies.end(); ++it) {
                if (it->second.expiry != msg) continue;
                if (!it->second.complete) ++expired;
                assemblies.erase(it);
                break;
            }
            delete msg;
            return;
        }
        if (msg->isSelfMessage() && !strcmp(msg->getName(), "mesh radio startup")) {
            delete msg;
            radio->tune(37);
            radio->setRadioMode(par("friendAddress").intValue() ? physicallayer::IRadio::RADIO_MODE_OFF : physicallayer::IRadio::RADIO_MODE_RECEIVER);
            return;
        }
        if (msg->isSelfMessage() && !strcmp(msg->getName(), "mesh provision invite")) {
            delete msg;
            FloodNetworkPdu invite;
            invite.source = par("address"); invite.destination = par("provisionTarget");
            invite.sequence = 0; invite.ttl = 0; invite.transport = {0xf0, 0x4d, 0x49};
            EV_INFO << "Mesh modeled-provision-invite target=" << invite.destination << endl;
            advertise(invite, SIMTIME_ZERO, 1);
            return;
        }
        if (msg->isSelfMessage() && !strcmp(msg->getName(), "mesh friend sleep")) {
            delete msg;
            pollListening = false;
            if (!radioEnd->isScheduled()) radio->setRadioMode(physicallayer::IRadio::RADIO_MODE_OFF);
            return;
        }
        if (msg->isSelfMessage() && !strcmp(msg->getName(), "mesh friend poll")) {
            delete msg;
            FloodNetworkPdu poll;
            poll.source = par("address"); poll.destination = par("friendAddress");
            poll.sequence = 0; poll.ttl = 0; poll.transport = {0xf0, 0x4d, 0x50, uint8_t(lowPowerBit)};
            pollListening = true;
            ++pollsSent;
            EV_INFO << "Mesh modeled-poll src=" << poll.source << " friend=" << poll.destination << endl;
            advertise(poll, SIMTIME_ZERO, 1);
            scheduleAfter(par("pollWindow"), new cMessage("mesh friend sleep"));
            if (pollsSent < par("pollCount").intValue())
                scheduleAfter(par("pollInterval"), new cMessage("mesh friend poll"));
            return;
        }
        if (msg == radioEnd) {
            bool asleep = par("friendAddress").intValue() && !pollListening;
            radio->setRadioMode(asleep ? physicallayer::IRadio::RADIO_MODE_OFF : physicallayer::IRadio::RADIO_MODE_RECEIVER);
            return;
        }
        if (msg->isSelfMessage() && dynamic_cast<FloodMessage *>(msg)) {
            auto frame = check_and_cast<FloodMessage *>(msg);
            if (radioEnd->isScheduled()) { ++radioBusy; delete frame; return; }
            Bytes payload;
            append(payload, par("address").intValue(), 6);
            payload.insert(payload.end(), frame->ad.begin(), frame->ad.end());
            Bytes bytes = encode(2, payload); // ADV_NONCONN_IND
            delete frame;
            radio->setRadioMode(physicallayer::IRadio::RADIO_MODE_TRANSMITTER);
            auto packet = new Packet("Mesh advertising", makeShared<BytesChunk>(bytes));
            packet->addTag<PacketProtocolTag>()->setProtocol(&bleProtocol);
            send(packet, "radioOut");
            scheduleAt(simTime() + SimTime(int64_t(bytes.size()) * 8, SIMTIME_US), radioEnd);
            return;
        }
        if (msg->isSelfMessage()) {
            delete msg;
            if (!provisioned) { EV_INFO << "Mesh modeled-unprovisioned drop" << endl; return; }
            FloodNetworkPdu pdu;
            pdu.source = par("source");
            pdu.destination = par("destination");
            pdu.ttl = par("ttl");
            pdu.sequence = par("sequence");
            pdu.transport = parseHex(par("transportPdu").stdstringValue());
            lastSequence[pdu.source] = pdu.sequence;
            EV_INFO << "Mesh originate src=" << pdu.source << " ttl=" << pdu.ttl << endl;
            // TTL 1 is reserved for relayed packets at the bearer output.
            if (pdu.ttl == 1) {
                EV_INFO << "Mesh suppress originated TTL 1" << endl;
                return;
            }
            auto segmented = parseHex(par("segmentedPayload").stdstringValue());
            if (segmented.empty())
                advertise(pdu, SIMTIME_ZERO);
            else {
                int last = (segmented.size() - 1) / 12;
                int seqZero = pdu.sequence & 0x1fff;
                for (int part = 0; part <= last; ++part) {
                    pdu.sequence = par("sequence").intValue() + part;
                    int header = (seqZero << 10) | (part << 5) | last;
                    pdu.transport = {0x80, uint8_t(header >> 16), uint8_t(header >> 8), uint8_t(header)};
                    auto begin = segmented.begin() + part * 12;
                    auto end = segmented.begin() + std::min(segmented.size(), size_t(part + 1) * 12);
                    pdu.transport.insert(pdu.transport.end(), begin, end);
                    lastSequence[pdu.source] = pdu.sequence;
                    if (retry) {
                        pending.push_back(pdu);
                        nextSequence = pdu.sequence + 1;
                        if (part != par("omitFirstSegment").intValue())
                            advertise(pdu, SimTime(part * 2, SIMTIME_MS), 1);
                    }
                    else advertise(pdu, SimTime(part * 2, SIMTIME_MS));
                }
                if (retry) scheduleAfter(par("segmentTimeout"), retry);
            }
            return;
        }
        Bytes ad;
        uint64_t advertiser = 0;
        if (radio && msg->arrivedOn("radioIn")) {
            auto packet = check_and_cast<Packet *>(msg);
            auto bytes = packet->peekDataAsBytes()->getBytes();
            if (!validate(bytes, ADV_ACCESS, ADV_INIT, packet->hasBitError()) &&
                    (bytes[5] & 15) == 2 && bytes[6] >= 6 && bytes[6] <= 37) {
                advertiser = read(bytes, 7, 6);
                ad.assign(bytes.begin() + 13, bytes.end() - 3);
            }
            delete packet;
        }
        else {
            auto packet = check_and_cast<FloodMessage *>(msg);
            ad = packet->ad;
            delete packet;
        }
        FloodNetworkPdu pdu;
        bool valid = parseAd(ad, pdu);
        if (!valid) { ++invalid; return; }
        if (par("requiresProvisioning").boolValue() && pdu.destination == par("address").intValue() && pdu.transport == Bytes{0xf0, 0x4d, 0x49}) {
            if (!provisioned && par("requiresProvisioning").boolValue()) {
                provisioned = true;
                FloodNetworkPdu reply;
                reply.source = par("address"); reply.destination = pdu.source;
                reply.sequence = 0; reply.ttl = 0; reply.transport = {0xf0, 0x4d, 0x43};
                EV_INFO << "Mesh modeled-provisioned address=" << reply.source << endl;
                advertise(reply, SimTime(1, SIMTIME_MS), 1);
            }
            return;
        }
        if (par("provisionTarget").intValue() == pdu.source && pdu.destination == par("address").intValue() && pdu.transport == Bytes{0xf0, 0x4d, 0x43}) {
            EV_INFO << "Mesh modeled-provision-complete peer=" << pdu.source << endl;
            return;
        }
        if (!provisioned) return;
        if (par("friendFor").intValue() == pdu.source && advertiser == uint64_t(pdu.source) && pdu.destination == par("address").intValue() &&
                !pdu.control && pdu.transport.size() == 4 && pdu.transport[0] == 0xf0 &&
                pdu.transport[1] == 0x4d && pdu.transport[2] == 0x50 && pdu.transport[3] <= 1) {
            bool bit = pdu.transport[3];
            if (friendAwaitingAck && bit != friendResponseBit) {
                friendQueue.pop_front();
                friendAwaitingAck = false;
                ++friendAcknowledged;
            }
            EV_INFO << "Mesh modeled-friend-poll bit=" << bit << " queued=" << friendQueue.size() << endl;
            if (!friendQueue.empty()) {
                if (friendAwaitingAck) ++friendRetransmissions;
                friendAwaitingAck = true;
                friendResponseBit = bit;
                if (par("omitFirstFriendResponse").boolValue() && !omittedFriendResponse) {
                    omittedFriendResponse = true;
                    EV_INFO << "Mesh modeled-friend-response omitted" << endl;
                }
                else {
                    ++friendResponses;
                    advertise(friendQueue.front(), SimTime(1, SIMTIME_MS), 1);
                }
            }
            return;
        }
        auto previous = lastSequence.find(pdu.source);
        if (previous != lastSequence.end() && pdu.sequence <= previous->second) {
            ++duplicates;
            EV_INFO << "Mesh duplicate src=" << pdu.source << endl;
            return;
        }
        // The modeled advertiser address identifies the immediate sender.
        // The network source still identifies the origin of the queued data.
        if (par("friendAddress").intValue()) {
            if (!pollListening || advertiser != uint64_t(par("friendAddress").intValue()) ||
                    pdu.destination != par("address").intValue())
                return;
            lowPowerBit = !lowPowerBit;
            pollListening = false;
        }
        lastSequence[pdu.source] = pdu.sequence;
        if (par("friendFor").intValue() && pdu.destination == par("friendFor").intValue()) {
            if (friendQueue.size() < 8) {
                friendQueue.push_back(pdu);
                EV_INFO << "Mesh modeled-friend-queued dst=" << pdu.destination << endl;
            }
            return;
        }
        bool localUnicast = pdu.destination == par("address").intValue();
        if (localUnicast || pdu.destination == 0xffff || subscriptions.count(pdu.destination)) {
            if (pdu.control) {
                const auto& t = pdu.transport;
                if (!localUnicast || pending.empty() || pdu.source != pending.front().destination ||
                        (t[1] & 128) || (t[2] & 3) || ((t[1] << 6) | (t[2] >> 2)) != (par("sequence").intValue() & 8191))
                    return;
                uint32_t mask = (uint32_t(t[3]) << 24) | (uint32_t(t[4]) << 16) | (uint32_t(t[5]) << 8) | t[6];
                uint32_t all = fullMask(int(pending.size()) - 1);
                if (mask & ~all) return;
                acknowledged |= mask;
                if (acknowledged == all) {
                    cancelEvent(retry);
                    ++confirmed;
                    pending.clear();
                }
            }
            else if (pdu.transport[0] == 0x80) {
                if (pdu.transport.size() < 5) { ++invalid; return; }
                int header = (int(pdu.transport[1]) << 16) | (int(pdu.transport[2]) << 8) | pdu.transport[3];
                int seqZero = (header >> 10) & 0x1fff, part = (header >> 5) & 31, last = header & 31;
                if (part > last || (part < last && pdu.transport.size() != 16)) { ++invalid; return; }
                {
                    auto key = std::make_pair(pdu.source, seqZero);
                    auto& assembly = assemblies[key];
                    if (assembly.last == -1) {
                        assembly.last = last;
                        assembly.expiry = new cMessage("incomplete timer", 101);
                        scheduleAfter(par("incompleteTimeout"), assembly.expiry);
                    }
                    if (assembly.last == last) {
                        assembly.parts.emplace(part, Bytes(pdu.transport.begin() + 4, pdu.transport.end()));
                        assembly.mask |= UINT32_C(1) << part;
                        if (retry && localUnicast) acknowledge(pdu, seqZero, assembly.mask);
                        if (!assembly.complete && assembly.mask == fullMask(last)) {
                            Bytes joined;
                            for (const auto& segment : assembly.parts)
                                joined.insert(joined.end(), segment.second.begin(), segment.second.end());
                            ++delivered;
                            EV_INFO << "Mesh deliver-segmented src=" << pdu.source << " payload=" << hex(joined) << endl;
                            assembly.complete = true;
                        }
                    }
                }
            }
            else {
                ++delivered;
                EV_INFO << "Mesh deliver src=" << pdu.source << " ttl=" << pdu.ttl
                        << " transport=" << hex(pdu.transport) << endl;
            }
        }
        // A unicast packet for this element has reached its destination.
        if (!localUnicast && par("relay").boolValue() && pdu.ttl > 1) {
            --pdu.ttl;
            ++relayed;
            EV_INFO << "Mesh relay src=" << pdu.source << " ttl=" << pdu.ttl << endl;
            advertise(pdu, par("relayDelay"));
        }
    }
    ~BleMeshFlood() override {
        for (auto& entry : assemblies) cancelAndDelete(entry.second.expiry);
        cancelAndDelete(retry);
        cancelAndDelete(radioEnd);
    }
    void finish() override {
        recordScalar("friendPolls", pollsSent);
        recordScalar("friendResponses", friendResponses);
        recordScalar("friendRetransmissions", friendRetransmissions);
        recordScalar("friendAcknowledged", friendAcknowledged);
        recordScalar("friendQueued", friendQueue.size());
        recordScalar("segmentRetries", segmentRetransmissions);
        recordScalar("segmentConfirmations", confirmed);
        recordScalar("incompleteExpired", expired);
        recordScalar("delivered", delivered);
        recordScalar("relayed", relayed);
        recordScalar("duplicates", duplicates);
        recordScalar("advertisements", transmissions);
        recordScalar("invalidAdvertisements", invalid);
        recordScalar("radioBusy", radioBusy);
    }
};
Define_Module(BleMeshFlood);
}
