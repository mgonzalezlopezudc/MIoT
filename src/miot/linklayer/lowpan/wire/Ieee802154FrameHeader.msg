// SPDX-License-Identifier: LGPL-3.0-or-later
import inet.common.packet.chunk.Chunk;
import miot.linklayer.lowpan.wire.LowpanAddress;
namespace inet;

// Selected unsecured 2006 data profile or immediate ACK; PAN compression is fixed.
class Ieee802154FrameHeader extends FieldsChunk
{
    chunkLength = B(21);
    uint16_t frameControl = 0xdc61;
    uint8_t sequenceNumber = 0;
    uint16_t panId = 0xffff;
    LowpanAddress sourceAddress;
    LowpanAddress destinationAddress;
}
