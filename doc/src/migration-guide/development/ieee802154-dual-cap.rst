Which coordinator owns the window?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A contention access period (CAP) is the interval in a superframe when
devices contend for the channel. A coordinator that follows a parent's
beacons and sends its own has two such periods to track. Preserve
``Ieee802154AccessWindow::origin`` when storing or returning a window.
The linked coordinator needs to distinguish the incoming parent CAP
from its own outgoing CAP. The default ``UNKNOWN`` leaves that choice
ambiguous.

Implement ``getForecastUncertainty(elapsed, maxPropagationDelay)``
on :cpp:`IIeee802154SuperframeProvider`. Return zero for simulation
time. For an external clock, bound the physical uncertainty from the
fixed rate and anchor quantization. The MAC uses the bound to compare
a predicted parent beacon with its own outgoing beacon.
