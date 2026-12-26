// Adapted from the INET 6LoWPAN branch's ICMPv6 serializer.
// Copyright (C) 2005 Christian Dankbar, Irene Ruengeler, Michael Tuexen, Andras Varga
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "miot/linklayer/lowpan/wire/Ipv6DuplicateAddressHeader_m.h"
#include "miot/routing/rpl/RplHeader_m.h"
#include "miot/linklayer/lowpan/wire/LowpanNdOption.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"
#include "inet/networklayer/icmpv6/Icmpv6HeaderSerializer.h"

namespace inet {

// INET 4.8 exports these functions from Icmpv6HeaderSerializer.cc but does
// not declare them in the header. Keep the standard option codecs in INET.
void serializeIpv6NdOptions(MemoryOutputStream&, const Ipv6NdOptions&);
void deserializeIpv6NdOptions(Ipv6NdMessage&, Ipv6NdOptions&, MemoryInputStream&);

namespace lowpan {

class LowpanNdSerializer : public Icmpv6HeaderSerializer
{
  protected:
    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

static Ipv6NdOptions& optionsOf(Ipv6NdMessage& message)
{
    if (auto rs = dynamic_cast<Ipv6RouterSolicitation *>(&message))
        return rs->getOptionsForUpdate();
    if (auto ra = dynamic_cast<Ipv6RouterAdvertisement *>(&message))
        return ra->getOptionsForUpdate();
    if (auto ns = dynamic_cast<Ipv6NeighbourSolicitation *>(&message))
        return ns->getOptionsForUpdate();
    if (auto na = dynamic_cast<Ipv6NeighbourAdvertisement *>(&message))
        return na->getOptionsForUpdate();
    return check_and_cast<Ipv6Redirect *>(&message)->getOptionsForUpdate();
}

static void writeDuplicateAddress(MemoryOutputStream& stream, const Ptr<const Chunk>& pkt)
{
    auto frame = check_and_cast<const Ipv6DuplicateAddressHeader *>(pkt.get());
    int code = frame->getCode();
    if (code < 0 || code > 4)
        throw cRuntimeError("Invalid duplicate-address message code");
    int ownershipLength = code == 0 ? 8 : 8 * code;
    if (frame->getRegistrationOwnershipVerifierArraySize() != size_t(ownershipLength) ||
            frame->getChunkLength() != B(24 + ownershipLength) || (code == 0 && frame->getTransactionId() != 0))
        throw cRuntimeError("Invalid duplicate-address message code or length");
    stream.writeByte(frame->getType());
    stream.writeByte(code);
    stream.writeUint16Be(frame->getChksum());
    stream.writeByte(frame->getStatus());
    stream.writeByte(frame->getTransactionId());
    stream.writeUint16Be(frame->getRegistrationLifetime());
    for (int i = 0; i < ownershipLength; i++)
        stream.writeByte(frame->getRegistrationOwnershipVerifier(i));
    stream.writeIpv6Address(frame->getRegisteredAddress());
}

static Ptr<Chunk> readDuplicateAddress(MemoryInputStream& stream)
{
    auto type = static_cast<Icmpv6Type>(stream.readByte());
    int subcode = stream.readByte();
    auto chksum = stream.readUint16Be();
    auto duplicateAddress = makeShared<Ipv6DuplicateAddressHeader>();
    duplicateAddress->setChksum(chksum);
    duplicateAddress->setChecksumMode(CHECKSUM_COMPUTED);
    duplicateAddress->setType(type);
    // RFC 8505 section 4.2: the receiver ignores the Code Prefix.
    int code = subcode & 0x0f;
    duplicateAddress->setCode(code);
    if (code > 4) {
        duplicateAddress->markIncorrect();
        return duplicateAddress;
    }
    duplicateAddress->setStatus(stream.readByte());
    int transactionId = stream.readByte();
    duplicateAddress->setTransactionId(code == 0 ? 0 : transactionId);
    duplicateAddress->setRegistrationLifetime(stream.readUint16Be());
    int ownershipLength = code == 0 ? 8 : 8 * code;
    duplicateAddress->setRegistrationOwnershipVerifierArraySize(ownershipLength);
    for (int i = 0; i < ownershipLength; i++)
        duplicateAddress->setRegistrationOwnershipVerifier(i, stream.readByte());
    duplicateAddress->setRegisteredAddress(stream.readIpv6Address());
    return duplicateAddress;
}

void LowpanNdSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    if (auto rpl = dynamicPtrCast<const RplHeader>(chunk)) {
        stream.writeByte(rpl->getType());
        stream.writeByte(rpl->getCode());
        stream.writeUint16Be(rpl->getChksum());
        for (size_t i = 0; i < rpl->getBodyArraySize(); i++)
            stream.writeByte(rpl->getBody(i));
        return;
    }
    if (dynamicPtrCast<const Ipv6DuplicateAddressHeader>(chunk))
        return writeDuplicateAddress(stream, chunk);
    if (!dynamicPtrCast<const Ipv6NdMessage>(chunk))
        return Icmpv6HeaderSerializer::serializeFields(stream, chunk);

    // Serialize the fixed fields with INET. Serialize options in their original
    // order, including native EUI-64 addresses and unrecognized option codes.
    auto fixed = staticPtrCast<Ipv6NdMessage>(chunk->dupShared());
    auto& options = optionsOf(*fixed);
    Ipv6NdOptions original(options);
    options.setOptionArraySize(0);
    Icmpv6HeaderSerializer::serializeFields(stream, fixed);
    for (size_t i = 0; i < original.getOptionArraySize(); ++i) {
        auto option = original.getOption(i);
        if (dynamic_cast<const LowpanNdOption *>(option) || typeid(*option) == typeid(Ipv6NdOption)) {
            int length = option->getOptionLength();
            if (length < 1 || length > 255 || option->getPaddingBytesArraySize() != size_t(8 * length - 2))
                throw cRuntimeError("Invalid raw IPv6ND option length");
            stream.writeByte(getNdOptionType(option));
            stream.writeByte(length);
            for (size_t j = 0; j < option->getPaddingBytesArraySize(); ++j)
                stream.writeByte(option->getPaddingBytes(j));
        }
        else {
            Ipv6NdOptions standard;
            standard.appendOption(option->dup());
            serializeIpv6NdOptions(stream, standard);
        }
    }
}

const Ptr<Chunk> LowpanNdSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const
{
    if (stream.getRemainingLength() < B(4))
        return Icmpv6HeaderSerializer::deserializeFields(stream, typeInfo);
    auto start = stream.getPosition();
    auto type = stream.readByte();
    stream.seek(start);
    int fixedLength;
    switch (type) {
        case ICMPv6_RPL: {
            auto rpl = makeShared<RplHeader>();
            stream.readByte();
            rpl->setCode(stream.readByte());
            rpl->setChksum(stream.readUint16Be());
            rpl->setChecksumMode(CHECKSUM_COMPUTED);
            rpl->setBodyArraySize(B(stream.getRemainingLength()).get());
            for (size_t i = 0; i < rpl->getBodyArraySize(); i++)
                rpl->setBody(i, stream.readByte());
            return rpl;
        }
        case ICMPv6_DUPLICATE_ADDRESS_REQUEST:
        case ICMPv6_DUPLICATE_ADDRESS_CONFIRMATION:
            return readDuplicateAddress(stream);
        case ICMPv6_ROUTER_SOL: fixedLength = 8; break;
        case ICMPv6_ROUTER_AD: fixedLength = 16; break;
        case ICMPv6_NEIGHBOUR_SOL:
        case ICMPv6_NEIGHBOUR_AD: fixedLength = 24; break;
        case ICMPv6_REDIRECT: fixedLength = 40; break;
        default: return Icmpv6HeaderSerializer::deserializeFields(stream, typeInfo);
    }
    if (stream.getRemainingLength() <= B(fixedLength))
        return Icmpv6HeaderSerializer::deserializeFields(stream, typeInfo);
    MemoryInputStream fixed(stream.getData(), start + B(fixedLength), start);
    auto message = staticPtrCast<Ipv6NdMessage>(Icmpv6HeaderSerializer::deserializeFields(fixed, typeInfo));
    stream.seek(fixed.getPosition());
    auto& options = optionsOf(*message);
    while (stream.getRemainingLength() != b(0)) {
        auto position = stream.getPosition();
        uint8_t code = stream.readByte();
        int length = stream.readByte();
        bool address = code == IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION || code == IPv6ND_TARGET_LINK_LAYER_ADDR_OPTION;
        bool standard = (address && length == 1) || code == IPv6ND_PREFIX_INFORMATION ||
                code == IPv6ND_REDIRECTED_HEADER || code == IPv6ND_MTU ||
                code == IPv6ND_ADVERTISEMENT_INTERVAL || code == IPv6ND_HOME_AGENT_INFORMATION_OPTION;
        auto end = position + B(8 * length);
        if (!length || end > stream.getLength() || (code == IPv6ND_PREFIX_INFORMATION && length < 4)) {
            message->markIncorrect();
            stream.seek(stream.getLength());
            break;
        }
        if (standard) {
            MemoryInputStream one(stream.getData(), end, position);
            deserializeIpv6NdOptions(*message, options, one);
            if (one.isReadBeyondEnd())
                message->markIncorrect();
            stream.seek(end);
        }
        else {
            Ipv6NdOption *option = address ? new Ipv6NdOption() : new LowpanNdOption(code);
            if (address)
                option->setType(static_cast<Ipv6NdOptionTypes>(code));
            option->setOptionLength(length);
            option->setPaddingBytesArraySize(8 * length - 2);
            for (int i = 0; i < 8 * length - 2; ++i)
                option->setPaddingBytes(i, stream.readByte());
            options.appendOption(option);
        }
    }
    return message;
}

// Install after INET has populated the registry. In 4.8 replacement leaves
// ownership of the previous instance with the caller.
static void registerNdSerializers()
{
    auto& registry = ChunkSerializerRegistry::getInstance();
    for (auto type : {&typeid(Icmpv6Header), &typeid(Ipv6RouterSolicitation), &typeid(Ipv6RouterAdvertisement),
            &typeid(Ipv6NeighbourSolicitation), &typeid(Ipv6NeighbourAdvertisement), &typeid(Ipv6Redirect)}) {
        auto previous = registry.getSerializer(*type);
        if (typeid(*previous) != typeid(Icmpv6HeaderSerializer))
            throw cRuntimeError("MIoT requires the INET 4.8 ICMPv6 serializer for %s", type->name());
        registry.registerSerializer(*type, new LowpanNdSerializer());
        delete previous;
    }
}

Register_Serializer(RplHeader, LowpanNdSerializer);
Register_Serializer(Ipv6DuplicateAddressHeader, LowpanNdSerializer);
EXECUTE_ON_SIMULATION_LIFECYCLE_EVENT(LF_POST_NETWORK_SETUP, registerNdSerializers());

} // namespace lowpan
} // namespace inet
