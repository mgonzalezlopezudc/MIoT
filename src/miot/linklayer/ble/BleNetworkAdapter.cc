// SPDX-License-Identifier: LGPL-3.0-or-later
#include <deque>
#include "miot/linklayer/lowpan/LowpanNhcCodec.h"
#include "inet/linklayer/base/MacProtocolBase.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "miot/linklayer/ble/BleInterface.h"

namespace inet::ble {

// A single IPSP channel with a configured pair of Bluetooth addresses.
class BleNetworkAdapter : public MacProtocolBase
{
    bool ready = false;
    LowpanAddress local, remote;
    long compressed = 0, expanded = 0, rejected = 0;
    static uint64_t iid(uint64_t device) {
        return ((device >> 24) << 40) | UINT64_C(0xfffe000000) | (device & 0xffffff);
    }
    static LowpanAddress context(uint64_t device) {
        // RFC 7668 section 3.2.2 preserves U/L. Compensate for the shared
        // IEEE 802.15.4 codec's U/L inversion when deriving an elided IID.
        return LowpanAddress(LowpanAddress::EXTENDED, iid(device) ^ UINT64_C(0x0200000000000000));
    }
    using cListener::finish;
    void finish() override {
        recordScalar("iphcSent", compressed);
        recordScalar("iphcReceived", expanded);
        recordScalar("iphcRejected", rejected);
    }
    std::deque<Bytes> waiting;
  protected:
    void configureNetworkInterface() override {
        auto address = parseMacAddressParameter(par("address"));
        networkInterface->setMacAddress(address);
        auto peer = par("peerAddress").intValue();
        if (peer <= 0 || peer > 0xffffffffffffLL || uint64_t(peer) == address.getInt() ||
                address.getInt() != uint64_t(getParentModule()->getSubmodule("controller")->par("address").intValue()))
            throw cRuntimeError("BLE adapter needs distinct peer and local controller addresses");
        auto token = iid(address.getInt());
        networkInterface->setInterfaceToken(InterfaceToken(uint32_t(token), uint32_t(token >> 32), 64));
        local = context(address.getInt());
        remote = context(peer);
        networkInterface->setMtu(1280);
        networkInterface->setDatarate(1e6);
        networkInterface->setPointToPoint(true);
        networkInterface->setMulticast(true);
        networkInterface->setCarrier(false);
    }
    void handleStartOperation(LifecycleOperation *operation) override {
        MacProtocolBase::handleStartOperation(operation);
        networkInterface->setCarrier(ready);
    }
    void handleStopOperation(LifecycleOperation *operation) override {
        waiting.clear(); ready = false;
        MacProtocolBase::handleStopOperation(operation);
    }
    void handleCrashOperation(LifecycleOperation *operation) override {
        waiting.clear(); ready = false;
        MacProtocolBase::handleCrashOperation(operation);
    }
    void handleUpperPacket(Packet *packet) override {
        auto protocol = packet->getTag<PacketProtocolTag>()->getProtocol();
        if (protocol != &Protocol::ipv6 || packet->getByteLength() > 1280) {
            delete packet;
            return;
        }
        auto result = lowpan::LowpanNhcCodec::encode(*packet, local, remote, nullptr, simTime());
        if (!result.header || packet->getByteLength() - result.originalLength + result.encodedLength > 1281) {
            ++rejected;
            delete packet;
            return;
        }
        packet->eraseAtFront(B(result.originalLength));
        packet->insertAtFront(result.header);
        auto bytes = packet->peekDataAsBytes()->getBytes();
        delete packet;
        ++compressed;
        if (ready)
            sendDown(new BleMessage(BleMessage::NETWORK_SEND, 0, bytes));
        else if (waiting.size() < 32)
            waiting.push_back(std::move(bytes));
        else
            EV_WARN << "BLE IPv6 waiting queue full" << endl;
    }
    void handleLowerMessage(cMessage *message) override {
        auto msg = check_and_cast<BleMessage *>(message);
        if (msg->type == BleMessage::NETWORK_READY) {
            ready = true;
            networkInterface->setCarrier(true);
            while (!waiting.empty()) {
                sendDown(new BleMessage(BleMessage::NETWORK_SEND, 0, waiting.front()));
                waiting.pop_front();
            }
        }
        else if (msg->type == BleMessage::NETWORK_CLOSED) {
            ready = false;
            networkInterface->setCarrier(false);
        }
        else if (msg->type == BleMessage::NETWORK_RECEIVE) {
            auto packet = new Packet("BLE IPv6", makeShared<BytesChunk>(msg->bytes));
            auto result = lowpan::LowpanNhcCodec::decode(*packet, -1, remote, local, nullptr, simTime());
            if (!result.header || packet->getByteLength() - result.encodedLength + result.originalLength > 1280) {
                ++rejected;
                delete packet;
                delete msg;
                return;
            }
            packet->eraseAtFront(B(result.encodedLength));
            packet->insertAtFront(result.header);
            ++expanded;
            packet->addTag<InterfaceInd>()->setInterfaceId(networkInterface->getInterfaceId());
            packet->addTag<DispatchProtocolReq>()->setProtocol(&Protocol::ipv6);
            packet->addTag<PacketProtocolTag>()->setProtocol(&Protocol::ipv6);
            sendUp(packet);
        }
        delete msg;
    }
};
Define_Module(BleNetworkAdapter);
}
