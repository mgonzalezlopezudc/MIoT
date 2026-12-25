Defer a channel check that could not start
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

When the radio is busy or interframe spacing has yet to finish, the
MAC can return an unperformed clear channel assessment (CCA) through
:cpp:`deferCca()`. Implement the operation on the access provider.
For slotted access preserve the number of backoffs (NB), backoff
exponent (BE) and contention window (CW) until the next eligible grid
boundary. The MAC never asks the unslotted provider to defer this way.

Implement access window and search methods on the superframe client
and provider. Publish windows for actual beacons. Retire expired
windows before authorizing more traffic. Copy the physical CAP bounds,
readiness, beacon order and optional battery life extension and local
beacon preparation bounds. Keep the local clock grid separate from
the physical CCA, turnaround and final interframe durations.

The fixed-rate clock constraints above apply for the whole installed
schedule. The supplied oscillator supports both the future event set
and internal event backends.
