// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.physicallayer.wireless.ble;

import inet.physicallayer.wireless.apsk.packetlevel.ApskReceiver;
import inet.physicallayer.wireless.apsk.packetlevel.ApskTransmitter;
import inet.physicallayer.wireless.common.base.packetlevel.FlatRadioBase;

module BleTransmitter extends ApskTransmitter
{
    @class(BleTransmitter);
    preambleDuration = 0s;
    headerLength = 0b;
    bitrate = 1Mbps;
    power = default(1mW);
}

module BleReceiver extends ApskReceiver
{
    @class(BleReceiver);
    sensitivity = default(-90dBm);
    energyDetection = default(-95dBm);
    snirThreshold = default(6dB);
    errorModel.typename = "";
}

// Half-duplex LE 1M packet model. The controller schedules switching time.
module BleRadio extends FlatRadioBase
{
    @class(BleRadio);
    centerFrequency = 2402MHz;
    bandwidth = 2MHz;
    antenna.mobilityModule = default("^.^.mobility");
    transmitter.typename = "BleTransmitter";
    receiver.typename = "BleReceiver";
}
