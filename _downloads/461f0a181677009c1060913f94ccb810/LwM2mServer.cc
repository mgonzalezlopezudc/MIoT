// SPDX-License-Identifier: LGPL-3.0-or-later

#include "LwM2mServer.h"
#include "miot/applications/coap/CoapObservation.h"

namespace inet::lwm2m {

Define_Module(LwM2mServer);

void LwM2mServer::onEndpointStart()
{
    LwM2mEndpoint::onEndpointStart();
    if (par("queueCapacity").intValue() < 1)
        throw cRuntimeError("queueCapacity must be positive");
    if (isDtlsMode())
        listenOnDtls();
}

void LwM2mServer::onEndpointStop()
{
    registrations.clear();
    LwM2mEndpoint::onEndpointStop();
}

void LwM2mServer::onEndpointCrash()
{
    cancelEvent(alarm);
    registrations.clear();
    CoapClient::onEndpointCrash();
}

void LwM2mServer::onDtlsSessionClosed(uint64_t sessionId, const char *reason)
{
    CoapClient::onDtlsSessionClosed(sessionId, reason);
    for (auto& [location, reg] : registrations)
        if (reg.peer.sessionId == sessionId)
            reg.expires = simTime();
    expire();
}

void LwM2mServer::configure(Registration& reg)
{
    bool first = knownEndpoints.insert(reg.endpoint).second;
    for (auto *node : par("commands").xmlValue()->getChildrenByTagName("command")) {
        if (attribute(node, "endpoint", reg.endpoint.c_str()) != reg.endpoint)
            continue;
        Command cmd;
        cmd.id = nextOperation++;
        cmd.method = parseMethodName(attribute(node, "method", "GET"));
        cmd.uri = attribute(node, "uri");
        cmd.observe = number(attribute(node, "observe", ""), 1);
        // New registrations invalidate old operations. Only desired observations
        // and explicitly repeatable scripts are recreated for a known endpoint.
        if (!first && !par("bootstrap").boolValue() && cmd.observe != 0 && attribute(node, "repeat", "false") != "true")
            continue;
        cmd.body = bytes(attribute(node, "body", ""));
        cmd.format = number(attribute(node, "format", cmd.body.empty() ? "" : "0"), 65535);
        cmd.accept = number(attribute(node, "accept", ""), 65535);
        Records records;
        for (auto *field : node->getChildrenByTagName("field")) {
            auto type = attribute(field, "type", "integer");
            Resource resource{Resource::INTEGER, attribute(field, "value")};
            if (type == "string")
                resource.type = Resource::STRING;
            else if (type == "boolean")
                resource.type = Resource::BOOLEAN;
            else if (type == "opaque")
                resource.type = Resource::BINARY;
            else if (type != "integer")
                throw cRuntimeError("Unsupported command field type %s", type.c_str());
            if (!records.emplace(attribute(field, "path"), resource).second)
                throw cRuntimeError("Duplicate command field");
        }
        if (!records.empty()) {
            cmd.body = encodeSenml(records);
            cmd.format = SENML;
        }
        simtime_t offset = SimTime::parse(attribute(node, "after", "0s").c_str());
        cmd.due = simTime() + offset;
        if (offset < SIMTIME_ZERO || (!reg.future.empty() && reg.future.back().due > cmd.due))
            throw cRuntimeError("Command offsets must be non-negative and in time order");
        reg.future.push_back(std::move(cmd));
    }
}

void LwM2mServer::retire(const std::string& location)
{
    auto& reg = registrations.at(location);
    EV_INFO << "LwM2M retire ep=" << reg.endpoint << " location=" << location << " queued=" << reg.queued.size()
            << " pending=" << reg.pending << endl;
    discarded += reg.queued.size();
    if (reg.pending) {
        auto id = reg.pending;
        outboundQueue.erase(std::remove_if(outboundQueue.begin(), outboundQueue.end(),
                [id](const auto& item) { return item.isRequest && item.requestId == id; }), outboundQueue.end());
        removePendingRequest(reg.token);
        cancelConfirmableExchangesForRequest(id);
        onRequestAborted(id);
        ++discarded;
    }
    registrations.erase(location);
}

void LwM2mServer::expire()
{
    for (auto it = registrations.begin(); it != registrations.end(); ) {
        auto current = it++;
        if (current->second.expires <= simTime()) {
            ++expired;
            retire(current->first);
        }
    }
}

void LwM2mServer::contact(Registration& reg)
{
    reg.lastContact = simTime();
    EV_INFO << "LwM2M contact ep=" << reg.endpoint << " session=" << reg.peer.sessionId << " at=" << simTime() << endl;
    wakeAt(simTime());
}

static bool parseLinks(const Bytes& data, std::set<std::string>& instances)
{
    auto body = asString(data);
    for (size_t start = 0; ; ) {
        auto end = body.find(',', start);
        auto link = body.substr(start, end - start);
        auto close = link.find('>');
        if (link.empty() || link.front() != '<' || close == std::string::npos ||
                (close + 1 < link.size() && link[close + 1] != ';'))
            return false;
        auto path = link.substr(1, close - 1);
        if (path != "/") {
            auto ids = numericPath(path);
            if (ids.empty() || ids.size() > 2 || ids[0] == 0 || !instances.insert(path).second)
                return false;
        }
        if (end == std::string::npos)
            return !instances.empty();
        start = end + 1;
    }
}

void LwM2mServer::handleInboundRequest(const Peer& peer, bool multicast, const Header& header, const Bytes& payload)
{
    if (multicast)
        return;
    expire();
    auto path = pathOf(header);
    int method = header->getCode();
    Query q;
    if (!parseQuery(header, q))
        return respond(peer, header, COAP_CODE_BAD_REQUEST);
    bool bootstrap = par("bootstrap");
    if (path == (bootstrap ? "/bs" : "/rd")) {
        if (method != COAP_CODE_POST)
            return respond(peer, header, COAP_CODE_METHOD_NOT_ALLOWED);
        if (!bootstrap && q.count("lwm2m") && q["lwm2m"] != "1.2")
            return respond(peer, header, COAP_CODE_PRECONDITION_FAILED);
        Registration reg;
        reg.endpoint = q["ep"];
        reg.peer = peer;
        reg.queueMode = q.count("Q");
        reg.lifetime = bootstrap ? 0 : (q.count("lt") ? number(q["lt"]) : 86400);
        if (reg.endpoint.empty() || reg.endpoint.size() > 255 || (!bootstrap &&
                (reg.lifetime < 1 || (q.count("b") && q["b"] != "U") ||
                 (reg.queueMode && !q["Q"].empty()) || option(header, COAP_OPT_CONTENT_FORMAT) != LINK ||
                 !parseLinks(payload, reg.instances))))
            return respond(peer, header, COAP_CODE_BAD_REQUEST);
        reg.expires = simTime() + (bootstrap ? exchangeLifetime : SimTime(reg.lifetime));
        for (auto it = registrations.begin(); it != registrations.end(); ) {
            auto current = it++;
            if (current->second.endpoint == reg.endpoint || current->second.peer == peer)
                retire(current->first);
        }
        std::string location = path + "/a" + std::to_string(nextGeneration++);
        configure(reg);
        contact(reg);
        EV_INFO << "LwM2M " << (bootstrap ? "Bootstrap" : "Register") << " ep=" << reg.endpoint
                << " location=" << location << " expires=" << reg.expires << " Q=" << reg.queueMode << endl;
        registrations.emplace(location, std::move(reg));
        return respond(peer, header, bootstrap ? COAP_CODE_CHANGED : COAP_CODE_CREATED, {}, -1, bootstrap ? "" : location);
    }
    if (bootstrap)
        return respond(peer, header, COAP_CODE_NOT_FOUND);
    if (path == "/dp" && method == COAP_CODE_POST) {
        for (auto& [location, reg] : registrations) {
            if (reg.peer != peer)
                continue;
            Records records;
            if (option(header, COAP_OPT_CONTENT_FORMAT) != SENML)
                return respond(peer, header, COAP_CODE_UNSUPPORTED_CONTENT_FORMAT);
            if (!decodeSenml(payload, records))
                return respond(peer, header, COAP_CODE_BAD_REQUEST);
            for (const auto& [name, resource] : records) {
                auto ids = numericPath(name);
                auto instance = "/" + std::to_string(ids[0]) + "/" + std::to_string(ids[1]);
                if (!reg.instances.count(instance))
                    return respond(peer, header, COAP_CODE_FORBIDDEN);
            }
            contact(reg);
            ++reports;
            EV_INFO << "LwM2M Send ep=" << reg.endpoint << " records=" << records.size() << endl;
            return respond(peer, header, COAP_CODE_CHANGED);
        }
        return respond(peer, header, COAP_CODE_FORBIDDEN);
    }
    auto it = registrations.find(path);
    if (it == registrations.end() || it->second.peer != peer)
        return respond(peer, header, COAP_CODE_NOT_FOUND);
    auto& reg = it->second;
    if (method == COAP_CODE_DELETE) {
        retire(path);
        return respond(peer, header, COAP_CODE_DELETED);
    }
    if (method != COAP_CODE_POST)
        return respond(peer, header, COAP_CODE_METHOD_NOT_ALLOWED);
    int lifetime = q.count("lt") ? number(q["lt"]) : reg.lifetime;
    std::set<std::string> instances;
    if (lifetime < 1 || (q.count("b") && q["b"] != "U") || (!payload.empty() &&
            (option(header, COAP_OPT_CONTENT_FORMAT) != LINK || !parseLinks(payload, instances))))
        return respond(peer, header, COAP_CODE_BAD_REQUEST);
    if (!payload.empty())
        reg.instances = std::move(instances);
    reg.lifetime = lifetime;
    reg.expires = simTime() + lifetime;
    EV_INFO << "LwM2M Update location=" << path << " instances=" << reg.instances.size() << " expires=" << reg.expires << endl;
    contact(reg);
    respond(peer, header, COAP_CODE_CHANGED);
}

void LwM2mServer::dispatch(Registration& reg)
{
    auto& cmd = reg.active;
    reg.token.clear();
    std::vector<CoapOption> extra;
    if (cmd.observe >= 0) {
        auto header = makeShared<CoapHeader>();
        addCoapOptionUint(header, COAP_OPT_OBSERVE, cmd.observe);
        extra.push_back(header->getOptions(0));
        if (cmd.observe == 1) {
            auto it = reg.observers.find(cmd.uri);
            if (it == reg.observers.end()) {
                ++failed;
                return;
            }
            reg.token = it->second.token;
            reg.observers.erase(it);
        }
    }
    if (reg.token.empty() && !allocateToken(reg.token)) {
        ++failed;
        return;
    }
    // A reverse request must use the accepted session. Resolving by address
    // would initiate a different DTLS association.
    Bytes body = cmd.body;
    if (cmd.uri == "/5/0/0" && body.size() > size_t(preferredBlockSize)) {
        auto header = makeShared<CoapHeader>();
        blockwise::CoapBlockOption block;
        blockwise::szxFromBlockSize(preferredBlockSize, block.szx);
        block.num = cmd.offset / preferredBlockSize;
        block.more = cmd.offset + preferredBlockSize < body.size();
        addCoapOptionUint(header, COAP_OPT_BLOCK1, blockwise::encodeCoapBlockValue(block));
        extra.push_back(header->getOptions(0));
        auto end = std::min(body.size(), cmd.offset + preferredBlockSize);
        body.assign(cmd.body.begin() + cmd.offset, cmd.body.begin() + end);
    }
    if (cmd.offset == 0)
        reg.sent = SimTime::getMaxTime();
    emit(requestStartedSignal, 1L);
    reg.pending = submitWireExchange(reg.peer, false, cmd.method, true, parseEndpointUri(cmd.uri),
            body, cmd.format, cmd.accept, extra, &reg.token);
    if (!reg.pending) {
        ++failed;
        emit(requestFailedSignal, 1L);
        return;
    }
    activeRequestStarts[reg.pending] = simTime();
}

void LwM2mServer::onCoapTransmission(const Peer& peer, uint64_t requestId)
{
    if (!requestId)
        return;
    for (auto& [location, reg] : registrations) {
        auto it = pendingRequests.find(reg.token);
        if (peer != reg.peer || reg.sent != SimTime::getMaxTime() ||
                it == pendingRequests.end() || it->second.requestId != requestId)
            continue;
        reg.sent = simTime();
        EV_INFO << "LwM2M downlink ep=" << reg.endpoint << " location=" << location << " op=" << reg.active.id
                << " uri=" << reg.active.uri << " session=" << reg.peer.sessionId << " wait=" << reg.sent - reg.active.due << endl;
        emit(registerSignal("queueWait"), reg.sent - reg.active.due);
    }
}

void LwM2mServer::advance()
{
    expire();
    for (auto& [location, reg] : registrations) {
        wakeAt(reg.expires);
        while (!reg.future.empty() && reg.future.front().due <= simTime()) {
            EV_INFO << "LwM2M enqueue location=" << location << " op=" << reg.future.front().id << endl;
            if (reg.queued.size() >= size_t(par("queueCapacity").intValue()))
                ++discarded;
            else
                reg.queued.push_back(std::move(reg.future.front()));
            reg.future.pop_front();
        }
        if (!reg.future.empty())
            wakeAt(reg.future.front().due);
        if (reg.queueMode && simTime() >= reg.lastContact + maxTransmitWait)
            continue;
        while (!reg.pending && !reg.queued.empty()) {
            reg.active = std::move(reg.queued.front());
            reg.queued.pop_front();
            dispatch(reg);
        }
    }
}

void LwM2mServer::onRequestCompleted(uint64_t id, const Peer& peer, const Header& header, const Bytes& payload)
{
    CoapClient::onRequestCompleted(id, peer, header, payload);
    completedResponses.clear();
    for (auto& [location, reg] : registrations) {
        if (reg.pending != id || reg.peer != peer)
            continue;
        reg.pending = 0;
        if (reg.expires <= simTime()) {
            ++discarded;
            return;
        }
        contact(reg);
        if (reg.active.uri == "/5/0/0" && reg.active.offset + preferredBlockSize < reg.active.body.size() &&
                getCoapCodeClass(header->getCode()) == 2) {
            blockwise::CoapBlockOption block;
            if (header->getCode() != COAP_CODE_CONTINUE || !decodeBlock1(header, block) ||
                    block.byteOffset() != reg.active.offset || int(block.blockSize()) != preferredBlockSize) {
                ++failed;
                return;
            }
            reg.active.offset += preferredBlockSize;
            dispatch(reg);
            return;
        }
        int sequence = option(header, COAP_OPT_OBSERVE);
        int format = option(header, COAP_OPT_CONTENT_FORMAT);
        if (header->getCode() == COAP_CODE_CONTENT && reg.active.observe == 0 && sequence >= 0)
            reg.observers[reg.active.uri] = {reg.token, sequence, simTime()};
        EV_INFO << "LwM2M response location=" << location << " op=" << reg.active.id << " code="
                << int(header->getCode()) << " duration=" << simTime() - reg.sent
                << " value=" << (format == TEXT || format == LINK ? asString(payload) : "") << " path=" << pathOf(header, COAP_OPT_LOCATION_PATH) << endl;
        if (getCoapCodeClass(header->getCode()) == 2) {
            ++completed;
            if (par("bootstrap").boolValue() && reg.active.uri == "/bs" && reg.active.method == COAP_CODE_POST)
                retire(location);
        }
        else
            ++failed;
        return;
    }
}

void LwM2mServer::onRequestFailed(uint64_t id, const char *reason, uint8_t code)
{
    CoapClient::onRequestFailed(id, reason, code);
    for (auto& [location, reg] : registrations) {
        if (reg.pending == id) {
            EV_WARN << "LwM2M failure location=" << location << " op=" << reg.active.id << " " << reason << endl;
            reg.pending = 0;
            ++failed;
            wakeAt(simTime());
            return;
        }
    }
}

bool LwM2mServer::handleUnsolicitedResponse(const Peer& peer, bool multicast, const Header& header, const Bytes& payload)
{
    for (auto& [location, reg] : registrations) {
        if (peer != reg.peer || reg.expires <= simTime())
            continue;
        for (auto& [path, obs] : reg.observers) {
            if (tokenOf(header) != obs.token)
                continue;
            if (header->getMessageType() == COAP_TYPE_CON)
                sendEmptyMessageAndCacheDuplicate(COAP_TYPE_ACK, header->getMessageId(), peer);
            contact(reg);
            int sequence = option(header, COAP_OPT_OBSERVE);
            if (sequence < 0 || header->getCode() != COAP_CODE_CONTENT)
                reg.observers.erase(path);
            else if (observe::isObserveOrderNewer(obs.sequence, obs.received, sequence, simTime())) {
                obs.sequence = sequence;
                obs.received = simTime();
                ++notifications;
                EV_INFO << "LwM2M Notify accepted path=" << path << " value=" << asString(payload) << endl;
            }
            return true;
        }
    }
    return false;
}

void LwM2mServer::finish()
{
    CoapClient::finish();
    recordScalar("registrationsExpired", expired);
    recordScalar("commandsDiscarded", discarded);
    recordScalar("commandsSucceeded", completed);
    recordScalar("commandsFailed", failed);
    recordScalar("notificationsAccepted", notifications);
    recordScalar("sendAccepted", reports);
}

} // namespace inet::lwm2m
