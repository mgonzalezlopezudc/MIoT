// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.physicallayer.wireless.lora;

import inet.physicallayer.wireless.common.base.packetlevel.ReceiverBase;
import inet.physicallayer.wireless.common.base.packetlevel.TransmitterBase;
import inet.physicallayer.wireless.common.contract.packetlevel.IReceiver;
import inet.physicallayer.wireless.common.contract.packetlevel.ITransmitter;
import inet.physicallayer.wireless.common.radio.packetlevel.Radio;

module LoRaTransmitter extends TransmitterBase like ITransmitter
{
    @class(LoRaTransmitter);
}

module LoRaReceiver extends ReceiverBase like IReceiver
{
    @class(LoRaReceiver);
}

// Scalar packet model with independent spreading factors and no capture.
module LoRaRadio extends Radio
{
    @class(LoRaRadio);
    transmitter.typename = "LoRaTransmitter";
    receiver.typename = "LoRaReceiver";
    antenna.mobilityModule = "^.^.mobility";
    allowConcurrentReceptions = true;
    separateReceptionParts = false;
    separateTransmissionParts = false;
    signalAnalogRepresentation = "scalar";
}
