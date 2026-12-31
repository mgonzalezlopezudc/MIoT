// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/udp/AssuredIpv6UdpApp.h"

#include "inet/applications/base/ApplicationPacket_m.h"
#include "inet/common/TimeTag_m.h"
#include "inet/common/Simsignals.h"
#include "inet/common/packet/Packet.h"
#include "inet/networklayer/common/FragmentationTag_m.h"

namespace inet::miot {

Define_Module(AssuredIpv6UdpApp);

void AssuredIpv6UdpApp::processStart()
{
    if (cStringTokenizer(par("destAddresses").stringValue()).asVector().size() != 1)
        throw cRuntimeError("AssuredIpv6UdpApp requires exactly one destination");
    // UdpBasicApp appends the configured destinations on every start.
    destAddresses.clear();
    destAddressStr.clear();
    UdpBasicApp::processStart();
}

void AssuredIpv6UdpApp::sendPacket()
{
    // One destination makes the configured assurance unambiguous. This
    // sender models plain IPv6/UDP, without extension headers or jumbograms.
    auto destination = chooseDestAddr();
    if (destination.getType() != L3Address::IPv6 || destination.isUnspecified() || destination.isMulticast())
        throw cRuntimeError("AssuredIpv6UdpApp requires a resolved unicast IPv6 destination");
    auto capacity = par("assuredReassemblySize").intValue();
    auto payloadBytes = par("messageLength").intValue();
    if (capacity < 1500 || capacity > 65575)
        throw cRuntimeError("assuredReassemblySize must be between 1500 and 65575 bytes");
    // INET serializes two 32-bit fields in an ApplicationPacket.
    if (payloadBytes < 8 || payloadBytes > 65527)
        throw cRuntimeError("messageLength must be between 8 and 65527 bytes");
    long packetBytes = payloadBytes + 48;
    if (packetBytes > capacity) {
        emit(registerSignal("packetSuppressed"), packetBytes);
        return;
    }

    // messageLength is volatile. Construct the packet from the exact
    // sample we checked instead of sampling again in UdpBasicApp.
    std::ostringstream name;
    name << packetName << "-" << numSent;
    auto packet = new Packet(name.str().c_str());
    if (dontFragment)
        packet->addTag<FragmentationReq>()->setDontFragment(true);
    const auto& payload = makeShared<ApplicationPacket>();
    payload->setChunkLength(B(payloadBytes));
    payload->setSequenceNumber(numSent);
    payload->addTag<CreationTimeTag>()->setCreationTime(simTime());
    packet->insertAtBack(payload);
    emit(packetSentSignal, packet);
    socket.sendTo(packet, destination, destPort);
    numSent++;
}

}
