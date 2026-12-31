// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/coap/CoapResourceDirectory.h"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <set>
#include <sstream>

#include "inet/networklayer/contract/ipv6/Ipv6Address.h"

#include "miot/applications/coap/CoapHeaderSerializer.h"

namespace inet {
namespace coap {

Define_Module(CoapResourceDirectory);

static bool matches(const std::string& value, const std::string& pattern)
{
    if (pattern.empty()) return true;
    if (pattern.back() != '*') return value == pattern;
    return value.compare(0, pattern.size() - 1, pattern, 0, pattern.size() - 1) == 0;
}

static bool matchesTerm(const std::string& terms, const std::string& pattern)
{
    if (pattern.empty()) return true;
    std::istringstream input(terms);
    for (std::string term; input >> term; )
        if (matches(term, pattern)) return true;
    return false;
}

// This profile accepts an authority only. Root-relative paths then need
// no path merging when the endpoint changes its base (RFC 9176 §5.3.1).
static bool validBase(const std::string& base)
{
    auto scheme = base.find("://");
    if (scheme == std::string::npos || (base.substr(0, scheme) != "coap" && base.substr(0, scheme) != "coaps"))
        return false;
    auto authority = base.substr(scheme + 3);
    if (authority.empty())
        return false;
    auto port = authority.find(':');
    if (authority.front() == '[') {
        auto end = authority.find(']');
        Ipv6Address address;
        if (end == std::string::npos || !address.tryParse(authority.substr(1, end - 1).c_str()) || address.isLinkLocal())
            return false;
        port = end + 1;
    }
    else {
        auto host = authority.substr(0, port);
        if (host.empty() || host.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._") != std::string::npos)
            return false;
    }
    if (port == std::string::npos || port == authority.size())
        return true;
    auto number = authority.substr(port + 1);
    return authority[port] == ':' && !number.empty() && number.size() <= 5 &&
            number.find_first_not_of("0123456789") == std::string::npos && std::stoi(number) <= 65535;
}

static std::string peerBase(const CoapPeerEndpoint& peer)
{
    auto host = peer.address.str();
    if (peer.address.getType() == L3Address::IPv6)
        host = "[" + host + "]";
    auto port = peer.port == (peer.sessionId ? 5684 : 5683) ? "" : ":" + std::to_string(peer.port);
    return (peer.sessionId ? "coaps://" : "coap://") + host + port;
}

static bool extraAttribute(const std::string& key, const std::string& value)
{
    // Defined selectors and singleton parameters must never fall through
    // as extensions on a duplicate or in the wrong interface.
    static const std::set<std::string> reserved = {
        "ep", "d", "lt", "base", "page", "count", "href", "rt", "if", "anchor", "rel", "ct", "obs", "title"
    };
    return !key.empty() && !reserved.count(key) &&
            key.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._~") == std::string::npos &&
            !value.empty() && std::none_of(value.begin(), value.end(), [](unsigned char ch) {
                return ch < 32 || ch == 127 || ch == '"' || ch == '\\';
            });
}

void CoapResourceDirectory::parseAndValidateParameters()
{
    CoapServer::parseAndValidateParameters();
    maxRegistrations = par("maxRegistrations");
    maxRegistrationBytes = par("maxRegistrationBytes");
    if (maxRegistrations < 1 || maxRegistrationBytes < 1)
        throw cRuntimeError("Directory limits must be positive");
}

void CoapResourceDirectory::onEndpointStop()
{
    registrations.clear();
    CoapServer::onEndpointStop();
}

void CoapResourceDirectory::onEndpointCrash()
{
    registrations.clear();
    CoapServer::onEndpointCrash();
}

void CoapResourceDirectory::handleInboundRequest(const CoapPeerEndpoint& peer, bool multicast,
        const Ptr<const CoapHeader>& request, const std::vector<uint8_t>& payload)
{
    if (multicast)
        return;
    for (auto it = registrations.begin(); it != registrations.end(); ) {
        if (it->second.expires <= simTime())
            it = registrations.erase(it);
        else
            ++it;
    }
    const auto path = extractPathFromHeader(*request);
    const auto method = request->getCode();
    const bool con = request->getMessageType() == COAP_TYPE_CON;
    auto response = makeShared<CoapHeader>();
    std::vector<uint8_t> body;
    auto reply = [&](uint8_t code) {
        sendResponsePacket(peer, con, request->getMessageId(), request, code, response, body);
    };
    std::string endpoint, discoveryType, resourceType, base, sector, target, interfaceName;
    bool lookup = path == "rd-lookup/res" || path == "rd-lookup/ep";
    bool update = path.compare(0, 3, "rd/") == 0 && method == COAP_CODE_POST;
    bool registration = path == "rd" && method == COAP_CODE_POST;
    Attributes attributes;
    int page = -1, count = -1;
    uint32_t lifetime = 90000;
    bool hasLifetime = false, hasFormat = false, bad = false;
    for (size_t i = 0; i < request->getOptionsArraySize(); ++i) {
        const auto& opt = request->getOptions(i);
        std::string value;
        for (size_t j = 0; j < opt.getValueArraySize(); ++j)
            value.push_back(opt.getValue(j));
        if (opt.getNumber() == COAP_OPT_URI_QUERY) {
            if (path == ".well-known/core" && value.compare(0, 3, "rt=") == 0 &&
                    discoveryType.empty() && value.size() > 3)
                discoveryType = value.substr(3);
            else if (lookup && value.compare(0, 3, "rt=") == 0 && value.size() > 3 && resourceType.empty())
                resourceType = value.substr(3);
            else if ((lookup || path == "rd") && value.compare(0, 2, "d=") == 0 && value.size() > 2 && sector.empty())
                sector = value.substr(2);
            else if (lookup && value.compare(0, 5, "href=") == 0 && value.size() > 5 && target.empty())
                target = value.substr(5);
            else if (lookup && value.compare(0, 3, "if=") == 0 && value.size() > 3 && interfaceName.empty())
                interfaceName = value.substr(3);
            else if ((registration || update || lookup) && value.compare(0, 5, "base=") == 0 &&
                    base.empty() && value.size() > 5)
                base = value.substr(5);
            else if (lookup && (value.compare(0, 5, "page=") == 0 || value.compare(0, 6, "count=") == 0)) {
                bool isPage = value.front() == 'p';
                int& field = isPage ? page : count;
                auto number = value.substr(isPage ? 5 : 6);
                if (field >= 0 || number.empty() || number.size() > 8 ||
                        number.find_first_not_of("0123456789") != std::string::npos)
                    bad = true;
                else field = std::stoi(number);
            }
            else if (value.compare(0, 3, "ep=") == 0 && endpoint.empty() && value.size() > 3)
                endpoint = value.substr(3);
            else if (value.compare(0, 3, "lt=") == 0 && !hasLifetime) {
                auto text = value.substr(3);
                char *end = nullptr;
                unsigned long number = std::strtoul(text.c_str(), &end, 10);
                if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos ||
                        *end || number == 0 || number > std::numeric_limits<uint32_t>::max())
                    bad = true;
                else {
                    lifetime = static_cast<uint32_t>(number);
                    hasLifetime = true;
                }
            }
            else if (lookup || registration || update) {
                auto split = value.find('=');
                auto key = value.substr(0, split);
                auto item = split == std::string::npos ? "" : value.substr(split + 1);
                if (extraAttribute(key, item))
                    attributes[key].push_back(item);
                else
                    bad = true;
            }
            else
                bad = true;
        }
        else if (opt.getNumber() == COAP_OPT_CONTENT_FORMAT) {
            uint32_t format = 0;
            if (hasFormat || !decodeCoapUintValue(opt, format, 2) || format != 40)
                bad = true;
            else
                hasFormat = true;
        }
        else if (opt.getNumber() != COAP_OPT_URI_PATH)
            bad = true;
    }
    if (bad) {
        reply(COAP_CODE_BAD_OPTION);
        return;
    }
    if (path == ".well-known/core" && method == COAP_CODE_GET) {
        if (!endpoint.empty() || hasLifetime || hasFormat || !payload.empty()) {
            reply(COAP_CODE_BAD_REQUEST);
            return;
        }
        std::string links;
        auto advertise = [&](const std::string& uri, const std::string& type) {
            if (!discoveryType.empty() && discoveryType != type &&
                    !(discoveryType.back() == '*' && type.compare(0, discoveryType.size() - 1,
                        discoveryType, 0, discoveryType.size() - 1) == 0))
                return;
            if (!links.empty()) links += ",";
            links += "<" + uri + ">;rt=" + type + ";ct=40";
        };
        advertise("/rd", "core.rd");
        advertise("/rd-lookup/res", "core.rd-lookup-res");
        advertise("/rd-lookup/ep", "core.rd-lookup-ep");
        body.assign(links.begin(), links.end());
        addCoapOptionUint(response, COAP_OPT_CONTENT_FORMAT, 40);
        reply(COAP_CODE_CONTENT);
        return;
    }
    if (lookup && method == COAP_CODE_GET) {
        if (hasLifetime || hasFormat || !payload.empty()) {
            reply(COAP_CODE_BAD_REQUEST);
            return;
        }
        if (count == 0 || (page >= 0 && count < 0)) {
            reply(COAP_CODE_BAD_REQUEST);
            return;
        }
        int64_t first = int64_t(std::max(page, 0)) * std::max(count, 0);
        int64_t index = 0;
        auto appendLink = [&](const std::string& link) {
            auto current = index++;
            if (current < first || (count > 0 && current >= first + count)) return;
            if (!body.empty()) body.push_back(',');
            body.insert(body.end(), link.begin(), link.end());
        };
        for (const auto& [id, entry] : registrations) {
            if (!matches(entry.endpoint, endpoint) || !matches(entry.sector, sector) || !matches(entry.base, base))
                continue;
            bool selected = true;
            for (const auto& [key, patterns] : attributes) {
                auto stored = entry.attributes.find(key);
                for (const auto& pattern : patterns)
                    if (stored == entry.attributes.end() || std::none_of(stored->second.begin(), stored->second.end(),
                            [&](const auto& item) { return matches(item, pattern); }))
                        selected = false;
            }
            if (!selected)
                continue;
            for (const auto& link : entry.links) {
                auto resolved = link.target.front() == '/' ? entry.base + link.target : link.target;
                // A resource can also match its endpoint's resource type (§6.2).
                if ((!matches("core.rd-ep", resourceType) && !matchesTerm(link.type, resourceType)) ||
                        !matchesTerm(link.interfaceName, interfaceName) ||
                        (!matches(resolved, target) && !matches("/rd/" + id, target))) continue;
                if (path == "rd-lookup/ep") {
                    auto text = "</rd/" + id + ">;ep=\"" + entry.endpoint + "\"";
                    if (!entry.sector.empty())
                        text += ";d=\"" + entry.sector + "\"";
                    text += ";base=\"" + entry.base + "\";rt=\"core.rd-ep\"";
                    for (const auto& [key, values] : entry.attributes)
                        for (const auto& value : values)
                            text += ";" + key + "=\"" + value + "\"";
                    appendLink(text);
                    break;
                }
                appendLink("<" + resolved + ">" + link.attributes);
            }
        }
        addCoapOptionUint(response, COAP_OPT_CONTENT_FORMAT, 40);
        addCoapOptionUint(response, COAP_OPT_MAX_AGE, 0);
        EV_INFO << "Resource lookup bytes=" << body.size() << " endpoint=" << endpoint << endl;
        reply(COAP_CODE_CONTENT);
        return;
    }
    // Bound the retained query data independently of the link payload.
    // Repeated updates must not grow an entry without limit.
    auto fits = [&](const std::string& uri, const Attributes& fields) {
        size_t bytes = uri.size();
        for (const auto& [key, values] : fields)
            for (const auto& value : values)
                bytes += key.size() + 1 + value.size();
        return bytes <= static_cast<size_t>(maxRegistrationBytes);
    };
    if (registration) {
        if (base.empty())
            base = peerBase(peer);
        if (payload.size() > static_cast<size_t>(maxRegistrationBytes)) {
            reply(COAP_CODE_REQUEST_ENTITY_TOO_LARGE);
            return;
        }
        if (sector.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._") != std::string::npos ||
                endpoint.empty() || endpoint.find_first_not_of(
                "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-._") != std::string::npos ||
                !hasFormat || payload.empty() || !validBase(base) || !fits(base, attributes)) {
            reply(COAP_CODE_BAD_REQUEST);
            return;
        }
        std::vector<Link> links;
        std::string encoded(payload.begin(), payload.end());
        size_t pos = 0;
        while (pos < encoded.size()) {
            auto close = encoded.find('>', pos);
            if (encoded[pos] != '<' || close == std::string::npos || close <= pos + 1) {
                reply(COAP_CODE_BAD_REQUEST);
                return;
            }
            auto target = encoded.substr(pos + 1, close - pos - 1);
            bool relative = target[0] == '/' && target.rfind("//", 0) != 0;
            if ((!relative && (target.rfind("coap://", 0) != 0 || target.size() <= 7 || target[7] == '/')) ||
                    target.find_first_of(" <>\r\n") != std::string::npos) {
                reply(COAP_CODE_BAD_REQUEST);
                return;
            }
            Link link{target, "", "", ""};
            pos = close + 1;
            while (pos < encoded.size() && encoded[pos] == ';') {
                auto start = pos++;
                bool quoted = false;
                for (; pos < encoded.size(); ++pos) {
                    if (encoded[pos] == '"') quoted = !quoted;
                    if (!quoted && (encoded[pos] == ';' || encoded[pos] == ',')) break;
                }
                if (quoted || pos == start + 1) { reply(COAP_CODE_BAD_REQUEST); return; }
                auto attribute = encoded.substr(start, pos - start);
                if (attribute.rfind(";rt=", 0) == 0 || attribute.rfind(";if=", 0) == 0) {
                    auto& field = attribute[1] == 'r' ? link.type : link.interfaceName;
                    if (!field.empty()) { reply(COAP_CODE_BAD_REQUEST); return; }
                    field = attribute.substr(4);
                    if (field.size() >= 2 && field.front() == '"' && field.back() == '"')
                        field = field.substr(1, field.size() - 2);
                    if (field.empty()) { reply(COAP_CODE_BAD_REQUEST); return; }
                }
                link.attributes += attribute;
            }
            links.push_back(std::move(link));
            if (pos == encoded.size()) break;
            if (encoded[pos++] != ',' || pos == encoded.size()) { reply(COAP_CODE_BAD_REQUEST); return; }
            while (pos < encoded.size() && encoded[pos] == ' ') ++pos;
            if (pos == encoded.size()) { reply(COAP_CODE_BAD_REQUEST); return; }
        }
        std::string id;
        for (auto& entry : registrations) {
            if (entry.second.endpoint == endpoint && entry.second.sector == sector) {
                if (entry.second.owner != peer) {
                    reply(COAP_CODE_FORBIDDEN);
                    return;
                }
                id = entry.first;
                break;
            }
        }
        if (id.empty()) {
            if (registrations.size() >= static_cast<size_t>(maxRegistrations)) {
                reply(COAP_CODE_SERVICE_UNAVAILABLE);
                return;
            }
            id = std::to_string(nextRegistration++);
        }
        registrations[id] = {endpoint, sector, base, std::move(attributes), std::move(links), simTime() + SimTime(lifetime, SIMTIME_S), lifetime, peer};
        addCoapOptionString(response, COAP_OPT_LOCATION_PATH, "rd");
        addCoapOptionString(response, COAP_OPT_LOCATION_PATH, id);
        reply(COAP_CODE_CREATED);
        return;
    }
    if (path.compare(0, 3, "rd/") == 0) {
        auto it = registrations.find(path.substr(3));
        if (it == registrations.end()) {
            reply(COAP_CODE_NOT_FOUND);
            return;
        }
        if (it->second.owner != peer) {
            reply(COAP_CODE_FORBIDDEN);
            return;
        }
        if (method == COAP_CODE_DELETE && payload.empty() && endpoint.empty() && !hasFormat && !hasLifetime) {
            registrations.erase(it);
            reply(COAP_CODE_DELETED);
            return;
        }
        if (update && endpoint.empty()) {
            if (!payload.empty() || hasFormat || (!base.empty() && !validBase(base))) {
                reply(COAP_CODE_BAD_REQUEST);
                return;
            }
            auto& entry = it->second;
            auto merged = entry.attributes;
            for (auto& [key, values] : attributes)
                merged[key] = std::move(values);
            if (!fits(base.empty() ? entry.base : base, merged)) {
                reply(COAP_CODE_BAD_REQUEST);
                return;
            }
            if (!base.empty())
                entry.base = base;
            entry.attributes = std::move(merged);
            if (hasLifetime)
                entry.lifetime = lifetime;
            entry.expires = simTime() + SimTime(entry.lifetime, SIMTIME_S);
            reply(COAP_CODE_CHANGED);
            return;
        }
        reply(COAP_CODE_METHOD_NOT_ALLOWED);
        return;
    }
    reply(COAP_CODE_NOT_FOUND);
}

} // namespace coap
} // namespace inet
