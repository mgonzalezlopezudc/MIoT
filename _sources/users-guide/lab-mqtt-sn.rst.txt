Trace the two sides of an MQTT-SN gateway
=========================================

:doc:`MQTT-SN <ch-mqtt-sn>`  ·  :doc:`Lab setup </README>`

A command arrives for a sleeping sensor. If the sensor wakes early,
should its application receive the command at the poll or at the end
of the advertised sleep interval? Watch the sensor's delivery counter
and the gateway's replies separately.

The wired example lets us follow the gateway exchange independently
of radio behavior. :ned:`MqttSnClient` sends one MQTT-SN 1.2 message
per UDP datagram to :ned:`MqttSnGateway`. The gateway uses
:doc:`MQTT 3.1.1 <ch-mqtt>` over TCP toward the broker. An ordinary
MQTT client acts as the observer and also publishes commands.

.. code-block:: ini

   *.sensor.app[0].typename = "MqttSnClient"
   *.sensor.app[0].gatewayAddress = "gateway"
   *.gateway.app[0].typename = "MqttSnGateway"
   *.gateway.app[0].brokerAddress = "broker"

Follow a command
----------------

Run this example from the repository root with MIoT active.

.. code-block:: bash

   cd examples/mqttsn
   miot --release -u Cmdenv -c SleepingSensor -r 0

The sensor's workload in :download:`omnetpp.ini </examples/mqttsn/omnetpp.ini>`
uses offsets from its first accepted connection acknowledgement. It
subscribes first, asks to sleep half a second later and polls at three
seconds on that same clock.

.. code-block:: xml

   <mqttsn>
     <subscribe at="0s" filter="command/+" qos="1"/>
     <sleep at="0.5s" duration="5s"/>
     <poll at="3s"/>
   </mqttsn>

The observer publishes the byte ``01`` to ``command/sample`` on its
own workload clock. That name matches ``command/+``. At the early poll,
the gateway delivers pending work and finishes outstanding exchanges
before returning PINGRESP. Expect one delivered message and one payload
byte at ``sensor.app[0]``.

The gateway keeps the session during sleep even when the sensor connected
with a clean session. The workload specifies an application wakeup.
Measuring its energy cost also requires a radio power model.

Change the workload
-------------------

A different experiment can combine ``publish``, ``subscribe`` and
``unsubscribe`` with sleep and poll actions. List them in time order
and use whole seconds for sleep durations. Payloads are hexadecimal,
so ``payload="00ff41"`` supplies three bytes. The action time selects
when work becomes due, while a poll controls when the sleeping sensor
collects pending work.

A **Will** tells the gateway what to publish if it loses contact with
the sensor. The ``willTopic`` action changes the topic, quality of service
(QoS) and retain flag. The ``willMessage`` action replaces the payload. An
empty Will topic deletes the Will.

Lifecycle events change where the workload resumes. After an orderly
stop, the client continues at the next action. After a crash it starts
the workload again and first requests a clean session to discard
exchanges left at the gateway. This choice affects how many times a
publication action can execute in a run.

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

A sensor also needs to locate the gateway. In ``Discovery`` an empty
gateway address enables an IPv4 search on :par:`discoveryInterface`.
SEARCHGW and GWINFO use broadcast with a one-hop time to live, so the
search stays local. A gateway advertises while its shared broker
connection is active. For IPv6, specify a unicast gateway as in the
:doc:`telemetry example <ch-reading-results>`. ``Wireless`` uses Wi-Fi
and IP for the sensor link.

Send without connecting
-----------------------

In ``Connectionless`` both peers map 5 to ``sensor/temperature``.
Set :par:`connectionless` on the client and use a predefined topic
in the workload. Here is the first of the two publications.

.. code-block:: xml

   <publish at="1s" topicKind="1" topicId="5" qos="-1" payload="32332e35"/>

Here no connection acknowledgement starts the workload clock, so it
starts at application startup. The gateway forwards at MQTT QoS 0.
Expect two readings at the observer during the eight-second run. To
send a short name instead, select ``topicKind="2"`` and supply the
two-byte topic.

What if a datagram goes missing?
--------------------------------

QoS 0 sends once. QoS 1 retries and can produce duplicates. QoS 2
remembers a four-message exchange within the session. A gateway
acknowledgement tells you about the sensor leg. Look at the observer's
``deliveredMessages:count`` for subscriber delivery.

The module defaults allow three retries at 10 s intervals. These
examples set :par:`retryInterval` to 200 ms on both peers, making a
retry visible sooner. Follow one in the
:doc:`error burst </showcases/mqttsn/doc/index>`. A congestion response
uses the separate :par:`congestionWait`, six minutes by default. TCP
handles loss on the established broker connection. The loops operate
on different legs, so a sensor-side retry alone cannot establish what
the broker or subscriber received.

Switching gateways clears the old normal topic bindings and restores desired
subscriptions in a new session. If the per-sensor TCP connection fails,
the gateway waits for another sensor CONNECT. A gateway or broker crash
can lose queued data. The queues reside in memory without a configurable
capacity limit.

Each MQTT-SN message occupies one UDP datagram, up to 65,507 bytes in
this binding. The IP link may fragment it. The model omits native
ZigBee transport, forwarder encapsulation, aggregation and encryption.
See :doc:`/developers-guide/ch-mqtt` for retries and topic matching.
