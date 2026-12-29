// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.baggage;

import inet.mobility.single.LinearMobility;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import inet.visualizer.canvas.scene.SceneCanvasVisualizer;
import miot.showcases.applications.BleEndpoint;

simple BeltMobility extends LinearMobility
{
    @statistic[positionX](source=xCoord(mobilityPos(mobilityStateChanged)); record=vector);
}

network BaggageNetwork
{
    parameters:
        @display("bgb=1110,345,#F6FAFC");
        @figure[belt](type=rectangle; pos=82,163; size=946,107; cornerRadius=18; fillColor=#D9E5EC; lineColor=#7492A6; zIndex=-1);
        @figure[axis](type=line; points=97,215,1008,215; lineStyle=dashed; lineColor=#7492A6; lineWidth=2; endArrowhead=barbed; zIndex=-1);
        @figure[gate](type=rectangle; pos=500,144; size=58,145; cornerRadius=6; fillColor=#E2F8EE; lineColor=#37A688; lineWidth=2; zIndex=-1);
        @figure[title](type=text; pos=580,284; text="Tag reader at 26 m"; color=#237B86; font=Arial,12,bold);
    submodules:
        radioMedium: ScalarRadioMedium { @display("p=72,50;is=s"); }
        scene: SceneCanvasVisualizer { @display("p=1015,50;is=s"); }
        tag[6]: BleEndpoint { @display("p=${133 + 66 * index},215;i=miot/beacon;is=s"); }
        reader: BleEndpoint { @display("p=529,95;i=miot/gateway"); }
}
