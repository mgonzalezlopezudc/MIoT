//
// Adapted from INET 4.8.0 PcapReader.cc
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "miot/common/packet/recorder/MiotPcapReader.h"

#include <cstring>
#include <memory>

#include "inet/common/FcsInd_m.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/packet/recorder/IPcapWriter.h"

namespace inet {

namespace {

uint32_t swap32(uint32_t value)
{
    return (value >> 24) | ((value >> 8) & 0xff00) | ((value << 8) & 0xff0000) | (value << 24);
}

// Radiotap uses little-endian fields even in a big-endian PCAP. Flags
// follow the entire presence bitmap and the optional eight-byte TSFT.
bool radiotapHasFcs(const std::vector<uint8_t>& bytes, size_t headerLength)
{
    size_t fields = 8;
    while (bytes[fields - 1] & 0x80) {
        fields += 4;
        if (fields > headerLength)
            throw cRuntimeError("Truncated radiotap presence bitmap");
    }
    if (bytes[4] & 1)
        fields = ((fields + 7) & ~size_t(7)) + 8;
    if (fields > headerLength || ((bytes[4] & 2) && fields == headerLength))
        throw cRuntimeError("Truncated radiotap fields");
    return (bytes[4] & 2) && (bytes[fields] & 0x10);
}

} // namespace

std::pair<PcapRecordTime, Packet *> MiotPcapReader::readPacket()
{
    if (!isOpen())
        throw cRuntimeError("Cannot read packet: pcap input file is not open");
    pcaprec_hdr record;
    size_t count = fread(&record, 1, sizeof(record), file);
    if (count == 0 && feof(file) && !ferror(file))
        return {PcapRecordTime(), nullptr};
    if (count != sizeof(record))
        throw cRuntimeError("Cannot read complete PCAP record header");

    // Decode lengths before sizing or reading the payload. Keep INET 4.8's
    // 64 KiB capture limit, independent of the original on-wire length.
    if (swapByteOrder) {
        record.ts_sec = swap32(record.ts_sec);
        record.ts_usec = swap32(record.ts_usec);
        record.incl_len = swap32(record.incl_len);
        record.orig_len = swap32(record.orig_len);
    }
    if (record.incl_len > 65536 || record.incl_len > fileHeader.snaplen || record.incl_len > record.orig_len)
        throw cRuntimeError("Invalid PCAP captured length %u (snaplen %u, original %u)",
                record.incl_len, fileHeader.snaplen, record.orig_len);
    if (!record.incl_len)
        throw cRuntimeError("Empty PCAP record");
    std::vector<uint8_t> bytes(record.incl_len);
    if (fread(bytes.data(), 1, bytes.size(), file) != bytes.size())
        throw cRuntimeError("Cannot read complete PCAP record data");

    const Protocol *protocol = nullptr;
    size_t offset = 0;
    bool fcsKnown = false;
    bool hasFcs = false;
    switch (fileHeader.network) {
        case LINKTYPE_NULL: {
            offset = 4;
            if (offset > bytes.size())
                throw cRuntimeError("PCAP loopback header exceeds captured length");
            uint32_t family;
            std::memcpy(&family, bytes.data(), sizeof(family));
            if (swapByteOrder)
                family = swap32(family);
            if (family == 2)
                protocol = &Protocol::ipv4;
            else if (family == 24 || family == 28 || family == 30)
                protocol = &Protocol::ipv6;
            break;
        }
        case LINKTYPE_ETHERNET: protocol = &Protocol::ethernetMac; break;
        case LINKTYPE_RAW: protocol = (bytes[0] >> 4) == 6 ? &Protocol::ipv6 : &Protocol::ipv4; break;
        case LINKTYPE_IPV4: protocol = &Protocol::ipv4; break;
        case LINKTYPE_IPV6: protocol = &Protocol::ipv6; break;
        case LINKTYPE_IEEE802_11: protocol = &Protocol::ieee80211Mac; break;
        case LINKTYPE_IEEE802_15_4:
        case LINKTYPE_IEEE802_15_4_NOFCS:
            protocol = &Protocol::ieee802154;
            fcsKnown = true;
            hasFcs = fileHeader.network == LINKTYPE_IEEE802_15_4;
            break;
        case LINKTYPE_IEEE802_11_RADIOTAP:
            if (bytes.size() < 8)
                throw cRuntimeError("Truncated radiotap header");
            offset = bytes[2] | (bytes[3] << 8);
            if (offset < 8)
                throw cRuntimeError("Invalid radiotap header length");
            if (offset > bytes.size())
                throw cRuntimeError("PCAP radiotap header exceeds captured length");
            protocol = &Protocol::ieee80211Mac;
            fcsKnown = true;
            hasFcs = radiotapHasFcs(bytes, offset);
            break;
        case LINKTYPE_PPP_WITH_DIR: protocol = &Protocol::ppp; break;
    }
    if (offset == bytes.size())
        throw cRuntimeError("PCAP record contains only a link header");
    bytes.erase(bytes.begin(), bytes.begin() + offset);
    auto data = makeShared<BytesChunk>(bytes);
    if (record.incl_len < record.orig_len)
        data->markIncomplete();
    auto packet = std::make_unique<Packet>(nullptr, data);
    if (protocol)
        packet->addTag<PacketProtocolTag>()->setProtocol(protocol);
    // FcsInd describes the capture format. A truncated chunk can lack its trailer.
    if (fcsKnown)
        packet->addTag<FcsInd>()->setHasFcs(hasFcs);
    if (packetNameFormat)
        packet->setName(packetPrinter.printPacketToString(packet.get(), packetNameFormat).c_str());
    return {{record.ts_sec, record.ts_usec}, packet.release()};
}

} // namespace inet
