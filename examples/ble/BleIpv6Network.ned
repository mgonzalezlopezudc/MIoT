// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.ble;

import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import miot.linklayer.ble.BleNetworkInterface;

module BleIpv6Node extends StandardHost
{
    gates:
        input bleRadioIn @directIn;
    submodules:
        ble: BleNetworkInterface;
    connections allowunconnected:
        bleRadioIn --> ble.radioIn;
        li.out++ --> ble.upperLayerIn;
        ble.upperLayerOut --> li.in++;
}

network BleIpv6Network
{
    submodules:
        radioMedium: ScalarRadioMedium;
        node[2]: BleIpv6Node;
}
