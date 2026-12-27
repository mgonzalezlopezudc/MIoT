Following a CoAP request
========================

.. figure:: figures/landscapes/dev-coap.webp
   :figclass: chapter-scene
   :alt: At an orchard field station, one of two lamps on the receiver lights up.
   :align: center
   :width: 100%

   **At the field station.** One lamp signals a receipt. The other
   waits for the reading. What must the client remember between the
   two?

CoAP (Constrained Application Protocol) lets a client operate on resources
with compact messages, often over UDP. A request may be acknowledged
before the resource has produced an answer. In the :doc:`delayed exchange </showcases/coap/doc/index>`
the client gets its first packet back after about 2 ms. If you
record a completion here, the measurement loses the next 500 ms.
Which entry can the client remove safely?

.. figure:: figures/openings/pending.svg
   :alt: A GET with message ID 41 and token A7 receives an empty ACK for message 41, followed by a response with token A7.
   :align: center
   :width: 100%

   The ACK ends message retries. The response completes the request.

Remove the retry entry for message 41. Keep the start time for
the GET until the answer with token A7 arrives or the request
ends in failure. These example identifiers let you follow the two
lookups independently. See the :doc:`user guide </users-guide/ch-coap>`
for the wire format.

Why keep two tables?
--------------------

A confirmable **exchange** waits for an acknowledgement of one message.
A **request** waits for an answer to an operation. Their lifetimes
coincide when the server puts a successful answer in the ACK. They
separate as soon as the server sends an empty ACK.

.. figure:: figures/dev-coap.svg
   :align: center
   :width: 100%
   :alt: The empty ACK clears the exchange keyed by peer and message ID. A pending request remains until the token matches a response.

   Break in :cpp:`handleEmptyAck()` at the middle marker. A retry of
   this GET is no longer necessary. Its start time is still needed.

For the illustrative numbers above, inspect the following state on
the client. The peer is the server in all three rows.

.. list-table:: State after each event in an ordinary separate response
   :header-rows: 1

   * - Last event
     - ``activeExchanges``
     - ``pendingRequests``
   * - GET sent
     - Peer and ID 41
     - Token A7
   * - Empty ACK for 41
     - Entry removed
     - Token A7
   * - Answer with A7 accepted
     - No GET exchange
     - Request removed

Receiving the empty ACK twice cannot complete the GET. Neither ACK
contains the answer. The pending request still needs a matching response
or a terminal failure.

The application also assigns a local request ID. Consider two reads of
the same URI submitted before either completes. A timer keyed by URI
would overwrite the first start time with the second. Separate IDs let
each completion retrieve its own start time.

Follow the two lookups
----------------------

Start in ``applications/coap/``. :cpp:`CoapClient::submitConfiguredRequest()`
reads the configured operation. The client keeps a start time for
the logical request. :cpp:`CoapEndpointBase` handles the exchange
of individual messages.

1. :cpp:`pumpOutboundQueue()` sends a confirmable message and tracks
   the exchange in ``activeExchanges`` by peer and message ID.
   The request in ``pendingRequests`` has a token. The peer must also
   match when the response arrives.
2. On the server, :cpp:`CoapServer::handleInboundRequest()` selects the
   resource. With a positive delay, :cpp:`sendResponsePacket()` sends
   an empty ACK for the confirmable GET and arranges a separate response.
   The duplicate cache can answer a repeat of the original request.
3. On the client, :cpp:`handleEmptyAck()` removes the active exchange,
   releases a place in the peer's confirmable message window and
   pumps the queue. The request remains pending.
4. :cpp:`processInboundCoapPacket()` matches the later response using
   the token and peer. :cpp:`CoapClient::onRequestCompleted()` uses
   ``activeRequestStarts`` to compute elapsed time.

When troubleshooting a timeout, inspect the two lookups independently.
A lost ACK can leave an exchange active and cause a message retry. Once
the ACK has arrived, a GET can still expire while waiting for its answer.
Follow :cpp:`processConfirmableRetransmissions()` for the first case and
:cpp:`expirePendingRequests()` for the second.

To see where the timers stop, set breakpoints in
:cpp:`CoapEndpointBase::handleEmptyAck()` and
:cpp:`CoapClient::onRequestCompleted()`. Compare ``Immediate`` with
``Delayed``. The first uses the piggybacked response path. In the
second, check the responding peer in addition to the token. A packet
from another endpoint with the same token must leave the request
pending.

Count an operation that needs several packets
---------------------------------------------

For ``Block2Download``, follow :cpp:`sendNextTransferStep()` from
one block to the next. :cpp:`completeLogicalTransfer()` hands the
completed representation back to the logical request. Counting each
wire response would turn one read into four.

For ``Observe``, inspect :cpp:`acceptObserveUpdate()` and the
relation in ``observationsByPeerToken``. The client can serve more
than one local consumer of a resource. A local cache hit can complete
a request without producing a network latency sample. In
``ObserveBlockwise`` the client may need follow-up GETs before it can
deliver a single update. See :doc:`/users-guide/lab-coap` for the
corresponding application counts.

.. admonition:: Changing the latency statistic

   Trace ``activeRequestStarts`` from submission to the terminal
   callback. A retry reuses the start time. A failure or an abort
   also releases it. Count failures separately.
   If the slowest requests fail, the average completion time can
   fall even when no request gets faster. For a cached observation,
   check whether the client sent a request over the network before
   looking for a latency sample.

Trace the DTLS binding
----------------------

:cpp:`resolveDtlsPeerSession()` finds or opens a session for a unicast
address and port. The association ID becomes part of the CoAP peer.
A validated path change keeps that identity. The endpoint maps DTLS
packet IDs to outbound work so that :cpp:`sendError()` can fail the
right operation.

In :ned:`CoapDtlsClient`, ``coap`` is declared before ``dtls`` so that
stop and crash reach the client before the engine tears down the
association. The binding discards incoming early data and leaves
changing datagram limits and deferred authentication policy to other
applications. See :doc:`ch-dtls` when adding a callback.

To check the lifetime of an outstanding exchange, start with
``tests/protocol/coap/CoapLifecycle.test`` and
``tests/protocol/coapdtls/CoapDtlsLifecycle.test``. The next chapter
examines the DTLS engine behind this binding and explains why an
association and an individual send have different lifetimes.
