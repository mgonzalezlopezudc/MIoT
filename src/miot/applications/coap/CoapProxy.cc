// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/coap/CoapProxy.h"
#include "miot/applications/coap/CoapClient.h"
#include "miot/applications/coap/CoapObservation.h"
#include "miot/applications/coap/CoapHeaderSerializer.h"
#include "inet/networklayer/common/L3AddressResolver.h"

namespace inet { namespace coap {
Define_Module(CoapProxy);

static std::vector<uint8_t> optionBytes(const CoapOption& option)
{
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < option.getValueArraySize(); ++i)
        bytes.push_back(option.getValue(i));
    return bytes;
}

static std::vector<uint8_t> validatorOf(const CoapHeader& header)
{
    for (size_t i = 0; i < header.getOptionsArraySize(); ++i)
        if (header.getOptions(i).getNumber() == COAP_OPT_ETAG)
            return optionBytes(header.getOptions(i));
    return {};
}

void CoapProxy::parseAndValidateParameters()
{
    CoapEndpointBase::parseAndValidateParameters();
    upstreamAddress = par("upstreamAddress").stdstringValue();
    upstreamPort = par("upstreamPort");
    forwardMode = par("forwardMode");
    cacheEnabled = par("cacheEnabled");
    maxCacheEntries = par("maxCacheEntries");
    if (isDtlsMode() || upstreamPort < 1 || upstreamPort > 65535 || maxCacheEntries < 0 || par("maxUploadClients").intValue() < 1 || (!forwardMode && upstreamAddress.empty()))
        throw cRuntimeError("Invalid CoapProxy configuration; UDP and a valid upstream are required");
}

void CoapProxy::respond(const Downstream& request, uint8_t code, const Ptr<const CoapHeader>& source,
        const std::vector<uint8_t>& payload, int64_t remainingAge)
{
    auto response = makeShared<CoapHeader>();
    response->setCode(code);
    response->setMessageType(request.confirmable ? COAP_TYPE_CON : COAP_TYPE_NON);
    response->setTokenArraySize(request.token.size());
    for (size_t i = 0; i < request.token.size(); ++i)
        response->setToken(i, request.token[i]);
    if (source != nullptr) {
        for (size_t i = 0; i < source->getOptionsArraySize(); ++i) {
            const auto& option = source->getOptions(i);
            if (option.getNumber() == COAP_OPT_MAX_AGE && remainingAge >= 0)
                continue;
            std::vector<uint8_t> value(option.getValueArraySize());
            for (size_t j = 0; j < value.size(); ++j) value[j] = option.getValue(j);
            addCoapOption(response, option.getNumber(), value);
        }
        if (remainingAge >= 0)
            addCoapOptionUint(response, COAP_OPT_MAX_AGE, remainingAge);
    }
    submitOutboundMessage(request.peer, false, request.confirmable, false, 0, request.token,
            "CoapProxyResponse", response, payload);
}

void CoapProxy::handleInboundRequest(const CoapPeerEndpoint& peer, bool multicast,
        const Ptr<const CoapHeader>& header, const std::vector<uint8_t>& payload)
{
    if (multicast)
        return;
    Downstream downstream;
    downstream.peer = peer;
    downstream.confirmable = header->getMessageType() == COAP_TYPE_CON;
    downstream.method = header->getCode();
    for (size_t i = 0; i < header->getTokenArraySize(); ++i)
        downstream.token.push_back(header->getToken(i));
    if (downstream.confirmable)
        sendEmptyMessageAndCacheDuplicate(COAP_TYPE_ACK, header->getMessageId(), peer);
    auto reject = [&](uint8_t code) { respond(downstream, code, nullptr, {}); };
    if (downstream.method < COAP_CODE_GET || downstream.method > COAP_CODE_DELETE) {
        reject(COAP_CODE_METHOD_NOT_ALLOWED);
        return;
    }
    if ((downstream.method == COAP_CODE_GET || downstream.method == COAP_CODE_DELETE) && !payload.empty()) {
        reject(COAP_CODE_BAD_REQUEST);
        return;
    }
    if (payload.size() > static_cast<size_t>(preferredBlockSize)) {
        reject(COAP_CODE_REQUEST_ENTITY_TOO_LARGE);
        return;
    }

    std::string proxyUri;
    std::vector<CoapOption> options;
    bool hasUriOption = false, block1 = false;
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == COAP_OPT_PROXY_URI) {
            if (!proxyUri.empty() || !opt.getValueArraySize()) {
                reject(COAP_CODE_BAD_OPTION);
                return;
            }
            for (size_t j = 0; j < opt.getValueArraySize(); ++j)
                proxyUri.push_back(opt.getValue(j));
        }
        else if (opt.getNumber() == COAP_OPT_URI_PATH || opt.getNumber() == COAP_OPT_URI_QUERY) {
            hasUriOption = true;
            options.push_back(opt);
        }
        else if (opt.getNumber() == COAP_OPT_OBSERVE) {
            uint32_t value;
            if (downstream.observe >= 0 || downstream.method != COAP_CODE_GET ||
                    !decodeCoapUintValue(opt, value, 3) || value > 1) {
                reject(COAP_CODE_BAD_OPTION);
                return;
            }
            downstream.observe = value;
            options.push_back(opt);
        }
        else if (opt.getNumber() == COAP_OPT_BLOCK1 || opt.getNumber() == COAP_OPT_BLOCK2 ||
                opt.getNumber() == COAP_OPT_SIZE1 || opt.getNumber() == COAP_OPT_SIZE2 ||
                opt.getNumber() == COAP_OPT_REQUEST_TAG) {
            block1 |= opt.getNumber() == COAP_OPT_BLOCK1;
            downstream.block = true;
            options.push_back(opt);
        }
        else if (opt.getNumber() == COAP_OPT_ACCEPT || opt.getNumber() == COAP_OPT_CONTENT_FORMAT)
            options.push_back(opt);
        else {
            reject(COAP_CODE_BAD_OPTION);
            return;
        }
    }
    std::string host = upstreamAddress;
    int port = upstreamPort;
    if (forwardMode) {
        if (proxyUri.empty() || hasUriOption) {
            reject(COAP_CODE_BAD_OPTION);
            return;
        }
        try {
            auto uri = CoapClient::parseCoapUri(proxyUri);
            if (!uri.hasAuthority || uri.host.empty()) {
                reject(COAP_CODE_BAD_OPTION);
                return;
            }
            host = uri.host;
            port = uri.port < 0 ? 5683 : uri.port;
            auto appendString = [&](uint16_t number, const std::string& value) {
                CoapOption option;
                option.setNumber(number);
                option.setValueArraySize(value.size());
                for (size_t i = 0; i < value.size(); ++i)
                    option.setValue(i, value[i]);
                options.push_back(option);
            };
            for (const auto& segment : uri.pathSegments)
                appendString(COAP_OPT_URI_PATH, segment);
            for (const auto& segment : uri.querySegments)
                appendString(COAP_OPT_URI_QUERY, segment);
        }
        catch (const cRuntimeError&) {
            reject(COAP_CODE_BAD_OPTION);
            return;
        }
    }
    else if (!proxyUri.empty()) {
        reject(COAP_CODE_BAD_OPTION);
        return;
    }
    if (port < 1 || port > 65535) {
        reject(COAP_CODE_BAD_OPTION);
        return;
    }
    L3Address address;
    if (!L3AddressResolver().tryResolve(host.c_str(), address) || address.isUnspecified() || address.isMulticast()) {
        reject(COAP_CODE_BAD_GATEWAY);
        return;
    }
    // RFC 9175 section 3.5.3. The origin only sees our UDP socket, so two
    // clients can otherwise overwrite one another's Block1 assembly. Preserve
    // all existing Request-Tags and append a separate endpoint discriminator.
    if (block1) {
        auto client = uploadClients.find(peer);
        if (client == uploadClients.end()) {
            if (uploadClients.size() >= size_t(par("maxUploadClients").intValue()) || nextUploadClient == UINT32_MAX) {
                reject(COAP_CODE_SERVICE_UNAVAILABLE);
                return;
            }
            client = uploadClients.emplace(peer, ++nextUploadClient).first;
        }
        CoapOption suffix;
        suffix.setNumber(COAP_OPT_REQUEST_TAG);
        auto bytes = encodeCoapUintValue(client->second);
        suffix.setValueArraySize(bytes.size());
        for (size_t i = 0; i < bytes.size(); ++i)
            suffix.setValue(i, bytes[i]);
        options.push_back(suffix);
    }
    downstream.key = host + "@" + address.str() + ":" + std::to_string(port);
    for (const auto& opt : options) {
        downstream.key += "/" + std::to_string(opt.getNumber()) + ":" + std::to_string(opt.getValueArraySize()) + ":";
        for (size_t j = 0; j < opt.getValueArraySize(); ++j)
            downstream.key.push_back(opt.getValue(j));
    }
    if (downstream.method == COAP_CODE_GET && !downstream.block && downstream.observe < 0) {
        auto hit = cache.find(downstream.key);
        if (hit != cache.end()) {
            if (simTime() < hit->second.expires) {
                auto age = (hit->second.expires - simTime()).inUnit(SIMTIME_S);
                respond(downstream, hit->second.header->getCode(), hit->second.header, hit->second.payload, age);
                return;
            }
            downstream.validator = validatorOf(*hit->second.header);
            if (downstream.validator.empty()) cache.erase(hit);
        }
    }
    else if (downstream.method != COAP_CODE_GET) {
        // Clear all variants, including aliases and concurrent reads. A later
        // response from an earlier GET cannot repopulate the invalidated cache.
        cache.clear();
        ++cacheGeneration;
    }
    downstream.cacheGeneration = cacheGeneration;
    std::vector<uint8_t> token;
    uint64_t id = 0;
    CoapPeerEndpoint upstream{address, port, 0};
    if (downstream.observe >= 0) {
        for (auto& [existingToken, sub] : observations)
            if (sub.peer == peer && sub.token == downstream.token && sub.upstream == upstream) {
                token = existingToken;
                break;
            }
    }
    if ((token.empty() && !allocateToken(token)) || !registerPendingRequest(upstream, false, true, downstream.method, token, id)) {
        reject(COAP_CODE_SERVICE_UNAVAILABLE);
        return;
    }
    auto out = makeShared<CoapHeader>();
    out->setCode(downstream.method);
    out->setMessageType(COAP_TYPE_CON);
    out->setTokenArraySize(token.size());
    for (size_t i = 0; i < token.size(); ++i)
        out->setToken(i, token[i]);
    if (forwardMode) {
        L3Address literal;
        if (!literal.tryParse(host.c_str()) || literal != address)
            addCoapOptionString(out, COAP_OPT_URI_HOST, host);
    }
    for (const auto& opt : options) {
        std::vector<uint8_t> value(opt.getValueArraySize());
        for (size_t j = 0; j < value.size(); ++j)
            value[j] = opt.getValue(j);
        addCoapOption(out, opt.getNumber(), value);
    }
    if (!downstream.validator.empty())
        addCoapOption(out, COAP_OPT_ETAG, downstream.validator);
    downstream.upstream = upstream;
    downstream.upstreamToken = token;
    requests[id] = downstream;
    if (!submitOutboundMessage(upstream, false, true, true, id, token, "CoapProxyRequest", out, payload)) {
        requests.erase(id);
        removePendingRequest(token);
        reject(COAP_CODE_SERVICE_UNAVAILABLE);
    }
}

void CoapProxy::onRequestCompleted(uint64_t id, const CoapPeerEndpoint&,
        const Ptr<const CoapHeader>& header, const std::vector<uint8_t>& payload)
{
    auto it = requests.find(id);
    if (it == requests.end())
        return;
    Downstream request = it->second;
    requests.erase(it);
    if (request.method != COAP_CODE_GET && getCoapCodeClass(header->getCode()) == 2) {
        cache.clear();
        ++cacheGeneration;
    }
    uint32_t maxAge = 60;
    bool block = request.block;
    bool observing = false;
    if (request.observe >= 0) observations.erase(request.upstreamToken);
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == COAP_OPT_MAX_AGE) {
            if (!decodeCoapUintValue(opt, maxAge)) {
                respond(request, COAP_CODE_BAD_GATEWAY, nullptr, {});
                return;
            }
        }
        else if (opt.getNumber() == COAP_OPT_OBSERVE) {
            if (observing || request.observe != 0 || !decodeCoapUintValue(opt, request.lastSerial, 3)) {
                respond(request, COAP_CODE_BAD_GATEWAY, nullptr, {});
                return;
            }
            observing = true;
        }
        else if (opt.getNumber() == COAP_OPT_BLOCK2 || opt.getNumber() == COAP_OPT_BLOCK1 ||
                opt.getNumber() == COAP_OPT_SIZE2 || opt.getNumber() == COAP_OPT_SIZE1)
            block = true;
        else if (opt.getNumber() != COAP_OPT_CONTENT_FORMAT && opt.getNumber() != COAP_OPT_ETAG &&
                opt.getNumber() != COAP_OPT_LOCATION_PATH && opt.getNumber() != COAP_OPT_LOCATION_QUERY) {
            respond(request, COAP_CODE_BAD_GATEWAY, nullptr, {});
            return;
        }
    }
    if (observing && getCoapCodeClass(header->getCode()) == 2) {
        request.lastNotification = simTime();
        observations[request.upstreamToken] = request;
    }
    if (header->getCode() == COAP_CODE_VALID) {
        auto cached = cache.find(request.key);
        if (request.validator.empty() || cached == cache.end() ||
                request.cacheGeneration != cacheGeneration || request.validator != validatorOf(*header) ||
                request.validator != validatorOf(*cached->second.header)) {
            respond(request, COAP_CODE_BAD_GATEWAY, nullptr, {});
            return;
        }
        cached->second.expires = simTime() + SimTime(maxAge, SIMTIME_S);
        EV_INFO << "Proxy revalidated cached representation" << endl;
        respond(request, COAP_CODE_CONTENT, cached->second.header, cached->second.payload, maxAge);
        return;
    }
    if (!block && request.observe < 0 && request.method == COAP_CODE_GET && request.cacheGeneration == cacheGeneration &&
            cacheEnabled && maxCacheEntries > 0 && maxAge > 0 && header->getCode() == COAP_CODE_CONTENT) {
        if (cache.size() >= static_cast<size_t>(maxCacheEntries))
            cache.erase(cache.begin());
        cache[request.key] = {header, payload, simTime() + SimTime(maxAge, SIMTIME_S)};
    }
    respond(request, header->getCode(), header, payload);
}

bool CoapProxy::handleUnsolicitedResponse(const CoapPeerEndpoint& peer, bool multicast,
        const Ptr<const CoapHeader>& header, const std::vector<uint8_t>& payload)
{
    std::vector<uint8_t> token;
    for (size_t i = 0; i < header->getTokenArraySize(); ++i) token.push_back(header->getToken(i));
    auto it = observations.find(token);
    if (multicast || it == observations.end() || it->second.upstream != peer)
        return false;
    auto& sub = it->second;
    uint32_t serial = 0;
    bool notification = false;
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == COAP_OPT_OBSERVE) {
            if (notification || !decodeCoapUintValue(opt, serial, 3)) return false;
            notification = true;
        }
    }
    if (header->getMessageType() == COAP_TYPE_CON)
        sendEmptyMessageAndCacheDuplicate(COAP_TYPE_ACK, header->getMessageId(), peer);
    if (notification && !observe::isObserveOrderNewer(sub.lastSerial, sub.lastNotification, serial, simTime()))
        return true;
    sub.lastSerial = serial;
    sub.lastNotification = simTime();
    cache.clear();
    ++cacheGeneration;
    respond(sub, header->getCode(), header, payload);
    if (!notification || getCoapCodeClass(header->getCode()) != 2) observations.erase(it);
    return true;
}

void CoapProxy::onRequestFailed(uint64_t id, const char *, uint8_t)
{
    auto it = requests.find(id);
    if (it != requests.end()) {
        auto request = it->second;
        requests.erase(it);
        respond(request, COAP_CODE_GATEWAY_TIMEOUT, nullptr, {});
    }
}

void CoapProxy::onRequestAborted(uint64_t id) { requests.erase(id); }
void CoapProxy::onEndpointStop() { requests.clear(); cache.clear(); observations.clear(); uploadClients.clear(); }
void CoapProxy::onEndpointCrash() { requests.clear(); cache.clear(); observations.clear(); uploadClients.clear(); }
}}
