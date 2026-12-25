Choosing an IoT model
=====================

.. figure:: figures/telemetry-paths.svg
   :alt: A client reads a named resource from a server. A publisher sends a value to a topic that a broker matches to a subscriber.
   :width: 100%

A greenhouse controller needs the temperature now. A recorder wants
every reading taken overnight. Should each device ask the sensor for
the latest value, or should the sensor announce each new sample?

**Internet of Things (IoT)** devices have different answers to that
question. A controller can read a **resource**, a named item such as
``/sensors/temp``. A recorder can subscribe to a **topic**, the name
under which the sensor publishes readings. A **broker** receives each
publication and finds the subscribers whose filters match its topic.

Follow a reading
----------------

In the :doc:`first example </README>` the same radio carries both
kinds of traffic. Look at the two applications on node 0.

1. The CoAP client uses modeled Datagram Transport Layer Security
   (DTLS) to ask the server on node 1 for ``/sensors/temp``.
   The server reads its resource table and replies with ``21C``.
2. The MQTT-SN client publishes ``23.5`` under ``sensor/temperature``.
   A **gateway** on node 1 translates the sensor protocol into MQTT.
   The broker on that node forwards the value to a matching subscriber.

Why do the temperatures differ? The server starts with the text in
:download:`resources.xml </examples/coap/resources.xml>`. The publisher
uses the four bytes in :download:`gateway.inc </examples/lowpan/gateway.inc>`.
The two inputs are independent. If the experiment calls for both paths
to carry the same sample, supply the same value and a common sample time.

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
