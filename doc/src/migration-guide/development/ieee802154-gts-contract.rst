Request and release reserved time
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A guaranteed time slot (GTS) reserves time in the superframe for a
device, avoiding ordinary contention during that allocation. Add
:cpp:`submitGts()` to the management provider and
:cpp:`handleGtsConfirm()` and :cpp:`handleGtsIndication()` to the client.
A device requests a guaranteed time slot (GTS) while tracking its
associated PAN coordinator. Without the binding the request returns
``UNSUPPORTED_OPERATION``. Follow the matching received beacon
descriptor for confirmation, or handle failure or retirement.

Set ``gtsTx`` to send direct DATA in a reservation. The default
false keeps contention access. If the send fails, distinguish a
missing grant (``INVALID_GTS``) from an exchange that won't fit
even in the entire reservation (``FRAME_TOO_LONG``).

To release a grant, disable allocation on the request. A coordinator
also supplies the target short address in ``coordinatorDevice``.
Handle automatic removal through the GTS indication and request a new
grant when needed. The coordinator counts received DATA for device
transmission and the matching ACK for device reception. Actual
unacknowledged downlink traffic suspends monitoring until acknowledged
downlink resumes.

The MAC derives the physical boundary of the contention-free period
(CFP) from the received or transmitted beacon epoch and the selected
clock. Implement :cpp:`scheduleCfpBoundary()` and :cpp:`cancelCfpBoundary()`
at the provider and :cpp:`handleCfpBoundary()` at the client. Schedule
the supplied future physical time.
