// SPDX-License-Identifier: LGPL-3.0-or-later

#include "LwM2mEndpoint.h"
#include <charconv>

namespace inet::lwm2m {

int number(const std::string& value, int maximum)
{
    int n = 0;
    auto end = value.data() + value.size();
    auto result = std::from_chars(value.data(), end, n);
    return result.ec == std::errc{} && result.ptr == end && n >= 0 && n <= maximum ? n : -1;
}

std::vector<int> numericPath(const std::string& path)
{
    std::vector<int> result;
    if (path.empty() || path.front() != '/')
        return {};
    for (size_t start = 1; ; ) {
        auto end = path.find('/', start);
        int id = number(path.substr(start, end - start), 65535);
        if (id < 0 || (result.size() == 1 && id == 65535) || result.size() >= 4)
            return {};
        result.push_back(id);
        if (end == std::string::npos)
            return result;
        start = end + 1;
    }
}

std::string attribute(cXMLElement *element, const char *name, const char *fallback)
{
    if (const char *value = element->getAttribute(name))
        return value;
    if (fallback)
        return fallback;
    throw cRuntimeError("Missing '%s' on <%s>", name, element->getTagName());
}

static std::string valueOf(const CoapOption& opt)
{
    std::string result;
    for (size_t i = 0; i < opt.getValueArraySize(); ++i)
        result += opt.getValue(i);
    return result;
}

int option(Header header, int key)
{
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == key) {
            uint32_t n;
            return decodeCoapUintValue(opt, n, key == COAP_OPT_OBSERVE ? 3 : 2) ? int(n) : -2;
        }
    }
    return -1;
}

bool decodeBlock1(Header header, blockwise::CoapBlockOption& block)
{
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == COAP_OPT_BLOCK1)
            return blockwise::decodeCoapBlockOption(opt, block) == blockwise::CoapBlockDecodeStatus::OK;
    }
    return false;
}

Bytes tokenOf(Header header)
{
    Bytes result;
    for (size_t i = 0; i < header->getTokenArraySize(); ++i)
        result.push_back(header->getToken(i));
    return result;
}

std::string pathOf(Header header, int key)
{
    std::string path;
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == key) {
            auto segment = valueOf(opt);
            if (segment.empty() || segment.find_first_of("/?#%") != std::string::npos)
                return "";
            path += "/" + segment;
        }
    }
    return path;
}

bool parseQuery(Header header, Query& result)
{
    for (size_t i = 0; i < header->getOptionsArraySize(); ++i) {
        const auto& opt = header->getOptions(i);
        if (opt.getNumber() == COAP_OPT_URI_QUERY) {
            auto value = valueOf(opt);
            auto pos = value.find('=');
            if (value.empty() || pos == 0 || pos == value.size() - 1 ||
                    !result.emplace(value.substr(0, pos), pos == std::string::npos ? "" : value.substr(pos + 1)).second)
                return false;
        }
    }
    return true;
}

LwM2mEndpoint::~LwM2mEndpoint()
{
    cancelAndDelete(alarm);
}

void LwM2mEndpoint::onEndpointStart()
{
    CoapClient::onEndpointStart();
    if (!alarm)
        alarm = new cMessage("lwm2m");
}

void LwM2mEndpoint::onEndpointStop()
{
    cancelEvent(alarm);
    CoapClient::onEndpointStop();
}

void LwM2mEndpoint::wakeAt(simtime_t when)
{
    if (when < SimTime::getMaxTime() && (!alarm->isScheduled() || alarm->getArrivalTime() > when))
        rescheduleAt(std::max(simTime(), when), alarm);
}

void LwM2mEndpoint::handleSubclassSelfMessage(cMessage *msg)
{
    if (msg == alarm)
        advance();
    else
        CoapClient::handleSubclassSelfMessage(msg);
}

void LwM2mEndpoint::respond(Peer peer, Header req, int code, const Bytes& payload, int format,
        const std::string& location, int sequence, bool separate)
{
    auto rsp = makeShared<CoapHeader>();
    rsp->setCode(code);
    auto token = tokenOf(req);
    rsp->setTokenArraySize(token.size());
    for (size_t i = 0; i < token.size(); ++i)
        rsp->setToken(i, token[i]);
    if (sequence >= 0)
        addCoapOptionUint(rsp, COAP_OPT_OBSERVE, sequence);
    if (!location.empty())
        for (const auto& segment : parseEndpointUri(location).pathSegments)
            addCoapOptionString(rsp, COAP_OPT_LOCATION_PATH, segment);
    if (format >= 0 && !payload.empty())
        addCoapOptionUint(rsp, COAP_OPT_CONTENT_FORMAT, format);
    blockwise::CoapBlockOption block;
    if ((code == COAP_CODE_CONTINUE || code == COAP_CODE_CHANGED) && decodeBlock1(req, block))
        addCoapOptionUint(rsp, COAP_OPT_BLOCK1, blockwise::encodeCoapBlockValue(block));
    if (req->getMessageType() == COAP_TYPE_CON && !separate) {
        rsp->setMessageType(COAP_TYPE_ACK);
        rsp->setMessageId(req->getMessageId());
        auto packet = buildCoapPacket("LwM2mResponse", rsp, payload);
        cacheDuplicateResponse(peer, req->getMessageId(), packet);
        sendCoapPacketToPeer(peer, packet);
    }
    else {
        bool reliable = separate && sequence < 0;
        rsp->setMessageType(reliable ? COAP_TYPE_CON : COAP_TYPE_NON);
        submitOutboundMessage(peer, false, reliable, false, 0, token, "LwM2mResponse", rsp, payload);
    }
}

} // namespace inet::lwm2m
