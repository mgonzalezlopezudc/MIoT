// SPDX-License-Identifier: LGPL-3.0-or-later

#include "LwM2mClient.h"
#include "inet/networklayer/common/L3AddressResolver.h"

namespace inet::lwm2m {

void LwM2mClient::firmwareState(int state, int result)
{
    if (state == 0) {
        package.clear();
        uploadExpiry = never;
    }
    change("/5/0/3", std::to_string(state));
    change("/5/0/5", std::to_string(result));
    EV_INFO << "LwM2M firmware state=" << state << " result=" << result << endl;
}

void LwM2mClient::completeDownload(const Bytes& data)
{
    if (data.size() > size_t(par("firmwareCapacity").intValue()))
        firmwareState(0, 2);
    else if (data.empty() || par("failIntegrity").boolValue())
        firmwareState(0, 5);
    else
        firmwareState(2, 0);
}

void LwM2mClient::receivePackage(Header req, const Bytes& payload)
{
    if (option(req, COAP_OPT_CONTENT_FORMAT) != OPAQUE)
        return respond(management, req, COAP_CODE_UNSUPPORTED_CONTENT_FORMAT);
    blockwise::CoapBlockOption block;
    bool segmented = option(req, COAP_OPT_BLOCK1) != -1;
    if (segmented && (!decodeBlock1(req, block) || payload.size() > block.blockSize() ||
            (block.more && payload.size() != block.blockSize())))
        return respond(management, req, COAP_CODE_BAD_OPTION);
    if (!segmented && payload == Bytes{0}) {
        download("");
        return respond(management, req, COAP_CODE_CHANGED);
    }
    if (block.num == 0) {
        if (objects.at("/5/0/3").value != "0")
            return respond(management, req, COAP_CODE_METHOD_NOT_ALLOWED);
        package.clear();
        firmwareState(1, 0);
    }
    else if (uploadExpiry <= simTime() || uploadExpiry == never || block.byteOffset() != package.size())
        return respond(management, req, COAP_CODE_REQUEST_ENTITY_INCOMPLETE);
    if (package.size() + payload.size() > size_t(par("firmwareCapacity").intValue())) {
        firmwareState(0, 2);
        return respond(management, req, COAP_CODE_REQUEST_ENTITY_TOO_LARGE);
    }
    package.insert(package.end(), payload.begin(), payload.end());
    EV_INFO << "LwM2M package block=" << block.num << " stored=" << package.size() << endl;
    if (block.more) {
        uploadExpiry = simTime() + exchangeLifetime;
        wakeAt(uploadExpiry);
        return respond(management, req, COAP_CODE_CONTINUE);
    }
    uploadExpiry = never;
    completeDownload(package);
    respond(management, req, COAP_CODE_CHANGED);
}

void LwM2mClient::download(const std::string& uri)
{
    if (uri.empty()) {
        install = never;
        firmwareId = 0;
        return firmwareState(0, 0);
    }
    firmwareState(1, 0);
    if (uri.find(isDtlsMode() ? "coaps://" : "coap://") != 0)
        return firmwareState(0, 9);
    try {
        auto parsed = parseEndpointUri(uri);
        if (parsed.host.empty() || parsed.port == 0)
            return firmwareState(0, 7);
        auto address = L3AddressResolver().resolve(parsed.host.c_str());
        firmwareId = submitCoapRequest(address, parsed.port < 0 ? (isDtlsMode() ? 5684 : 5683) : parsed.port,
                COAP_CODE_GET, true, uri, {});
        if (!firmwareId)
            firmwareState(0, 4);
    }
    catch (cRuntimeError&) {
        firmwareState(0, 7);
    }
}

void LwM2mClient::provision(Header req, const Bytes& payload)
{
    auto path = pathOf(req);
    if (path.empty()) {
        for (size_t i = 0; i < req->getOptionsArraySize(); ++i)
            if (req->getOptions(i).getNumber() == COAP_OPT_URI_PATH)
                return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
    }
    int method = req->getCode();
    if (method == COAP_CODE_GET) {
        int accept = option(req, COAP_OPT_ACCEPT);
        if (accept == LINK) {
            if (!path.empty() && path != "/0" && path != "/1")
                return respond(bootstrap, req, COAP_CODE_NOT_FOUND);
            std::string links = "</>;lwm2m=1.2";
            if (path.empty() || path == "/0") {
                links += ",</0/1>";
                if (staged.count("/0/0/10"))
                    links += ",</0/0>;ssid=" + staged.at("/0/0/10").value;
            }
            if ((path.empty() || path == "/1") && staged.count("/1/0/0"))
                links += ",</1/0>;ssid=" + staged.at("/1/0/0").value;
            return respond(bootstrap, req, COAP_CODE_CONTENT, bytes(links), LINK);
        }
        // Bootstrap-Read excludes Security, including the bootstrap account.
        if (path != "/1" && path != "/1/0")
            return respond(bootstrap, req, COAP_CODE_METHOD_NOT_ALLOWED);
        if (accept != -1 && accept != SENML)
            return respond(bootstrap, req, COAP_CODE_NOT_ACCEPTABLE);
        Records server;
        for (const auto& [key, resource] : staged)
            if (key.find("/1/") == 0)
                server.emplace(key, resource);
        if (server.empty())
            return respond(bootstrap, req, COAP_CODE_NOT_FOUND);
        return respond(bootstrap, req, COAP_CODE_CONTENT, encodeSenml(server), SENML);
    }
    if (method == COAP_CODE_DELETE && (path == "/0" || path == "/1" || path == "/0/0" || path == "/1/0" || path.empty())) {
        for (auto it = staged.begin(); it != staged.end(); )
            if (path.empty() || it->first.find(path + "/") == 0)
                it = staged.erase(it);
            else
                ++it;
        return respond(bootstrap, req, COAP_CODE_DELETED);
    }
    // Bootstrap provisioning is a transaction. The bootstrap transport peer
    // remains separate from the proposed management account until Finish.
    static const std::map<std::string, Resource::Type> schema = {
        {"/0/0/0", Resource::STRING}, {"/0/0/1", Resource::BOOLEAN}, {"/0/0/2", Resource::INTEGER},
        {"/0/0/3", Resource::BINARY}, {"/0/0/4", Resource::BINARY}, {"/0/0/5", Resource::BINARY},
        {"/0/0/10", Resource::INTEGER}, {"/1/0/0", Resource::INTEGER}, {"/1/0/1", Resource::INTEGER},
        {"/1/0/6", Resource::BOOLEAN}, {"/1/0/7", Resource::STRING}
    };
    if (method == COAP_CODE_PUT && (path == "/0/0" || path == "/1/0")) {
        Records incoming;
        if (option(req, COAP_OPT_CONTENT_FORMAT) != SENML)
            return respond(bootstrap, req, COAP_CODE_UNSUPPORTED_CONTENT_FORMAT);
        if (!decodeSenml(payload, incoming))
            return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
        for (const auto& [key, field] : incoming)
            if (key.find(path + "/") != 0 || !schema.count(key) || schema.at(key) != field.type)
                return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
        for (const auto& [key, field] : incoming)
            staged[key] = field;
        return respond(bootstrap, req, COAP_CODE_CHANGED);
    }
    if (method != COAP_CODE_POST || path != "/bs")
        return respond(bootstrap, req, COAP_CODE_METHOD_NOT_ALLOWED);
    for (const auto& [key, type] : schema) {
        if (type == Resource::BINARY && !isDtlsMode())
            continue;
        if (!staged.count(key))
            return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
    }
    if (!payload.empty() || staged.at("/0/0/1").value != "0" ||
            staged.at("/0/0/2").value != (isDtlsMode() ? "0" : "3") ||
            (isDtlsMode() && (staged.at("/0/0/3").value.empty() || staged.at("/0/0/5").value.empty())) ||
            staged.at("/1/0/7").value != "U" || number(staged.at("/1/0/1").value) <= 0 ||
            number(staged.at("/1/0/0").value, 65534) <= 0 || staged.at("/1/0/0").value != staged.at("/0/0/10").value)
        return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
    CoapParsedUri uri;
    try {
        uri = parseEndpointUri(staged.at("/0/0/0").value);
        if (uri.host.empty() || uri.port == 0 || !uri.pathSegments.empty() || !uri.querySegments.empty())
            return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
        L3AddressResolver().resolve(uri.host.c_str());
    }
    catch (cRuntimeError&) {
        return respond(bootstrap, req, COAP_CODE_BAD_REQUEST);
    }
    peerAddressStr = uri.host;
    peerPort = uri.port > 0 ? uri.port : (isDtlsMode() ? 5684 : 5683);
    objects.insert(staged.begin(), staged.end());
    objects.at("/1/0/1").writable = true;
    objects.at("/1/0/6").writable = true;
    objects["/1/0/7"] = {Resource::STRING, "U", true};
    objects["/1/0/8"] = {Resource::EXECUTE, ""};
    objects["/1/0/23"] = {Resource::BOOLEAN, "0", true};
    staged.clear();
    provisioned = true;
    bootstrapTimeout = never;
    respond(bootstrap, req, COAP_CODE_CHANGED);
    scheduleRegistration(REGISTER, simTime());
}

} // namespace inet::lwm2m
