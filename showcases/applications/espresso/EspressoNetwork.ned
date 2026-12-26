// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.espresso;

import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import miot.showcases.applications.BleEndpoint;
import miot.showcases.applications.EspressoCup;

network EspressoNetwork
{
    parameters:
        @display("bgb=810,365,#F6FAFC");
        @figure[body](type=rectangle; pos=180,34; size=406,100; cornerRadius=18; fillColor=#DCE6EE; lineColor=#829BAD; zIndex=-1);
        @figure[head](type=rectangle; pos=296,134; size=130,24; cornerRadius=4; fillColor=#7290A4; lineColor=#526778; zIndex=-1);
        @figure[water](type=line; points=362,158,362,193; lineColor=#AC6336; lineWidth=4; zIndex=-1);
        @figure[tray](type=rectangle; pos=180,272; size=406,54; cornerRadius=8; fillColor=#DCE6EE; lineColor=#829BAD; zIndex=-1);
        @figure[link](type=path; path="M 490 295 L 698 295 L 698 86 L 591 86"; lineStyle=dashed; lineColor=#237B86; lineWidth=2; zIndex=-1);
        @figure[ble](type=text; pos=715,184; text="BLE"; color=#237B86; font=Arial,13,bold);
    submodules:
        radioMedium: ScalarRadioMedium { @display("p=70,65;is=s"); }
        machine: BleEndpoint { @display("p=365,79;i=miot/display"); }
        cup: EspressoCup { @display("p=362,207"); }
        scale: BleEndpoint { @display("p=362,292;i=miot/beacon"); }
}
