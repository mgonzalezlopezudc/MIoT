MIoT Internet of Things Simulator
=================================

A greenhouse sensor sends 23.5 °C to a gateway. By the time the
sensor gets an acknowledgement, the subscriber has already had
the reading for 2.944 ms. How did the reading get there first?

In this run the gateway, broker and subscriber share a host. Their
messages stay on that host. The acknowledgement has to cross the
radio link. Move the subscriber to another network and the order
could reverse.

.. figure:: miot-telemetry.svg
   :alt: A greenhouse sensor sends a reading to a gateway. The broker distributes it to a display and a recorder.
   :align: center
   :width: 100%

   The display needs the latest value. The recorder needs every
   sample. The broker can serve both from the same publication.

If you are new to IoT protocols, start with
:doc:`users-guide/ch-iot-overview`. Compare asking a sensor for a
value with subscribing to its readings. Then :ref:`follow four bytes
<reading-on-the-radio>` from the application to a radio frame.

To try both exchanges, see :doc:`installation and first run <README>`.
:doc:`users-guide/ch-reading-results` shows how to measure the wait
for an answer and check when a publication reaches the display.

Choose a first experiment
-------------------------

Start with the :doc:`application showcases <showcases/applications/index>`.
Play two runs together and step through the messages that explain a
missed fire alarm, a mistimed light show or the extra warning a town
gets before a flood.

* **Check a remote site.** Compare a leak warning, a refrigerator
  alarm and a morning collection list in :doc:`LoRaWAN in the field
  <showcases/lorawan/doc/index>`.
* **Read a sensor.** The server receives a request before the value
  is ready. See :doc:`which reply carries the temperature
  <showcases/coap/doc/index>`. Then calculate :doc:`how much room
  remains for the reading <showcases/dtls/doc/index>` on a routed path.
* **Keep a record.** Stop a display while a sensor continues to send.
  Find out :doc:`which readings survive <showcases/mqtt/doc/index>`,
  then introduce a burst of errors and see :doc:`who repeats a lost
  publication <showcases/mqttsn/doc/index>`.
* **Share a channel.** Count :doc:`how many frames carry a ping
  <showcases/lowpan/doc/index>`. Compare a device that polls for a
  reply with one that :doc:`reserves time to receive it
  <showcases/ieee802154/doc/index>`.

Each showcase includes the configuration, measurements and commands
to repeat it. To change how an endpoint handles a message, start with
:doc:`developers-guide/ch-iot-extensions`.

.. toctree::
   :caption: Getting started
   :maxdepth: 3

   Installation and first run <README>
   Choosing an interface <INTEGRATION>
   users-guide/ch-reading-results

.. toctree::
   :caption: User guide
   :maxdepth: 3

   users-guide/ch-iot-overview
   users-guide/ch-coap
   users-guide/ch-dtls
   users-guide/ch-mqtt
   users-guide/ch-mqtt-sn
   users-guide/ch-6lowpan
   users-guide/ch-ieee802154
   users-guide/ch-ble

.. toctree::
   :caption: Showcases
   :maxdepth: 4

   showcases/applications/index
   showcases/lorawan/doc/index
   showcases/coap/doc/index
   showcases/dtls/doc/index
   showcases/mqtt/doc/index
   showcases/mqttsn/doc/index
   showcases/lowpan/doc/index
   showcases/ieee802154/doc/index

.. toctree::
   :caption: Developer guide
   :maxdepth: 3

   developers-guide/conformance
   developers-guide/ch-iot-extensions
   developers-guide/ch-coap
   developers-guide/ch-dtls
   developers-guide/ch-mqtt
   developers-guide/ch-6lowpan
   developers-guide/ch-ieee802154

.. toctree::
   :caption: Migration guide
   :maxdepth: 2

   migration-guide/dtls
   migration-guide/ieee802154

.. only:: api

   API reference
   -------------

   * Find the parameters, gates and statistics of a simulated device in
     `NED and message types <ned/index.html>`_. OMNeT++ uses the NED
     language to describe a network and its modules.
   * Open `C++ classes and files <cpp/index.html>`_ to trace a
     packet from its arrival at a module to the callback that reports
     the outcome.

`MIoT source code on GitHub <https://github.com/mgonzalezlopezudc/MIoT>`_
