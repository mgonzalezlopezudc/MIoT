// SPDX-License-Identifier: LGPL-3.0-or-later
//
#ifndef __INET_IEEE802154PENDINGTRANSACTIONS_H
#define __INET_IEEE802154PENDINGTRANSACTIONS_H

#include <list>
#include <map>
#include <set>
#include <unordered_map>
#include <limits>
#include <optional>
#include <vector>

#include "miot/linklayer/ieee802154/Ieee802154Frame_m.h"

namespace inet {

/** Immutable indirect frames; service packets and terminal callbacks remain with the MAC. */
class INET_API Ieee802154PendingTransactions
{
  public:
    struct Entry {
        uint64_t token;
        uint16_t panId;
        Ieee802154Address destination;
        Ptr<const Ieee802154Frame> frame;
        simtime_t expiresAt; ///< Absolute deadline; equality is expired.
    };

  private:
    size_t capacity;
    std::list<Entry> entries;
    // Large tables use ordered sequence numbers to preserve insertion order in every index.
    using Device = std::pair<uint16_t, Ieee802154Address>;
    struct Index {
        std::map<uint64_t, Entry> indexedEntries;
        std::unordered_map<uint64_t, uint64_t> tokens;
        std::map<Device, std::set<uint64_t>> destinations;
        std::set<std::pair<simtime_t, uint64_t>> expirations;
        uint64_t nextSequence;

        // Clang 18 checks optional's constructor traits before the enclosing class is complete.
        Index() : nextSequence(0) {}
    };
    std::optional<Index> index;

    // The indexed path pays off only for larger queues; the 256-entry control tied.
    bool indexed() const { return capacity >= 512; }
    Entry eraseIndexed(uint64_t sequence);

  public:
    explicit Ieee802154PendingTransactions(size_t capacity);
    bool insert(const Entry& entry);
    std::optional<Entry> first(uint16_t panId, const Ieee802154Address& destination, simtime_t now) const;
    size_t count(uint16_t panId, const Ieee802154Address& destination, simtime_t now) const;
    std::vector<Ieee802154Address> addresses(uint16_t panId, simtime_t now, size_t byteBudget = std::numeric_limits<size_t>::max()) const;
    std::optional<Entry> remove(uint64_t token);
    std::vector<Entry> expire(simtime_t now);
    std::vector<Entry> clear();
    std::vector<Entry> removeFor(uint16_t panId, const Ieee802154Address& destination);
    std::optional<simtime_t> nextExpiry() const;
    size_t size() const { return index ? index->indexedEntries.size() : entries.size(); }
};

} // namespace inet
#endif
