Measure DTLS setup and record overhead
======================================

:doc:`DTLS <ch-dtls>`  ·  :doc:`Lab setup </README>`

A source generates a sample every half second for ten seconds. Before
you look at the results, estimate how many associations the peers need
and how many datagrams will reach the application. What else will UDP
have to carry?

:ned:`DtlsApp` combines a source, a sink and a socket adapter. The
adapter passes source samples to :ned:`Dtls`, which uses INET's UDP
stack. Configure the sample size and timing at the source, then select
the transport profile at the engine. This separation lets an experiment
hold the offered load fixed while changing the handshake or record cost.

.. code-block:: ini

   *.client.app[0].io.destAddress = "server"
   *.client.app[0].io.destPort = 4433
   *.server.app[0].server = true
   *.server.app[0].dtls.localPort = 4433
   *.client.app[0].source.initialProductionOffset = 100ms
   *.client.app[0].source.productionInterval = 500ms
   *.client.app[0].source.packetLength = 128B

Measure setup and delivery separately
-------------------------------------

From the repository root with MIoT active, run the two-host example.

.. code-block:: bash

   cd examples/dtls
   miot --release -u Cmdenv -c Basic -r 0

The source starts at 0.1 s and produces one 128-byte sample every
0.5 s. In ten seconds this makes 20 samples, the last at 9.6 s. At
``server.app[0].dtls``, expect one ``associationEstablished:count``
and 20 ``packetReceived:count``. The client establishment time measures
setup separately from delivery. UDP packet counts include handshake
traffic, while the application sink counts the samples passed up to it.

Why does each endpoint report one ``handshakeRetransmission:count``
even with the link error rate set to zero? In run 0 the client's
first ACK covers only part of the server's flight. The server
repeats its Finished message. When the client sees that repeat,
its own Finished still awaits acknowledgement, so it sends it
again. A retry tells you what the sender still needed to confirm.
It cannot establish that the link dropped a packet. In particular,
counting retries as lost datagrams would overstate loss in this run.
Inspect the exchange or link statistics before assigning a cause.

Which bytes cross the link?
---------------------------

Handshake profiles affect both the number and size of messages. In
the model, identity labels stand in for credential checks, and configured
certificate and signature lengths change the traffic. The model omits
key derivation, real signatures and certificate-chain validation, so
these experiments quantify modeled costs without proving security.

By default INET's ``EncryptedChunk`` keeps logical content alongside
the modeled expansion. This representation requires declared UDP
checksums and Ethernet frame checks. Some links need actual bytes,
including the :doc:`native radio <ch-6lowpan>`. Set
``serializeRecords = true`` at both peers for those links. The resulting
simulation bytes contain visible content and a model-specific tag and
cannot serve as ciphertext for a real peer.

Choose a handshake
------------------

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

In ``ProcessingCost`` the source offers one packet per millisecond,
or 1,000 samples/s. Output protection takes 2 ms per packet, so that
processor can handle at most 500 samples/s. The server receives **4,949
samples** in ten seconds, but the offered load exceeds the service rate
and packets remain queued when the run ends. A large delivery count
alone would conceal the growing backlog.

``ProcessingCost`` changes both load and service time relative to
``Basic``. Hold the workload fixed to isolate the effect on delay. The
model accepts separate input and output costs. A hardware comparison
needs measurements from the target device.

Reconnect or change address?
----------------------------

In ``Reconnect`` the client closes at 2 s and opens again at 2.5 s.
The endpoints keep a **ticket**, a reference to saved session state.
With :par:`resumptionEnabled`, a compatible live ticket can shorten
the second handshake. Expect two establishment events because resumption
creates another association. An expired ticket or missing entry leads
to a full handshake. :par:`ticketLifetime`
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
---------------------------------

Run ``PathMtu`` for the :doc:`routed experiment </showcases/dtls/doc/index>`. The router
limits its outgoing interface toward the server. The reverse route can
have a different limit, so a successful client-to-server sample does
not establish the largest answer the server can send back.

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

In the :doc:`path experiment </showcases/dtls/doc/index>` the client
confirms a **770-byte** limit, matching the :doc:`calculation <ch-dtls>` with
an eight-byte CID. Each direction has its own limit. An endpoint can offer
an empty receive ID with ``receiveConnectionId = false``.

With :par:`pathMtuDiscoveryEnabled`, heartbeat probes start at a
configured base of 512 UDP bytes and search upward in 128-byte steps.
This small base is a simulation choice. The sender allows three attempts
per size with increasing waits from :par:`pathMtuProbeTimeout`.
Successful migration resets confirmation to the base. A smaller budget
can cause a queued datagram to be refused. DTLS leaves application
segmentation to the sender.

For callback ownership, path changes and version-specific limits, see
:doc:`/developers-guide/ch-dtls`.
