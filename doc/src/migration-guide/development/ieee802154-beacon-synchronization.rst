Did a beacon actually arrive?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A beacon announces timing information for a PAN. A device tracking
beacons needs an actual reception to anchor that timing. A successful
SYNC confirmation tells you that the local tracker is running. Wait for a beacon to arrive before using its schedule.

Add :cpp:`submitSync()` to the management provider and
:cpp:`handleSyncConfirm()` to the client. Once tracking starts, the
request ID can no longer cancel it. Use reset or a replacement SYNC.

Implement synchronization wake and deadline operations at both ends
of the superframe service. Process packet delivery before a deadline
at the same instant. Round uncertainty, turnaround and maximum physical
frame allowances outward to whole symbols. Retain the physical deadline
so a reception completing exactly at that time qualifies.

For an external clock, choose a nominal quantum that divides the
16 µs PHY symbol and align the initial offset to that quantum. Set
``OscillatorBasedClock.clockGranularity = 0`` and keep the rate fixed
within ±40 ppm. Clock steps and oscillator changes during tracking
fall outside this profile. With simulation time, choose a resolution
that represents each symbol exactly.
