// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/transportlayer/dtls/DtlsRecordBytes.h"
#include "miot/transportlayer/dtls/Dtls12RecordProtection.h"

#include "inet/common/packet/chunk/ByteCountChunk.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/packet/chunk/EncryptedChunk.h"
#include "miot/transportlayer/dtls/Dtls12HelloVerifyRequest_m.h"
#include "miot/transportlayer/dtls/DtlsRecordProtection.h"

namespace inet::dtls {

uint64_t Dtls12RecordProtection::explicitNonce(uint16_t epoch, uint64_t sequence)
{
    if (epoch == 0 || sequence >= RECORD_LIMIT)
        throw cRuntimeError("Invalid DTLS 1.2 protected epoch or sequence");
    return (uint64_t(epoch) << 48) | sequence;
}

void Dtls12RecordProtection::protect(Packet *packet, uint16_t epoch, uint64_t sequence, bool serializeRecords)
{
    auto nonceValue = explicitNonce(epoch, sequence);
    auto length = packet->getDataLength();
    if (length.get<b>() % 8 != 0 || length > B(MAX_CONTENT_BYTES))
        throw cRuntimeError("Invalid DTLS 1.2 plaintext length");
    auto tags = packet->getRegionTags();
    auto offset = packet->getFrontOffset();
    if (serializeRecords)
        DtlsRecordBytes::appendTag(packet);
    else if (length > b(0)) {
        auto content = packet->removeData();
        content->markImmutable();
        packet->insertData(makeShared<EncryptedChunk>(content, length));
    }
    auto nonce = makeShared<Dtls12ExplicitNonce>();
    nonce->setValue(nonceValue);
    packet->insertAtFront(nonce);
    if (!serializeRecords)
        packet->insertAtBack(makeShared<ByteCountChunk>(B(TAG_BYTES)));
    if (!serializeRecords && length > b(0))
        packet->getRegionTags().copyTags(tags, offset, packet->getFrontOffset() + B(NONCE_BYTES), length);
}

bool Dtls12RecordProtection::unprotect(Packet *packet, uint16_t epoch, uint64_t sequence, bool serializeRecords)
{
    if (epoch == 0 || sequence >= RECORD_LIMIT || packet->getDataLength().get<b>() % 8 != 0 ||
        packet->getDataLength() < B(NONCE_BYTES + TAG_BYTES) || packet->getDataLength() > B(MAX_CONTENT_BYTES + NONCE_BYTES + TAG_BYTES))
        return false;
    try {
        Packet retained(*packet);
        auto nonce = retained.popAtFront<Dtls12ExplicitNonce>(B(NONCE_BYTES));
        if (nonce->getValue() != explicitNonce(epoch, sequence))
            return false;
        auto length = retained.getDataLength() - B(TAG_BYTES);
        Ptr<const Chunk> content;
        if (serializeRecords) {
            if (!DtlsRecordBytes::hasValidTag(&retained))
                return false;
            if (length > b(0))
                content = retained.peekAtFront<BytesChunk>(length);
        }
        else if (length > b(0)) {
            auto encrypted = retained.peekAtFront<EncryptedChunk>(length);
            if (!encrypted->getChunk() || encrypted->getChunkLength() != length || encrypted->getChunk()->getChunkLength() != length)
                return false;
            content = encrypted->getChunk();
        }
        else if (DtlsRecordBytes::hasValidTag(&retained))
            return false; // Empty legacy records have no EncryptedChunk to distinguish the two modes.
        auto tags = packet->getRegionTags();
        auto offset = packet->getFrontOffset() + B(NONCE_BYTES);
        packet->removeData();
        if (content) {
            packet->insertData(content);
            packet->getRegionTags().copyTags(tags, offset, packet->getFrontOffset(), length);
        }
        return true;
    }
    catch (const cRuntimeError&) {
        return false;
    }
}

void Dtls12RecordProtection::protectCid(Packet *packet, uint16_t epoch, uint64_t sequence, uint8_t contentType, bool serializeRecords)
{
    auto value = explicitNonce(epoch, sequence);
    if (packet->getDataLength().get<b>() % 8 != 0 || packet->getDataLength() >= B(MAX_CONTENT_BYTES) || contentType < 21 || contentType > 24)
        throw cRuntimeError("Invalid DTLS 1.2 CID plaintext");
    DtlsRecordProtection::protect(packet, contentType, serializeRecords);
    auto nonce = makeShared<Dtls12ExplicitNonce>();
    nonce->setValue(value);
    packet->insertAtFront(nonce);
}

bool Dtls12RecordProtection::unprotectCid(Packet *packet, uint16_t epoch, uint64_t sequence, uint8_t& contentType, bool serializeRecords)
{
    if (epoch == 0 || sequence >= RECORD_LIMIT || packet->getDataLength().get<b>() % 8 != 0 ||
        packet->getDataLength() < B(NONCE_BYTES + TAG_BYTES + 1) || packet->getDataLength() > B(MAX_CONTENT_BYTES + NONCE_BYTES + TAG_BYTES))
        return false;
    try {
        Packet candidate(*packet);
        if (candidate.popAtFront<Dtls12ExplicitNonce>(B(NONCE_BYTES))->getValue() != explicitNonce(epoch, sequence))
            return false;
        uint8_t type;
        if (!DtlsRecordProtection::unprotect(&candidate, type, serializeRecords) || type < 21 || type > 24)
            return false;
        auto tags = candidate.getRegionTags();
        auto offset = candidate.getFrontOffset();
        auto length = candidate.getDataLength();
        auto content = candidate.peekData<Chunk>(Chunk::PF_ALLOW_EMPTY);
        packet->removeData();
        if (length > b(0)) {
            packet->insertData(content);
            packet->getRegionTags().copyTags(tags, offset, packet->getFrontOffset(), length);
        }
        contentType = type;
        return true;
    }
    catch (const cRuntimeError&) {
        return false;
    }
}

} // namespace inet::dtls
