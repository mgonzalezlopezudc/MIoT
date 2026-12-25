Extending an IoT network
========================

.. figure:: figures/dev-interfaces.svg
   :width: 100%
   :alt: The application starts an operation. The endpoint sends packets. The interface prepares link frames. Each layer has its own measurement.

A sensor sends one temperature. A trace contains a registration,
a publication, an acknowledgement and several TCP packets. Where
should you put a counter for the reading?

Start with the subscriber in :doc:`/users-guide/ch-reading-results`.
It receives a four-byte payload from its broker. Count the handoff
there. To study radio load, move the measurement to the interface
on the other side of the gateway. The broker and subscriber use TCP
loopback and contribute no traffic on that link.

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
