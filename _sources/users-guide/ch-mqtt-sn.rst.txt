MQTT-SN sensor messaging
========================

.. figure:: figures/landscapes/mqtt-sn.webp
   :figclass: chapter-scene
   :alt: A command from the farmhouse waits at a solar-powered gateway while a vineyard sensor sleeps.
   :align: center
   :width: 100%

   **In the vineyard.** A sensor switches off its radio. Where can a
   command from the farmhouse wait until the sensor wakes?

MQTT gives a reading several consumers without requiring the sensor
to address each one. On a battery-powered sensor, however, keeping a
TCP connection and sending long topic names may be costly. **MQTT for
Sensor Networks (MQTT-SN)** provides publish and subscribe over a
sensor-side datagram link, with a gateway connecting it to MQTT.

Half a second into its session, a vineyard sensor asks to sleep for
five seconds. A command arrives at the gateway during that sleep, and
the sensor wakes to poll three seconds into the session. The gateway
can deliver the pending command at that early poll. The requested sleep
duration lets the gateway preserve the session while the sensor is away
and the sensor can still check for work sooner.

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
-------------------------------------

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

A numeric binding pays for itself over repeated messages, but the
receiver must know how to interpret it. The topic type in the flags
tells it what the two topic bytes mean.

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
---------------------------------

Take the PUBLISH from the :ref:`radio example <reading-on-the-radio>`.
The length, message type and flags use one byte each. Add two bytes
for the topic ID, two for the message ID and four for ``23.5``.
The total is **11 bytes**. The earlier REGISTER and REGACK cost
24 and seven bytes respectively. A sensor sending frequent readings
can spread that initial cost over many publications.

.. figure:: figures/mqttsn-publish-bytes.svg
   :alt: An 11-byte publication contains one byte each for length, type and flags, two bytes each for topic ID and message ID, and four payload bytes.
   :align: center
   :width: 100%

   The two identifiers have different jobs. The topic ID selects the
   topic and the message ID identifies the publication exchange.

Ten such readings use 110 bytes of MQTT-SN PUBLISH messages. Adding
the 24-byte REGISTER and seven-byte REGACK gives 141 bytes. This total
excludes transport headers and publication acknowledgements. The sensor
pays the registration cost once for the binding and reuses it across
the readings.

At the gateway the topic number has served its purpose. The MQTT
PUBLISH toward the broker carries the 18-byte name, a two-byte
length for the name, a two-byte packet identifier, a two-byte
fixed header and the same four data bytes. That makes **28 bytes**.
Both sizes exclude transport headers. The 28-byte packet stays on
node 1 in this example.

When can the sensor sleep again?
--------------------------------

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
messages and works even in the :doc:`wired experiment <lab-mqtt-sn>`.

A gateway can hold a message until the sensor asks for it. Suppose the
maintenance team needs to read a battery level or change a setting on
that sleeping sensor. How will it know what to ask for?

Continue with :doc:`ch-lwm2m` or test the gateway in :doc:`lab-mqtt-sn`.
