// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttPacket_m.h"
#include "miot/applications/mqtt/MqttPacketSerializer.h"
#include "miot/applications/mqtt/MqttProtocol.h"
#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
namespace inet::mqtt {
class MqttProtocolDissector : public ProtocolDissector
{
  public:
    void dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const override {
        callback.startProtocolDataUnit(protocol);
        int level = 0;
        while (packet->getDataLength() > b(0)) {
            // TCP captures can begin or end in the middle of a control packet.
            // Inspection must not turn an incomplete capture into a simulation error.
            Ptr<MqttPacket> decoded;
            size_t length = 0;
            try {
                auto bytes = packet->peekDataAsBytes()->getBytes();
                length = MqttPacketSerializer::frameLength(bytes);
                auto typed = dynamicPtrCast<const MqttPacket>(packet->peekAtFront<Chunk>());
                if (typed) level = typed->getProtocolLevel();
                // Only CONNECT is self-describing in a raw TCP capture.
                if (length && length <= bytes.size() && (level || (bytes.front() >> 4) == CONNECT)) {
                    decoded = MqttPacketSerializer::decode({bytes.begin(), bytes.begin() + length}, level);
                    level = decoded->getProtocolLevel();
                }
            }
            catch (cRuntimeError&) { callback.markIncorrect(); }
            if (!decoded) {
                callback.dissectPacket(packet, nullptr);
                break;
            }
            packet->popAtFront(B(length));
            callback.visitChunk(decoded, protocol);
        }
        callback.endProtocolDataUnit(protocol);
    }
};
Register_Protocol_Dissector(&mqttProtocol, MqttProtocolDissector);
}
