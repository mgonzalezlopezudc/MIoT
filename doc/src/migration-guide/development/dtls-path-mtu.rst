Resize the next datagram
~~~~~~~~~~~~~~~~~~~~~~~~

Implement :cpp:`maximumDatagramSizeChanged(AssociationId, size_t)`.
The value counts application bytes. Zero means sending is unavailable.
Use :cpp:`getMaximumDatagramSize()` for the current value and handle
:cpp:`sendError()` for a queued sample that no longer fits.

The UDP budget stays fixed unless :par:`pathMtuDiscoveryEnabled` is
set. Discovery needs negotiated heartbeat permission. It starts with
a provisional 512-byte UDP budget and probes for larger sizes. This
simulation base falls below the IPv4 recommendation and IPv6 minimum
in RFC 8899. Failure at the base suspends application output. Small
control messages can still pass. Compare both directions in the
:doc:`routed example </showcases/dtls/doc/index>`.
