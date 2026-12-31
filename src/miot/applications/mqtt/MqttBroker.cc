// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttBroker.h"
#include <algorithm>

#include "miot/applications/mqtt/MqttProtocol.h"
#include "miot/applications/mqtt/MqttProperties.h"
#include "miot/applications/mqtt/MqttTopicFilter.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/networklayer/common/L3AddressResolver.h"

namespace inet::mqtt {
Define_Module(MqttBroker);

MqttBroker::~MqttBroker()
{
    cancelAndDelete(timeoutTimer);
    socketMap.deleteSockets();
}
void MqttBroker::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        if (par("serverKeepAlive").intValue() < -1 || par("serverKeepAlive").intValue() > 65535)
            throw cRuntimeError("Invalid MQTT Server Keep Alive");
        if (par("maximumSubscriptionQos").intValue() < 0 || par("maximumSubscriptionQos").intValue() > 2)
            throw cRuntimeError("Invalid MQTT maximum subscription QoS");
        timeoutTimer = new cMessage("connectionDeadlines");
        listener.setCallback(this); listener.setOutputGate(gate("socketOut"));
        if (par("localPort").intValue() < 1 || par("localPort").intValue() > 65535 || par("connectTimeout").doubleValue() <= 0 ||
                par("stopOperationTimeout").doubleValue() <= 0)
            throw cRuntimeError("Invalid MQTT broker port or timeout");
    }
}
void MqttBroker::handleStartOperation(LifecycleOperation *)
{
    listener.renewSocket();
    const char *address = par("localAddress");
    listener.bind(*address ? L3AddressResolver().resolve(address) : L3Address(), par("localPort"));
    listener.listen();
    expireSessions();
    scheduleTimeout();
}
void MqttBroker::socketAvailable(TcpSocket *socket, TcpAvailableInfo *info)
{
    auto accepted = new TcpSocket(info);
    accepted->setOutputGate(gate("socketOut")); accepted->setCallback(this);
    socketMap.addSocket(accepted);
    auto& connection = connections[accepted->getSocketId()];
    connection.deadline = simTime() + par("connectTimeout");
    socket->accept(info->getNewSocketId());
    scheduleTimeout();
}
void MqttBroker::sendControl(TcpSocket *socket, const Ptr<MqttPacket>& packet)
{
    auto& connection = connections.at(socket->getSocketId());
    packet->setProtocolLevel(connection.level);
    MqttPacketSerializer::setLength(packet);
    if (packet->getChunkLength() > B(connection.maximumSize))
        throw cRuntimeError("Control packet exceeds negotiated Maximum Packet Size");
    auto message = new Packet("mqtt", packet);
    message->addTag<PacketProtocolTag>()->setProtocol(&mqttProtocol);
    emit(registerSignal("packetSentToLower"), message);
    if (connection.level == 5) {
        EV_INFO << "MQTT send client=" << connection.clientIdentifier << " type=" << packet->getType()
                << " id=" << packet->getPacketIdentifier() << " bytes=" << message->getByteLength()
                << " reason=" << packet->getReturnCode() << " payload=" << packet->getPayloadArraySize() << " alias=" << number(*packet, TOPIC_ALIAS)
                << " retained=" << packet->getRetain() << " expirySeconds="
                << (property(*packet, MESSAGE_EXPIRY) ? int64_t(number(*packet, MESSAGE_EXPIRY)) : -1) << " wait="
                << (packet->getReceivedAt() < SIMTIME_ZERO ? SIMTIME_ZERO : simTime() - packet->getReceivedAt()) << endl;
    }
    socket->send(message);
}
void MqttBroker::receiveControl(TcpSocket *socket, const Ptr<MqttPacket>& packet)
{
    auto& connection = connections.at(socket->getSocketId());
    if (connection.phase == MqttConnection::WAITING) {
        if (connection.pendingConnect) {
            if (packet->getType() != AUTH || packet->getReturnCode() != 0x18 || !sameMethod(*packet, "MIoT-Echo") ||
                    binaryProperty(*packet, AUTH_DATA) != std::vector<uint8_t>{0, 0xff})
                throw cRuntimeError("Expected MQTT AUTH response");
            auto connect = connection.pendingConnect;
            connection.pendingConnect = nullptr;
            connection.authenticated = true;
            receiveControl(socket, connect);
            return;
        }
        if (packet->getType() != CONNECT || std::string(packet->getProtocolName()) != "MQTT")
            throw cRuntimeError("Expected MQTT CONNECT");
        // A level-4-only endpoint rejects an unknown level with its legacy CONNACK.
        bool v5 = packet->getProtocolLevel() == 5 && par("acceptLevel5").boolValue();
        connection.level = v5 ? 5 : 4;
        if (v5) connection.negotiate(*packet);
        int refusal = !v5 && packet->getProtocolLevel() != 4 ? 1 : 0;
        // CONNECT itself determines the protocol level on this TCP stream.
        if (v5 && packet->getChunkLength() > B(par("maximumPacketSize").intValue())) refusal = 0x95;
        expireSessions();
        std::string id = packet->getClientIdentifier();
        bool assign = v5 && id.empty();
        if (assign) {
            do { id = "miot" + std::to_string(++nextClientId); } while (sessions.count(id));
        }
        if (!refusal && (id.empty() || id.size() > 23 || id.find_first_not_of("0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ") != std::string::npos)) refusal = v5 ? 0x85 : 2;
        std::string password;
        for (size_t i = 0; i < packet->getPasswordArraySize(); i++) password.push_back(packet->getPassword(i));
        if (!refusal && *par("userName").stringValue() &&
                (!packet->getUserNamePresent() || !packet->getPasswordPresent() ||
                std::string(packet->getUserName()) != par("userName").stdstringValue() || password != par("password").stdstringValue())) refusal = v5 ? 0x86 : 4;
        if (!refusal && v5 && *par("serverReference").stringValue()) refusal = 0x9d;
        if (!refusal && v5 && !sameMethod(*packet, par("authenticationMethod").stdstringValue())) refusal = 0x8c;
        if (!refusal && v5 && property(*packet, AUTH_METHOD) && !connection.authenticated) {
            if (sameMethod(*packet, "MIoT-Echo")) {
                // Model one round trip with fixed binary data. No credential verification.
                auto challenge = makeShared<MqttPacket>();
                challenge->setType(AUTH);
                challenge->setReturnCode(0x18);
                addText(*challenge, AUTH_METHOD, "MIoT-Echo");
                addBinary(*challenge, AUTH_DATA, {0, 0xff});
                connection.pendingConnect = packet;
                sendControl(socket, challenge);
                return;
            }
            refusal = 0x8c;
        }
        if (!refusal && !packet->getCleanSession() && sessions.count(id) && sessions.at(id).level != connection.level)
            refusal = v5 ? 0x85 : 2;
        if (!refusal && !v5 && !par("silentRefusalClient311").stdstringValue().empty() &&
                id == par("silentRefusalClient311").stdstringValue()) {
            closeConnection(socket);
            return;
        }
        auto response = makeShared<MqttPacket>(); response->setType(CONNACK); response->setReturnCode(refusal);
        if (refusal == 0x9d) addText(*response, SERVER_REFERENCE, par("serverReference"));
        if (refusal) { sendControl(socket, response); closeConnection(socket); return; }
        if (packet->getWill() && !MqttTopicFilter::isValidTopic(packet->getWillTopic())) throw cRuntimeError("Invalid MQTT Will topic");
        connection.keepAlive = packet->getKeepAlive();
        if (v5) {
            if (assign) addText(*response, ASSIGNED_ID, id.c_str());
            if (connection.authenticated) addText(*response, AUTH_METHOD, "MIoT-Echo");
            if (number(*packet, REQUEST_RESPONSE_INFO) && *par("responseInformation").stringValue())
                addText(*response, RESPONSE_INFO, par("responseInformation"));
            MqttConnection::advertise(*response, *this);
            connection.sessionExpiry = number(*packet, SESSION_EXPIRY);
            connection.willDelay = number(*packet, WILL_DELAY, 0, true);
            int keep = par("serverKeepAlive");
            if (keep >= 0) {
                connection.keepAlive = keep;
                addProperty(*response, SERVER_KEEP_ALIVE, keep);
            }
            // The Session Present bit cannot change the size. Check before
            // replacing a live client or erasing an existing subscription.
            response->setProtocolLevel(5);
            if (MqttPacketSerializer::encode(*response).size() > connection.maximumSize) {
                closeConnection(socket);
                return;
            }
        }
        // MQTT-3.1.4-3. Notify the old level 5 client before replacement.
        for (auto& [socketId, old] : connections) {
            if (socketId == socket->getSocketId() || old.phase != MqttConnection::ACTIVE || old.clientIdentifier != id)
                continue;
            auto peer = check_and_cast<TcpSocket *>(socketMap.getSocketById(socketId));
            if (old.level == 5 && old.maximumSize >= 3) {
                auto notice = makeShared<MqttPacket>();
                notice->setType(DISCONNECT);
                notice->setReturnCode(0x8e);
                sendControl(peer, notice);
            }
            closeConnection(peer);
        }
        bool present = sessions.find(id) != sessions.end() && !packet->getCleanSession();
        if (!present) {
            if (sessions.count(id)) {
                auto old = std::move(sessions.at(id));
                sessions.erase(id);
                if (old.pendingWill) route(old.pendingWill);
                reassignShared(old);
            }
            sessions[id] = MqttSession();
        }
        auto& current = sessions.at(id);
        current.level = connection.level;
        current.pendingWill = nullptr;
        current.willAt = current.expiresAt = SIMTIME_MAX;
        response->setSessionPresent(present);
        connection.clientIdentifier = id; connection.cleanSession = packet->getCleanSession();
        if (v5) {
            EV_INFO << "MQTT 5 client " << id << " session present=" << present << endl;
        }
        if (connection.keepAlive) connection.deadline = simTime() + SimTime(connection.keepAlive * 1.5);
        if (packet->getWill()) {
            auto will = makeShared<MqttPacket>(); will->setType(PUBLISH); will->setTopic(packet->getWillTopic());
            will->setQos(packet->getWillQos()); will->setRetain(packet->getWillRetain());
            will->setPayloadArraySize(packet->getWillPayloadArraySize());
            for (size_t i = 0; i < packet->getWillPayloadArraySize(); i++) will->setPayload(i, packet->getWillPayload(i));
            will->setPublisherId(id.c_str());
            will->setProtocolLevel(connection.level);
            for (size_t i = 0; i < packet->getPropertiesArraySize(); ++i) {
                auto field = packet->getProperties(i);
                if (field.getWill() && field.getId() != WILL_DELAY) {
                    field.setWill(false);
                    will->appendProperties(field);
                }
            }
            connection.will = will;
        }
        connection.phase = MqttConnection::ACTIVE;
        sendControl(socket, response);
        for (auto& outgoing : current.drain(connection, present)) sendControl(socket, outgoing);
        emit(registerSignal("connectionChanged"), 1L);
        scheduleTimeout(); return;
    }
    auto& session = sessions.at(connection.clientIdentifier);
    bool v5 = connection.level == 5;
    if (packet->getType() == SUBSCRIBE || packet->getType() == UNSUBSCRIBE) {
        auto response = makeShared<MqttPacket>();
        response->setType(packet->getType() == SUBSCRIBE ? SUBACK : UNSUBACK);
        response->setPacketIdentifier(packet->getPacketIdentifier());
        bool subscribe = packet->getType() == SUBSCRIBE;
        if (subscribe || v5) response->setResultsArraySize(packet->getFiltersArraySize());
        for (size_t i = 0; i < packet->getFiltersArraySize(); i++) {
            std::string filter = packet->getFilters(i);
            if (!MqttTopicFilter::isValidFilter(filter)) throw cRuntimeError("Invalid MQTT filter");
            bool shared = v5 && filter.rfind("$share/", 0) == 0;
            if (shared) {
                auto sep = filter.find('/', 7);
                if (sep == std::string::npos || sep == 7 || !MqttTopicFilter::isValidFilter(filter.substr(sep + 1)) ||
                        filter.substr(7, sep - 7).find_first_of("+#") != std::string::npos ||
                        (subscribe && (packet->getResults(i) & 4)))
                    throw cRuntimeError("Invalid shared subscription");
            }
            if (!subscribe) {
                bool removed = session.subscriptions.erase(filter);
                session.subscriptionIds.erase(filter);
                if (v5) response->setResults(i, removed ? 0 : 17);
                continue;
            }
            bool existed = session.subscriptions.count(filter);
            int options = packet->getResults(i);
            int granted = options & 3;
            if (v5) {
                if (filter == par("deniedFilter").stdstringValue()) {
                    response->setResults(i, 0x87);
                    continue;
                }
                granted = std::min(granted, int(par("maximumSubscriptionQos").intValue()));
                options = (options & ~3) | granted;
                EV_INFO << "MQTT subscribe client=" << connection.clientIdentifier << " filter=" << filter << " grant=" << granted << endl;
            }
            session.subscriptions[filter] = options;
            auto subId = number(*packet, SUBSCRIPTION_ID);
            session.subscriptionIds[filter] = subId;
            response->setResults(i, granted);
            int handling = options >> 4;
            if (shared || handling == 2 || (handling == 1 && existed)) continue;
            auto wildcard = filter.find_first_of("+#");
            auto prefix = filter.substr(0, wildcard);
            // A trailing /# also matches the parent without its final slash.
            if (wildcard != std::string::npos && filter[wildcard] == '#' && !prefix.empty()) prefix.pop_back();
            for (auto it = retained.lower_bound(prefix); it != retained.end(); ++it) {
                auto& entry = *it;
                if (wildcard == std::string::npos ? entry.first != filter : entry.first.compare(0, prefix.size(), prefix) != 0) break;
                if (!MqttTopicFilter::matches(filter, entry.first)) continue;
                if ((options & 4) && entry.second->getPublisherId() == connection.clientIdentifier) continue;
                auto copy = staticPtrCast<MqttPacket>(entry.second->dupShared());
                copy->setQos(std::min(copy->getQos(), granted));
                copy->setRetain(true);
                if (subId) addProperty(*copy, SUBSCRIPTION_ID, subId);
                session.enqueue(copy);
            }
        }
        sendControl(socket, response);
        for (auto& outgoing : session.drain(connection)) sendControl(socket, outgoing);
    }
    else if (packet->getType() == PUBLISH) {
        if (!MqttTopicFilter::isValidTopic(packet->getTopic())) throw cRuntimeError("Invalid MQTT topic");
        if (property(*packet, SUBSCRIPTION_ID)) throw cRuntimeError("Client sent a Subscription Identifier on PUBLISH");
        if (!v5 && !transientFailureInjected311 && !par("transientFailureTopic311").stdstringValue().empty() &&
                packet->getTopic() == par("transientFailureTopic311").stdstringValue()) {
            transientFailureInjected311 = true;
            closeConnection(socket);
            return;
        }
        if (!v5 && !par("deniedPublishTopic311").stdstringValue().empty() &&
                packet->getTopic() == par("deniedPublishTopic311").stdstringValue()) {
            closeConnection(socket);
            return;
        }
        auto publication = staticPtrCast<MqttPacket>(packet->dupShared());
        publication->setPublisherId(connection.clientIdentifier.c_str());
        if (session.acceptPublication(packet)) route(publication);
        if (packet->getQos()) {
            auto ack = makeShared<MqttPacket>(); ack->setType(packet->getQos() == 1 ? PUBACK : PUBREC); ack->setPacketIdentifier(packet->getPacketIdentifier()); sendControl(socket, ack);
        }
    }
    else if (packet->getType() == PUBACK || packet->getType() == PUBREC || packet->getType() == PUBCOMP) {
        bool outstanding = session.outgoing.count(packet->getPacketIdentifier());
        if (auto reply = session.acknowledge(packet)) sendControl(socket, reply);
        if (outstanding && (packet->getType() != PUBREC || packet->getReturnCode() >= 128))
            connection.sendQuota = std::min(connection.initialQuota, connection.sendQuota + 1);
        for (auto& outgoing : session.drain(connection)) sendControl(socket, outgoing);
    }
    else if (packet->getType() == PUBREL) {
        connection.receivedQos2.erase(packet->getPacketIdentifier());
        bool known = session.incomingQos2.erase(packet->getPacketIdentifier());
        auto ack = makeShared<MqttPacket>();
        ack->setType(PUBCOMP);
        ack->setPacketIdentifier(packet->getPacketIdentifier());
        if (!known && connection.level == 5) ack->setReturnCode(0x92);
        sendControl(socket, ack);
    }
    else if (packet->getType() == PINGREQ) {
        auto response = makeShared<MqttPacket>(); response->setType(PINGRESP); sendControl(socket, response);
    }
    else if (packet->getType() == DISCONNECT) {
        auto expiry = number(*packet, SESSION_EXPIRY, connection.sessionExpiry);
        if (!connection.sessionExpiry && expiry) throw cRuntimeError("Cannot extend zero Session Expiry");
        connection.sessionExpiry = expiry;
        if (property(*packet, SERVER_REFERENCE)) throw cRuntimeError("Client supplied Server Reference");
        if (packet->getReturnCode() != 4) connection.will = nullptr;
        closeConnection(socket);
    }
    else throw cRuntimeError("Unexpected MQTT packet in active broker connection");
}

// Each level can match a literal or '+', and '#' consumes the remaining levels.
// Prune absent prefixes before descending, including after consecutive '+'s.
template<typename Visitor>
static void visitCandidates(const MqttSession& session, const std::string& topic, bool indexableTopic, Visitor visit)
{
    const auto& table = session.subscriptions;
    if (table.size() >= 32 && indexableTopic) {
        using Iter = decltype(MqttSession::subscriptions)::const_iterator;
        std::vector<Iter> hits;
        // Dense wildcard trees and many share groups can cost more to search
        // than to scan. Fall back before visiting any partial results.
        constexpr size_t maxBranches = 64;
        const size_t limit = std::min<size_t>(128, table.size() / 4);
        size_t branches = 0;
        auto exact = [&](const std::string& key) {
            auto it = table.find(key);
            if (it != table.end()) hits.push_back(it);
        };
        auto search = [&](auto&& self, const std::string& prefix, size_t pos) -> bool {
            if (++branches > maxBranches || hits.size() >= limit) return false;
            exact(prefix + "#");
            auto end = topic.find('/', pos);
            auto follow = [&](std::string key) {
                if (end == std::string::npos) {
                    exact(key);
                    exact(key + "/#"); // A trailing '/#' also matches the parent.
                    return true;
                }
                key += '/';
                auto it = table.lower_bound(key);
                if (it == table.end() || it->first.compare(0, key.size(), key) != 0) return true;
                return self(self, key, end + 1);
            };
            return follow(prefix + topic.substr(pos, end - pos)) && follow(prefix + "+");
        };
        bool complete = search(search, "", 0);
        if (complete && session.level == 5) {
            auto it = table.lower_bound("$share/");
            while (it != table.end() && it->first.compare(0, 7, "$share/") == 0) {
                auto slash = it->first.find('/', 7);
                if (slash == std::string::npos || slash > 512) { complete = false; break; }
                auto group = it->first.substr(0, slash + 1);
                if (!search(search, group, 0)) { complete = false; break; }
                // The byte after '/' gives the exclusive end of the group's range.
                ++group.back();
                it = table.lower_bound(group);
            }
        }
        if (complete && hits.size() < limit) {
            // Overlapping subscriptions contribute identifiers in table order.
            std::sort(hits.begin(), hits.end(), [](auto a, auto b) { return a->first < b->first; });
            // A topic starting with $share/ could have been found by both searches.
            hits.erase(std::unique(hits.begin(), hits.end()), hits.end());
            for (auto it : hits) visit(*it);
            return;
        }
    }
    for (auto& entry : table) visit(entry);
}

void MqttBroker::route(const Ptr<const MqttPacket>& packet)
{
    auto publication = staticPtrCast<MqttPacket>(packet->dupShared());
    publication->setReceivedAt(simTime());
    if (property(*packet, MESSAGE_EXPIRY))
        publication->setExpiresAt(deadlineAfter(number(*packet, MESSAGE_EXPIRY)));
    if (publication->getProtocolLevel() == 5)
        EV_INFO << "MQTT ingress publisher=" << publication->getPublisherId() << " topic=" << publication->getTopic()
                << " bytes=" << publication->getPayloadArraySize() << " expires=" << publication->getExpiresAt() << endl;
    const std::string topic = packet->getTopic();
    if (packet->getRetain()) {
        auto old = retained.find(topic);
        if (old != retained.end() && old->second->getExpiresAt() >= SIMTIME_ZERO)
            retainedExpiry.erase({old->second->getExpiresAt(), topic});
        if (!packet->getPayloadArraySize()) {
            if (old != retained.end()) retained.erase(old);
        }
        else {
            retained[topic] = publication;
            if (publication->getExpiresAt() >= SIMTIME_ZERO)
                retainedExpiry.emplace(publication->getExpiresAt(), topic);
        }
    }
    std::map<std::string, TcpSocket *> active;
    for (auto& [key, conn] : connections)
        if (conn.phase == MqttConnection::ACTIVE)
            active[conn.clientIdentifier] = check_and_cast<TcpSocket *>(socketMap.getSocketById(key));

    auto deliver = [&](const std::string& id, int options, const std::vector<uint32_t>& ids, const std::string& share = "") {
        int qos = std::min(options & 3, packet->getQos());
        if (!active.count(id) && !qos) return;
        auto copy = staticPtrCast<MqttPacket>(publication->dupShared());
        copy->setRetain((options & 8) && packet->getRetain());
        copy->setSharedFilter(share.c_str());
        copy->setDuplicate(false);
        copy->setQos(qos);
        copy->setPacketIdentifier(0);
        for (auto sid : ids) if (sid) addProperty(*copy, SUBSCRIPTION_ID, sid);
        auto& session = sessions.at(id);
        session.enqueue(copy);
        if (active.count(id)) {
            auto socket = active.at(id);
            for (auto& outgoing : session.drain(connections.at(socket->getSocketId()))) sendControl(socket, outgoing);
        }
    };
    std::map<std::string, std::vector<std::string>> workers;
    // Many levels would require many tree lookups even for a selective table.
    const bool indexableTopic = topic.size() <= 512 && std::count(topic.begin(), topic.end(), '/') <= 16;
    for (auto& sessionEntry : sessions) {
        const auto& id = sessionEntry.first;
        auto& session = sessionEntry.second;
        int best = -1;
        std::vector<uint32_t> ids;
        visitCandidates(session, topic, indexableTopic, [&](const auto& entry) {
            const auto& [filter, options] = entry;
            if (session.level == 5 && filter.rfind("$share/", 0) == 0) {
                if (MqttTopicFilter::matches(filter.substr(filter.find('/', 7) + 1), topic))
                    workers[filter].push_back(id);
            }
            else if (MqttTopicFilter::matches(filter, topic) && (!(options & 4) || id != packet->getPublisherId())) {
                if (best < 0 || (options & 3) > (best & 3)) best = options;
                ids.push_back(session.subscriptionIds.at(filter));
            }
        });
        if (best >= 0) deliver(id, best, ids);
    }
    for (auto& [filter, candidates] : workers) {
        auto& cursor = nextWorker[filter];
        for (size_t i = 0; i < candidates.size(); ++i) {
            const auto& id = candidates[cursor++ % candidates.size()];
            if (!active.count(id) && i + 1 < candidates.size()) continue;
            auto& session = sessions.at(id);
            deliver(id, session.subscriptions.at(filter), {session.subscriptionIds.at(filter)}, filter);
            break;
        }
    }
}

void MqttBroker::reassignShared(const MqttSession& expired)
{
    // Section 4.8.2. Only a QoS 1 exchange can move after delivery starts.
    // Wait until session loss, then select another connected member of this share.
    auto retry = [&](const Ptr<const MqttPacket>& packet) {
        std::string filter = packet->getSharedFilter();
        if (filter.empty() || (packet->getExpiresAt() >= SIMTIME_ZERO && packet->getExpiresAt() <= simTime())) return;
        for (auto& [key, connection] : connections) {
            if (connection.phase != MqttConnection::ACTIVE || connection.level != 5) continue;
            auto& target = sessions.at(connection.clientIdentifier);
            if (!target.subscriptions.count(filter)) continue;
            auto next = staticPtrCast<MqttPacket>(packet->dupShared());
            next->setPacketIdentifier(0);
            next->setDuplicate(false);
            next->setQos(std::min(packet->getQos(), target.subscriptions.at(filter) & 3));
            for (size_t i = next->getPropertiesArraySize(); i > 0; --i)
                if (next->getProperties(i - 1).getId() == SUBSCRIPTION_ID) next->eraseProperties(i - 1);
            auto sid = target.subscriptionIds.at(filter);
            if (sid) addProperty(*next, SUBSCRIPTION_ID, sid);
            target.enqueue(next);
            auto socket = check_and_cast<TcpSocket *>(socketMap.getSocketById(key));
            for (auto& wire : target.drain(connection)) sendControl(socket, wire);
            return;
        }
    };
    for (auto id : expired.outgoingOrder) {
        const auto& packet = expired.outgoing.at(id);
        if (packet->getType() == PUBLISH && packet->getQos() == 1) retry(packet);
    }
    for (auto& packet : expired.pendingPublications) retry(packet);
}

void MqttBroker::expireSessions()
{
    std::vector<Ptr<const MqttPacket>> wills;
    for (auto it = sessions.begin(); it != sessions.end();) {
        auto& state = it->second;
        auto& pending = state.pendingPublications;
        for (auto item = pending.begin(); item != pending.end();) {
            auto expiry = (*item)->getExpiresAt();
            if (expiry >= SIMTIME_ZERO && expiry <= simTime()) {
                EV_INFO << "MQTT expired client=" << it->first << " bytes=" << (*item)->getPayloadArraySize() << endl;
                item = pending.erase(item);
            }
            else ++item;
        }
        if (state.pendingWill && state.willAt <= simTime()) {
            wills.push_back(state.pendingWill);
            state.pendingWill = nullptr;
            state.willAt = SIMTIME_MAX;
        }
        if (state.expiresAt <= simTime()) {
            reassignShared(state);
            it = sessions.erase(it);
        }
        else ++it;
    }
    for (auto& will : wills) route(will);
    while (!retainedExpiry.empty() && retainedExpiry.begin()->first <= simTime()) {
        retained.erase(retainedExpiry.begin()->second);
        retainedExpiry.erase(retainedExpiry.begin());
    }
}
void MqttBroker::closeConnection(TcpSocket *socket)
{
    auto found = connections.find(socket->getSocketId());
    if (found == connections.end() || found->second.phase == MqttConnection::CLOSING) return;
    auto& connection = found->second;
    bool active = connection.phase == MqttConnection::ACTIVE;
    connection.phase = MqttConnection::CLOSING;
    auto will = connection.will; connection.will = nullptr;
    if (active && connection.level == 5) {
        auto& session = sessions.at(connection.clientIdentifier);
        EV_INFO << "MQTT close client=" << connection.clientIdentifier << " expiry=" << connection.sessionExpiry << endl;
        session.expiresAt = connection.sessionExpiry == UINT32_MAX ? SIMTIME_MAX : deadlineAfter(connection.sessionExpiry);
        session.pendingWill = will;
        if (will) session.willAt = std::min(session.expiresAt, deadlineAfter(connection.willDelay));
        expireSessions();
    }
    else {
        if (connection.cleanSession) sessions.erase(connection.clientIdentifier);
        if (will) route(will);
    }
    socket->getReadBuffer()->clear();
    if (socket->getState() == TcpSocket::CONNECTED || socket->getState() == TcpSocket::PEER_CLOSED) socket->close();
    else if (socket->isOpen()) socket->abort();
    emit(registerSignal("connectionChanged"), 0L);
    scheduleTimeout();
}
void MqttBroker::socketDataArrived(TcpSocket *socket, Packet *message, bool)
{
    auto& connection = connections.at(socket->getSocketId());
    if (connection.phase == MqttConnection::CLOSING) { delete message; return; }
    socket->getReadBuffer()->push(message->peekData()); delete message;
    try {
        while (auto packet = MqttConnection::extract(*socket->getReadBuffer(), connection.level, par("maximumPacketSize").intValue())) {
            if (connection.phase == MqttConnection::ACTIVE && connection.keepAlive)
                connection.deadline = simTime() + SimTime(connection.keepAlive * 1.5);
            Packet observation("mqttReceived", packet); emit(registerSignal("packetReceivedFromLower"), &observation);
            auto decoded = staticPtrCast<MqttPacket>(packet->dupShared());
            if (connection.level == 5 && decoded->getType() == PUBLISH) {
                connection.resolveAlias(*decoded, par("topicAliasMaximum"));
                connection.countReceived(*decoded, par("receiveMaximum"));
            }
            receiveControl(socket, decoded);
            if (connection.phase == MqttConnection::CLOSING) break;
        }
        scheduleTimeout();
    }
    catch (MqttProtocolError& error) {
        EV_WARN << error.what() << endl;
        if (connection.phase == MqttConnection::ACTIVE && connection.maximumSize >= 3) {
            auto notice = makeShared<MqttPacket>();
            notice->setType(DISCONNECT);
            notice->setReturnCode(error.reason);
            sendControl(socket, notice);
        }
        closeConnection(socket);
    }
    catch (cRuntimeError& error) { EV_WARN << error.what() << endl; closeConnection(socket); }
}
void MqttBroker::scheduleTimeout()
{
    cancelEvent(timeoutTimer);
    simtime_t next = SimTime::getMaxTime();
    for (auto& pair : connections)
        if (pair.second.phase == MqttConnection::WAITING || (pair.second.phase == MqttConnection::ACTIVE && pair.second.keepAlive))
            next = std::min(next, pair.second.deadline);
    for (auto& [id, state] : sessions) {
        next = std::min({next, state.expiresAt, state.willAt});
        for (auto& pending : state.pendingPublications)
            if (pending->getExpiresAt() >= SIMTIME_ZERO) next = std::min(next, pending->getExpiresAt());
    }
    if (!retainedExpiry.empty()) next = std::min(next, retainedExpiry.begin()->first);
    if (next != SimTime::getMaxTime()) scheduleAt(std::max(simTime(), next), timeoutTimer);
}
void MqttBroker::handleMessageWhenUp(cMessage *message)
{
    if (message == timeoutTimer) {
        expireSessions();
        for (auto& pair : connections)
            if ((pair.second.phase == MqttConnection::WAITING || (pair.second.phase == MqttConnection::ACTIVE && pair.second.keepAlive)) && pair.second.deadline <= simTime())
                closeConnection(check_and_cast<TcpSocket *>(socketMap.getSocketById(pair.first)));
        scheduleTimeout();
    }
    else {
        if (auto socket = check_and_cast_nullable<TcpSocket *>(socketMap.findSocketFor(message))) socket->processMessage(message);
        else if (listener.belongsToSocket(message)) listener.processMessage(message);
        else delete message;
        // Delete terminal sockets only after processMessage has returned from callbacks.
        reapClosed(); checkStopComplete();
    }
}
void MqttBroker::handleStopOperation(LifecycleOperation *)
{
    delayActiveOperationFinish(par("stopOperationTimeout"));
    // Level 4 publishes immediately. A level 5 Will belongs to the session
    // and may be cancelled by a reconnect after this orderly restart.
    for (auto& pair : connections) {
        if (pair.second.level == 5) continue;
        auto will = pair.second.will; pair.second.will = nullptr;
        if (will) route(will);
    }
    for (auto& pair : connections) closeConnection(check_and_cast<TcpSocket *>(socketMap.getSocketById(pair.first)));
    listener.close(); cancelEvent(timeoutTimer);
    checkStopComplete();
}
void MqttBroker::handleCrashOperation(LifecycleOperation *)
{
    cancelEvent(timeoutTimer);
    for (auto& pair : socketMap.getMap()) pair.second->destroy();
    listener.destroy();
    socketMap.deleteSockets();
    connections.clear();
    sessions.clear();
    retained.clear();
    retainedExpiry.clear();
    nextWorker.clear();
}
void MqttBroker::reapClosed()
{
    std::vector<TcpSocket *> closed;
    for (auto& entry : socketMap.getMap()) {
        auto socket = check_and_cast<TcpSocket *>(entry.second);
        if (socket->getState() == TcpSocket::CLOSED || socket->getState() == TcpSocket::SOCKERROR) closed.push_back(socket);
    }
    for (auto socket : closed) {
        connections.erase(socket->getSocketId()); socketMap.removeSocket(socket); delete socket;
    }
}
void MqttBroker::checkStopComplete()
{
    if (operationalState == State::STOPPING_OPERATION && socketMap.size() == 0 && !listener.isOpen()) finishActiveOperation();
}
void MqttBroker::handleActiveOperationTimeout(cMessage *)
{
    for (auto& entry : socketMap.getMap()) entry.second->destroy();
    listener.destroy(); socketMap.deleteSockets(); connections.clear();
    finishActiveOperation();
}
void MqttBroker::handleMessageWhenDown(cMessage *message)
{
    if (!message->isSelfMessage()) delete message;
    else ApplicationBase::handleMessageWhenDown(message);
}
void MqttBroker::socketPeerClosed(TcpSocket *socket) { closeConnection(socket); }
void MqttBroker::socketClosed(TcpSocket *socket) { closeConnection(socket); }
void MqttBroker::socketFailure(TcpSocket *socket, int) { closeConnection(socket); }
} // namespace inet::mqtt
