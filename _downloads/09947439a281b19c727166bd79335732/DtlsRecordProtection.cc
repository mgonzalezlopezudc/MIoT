// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/transportlayer/dtls/DtlsRecordBytes.h"
#include "miot/transportlayer/dtls/DtlsRecordProtection.h"

#include "inet/common/packet/chunk/ByteCountChunk.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/packet/chunk/EncryptedChunk.h"
#include "miot/transportlayer/dtls/DtlsPlaintextHeader_m.h"

namespace inet::dtls {

void DtlsRecordProtection::protect(Packet *packet, uint8_t innerContentType, bool serializeRecords)
{
    // RFC 9846 Section 5.2: model the inner type and tag with retained plaintext, not cryptography.
    auto payloadOffset = packet->getFrontOffset();
    auto payloadLength = packet->getDataLength();
    auto payloadTags = packet->getRegionTags();
    auto trailer = makeShared<DtlsInnerContentType>();
    trailer->setContentType(innerContentType);
    packet->insertAtBack(trailer);
    if (serializeRecords)
        DtlsRecordBytes::appendTag(packet);
    else {
        auto content = packet->removeData();
        content->markImmutable();
        packet->insertData(makeShared<EncryptedChunk>(content, content->getChunkLength()));
        packet->insertAtBack(makeShared<ByteCountChunk>(B(TAG_BYTES)));
    }
    if (!serializeRecords && payloadLength > b(0))
        packet->getRegionTags().copyTags(payloadTags, payloadOffset, packet->getFrontOffset(), payloadLength);
}

bool DtlsRecordProtection::unprotect(Packet *packet, uint8_t& innerContentType, bool serializeRecords)
{
    // RFC 9846 Sections 5.2 and 5.4: discard trailing zero padding before extracting the inner type.
    if (packet->getDataLength() < B(TAG_BYTES + 1))
        return false;
    try {
        auto length = packet->getDataLength() - B(TAG_BYTES);
        if (length > B(MAX_INNER_BYTES) || length.get<b>() % 8 != 0)
            return false;
        Ptr<const Chunk> plaintext;
        if (serializeRecords) {
            if (!DtlsRecordBytes::hasValidTag(packet))
                return false;
            plaintext = packet->peekAtFront<BytesChunk>(length);
        }
        else {
            auto encrypted = packet->peekAtFront<EncryptedChunk>(length);
            if (!encrypted->getChunk() || encrypted->getChunk()->getChunkLength() != length)
                return false;
            plaintext = encrypted->getChunk();
        }
        Packet retained("DTLS retained plaintext", plaintext);
        while (retained.getDataLength() > b(0) && retained.peekAtBack<BytesChunk>(B(1))->getByte(0) == 0)
            retained.popAtBack(B(1));
        if (retained.getDataLength() == b(0))
            return false;
        auto trailer = retained.popAtBack<DtlsInnerContentType>(B(1));
        auto content = retained.peekData<Chunk>(Chunk::PF_ALLOW_EMPTY);
        if (content->getChunkLength() > B(MAX_CONTENT_BYTES))
            return false;
        auto type = trailer->getContentType();
        auto payloadTags = packet->getRegionTags();
        auto payloadOffset = packet->getFrontOffset();
        packet->removeData();
        if (content->getChunkLength() > b(0)) {
            packet->insertData(content);
            packet->getRegionTags().copyTags(payloadTags, payloadOffset, packet->getFrontOffset(), content->getChunkLength());
        }
        innerContentType = type;
        return true;
    }
    catch (const cRuntimeError&) {
        return false;
    }
}

} // namespace inet::dtls
