// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.drone;

import inet.mobility.single.LinearMobility;
import inet.networks.base.NetworkBase;
import inet.node.inet.AdhocHost;
import inet.physicallayer.wireless.common.medium.UnitDiskRadioMedium;
import miot.applications.mqttsn.MqttSnClient;

// Record packet sizes and session changes during a short radio contact.
simple FlybySensorClient extends MqttSnClient
{
    parameters:
        @statistic[transmitted](source=packetSentToLower; record="vector(packetBytes)");
        @statistic[received](source=packetReceivedFromLower; record="vector(packetBytes)");
        @statistic[sessionState](source=sessionStateChanged; record=vector);
}

// Record the aircraft position to check its path against the contact windows.
simple FlightMobility extends LinearMobility
{
    parameters:
        @statistic[positionX](source=xCoord(mobilityPos(mobilityStateChanged)); record=vector);
        @statistic[positionY](source=yCoord(mobilityPos(mobilityStateChanged)); record=vector);
}

// A mobile MQTT-SN gateway collects samples from stationary field sensors.
network DroneNetwork extends NetworkBase
{
    parameters:
        visualizer.typename = default("");
        **.ipv4.arp.typename = default("GlobalArp");
    submodules:
        radioMedium: UnitDiskRadioMedium {
            @display("p=280,50");
        }
        drone: AdhocHost {
            @display("p=480,130;i=misc/drone");
        }
        sensor[5]: AdhocHost {
            @display("p=280,270,row,100;i=miot/soilmoisture");
        }
}
