// SPDX-License-Identifier: LGPL-3.0-or-later

#include "miot/applications/matter/MatterTlv.h"

#include <initializer_list>
#include <stdexcept>

namespace inet::matter {
namespace {

using Bytes = std::vector<uint8_t>;

// Matter TLV: anonymous structure/array/list and end-of-container; context
// tagged elements use the same type byte with tag-control 1 (0x20).
void append(Bytes& out, std::initializer_list<uint8_t> bytes) { out.insert(out.end(), bytes); }
void number(Bytes& out, uint8_t tag, uint32_t value)
{
    const unsigned size = value <= 0xff ? 1 : value <= 0xffff ? 2 : 4;
    append(out, {static_cast<uint8_t>(0x20 | (size == 1 ? 4 : size == 2 ? 5 : 6)), tag});
    for (unsigned i = 0; i < size; ++i)
        out.push_back(static_cast<uint8_t>(value >> (8 * i)));
}
void attributePath(Bytes& out, uint8_t container, uint16_t endpoint)
{
    append(out, {container});
    number(out, 2, endpoint);
    number(out, 3, 6);
    number(out, 4, 0);
    append(out, {0x18});
}
void commandPath(Bytes& out, uint16_t endpoint, uint8_t command)
{
    append(out, {0x37, 0});
    number(out, 0, endpoint);
    number(out, 1, 6);
    number(out, 2, command);
    append(out, {0x18});
}

class Reader {
    const Bytes& data;
    size_t pos = 0;
  public:
    explicit Reader(const Bytes& data) : data(data) {}
    bool bytes(std::initializer_list<uint8_t> expected) {
        for (auto byte : expected) {
            if (pos == data.size() || data[pos++] != byte)
                return false;
        }
        return true;
    }
    bool number(uint8_t tag, uint32_t& value) {
        if (pos >= data.size()) return false;
        const uint8_t control = data[pos++];
        if (control < 0x24 || control > 0x26 || pos >= data.size() || data[pos++] != tag)
            return false;
        const unsigned size = 1u << (control - 0x24);
        if (data.size() - pos < size) return false;
        value = 0;
        for (unsigned i = 0; i < size; ++i)
            value |= static_cast<uint32_t>(data[pos++]) << (8 * i);
        return true;
    }
    bool boolean(uint8_t tag, bool& value) {
        if (pos >= data.size()) return false;
        auto control = data[pos++];
        if ((control != 0x28 && control != 0x29) || pos >= data.size() || data[pos++] != tag)
            return false;
        value = control == 0x29;
        return true;
    }
    bool done() const { return pos == data.size(); }
    bool attributePath(uint8_t container, uint16_t& endpoint) {
        uint32_t ep, cluster, attribute;
        if (!bytes({container}) || !number(2, ep) || ep >= 0xffff || !number(3, cluster) || cluster != 6 ||
            !number(4, attribute) || attribute != 0 || !bytes({0x18})) return false;
        endpoint = static_cast<uint16_t>(ep);
        return true;
    }
    bool commandPath(uint16_t& endpoint, uint8_t& command) {
        uint32_t ep, cluster, cmd;
        if (!bytes({0x37, 0}) || !number(0, ep) || ep >= 0xffff || !number(1, cluster) || cluster != 6 ||
            !number(2, cmd) || cmd > 2 || !bytes({0x18})) return false;
        endpoint = static_cast<uint16_t>(ep);
        command = static_cast<uint8_t>(cmd);
        return true;
    }
};
} // namespace

Bytes encode(const Interaction& value)
{
    if (value.endpoint == 0xffff || ((value.op == Op::Invoke || value.op == Op::Response) && value.command > 2))
        throw std::invalid_argument("invalid concrete OnOff path");
    Bytes out{0x15};
    switch (value.op) {
        case Op::Read:
            append(out, {0x36, 0});
            attributePath(out, 0x17, value.endpoint);
            append(out, {0x18, 0x29, 3}); // fabric filtered
            break;
        case Op::Report:
            append(out, {0x36, 1, 0x15, 0x35, 1});
            number(out, 0, value.dataVersion); // AttributeDataIB DataVersion
            append(out, {0x37, 1});
            number(out, 2, value.endpoint); number(out, 3, 6); number(out, 4, 0);
            append(out, {0x18, static_cast<uint8_t>(value.on ? 0x29 : 0x28), 2, 0x18, 0x18, 0x18, 0x29, 4});
            break;
        case Op::Invoke:
            append(out, {0x28, 0, 0x28, 1, 0x36, 2, 0x15});
            commandPath(out, value.endpoint, value.command);
            append(out, {0x35, 1, 0x18, 0x18, 0x18}); // empty command fields
            break;
        case Op::Response:
            append(out, {0x28, 0, 0x36, 1, 0x15, 0x35, 1});
            commandPath(out, value.endpoint, value.command);
            append(out, {0x35, 1});
            number(out, 0, 0); // StatusIB success
            append(out, {0x18, 0x18, 0x18, 0x18});
            break;
        default:
            throw std::invalid_argument("unsupported interaction opcode");
    }
    number(out, 0xff, 1); // Interaction Model revision
    append(out, {0x18});
    return out;
}

std::optional<Interaction> decode(Op op, const Bytes& payload)
{
    Reader r(payload);
    Interaction result{op};
    uint32_t n;
    bool flag;
    if (!r.bytes({0x15})) return std::nullopt;
    switch (op) {
        case Op::Read:
            if (!r.bytes({0x36, 0}) || !r.attributePath(0x17, result.endpoint) || !r.bytes({0x18}) ||
                !r.boolean(3, flag) || !flag) return std::nullopt;
            break;
        case Op::Report:
            if (!r.bytes({0x36, 1, 0x15, 0x35, 1}) || !r.number(0, n) ||
                !r.bytes({0x37, 1})) return std::nullopt;
            result.dataVersion = n;
            if (!r.number(2, n) || n >= 0xffff) return std::nullopt;
            result.endpoint = static_cast<uint16_t>(n);
            if (!r.number(3, n) || n != 6 || !r.number(4, n) || n != 0 || !r.bytes({0x18}) ||
                !r.boolean(2, result.on) || !r.bytes({0x18, 0x18, 0x18}) || !r.boolean(4, flag) || !flag)
                return std::nullopt;
            break;
        case Op::Invoke:
            if (!r.boolean(0, flag) || flag || !r.boolean(1, flag) || flag || !r.bytes({0x36, 2, 0x15}) ||
                !r.commandPath(result.endpoint, result.command) || !r.bytes({0x35, 1, 0x18, 0x18, 0x18}))
                return std::nullopt;
            break;
        case Op::Response:
            if (!r.boolean(0, flag) || flag || !r.bytes({0x36, 1, 0x15, 0x35, 1}) ||
                !r.commandPath(result.endpoint, result.command) || !r.bytes({0x35, 1}) ||
                !r.number(0, n) || n != 0 || !r.bytes({0x18, 0x18, 0x18, 0x18})) return std::nullopt;
            break;
        default: return std::nullopt;
    }
    if (!r.number(0xff, n) || n != 1 || !r.bytes({0x18}) || !r.done()) return std::nullopt;
    return result;
}
} // namespace inet::matter
