Following a CoAP request
========================

.. figure:: figures/dev-coap.svg
   :width: 100%
   :alt: The empty ACK clears the exchange keyed by peer and message ID. A pending request remains until the token matches a response.

The :doc:`delayed server </showcases/coap/doc/index>` acknowledges the
first GET after about 2 ms. Why does the client wait another 500 ms
before it records a completion? Two objects are waiting for different
events.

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

When troubleshooting a timeout, first identify which lookup still
has an entry. A lost ACK can cause a message retry. An acknowledged
GET can still expire while waiting for the answer. Follow
:cpp:`processConfirmableRetransmissions()` and :cpp:`expirePendingRequests()`
separately.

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
deliver a single update. See :doc:`/users-guide/ch-coap` for the
corresponding application counts.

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
``tests/protocol/coapdtls/CoapDtlsLifecycle.test``.
