// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications;

import miot.applications.mqtt.MqttClient;

// Record MQTT handoffs and connection transitions for the application stories.
simple CityMqttClient extends MqttClient
{
    parameters:
        @statistic[sentBytes](source=packetBytes(packetSentToLower); record=vector);
        @statistic[connections](source=connectionChanged; record=vector);
}
