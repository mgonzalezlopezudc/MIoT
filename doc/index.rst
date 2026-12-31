IoT communications with MIoT
=============================

The greenhouse reaches 30 °C and the vent stays shut. The thermometer
works. The network delivers every reply. The controller even follows
its instructions to the letter. How did the heat go unnoticed?

.. figure:: users-guide/figures/greenhouse.svg
   :alt: The probe reports 30 degrees from 6.1 to 8.2 seconds. The controller checks at 5 and 9 seconds, on either side of the hot interval.
   :width: 100%

   The controller opens the vent at 28 °C. Cover the orange part of the
   trace and read just the two dots. What could the controller possibly
   conclude about those four seconds?

This book follows a measurement from a sensor to the device that acts
on it. Along the way we'll meet a radio that sleeps through a command,
a server that acknowledges a question before it can answer, and a
recorder that comes back online to find a gap in its history.

Start with :doc:`users-guide/ch-iot-overview`. You'll need a working
knowledge of packets, transport protocols and digital communication.
We introduce each Internet of Things (IoT) protocol as we need it.
You can read the explanations and play the recorded experiments in a
browser. In the `five field studies <_static/field/index.html>`_, for example,
you can compare how many readings reach a factory controller and how
many arrive in time to act on. To change the network or inspect the raw results, follow
:doc:`the installation instructions <README>` for MIoT, a library of
simulation models for OMNeT++ and INET.

Reading the book
----------------

Parts I–IV follow the reading through the protocols. At the end of a
chapter, write down what the receiver should see and which event would
prove you wrong. Part V shows how to obtain that evidence. Part VI
collects the experiments so you can also use them as a laboratory manual.

In Part VII you'll return to the greenhouse with two customers to
satisfy. The vent needs a warning while the air is hot. The gardener
needs a record that survives a network outage. Part VIII follows the
measurements into the source code and asks how much confidence to put
in the result. Keep the :doc:`glossary <users-guide/glossary>` and the
:doc:`guide to reproducing a run <users-guide/reproduce>` handy.

Contents
--------

.. toctree::
   :caption: I · Understanding IoT communications
   :maxdepth: 1

   users-guide/ch-iot-overview
   users-guide/ch-constraints

.. toctree::
   :caption: II · Communicating with devices
   :maxdepth: 1

   users-guide/ch-coap
   users-guide/ch-dtls
   users-guide/ch-mqtt
   users-guide/ch-mqtt5
   users-guide/ch-mqtt-sn
   users-guide/ch-lwm2m

.. toctree::
   :caption: III · Connecting constrained devices
   :maxdepth: 1

   users-guide/ch-ieee802154
   users-guide/ch-6lowpan
   users-guide/ch-ble
   users-guide/ch-lorawan
   users-guide/ch-schc

.. toctree::
   :caption: IV · Building multihop networks
   :maxdepth: 1

   users-guide/ch-tsch
   users-guide/ch-rpl
   users-guide/ch-sixtisch
   users-guide/ch-thread

.. toctree::
   :caption: V · The simulation laboratory
   :maxdepth: 1

   Installation and first run <README>
   users-guide/ch-reading-results
   Choosing an interface <INTEGRATION>

.. toctree::
   :caption: VI · Experimental investigations
   :maxdepth: 1

   users-guide/lab-coap
   showcases/coap/doc/index
   users-guide/lab-dtls
   showcases/dtls/doc/index
   users-guide/lab-mqtt
   showcases/mqtt/doc/index
   users-guide/lab-mqtt5
   users-guide/lab-mqtt-sn
   showcases/mqttsn/doc/index
   users-guide/lab-lwm2m
   users-guide/lab-ieee802154
   showcases/ieee802154/doc/index
   users-guide/lab-6lowpan
   showcases/lowpan/doc/index
   users-guide/lab-ble
   users-guide/ble-study
   users-guide/lab-lorawan
   users-guide/lab-schc
   users-guide/lab-tsch
   users-guide/lab-rpl
   users-guide/lab-sixtisch
   users-guide/lab-thread
   users-guide/lab-energy
   users-guide/lab-delivery

.. toctree::
   :caption: VII · Designing IoT systems
   :maxdepth: 2

   showcases/applications/index
   showcases/lorawan/doc/index
   users-guide/ch-design

.. toctree::
   :caption: VIII · Inside MIoT
   :maxdepth: 1

   developers-guide/ch-iot-extensions
   developers-guide/ch-coap
   developers-guide/ch-dtls
   developers-guide/ch-mqtt
   developers-guide/ch-ieee802154
   developers-guide/ch-6lowpan
   developers-guide/ch-recovery
   developers-guide/ch-evidence
   developers-guide/conformance

.. toctree::
   :caption: Appendices · Reference and migration
   :maxdepth: 1

   users-guide/glossary
   users-guide/reproduce
   migration-guide/dtls
   migration-guide/ieee802154

.. only:: api

   Reference books
   ---------------

   To look up the parameters, connections or statistics of a simulated
   device, use the `module and message reference <ned/index.html>`_.
   To follow an incoming packet through to the method that reports
   the outcome, use the `C++ reference <cpp/index.html>`_.

`MIoT source code on GitHub <https://github.com/mgonzalezlopezudc/MIoT>`_
