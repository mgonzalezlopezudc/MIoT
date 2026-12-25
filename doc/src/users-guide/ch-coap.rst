Constrained Application Protocol (CoAP)
=======================================

.. figure:: figures/coap-exchange.svg
   :alt: A server can return a temperature in its acknowledgement or acknowledge first and send the temperature later.
   :width: 100%

A sensor can answer a read immediately if it has a recent measurement.
What should it do if it still needs half a second to sample the room?

The **Constrained Application Protocol (CoAP)** gives the server two
ways to reply. It can put the value in the acknowledgement, or it can
acknowledge receipt first and send a separate response when the value
is ready. The :doc:`response experiment </showcases/coap/doc/index>`
measures the difference.

Read a temperature
------------------

Run these commands from the MIoT root after sourcing ``setenv``.

.. code-block:: bash

   cd examples/coap
   miot --release -u Cmdenv -c NonConfirmable -r 0

In :download:`CoapNetwork.ned </examples/coap/CoapNetwork.ned>` a
client and a server connect to an Ethernet switch. A third host,
``updater``, stays idle in this run. The server listens on UDP port
5683. The client sends five GET requests, starting at 1 s and then
every two seconds.

Find the temperature in :download:`resources.xml </examples/coap/resources.xml>`.
The server uses the path to look up this entry.

.. code-block:: xml

   <resource path="/sensors/temp" methods="GET,PUT" contentFormat="0"
             obs="true" maxAge="60" rt="temperature" if="sensor"
             title="Room Temperature">21C</resource>

GET reads the value. PUT replaces it. Content format 0 identifies
plain text and ``maxAge`` gives the freshness interval in seconds.
An application that knows the resource type but lacks the path can
request ``/.well-known/core?rt=temperature``. Run ``ResourceDiscovery``
to see the server return matching links.

Who retries a lost request?
---------------------------

A non-confirmable GET still asks for a response. The message layer
sends it once. Set :par:`confirmable` to true to have the sender
wait for an acknowledgement and retry when its timer expires.

In ``ConfirmableLoss`` the two outgoing host links each have a packet
error probability of 0.25. For run 0, the client records five completed
requests, six packets sent and one retransmission. Look at
``requestFailed:count`` as well. A different sequence of losses can
exhaust the retry limit. The defaults allow four retransmissions and
choose the first timeout between 2 and 3 s.

A **message ID** identifies the message being acknowledged. A **token**
matches a response to the request. When a server answers separately,
its reply has its own message ID and echoes the original token.

Watch a resource change
-----------------------

In ``Observe`` the client sets :par:`observe` on a single GET.
The server remembers the client's interest. At 3, 6 and 9 s the updater
writes ``23C`` to the same resource. Look at ``client.app[0]``.

* ``requestCompleted:count`` is **1** for the initial request.
* ``notificationReceived:count`` is **4**. The first representation
  counts, followed by three notifications. This workload writes the
  same text three times, so four notifications do not imply four
  distinct temperatures.

Transfer a larger value
-----------------------

In ``Block2Download`` the client asks for ``/large/manual``. Both
endpoints prefer 64-byte blocks. The client sends four GET messages
to complete **one** read. In ``Block1Upload`` the client sends the
firmware in three PUT messages. The request tag helps the server
distinguish uploads. ``ObserveBlockwise`` joins the two ideas by
observing an image and retrieving the rest of each version in blocks.

A CoAP block belongs to an application exchange. A radio may still
split the datagram carrying that block into :doc:`6LoWPAN fragments
<ch-6lowpan>`. Use the CoAP counters to count requests and the
interface counters to count fragments.

Use a protected association
---------------------------

From the repository root, try the same resource over modeled Datagram
Transport Layer Security (DTLS).

.. code-block:: bash

   cd examples/coapdtls
   miot --release -u Cmdenv -c PskBasic -r 0

The ``coaps://server:5684/sensors/temp`` URI selects the protected
service. One association carries three reads. Check
``client.app[0].dtls`` for establishment and ``client.app[0].coap``
for completions. ``CertificateMutualAuth`` changes the authentication
profile and sends two PUTs to ``/actuators/log``. To isolate transport
costs, use the :doc:`DTLS examples <ch-dtls>`. For the response matching
code, see :doc:`/developers-guide/ch-coap`.
