// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"

namespace inet::ble {
using namespace omnetpp;

namespace {
// RFC 7668 section 3.2.2 inserts FF:FE without flipping the U/L bit.
Bytes linkLocal(uint64_t device)
{
    if (!device || device > 0xffffffffffffULL)
        throw cRuntimeError("IPv6-over-BLE requires a nonzero 48-bit peer address");
    Bytes addr(16, 0);
    addr[0] = 0xfe; addr[1] = 0x80;
    for (int i = 0; i < 6; ++i)
        addr[8 + i + (i >= 3 ? 2 : 0)] = uint8_t(device >> (8 * (5 - i)));
    addr[11] = 0xff; addr[12] = 0xfe;
    return addr;
}

void be16(Bytes& data, unsigned value)
{
    data.push_back(value >> 8);
    data.push_back(value & 0xff);
}

// One's-complement sum of the IPv6 UDP pseudo-header and UDP datagram.
uint16_t checksum(const Bytes& source, const Bytes& destination, const Bytes& udp)
{
    Bytes all = source;
    all.insert(all.end(), destination.begin(), destination.end());
    all.push_back(0); all.push_back(0);
    be16(all, udp.size());
    all.insert(all.end(), {0, 0, 0, 17});
    all.insert(all.end(), udp.begin(), udp.end());
    if (all.size() & 1) all.push_back(0);
    uint32_t sum = 0;
    for (size_t i = 0; i < all.size(); i += 2)
        sum += (unsigned(all[i]) << 8) | all[i + 1];
    while (sum >> 16) sum = (sum & 0xffff) + (sum >> 16);
    return uint16_t(~sum);
}

uint64_t ownAddress(cModule *module)
{
    return module->getParentModule()->getSubmodule("controller")->par("address").intValue();
}
}

Bytes BleHost::encodeIpv6Udp()
{
    auto payload = parseHex(par("udpPayload").stdstringValue());
    int sourcePort = par("udpSourcePort"), destinationPort = par("udpDestinationPort");
    if (payload.size() > 1232 || sourcePort < 1 || sourcePort > 65535 || destinationPort < 1 || destinationPort > 65535)
        throw cRuntimeError("Invalid IPv6 UDP ports or payload exceeds IPv6 MTU 1280");
    auto source = linkLocal(ownAddress(this));
    auto destination = linkLocal(par("ipv6PeerAddress").intValue());
    Bytes udp;
    be16(udp, sourcePort); be16(udp, destinationPort);
    be16(udp, payload.size() + 8); be16(udp, 0);
    udp.insert(udp.end(), payload.begin(), payload.end());
    uint16_t sum = checksum(source, destination, udp);
    if (!sum) sum = 0xffff;
    udp[6] = sum >> 8; udp[7] = sum & 0xff;
    // IPHC elides both link-local addresses and the zero traffic class and
    // flow label. LOWPAN_NHC elides the UDP length; ports and checksum remain.
    Bytes compressed = {0x7e, 0x33, 0xf0};
    compressed.insert(compressed.end(), udp.begin(), udp.begin() + 4);
    compressed.insert(compressed.end(), udp.begin() + 6, udp.end());
    return compressed;
}

void BleHost::receiveIpv6Udp(const Bytes& data)
{
    if (data.size() < 9 || data[0] != 0x7e || data[1] != 0x33 || data[2] != 0xf0) {
        EV_WARN << "BLE IPv6 unsupported IPHC encoding" << endl;
        return;
    }
    Bytes udp(data.begin() + 3, data.begin() + 7);
    unsigned length = data.size() - 3 + 2; // NHC omits the two-byte UDP length
    be16(udp, length);
    udp.insert(udp.end(), data.begin() + 7, data.end());
    if (length > 1240 || (udp[6] == 0 && udp[7] == 0) ||
            checksum(linkLocal(par("ipv6PeerAddress").intValue()), linkLocal(ownAddress(this)), udp) != 0) {
        EV_WARN << "BLE IPv6 invalid UDP length or checksum" << endl;
        return;
    }
    // Reconstruct the IPv6 base header from the supported IPHC form.
    Bytes packet = {0x60, 0, 0, 0};
    be16(packet, length);
    packet.push_back(17); packet.push_back(64);
    auto source = linkLocal(par("ipv6PeerAddress").intValue());
    auto destination = linkLocal(ownAddress(this));
    packet.insert(packet.end(), source.begin(), source.end());
    packet.insert(packet.end(), destination.begin(), destination.end());
    packet.insert(packet.end(), udp.begin(), udp.end());
    ++ipv6Datagrams;
    EV_INFO << "BLE IPv6 packet=" << hex(packet) << endl;
    unsigned sourcePort = (unsigned(udp[0]) << 8) | udp[1];
    unsigned destinationPort = (unsigned(udp[2]) << 8) | udp[3];
    Bytes payload(udp.begin() + 8, udp.end());
    EV_INFO << "BLE IPv6 udp sourcePort=" << sourcePort << " destinationPort=" << destinationPort
            << " payload=" << hex(payload) << endl;
}
}
