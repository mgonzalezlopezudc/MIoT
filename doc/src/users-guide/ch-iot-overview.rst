Choosing an IoT model
=====================

.. figure:: figures/openings/reading.svg
   :alt: A temperature sensor publishes 23.5. The broker matches the topic to a display, which receives four bytes.
   :align: center
   :width: 100%

A greenhouse controller has to decide whether to open a vent.
A gardener wants to know how hot it got while the controller was
offline. Both use the same thermometer. Can one reading answer both
questions?

The **Internet of Things (IoT)** connects devices that sense or change
their surroundings. We will follow a reading from the sensor to each
consumer, decide what information has to survive a disconnection and
then build the two paths out of MIoT applications and radio interfaces.

What does the receiver need?
----------------------------

Suppose the sensor measured 21 °C at noon, 29 °C at 12:05 and 22 °C at
12:10. The controller comes back at 12:11. The latest sample may be
fresh enough to control the vent. From that sample alone the gardener
has no way to recover the peak.

A **resource** is an item a client can address, such as
``/sensors/temp``. With the Constrained Application Protocol (CoAP)
the controller sends a GET request to a server and receives a
representation of the resource. The client can also register its
interest in future changes. A server that holds only the latest value
cannot answer a question about yesterday's maximum.

A sensor can instead **publish** each reading under a name called a
**topic**. An MQTT **broker** receives the publication and compares
its topic with the filters supplied by subscribers. The sensor can
serve a display and a recorder without knowing either address. To keep
the history, the recorder must receive and save the samples or have
somewhere to collect them after an outage.

.. figure:: figures/telemetry-paths.svg
   :alt: A client reads a named resource from a server. A publisher sends a value to a topic that a broker matches to a subscriber.
   :align: center
   :width: 100%

   Above, the client chooses when to ask. Below, the publisher chooses
   when to send. A subscriber first tells the broker which topics it wants.

How old is the reading?
~~~~~~~~~~~~~~~~~~~~~~~

A short request time can hide a stale measurement. If the controller
asks at 12:11:00 and receives the 12:10 sample 8 ms later, the request
took **8 ms** and the sample is **60.008 s** old. To measure age, include
the time of measurement in the data. A response timestamp alone only
tells us when the reply arrived.

For the recorder, give each sample a sequence number as well. If the
display receives samples 10, 10 and 12, its delivery count is three.
It has seen two different samples and lacks number 11. The same
temperature can occur twice, so comparing the text of the readings
would give a different answer again.

What can delay a small message?
-------------------------------

Before a client can send a request it may have to join a radio network
and set up an association with its peer. Once it can send, the radio
may still be busy. A long request may require several **frames**, the
units transmitted over one link. All the pieces must reach the
receiver before it can process that request.

* **At the application**, decide whether to wait for an answer, retry
  a message or leave a copy at a broker. Acknowledgements apply to
  the particular exchange that generated them.
* **At the transport**, the User Datagram Protocol (UDP) carries
  individual datagrams. Lost datagrams can leave gaps. The Transmission
  Control Protocol (TCP) supplies an ordered byte stream. One lost
  segment can hold up later bytes on that connection.
* **On the radio**, devices share a channel. Even a small sample can
  wait for a scheduled opportunity. The delay before transmission
  may exceed the time it takes to send the bytes.

Two application paths in MIoT
-----------------------------

The :doc:`first run </README>` combines these paths on a single link.
Start with :download:`secure.ini </examples/lowpan/secure.ini>`.
It includes :download:`link.inc </examples/lowpan/link.inc>` for the
network and :download:`gateway.inc </examples/lowpan/gateway.inc>`
for the publication. Follow the arrows in each direction.

.. figure:: figures/two-paths.svg
   :alt: CoAP crosses the link in both directions. MQTT-SN crosses to node 1, where both MQTT connections use loopback.
   :align: center
   :width: 100%

   In A the CoAP client waits for a reply from the other node. In B
   only the sensor and gateway need the radio to exchange the reading.

1. On node 0, ``app[0]`` is a :ned:`CoapDtlsClient`. It uses modeled
   Datagram Transport Layer Security (DTLS) over UDP. The server on
   node 1 reads :download:`resources.xml </examples/coap/resources.xml>`
   and returns ``21C``. The conversation stays open for a second read.
2. On node 0, ``app[1]`` is a :ned:`MqttSnClient`. It publishes the
   four bytes spelling ``23.5`` under ``sensor/temperature``. A gateway
   on node 1 translates MQTT for Sensor Networks (MQTT-SN) to MQTT.
   It contacts the local broker at the IPv6 loopback address ``::1``.
   The subscriber on the same host has requested ``sensor/#``.
3. Both radio paths use IPv6. The 6LoWPAN layer compresses headers
   and divides large datagrams into fragments. The IEEE 802.15.4
   medium access control (MAC) layer handles each frame.

The two temperatures come from independent inputs. To compare the age
of a sample along these paths, first supply a common sample time and
value. The example models the messages. It supplies no temperature
dynamics or automatic feedback from the vent.

Choose what to measure
----------------------

.. list-table:: Starting points in MIoT
   :header-rows: 1

   * - Question
     - Model
     - First observation
   * - When does the controller get an answer?
     - :doc:`ch-coap`
     - Request latency at the client
   * - What fits in a protected datagram?
     - :doc:`ch-dtls`
     - Record overhead and path limit
   * - Can the recorder catch up after a disconnect?
     - :doc:`ch-mqtt`
     - Deliveries at the subscriber
   * - Who holds a command while a sensor sleeps?
     - :doc:`ch-mqtt-sn`
     - Deliveries after the sensor polls
   * - How many frames carry one IPv6 datagram?
     - :doc:`ch-6lowpan`
     - Fragments sent and reassemblies
   * - When can the device transmit?
     - :doc:`ch-ieee802154`
     - Access requests and slot allocations

Choose a network
----------------

In OMNeT++, a **network** describes modules and their connections in
a NED file. A **configuration** selects the network and assigns parameter
values. A **run** selects one combination of those values and random
seeds. Use Qtenv to inspect an exchange on screen or Cmdenv to repeat it
from the terminal.

Start with a wired example to study how a client and server respond
to one another. The :doc:`delayed answer </showcases/coap/doc/index>`
uses a switch and two Ethernet links. The :doc:`radio example
</showcases/lowpan/doc/index>` adds the constraint that only part of
a long IPv6 datagram fits in one link frame. To study how a device
joins a network, start with :doc:`ch-ieee802154`.

Once you have chosen an endpoint, :doc:`ch-reading-results` shows
how to find its measurements. To build a new application, see
:doc:`/developers-guide/ch-iot-extensions`.
