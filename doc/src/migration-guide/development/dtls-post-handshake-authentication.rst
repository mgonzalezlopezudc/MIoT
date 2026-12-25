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

Inspect the returned identity and resumption state. A ticket preserves
the identity snapshot at issuance. A later successful authentication
on the current association leaves older tickets unchanged.
