// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttClient.h"
#include "miot/applications/DeliveredPayload.h"

#include "miot/applications/mqtt/MqttProtocol.h"
#include "miot/applications/mqtt/MqttProperties.h"
#include <charconv>
#include "miot/applications/mqtt/MqttTopicFilter.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/networklayer/common/L3AddressResolver.h"

namespace inet::mqtt {
Define_Module(MqttClient);

namespace {
std::vector<uint8_t> mqttHexPayload(const std::string& text)
{
    if (text.size() % 2) throw cRuntimeError("MQTT hexadecimal payload has an odd number of digits");
    std::vector<uint8_t> bytes;
    auto digit = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        throw cRuntimeError("Invalid MQTT hexadecimal payload");
    };
    for (size_t i = 0; i < text.size(); i += 2) bytes.push_back((digit(text[i]) << 4) | digit(text[i + 1]));
    return bytes;
}
}

MqttClient::~MqttClient()
{
    cancelAndDelete(responseTimer);
    cancelAndDelete(connectTimer);
    cancelAndDelete(timeoutTimer);
    cancelAndDelete(workTimer);
    cancelAndDelete(pingTimer);
    cancelAndDelete(pingResponseTimer);
}

void MqttClient::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        connectTimer = new cMessage("connect"); timeoutTimer = new cMessage("connectionTimeout"); workTimer = new cMessage("work");
        pingTimer = new cMessage("keepAlive"); pingResponseTimer = new cMessage("pingResponse");
        socket.setCallback(this); socket.setOutputGate(gate("socketOut"));
        if (par("connectPort").intValue() < 1 || par("connectPort").intValue() > 65535 ||
                par("startTime").doubleValue() < 0 || par("reconnectInterval").doubleValue() <= 0 ||
                par("connectTimeout").doubleValue() <= 0 || par("pingResponseTimeout").doubleValue() <= 0 ||
                par("stopOperationTimeout").doubleValue() <= 0)
            throw cRuntimeError("Invalid MQTT port or timing parameter");
        if (par("keepAlive").intValue() < 0 || par("keepAlive").intValue() > 65535 ||
                par("willQos").intValue() < 0 || par("willQos").intValue() > 2 ||
                (*par("willTopic").stringValue() && !MqttTopicFilter::isValidTopic(par("willTopic").stdstringValue())))
            throw cRuntimeError("Invalid MQTT keepalive or Will configuration");
        if (par("protocolLevel").intValue() != 4 && par("protocolLevel").intValue() != 5)
            throw cRuntimeError("MQTT protocolLevel must be 4 or 5");
        for (auto name : {"sessionExpiryInterval", "willDelayInterval", "willMessageExpiryInterval", "disconnectSessionExpiryInterval"}) {
            auto value = par(name).intValue();
            bool optional = std::string(name) == "willMessageExpiryInterval" || std::string(name) == "disconnectSessionExpiryInterval";
            if (value < (optional ? -1 : 0) || value > UINT32_MAX)
                throw cRuntimeError("Invalid MQTT %s", name);
        }
        if (par("protocolLevel").intValue() == 5 && !par("sessionExpiryInterval").intValue() &&
                par("disconnectSessionExpiryInterval").intValue() > 0)
            throw cRuntimeError("MQTT DISCONNECT cannot extend a zero Session Expiry Interval");
        if (par("maxRedirects").intValue() < 0) throw cRuntimeError("Negative redirect limit");
        responseTimer = new cMessage("sendResponse");
        readWorkload();
    }
}

void MqttClient::readWorkload()
{
    actions.clear();
    for (auto element : par("workload").xmlValue()->getChildren()) {
        auto attribute = [&](const char *name, const char *fallback = nullptr) -> const char * {
            const char *value = element->getAttribute(name);
            if (!value) value = fallback;
            if (!value) throw cRuntimeError("MQTT workload action lacks '%s'", name);
            return value;
        };
        auto packet = makeShared<MqttPacket>();
        std::string name = element->getTagName();
        std::string qosText = attribute("qos", "0");
        if (qosText.size() != 1 || qosText[0] < '0' || qosText[0] > '2') throw cRuntimeError("Invalid MQTT workload QoS");
        int qos = qosText[0] - '0';
        if (qos < 0 || qos > 2) throw cRuntimeError("MQTT QoS must be 0, 1 or 2");
        if (name == "publish") {
            packet->setType(PUBLISH); packet->setQos(qos); packet->setTopic(attribute("topic"));
            std::string retain = attribute("retain", "false");
            if (retain != "true" && retain != "false") throw cRuntimeError("Invalid MQTT retain boolean");
            packet->setRetain(retain == "true");
            if (!MqttTopicFilter::isValidTopic(packet->getTopic())) throw cRuntimeError("Invalid MQTT workload topic");
            auto bytes = mqttHexPayload(attribute("payload", "")); packet->setPayloadArraySize(bytes.size());
            for (size_t i = 0; i < bytes.size(); i++) packet->setPayload(i, bytes[i]);
        }
        else if (name == "subscribe" || name == "unsubscribe") {
            packet->setType(name == "subscribe" ? SUBSCRIBE : UNSUBSCRIBE);
            packet->setFiltersArraySize(1); packet->setFilters(0, attribute("filter"));
            if (!MqttTopicFilter::isValidFilter(packet->getFilters(0))) throw cRuntimeError("Invalid MQTT workload filter");
            if (packet->getType() == SUBSCRIBE) { packet->setResultsArraySize(1); packet->setResults(0, qos); }
        }
        else throw cRuntimeError("Unknown MQTT workload action '%s'", name.c_str());
        auto numeric = [&](const char *name, uint32_t limit) {
            uint32_t value = 0;
            auto raw = attribute(name);
            auto end = raw + strlen(raw);
            auto parsed = std::from_chars(raw, end, value);
            if (parsed.ec != std::errc() || parsed.ptr != end || value > limit || par("protocolLevel").intValue() != 5)
                throw cRuntimeError("Invalid MQTT 5 workload attribute %s", name);
            return value;
        };
        if (name == "publish") {
            if (element->getAttribute("expiry")) addProperty(*packet, MESSAGE_EXPIRY, numeric("expiry", UINT32_MAX));
            if (auto topic = element->getAttribute("responseTopic")) {
                if (par("protocolLevel").intValue() != 5 || !MqttTopicFilter::isValidTopic(topic))
                    throw cRuntimeError("Invalid Response Topic");
                addText(*packet, RESPONSE_TOPIC, topic);
            }
            if (auto data = element->getAttribute("correlation")) {
                if (par("protocolLevel").intValue() != 5) throw cRuntimeError("Correlation Data requires MQTT 5");
                addBinary(*packet, CORRELATION_DATA, mqttHexPayload(data));
            }
        }
        if (name == "subscribe") {
            int options = qos;
            if (element->getAttribute("noLocal")) options |= numeric("noLocal", 1) << 2;
            if (element->getAttribute("retainAsPublished")) options |= numeric("retainAsPublished", 1) << 3;
            if (element->getAttribute("retainHandling")) options |= numeric("retainHandling", 2) << 4;
            if (element->getAttribute("subscriptionId")) addProperty(*packet, SUBSCRIPTION_ID, numeric("subscriptionId", 268435455));
            packet->setResults(0, options);
        }
        auto children = element->getChildren();
        auto offset = packet->getPropertiesArraySize();
        if (!children.empty()) packet->setPropertiesArraySize(offset + children.size());
        for (auto child : children) {
            if (par("protocolLevel").intValue() != 5 || std::string(child->getTagName()) != "userProperty" ||
                    !child->getAttribute("name") || !child->getAttribute("value"))
                throw cRuntimeError("Invalid User Property");
            auto& field = packet->getPropertiesForUpdate(offset++);
            field.setId(USER_PROPERTY);
            field.setName(child->getAttribute("name"));
            field.setValue(child->getAttribute("value"));
        }
        simtime_t at = SimTime::parse(attribute("at"));
        if (at < SIMTIME_ZERO || (!actions.empty() && at < actions.back().offset))
            throw cRuntimeError("MQTT workload times must be nonnegative and ordered");
        actions.push_back({at, packet});
    }
}

void MqttClient::handleStartOperation(LifecycleOperation *)
{
    if (*par("connectAddress").stringValue())
        scheduleAt(std::max(simTime(), simtime_t(par("startTime"))), connectTimer);
}

void MqttClient::connect()
{
    socket.getReadBuffer()->clear();
    socket.renewSocket();
    const char *local = par("localAddress");
    socket.bind(*local ? L3AddressResolver().resolve(local) : L3Address(), par("localPort"));
    connection = MqttConnection();
    connection.level = par("protocolLevel");
    connection.cleanSession = resetSessionAfterCrash || (connection.level == 5 ?
        workloadOrigin < SIMTIME_ZERO && par("cleanStart").boolValue() : par("cleanSession").boolValue());
    connection.keepAlive = par("keepAlive");
    if (redirectHost.empty()) socket.connect(L3AddressResolver().resolve(par("connectAddress")), par("connectPort"));
    else socket.connect(L3AddressResolver().resolve(redirectHost.c_str()), redirectPort);
    scheduleAt(simTime() + par("connectTimeout"), timeoutTimer);
}

void MqttClient::sendControl(const Ptr<MqttPacket>& packet)
{
    packet->setProtocolLevel(connection.level);
    MqttPacketSerializer::setLength(packet);
    if (packet->getChunkLength() > B(connection.maximumSize))
        throw cRuntimeError("MQTT control packet exceeds server limit");
    auto message = new Packet("mqtt", packet);
    message->addTag<PacketProtocolTag>()->setProtocol(&mqttProtocol);
    emit(registerSignal("packetSentToLower"), message);
    if (connection.level == 5) {
        EV_INFO << "MQTT transmit type=" << packet->getType() << " id=" << packet->getPacketIdentifier()
                << " bytes=" << message->getByteLength() << " alias=" << number(*packet, TOPIC_ALIAS) << endl;
    }
    connection.lastSent = simTime();
    socket.send(message);
    if (connection.phase == MqttConnection::ACTIVE && connection.keepAlive) {
        cancelEvent(pingTimer);
        scheduleAt(simTime() + SimTime(connection.keepAlive), pingTimer);
    }
}

void MqttClient::socketEstablished(TcpSocket *)
{
    auto packet = makeShared<MqttPacket>(); packet->setType(CONNECT);
    packet->setClientIdentifier(assignedId.empty() ? par("clientIdentifier").stringValue() : assignedId.c_str());
    packet->setCleanSession(connection.cleanSession);
    if (connection.level == 5) {
        MqttConnection::advertise(*packet, *this);
        if (par("requestResponseInformation").boolValue()) addProperty(*packet, REQUEST_RESPONSE_INFO, 1);
        if (*par("authenticationMethod").stringValue()) addText(*packet, AUTH_METHOD, par("authenticationMethod"));
        connection.sessionExpiry = par("sessionExpiryInterval").intValue();
        if (connection.sessionExpiry) addProperty(*packet, SESSION_EXPIRY, connection.sessionExpiry);
        if (*par("willTopic").stringValue()) {
            if (par("willDelayInterval").intValue()) addProperty(*packet, WILL_DELAY, par("willDelayInterval").intValue(), true);
            if (par("willMessageExpiryInterval").intValue() >= 0)
                addProperty(*packet, MESSAGE_EXPIRY, par("willMessageExpiryInterval").intValue(), true);
        }
    }
    packet->setKeepAlive(connection.keepAlive);
    if (*par("willTopic").stringValue()) {
        packet->setWill(true); packet->setWillTopic(par("willTopic")); packet->setWillQos(par("willQos")); packet->setWillRetain(par("willRetain"));
        auto bytes = mqttHexPayload(par("willPayload").stdstringValue()); packet->setWillPayloadArraySize(bytes.size());
        for (size_t i = 0; i < bytes.size(); i++) packet->setWillPayload(i, bytes[i]);
    }
    std::string user = par("userName"), password = par("password");
    bool v5 = connection.level == 5;
    packet->setUserNamePresent(!user.empty() || (v5 ? par("sendEmptyUserName").boolValue() : !password.empty()));
    packet->setUserName(user.c_str());
    packet->setPasswordPresent(v5 ? !password.empty() || par("sendEmptyPassword").boolValue() : packet->getUserNamePresent());
    packet->setPasswordArraySize(password.size());
    for (size_t i = 0; i < password.size(); i++) packet->setPassword(i, password[i]);
    sendControl(packet);
}

void MqttClient::scheduleWork()
{
    if (connection.phase != MqttConnection::ACTIVE || pendingSubscription || actionIndex == actions.size() || workTimer->isScheduled()) return;
    scheduleAt(std::max(simTime(), workloadOrigin + actions[actionIndex].offset), workTimer);
}

void MqttClient::runWork()
{
    auto packet = staticPtrCast<MqttPacket>(actions[actionIndex].packet->dupShared());
    if (packet->getType() == SUBSCRIBE || packet->getType() == UNSUBSCRIBE) {
        int identifier = session.allocateIdentifier();
        if (!identifier) return;
        packet->setPacketIdentifier(identifier);
        if (!fitsServerLimit(*packet)) {
            session.releaseIdentifier(identifier);
            ++actionIndex;
            scheduleWork();
            return;
        }
        pendingSubscription = packet;
        auto filter = packet->getFilters(0);
        if (connection.level == 5) {
            if (packet->getType() == SUBSCRIBE) desired[filter] = actions[actionIndex].packet;
            else desired.erase(filter);
        }
        else if (packet->getType() == SUBSCRIBE) session.subscriptions[filter] = packet->getResults(0);
        else session.subscriptions.erase(filter);
    }
    actionIndex++;
    if (packet->getType() == PUBLISH) {
        if (auto reply = property(*packet, RESPONSE_TOPIC)) {
            RequestKey key{reply->getValue(), binaryProperty(*packet, CORRELATION_DATA)};
            if (!requests.emplace(key, simTime()).second)
                throw cRuntimeError("Concurrent MQTT requests need distinct response topics or correlation data");
        }
        session.enqueue(packet);
        for (auto& outgoing : (connection.level == 4 ? session.flush() : session.drain(connection))) sendControl(outgoing);
    }
    else sendControl(packet);
    scheduleWork();
}

bool MqttClient::fitsServerLimit(MqttPacket& packet)
{
    if (connection.level != 5) return true;
    packet.setProtocolLevel(5);
    if (packet.getType() == SUBSCRIBE) {
        std::string filter = packet.getFilters(0);
        if ((!connection.sharedAvailable && filter.rfind("$share/", 0) == 0) ||
                (!connection.wildcardAvailable && filter.find_first_of("+#") != std::string::npos) ||
                (!connection.subscriptionIdsAvailable && property(packet, SUBSCRIPTION_ID))) {
            EV_WARN << "MQTT skipped unsupported subscription " << filter << endl;
            return false;
        }
    }
    if (MqttPacketSerializer::encode(packet).size() <= connection.maximumSize) return true;
    EV_WARN << "MQTT skipped control type=" << packet.getType() << " above server packet limit" << endl;
    return false;
}

void MqttClient::sendPendingSubscription()
{
    while (pendingSubscription || !restoreQueue.empty()) {
        if (!pendingSubscription) {
            pendingSubscription = staticPtrCast<MqttPacket>(restoreQueue.front()->dupShared());
            restoreQueue.pop_front();
        }
        if (pendingSubscription->getPacketIdentifier()) return;
        int identifier = session.allocateIdentifier();
        if (!identifier) return;
        auto packet = staticPtrCast<MqttPacket>(pendingSubscription->dupShared());
        packet->setPacketIdentifier(identifier);
        if (fitsServerLimit(*packet)) {
            pendingSubscription = packet;
            sendControl(packet);
            return;
        }
        // A smaller limit on reconnect must not block other subscriptions.
        session.releaseIdentifier(identifier);
        pendingSubscription = nullptr;
    }
}

bool MqttClient::followReference(const MqttPacket& packet)
{
    auto field = property(packet, SERVER_REFERENCE);
    if (!field || redirects >= par("maxRedirects").intValue()) return false;
    std::string endpoint = field->getValue();
    auto sep = endpoint.rfind(':');
    if (!sep || sep == std::string::npos) return false;
    int port = 0;
    auto end = endpoint.data() + endpoint.size();
    auto parsed = std::from_chars(endpoint.data() + sep + 1, end, port);
    if (parsed.ec != std::errc() || parsed.ptr != end || port < 1 || port > 65535) return false;
    L3Address address;
    if (!L3AddressResolver().tryResolve(endpoint.substr(0, sep).c_str(), address)) return false;
    ++redirects;
    redirectHost = endpoint.substr(0, sep);
    redirectPort = port;
    EV_INFO << "MQTT redirect " << endpoint << " hop=" << redirects << endl;
    return true;
}

void MqttClient::receiveControl(const Ptr<MqttPacket>& packet)
{
    if (connection.phase == MqttConnection::WAITING) {
        if (connection.level == 5 && packet->getType() == AUTH) {
            if (packet->getReturnCode() != 0x18 || !sameMethod(*packet, "MIoT-Echo") ||
                    !sameMethod(*packet, par("authenticationMethod").stdstringValue()) || !property(*packet, AUTH_DATA))
                throw cRuntimeError("Unexpected MQTT challenge");
            auto response = makeShared<MqttPacket>();
            response->setType(AUTH);
            response->setReturnCode(0x18);
            response->appendProperties(*property(*packet, AUTH_METHOD));
            response->appendProperties(*property(*packet, AUTH_DATA));
            sendControl(response);
            return;
        }
        if (packet->getType() != CONNACK || (connection.cleanSession && packet->getSessionPresent()))
            throw cRuntimeError("Expected MQTT CONNACK with consistent Session Present");
        if (packet->getReturnCode() != 0) {
            bool redirect = packet->getReturnCode() == 0x9c || packet->getReturnCode() == 0x9d;
            bool stop = redirect && !followReference(*packet);
            EV_INFO << "MQTT refused reason=" << packet->getReturnCode() << endl;
            failConnection();
            if (stop) cancelEvent(connectTimer);
            return;
        }
        cancelEvent(timeoutTimer); connection.phase = MqttConnection::ACTIVE;
        if (connection.level == 5) {
            if (!sameMethod(*packet, par("authenticationMethod").stdstringValue()))
                throw cRuntimeError("MQTT authentication method changed");
            if (auto info = property(*packet, RESPONSE_INFO)) {
                if (!par("requestResponseInformation").boolValue()) throw cRuntimeError("Unsolicited response information");
                EV_INFO << "MQTT response information=" << info->getValue() << endl;
            }
            if (packet->getSessionPresent() && !hasSession) {
                resetSessionAfterCrash = true;
                failConnection();
                return;
            }
            if (auto id = property(*packet, ASSIGNED_ID)) {
                if (*par("clientIdentifier").stringValue() || !assignedId.empty() || !*id->getValue())
                    throw cRuntimeError("Unexpected Assigned Client Identifier");
                assignedId = id->getValue();
            }
            if (!*par("clientIdentifier").stringValue() && assignedId.empty()) throw cRuntimeError("Missing assigned identifier");
            connection.negotiate(*packet);
            connection.keepAlive = number(*packet, SERVER_KEEP_ALIVE, connection.keepAlive);
            connection.sessionExpiry = number(*packet, SESSION_EXPIRY, connection.sessionExpiry);
            if (!packet->getSessionPresent()) session = MqttSession();
            // A failed TCP or authentication attempt cannot terminate the
            // session from the last successful MQTT handshake.
            hasSession = connection.sessionExpiry != 0;
            emit(registerSignal("sessionPresent"), packet->getSessionPresent());
        }
        resetSessionAfterCrash = false;
        if (workloadOrigin < SIMTIME_ZERO) workloadOrigin = simTime();
        if (!packet->getSessionPresent()) {
            session.incomingQos2.clear();
            pendingSubscription = nullptr;
            restoreQueue.clear();
            auto& intent = session.subscriptions;
            if (connection.level == 5) {
                // Preserve per-request properties, especially Subscription Identifier.
                for (auto& entry : desired) restoreQueue.push_back(entry.second);
            }
            else if (!intent.empty()) {
                auto restore = makeShared<MqttPacket>(); restore->setType(SUBSCRIBE);
                restore->setFiltersArraySize(intent.size()); restore->setResultsArraySize(intent.size());
                size_t i = 0;
                for (auto& subscription : intent) {
                    restore->setFilters(i, subscription.first.c_str()); restore->setResults(i++, subscription.second);
                }
                pendingSubscription = restore;
            }
        }
        // Recovery uses existing identifiers and must not wait for a new SUBSCRIBE identifier.
        if (connection.level == 4)
            for (auto& outgoing : session.retry()) sendControl(outgoing);
        else if (packet->getSessionPresent())
            for (auto& outgoing : session.drain(connection, true)) sendControl(outgoing);
        sendPendingSubscription();
        for (auto& outgoing : (connection.level == 4 ? session.flush() : session.drain(connection))) sendControl(outgoing);
        emit(registerSignal("connectionChanged"), 1L);
        if (connection.keepAlive && !pingTimer->isScheduled()) {
            // Receiving CONNACK does not restart the client's send interval.
            auto deadline = connection.lastSent + SimTime(connection.keepAlive);
            scheduleAt(std::max(simTime(), deadline), pingTimer);
        }
        scheduleWork(); return;
    }
    if (packet->getType() == SUBACK || packet->getType() == UNSUBACK) {
        if (!pendingSubscription || packet->getPacketIdentifier() != pendingSubscription->getPacketIdentifier() ||
                packet->getType() != (pendingSubscription->getType() == SUBSCRIBE ? SUBACK : UNSUBACK) ||
                ((packet->getType() == SUBACK || connection.level == 5) && packet->getResultsArraySize() != pendingSubscription->getFiltersArraySize()))
            throw cRuntimeError("Unexpected MQTT subscription acknowledgement");
        if (packet->getType() == SUBACK && packet->getResults(0) == 128) EV_WARN << "MQTT subscription refused\n";
        if (packet->getType() == SUBACK)
            for (size_t i = 0; i < packet->getResultsArraySize(); i++)
                if (packet->getResults(i) < 128 && packet->getResults(i) > (pendingSubscription->getResults(i) & 3))
                    throw cRuntimeError("MQTT broker granted a higher QoS than requested");
        if (connection.level == 5) {
            for (size_t i = 0; i < packet->getResultsArraySize(); ++i) {
                if (packet->getResults(i) >= 128) continue;
                auto filter = pendingSubscription->getFilters(i);
                if (packet->getType() == SUBACK) session.subscriptions[filter] = packet->getResults(i);
                else session.subscriptions.erase(filter);
            }
        }
        session.releaseIdentifier(packet->getPacketIdentifier()); pendingSubscription = nullptr;
        sendPendingSubscription();
        for (auto& outgoing : (connection.level == 4 ? session.flush() : session.drain(connection))) sendControl(outgoing);
        scheduleWork();
    }
    else if (packet->getType() == PUBACK || packet->getType() == PUBREC || packet->getType() == PUBCOMP) {
        bool outstanding = session.outgoing.count(packet->getPacketIdentifier());
        if (auto reply = session.acknowledge(packet)) sendControl(reply);
        if (outstanding && (packet->getType() != PUBREC || packet->getReturnCode() >= 128))
            connection.sendQuota = std::min(connection.initialQuota, connection.sendQuota + 1);
        sendPendingSubscription();
        for (auto& outgoing : (connection.level == 4 ? session.flush() : session.drain(connection))) sendControl(outgoing);
        scheduleWork();
    }
    else if (packet->getType() == PUBLISH && MqttTopicFilter::isValidTopic(packet->getTopic())) {
        if (session.acceptPublication(packet)) deliverPublication(packet);
        if (packet->getQos()) {
            auto ack = makeShared<MqttPacket>(); ack->setType(packet->getQos() == 1 ? PUBACK : PUBREC); ack->setPacketIdentifier(packet->getPacketIdentifier()); sendControl(ack);
        }
    }
    else if (connection.level == 5 && packet->getType() == DISCONNECT) {
        if (property(*packet, SESSION_EXPIRY))
            throw cRuntimeError("Server sent Session Expiry on DISCONNECT");
        bool redirect = packet->getReturnCode() == 0x9c || packet->getReturnCode() == 0x9d;
        bool stop = redirect && !followReference(*packet);
        failConnection();
        if (stop) cancelEvent(connectTimer);
    }
    else if (packet->getType() == PINGRESP) cancelEvent(pingResponseTimer);
    else if (packet->getType() == PUBREL) {
        connection.receivedQos2.erase(packet->getPacketIdentifier());
        bool known = session.incomingQos2.erase(packet->getPacketIdentifier());
        auto ack = makeShared<MqttPacket>();
        ack->setType(PUBCOMP);
        ack->setPacketIdentifier(packet->getPacketIdentifier());
        if (!known && connection.level == 5) ack->setReturnCode(0x92);
        sendControl(ack);
    }
    else throw cRuntimeError("Unexpected MQTT packet in active client");
}

void MqttClient::deliverPublication(const Ptr<const MqttPacket>& packet)
{
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < packet->getPayloadArraySize(); i++) bytes.push_back(packet->getPayload(i));
    if (connection.level == 5)
        EV_INFO << "MQTT delivered topic=" << packet->getTopic() << " bytes=" << bytes.size()
                << " retained=" << packet->getRetain() << " qos=" << packet->getQos() << endl;
    if (connection.level == 5) {
        for (size_t i = 0; i < packet->getPropertiesArraySize(); ++i) {
            const auto& field = packet->getProperties(i);
            if (field.getId() == USER_PROPERTY)
                EV_INFO << "MQTT user property " << field.getName() << "=" << field.getValue() << endl;
            if (field.getId() == SUBSCRIPTION_ID)
                EV_INFO << "MQTT subscription identifier=" << field.getNumber() << endl;
        }
        auto correlation = binaryProperty(*packet, CORRELATION_DATA);
        auto request = requests.find({packet->getTopic(), correlation});
        if (request != requests.end()) {
            auto elapsed = simTime() - request->second;
            EV_INFO << "MQTT correlated request at=" << request->second << " latency=" << elapsed << endl;
            emit(registerSignal("responseTime"), elapsed);
            requests.erase(request);
        }
        auto topic = property(*packet, RESPONSE_TOPIC);
        simtime_t delay = par("responseDelay");
        if (topic && delay >= SIMTIME_ZERO) {
            auto reply = makeShared<MqttPacket>();
            reply->setType(PUBLISH);
            reply->setTopic(topic->getValue());
            reply->setQos(packet->getQos());
            if (auto data = property(*packet, CORRELATION_DATA)) reply->appendProperties(*data);
            auto payload = *par("responsePayload").stringValue() ? mqttHexPayload(par("responsePayload").stdstringValue()) : bytes;
            reply->setPayloadArraySize(payload.size());
            for (size_t i = 0; i < payload.size(); ++i) reply->setPayload(i, payload[i]);
            responses.emplace(simTime() + delay, reply);
            if (!responseTimer->isScheduled()) scheduleAt(responses.begin()->first, responseTimer);
        }
    }
    emitDeliveredPayload(*this, bytes);
    Packet delivered("publication", makeShared<BytesChunk>(bytes));
    emit(registerSignal("packetSentToUpper"), &delivered);
}

void MqttClient::socketDataArrived(TcpSocket *, Packet *message, bool)
{
    socket.getReadBuffer()->push(message->peekData()); delete message;
    if (connection.phase == MqttConnection::CLOSING) { socket.getReadBuffer()->clear(); return; }
    try {
        while (auto packet = MqttConnection::extract(*socket.getReadBuffer(), connection.level, par("maximumPacketSize").intValue())) {
            Packet observation("mqttReceived", packet);
            emit(registerSignal("packetReceivedFromLower"), &observation);
            auto decoded = staticPtrCast<MqttPacket>(packet->dupShared());
            if (connection.level == 5 && decoded->getType() == PUBLISH) {
                connection.resolveAlias(*decoded, par("topicAliasMaximum"));
                connection.countReceived(*decoded, par("receiveMaximum"));
            }
            receiveControl(decoded);
            if (connection.phase == MqttConnection::CLOSING) break;
        }
    }
    catch (MqttProtocolError& error) {
        EV_WARN << error.what() << endl;
        if (connection.phase == MqttConnection::ACTIVE && connection.maximumSize >= 3) {
            auto notice = makeShared<MqttPacket>();
            notice->setType(DISCONNECT);
            notice->setReturnCode(error.reason);
            sendControl(notice);
        }
        connection.phase = MqttConnection::CLOSING;
        disconnect();
    }
    catch (cRuntimeError& error) { EV_WARN << error.what() << endl; failConnection(); }
}

void MqttClient::failConnection()
{
    connection.phase = MqttConnection::CLOSING;
    cancelEvent(timeoutTimer); cancelEvent(workTimer);
    cancelEvent(pingTimer); cancelEvent(pingResponseTimer);
    cancelEvent(responseTimer); responses.clear();
    socket.getReadBuffer()->clear();
    if (socket.isOpen()) socket.abort();
    if (pendingSubscription) {
        session.releaseIdentifier(pendingSubscription->getPacketIdentifier());
        pendingSubscription = staticPtrCast<MqttPacket>(pendingSubscription->dupShared()); pendingSubscription->setPacketIdentifier(0);
    }
    if (connection.level == 4 ? connection.cleanSession : !hasSession) session.clearExchanges();
    emit(registerSignal("connectionChanged"), 0L);
    if (operationalState == State::OPERATING && !connectTimer->isScheduled()) scheduleAt(simTime() + par("reconnectInterval"), connectTimer);
    else if (operationalState == State::STOPPING_OPERATION) finishActiveOperation();
}

void MqttClient::disconnect()
{
    cancelEvent(connectTimer); cancelEvent(timeoutTimer); cancelEvent(workTimer);
    cancelEvent(pingTimer); cancelEvent(pingResponseTimer);
    cancelEvent(responseTimer); responses.clear();
    if (connection.phase == MqttConnection::ACTIVE) {
        auto packet = makeShared<MqttPacket>();
        packet->setType(DISCONNECT);
        if (connection.level == 5) {
            if (par("disconnectWithWill").boolValue()) packet->setReturnCode(4);
            auto expiry = par("disconnectSessionExpiryInterval").intValue();
            if (expiry >= 0 && (connection.sessionExpiry || !expiry)) {
                addProperty(*packet, SESSION_EXPIRY, expiry);
            }
        }
        if (fitsServerLimit(*packet)) {
            sendControl(packet);
            if (connection.level == 5)
                hasSession = number(*packet, SESSION_EXPIRY, connection.sessionExpiry) != 0;
        }
    }
    connection.phase = MqttConnection::CLOSING;
    cancelEvent(pingTimer);
    if (socket.getState() == TcpSocket::CONNECTED || socket.getState() == TcpSocket::PEER_CLOSED) socket.close();
    else if (socket.isOpen()) socket.abort();
}

void MqttClient::handleStopOperation(LifecycleOperation *)
{
    delayActiveOperationFinish(par("stopOperationTimeout"));
    disconnect();
    if (!socket.isOpen()) finishActiveOperation();
}
void MqttClient::handleCrashOperation(LifecycleOperation *)
{
    cancelEvent(connectTimer); cancelEvent(timeoutTimer); cancelEvent(workTimer);
    cancelEvent(pingTimer); cancelEvent(pingResponseTimer);
    cancelEvent(responseTimer); responses.clear();
    socket.destroy(); socket.getReadBuffer()->clear(); connection.phase = MqttConnection::CLOSING;
    session = MqttSession(); pendingSubscription = nullptr; actionIndex = 0; workloadOrigin = -1;
    resetSessionAfterCrash = true;
    hasSession = false; desired.clear(); assignedId.clear();
    restoreQueue.clear(); requests.clear(); redirectHost.clear(); redirects = 0;
}
void MqttClient::handleActiveOperationTimeout(cMessage *)
{
    // A stop timeout aborts transport; it is not a loss of the retained local session.
    socket.destroy();
    failConnection();
}
void MqttClient::handleMessageWhenDown(cMessage *message)
{
    // TCP may report completion after an application-only shutdown has finished.
    if (!message->isSelfMessage()) delete message;
    else ApplicationBase::handleMessageWhenDown(message);
}
void MqttClient::handleMessageWhenUp(cMessage *message)
{
    if (message == connectTimer) connect();
    else if (message == timeoutTimer) failConnection();
    else if (message == workTimer) runWork();
    else if (message == responseTimer) {
        session.enqueue(responses.begin()->second);
        responses.erase(responses.begin());
        for (auto& outgoing : session.drain(connection)) sendControl(outgoing);
        if (!responses.empty()) scheduleAt(responses.begin()->first, responseTimer);
    }
    else if (message == pingResponseTimer) failConnection();
    else if (message == pingTimer) {
        auto packet = makeShared<MqttPacket>(); packet->setType(PINGREQ); sendControl(packet);
        if (!pingResponseTimer->isScheduled()) scheduleAt(simTime() + par("pingResponseTimeout"), pingResponseTimer);
    }
    else if (socket.belongsToSocket(message)) socket.processMessage(message);
    else delete message;
}
void MqttClient::finish()
{
    if (par("protocolLevel").intValue() == 5) recordScalar("unansweredRequests", requests.size());
    ApplicationBase::finish();
}
void MqttClient::socketAvailable(TcpSocket *, TcpAvailableInfo *) { throw cRuntimeError("MQTT client cannot accept connections"); }
void MqttClient::socketPeerClosed(TcpSocket *) { failConnection(); }
void MqttClient::socketClosed(TcpSocket *) { failConnection(); }
void MqttClient::socketFailure(TcpSocket *, int) { failConnection(); }
} // namespace inet::mqtt
