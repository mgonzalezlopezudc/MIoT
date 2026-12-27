When may a successful sender transmit?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A successful access decision can reserve a future physical start time.
The client must respect that time to keep transmission inside the
contention access period (CAP). In :cpp:`IIeee802154AccessProvider` implement :cpp:`updateWindow()`.
Read the optional copied CAP window and exchange duration from the
request. The unslotted provider refuses a windowed request.

In :cpp:`IIeee802154AccessClient::handleAccessConfirm()`, transmit
immediately if the optional physical start time is absent. Otherwise
use the supplied **absolute simulation time**, which can be now or
later. Adding it as a delay would move transmission out of its window.
