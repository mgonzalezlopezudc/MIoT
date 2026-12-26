Choosing an IoT model
=====================

.. figure:: figures/landscapes/iot-overview.png
   :alt: Beneath open greenhouse vents, a gardener checks the day’s temperature peak on a tablet beside the sensor.
   :align: center
   :width: 100%

A greenhouse controller has to decide whether to open a vent.
A gardener wants to know how hot it got while the controller was
offline. Both use the same thermometer. Can one reading answer both
questions?

The **Internet of Things (IoT)** connects devices that sense or change
their surroundings. A battery-powered thermometer may have little
memory and spend much of the day with its radio off. Such a device
is often called **constrained**. Even when a reading takes only four
bytes, it matters how often the device wakes, how many messages it
exchanges and who can store a message while it sleeps.

What does the receiver need?
----------------------------

Suppose the sensor measured 21 °C at noon, 29 °C at 12:05 and 22 °C at
12:10. The controller comes back at 12:11. The latest sample may be
fresh enough to control the vent. From that sample alone the gardener
has no way to recover the peak.

A **resource** is an item a client can address, such as
``/sensors/temp``. With the Constrained Application Protocol (CoAP)
the controller sends a GET request to the sensor, which acts as a
server. It returns a representation of the resource, such as the
text ``21C``. The client can also register its
interest in future changes. A server that holds only the latest value
cannot answer a question about yesterday's maximum.

A sensor can instead **publish** each reading under a name called a
**topic**. MQTT uses a **broker**, an intermediary that receives
publications. Each subscriber gives the broker a **filter** describing
the topics it wants. The broker forwards matching readings. The sensor can
serve a display and a recorder without knowing either address. To keep
the history, the recorder must receive and save the samples or have
somewhere to collect them after an outage.

.. figure:: figures/telemetry-paths.svg
   :alt: A client reads a named resource from a server. A publisher sends a value to a topic that a broker matches to a subscriber.
   :align: center
   :width: 100%

   The thermometer is the server in A and the publisher in B. In both
   cases the temperature travels from the thermometer to the display.
   Follow the first arrow to see who initiates each exchange.

When would you subscribe?
~~~~~~~~~~~~~~~~~~~~~~~~~

Suppose the sensor takes a sample every ten seconds. A display that
asks once a minute can miss five samples between reads. Asking ten
times a second may return the same sample a hundred times. This
repeated asking is called **polling**.

To follow changes, the display has two other choices. With
:doc:`CoAP Observe <ch-coap>` it asks the sensor to send updates
to a particular resource. The sensor remembers the interested client.
With :doc:`MQTT <ch-mqtt>` the display subscribes at the broker.
The broker remembers the filter and can match readings from many
sensors. A display can use one filter for the whole greenhouse even
as new thermometers join.

For the vent, a recent value may be enough. For the peak temperature,
ask which device stores **every** sample during an outage. A sensor
could keep a local log for later retrieval, or a broker could queue
publications for a returning recorder. The choice of protocol alone
does not create that history.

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
* **At the network layer**, an IPv6 address identifies the destination
  interface. A router chooses a next hop toward that destination.
  The link needs an address for that hop. On a radio network, 6LoWPAN
  can use the link addresses to shorten the IPv6 header.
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
   the gateway ends the radio exchange. The broker and display are
   separate applications on the gateway's host.

1. On node 0, ``app[0]`` is a :ned:`CoapDtlsClient`. It uses modeled
   Datagram Transport Layer Security (DTLS) over UDP. This adds the
   cost of setting up and protecting the exchange. MIoT simulates
   that cost without encrypting the bytes. The server on
   node 1 reads :download:`resources.xml </examples/coap/resources.xml>`
   and returns ``21C``. The conversation stays open for a second read.
2. On node 0, ``app[1]`` is a :ned:`MqttSnClient`. It publishes the
   four bytes spelling ``23.5`` under ``sensor/temperature``. A gateway
   on node 1 translates MQTT for Sensor Networks (MQTT-SN) to MQTT.
   It contacts the local broker at the IPv6 loopback address ``::1``.
   Loopback keeps the packets inside this host. The subscriber has
   requested ``sensor/#``, which matches all topics under ``sensor``.
3. Both radio paths use IPv6. The 6LoWPAN layer compresses headers
   and divides large datagrams into fragments. The IEEE 802.15.4
   medium access control (MAC) layer handles each frame.

The two temperatures come from independent inputs. To compare the age
of a sample along these paths, first supply a common sample time and
value. The example models the messages. It supplies no temperature
dynamics or automatic feedback from the vent.

.. _reading-on-the-radio:

From four bytes to a radio frame
---------------------------------

Follow the publication in B in ``AssociatedGateway``, run 1. Each layer
treats the data handed down to it as its **payload**. It adds the
information its peer needs. At the receiver the layers work in reverse.
Watch what happens to the four bytes spelling ``23.5``.

.. figure:: figures/reading-on-the-radio.svg
   :alt: Four reading bytes grow to 11 in MQTT-SN, 19 in UDP and 59 in IPv6. Compression reduces the packet to 20 bytes. The MAC sends a 43-byte frame.
   :align: center
   :width: 100%

   Each row measures the same publication at a different layer on
   node 0. The four green bytes survive every transformation.
   Only the last row goes to the radio.

1. **Name the reading.** The gateway has assigned a number to
   ``sensor/temperature``. :doc:`MQTT-SN <ch-mqtt-sn>` sends that
   number and other control fields with the reading. The resulting
   PUBLISH message occupies **11 bytes**.
2. **Reach the right application.** UDP adds eight bytes, including
   the destination port, 1884. IPv6 adds 40 bytes, including the
   address of node 1. Together they bring the packet to **59 bytes**.
   The port selects the gateway among the services on that node.
3. **Fit the link.** :doc:`6LoWPAN <ch-6lowpan>` represents the 48
   bytes of IPv6 and UDP headers in just nine bytes here. The
   11-byte message is unchanged. :doc:`IEEE 802.15.4 <ch-ieee802154>`
   adds a 21-byte header and a two-byte frame check sequence.
   The resulting **43-byte frame** fits in one transmission.

The gateway reconstructs the packet and looks up the topic name.
Its MQTT publication uses the full name again. Counting the 43 bytes
alone leaves out topic registration, acknowledgements and the physical
layer's preamble and header. Different addresses can also change the
compression. :ref:`Check the sizes and times in the event log
<publication-trace>` to see which costs this run incurs.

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
