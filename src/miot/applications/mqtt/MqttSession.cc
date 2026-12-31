// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttSession.h"
#include "miot/applications/mqtt/MqttConnection.h"
namespace inet::mqtt {
int MqttSession::allocateIdentifier()
{
    // Section 2.3.1: do not reuse a sender identifier before its terminal ACK.
    if (allocatedIdentifiers.size() == 65535) return 0;
    for (int i = 0; i < 65535; i++) {
        int identifier = nextIdentifier;
        nextIdentifier = nextIdentifier == 65535 ? 1 : nextIdentifier + 1;
        if (allocatedIdentifiers.insert(identifier).second) return identifier;
    }
    return 0;
}
void MqttSession::releaseIdentifier(int identifier)
{
    allocatedIdentifiers.erase(identifier);
}
void MqttSession::enqueue(const Ptr<const MqttPacket>& publication)
{
    pendingPublications.push_back(publication);
}
std::vector<Ptr<MqttPacket>> MqttSession::flush()
{
    std::vector<Ptr<MqttPacket>> result;
    while (!pendingPublications.empty()) {
        const auto& pending = pendingPublications.front();
        int identifier = pending->getQos() ? allocateIdentifier() : 0;
        if (pending->getQos() && !identifier) break;
        auto packet = staticPtrCast<MqttPacket>(pending->dupShared());
        pendingPublications.pop_front();
        packet->setPacketIdentifier(identifier); packet->setDuplicate(false);
        if (identifier) { outgoing[identifier] = packet; outgoingOrder.push_back(identifier); }
        result.push_back(packet);
    }
    return result;
}
std::vector<Ptr<MqttPacket>> MqttSession::retry() const
{
    std::vector<Ptr<MqttPacket>> result;
    for (int identifier : outgoingOrder) {
        auto packet = staticPtrCast<MqttPacket>(outgoing.at(identifier)->dupShared());
        packet->setDuplicate(packet->getType() == PUBLISH);
        result.push_back(packet);
    }
    return result;
}
std::vector<Ptr<MqttPacket>> MqttSession::drain(MqttConnection& connection, bool resume)
{
    std::vector<Ptr<MqttPacket>> result;
    auto& replay = connection.replay;
    if (resume) replay = outgoingOrder;
    // On resume visit every exchange once, even past the quota, because PUBREL
    // needs no credit. Only blocked PUBLISH packets remain for later drains.
    size_t remaining = replay.size();
    while (remaining && (resume || connection.sendQuota)) {
        --remaining;
        int id = replay.front();
        replay.pop_front();
        auto found = outgoing.find(id);
        if (found == outgoing.end()) continue; // acknowledged before replay
        if (found->second->getType() == PUBREL) {
            // A later PUBREC already returned its PUBREL from acknowledge().
            if (resume) result.push_back(staticPtrCast<MqttPacket>(found->second->dupShared()));
            continue;
        }
        if (!connection.sendQuota) {
            replay.push_back(id);
            continue;
        }
        auto packet = staticPtrCast<MqttPacket>(found->second->dupShared());
        packet->setDuplicate(true);
        if (!connection.prepare(*packet)) {
            releaseIdentifier(id);
            outgoing.erase(found);
            outgoingOrder.erase(std::find(outgoingOrder.begin(), outgoingOrder.end(), id));
            continue;
        }
        --connection.sendQuota;
        result.push_back(packet);
    }
    while (!pendingPublications.empty()) {
        const auto& pending = pendingPublications.front();
        if (pending->getExpiresAt() >= SIMTIME_ZERO && pending->getExpiresAt() <= simTime()) {
            pendingPublications.pop_front();
            continue;
        }
        if (pending->getQos() && !connection.sendQuota) {
            EV_INFO << "MQTT send quota exhausted, pending=" << pendingPublications.size() << endl;
            break;
        }
        int id = pending->getQos() ? allocateIdentifier() : 0;
        if (pending->getQos() && !id) break;
        auto packet = staticPtrCast<MqttPacket>(pending->dupShared());
        pendingPublications.pop_front();
        packet->setPacketIdentifier(id);
        packet->setDuplicate(false);
        auto wire = staticPtrCast<MqttPacket>(packet->dupShared());
        if (!connection.prepare(*wire)) {
            if (id) releaseIdentifier(id);
            EV_WARN << "MQTT publication exceeds peer packet limit or capability\n";
            continue;
        }
        if (id) {
            --connection.sendQuota;
            outgoing[id] = packet;
            outgoingOrder.push_back(id);
        }
        result.push_back(wire);
    }
    return result;
}

Ptr<MqttPacket> MqttSession::acknowledge(const Ptr<const MqttPacket>& packet)
{
    auto found = outgoing.find(packet->getPacketIdentifier());
    if (found == outgoing.end()) return nullptr;
    if (packet->getType() == PUBREC && packet->getReturnCode() < 128 && (found->second->getQos() == 2 || found->second->getType() == PUBREL)) {
        // Section 4.3.3: after PUBREC retain PUBREL, never resend the old PUBLISH.
        auto release = makeShared<MqttPacket>(); release->setType(PUBREL); release->setPacketIdentifier(found->first);
        found->second = release;
        return release;
    }
    if (!((packet->getType() == PUBREC && packet->getReturnCode() >= 128 && found->second->getQos() == 2) ||
            (packet->getType() == PUBACK && found->second->getType() == PUBLISH && found->second->getQos() == 1) ||
            (packet->getType() == PUBCOMP && found->second->getType() == PUBREL)))
        throw cRuntimeError("MQTT acknowledgement does not match the pending exchange");
    int identifier = found->first;
    releaseIdentifier(identifier); outgoing.erase(found);
    outgoingOrder.erase(std::find(outgoingOrder.begin(), outgoingOrder.end(), identifier));
    return nullptr;
}
bool MqttSession::acceptPublication(const Ptr<const MqttPacket>& packet)
{
    // Section 4.3.3 Method B: keep the identifier until PUBREL, hand off only once.
    return packet->getQos() != 2 || incomingQos2.insert(packet->getPacketIdentifier()).second;
}
void MqttSession::clearExchanges()
{
    allocatedIdentifiers.clear(); outgoing.clear(); outgoingOrder.clear(); incomingQos2.clear(); pendingPublications.clear(); nextIdentifier = 1;
}
}
