Extending an IoT network
========================

.. figure:: figures/openings/observe.svg
   :alt: The sensor publishes over MQTT-SN, the gateway translates and the observer receives four bytes.
   :align: center
   :width: 100%

You want to count the temperature readings delivered to a
controller. The packet trace includes a topic registration, a
publication, acknowledgements and TCP segments. Which event would
you subscribe to?

We will start with the observer in :doc:`/users-guide/ch-reading-results`,
trace a statistic back to its signal and follow the code that delivers
the packet. Then we will connect a second application to the host and
choose a test for a change to the model.

Which object owns the measurement?
----------------------------------

An OMNeT++ module **emits a signal** when an event of interest occurs.
A statistic selects a signal, optionally transforms its value and
records the result. One signal can drive several statistics. A
delivery count and a byte total can therefore describe exactly the
same events.

.. figure:: figures/dev-interfaces.svg
   :align: center
   :width: 100%
   :alt: The application starts an operation. The endpoint sends packets. The interface prepares link frames. Each layer has its own measurement.

   Choose one place to count. The link can send several frames while
   the application completes a single operation.

Open :download:`MqttClient.ned </src/miot/applications/mqtt/MqttClient.ned>`
and find the two statistics that use :ned:`packetSentToUpper`.

.. code-block:: ned

   @statistic[deliveredMessages](source=packetSentToUpper; record=count);
   @statistic[deliveredBytes](source=packetBytes(packetSentToUpper); record=sum);

Follow :cpp:`MqttClient::deliverPublication()` in ``MqttClient.cc``.
For the observer on ``node[1].app[3]``, the publication spells
``23.5``. One packet contributes one to the first statistic and four
to the second. An application that delivers the same packet twice
increments both twice. To count distinct samples, carry an identifier
through the workload and inspect it at delivery.

Now move the measurement to node 0. The MQTT-SN registration and
publication use the radio. The gateway's MQTT connection to the broker
and the observer's connection both use loopback on node 1. Capturing
the radio link cannot tell you whether the observer's subscription
matched.

Find the module that owns the decision
--------------------------------------

A NED file selects the modules and their parameters. The C++ class
handles events. A message declaration describes fields, and a
serializer determines which bytes cross the network. Start under
``src/miot/``.

.. list-table:: Where to follow a packet
   :header-rows: 1

   * - Decision
     - Source directory
     - Walkthrough
   * - Which request does this answer complete?
     - ``applications/coap``
     - :doc:`ch-coap`
   * - Can the application send on this path?
     - ``transportlayer/dtls``
     - :doc:`ch-dtls`
   * - Which clients get a copy?
     - ``applications/mqtt`` and ``applications/mqttsn``
     - :doc:`ch-mqtt`
   * - Will the encoded packet fit?
     - ``linklayer/lowpan``
     - :doc:`ch-6lowpan`
   * - Can the MAC send the frame now?
     - ``linklayer/ieee802154``
     - :doc:`ch-ieee802154`

MIoT uses the ``miot.*`` NED packages and includes headers under
``miot/``. Its C++ types retain the ``inet`` namespace and nested
protocol namespaces. Look for ``@class`` in the NED declaration when
the module and implementing class have different names.

Add an application to an existing host
--------------------------------------

Start with :download:`CoapDtlsClient.ned </src/miot/applications/coapdtls/CoapDtlsClient.ned>`.
A compound module implements INET's ``IApp`` interface, so a host can
select it with a single ``typename`` assignment. The module contains
the CoAP client and the DTLS engine. Only the engine's socket gates
connect to the host. The client calls the engine through a socket
object. A gate diagram therefore shows only part of the path.

.. code-block:: ned

   submodules:
       coap: CoapClient {
           dtlsModule = "^.dtls";
       }
       dtls: <default("Dtls")> like IDtls;
   connections allowunconnected:
       socketIn --> dtls.socketIn;
       dtls.socketOut --> socketOut;

Read ``^.dtls`` relative to ``coap``. Move up to the compound
application and select its ``dtls`` child. A path to a sibling and
a gate connection serve different purposes. The client calls the
engine through the module path. UDP uses the socket gates.
See :doc:`ch-coap` for why the declaration order also matters when
a host stops.

To change when an application generates traffic, keep the same host
and transport. In :ned:`DtlsApp` the source supplies packets to the
adapter. Try changing ``source.productionInterval`` before replacing
that source. To change the service a packet receives, follow the
adapter's callback into the engine.

Choose a check for the change
-----------------------------

* For a workload change, run the original and modified configurations
  with the same seed. Compare receiver counts before comparing times.
* For a new message field, check the serializer and dissector. A typed
  chunk can retain a value that the serialized form omits. Compare
  both paths in the :doc:`managed network </showcases/ieee802154/doc/index>`.
* For a lifecycle change, check what happens to a pending operation
  when a module stops, crashes and restarts. Look for the last callback
  as well as the first successful send.

From the repository root, ``make check MODE=release`` runs the example
checks. For individual fixtures, build matching debug libraries and
use ``tests/run-test`` as described in :doc:`/README`. Consult
:doc:`/INTEGRATION` before changing registration or initialization
order. Those choices can affect every node that loads the library.
