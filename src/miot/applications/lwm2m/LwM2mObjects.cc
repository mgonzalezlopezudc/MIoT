// SPDX-License-Identifier: LGPL-3.0-or-later

#include "LwM2mClient.h"

namespace inet::lwm2m {

static bool containsPath(const std::string& base, const std::string& path)
{
    return base == path || path.find(base + "/") == 0;
}

static void addTestInstance(Records& values, const std::string& path)
{
    values[path + "/0"] = {Resource::INTEGER, "0", true};
    values[path + "/1"] = {Resource::EXECUTE, ""};
    values[path + "/2"] = {Resource::BINARY, "", true};
}

void LwM2mClient::configureObjects()
{
    provisioned = par("bootstrapAddress").stdstringValue().empty();
    auto sid = par("shortServerId").intValue();
    if (provisioned && (peerAddressStr.empty() || sid < 1 || sid > 65534 || sid != par("securityServerId").intValue()))
        throw cRuntimeError("Factory Security and Server objects must identify the same configured server");
    objects = {
        {"/3/0/0", {Resource::STRING, par("manufacturer").stdstringValue()}},
        {"/3/0/3", {Resource::STRING, "1.0"}},
        {"/3/0/4", {Resource::EXECUTE, ""}},
        {"/3/0/6/0", {Resource::INTEGER, "1"}},
        {"/3/0/9", {Resource::INTEGER, "95"}},
        {"/3/0/11/0", {Resource::INTEGER, "0"}},
        {"/3/0/16", {Resource::STRING, "U"}},
        {"/5/0/0", {Resource::BINARY, "", true}},
        {"/5/0/1", {Resource::STRING, "", true}},
        {"/5/0/2", {Resource::EXECUTE, ""}},
        {"/5/0/3", {Resource::INTEGER, "0"}},
        {"/5/0/5", {Resource::INTEGER, "0"}},
        {"/5/0/9", {Resource::INTEGER, "2"}},
        {"/5/0/10", {Resource::EXECUTE, ""}}
    };
    addTestInstance(objects, "/33600/0");
    if (provisioned) {
        objects["/0/0/0"] = {Resource::STRING, std::string(isDtlsMode() ? "coaps://" : "coap://") + peerAddressStr + ":" + std::to_string(peerPort)};
        objects["/0/0/1"] = {Resource::BOOLEAN, "0"};
        objects["/0/0/2"] = {Resource::INTEGER, isDtlsMode() ? "0" : "3"};
        for (auto key : {"/0/0/3", "/0/0/4", "/0/0/5"})
            objects[key] = {Resource::BINARY, ""};
        objects["/0/0/10"] = {Resource::INTEGER, std::to_string(sid)};
        objects["/1/0/0"] = {Resource::INTEGER, std::to_string(sid)};
        objects["/1/0/1"] = {Resource::INTEGER, std::to_string(par("lifetime").intValue()), true};
        objects["/1/0/6"] = {Resource::BOOLEAN, "0", true};
        objects["/1/0/7"] = {Resource::STRING, "U", true};
        objects["/1/0/8"] = {Resource::EXECUTE, ""};
        objects["/1/0/23"] = {Resource::BOOLEAN, "0", true};
        auto address = par("observerAddress").stdstringValue();
        if (!address.empty()) {
            auto observer = par("observerServerId").intValue();
            if (observer == sid || observer < 1 || observer > 65534 || address == peerAddressStr ||
                    isDtlsMode() || par("queueMode").boolValue() || par("readDelay").doubleValue() > 0)
                throw cRuntimeError("A distinct observer account requires an always-reachable UDP client with immediate Reads");
            objects["/0/1/0"] = {Resource::STRING, "coap://" + address + ":" + std::to_string(peerPort)};
            objects["/0/1/10"] = {Resource::INTEGER, std::to_string(observer)};
            objects["/1/1/0"] = {Resource::INTEGER, std::to_string(observer)};
            for (int id = 1; id <= 5; ++id)
                objects["/0/1/" + std::to_string(id)] = objects.at("/0/0/" + std::to_string(id));
            for (int id : {1, 6, 7, 8, 23})
                objects["/1/1/" + std::to_string(id)] = objects.at("/1/0/" + std::to_string(id));
            objects["/2/0/0"] = {Resource::INTEGER, "3"};
            objects["/2/0/1"] = {Resource::INTEGER, "0"};
            objects["/2/0/2/" + std::to_string(observer)] = {Resource::INTEGER, "1"};
            objects["/2/0/3"] = {Resource::INTEGER, std::to_string(sid)};
        }
    }
}

int LwM2mClient::Reporting::setting(std::string path, const std::string& name, int fallback) const
{
    while (!path.empty()) {
        auto it = attributes.find(path);
        if (it != attributes.end() && it->second.count(name))
            return number(it->second.at(name));
        path.resize(path.rfind('/'));
    }
    return fallback;
}

void LwM2mClient::change(const std::string& path, const std::string& value)
{
    auto& old = objects.at(path).value;
    if (old == value)
        return;
    for (auto *state : {&primary, &secondary}) {
        auto it = state->observers.find(path);
        if (it == state->observers.end())
            continue;
        auto& obs = it->second;
        int previous = number(old), current = number(value);
        int lt = state->setting(path, "lt"), gt = state->setting(path, "gt"), step = state->setting(path, "st");
        if ((lt < 0 && gt < 0 && step < 0) || (lt >= 0 && (previous < lt) != (current < lt)) ||
                (gt >= 0 && (previous > gt) != (current > gt)) ||
                (step >= 0 && std::abs(number(obs.reported) - current) >= step)) {
            obs.pending = true;
            wakeAt(simTime());
        }
    }
    old = value;
}

void LwM2mClient::report(const Peer& peer, Reporting& state)
{
    for (auto& [path, obs] : state.observers) {
        int minimum = state.setting(path, "pmin", 0), maximum = state.setting(path, "pmax", 0);
        simtime_t deadline = obs.pending ? obs.last + minimum : never;
        if (maximum > 0 && maximum >= minimum)
            deadline = std::min(deadline, obs.last + maximum);
        if (deadline > simTime()) {
            wakeAt(deadline);
            continue;
        }
        obs.last = simTime();
        obs.pending = false;
        obs.reported = objects.at(path).value;
        obs.sequence = (obs.sequence + 1) & 0xffffff;
        ++notificationCount;
        EV_INFO << "LwM2M Notify sent path=" << path << " value=" << obs.reported << " at=" << simTime() << endl;
        respond(peer, obs.request, COAP_CODE_CONTENT, bytes(obs.reported), TEXT, "", obs.sequence, true);
        if (maximum > 0 && maximum >= minimum)
            wakeAt(simTime() + maximum);
    }
}

void LwM2mClient::writeAttributes(const Peer& peer, Header req, const std::string& path, const Query& query)
{
    auto& attributes = (peer == management ? primary : secondary).attributes;
    auto copy = attributes;
    auto& updated = copy[path];
    for (const auto& [key, value] : query) {
        bool numeric = key == "gt" || key == "lt" || key == "st";
        if ((numeric && (!objects.count(path) || objects.at(path).type != Resource::INTEGER)) ||
                (!numeric && key != "pmin" && key != "pmax") || (!value.empty() && number(value) < 0))
            return respond(peer, req, COAP_CODE_BAD_REQUEST);
        if (value.empty())
            updated.erase(key);
        else
            updated[key] = value;
    }
    if (updated.count("lt") && updated.count("gt")) {
        int64_t step = updated.count("st") ? number(updated.at("st")) : 0;
        if (number(updated.at("lt")) + 2 * step >= number(updated.at("gt")))
            return respond(peer, req, COAP_CODE_BAD_REQUEST);
    }
    attributes.swap(copy);
    wakeAt(simTime());
    respond(peer, req, COAP_CODE_CHANGED);
}

void LwM2mClient::read(const Peer& peer, Header req, const std::string& path)
{
    auto& state = peer == management ? primary : secondary;
    auto& attributes = state.attributes;
    auto& observers = state.observers;
    int accept = option(req, COAP_OPT_ACCEPT);
    int observe = option(req, COAP_OPT_OBSERVE);
    if (accept == LINK) {
        std::string result;
        auto appendLink = [&](const std::string& name) {
            result += (result.empty() ? "<" : ",<") + name + ">";
            if (attributes.count(name))
                for (const auto& [key, value] : attributes.at(name))
                    result += ";" + key + "=" + value;
        };
        appendLink(path);
        for (const auto& [key, resource] : objects)
            if (key != path && containsPath(path, key))
                appendLink(key);
        return respond(peer, req, COAP_CODE_CONTENT, bytes(result), LINK);
    }

    auto it = objects.find(path);
    if (path == "/5/0/0" || (it != objects.end() && it->second.type == Resource::EXECUTE))
        return respond(peer, req, COAP_CODE_METHOD_NOT_ALLOWED);
    int format = it == objects.end() ? SENML : it->second.type == Resource::BINARY ? OPAQUE : TEXT;
    if (accept == SENML)
        format = SENML;
    if (accept != -1 && format != accept)
        return respond(peer, req, COAP_CODE_NOT_ACCEPTABLE);
    Bytes body;
    if (format == SENML) {
        Records records;
        for (const auto& [key, resource] : objects)
            if (containsPath(path, key) && resource.type != Resource::EXECUTE && key != "/5/0/0")
                records.emplace(key, resource);
        body = encodeSenml(records);
    }
    else
        body = bytes(it->second.value);
    if (observe == 0) {
        if (format != TEXT || (!observers.count(path) && observers.size() >= size_t(maxObservers)))
            return respond(peer, req, COAP_CODE_SERVICE_UNAVAILABLE);
        observers[path] = {req, simTime(), it->second.value};
        wakeAt(simTime());
        return respond(peer, req, COAP_CODE_CONTENT, body, format, "", 0);
    }
    if (observe == 1) {
        if (observers.count(path) && tokenOf(observers.at(path).request) == tokenOf(req))
            observers.erase(path);
    }
    else if (observe != -1)
        return respond(peer, req, COAP_CODE_BAD_OPTION);
    simtime_t delay = par("readDelay");
    if (delay > SIMTIME_ZERO && req->getMessageType() == COAP_TYPE_CON) {
        sendEmptyMessageAndCacheDuplicate(COAP_TYPE_ACK, req->getMessageId(), peer);
        delayed.emplace(simTime() + delay, DelayedRead{req, body, format});
        wakeAt(simTime() + delay);
        return;
    }
    respond(peer, req, COAP_CODE_CONTENT, body, format);
}

void LwM2mClient::write(Header req, const std::string& path, const Bytes& payload)
{
    int format = option(req, COAP_OPT_CONTENT_FORMAT);
    auto ids = numericPath(path);
    bool create = ids.size() == 1;
    auto target = path;
    Records stagedObjects;
    if (create || ids.size() == 2) {
        if (ids[0] != 33600 || (create && req->getCode() != COAP_CODE_POST))
            return respond(management, req, COAP_CODE_METHOD_NOT_ALLOWED);
        if (format != SENML && !(create && payload.empty()))
            return respond(management, req, COAP_CODE_UNSUPPORTED_CONTENT_FORMAT);
        if (!payload.empty() && !decodeSenml(payload, stagedObjects))
            return respond(management, req, COAP_CODE_BAD_REQUEST);
        if (create) {
            int instance = 0;
            if (stagedObjects.empty()) {
                while (instance < 65535 && objects.count(path + "/" + std::to_string(instance) + "/0"))
                    ++instance;
            }
            else
                instance = numericPath(stagedObjects.begin()->first)[1];
            target += "/" + std::to_string(instance);
            if (instance >= 65535 || objects.count(target + "/0"))
                return respond(management, req, COAP_CODE_BAD_REQUEST);
        }
        Records values;
        addTestInstance(values, target);
        for (const auto& [name, field] : stagedObjects)
            if (!values.count(name) || !values.at(name).writable || values.at(name).type != field.type)
                return respond(management, req, COAP_CODE_BAD_REQUEST);
        if (create)
            objects.insert(values.begin(), values.end());
        for (const auto& [name, field] : values) {
            if (stagedObjects.count(name))
                change(name, stagedObjects.at(name).value);
            else if (req->getCode() == COAP_CODE_PUT && field.writable)
                change(name, field.value);
        }
        if (create && !registrationId)
            scheduleRegistration(UPDATE, simTime());
        return respond(management, req, create ? COAP_CODE_CREATED : COAP_CODE_CHANGED, {}, -1, create ? target : "");
    }
    if (!objects.count(path) || !objects.at(path).writable)
        return respond(management, req, COAP_CODE_METHOD_NOT_ALLOWED);
    const auto& field = objects.at(path);
    std::string value = asString(payload);
    if (format == SENML) {
        if (!decodeSenml(payload, stagedObjects) || stagedObjects.size() != 1 || !stagedObjects.count(path) ||
                stagedObjects.at(path).type != field.type)
            return respond(management, req, COAP_CODE_BAD_REQUEST);
        value = stagedObjects.at(path).value;
    }
    else if (format != (field.type == Resource::BINARY ? OPAQUE : TEXT) && !(payload.empty() && path == "/5/0/1"))
        return respond(management, req, COAP_CODE_UNSUPPORTED_CONTENT_FORMAT);
    if ((field.type == Resource::INTEGER && number(value) < 0) ||
            (field.type == Resource::BOOLEAN && value != "0" && value != "1") ||
            (path == "/1/0/1" && number(value) < 1) || (path == "/1/0/7" && value != "U") ||
            (path == "/5/0/1" && value.size() > 255))
        return respond(management, req, COAP_CODE_BAD_REQUEST);
    if (path == "/5/0/1" && !value.empty() && objects.at("/5/0/3").value != "0")
        return respond(management, req, COAP_CODE_METHOD_NOT_ALLOWED);
    change(path, value);
    respond(management, req, COAP_CODE_CHANGED);
    if (path == "/1/0/1" && !registrationId)
        scheduleRegistration(UPDATE, simTime());
    if (path == "/5/0/1")
        download(value);
}

void LwM2mClient::manage(const Peer& peer, Header req, const Bytes& payload)
{
    auto path = pathOf(req);
    auto ids = numericPath(path);
    Query query;
    if (ids.empty() || !parseQuery(req, query))
        return respond(peer, req, COAP_CODE_BAD_REQUEST);
    if (ids[0] == 0)
        return respond(peer, req, COAP_CODE_FORBIDDEN);
    if (peer == observerPeer) {
        auto acl = "/2/0/2/" + objects.at("/1/1/0").value;
        bool canRead = (number(objects.at(acl).value) & 1) != 0;
        if (!canRead || ids[0] != 3 || (req->getCode() != COAP_CODE_GET &&
                !(req->getCode() == COAP_CODE_PUT && !query.empty() && payload.empty())))
            return respond(peer, req, COAP_CODE_FORBIDDEN);
    }
    else if (containsPath("/1/1", path) || (path == "/1" && objects.count("/1/1/0")))
        return respond(peer, req, COAP_CODE_FORBIDDEN);
    bool exists = path == "/33600" || std::any_of(objects.begin(), objects.end(),
            [&](const auto& entry) { return containsPath(path, entry.first); });
    if (!exists)
        return respond(peer, req, COAP_CODE_NOT_FOUND);
    int method = req->getCode();
    if (!query.empty()) {
        if (method != COAP_CODE_PUT || !payload.empty())
            return respond(peer, req, COAP_CODE_BAD_REQUEST);
        return writeAttributes(peer, req, path, query);
    }
    if (method == COAP_CODE_PUT && path == "/5/0/0")
        return receivePackage(req, payload);
    if (option(req, COAP_OPT_BLOCK1) != -1)
        return respond(peer, req, COAP_CODE_BAD_OPTION);
    if (method == COAP_CODE_GET)
        return read(peer, req, path);
    if (method == COAP_CODE_PUT || (method == COAP_CODE_POST && ids.size() <= 2))
        return write(req, path, payload);
    if (method == COAP_CODE_DELETE && ids.size() == 2 && ids[0] == 33600) {
        for (auto it = objects.begin(); it != objects.end(); ) {
            if (!containsPath(path, it->first)) {
                ++it;
                continue;
            }
            if (primary.observers.count(it->first)) {
                respond(peer, primary.observers.at(it->first).request, COAP_CODE_NOT_FOUND, {}, -1, "", -1, true);
                primary.observers.erase(it->first);
            }
            primary.attributes.erase(it->first);
            it = objects.erase(it);
        }
        primary.attributes.erase(path);
        if (!registrationId)
            scheduleRegistration(UPDATE, simTime());
        return respond(peer, req, COAP_CODE_DELETED);
    }
    if (method != COAP_CODE_POST || ids.size() != 3 || !objects.count(path) || objects.at(path).type != Resource::EXECUTE)
        return respond(peer, req, COAP_CODE_METHOD_NOT_ALLOWED);
    if (!payload.empty())
        return respond(peer, req, COAP_CODE_BAD_REQUEST);
    if (path == "/1/0/8" || path == "/3/0/4") {
        if (registrationId)
            return respond(peer, req, COAP_CODE_SERVICE_UNAVAILABLE);
        scheduleRegistration(path == "/1/0/8" ? UPDATE : REGISTER, simTime());
    }
    else if (path == "/5/0/2") {
        if (objects.at("/5/0/3").value != "2")
            return respond(peer, req, COAP_CODE_METHOD_NOT_ALLOWED);
        firmwareState(3, 0);
        install = simTime() + simtime_t(par("installTime"));
        wakeAt(install);
    }
    else if (path == "/5/0/10") {
        auto state = objects.at("/5/0/3").value;
        if (state != "1" && state != "2")
            return respond(peer, req, COAP_CODE_METHOD_NOT_ALLOWED);
        firmwareId = 0;
        firmwareState(0, 10);
    }
    else {
        ++executionCount;
        change(path.substr(0, path.rfind('/')) + "/0", "0");
    }
    respond(peer, req, COAP_CODE_CHANGED);
}

} // namespace inet::lwm2m
