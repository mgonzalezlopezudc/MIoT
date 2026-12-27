Resize the next datagram
~~~~~~~~~~~~~~~~~~~~~~~~

A path MTU limits the size a datagram can take along a path. If that
limit shrinks, the change affects packets already in the queue as well
as new packets. Handle
:cpp:`sendError()` for a sample that no longer fits. For the next
sample, use :cpp:`getMaximumDatagramSize()` and implement
:cpp:`maximumDatagramSizeChanged(AssociationId, size_t)` to track
changes. The limit counts application bytes. Zero means you can't
send at present.

The UDP budget stays fixed unless :par:`pathMtuDiscoveryEnabled` is
set. Discovery needs negotiated heartbeat permission. It starts with
a provisional 512-byte UDP budget and probes for larger sizes. This
simulation base falls below the IPv4 recommendation and IPv6 minimum
in RFC 8899. Failure at the base suspends application output. Small
control messages can still pass. Compare both directions in the
:doc:`routed example </showcases/dtls/doc/index>`.
