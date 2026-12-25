Can the application act on an early sample?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Decide which operations the server can accept before peer
authentication finishes. :cpp:`earlyDataArrived(id, packet)` transfers
ownership to the callback. Discard the packet unless the application
explicitly allows the operation. :ned:`DtlsSocketIo` discards it by
default. Set :par:`acceptEarlyData` to permit delivery.

Implement :cpp:`open()` with :cpp:`DtlsOpenOptions` and :cpp:`sendEarly()`
in the engine. Enable :par:`resumptionEnabled` and :par:`earlyDataEnabled`.
With a ticket advertising a nonzero allowance, open with
``DtlsOpenOptions{true, true}`` and call :cpp:`sendEarly()` before the
client hands off Finished. The engine takes the packet even on refusal.

Add :cpp:`earlyDataStatus(id, accepted)` to the client callback.
It reports admission of early data as a whole. It cannot confirm
delivery of a specific datagram. The application decides whether to
retry after rejection. Ordinary :cpp:`send()` and :cpp:`dataArrived()`
continue to handle ordinary traffic.
