Obtain a spare connection ID
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Enable :par:`connectionIdEnabled`. The receive capacity
:par:`maxReceiveConnectionIds` accepts one to four IDs and defaults
to four. Add three operations to a custom engine. :cpp:`DtlsSocket`
forwards each call.

* ``requestConnectionIds(handle, count)`` asks the peer for IDs.
* ``provideConnectionIds(handle, count, immediate)`` offers local IDs.
* ``activateSpareConnectionId(handle)`` selects the oldest peer spare.

The immediate return reports admission. Watch ``connectionIdsReceived``
for availability and ``connectionIdChanged`` for selection. Even after
``connectionIdRequestTimeout`` the request stays busy until the peer
has acknowledged and fulfilled it. There is no separate ID callback.
