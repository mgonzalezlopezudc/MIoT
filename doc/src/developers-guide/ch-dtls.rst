DTLS associations and callbacks
===============================

.. figure:: figures/landscapes/dev-dtls.webp
   :figclass: chapter-scene
   :alt: A technician at a coastal radio station sets aside one sample from an offshore buoy.
   :align: center
   :width: 100%

   **On the shore.** One sample no longer fits on the path from the
   buoy. Can the next one use the same association?

Datagram Transport Layer Security (DTLS) provides a secure association
over datagrams. MIoT models its exchanges and costs. It does not encrypt
the application data. Your application has called :cpp:`open()` and submitted its first
sample. The handshake is still in progress. By the time the engine
can send the sample, the path may have changed and the packet may
be too large. Who owns it now?

.. figure:: figures/openings/admit.svg
   :alt: The DTLS engine owns a 775-byte sample. A drop in the application limit from 778 to 770 bytes causes a packet error.
   :align: center
   :width: 100%

   A change in the application limit can reject a queued packet while its
   association remains usable.

Save the packet ID before you send. The engine takes ownership even
if it refuses the packet, and the error callback can run before
your call returns. See :doc:`/users-guide/ch-dtls`
for handshake flights and record sizes.

Which lifetime does the handle describe?
----------------------------------------

The **association handle** identifies a conversation inside the
engine. It can stay valid across a change of UDP port. A **packet ID**
identifies one submission within that conversation. Rejecting that
packet need not invalidate the handle. Start with the
:download:`IDtls contract </src/miot/transportlayer/contract/dtls/IDtls.h>`.

.. figure:: figures/dev-dtls.svg
   :align: center
   :width: 100%
   :alt: The application hands a packet to DtlsSocket. The engine can queue it or report a send error. A successful output goes to UDP.

   Ownership passes to the engine at :cpp:`send()` or
   :cpp:`sendEarly()`, even when it refuses the packet. Save the
   packet ID before the call if you need to correlate an error.

Connect a socket
----------------

:ned:`DtlsApp` combines a source, sink, :ned:`DtlsSocketIo` and a
replaceable :ned:`IDtls` engine in a host application slot. The adapter
uses the current client handle for ordinary source packets. A server
that needs to send to several clients can keep its own handle table.

A :cpp:`DtlsSocket` holds non-owning pointers. In a class implementing
:cpp:`IDtls::ICallback`, bind the engine and callback before opening
the conversation. Here ``engine`` is an ``IDtls *`` and ``socket``
is a member of the application.

.. code-block:: cpp

   socket.setEngine(engine);
   socket.setCallback(this);
   auto id = socket.open(peerAddress, peerPort);
   if (id == 0)
       throw cRuntimeError("DTLS association refused");

For example, if two samples use one handle and the first is too large,
the error identifies that sample. The second can still be sent on the
same association. A nonzero handle identifies an admitted association. Wait for
:cpp:`established()` to observe handshake completion. Ordinary sends
can wait in the meantime. A server calls :cpp:`listen()` and learns
the incoming handle from :cpp:`accepted()`.

In :cpp:`dataArrived()` take the packet and forward or delete it.
:cpp:`sendError()` identifies a refused packet by ID. The association
can remain usable. A terminal error can be followed by :cpp:`closed()`.
Keep callbacks valid through that sequence. Closing normally attempts
one close notification, subject to a deadline. A crash cancels pending
work without sending an alert.

Log the ID before the handoff so you can match the sample to an
error even if the callback runs inside the last line.

.. code-block:: cpp

   auto packetId = sample->getId();
   EV_INFO << "Sending sample " << packetId << " on " << id << endl;
   socket.send(id, sample);

Keep the callback object alive throughout the association. Use the
association handle as the map key and store the path in the value. After
a successful rebind, the port has changed but the handle still identifies
the conversation. A map keyed only by the old port would lose that link.

Check the processing queues
---------------------------

:cpp:`Dtls` owns separate input and output processors. Each operation
accepted by :cpp:`DtlsProcessingQueue::enqueue()` reserves at least one
byte against a limit shared by pending and active work. A zero-cost
operation can finish in :cpp:`pump()` **before the call returns**. With
a positive delay, it finishes through a timer. Either path can invoke a
callback that closes the association, so look up the handle again before
continuing work that depends on it.

:cpp:`DtlsAssociation` keeps the state for a handshake **flight**, a
group of messages sent before waiting for the peer. Retransmission
uses fresh record numbers while preserving the logical handshake.
Inspect ``packetSentToLower`` for traffic handed to UDP and
``packetSent`` for application output. See the
:doc:`processing example </users-guide/lab-dtls>` for a workload that
leaves work in the queue at the cutoff.

Handle changing limits
----------------------

After establishment query :cpp:`getMaximumDatagramSize()`. Update
the application limit in :cpp:`maximumDatagramSizeChanged()`. Zero
means output is currently unavailable. The engine checks queued
packets again at handoff. For example, a 775-byte packet that was
admissible at 778 bytes would fail after a drop to 770 bytes.

:cpp:`DtlsAssociation::handlePacketTooBig()` checks that feedback
quotes the current heartbeat probe. The path, record fields and
probe bytes must agree. The IPv4 router in the :doc:`MTU showcase
</showcases/dtls/doc/index>` supplies enough bytes to identify it.
An unrelated application packet or a quote missing the identifying
bytes cannot set the new limit. In IPv6 scenarios where no feedback
arrives, loss-based probing can settle below the physical limit.

The base must fit a probe for every allowed version and ID profile.
Negotiated ID lengths are checked again. The application record limit
before applying the path budget is 16,384 bytes without padding, or
16,383 for DTLS 1.2 with a CID.

Choose a version and an extension
---------------------------------

The default 1.3 profile uses AES-128-GCM/SHA-256 and X25519. The
model also offers AES-256-GCM/SHA-384, ChaCha20-Poly1305/SHA-256,
P-256 and modeled RSA-PSS signatures. Use ``cipherSuites``,
``keyExchangeGroups`` and ``signatureSchemes`` to set preferences.
The external PSK uses SHA-256. ``AlgorithmCost`` selects certificates
for the SHA-384 example. Algorithm-specific delays inherit the
directional defaults unless overridden.

Version 1.2 uses a fixed PSK or ECDHE-ECDSA profile with AES-128-GCM.
It retries whole flights and keeps the final response for 240 s,
independently of the 120 s default handshake timeout. With resumption
enabled, disabling ``dtls12SessionTicketsEnabled`` selects session IDs.
The record-use limit ends a legacy association. Only version 1.3
supports KeyUpdate, early data, deferred authentication and dynamic
CID updates here.

* To resume, pass the intent to :cpp:`open()` and check
  :cpp:`isResumed()`. For early delivery use
  :cpp:`DtlsOpenOptions::offerEarlyData`, :cpp:`sendEarly()`,
  :cpp:`earlyDataArrived()` and :cpp:`earlyDataStatus()`.
* To move an endpoint, :cpp:`migrateLocal()` selects an owned address
  and interface. :cpp:`rebindLocalPort()` replaces the client socket
  and requires a single association without a listener. Check
  :cpp:`pathChanged()` after heartbeat validation.
* To request a client certificate later, call
  :cpp:`requestClientAuthentication()` and inspect :cpp:`authenticationResult()`.
  :cpp:`getPeerAuthentication()` gives the current snapshot. A ticket
  keeps the snapshot from issuance.

Replay a sequence
-----------------

:cpp:`DtlsSocketIo` implements the scenario manager's :cpp:`IScriptable`
interface. The :download:`example scripts </examples/dtls/omnetpp.ini>`
use ``close-dtls`` and ``open-dtls`` to reconnect. With ``early="true"``,
``send-early-dtls`` submits a 32-byte sample. ``request-dtls-cid``,
``rebind-dtls`` and ``authenticate-dtls`` act on the current client
or most recently accepted server handle.

From the repository root, run the verifier with a fresh directory
to compare the adapter callbacks and engine statistics.

.. code-block:: bash

   out=$(mktemp -d)
   python3 examples/dtls/verify.py --mode release --output "$out/report"

The sixteen fixed-seed scenarios exercise selected outcomes. For a
change to queue admission, also check ``tests/module/DtlsProcessingQueue_1.test``.
If you maintain a custom engine, see :doc:`/migration-guide/dtls`
for the callbacks added with each feature.

CoAP uses a request and response. The next chapter follows a different
application pattern, in which an MQTT broker routes a publication to
subscribers that may not currently be connected.
