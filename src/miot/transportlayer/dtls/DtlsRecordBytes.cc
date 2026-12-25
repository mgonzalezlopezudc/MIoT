// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/transportlayer/dtls/DtlsRecordBytes.h"

#include <algorithm>
#include <array>
#include "inet/common/checksum/Checksum.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "miot/transportlayer/dtls/Dtls12RecordProtection.h"
#include "miot/transportlayer/dtls/DtlsRecordProtection.h"

namespace inet::dtls {

// Keep the modeled tag size so the on-air length and MTU budget are unchanged.
static constexpr std::array<uint8_t, 12> marker{'M','I','o','T','-','D','T','L','S','-','1',0};
static_assert(marker.size() + 4 == DtlsRecordProtection::TAG_BYTES);
static_assert(DtlsRecordProtection::TAG_BYTES == Dtls12RecordProtection::TAG_BYTES);

void DtlsRecordBytes::appendTag(Packet *packet)
{
    auto checksum = packet->getDataLength() == b(0) ? 0u : crc32_iso_hdlc(packet->peekDataAsBytes()->getBytes());
    std::vector<uint8_t> tag(marker.begin(), marker.end());
    for (int shift = 24; shift >= 0; shift -= 8)
        tag.push_back(uint8_t(checksum >> shift));
    packet->insertAtBack(makeShared<BytesChunk>(tag));
}

bool DtlsRecordBytes::hasValidTag(const Packet *packet)
{
    if (packet->getDataLength() < B(DtlsRecordProtection::TAG_BYTES))
        return false;
    auto chunk = packet->peekDataAsBytes();
    const auto& bytes = chunk->getBytes();
    auto size = bytes.size() - DtlsRecordProtection::TAG_BYTES;
    if (!std::equal(marker.begin(), marker.end(), bytes.begin() + size))
        return false;
    auto checksum = crc32_iso_hdlc(bytes.data(), size);
    for (int i = 0; i < 4; ++i)
        if (bytes[size + marker.size() + i] != uint8_t(checksum >> (24 - 8 * i)))
            return false;
    return true;
}

} // namespace inet::dtls
