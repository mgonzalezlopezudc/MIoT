// SPDX-License-Identifier: LGPL-3.0-or-later
#include "Rule30.h"
#include <openssl/evp.h>
#include <algorithm>
#include <array>
#include <stdexcept>
#include <sstream>
#include <map>

namespace inet::schc {
namespace {
unsigned word(const Bytes& p, size_t i) { return (unsigned(p[i]) << 8) | p[i + 1]; }
void setWord(Bytes& p, size_t i, unsigned n) { p[i] = n >> 8; p[i + 1] = n; }
bool valid(const Bytes& p)
{
    if (p.size() < 48 || p.size() > 65575 || (p[0] >> 4) != 6 || p[6] != 17 ||
        word(p, 4) != p.size() - 40 || word(p, 44) != p.size() - 40 || word(p, 46) == 0)
        return false;
    uint32_t sum = 17 + word(p, 44);
    for (size_t i = 8; i < 40; i += 2) sum += word(p, i);
    for (size_t i = 40; i + 1 < p.size(); i += 2) sum += word(p, i);
    if ((p.size() - 40) % 2) sum += unsigned(p.back()) << 8;
    while (sum >> 16) sum = (sum & 0xffff) + (sum >> 16);
    return sum == 0xffff;
}
struct Span { unsigned offset, length; };
Span span(Field f, Direction d)
{
    bool up = d == Direction::Uplink;
    switch (f) {
        case Field::Version: return {0, 4};
        case Field::TrafficClass: return {4, 8};
        case Field::FlowLabel: return {12, 20};
        case Field::Ipv6Length: return {32, 16};
        case Field::NextHeader: return {48, 8};
        case Field::HopLimit: return {56, 8};
        case Field::DevicePrefix: return {up ? 64u : 192u, 64};
        case Field::DeviceIid: return {up ? 128u : 256u, 64};
        case Field::ApplicationPrefix: return {up ? 192u : 64u, 64};
        case Field::ApplicationIid: return {up ? 256u : 128u, 64};
        case Field::DevicePort: return {up ? 320u : 336u, 16};
        case Field::ApplicationPort: return {up ? 336u : 320u, 16};
        case Field::UdpLength: return {352, 16};
        case Field::Checksum: return {368, 16};
    }
    throw std::invalid_argument("unknown SCHC field");
}
bool bit(const Bytes& b, size_t n) { return (b[n / 8] >> (7 - n % 8)) & 1; }
void put(Bytes& b, size_t n, bool v) { if (v) b[n / 8] |= 1u << (7 - n % 8); }
void append(Bytes& b, size_t& pos, bool v) { if (pos % 8 == 0) b.push_back(0); put(b, pos++, v); }
bool same(const Bytes& p, unsigned off, const Bytes& target, unsigned len)
{
    for (unsigned i = 0; i < len; ++i) if (bit(p, off + i) != bit(target, i)) return false;
    return true;
}
}
Context::Context(std::vector<Rule> input) : rules(std::move(input))
{
    std::sort(rules.begin(), rules.end(), [](const Rule& a, const Rule& b) { return a.port < b.port; });
    int last = -1;
    for (const auto& r : rules) {
        if (r.port < 1 || r.port > 223 || r.port == 10 || r.port == 20 || r.port == 21 || r.port == 22 || r.port == last)
            throw std::invalid_argument("conflicting SCHC port");
        last = r.port;
        for (const auto& f : r.fields)
            if (f.direction != Direction::Uplink && f.direction != Direction::Downlink)
                throw std::invalid_argument("invalid SCHC direction");
        for (auto direction : {Direction::Uplink, Direction::Downlink}) {
            std::array<bool, 384> covered{};
            bool present = false;
            for (const auto& f : r.fields) {
                if (f.direction != direction) continue;
                present = true;
                auto s = span(f.field, direction);
                if (f.occurrence != 1 || f.length != s.length ||
                    (f.match != Match::Equal && f.match != Match::Ignore) ||
                    (f.action != Action::NotSent && f.action != Action::ValueSent && f.action != Action::ComputeLength) ||
                    (f.match == Match::Equal && f.target.size() != (s.length + 7) / 8) ||
                    (f.action == Action::NotSent && f.match != Match::Equal) ||
                    (f.action == Action::ComputeLength && f.field != Field::Ipv6Length && f.field != Field::UdpLength) ||
                    (f.field == Field::Checksum && f.action != Action::ValueSent))
                    throw std::invalid_argument("unsupported SCHC descriptor");
                for (unsigned i = s.offset; i < s.offset + s.length; ++i) {
                    if (covered[i]) throw std::invalid_argument("duplicate SCHC field");
                    covered[i] = true;
                }
            }
            if (present && !std::all_of(covered.begin(), covered.end(), [](bool b) { return b; }))
                throw std::invalid_argument("incomplete SCHC rule");
        }
        if (r.fields.empty()) throw std::invalid_argument("empty SCHC rule");
    }
}
Context Context::parse(const std::string& text)
{
    static const std::map<std::string, Field> fields = {
        {"version", Field::Version}, {"traffic-class", Field::TrafficClass}, {"flow-label", Field::FlowLabel},
        {"ipv6-length", Field::Ipv6Length}, {"next-header", Field::NextHeader}, {"hop-limit", Field::HopLimit},
        {"device-prefix", Field::DevicePrefix}, {"device-iid", Field::DeviceIid},
        {"application-prefix", Field::ApplicationPrefix}, {"application-iid", Field::ApplicationIid},
        {"device-port", Field::DevicePort}, {"application-port", Field::ApplicationPort},
        {"udp-length", Field::UdpLength}, {"checksum", Field::Checksum}
    };
    std::map<int, Rule> parsed;
    std::istringstream input(text); std::string line;
    while (std::getline(input, line)) {
        std::istringstream row(line); int port; unsigned length, occurrence;
        std::string field, direction, target, match, action, extra;
        if (!(row >> port)) {
            if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
            throw std::invalid_argument("invalid SCHC rule line");
        }
        if (!(row >> field >> length >> occurrence >> direction >> target >> match >> action) || row >> extra ||
            !fields.count(field) || (direction != "up" && direction != "down") ||
            (match != "equal" && match != "ignore") ||
            (action != "not-sent" && action != "value-sent" && action != "compute-length"))
            throw std::invalid_argument("invalid SCHC rule line");
        Bytes value;
        if (target != "-") {
            if (target.size() % 2) throw std::invalid_argument("invalid SCHC target");
            auto nibble = [](char c) -> unsigned {
                if (c >= '0' && c <= '9') return c - '0';
                if (c >= 'a' && c <= 'f') return c - 'a' + 10;
                if (c >= 'A' && c <= 'F') return c - 'A' + 10;
                throw std::invalid_argument("invalid SCHC target");
            };
            for (size_t i = 0; i < target.size(); i += 2) value.push_back((nibble(target[i]) << 4) | nibble(target[i + 1]));
        }
        auto& rule = parsed[port]; rule.port = port;
        rule.fields.push_back({fields.at(field), length, occurrence,
            direction == "up" ? Direction::Uplink : Direction::Downlink, value,
            match == "equal" ? Match::Equal : Match::Ignore,
            action == "not-sent" ? Action::NotSent : action == "value-sent" ? Action::ValueSent : Action::ComputeLength});
    }
    std::vector<Rule> rules;
    for (auto& item : parsed) rules.push_back(std::move(item.second));
    if (rules.empty()) throw std::invalid_argument("empty SCHC context");
    return Context(std::move(rules));
}
std::optional<Encoded> Context::compress(const Bytes& p, Direction direction) const
{
    if (!valid(p)) return std::nullopt;
    for (const auto& r : rules) {
        bool present = false, matches = true;
        for (const auto& f : r.fields) if (f.direction == direction) {
            present = true; auto s = span(f.field, direction);
            if (f.match == Match::Equal && !same(p, s.offset, f.target, s.length)) matches = false;
        }
        if (!present || !matches) continue;
        Bytes result; size_t pos = 0;
        for (const auto& f : r.fields) if (f.direction == direction && f.action == Action::ValueSent) {
            auto s = span(f.field, direction);
            for (unsigned i = 0; i < s.length; ++i) append(result, pos, bit(p, s.offset + i));
        }
        for (size_t i = 384; i < p.size() * 8; ++i) append(result, pos, bit(p, i));
        return Encoded{r.port, result};
    }
    return Encoded{22, p};
}
std::optional<Bytes> Context::decompress(int port, const Bytes& bytes, Direction direction) const
{
    if (port == 22) return valid(bytes) ? std::optional<Bytes>(bytes) : std::nullopt;
    auto r = std::find_if(rules.begin(), rules.end(), [port](const Rule& x) { return x.port == port; });
    if (r == rules.end()) return std::nullopt;
    size_t bits = 0; bool present = false;
    for (const auto& f : r->fields) if (f.direction == direction) {
        present = true; if (f.action == Action::ValueSent) bits += f.length;
    }
    if (!present || bits > bytes.size() * 8) return std::nullopt;
    size_t payloadBytes = (bytes.size() * 8 - bits) / 8;
    size_t padding = bytes.size() * 8 - bits - payloadBytes * 8;
    for (size_t i = bytes.size() * 8 - padding; i < bytes.size() * 8; ++i) if (bit(bytes, i)) return std::nullopt;
    if (payloadBytes > 65527) return std::nullopt;
    Bytes p(48 + payloadBytes, 0); size_t pos = 0;
    for (const auto& f : r->fields) if (f.direction == direction) {
        auto s = span(f.field, direction);
        if (f.action == Action::ValueSent) {
            for (unsigned i = 0; i < s.length; ++i) put(p, s.offset + i, bit(bytes, pos++));
        } else if (f.action == Action::NotSent) {
            for (unsigned i = 0; i < s.length; ++i) put(p, s.offset + i, bit(f.target, i));
        }
    }
    for (size_t i = 384; i < p.size() * 8; ++i) put(p, i, bit(bytes, pos++));
    for (const auto& f : r->fields) if (f.direction == direction && f.action == Action::ComputeLength)
        setWord(p, span(f.field, direction).offset / 8, p.size() - 40);
    if (!valid(p)) return std::nullopt;
    for (const auto& f : r->fields) if (f.direction == direction && f.match == Match::Equal) {
        auto s = span(f.field, direction);
        if (!same(p, s.offset, f.target, s.length)) return std::nullopt;
    }
    return p;
}
static Rule rule30(const Bytes& deviceIid)
{
    using F = Field; using M = Match; using A = Action; using D = Direction;
    Rule r{30, {}};
    auto add = [&](F field, Bytes target, M match, A action) {
        r.fields.push_back({field, span(field, D::Uplink).length, 1, D::Uplink, target, match, action});
    };
    add(F::Version, {0x60}, M::Equal, A::NotSent);
    add(F::TrafficClass, {0}, M::Equal, A::NotSent);
    add(F::FlowLabel, {0, 0, 0}, M::Equal, A::NotSent);
    add(F::Ipv6Length, {}, M::Ignore, A::ComputeLength);
    add(F::NextHeader, {17}, M::Equal, A::NotSent);
    add(F::HopLimit, {64}, M::Equal, A::NotSent);
    add(F::DevicePrefix, {0x20,1,0x0d,0xb8,0,1,0,0}, M::Equal, A::NotSent);
    add(F::DeviceIid, deviceIid, M::Equal, A::NotSent);
    add(F::ApplicationPrefix, {0x20,1,0x0d,0xb8,0,1,0,0}, M::Equal, A::NotSent);
    add(F::ApplicationIid, {0,0,0,0,0,0,0,2}, M::Equal, A::NotSent);
    add(F::DevicePort, {0xf0,0xb0}, M::Equal, A::NotSent);
    add(F::ApplicationPort, {0xf0,0xb1}, M::Equal, A::NotSent);
    add(F::UdpLength, {}, M::Ignore, A::ComputeLength);
    add(F::Checksum, {}, M::Ignore, A::ValueSent);
    // Device and application retain their roles when the wire direction reverses.
    auto downlink = r.fields;
    for (auto& f : downlink) {
        f.direction = D::Downlink;
        if (f.field == F::HopLimit) {
            f.target.clear();
            f.match = M::Ignore;
            f.action = A::ValueSent;
        }
    }
    r.fields.insert(r.fields.end(), downlink.begin(), downlink.end());
    return r;
}
Rule defaultRule() { return rule30({0,0,0,0,0,0,0,1}); }

Rule sessionRule(const Bytes& devEui, const Bytes& appSKey)
{
    if (devEui.size() != 8 || appSKey.size() != 16)
        throw std::invalid_argument("SCHC requires an 8-byte DevEUI and a 16-byte AppSKey");
    std::array<uint8_t, 16> mac{};
    size_t length = 0;
    if (!EVP_Q_mac(nullptr, "CMAC", nullptr, "AES-128-CBC", nullptr, appSKey.data(), appSKey.size(),
                   devEui.data(), devEui.size(), mac.data(), mac.size(), &length) || length != mac.size())
        throw std::runtime_error("SCHC device IID computation failed");
    return rule30(Bytes(mac.begin(), mac.begin() + 8));
}

Context defaultContext() { return Context({defaultRule()}); }
std::optional<Encoded> compress(const Bytes& p) { static const auto c = defaultContext(); return c.compress(p, Direction::Uplink); }
std::optional<Bytes> decompress(int port, const Bytes& p) { static const auto c = defaultContext(); return c.decompress(port, p, Direction::Uplink); }
} // namespace inet::schc
