Constrained Application Protocol (CoAP)
=======================================

.. figure:: figures/openings/separate.svg
   :alt: An empty acknowledgement stops retries while the sensor prepares a temperature response.
   :align: center
   :width: 100%

A controller asks a sensor for the temperature. A reply arrives
after 2 ms. A hundred milliseconds later the display is still blank.
What has the sensor told the controller?

The **Constrained Application Protocol (CoAP)** separates the receipt
of a message from the answer to a request. We will follow the two
identifiers that make this possible, see how to read a changing or
large resource, then put a client and a server on an Ethernet network
in MIoT.

What travels in a GET?
----------------------

Consider the address ``coap://server:5683/sensors/temp``. The client
uses the host name and port to reach the server. It sends a GET with
two Uri-Path options, ``sensors`` and ``temp``. Together they select
a **resource**, the item the server makes available at that path.

The reply can carry a code such as ``2.05 Content``, a Content-Format
option identifying plain text and the three bytes ``21C``. These bytes
are a **representation** of the resource. A PUT can replace that
representation. A GET for a missing resource can instead return
``4.04 Not Found``. A prompt reply by itself says little about
whether the client obtained a usable temperature.

The User Datagram Protocol (UDP) binding in `RFC 7252 <https://www.rfc-editor.org/rfc/rfc7252.html#section-3>`__
starts each message with four bytes. The header carries the version,
message type, token length, code and a 16-bit message ID. A token and
options can follow. When there is a payload, a byte with value ``0xFF``
marks its beginning.

When is an acknowledgement enough?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A **confirmable** message (CON) asks the peer to acknowledge it. When
the value is ready, the sensor can include it in the acknowledgement
(ACK). This is a **piggybacked response**. If the sensor has to take a
measurement first, it can send an empty ACK and return the value later
in a **separate response**.

.. figure:: figures/coap-exchange.svg
   :alt: A server can return a temperature in its acknowledgement or acknowledge first and send the temperature later.
   :align: center
   :width: 100%

   In the exchange on the right, the first packet back carries only
   the four-byte header. The value comes in the next packet. A
   confirmable response also needs the final ACK shown below.

.. figure:: figures/coap-identifiers.svg
   :alt: Message IDs 41 and 87 each match an ACK. Token A7 connects the response to the GET. Four blocks carry a separate 205-byte resource.
   :align: center
   :width: 100%

   Follow token A7 in A. The empty ACK has no token. In B, count the
   bytes covered by the last block of a different resource.

.. admonition:: Two lookups for one temperature

   Imagine a client sends message **41** with token **A7**. The server
   acknowledges 41. The client can now stop retransmitting the GET.
   It keeps the request open because it still needs a response.

   The sensor replies with message **87** and copies A7. The client
   finds the request by the responding peer and token. It sends an
   empty ACK for **87**. The numbers are illustrative. Each endpoint
   chooses its own message IDs.

A lost ACK can cause a repeat of the same confirmable message. The
receiver can recognize the repeated message ID from that peer and
return a cached reply. A **non-confirmable** (NON) GET still requests
a value. The message layer sends the GET once.

What if the value changes during the read?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A client can put the Observe option in a GET. If the server accepts,
the first response supplies the current representation. Subsequent
**notifications** carry the same token. An Observe sequence value
helps the client recognize an older update that arrived late. A server
can combine rapid changes, so an observation need not provide a history
of every intermediate value. See `RFC 7641 <https://www.rfc-editor.org/rfc/rfc7641.html>`__.

A representation may take several request/response exchanges to
transfer. **Block2** divides a response body into numbered blocks.
For the 205-byte manual in panel B, the client retrieves three full
64-byte blocks and a final 13 bytes. Block numbers start at zero.
The More bit tells it whether to fetch another block. When the resource
can change, an entity tag (ETag) helps distinguish versions.

**Block1** divides a request body, for example a firmware upload.
The server can indicate that it is ready for the next piece with
``2.31 Continue``. The block options in
`RFC 7959 <https://www.rfc-editor.org/rfc/rfc7959.html>`__ describe
parts of an application body. A link can still split the datagram
carrying one block into :doc:`several frames <ch-6lowpan>`.

CoAP modeling in MIoT
---------------------

Put :ned:`CoapClient` and :ned:`CoapServer` in the ``app[]`` slots
of two INET hosts. The server selects a resource table and listens
on a UDP port. The client names that host and chooses a method and
path. These settings come from the :download:`example configurations
</examples/coap/omnetpp.ini>`.

.. code-block:: ini

   *.server.numApps = 1
   *.client.numApps = 1
   *.server.app[0].typename = "CoapServer"
   *.server.app[0].localPort = 5683
   *.server.app[0].resources = xmldoc("resources.xml")
   *.client.app[0].typename = "CoapClient"
   *.client.app[0].localPort = 16000
   *.client.app[0].peerAddress = "server"
   *.client.app[0].peerPort = 5683
   *.client.app[0].requestMethod = "GET"
   *.client.app[0].requestUri = "/sensors/temp"
   *.client.app[0].confirmable = false

Read a temperature
~~~~~~~~~~~~~~~~~~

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

To see both response policies on these links, run the
:doc:`temperature showcase </showcases/coap/doc/index>`. Set
:par:`responseDelay` on the server to change when the value is ready.

Who retries a lost request?
~~~~~~~~~~~~~~~~~~~~~~~~~~~

Set :par:`confirmable` on the client. The defaults choose the first
timeout between 2 and 3 s, double the interval after a retry and allow
four retransmissions. With a first timeout of 2.5 s, the first two
retries would occur 2.5 and 7.5 s after the original transmission
if the exchange remained active.

In ``ConfirmableLoss`` the two outgoing host links each have a packet
error probability of 0.25. For run 0, the client records five completed
requests, six packets sent and one retransmission. Look at
``requestFailed:count`` as well. A different sequence of losses can
exhaust the retry limit.

Watch a resource change
~~~~~~~~~~~~~~~~~~~~~~~

In ``Observe`` the client sets :par:`observe` on a single GET.
The server remembers the client's interest. At 3, 6 and 9 s the updater
writes ``23C`` to the same resource. Look at ``client.app[0]``.

* ``requestCompleted:count`` is **1** for the initial request.
* ``notificationReceived:count`` is **4**. The first representation
  counts, followed by three notifications. This workload writes the
  same text three times, so four notifications do not imply four
  distinct temperatures.

Transfer a larger value
~~~~~~~~~~~~~~~~~~~~~~~

In ``Block2Download`` the client asks for ``/large/manual``. Both
endpoints prefer 64-byte blocks. The client sends four GET messages
to complete **one** read. In ``Block1Upload`` the client sends the
firmware in three PUT messages. The request tag helps the server
distinguish uploads. ``ObserveBlockwise`` joins the two ideas by
observing an image and retrieving the rest of each version in blocks.

Compare ``packetSent:count`` with ``requestCompleted:count`` at
``client.app[0]``. With no losses, the download gives four sends
and one completion. Reducing the block size changes the first count.

Use a protected association
~~~~~~~~~~~~~~~~~~~~~~~~~~~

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
