// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace inet::schc {
using Bytes = std::vector<uint8_t>;
struct Encoded { int port; Bytes bytes; };
enum class Direction { Uplink, Downlink };
enum class Field { Version, TrafficClass, FlowLabel, Ipv6Length, NextHeader, HopLimit,
                   DevicePrefix, DeviceIid, ApplicationPrefix, ApplicationIid,
                   DevicePort, ApplicationPort, UdpLength, Checksum };
enum class Match { Equal, Ignore };
enum class Action { NotSent, ValueSent, ComputeLength };
struct Descriptor {
    Field field;
    unsigned length;
    unsigned occurrence;
    Direction direction;
    Bytes target; // Most significant bit first, left aligned.
    Match match;
    Action action;
};
struct Rule { int port; std::vector<Descriptor> fields; };
// Construction rejects incomplete, ambiguous or unsupported contexts. Rules
// are considered in ascending port order, independent of input order.
class Context {
    std::vector<Rule> rules;
  public:
    explicit Context(std::vector<Rule> rules);
    // Lines: port field length occurrence up|down target-hex|- equal|ignore not-sent|value-sent|compute-length.
    static Context parse(const std::string& text);
    std::optional<Encoded> compress(const Bytes& packet, Direction direction) const;
    std::optional<Bytes> decompress(int port, const Bytes& bytes, Direction direction) const;
};
Rule defaultRule();
// RFC 9011 §5.3, both inputs in Figure 6 octet order.
Rule sessionRule(const Bytes& devEui, const Bytes& appSKey);
Context defaultContext();
std::optional<Encoded> compress(const Bytes& packet);
std::optional<Bytes> decompress(int port, const Bytes& bytes);
} // namespace inet::schc
