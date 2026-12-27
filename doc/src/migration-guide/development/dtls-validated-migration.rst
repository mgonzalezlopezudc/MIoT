Wait for the new path to be confirmed
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A local address or port change is only a proposed path until the engine
has validated it with the peer. Enable :par:`migrationEnabled`, :par:`connectionIdEnabled` and
:par:`heartbeatEnabled`. A deliberate local move in 1.3 needs heartbeat
permission and nonempty IDs in both directions. Obtain a suitable
peer spare before moving. With migration disabled existing opens
and sends keep their behavior.

* For a wildcard-bound socket use ``migrateLocal(handle, address,
  interfaceId)`` with an address owned by the node. In :cpp:`DtlsSocket`
  the default interface ID −1 selects the owning interface.
* Use ``rebindLocalPort(handle, port)`` for a socket with one established
  association, no listener and no half-open peers. Choose a free port.
  An occupied port is a UDP configuration error.

Implement both operations and :cpp:`pathChanged(handle, const DtlsPath&)`.
A true return means the engine accepted the request to validate
the path. Record the move only when the callback confirms it.
Copy the borrowed local and peer addresses, ports
and interface ID if you need them later. Failure after socket replacement
invalidates the handle through :cpp:`error()`.
