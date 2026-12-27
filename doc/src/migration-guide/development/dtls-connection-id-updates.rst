Obtain a spare connection ID
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A connection ID lets a peer identify an association independently of
the UDP address and port. Spare IDs give the engine alternatives for
a later change. Enable :par:`connectionIdEnabled`. The receive capacity
:par:`maxReceiveConnectionIds` accepts one to four IDs and defaults
to four. Add three operations to a custom engine. :cpp:`DtlsSocket`
forwards each call.

* ``requestConnectionIds(handle, count)`` asks the peer for IDs.
* ``provideConnectionIds(handle, count, immediate)`` offers local IDs.
* ``activateSpareConnectionId(handle)`` selects the oldest peer spare.

A successful return tells you the engine admitted the request.
Watch ``connectionIdsReceived`` to see when IDs become available
and ``connectionIdChanged`` to see which one the engine selects.
Even after ``connectionIdRequestTimeout`` the request stays busy
until the peer has acknowledged and fulfilled it. There is no
separate ID callback.
