MQTT-SN sensor messaging
========================

.. figure:: figures/openings/sleep.svg
   :alt: The gateway saves a command and delivers the byte 01 after the sleeping sensor polls.
   :align: center
   :width: 100%

A controller sends a command to a battery-powered sensor. The
sensor has asked to sleep for five seconds. Can it collect the command
early, and how will it know when it can go back to sleep?

**MQTT for Sensor Networks (MQTT-SN)** extends publish/subscribe
messaging to devices that can exchange short messages without keeping
a TCP connection open. We will follow a command through the gateway,
see how a topic name fits into two bytes and configure a sleeping
sensor in MIoT.

What does the gateway do?
-------------------------

An ordinary MQTT broker expects an ordered stream of bytes. A sensor
network may deliver separate datagrams, lose one or deliver a second
copy. A **gateway** speaks the sensor protocol on one side and MQTT on
the other. It remembers the state needed for each conversation.

Imagine the sensor publishes a soil moisture reading at quality of
service (QoS) 1. It sends PUBLISH and waits for PUBACK from the gateway.
If the acknowledgement fails to arrive, it can send PUBLISH again.
If only the acknowledgement was lost, two copies may reach the gateway.
The gateway has its own MQTT exchange with the broker. The observer
has another one. Count at the observer to find out what it received.

How does the receiver find the topic?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The name ``sensor/temperature`` takes 18 bytes in this example. A
short reading such as ``23.5`` takes just four. Sending the name with
every reading would cost more than four times the data itself.

.. figure:: figures/topic-binding.svg
   :alt: REGISTER assigns 7 to sensor/temperature. A PUBLISH uses 7. Normal, predefined and short topics use different interpretations.
   :align: center
   :width: 100%

   In A the sensor learns the number from the gateway. In B the
   receiver checks the topic type before it interprets those two bytes.

* For a **normal topic**, REGISTER supplies the name and REGACK returns
  a numeric binding. Reusing the binding saves 16 bytes of topic text
  per reading here. The first exchange and other message fields also
  consume space. This calculation compares only the names.
* A **predefined topic** has a number agreed in advance. The sensor
  can use it in a QoS −1 publication without connecting first.
* A **short topic** is the two-byte name itself. The receiver can use
  ``T1`` directly without looking it up in a registration table.

Registration works in both directions. The sensor might subscribe
to ``command/+``. That filter says which commands it wants but gives
it no number for ``command/sample``. The gateway may have to register
that particular name before delivering the first command.

When can the sensor sleep again?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A DISCONNECT with a duration asks the gateway to keep the session
while the sensor sleeps. A sensor that wakes to check for work sends
PINGREQ with its client identifier. The gateway sends pending data
and completes the necessary exchanges. PINGRESP tells the sensor
that the poll has finished. To return to active operation the sensor
uses CONNECT.

.. figure:: figures/mqttsn-sleep.svg
   :alt: A gateway holds a command during the sensor's sleep interval and sends it when the sensor polls.
   :align: center
   :width: 100%

   Follow the command after the poll. The sensor acknowledges the
   publication. The gateway ends the poll. Topic registration is
   omitted here. See the `MQTT-SN 1.2 specification
   <https://mqtt.org/mqtt-specification/>`__ for the sleeping client procedure.

MQTT-SN modeling in MIoT
------------------------

The :ned:`MqttSnClient` sends one MQTT-SN 1.2 message per UDP
datagram. The :ned:`MqttSnGateway` runs :doc:`MQTT 3.1.1 <ch-mqtt>`
over TCP toward the broker. In the wired example the observer is
an ordinary MQTT client. It also publishes commands.

.. code-block:: ini

   *.sensor.app[0].typename = "MqttSnClient"
   *.sensor.app[0].gatewayAddress = "gateway"
   *.gateway.app[0].typename = "MqttSnGateway"
   *.gateway.app[0].brokerAddress = "broker"

Follow a command
~~~~~~~~~~~~~~~~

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
~~~~~~~~~~~~~~~~~~~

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
~~~~~~~~~~~~~~~~~~~~~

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

Send without connecting
~~~~~~~~~~~~~~~~~~~~~~~

In ``Connectionless`` both peers map 5 to ``sensor/temperature``.
Set :par:`connectionless` on the client and use a predefined topic
in the workload. Here is the first of the two publications.

.. code-block:: xml

   <publish at="1s" topicKind="1" topicId="5" qos="-1" payload="32332e35"/>

Without a connection acknowledgement the workload clock starts
at application startup. The gateway forwards at MQTT QoS 0. The
observer receives two readings in the eight-second run. To send
a short name instead, select ``topicKind="2"`` and supply the
two-byte topic.

What if a datagram goes missing?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

QoS 0 sends once. QoS 1 retries and can produce duplicates. QoS 2
remembers a four-message exchange within the session. A gateway
acknowledgement tells you about the sensor leg. Look at the observer's
``deliveredMessages:count`` for subscriber delivery.

The module defaults allow three retries at 10 s intervals. These
examples set :par:`retryInterval` to 200 ms on both peers. Use the
:doc:`error burst </showcases/mqttsn/doc/index>` to locate the retry.
A congestion response has a separate :par:`congestionWait` of six minutes
by default. TCP handles loss on the established broker connection.

Switching gateways clears the old normal topic bindings and restores desired
subscriptions in a new session. If the per-sensor TCP connection fails,
the gateway waits for another sensor CONNECT. A gateway or broker crash
can lose queued data. The queues reside in memory without a configurable
capacity limit.

Each MQTT-SN message occupies one UDP datagram, up to 65,507 bytes in
this binding. The IP link may fragment it. The model omits native
ZigBee transport, forwarder encapsulation, aggregation and encryption.
See :doc:`/developers-guide/ch-mqtt` for retries and topic matching.
