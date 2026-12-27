Will a reconnect reuse the session?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Session resumption attempts to reuse a previous session on a new
association. If every reconnect starts a full handshake, check which
overload you call. The three-argument :cpp:`IDtls::open(peer, port, callback)`
still requests a full handshake. Enable :par:`resumptionEnabled` and call
``open(peer, port, callback, true)`` to try a ticket. The engine can
fall back to the configured full handshake if a ticket is missing,
expired or declined. Query ``isResumed(handle)`` after establishment.
:ned:`DtlsSocketIo` exposes the preference as :par:`resumeSession`.

Implement the four-argument overload and the const query in custom
engines. :cpp:`DtlsSocket` forwards both. Resumption alone needs no
extra callback. In :cpp:`TlsHandshakeParameters::Selection`, choose
``authenticationMode`` for a certificate, external pre-shared key
(PSK) or ticket PSK. Replace reads of ``usePsk`` with ``usesPsk()``.
