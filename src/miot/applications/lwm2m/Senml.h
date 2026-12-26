// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_SENML_H
#define __MIOT_SENML_H

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace inet::lwm2m {

using Bytes = std::vector<uint8_t>;
constexpr int SENML = 112; // application/senml+cbor

// A small absolute-name subset for sensor records. Values are
// printable ASCII, raw octets, "0"/"1", or nonnegative decimal integers.
struct Resource {
    enum Type { INTEGER, STRING, BOOLEAN, BINARY, EXECUTE };
    Type type;
    std::string value;
    bool writable = false;
};
using Records = std::map<std::string, Resource>;

Bytes encodeSenml(const Records& records);
bool decodeSenml(const Bytes& data, Records& result);

} // namespace inet::lwm2m

#endif
