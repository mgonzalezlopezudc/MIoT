MQTT-SN sensor messaging
========================

.. figure:: figures/landscapes/mqtt-sn.png
   :alt: A command from the farmhouse waits at a solar-powered gateway while a vineyard sensor sleeps.
   :align: center
   :width: 100%

Half a second after connecting, a vineyard sensor asks to sleep
for five seconds. While it sleeps, a command arrives at the gateway.
Three seconds into the session the sensor wakes and polls. Does the
gateway have to wait out the rest of the five seconds?

The sensor can collect its command early. **MQTT for Sensor Networks
(MQTT-SN)** lets it publish and subscribe without keeping a TCP
connection open. The gateway keeps the session open and holds the
command until the sensor asks for it.

What does the gateway do?
-------------------------

In :doc:`MQTT <ch-mqtt>`, a sensor publishes a reading under a
name called a **topic**. A broker forwards the reading to clients
that have subscribed to that topic. The same sensor can subscribe
to a command topic. In that case the controller is the publisher.

An ordinary MQTT broker expects an ordered stream of bytes. A sensor
network may deliver separate datagrams, lose one or deliver a second
copy. A **gateway** speaks the sensor protocol on one side and MQTT on
the other. It remembers the state needed for each conversation.

Even though UDP needs no connection setup, a sensor normally sends
CONNECT and waits for the gateway to accept it with CONNACK. This
creates an application **session**. The gateway can now associate a
client identifier with subscriptions, topic numbers and work still
awaiting acknowledgement.

When the sensor publishes a temperature at quality of service
(QoS) 1, it asks the receiver to acknowledge each publication.
The sensor sends PUBLISH and waits for PUBACK from the gateway.
If the acknowledgement fails to arrive, it can send PUBLISH again.
If only the acknowledgement was lost, two copies may reach the gateway.
The gateway has its own MQTT exchange with the broker. The subscriber
has another one. Count at the subscriber to find out what it received.

How does the receiver find the topic?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The name ``sensor/temperature`` takes 18 bytes in this example. A
short reading such as ``23.5`` takes just four. Sending the name with
every reading would cost more than four times the data itself.

.. figure:: figures/topic-binding.svg
   :alt: REGACK assigns topic ID 1 to sensor/temperature. PUBLISH keeps topic ID 1 and uses message ID 2. PUBACK echoes both identifiers.
   :align: center
   :width: 100%

   In ``AssociatedGateway``, run 1, the **topic ID** names the
   temperature. The **message ID** matches each reply to the
   operation that requested it. A retry of that publication keeps
   message ID 2. A new measurement can reuse topic ID 1.

The receiver reads the topic type in the flags to decide what
the two topic bytes mean.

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

What do the eleven bytes contain?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Take the PUBLISH from the :ref:`radio example <reading-on-the-radio>`.
The length, message type and flags use one byte each. Add two bytes
for the topic ID, two for the message ID and four for ``23.5``.
The total is **11 bytes**. The earlier REGISTER and REGACK cost
24 and seven bytes respectively. A sensor sending frequent readings
can spread that initial cost over many publications.

At the gateway the topic number has served its purpose. The MQTT
PUBLISH toward the broker carries the 18-byte name, a two-byte
length for the name, a two-byte packet identifier, a two-byte
fixed header and the same four data bytes. That makes **28 bytes**.
Both sizes exclude transport headers. The 28-byte packet stays on
node 1 in this example.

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

   The wildcard subscription matches the command. During the poll
   the gateway registers its full name, delivers the command and
   waits for the sensor's PUBACK before ending the poll. See the
   `MQTT-SN 1.2 specification
   <https://mqtt.org/mqtt-specification/>`__ for the sleeping client procedure.

If there is nothing to deliver, the gateway can answer the poll
with PINGRESP immediately. The five seconds tell the gateway how
long the client intends to sleep. The sensor can poll sooner. An
:doc:`IEEE 802.15.4 poll <ch-ieee802154>` asks a radio coordinator
for a pending frame. This poll asks an application gateway for
messages and works even in the wired example below.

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
byte at ``sensor.app[0]``.

Even if the sensor connected with a clean session, the gateway
keeps the session during sleep. This example tells you when the
application wakes. To measure energy use, add a radio power model.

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
