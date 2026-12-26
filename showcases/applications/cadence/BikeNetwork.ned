// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.cadence;

import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import miot.showcases.applications.BleEndpoint;

network BikeNetwork
{
    parameters:
        @display("bgb=820,335,#F6FAFC");
        @figure[frame](type=path; path="M 174 211 L 354 211 L 288 70 L 174 211 L 354 211 L 554 70 L 288 70 M 531 43 L 608 211 M 275 43 L 342 43 M 518 43 L 610 43"; lineColor=#88A6BA; lineWidth=7; zIndex=-1);
        @figure[rear](type=oval; pos=89,126; size=170,170; lineWidth=6; lineColor=#617B8C; zIndex=-1);
        @figure[front](type=oval; pos=523,126; size=170,170; lineWidth=6; lineColor=#617B8C; zIndex=-1);
        @figure[link](type=line; points=380,188,581,56; lineStyle=dashed; lineColor=#237B86; lineWidth=2; endArrowhead=barbed; zIndex=-1);
    submodules:
        radioMedium: ScalarRadioMedium { @display("p=65,45;is=s"); }
        crank: BleEndpoint { @display("p=354,211;i=miot/beacon"); }
        computer: BleEndpoint { @display("p=610,43;i=miot/display"); }
}
