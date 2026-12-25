MIoT Internet of Things Simulator
=================================

A sensor publishes a temperature while the display is offline. When the
display reconnects, which readings will it see? MIoT lets you follow a
reading through a radio link, a gateway and a message broker, then count
what reaches the application.

Start with :doc:`installation and first run <README>` to build MIoT
and try a two-node network. The :doc:`user guide <users-guide/ch-iot-overview>`
helps you choose a model. Each showcase changes one part of a working
network. The developer guide follows the same messages through the code.

.. figure:: miot-telemetry.svg
   :alt: A greenhouse sensor sends a temperature to a gateway. A broker distributes the reading to a display and a recorder.
   :align: center
   :width: 100%

Choose a first experiment
-------------------------

* **Read a resource** — A server acknowledges a request immediately.
  Find out :doc:`when the answer arrives </showcases/coap/doc/index>`
  and :doc:`how much data fits in a protected datagram </showcases/dtls/doc/index>`.
* **Publish a reading** — See which readings :doc:`survive a disconnect
  </showcases/mqtt/doc/index>` and who :doc:`retries a lost publication
  </showcases/mqttsn/doc/index>` on the way to the broker.
* **Share a radio channel** — Count :doc:`the fragments of one IPv6
  datagram </showcases/lowpan/doc/index>` or compare :doc:`polling with
  reserved time slots </showcases/ieee802154/doc/index>`.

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

.. toctree::
   :caption: Showcases
   :maxdepth: 4

   showcases/coap/doc/index
   showcases/dtls/doc/index
   showcases/mqtt/doc/index
   showcases/mqttsn/doc/index
   showcases/lowpan/doc/index
   showcases/ieee802154/doc/index

.. toctree::
   :caption: Developer guide
   :maxdepth: 3

   developers-guide/ch-iot-extensions
   developers-guide/ch-coap
   developers-guide/ch-dtls
   developers-guide/ch-mqtt
   developers-guide/ch-6lowpan
   developers-guide/ch-ieee802154

.. only:: api

   API reference
   -------------

   * Look up parameters, gates, signals and recorded statistics in
     `NED and message types <ned/index.html>`_. OMNeT++ uses the NED
     language to describe a network and its modules.
   * Open `C++ classes and files <cpp/index.html>`_ to see which methods
     process each packet and which objects keep the state between events.

`MIoT source code on GitHub <https://github.com/mgonzalezlopezudc/MIoT>`_
