Which coordinator owns the window?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A coordinator can follow a parent beacon and transmit its own.
Preserve ``Ieee802154AccessWindow::origin`` when storing or returning
a window. A linked coordinator requires the matching incoming parent
or outgoing coordinator CAP. The default ``UNKNOWN`` cannot select
one for it.

Implement ``getForecastUncertainty(elapsed, maxPropagationDelay)``
on :cpp:`IIeee802154SuperframeProvider`. Return zero for simulation
time. For an external clock, bound the physical uncertainty from the
fixed rate and anchor quantization. The MAC uses the bound to compare
a predicted parent beacon with its own outgoing beacon.
