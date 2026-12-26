// SPDX-License-Identifier: LGPL-3.0-or-later

#include "LwM2mClient.h"
#include "inet/networklayer/common/L3AddressResolver.h"

namespace inet::lwm2m {

Define_Module(LwM2mClient);

void LwM2mClient::onEndpointStart()
{
    LwM2mEndpoint::onEndpointStart();
    endpoint = par("endpointName").stdstringValue();
    if (endpoint.empty() || endpoint.size() > 255 || endpoint.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~") != std::string::npos)
        throw cRuntimeError("Use a URI-safe endpointName of 1 to 255 bytes");
    if (par("refreshMargin").doubleValue() <= 0 || par("lifetime").intValue() <= 0 ||
            par("lifetime").intValue() > INT_MAX || par("installTime").doubleValue() < 0 ||
            par("readDelay").doubleValue() < 0 || par("firmwareCapacity").intValue() < 1)
        throw cRuntimeError("Invalid LwM2M timing or capacity parameter");
    if (!par("observerAddress").stdstringValue().empty() && !par("bootstrapAddress").stdstringValue().empty())
        throw cRuntimeError("The additional observer account requires factory provisioning");
    if (objects.empty())
        configureObjects();
    offline = false;
    sleep = never;
    registrationId = firmwareId = observerRegistration = 0;
    observerLocation.clear();
    observerRefresh = observerExpiry = never;
    secondary.observers.clear();
    scheduleRegistration(provisioned ? REGISTER : BOOTSTRAP, std::max(simTime(), startTime));
}

void LwM2mClient::clearRegistration()
{
    location.clear();
    expiry = never;
    primary.observers.clear();
    delayed.clear();
    if (uploadExpiry != never) {
        package.clear();
        uploadExpiry = never;
        firmwareState(0, 4);
    }
}

void LwM2mClient::onEndpointStop()
{
    clearRegistration();
    LwM2mEndpoint::onEndpointStop();
}

void LwM2mClient::onEndpointCrash()
{
    cancelEvent(alarm);
    clearRegistration();
    CoapClient::onEndpointCrash();
}

void LwM2mClient::onDtlsSessionClosed(uint64_t id, const char *reason)
{
    CoapClient::onDtlsSessionClosed(id, reason);
    if (id == management.sessionId && !location.empty()) {
        clearRegistration();
        scheduleRegistration(REGISTER, simTime() + ackTimeout);
    }
}

void LwM2mClient::onCoapTransmission(const Peer& peer, uint64_t requestId)
{
    if (par("queueMode").boolValue() && provisioned && peer.address == management.address && peer.port == peerPort) {
        offline = false;
        sleep = simTime() + maxTransmitWait;
        wakeAt(sleep);
        EV_INFO << "LwM2M client transmission at=" << simTime() << " sleepAt=" << sleep << endl;
    }
}

void LwM2mClient::socketDataArrived(UdpSocket *socket, Packet *packet)
{
    if (offline)
        delete packet;
    else
        CoapClient::socketDataArrived(socket, packet);
}

void LwM2mClient::dataArrived(dtls::IDtls::AssociationId id, Packet *packet)
{
    if (offline)
        delete packet;
    else
        CoapClient::dataArrived(id, packet);
}

std::string LwM2mClient::links() const
{
    std::string result = "</>;rt=\"oma.lwm2m\";ct=112,</1/0>,</3/0>,</5/0>";
    if (objects.count("/1/1/0"))
        result += ",</1/1>,</2/0>";
    bool any = false;
    for (const auto& [key, resource] : objects) {
        if (key.find("/33600/") == 0 && key.substr(key.rfind('/')) == "/0") {
            result += ",<" + key.substr(0, key.rfind('/')) + ">";
            any = true;
        }
    }
    return result + (any ? "" : ",</33600>");
}

void LwM2mClient::scheduleRegistration(Action next, simtime_t when)
{
    action = next;
    refresh = when;
    wakeAt(when);
}

void LwM2mClient::requestRegistration()
{
    refresh = never;
    offline = false;
    std::string uri = location;
    Bytes body;
    if (action == BOOTSTRAP) {
        bootstrap.address = L3AddressResolver().resolve(par("bootstrapAddress").stringValue());
        bootstrap.port = par("bootstrapPort");
        uri = "/bs?ep=" + endpoint;
    }
    else if (action == REGISTER) {
        clearRegistration();
        management.address = L3AddressResolver().resolve(peerAddressStr.c_str());
        management.port = peerPort;
        uri = "/rd?ep=" + endpoint + "&lt=" + std::to_string(lifetime()) + "&lwm2m=1.2&b=U";
        if (par("queueMode").boolValue())
            uri += "&Q";
        body = bytes(links());
    }
    else if (action == UPDATE) {
        if (advertisedLifetime != lifetime())
            uri += "?lt=" + std::to_string(lifetime());
        if (advertisedLinks != links())
            body = bytes(links());
    }
    if (action == REGISTER || action == UPDATE) {
        advertisedLifetime = lifetime();
        advertisedLinks = links();
    }
    const auto& peer = action == BOOTSTRAP ? bootstrap : management;
    EV_INFO << "LwM2M " << (action == DEREGISTER ? "DELETE " : "POST ") << uri << " bytes=" << body.size() << endl;
    registrationId = submitCoapRequestInternal(peer.address, peer.port, action == DEREGISTER ? COAP_CODE_DELETE : COAP_CODE_POST,
            true, uri, body, body.empty() ? -1 : LINK, -1, {}, nullptr, true);
    if (!registrationId)
        scheduleRegistration(provisioned ? REGISTER : BOOTSTRAP, simTime() + ackTimeout);
}

void LwM2mClient::registerObserver()
{
    observerRefresh = never;
    observerPeer.address = L3AddressResolver().resolve(par("observerAddress").stringValue());
    observerPeer.port = peerPort;
    if (observerPeer == management)
        throw cRuntimeError("The observer account must have a distinct transport endpoint");
    auto uri = observerLocation;
    Bytes body;
    if (uri.empty()) {
        uri = "/rd?ep=" + endpoint + "&lt=" + objects.at("/1/1/1").value + "&lwm2m=1.2&b=U";
        body = bytes(links());
    }
    observerRegistration = submitCoapRequestInternal(observerPeer.address, peerPort, COAP_CODE_POST, true,
            uri, body, body.empty() ? -1 : LINK, -1, {}, nullptr, true);
    if (!observerRegistration)
        observerRefresh = simTime() + ackTimeout;
}

void LwM2mClient::initializeScript()
{
    started = true;
    auto after = [this](const char *key) {
        simtime_t delay = par(key);
        return delay < SIMTIME_ZERO ? never : simTime() + delay;
    };
    wake = after("wakeAfter");
    sendReport = after("sendAfter");
    deregister = after("deregisterAfter");
    for (auto *sample : par("batteryTrace").xmlValue()->getChildrenByTagName("sample")) {
        int level = number(attribute(sample, "level"), 100);
        simtime_t offset = SimTime::parse(attribute(sample, "after").c_str());
        if (level < 0 || offset < SIMTIME_ZERO)
            throw cRuntimeError("Invalid battery sample");
        samples.emplace(simTime() + offset, level);
    }
}

void LwM2mClient::onRequestCompleted(uint64_t id, const Peer& peer, const Header& header, const Bytes& payload)
{
    CoapClient::onRequestCompleted(id, peer, header, payload);
    completedResponses.clear();
    int code = header->getCode();
    EV_INFO << "LwM2M client response id=" << id << " code=" << code << " session=" << peer.sessionId << endl;
    if (id == observerRegistration) {
        observerRegistration = 0;
        bool initial = observerLocation.empty();
        if (initial && code == COAP_CODE_CREATED)
            observerLocation = pathOf(header, COAP_OPT_LOCATION_PATH);
        if (observerLocation.empty() || (!initial && code != COAP_CODE_CHANGED)) {
            observerLocation.clear();
            secondary.observers.clear();
            observerRefresh = simTime() + ackTimeout;
        }
        else {
            simtime_t duration = number(objects.at("/1/1/1").value);
            observerExpiry = simTime() + duration;
            observerRefresh = observerExpiry - std::min(simtime_t(par("refreshMargin")), duration / 2);
        }
        wakeAt(observerRefresh);
        return;
    }
    if (id == firmwareId) {
        firmwareId = 0;
        if (code != COAP_CODE_CONTENT)
            firmwareState(0, 4);
        else
            completeDownload(payload);
        return;
    }
    if (id != registrationId)
        return;
    registrationId = 0;
    if (action == BOOTSTRAP) {
        if (code == COAP_CODE_CHANGED) {
            bootstrap = peer;
            staged.clear();
            bootstrapTimeout = simTime() + exchangeLifetime;
            wakeAt(bootstrapTimeout);
        }
        else
            scheduleRegistration(BOOTSTRAP, simTime() + ackTimeout);
        return;
    }
    if (action == DEREGISTER && code == COAP_CODE_DELETED) {
        clearRegistration();
        return;
    }
    if (action == REGISTER && code == COAP_CODE_CREATED && !pathOf(header, COAP_OPT_LOCATION_PATH).empty()) {
        management = peer;
        location = pathOf(header, COAP_OPT_LOCATION_PATH);
        ++registrations;
        if (objects.count("/1/1/0") && !observerRegistration && observerLocation.empty())
            observerRefresh = simTime();
        if (!started)
            initializeScript();
    }
    else if (action != UPDATE || code != COAP_CODE_CHANGED) {
        clearRegistration();
        scheduleRegistration(REGISTER, code == COAP_CODE_NOT_FOUND ? simTime() : simTime() + ackTimeout);
        return;
    }
    expiry = simTime() + advertisedLifetime;
    if (advertisedLifetime != lifetime() || advertisedLinks != links())
        scheduleRegistration(UPDATE, simTime());
    else if (par("autoRefresh").boolValue()) {
        simtime_t margin = par("refreshMargin");
        scheduleRegistration(UPDATE, expiry - std::min(margin, SimTime(advertisedLifetime) / 2));
    }
    wakeAt(simTime());
}

void LwM2mClient::onRequestFailed(uint64_t id, const char *reason, uint8_t code)
{
    CoapClient::onRequestFailed(id, reason, code);
    if (id == observerRegistration) {
        observerRegistration = 0;
        observerLocation.clear();
        secondary.observers.clear();
        observerRefresh = simTime() + ackTimeout;
        wakeAt(observerRefresh);
    }
    if (id == registrationId) {
        registrationId = 0;
        clearRegistration();
        scheduleRegistration(provisioned ? REGISTER : BOOTSTRAP, simTime() + ackTimeout);
    }
    if (id == firmwareId) {
        firmwareId = 0;
        firmwareState(0, 4);
    }
}

void LwM2mClient::advance()
{
    auto now = simTime();
    if (sleep <= now) {
        sleep = never;
        offline = true;
        EV_INFO << "LwM2M device offline at=" << now << endl;
    }
    if (expiry <= now) {
        // Keep only the stale URI for the explicit late-wake experiment.
        expiry = never;
        primary.observers.clear();
        delayed.clear();
        if (wake == never || registrationId)
            location.clear();
    }
    if (bootstrapTimeout <= now) {
        staged.clear();
        bootstrapTimeout = never;
        scheduleRegistration(BOOTSTRAP, now);
    }
    if (uploadExpiry <= now) {
        package.clear();
        uploadExpiry = never;
        firmwareState(0, 4);
    }
    if (install <= now) {
        install = never;
        if (par("failInstall").boolValue())
            firmwareState(0, 8);
        else {
            change("/3/0/3", "2.0");
            firmwareState(0, 1);
            clearRegistration();
            scheduleRegistration(REGISTER, now);
        }
    }
    if (!registrationId) {
        if (deregister <= now && registered()) {
            deregister = never;
            scheduleRegistration(DEREGISTER, now);
        }
        else if (wake <= now) {
            wake = never;
            scheduleRegistration(location.empty() ? REGISTER : UPDATE, now);
        }
        if (refresh <= now)
            requestRegistration();
    }
    if (observerExpiry <= now) {
        observerExpiry = never;
        observerLocation.clear();
        secondary.observers.clear();
    }
    if (observerRefresh <= now && !observerRegistration)
        registerObserver();
    if (!observerLocation.empty())
        report(observerPeer, secondary);
    wakeAt(observerRefresh);
    wakeAt(observerExpiry);
    while (!samples.empty() && samples.begin()->first <= now) {
        auto level = samples.begin()->second;
        samples.erase(samples.begin());
        EV_INFO << "LwM2M sample battery=" << level << " at=" << now << endl;
        change("/3/0/9", std::to_string(level));
    }
    if (registered() && sendReport <= now) {
        sendReport = never;
        if (objects.at("/1/0/23").value == "0")
            submitCoapRequest(management.address, peerPort, COAP_CODE_POST, true, "/dp",
                    encodeSenml({{"/3/0/9", objects.at("/3/0/9")}}), SENML);
    }
    if (registered() && !offline) {
        while (!delayed.empty() && delayed.begin()->first <= now) {
            auto& item = delayed.begin()->second;
            respond(management, item.request, COAP_CODE_CONTENT, item.payload, item.format, "", -1, true);
            delayed.erase(delayed.begin());
        }
        if (!delayed.empty())
            wakeAt(delayed.begin()->first);
        report(management, primary);
    }
    for (auto deadline : {sleep, expiry, install, bootstrapTimeout})
        wakeAt(deadline);
    if (!registrationId) {
        wakeAt(refresh);
        wakeAt(wake);
        if (registered())
            wakeAt(deregister);
    }
    if (registered())
        wakeAt(sendReport);
    if (!samples.empty())
        wakeAt(samples.begin()->first);
}

void LwM2mClient::handleInboundRequest(const Peer& peer, bool multicast, const Header& header, const Bytes& payload)
{
    if (multicast || offline)
        return;
    if (!provisioned && bootstrapTimeout != never && simTime() < bootstrapTimeout && peer == bootstrap)
        return provision(header, payload);
    if (!observerLocation.empty() && observerExpiry > simTime() && peer == observerPeer)
        return manage(peer, header, payload);
    if (!registered() || peer != management)
        return respond(peer, header, COAP_CODE_FORBIDDEN);
    manage(peer, header, payload);
}

void LwM2mClient::finish()
{
    CoapClient::finish();
    recordScalar("registrationsCreated", registrations);
    recordScalar("localExecutions", executionCount);
    recordScalar("notificationsSent", notificationCount);
    recordScalar("firmwareState", number(objects.at("/5/0/3").value));
    recordScalar("updateResult", number(objects.at("/5/0/5").value));
}

} // namespace inet::lwm2m
