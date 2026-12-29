// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.drone;

import inet.mobility.single.LinearMobility;
import inet.networks.base.NetworkBase;
import inet.node.inet.AdhocHost;
import inet.physicallayer.wireless.common.medium.UnitDiskRadioMedium;
import inet.visualizer.contract.ISceneVisualizer;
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
        @display("bgb=1030,485,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,460; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[northField](type=rectangle; pos=238,40; size=760,155; cornerRadius=14; fillColor=#E7F2DE; lineColor=#D7E8C9; zIndex=-1);
        @figure[southField](type=rectangle; pos=238,284; size=760,165; cornerRadius=14; fillColor=#E1EFDF; lineColor=#CEE3CA; zIndex=-1);
        @figure[furrows](type=path; path="M 260 65 H 975 M 260 90 H 975 M 260 115 H 975 M 260 140 H 975 M 260 165 H 975 M 260 310 H 975 M 260 335 H 975 M 260 360 H 975 M 260 385 H 975 M 260 410 H 975"; lineColor=#D1E6C8; lineWidth=2; zoomLineWidth=true; zIndex=-1);
        @figure[flight](type=line; points=259,240,983,240; lineColor=#679BB0; lineStyle=dashed; lineWidth=2; zoomLineWidth=true; endArrowhead=barbed; zIndex=-1);
        @figure[start](type=text; pos=274,214; anchor=c; text="0 m"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[finish](type=text; pos=953,214; anchor=c; text="360 m"; color=#456478; font=Arial,10,bold; zIndex=-1);
    submodules:
        radioMedium: UnitDiskRadioMedium {
            @display("p=100,200;is=s");
        }
        drone: AdhocHost {
            @display("p=259,240;i=misc/drone");
        }
        sensor[5]: AdhocHost {
            @display("p=${379 + index * 120},${240 + (index % 2 == 0 ? 1 : -1) * (4 + index) * 18};i=miot/soilmoisture");
        }
        scene: <default(firstAvailableOrEmpty("SceneCanvasVisualizer"))> like ISceneVisualizer if typename != "" {
            @display("p=100,300;i=block/app;is=s");
        }
}
