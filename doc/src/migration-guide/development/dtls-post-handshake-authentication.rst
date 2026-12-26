When was the peer identity established?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

For post-handshake authentication, enable :par:`postHandshakeAuthEnabled`
on both peers. A certificate or selected ticket permits the request.
A full external-PSK handshake refuses it.

Implement :cpp:`requestClientAuthentication()` and
:cpp:`getPeerAuthentication()` on the engine. Only the requesting
server gets :cpp:`authenticationResult()` and only for an admitted
request. Failure accompanies closure or invalidation. Keep the
callback alive through :cpp:`error()` and :cpp:`closed()`.

Check the returned identity and resumption state together. If the
server authenticates the client after issuing a ticket, that ticket
still carries the identity the server knew when it issued it.
