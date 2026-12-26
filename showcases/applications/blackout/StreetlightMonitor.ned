// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.blackout;

import miot.applications.mqtt.MqttClient;

// Show uplink availability and the Wills delivered to the control subscriber.
simple StreetlightMonitor extends MqttClient
{
    parameters:
        @class(showcases::StreetlightMonitor);
}
