MQTT-SN sensor messaging
========================

.. figure:: figures/mqttsn-sleep.svg
   :alt: A gateway holds a command during the sensor's sleep interval and sends it when the sensor polls.
   :width: 100%

A battery-powered sensor asks to sleep for five seconds. While it
sleeps, a controller sends a command. Who keeps the command until
the sensor listens again?

**MQTT for Sensor Networks (MQTT-SN)** places a gateway between the
sensor and the MQTT broker. In MIoT the sensor uses MQTT-SN 1.2 over
UDP. The gateway speaks :doc:`MQTT 3.1.1 <ch-mqtt>` over TCP to the
broker. The gateway can keep a sensor's session while it sleeps.

Follow a command
----------------

Run this example from the repository root with MIoT active.

.. code-block:: bash

   cd examples/mqttsn
   miot --release -u Cmdenv -c SleepingSensor -r 0

The sensor's workload in :download:`omnetpp.ini </examples/mqttsn/omnetpp.ini>`
uses offsets from its first accepted connection acknowledgement.

.. code-block:: xml

   <mqttsn>
     <subscribe at="0s" filter="command/+" qos="1"/>
     <sleep at="0.5s" duration="5s"/>
     <poll at="3s"/>
   </mqttsn>

The observer publishes the byte ``01`` to ``command/sample`` on its
own workload clock. The sensor polls before the five seconds are up.
The gateway delivers pending work and finishes outstanding exchanges
before it returns PINGRESP. Look for one delivered message and one
byte at ``sensor.app[0]``. The sleep request preserves the session even
with a clean session on connect. It changes application behavior.
To measure energy consumption you also need a radio power model.

Change the workload
-------------------

List actions in time order. You can combine ``publish``, ``subscribe``
and ``unsubscribe`` with the sleep and poll actions above. Write payload
bytes in hexadecimal. For example, ``payload="00ff41"`` sends three bytes.
Use whole seconds for the sleep duration.

A **Will** tells the gateway what to publish if it loses contact with
the sensor. The ``willTopic`` action changes the topic, quality of service
(QoS) and retain flag. The ``willMessage`` action replaces the payload. An
empty Will topic deletes the Will.

After an orderly stop, the client resumes at the next action. After
a crash it starts the workload again and first requests a clean session
to discard any exchanges left at the gateway.

Connect the two sides
---------------------

Put :ned:`MqttSnClient` and :ned:`MqttSnGateway` in host application
slots. Set the sensor's :par:`gatewayAddress` and the gateway's
:par:`brokerAddress`. The default ports are UDP 1884 and TCP 1883.

The gateway opens an MQTT connection for each connected sensor. It
preserves the client identifier, so give each sensor a distinct name.
The shared connection for connectionless publications and Wills needs
its own :par:`gatewayClientIdentifier`. Use 1 to 23 ASCII letters or
digits with the supplied broker.

In ``Discovery`` an empty gateway address enables a local IPv4 search
on :par:`discoveryInterface`. SEARCHGW and GWINFO use a broadcast with
a time to live of one hop. A gateway advertises while its shared broker
connection is active. For IPv6, specify a unicast gateway as in the
:doc:`telemetry example <ch-reading-results>`. ``Wireless`` uses Wi-Fi
and IP for the sensor link.

How does a topic fit in two bytes?
----------------------------------

For a **normal topic**, the sender registers the name and then uses
a two-byte number. After a wildcard subscription the gateway may need
to register the concrete downlink topic with the sensor. The first
command can therefore take an extra exchange.

A **predefined topic** uses ``topicKind="1"`` and a ``topicId``
configured at both ends. In ``Connectionless`` both peers map 5 to
``sensor/temperature``. The sensor can publish at QoS −1 without
connecting and the gateway forwards at MQTT QoS 0. Workload time now
starts when the application starts. A **short topic** uses
``topicKind="2"`` and a two-byte name. These three forms have separate
namespaces.

What if a datagram goes missing?
--------------------------------

QoS 0 sends once. QoS 1 retries and can produce duplicates. QoS 2
remembers a four-message exchange within the session. A gateway
acknowledgement tells you about the sensor leg. Look at the observer's
``deliveredMessages:count`` for subscriber delivery.

By default the sender waits 10 s between attempts and permits three
retries. The :doc:`error burst </showcases/mqttsn/doc/index>` shortens
:par:`retryInterval` to 200 ms. A congestion response has a separate
:par:`congestionWait` of six minutes by default. TCP handles loss on
the established broker connection.

A sleeping client returns to active work through CONNECT. Switching
gateways clears the old normal topic bindings and restores desired
subscriptions in a new session. If the per-sensor TCP connection fails,
the gateway waits for another sensor CONNECT. A gateway or broker crash
can lose queued data. The queues reside in memory without a configurable
capacity limit.

Each MQTT-SN message occupies one UDP datagram, up to 65,507 bytes in
this binding. The IP link may fragment it. The model omits native
ZigBee transport, forwarder encapsulation, aggregation and encryption.
See :doc:`/developers-guide/ch-mqtt` for retries and topic matching.
