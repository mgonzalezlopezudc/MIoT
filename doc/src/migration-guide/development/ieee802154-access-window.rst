When may a successful sender transmit?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In :cpp:`IIeee802154AccessProvider` implement :cpp:`updateWindow()`.
Read the optional copied CAP window and exchange duration from the
request. The unslotted provider refuses a windowed request.

In :cpp:`IIeee802154AccessClient::handleAccessConfirm()` accept the
optional physical start time. An absent value means transmit immediately.
A supplied value is an absolute simulation time, now or in the future.
Adding it as a delay would move the transmission out of its window.
