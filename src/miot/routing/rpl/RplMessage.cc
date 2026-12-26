// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/rpl/RplMessage.h"

namespace inet::rpl {

Ptr<RplHeader> RplMessage::encode() const
{
    std::vector<uint8_t> bytes;
    auto put16 = [&](int n) {
        bytes.push_back(n >> 8);
        bytes.push_back(n);
    };
    auto putAddress = [&](const Ipv6Address& address) {
        for (int i = 0; i < 4; i++) {
            put16(address.words()[i] >> 16);
            put16(address.words()[i] & 0xffff);
        }
    };
    switch (code) {
        case DIS:
            bytes = {0, 0};
            break;
        case DIO:
            bytes = {instance, version};
            put16(rank);
            bytes.insert(bytes.end(), {uint8_t(0x80 | (mode << 3)), dtsn, 0, 0});
            putAddress(dodag);
            bytes.insert(bytes.end(), {4, 14, configurationFlags, doublings, intervalMin, redundancy, 0, 0});
            put16(minHop);
            put16(ocp);
            bytes.insert(bytes.end(), {0, lifetime});
            put16(lifetimeUnit);
            break;
        case DAO:
        case DCO:
            bytes = {instance, uint8_t(ack ? 0x80 : 0), status, sequence, 5, uint8_t(18 + rovr.size()),
                    uint8_t((proxy ? 0x40 : 0) | (rovr.size() / 8)), 128};
            putAddress(target);
            bytes.insert(bytes.end(), rovr.begin(), rovr.end());
            bytes.insert(bytes.end(), {6, uint8_t(parent.isUnspecified() ? 4 : 20), uint8_t(external ? 0x80 : 0),
                    0x80, pathSequence, lifetime});
            if (!parent.isUnspecified())
                putAddress(parent);
            break;
        case DCO_ACK:
        case DAO_ACK:
            bytes = {instance, 0, sequence, status};
            break;
    }
    auto header = makeShared<RplHeader>();
    header->setCode(code);
    header->setBodyArraySize(bytes.size());
    for (size_t i = 0; i < bytes.size(); i++)
        header->setBody(i, bytes[i]);
    header->setChunkLength(B(4 + bytes.size()));
    header->setChecksumMode(CHECKSUM_COMPUTED);
    return header;
}

bool RplMessage::decode(const RplHeader& header)
{
    auto byte = [&](size_t i) { return header.getBody(i); };
    auto word = [&](size_t i) { return uint16_t((byte(i) << 8) | byte(i + 1)); };
    auto address = [&](size_t i) {
        Ipv6Address result;
        for (int j = 0; j < 4; j++, i += 4)
            result.words()[j] = (uint32_t(word(i)) << 16) | word(i + 2);
        return result;
    };
    static const size_t fixed[] = {2, 24, 4, 4, 0, 0, 0, 4, 4};
    size_t size = header.getBodyArraySize();
    if (header.getCode() > DCO_ACK || !fixed[header.getCode()] || size < fixed[header.getCode()])
        return false;
    code = static_cast<Code>(header.getCode());
    instance = byte(0);
    size_t offset = fixed[code];
    if (code == DIO) {
        version = byte(1);
        rank = word(2);
        mode = (byte(4) >> 3) & 7;
        dtsn = byte(5);
        dodag = address(8);
    }
    bool advertisement = code == DAO || code == DCO;
    if (advertisement || code == DAO_ACK || code == DCO_ACK) {
        ack = byte(1) & 0x80;
        sequence = byte(advertisement ? 3 : 2);
        status = byte(advertisement ? 2 : 3);
        if (byte(1) & (advertisement ? 0x40 : 0x80)) {
            if (size < offset + 16)
                return false;
            dodag = address(offset);
            offset += 16;
        }
    }
    bool configuration = false, transit = false, solicited = false, hasTarget = false;
    while (offset < size) {
        auto type = byte(offset++);
        if (!type) // Pad1
            continue;
        if (offset >= size)
            return false;
        size_t length = byte(offset++);
        if (length > size - offset)
            return false;
        if (type == 4 && code == DIO) {
            if (configuration || length != 14 || word(offset + 12) == 0)
                return false;
            configuration = true;
            configurationFlags = byte(offset) & 0x70;
            lifetimeUnit = word(offset + 12);
            doublings = byte(offset + 1);
            intervalMin = byte(offset + 2);
            redundancy = byte(offset + 3);
            minHop = word(offset + 6);
            ocp = word(offset + 8);
            lifetime = byte(offset + 11);
        }
        else if (type == 5 && advertisement) {
            if (hasTarget || length < 18 || byte(offset + 1) != 128 || (byte(offset) & 15) > 4 ||
                    length != size_t(18 + 8 * (byte(offset) & 15)))
                return false;
            target = address(offset + 2);
            proxy = byte(offset) & 0x40;
            for (size_t i = 18; i < length; ++i)
                rovr.push_back(byte(offset + i));
            hasTarget = true;
        }
        else if (type == 6 && advertisement) {
            if (!hasTarget || transit || (length != 4 && length != 20))
                return false;
            transit = true;
            external = byte(offset) & 0x80;
            pathSequence = byte(offset + 2);
            lifetime = byte(offset + 3);
            if (length == 20)
                parent = address(offset + 4);
        }
        else if (type == 7 && code == DIS) {
            if (solicited || length != 19)
                return false;
            solicited = true;
            instance = byte(offset);
            predicates = byte(offset + 1);
            dodag = address(offset + 2);
            version = byte(offset + 18);
        }
        offset += length; // Skip unknown options as specified by RFC 6550 section 6.7.
    }
    return (code != DIO || configuration) && (!advertisement || transit);
}

} // namespace inet::rpl
