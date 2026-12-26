// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanRplCodec.h"
#include "miot/routing/rpl/RplHeader_m.h"
#include "inet/common/packet/chunk/SequenceChunk.h"
#include "inet/common/packet/chunk/BytesChunk.h"

namespace inet::lowpan {

using Bytes = std::vector<uint8_t>;

static void appendAddress(Bytes& bytes, const Ipv6Address& address, int width = 16)
{
    for (int i = 16 - width; i < 16; ++i)
        bytes.push_back(address.words()[i / 4] >> (24 - 8 * (i % 4)));
}

static Ipv6Address readAddress(const Bytes& bytes, size_t offset, int width, const Ipv6Address& reference)
{
    auto result = reference.getPrefix(8 * (16 - width));
    for (int i = 16 - width; i < 16; ++i)
        result.words()[i / 4] |= uint32_t(bytes[offset++]) << (24 - 8 * (i % 4));
    return result;
}

LowpanNhcCodec::Result LowpanRplCodec::encode(const Packet& packet, const LowpanAddress& source,
        const LowpanAddress& destination, const LowpanContextTable *contexts, simtime_t now)
{
    auto header = makeShared<Ipv6Header>(*packet.peekAtFront<Ipv6Header>());
    if (header->getProtocolId() != IP_PROT_IPv6EXT_HOP || header->getPayloadLength() < B(8))
        return {};
    auto rpi = packet.peekDataAt<BytesChunk>(B(40), B(8))->getBytes();
    if (rpi[1] || (rpi[2] != 0x63 && rpi[2] != 0x23) || rpi[3] != 4)
        return {};
    Bytes prefix{0xf1};
    int expanded = 8;
    auto protocol = IpProtocolId(rpi[0]);
    if (protocol == IP_PROT_IPv6EXT_ROUTING) {
        if (header->getPayloadLength() < B(16))
            return {};
        auto fixed = packet.peekDataAt<BytesChunk>(B(48), B(8))->getBytes();
        unsigned count = fixed[3];
        if (fixed[2] != 3 || !count || fixed[1] != count * 2 || fixed[4] || fixed[5])
            return {};
        expanded += 8 + count * 16;
        if (header->getPayloadLength() < B(expanded))
            return {};
        auto path = packet.peekDataAt<BytesChunk>(B(56), B(16 * count))->getBytes();
        auto reference = header->getSrcAddress();
        auto hop = header->getDestAddress();
        int type = 0;
        std::vector<Ipv6Address> hops;
        for (unsigned i = 0; i < count; ++i) {
            while (type < 4 && !hop.matches(reference, 8 * (16 - (1 << type))))
                type++;
            hops.push_back(hop);
            reference = hop;
            hop = readAddress(path, 16 * i, 16, reference);
        }
        // Only the remaining routers are in SRH-6LoRH. The final destination
        // belongs in IPHC, including when its IID matches the MAC peer.
        header->setDestAddress(hop);
        for (unsigned i = 0; i < count; i += 32) {
            int n = std::min(32u, count - i);
            prefix.push_back(0x80 | (n - 1));
            prefix.push_back(type);
            for (int j = 0; j < n; ++j)
                appendAddress(prefix, hops[i + j], 1 << type);
        }
        protocol = IpProtocolId(fixed[0]);
    }
    prefix.push_back(0x80 | ((rpi[4] & 0xe0) >> 3) | (rpi[5] ? 0 : 2) | (rpi[7] ? 0 : 1));
    prefix.push_back(5);
    if (rpi[5])
        prefix.push_back(rpi[5]);
    prefix.push_back(rpi[6]);
    if (rpi[7])
        prefix.push_back(rpi[7]);
    header->setProtocolId(protocol);
    header->setPayloadLength(header->getPayloadLength() - B(expanded));
    if (header->getPayloadLength() <= B(0))
        return {};
    Packet inner("IPHC", header);
    inner.insertAtBack(packet.peekDataAt(B(40 + expanded), header->getPayloadLength()));
    auto result = LowpanNhcCodec::encode(inner, source, destination, contexts, now);
    if (!result.header)
        return {};
    auto chain = makeShared<SequenceChunk>();
    auto encoded = makeShared<BytesChunk>(prefix);
    encoded->markImmutable();
    chain->insertAtBack(encoded);
    chain->insertAtBack(result.header);
    chain->markImmutable();
    EV_INFO << "6LoRH encoded=" << prefix.size() << " expanded=" << expanded << endl;
    return {chain, result.originalLength + expanded, result.encodedLength + int(prefix.size())};
}

bool LowpanRplCodec::parse(const Bytes& bytes, Prefix& result)
{
    size_t i = 0;
    auto& entries = result.entries;
    while (i + 2 <= bytes.size() && (bytes[i] & 0xe0) == 0x80 && bytes[i + 1] < 5) {
        unsigned count = (bytes[i] & 31) + 1, width = 1u << bytes[i + 1];
        i += 2;
        if (i + width * count > bytes.size() || entries.size() + count > 127)
            return false;
        for (unsigned j = 0; j < count; j++, i += width)
            entries.emplace_back(i, width);
    }
    if (i + 3 > bytes.size() || (bytes[i] & 0xe0) != 0x80 || bytes[i + 1] != 5)
        return false;
    auto flags = result.flags = bytes[i];
    i += 2;
    if (i + 1 + !(flags & 2) + !(flags & 1) >= bytes.size())
        return false;
    result.instance = (flags & 2) ? 0 : bytes[i++];
    result.high = bytes[i++];
    result.low = (flags & 1) ? 0 : bytes[i++];
    if ((bytes[i] & 0xe0) != 0x60)
        return false;
    result.length = i;
    return true;
}

bool LowpanRplCodec::decode(Packet *packet, int originalSize, const LowpanAddress& source,
        const LowpanAddress& destination, const LowpanContextTable *contexts, simtime_t now, uint8_t optionType)
{
    auto bytes = packet->peekDataAsBytes()->getBytes();
    Prefix prefix;
    if (!parse(bytes, prefix))
        return false;
    auto& entries = prefix.entries;
    int expanded = entries.empty() ? 8 : 16 + 16 * entries.size();
    if (originalSize >= 0 && originalSize < 40 + expanded)
        return false;
    packet->popAtFront(B(prefix.length));
    auto result = LowpanNhcCodec::decode(*packet, originalSize < 0 ? -1 : originalSize - expanded,
            source, destination, contexts, now);
    if (!result.header)
        return false;
    packet->popAtFront(B(result.encodedLength));
    packet->trimFront();
    packet->insertAtFront(result.header);
    auto header = packet->removeAtFront<Ipv6Header>();
    auto protocol = header->getProtocolId();
    if (protocol != IP_PROT_UDP && protocol != IP_PROT_IPv6_ICMP)
        return false;
    Bytes ext{uint8_t(protocol), 0, optionType, 4, uint8_t((prefix.flags & 0x1c) << 3),
            prefix.instance, prefix.high, prefix.low};
    if (!entries.empty()) {
        ext[0] = IP_PROT_IPv6EXT_ROUTING;
        ext.insert(ext.end(), {uint8_t(protocol), uint8_t(entries.size() * 2), 3, uint8_t(entries.size()), 0, 0, 0, 0});
        auto reference = header->getSrcAddress();
        auto final = header->getDestAddress();
        for (auto [offset, width] : entries) {
            reference = readAddress(bytes, offset, width, reference);
            if (offset == entries.front().first)
                header->setDestAddress(reference);
            else
                appendAddress(ext, reference);
        }
        appendAddress(ext, final);
    }
    header->setProtocolId(IP_PROT_IPv6EXT_HOP);
    header->setPayloadLength(header->getPayloadLength() + B(expanded));
    packet->insertAtFront(makeShared<BytesChunk>(ext));
    packet->insertAtFront(header);
    packet->addRegionTagIfAbsent<RplCompressed>(packet->getFrontOffset(), B(1));
    EV_INFO << "6LoRH decoded hops=" << entries.size() << " option=" << int(optionType) << endl;
    return true;
}

} // namespace inet::lowpan
