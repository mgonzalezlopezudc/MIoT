// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.stadium;

import miot.applications.mqtt.MqttClient;

// Display the colour of the last arena cue due on this wristband.
simple WristbandClient extends MqttClient
{
    parameters:
        @class(showcases::WristbandClient);
        bool timed = default(false); // Wait for the beat encoded in the cue.
        double timerError @unit(s) = default(0s); // Signed offset from the beat.
}
