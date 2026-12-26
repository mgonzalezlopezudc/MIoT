// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_JOINCONTEXT_H
#define __MIOT_JOINCONTEXT_H

#include <cstdint>
#include <optional>
#include <vector>

namespace inet::cojp {

using Bytes = std::vector<uint8_t>;

// One provisioned OSCORE context, RFC 9031 sections 7.3 and 8.1. Persistent
// state belongs to the endpoint, not its UDP socket or current exchange.
// The inner message stays visible. All markers are simulation data only.
class JoinContext
{
    uint64_t identity = 0;
    uint32_t generation = 0;
    uint16_t panId = 0;
    uint64_t sender = 0, highestReceived = 0;
    std::optional<uint64_t> pending;

    Bytes protect(Bytes inner, uint64_t sequence, bool response) const;
    Bytes request() const;

  public:
    struct Request { Bytes option, payload; };
    struct Keys { uint8_t beacon, data; };
    struct Configuration { Keys keys; Bytes registrarAddress; };
    enum class Result { ACCEPTED, INVALID, REPLAY };

    void provision(uint64_t eui, uint32_t contextGeneration, uint16_t pan);
    Request start();
    void cancel() { pending.reset(); }
    Result accept(const Bytes& option, const Bytes& payload);
    Bytes response(Keys keys, const Bytes& registrarAddress) const;
    std::optional<Configuration> verify(const Bytes& payload);
    uint64_t lastAccepted() const { return highestReceived; }
};

// Reproducible, non-cryptographic checksum for simulated tags and proxy state.
uint64_t simulationMarker(const Bytes& bytes, uint64_t seed);

} // namespace inet::cojp
#endif
