Defer a channel check that could not start
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Slotted access checks the channel on a timing grid. An inability to start
a check is different from observing a busy channel: the access provider
must resume the unperformed check. A busy radio or an unfinished
interframe interval can prevent the MAC
from starting a clear channel assessment (CCA). In that case the MAC
can hand the unperformed check back to the access provider through
:cpp:`deferCca()`. Implement this operation on the provider.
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
