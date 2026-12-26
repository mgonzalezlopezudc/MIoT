// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __MIOT_LWM2MENDPOINT_H
#define __MIOT_LWM2MENDPOINT_H

#include "miot/applications/coap/CoapClient.h"
#include "miot/applications/coap/CoapHeaderSerializer.h"

namespace inet::lwm2m {

using namespace inet::coap;
using Bytes = std::vector<uint8_t>;
using Header = Ptr<const CoapHeader>;
using Peer = CoapPeerEndpoint;
using Query = std::map<std::string, std::string>;
constexpr int TEXT = 0, LINK = 40, OPAQUE = 42, SENML = 112;

inline Bytes bytes(const std::string& value) { return Bytes(value.begin(), value.end()); }
inline std::string asString(const Bytes& value) { return std::string(value.begin(), value.end()); }
int number(const std::string& value, int maximum = INT_MAX);
int option(Header header, int key);
Bytes tokenOf(Header header);
std::string pathOf(Header header, int key = COAP_OPT_URI_PATH);
bool parseQuery(Header header, Query& result);
bool decodeBlock1(Header header, blockwise::CoapBlockOption& block);
std::vector<int> numericPath(const std::string& path);
std::string attribute(cXMLElement *element, const char *name, const char *fallback = nullptr);

struct Resource {
    enum Type { INTEGER, STRING, BOOLEAN, BINARY, EXECUTE };
    Type type;
    std::string value;
    bool writable = false;
};
using Records = std::map<std::string, Resource>;

Bytes encodeSenml(const Records& records);
bool decodeSenml(const Bytes& data, Records& result);

class LwM2mEndpoint : public CoapClient
{
  protected:
    cMessage *alarm = nullptr;
    void onEndpointStart() override;
    void onEndpointStop() override;
    void handleSubclassSelfMessage(cMessage *msg) override;
    virtual void advance() = 0;
    void wakeAt(simtime_t when);
    void respond(Peer peer, Header req, int code, const Bytes& payload = {}, int format = -1,
            const std::string& location = "", int sequence = -1, bool separate = false);
  public:
    ~LwM2mEndpoint() override;
};

} // namespace inet::lwm2m

#endif
