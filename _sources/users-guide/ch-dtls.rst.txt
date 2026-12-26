Datagram Transport Layer Security (DTLS)
========================================

.. figure:: figures/openings/association.svg
   :alt: The client sets up one association. The server receives twenty separate 128-byte samples in ten seconds.
   :align: center
   :width: 100%

A sensor wakes every half second and sends one reading. If a
datagram is lost on the way, does the sensor repeat the handshake,
send the sample again or move on to the next reading?

**Datagram Transport Layer Security (DTLS)** lets two applications
exchange protected datagrams over an unreliable transport such as
the User Datagram Protocol (UDP). A real DTLS endpoint can check who
its peer is, keep the contents private and detect changes to a
datagram. It preserves message boundaries. Each reading can reach
the application independently, even if an earlier reading went missing.

.. important::

   MIoT simulates the exchanges and their cost. The model provides
   **no encryption or authentication**. Use fictitious data, including
   for the identities and keys in an experiment.

What survives the loss of a datagram?
-------------------------------------

Two peers first agree on a protocol version and how to protect their
traffic. The **handshake** builds the state for a conversation, called
an **association**. A **record** carries a piece of handshake traffic,
an alert or application data. Several records can belong to the same
association, each with a record number. In the following example a
single UDP datagram carries one application record. The receiver
removes the record overhead before passing the sample up.

A server can ask the client to echo a **cookie**, a value chosen by
the server. The returning value gives the server evidence that a
reply reached the client's address. Follow the first three arrows
below. This check costs a trip to the client and back before the
server sends the rest of its handshake.

.. figure:: figures/dtls-record.svg
   :alt: The DTLS peers establish one association and use it to carry a series of application datagrams over UDP.
   :align: center
   :width: 100%

   The ``Basic`` example uses DTLS 1.3. The diagram groups the
   server's handshake messages and omits acknowledgements and retries.
   The two samples reuse the same association.

The **ClientHello** offers the versions and options the sensor can
use. After the cookie exchange, the **ServerHello** reports the
server's selection. With a **pre-shared key (PSK)** the peers already
share a secret. A certificate profile can instead carry credentials
in the handshake. The **Finished** messages let real peers check
that they agree on the handshake. MIoT models the messages and
their sizes. A longer certificate can add transmissions before the
first sample even when the sample size stays fixed.

A peer often has several handshake messages to send before it expects
an answer. This group is a **flight**. A long message, for example a
certificate, can span several records. A receiver uses the handshake
message sequence number and fragment offsets to put the pieces back
together even when UDP delivers them out of order.

* **During setup**, the sender can retry missing handshake traffic.
  DTLS 1.3 acknowledgements can identify records that arrived so the
  sender can avoid repeating acknowledged pieces. DTLS 1.2 normally
  repeats a flight. See the flight examples in
  `RFC 9147, section 5.7 <https://www.rfc-editor.org/rfc/rfc9147.html#section-5.7>`__.
* **After setup**, losing sample 8 need not prevent delivery of
  sample 9. DTLS supplies no application retransmission. An application
  that needs an answer can run a protocol such as :doc:`CoAP <ch-coap>`
  inside the association.

Can a late sample still arrive?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Imagine that the receiver gets records **7, 9, 8, 9** in that order.
It can deliver 9 before 8. When 8 finally arrives the receiver can
see that it fills a gap. The second copy of 9 has already been seen
and is discarded. A display that cares about the newest measurement
still needs a sample time or sequence number to avoid replacing a
newer reading with an older one.

The receiver keeps this history in a sliding **replay window**.
MIoT's default :par:`replayWindowSize` is 64. If 80 is the highest
record number accepted, the window covers 17 through 80. An unseen
17 can still pass this check. A late 16 falls outside. The example
assumes a single direction and **epoch**, the period using one set
of traffic keys. See
`RFC 9147, section 4.5.1 <https://www.rfc-editor.org/rfc/rfc9147.html#section-4.5.1>`__.

Now suppose the application retries a confirmable CoAP GET. DTLS
carries the repeated GET in a **new record**. The CoAP message ID
still identifies it as a retry. The two layers recognize different
kinds of duplicates.

How large can a sample be?
~~~~~~~~~~~~~~~~~~~~~~~~~~

The **path maximum transmission unit (MTU)** is the smallest IP packet
limit along the route. Count the headers from the outside in. The
example below uses an IPv4 header without options, one UDP header
and a single unpadded application record. A **connection ID (CID)**
lets a peer recognize an association when the sender's address or
port changes. Including it consumes some of the record budget.

.. figure:: figures/record-space.svg
   :alt: IPv4 and UDP leave 800 bytes. A five-byte header, eight-byte CID, inner type and sixteen-byte tag leave 770 bytes.
   :align: center
   :width: 100%

   Start with the limit in A. In B, change just the ID length. The
   fields have been widened for readability. These lengths apply to
   the 1.3 record format selected in the example.

.. admonition:: Can the source send 775 bytes?

   The router allows 828 bytes. Subtract 20 for IPv4 and 8 for UDP.
   The remaining 800 bytes include a five-byte record header, one byte
   identifying the content and a 16-byte tag. In a real record the
   receiver uses the tag to check integrity. That leaves **778 bytes**.

   An eight-byte CID reduces the limit to **770 bytes**. The sample
   now exceeds it by five bytes. Splitting a large handshake message
   is a DTLS operation. Dividing this sample is up to the application.

DTLS modeling in MIoT
---------------------

:ned:`DtlsApp` supplies a source, a sink and a socket adapter. The
adapter passes samples to :ned:`Dtls`, which uses INET's UDP stack.
Choose the load at the source and the transport profile at the engine.

.. code-block:: ini

   *.client.app[0].io.destAddress = "server"
   *.client.app[0].io.destPort = 4433
   *.server.app[0].server = true
   *.server.app[0].dtls.localPort = 4433
   *.client.app[0].source.initialProductionOffset = 100ms
   *.client.app[0].source.productionInterval = 500ms
   *.client.app[0].source.packetLength = 128B

Measure setup and delivery separately
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

From the repository root with MIoT active, run the two-host example.

.. code-block:: bash

   cd examples/dtls
   miot --release -u Cmdenv -c Basic -r 0

In ten seconds the client produces 20 samples of 128 bytes each,
from 0.1 s through 9.6 s. Look at ``server.app[0].dtls`` for
one ``associationEstablished:count`` and 20 ``packetReceived:count``.
Read the establishment time at the client to measure setup. A count
at UDP includes the handshake packets. A count at the application
sink excludes them.

Why does each endpoint report one ``handshakeRetransmission:count``
even with the link error rate set to zero? In run 0 the client's
first ACK covers only part of the server's flight. The server
repeats its Finished message. When the client sees that repeat,
its own Finished still awaits acknowledgement, so it sends it
again. A retry tells you what the sender still needed to confirm.
It cannot establish that the link dropped a packet.

Which bytes cross the link?
~~~~~~~~~~~~~~~~~~~~~~~~~~~

Identity labels stand in for credential checks. Certificate and
signature lengths change the traffic. The model omits key derivation,
real signatures and certificate-chain validation.

The default uses INET's ``EncryptedChunk`` to keep logical content
alongside the modeled expansion. Use declared UDP checksums and Ethernet
frame checks with this representation. For a link that needs actual
bytes, such as the :doc:`native radio <ch-6lowpan>`, set
``serializeRecords = true`` at both peers. The simulation bytes contain
visible content and a model-specific tag. They cannot serve as ciphertext
for a real peer.

Choose a handshake
~~~~~~~~~~~~~~~~~~

:download:`omnetpp.ini </examples/dtls/omnetpp.ini>` selects the endpoint
profiles. By default the endpoints use version 1.3, a PSK profile
and a cookie. Look for the second ClientHello
before the first sample leaves the transport.

* ``Certificate`` replaces the PSK profile with certificate messages.
  ``Fragmentation`` raises :par:`certificateBytes` to 8192 B and lowers
  :par:`udpPayloadLimit` to 500 B. A handshake message now needs several
  datagrams. ``LossyHandshake`` adds link errors. Compare
  ``handshakeRetransmission:count`` with application deliveries.
* ``Legacy`` sets ``versions = "1.2"`` at both ends. In ``MixedVersions``
  the client offers ``"1.3 1.2"`` and the server accepts only 1.2.
  Peers prefer 1.3 when both support it. A timeout alone never selects
  an older version.
* ``DeferredAuthentication`` asks the client for a certificate after
  establishment. Enable :par:`postHandshakeAuthEnabled` at both ends.
  Only one request can be active. This option requires 1.3.

Keep the application workload fixed when comparing delay. In
``ProcessingCost`` a new packet arrives every millisecond while output
protection alone takes 2 ms. Work accumulates in the output queue and
some is still waiting at the cutoff. The example changes both the load
and the service time relative to ``Basic``. The separate input and
output costs are simulation parameters. A hardware comparison needs
measured values for the target device.

In ten seconds the server receives 4,949 samples in ``ProcessingCost``,
far more than in ``Basic``. To interpret this count, compare the input
rate of 1,000 samples/s with the output processor's ceiling of 500
samples/s for that service time. A higher delivery count can coexist
with a growing backlog.

Reconnect or change address?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In ``Reconnect`` the client closes at 2 s and opens again at 2.5 s.
The endpoints keep a **ticket**, a reference to saved session state.
With :par:`resumptionEnabled`, a compatible live ticket can shorten
the second handshake. The endpoints establish twice. Expired tickets
or a missing entry lead to a full handshake. :par:`ticketLifetime`
and :par:`maxSessions` bound the store. Stopping or crashing the engine
clears it.

``EarlyData`` offers one 32-byte datagram during resumption. It requires
version 1.3, an unused allowance, explicit sender and receiver choices
and :par:`earlyDataEnabled`. The example disables the cookie requirement
because a cookie retry rejects early data. The application decides what
to do after rejection. MIoT never resends it automatically.

In ``Migration`` the client changes its local UDP port to 44001 at 2 s.
The peers use **connection IDs** (CIDs) to recognize the association
and a heartbeat exchange to check the new path. Look for one
establishment per endpoint. Version 1.3 needs a spare peer ID for the
local move. ``LegacyMigration`` uses static negotiated IDs in version
1.2. A failed port change ends the association because the adapter
has already replaced the old socket.

Check the limit in each direction
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Run ``PathMtu`` for the routed example in the figure. The router
limits its outgoing interface toward the server. An answer travelling
back to the client can encounter a different limit.

.. list-table:: Overhead per modeled application record without padding
   :header-rows: 1

   * - Version
     - No CID
     - With an 8-byte outgoing CID
   * - DTLS 1.3
     - 22 B
     - 30 B
   * - DTLS 1.2
     - 37 B
     - 46 B

The :doc:`path experiment </showcases/dtls/doc/index>` shows the client
confirm a **770-byte** limit. Each direction has its own limit. An endpoint
can offer an empty receive ID with ``receiveConnectionId = false``.

With :par:`pathMtuDiscoveryEnabled`, heartbeat probes start at a
configured base of 512 UDP bytes and search upward in 128-byte steps.
This small base is a simulation choice. The sender allows three attempts
per size with increasing waits from :par:`pathMtuProbeTimeout`.
Successful migration resets confirmation to the base. A smaller budget
can cause a queued datagram to be refused. DTLS leaves application
segmentation to the sender.

For an application using this transport, see :doc:`ch-coap`. For callback
ownership, path changes and version-specific limits, see
:doc:`/developers-guide/ch-dtls`.
