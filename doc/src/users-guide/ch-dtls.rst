Datagram Transport Layer Security (DTLS)
========================================

.. figure:: figures/dtls-record.svg
   :alt: The DTLS peers establish one association and use it to carry a series of application datagrams over UDP.
   :width: 100%

A sensor sends a sample every half second. Does it have to negotiate
a new connection for every reading? The client and server first exchange
handshake messages to establish an **association**, the state they
keep for a conversation. They can then carry many samples in separate
DTLS **records** over UDP.

Measure setup and delivery separately
-------------------------------------

From the repository root with MIoT active, run the two-host example.

.. code-block:: bash

   cd examples/dtls
   miot --release -u Cmdenv -c Basic -r 0

The first 128-byte sample becomes ready at 100 ms. In ten seconds
the client produces 20 samples. Look at ``server.app[0].dtls`` for
one ``associationEstablished:count`` and 20 ``packetReceived:count``.
The establishment time describes setup. The receive count describes
application data. Handshake messages can be retried. Once the association
is ready, a lost application datagram still leaves a gap.

What does the model represent?
------------------------------

MIoT models message exchanges, record lengths, fragmentation, recovery,
processing queues and closure. **The simulation provides no encryption
or authentication.** Identity labels stand in for verification.
Certificate and signature sizes affect traffic. The model performs
no key derivation, real signatures or certificate-chain validation.

The default uses INET's ``EncryptedChunk`` to keep logical content
alongside the modeled expansion. Use declared UDP checksums and Ethernet
frame checks with this representation. For a link that needs actual
bytes, such as the :doc:`native radio <ch-6lowpan>`, set
``serializeRecords = true`` at both peers. The simulation bytes contain
visible content and a model-specific tag. They cannot serve as ciphertext
for a real peer.

Choose a handshake
------------------

:download:`omnetpp.ini </examples/dtls/omnetpp.ini>` selects the endpoint
profiles. By default the endpoints use version 1.3, a pre-shared key
(PSK) profile and a cookie. The cookie asks the client to return a
value supplied by the server before the exchange proceeds.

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

Reconnect or change address?
----------------------------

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

How much can the application send?
----------------------------------

The **maximum transmission unit (MTU)** limits the IP packet size on
a link. In ``PathMtu`` the router's interface toward the server has an
MTU of 828 bytes. Subtract 20 bytes for IPv4 and eight for UDP. The resulting 800
bytes must hold both the record overhead and the application data.

.. list-table:: Space used by one modeled application record without padding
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
