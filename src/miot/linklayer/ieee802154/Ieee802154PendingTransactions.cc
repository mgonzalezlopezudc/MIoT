// SPDX-License-Identifier: LGPL-3.0-or-later
//
#include "miot/linklayer/ieee802154/Ieee802154PendingTransactions.h"
#include <algorithm>

namespace inet {

Ieee802154PendingTransactions::Ieee802154PendingTransactions(size_t capacity) : capacity(capacity)
{
    if (capacity == 0)
        throw cRuntimeError("IEEE 802.15.4 pending transaction capacity must be positive");
    if (indexed())
        index.emplace();
}

Ieee802154PendingTransactions::Entry Ieee802154PendingTransactions::eraseIndexed(uint64_t sequence)
{
    auto slot = index->indexedEntries.find(sequence);
    Entry result = slot->second;
    auto device = index->destinations.find({result.panId, result.destination});
    device->second.erase(sequence);
    if (device->second.empty())
        index->destinations.erase(device);
    index->expirations.erase({result.expiresAt, sequence});
    index->tokens.erase(result.token);
    index->indexedEntries.erase(slot);
    return result;
}

bool Ieee802154PendingTransactions::insert(const Entry& entry)
{
    if (!entry.frame || entry.destination.isNone())
        throw cRuntimeError("IEEE 802.15.4 pending transaction needs a frame and destination");
    if (indexed()) {
        if (index->tokens.count(entry.token))
            throw cRuntimeError("Duplicate IEEE 802.15.4 pending transaction token");
        if (index->indexedEntries.size() == capacity)
            return false;
        if (index->nextSequence == std::numeric_limits<uint64_t>::max()) {
            if (!index->indexedEntries.empty())
                throw cRuntimeError("IEEE 802.15.4 pending transaction sequence exhausted");
            index->nextSequence = 0;
        }
        auto sequence = index->nextSequence++;
        index->indexedEntries.emplace(sequence, entry);
        index->tokens.emplace(entry.token, sequence);
        index->destinations[{entry.panId, entry.destination}].insert(sequence);
        index->expirations.emplace(entry.expiresAt, sequence);
        return true;
    }
    for (const auto& existing : entries)
        if (existing.token == entry.token)
            throw cRuntimeError("Duplicate IEEE 802.15.4 pending transaction token");
    // IEEE Std 802.15.4-2024, 10.22.2: overflow does not replace an older transaction.
    if (entries.size() == capacity)
        return false;
    entries.push_back(entry);
    return true;
}

std::optional<Ieee802154PendingTransactions::Entry> Ieee802154PendingTransactions::first(
        uint16_t panId, const Ieee802154Address& destination, simtime_t now) const
{
    if (indexed()) {
        auto device = index->destinations.find({panId, destination});
        if (device != index->destinations.end())
            for (auto sequence : device->second) {
                const auto& entry = index->indexedEntries.at(sequence);
                if (now < entry.expiresAt)
                    return entry;
            }
        return {};
    }
    // IEEE Std 802.15.4-2024, 10.22.2: FIFO for each device, independent of other devices.
    for (const auto& entry : entries)
        if (entry.panId == panId && entry.destination == destination && now < entry.expiresAt)
            return entry;
    return {};
}

size_t Ieee802154PendingTransactions::count(uint16_t panId, const Ieee802154Address& destination, simtime_t now) const
{
    if (indexed()) {
        auto device = index->destinations.find({panId, destination});
        if (device == index->destinations.end())
            return 0;
        return std::count_if(device->second.begin(), device->second.end(), [&](uint64_t sequence) {
            return now < index->indexedEntries.at(sequence).expiresAt;
        });
    }
    size_t result = 0;
    for (const auto& entry : entries)
        if (entry.panId == panId && entry.destination == destination && now < entry.expiresAt)
            ++result;
    return result;
}

std::vector<Ieee802154Address> Ieee802154PendingTransactions::addresses(uint16_t panId, simtime_t now, size_t byteBudget) const
{
    std::vector<Ieee802154Address> result;
    auto consider = [&](const Entry& entry) {
        if (entry.panId == panId && now < entry.expiresAt && !entry.destination.isBroadcast() &&
                !entry.destination.isExtendedGroup() && std::find(result.begin(), result.end(), entry.destination) == result.end()) {
            size_t length = entry.destination.isShort() ? 2 : 8;
            if (result.size() == 7 || length > byteBudget)
                return false;
            result.push_back(entry.destination);
            byteBudget -= length;
        }
        return true;
    };
    if (indexed()) {
        for (const auto& [sequence, entry] : index->indexedEntries)
            if (!consider(entry))
                break;
    }
    else {
        for (const auto& entry : entries)
            if (!consider(entry))
                break;
    }
    // IEEE Std 802.15.4-2024, 7.3.1.6: short addresses precede extended addresses.
    std::stable_partition(result.begin(),result.end(),[](const auto& address) { return address.isShort(); });
    return result;
}

std::optional<Ieee802154PendingTransactions::Entry> Ieee802154PendingTransactions::remove(uint64_t token)
{
    if (indexed()) {
        auto found = index->tokens.find(token);
        return found == index->tokens.end() ? std::optional<Entry>{} : eraseIndexed(found->second);
    }
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (it->token == token) {
            auto result = *it;
            entries.erase(it);
            return result;
        }
    }
    return {};
}

std::vector<Ieee802154PendingTransactions::Entry> Ieee802154PendingTransactions::expire(simtime_t now)
{
    std::vector<Entry> result;
    if (indexed()) {
        std::vector<uint64_t> expired;
        for (auto it = index->expirations.begin(); it != index->expirations.end() && it->first <= now; ++it)
            expired.push_back(it->second);
        // Terminal callbacks follow insertion order, not deadline order.
        std::sort(expired.begin(), expired.end());
        result.reserve(expired.size());
        for (auto sequence : expired)
            result.push_back(eraseIndexed(sequence));
        return result;
    }
    for (auto it = entries.begin(); it != entries.end();) {
        if (it->expiresAt <= now) {
            result.push_back(*it);
            it = entries.erase(it);
        }
        else
            ++it;
    }
    return result;
}

std::vector<Ieee802154PendingTransactions::Entry> Ieee802154PendingTransactions::clear()
{
    if (indexed()) {
        std::vector<Entry> result;
        result.reserve(index->indexedEntries.size());
        for (const auto& [sequence, entry] : index->indexedEntries)
            result.push_back(entry);
        index->indexedEntries.clear();
        index->tokens.clear();
        index->destinations.clear();
        index->expirations.clear();
        index->nextSequence = 0;
        return result;
    }
    std::vector<Entry> result(entries.begin(), entries.end());
    entries.clear();
    return result;
}

std::vector<Ieee802154PendingTransactions::Entry> Ieee802154PendingTransactions::removeFor(
        uint16_t panId, const Ieee802154Address& destination)
{
    if (indexed()) {
        auto device = index->destinations.find({panId, destination});
        if (device == index->destinations.end())
            return {};
        std::vector<uint64_t> sequences(device->second.begin(), device->second.end());
        std::vector<Entry> result;
        result.reserve(sequences.size());
        for (auto sequence : sequences)
            result.push_back(eraseIndexed(sequence));
        return result;
    }
    std::vector<Entry> result;
    for (auto it = entries.begin(); it != entries.end();) {
        if (it->panId == panId && it->destination == destination) {
            result.push_back(*it);
            it = entries.erase(it);
        }
        else
            ++it;
    }
    return result;
}

std::optional<simtime_t> Ieee802154PendingTransactions::nextExpiry() const
{
    if (indexed())
        return index->expirations.empty() ? std::optional<simtime_t>{} : index->expirations.begin()->first;
    std::optional<simtime_t> result;
    for (const auto& entry : entries)
        if (!result || entry.expiresAt < *result)
            result = entry.expiresAt;
    return result;
}

} // namespace inet
