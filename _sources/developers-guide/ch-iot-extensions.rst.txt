Extending an IoT network
========================

.. figure:: figures/landscapes/dev-iot-extensions.webp
   :figclass: chapter-scene
   :alt: A vineyard sensor sends a reading to a gateway connected to a chart recorder.
   :align: center
   :width: 100%

   **At the recorder.** The gateway light flashes. Which event tells
   you the reading made it onto the chart?

Imagine a temperature sensor reporting to a controller. The sensor uses
MQTT-SN, a messaging protocol designed for constrained devices, to reach
a gateway over the radio. The gateway forwards the reading using MQTT.
A radio trace shows registration, publication and acknowledgements.
The controller receives the reading on a separate connection entirely
inside node 1.

.. figure:: figures/openings/observe.svg
   :alt: A sensor sends 23.5 over MQTT-SN to a gateway. The gateway forwards it over MQTT to an observer that receives four bytes.
   :align: center
   :width: 100%

   The radio trace covers the sensor-to-gateway leg. Count delivery at the
   observer to see the outcome of the complete route.

Start at the observer in :doc:`/users-guide/ch-reading-results`.
To count the readings that reach it, trace the delivery statistic
back to the line of C++ that hands over the packet.

Which object owns the measurement?
----------------------------------

Before changing the model, decide what outcome you want to measure. A
transmission can be followed by retries, forwarding and subscription
matching before delivery. An OMNeT++ module **emits a
signal** when an event of interest occurs.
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

Start under ``src/miot/`` and follow the decision that determines your
result. NED selects modules and parameters. Their C++ classes handle
events. Message declarations define fields, while serializers determine
the bytes sent across a network. Following only one of these views can
leave a gap between the configured model and the packet on the wire.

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

Resolve ``^.dtls`` from ``coap`` by moving up to the compound application
and selecting its ``dtls`` child. The path lets the client call the engine
directly. The engine then sends UDP traffic through the socket gates.
This distinction helps when a gate trace appears to skip the client.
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

The next chapter follows a single CoAP read through two independent
lifetimes, acknowledgement of a message and completion of the request.
That distinction makes a useful starting point for modifying an application.
