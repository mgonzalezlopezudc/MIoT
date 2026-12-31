Will the reply arrive in time?
==============================

:doc:`SCHC <lab-schc>` · :doc:`Thread <lab-thread>` · :doc:`Energy <lab-energy>`

A sensor uploads a reading and the server immediately echoes it. The
sensor hears the acknowledgment for its upload. Has the server missed
its chance to return the reading?

Start with the clocks at the two ends of the link. The server can hold
the echo for a limited time. The sensor controls when the next receive
window opens, and the radio limits how soon it can make that happen.
Comparing those times explains why lengthening a queue lifetime alone
can leave the reading stranded.

Run the paired experiments
--------------------------

From the MIoT root with a release build, run the two checks below.
Each prints its output directory under ``out/``. Times in this lab are
simulated seconds from the beginning of each run, rounded for display.

.. code-block:: bash

   source setenv
   python3 tests/check-schc-ipv6.py --mode release
   python3 tests/check-thread-continuity.py --mode release

One receive opportunity for two messages
-----------------------------------------

In the first check, an IPv6 packet carries 1232 reading bytes and
48 header bytes. SCHC compresses it and splits it across 27 LoRaWAN
uplinks. The network server reserves the receive opportunity after
the last uplink for the acknowledgment that completes the transfer.
The first fragment of the echo enters the server queue at 7036.169 s,
just after that reservation.

Open the log for ``expired``. The device hears the acknowledgment at
7038.289 s and requests an empty uplink to open another pair of Class A
receive windows. At DR0 with a 1% band duty limit, its MAC has to wait
until 7182.927 s. How long must the first fragment survive?

.. list-table::
   :header-rows: 1
   :widths: 23 19 18 40

   * - Run
     - Extra poll
     - Queue lifetime
     - What happens to the echo
   * - ``no-poll``
     - No
     - 600 s
     - The queue entry expires at 7636.169 s.
   * - ``expired``
     - Yes
     - 30 s
     - The queue entry expires at 7066.169 s.
   * - ``reply``
     - Yes
     - 600 s
     - The device receives the first fragment at 7187.875 s.

The queue has already held the fragment for about **146.76 s** when
the poll starts. The server still has to receive the poll and reserve
a downlink. The 600 s lifetime gives it room in this experiment. Once
the transfer starts, acknowledgments of individual fragments provide
further opportunities. The application verifies the complete echo at
9959.065 s. The gateway learns of completion at 10071.797 s. Which time
would you use to decide whether the application met its deadline?

The :download:`large-packet notes </examples/schc/README.md>` explain
how to repeat the exchange with a missing fragment, two devices or a
reading at the reassembly limit.

When the network recovers too late
-----------------------------------

Now follow the Thread light in the second check. Its IPv6 address
stays the same when the child changes parents. The controller can
therefore know the right address and still use an obsolete route.
Look for the controller's last attempt and the light's command count.

* In ``interrupted``, the link changes at 12 s. The first Toggle and both
  retries fail. The controller gives up at 19.163 s and the light rejoins
  at 21.744 s. Recovery comes about **2.58 s too late**. With the cut
  moved beyond the run, the same retry budget suffices.
* In ``stale``, the light has already rejoined when the controller tries
  its old route. A no-route error invalidates the cached locator. The
  next attempt reaches the light through its new parent and the final
  Read reports the light on at version 1.
* In ``reply-lost``, the light executes Toggle before moving but suppresses
  its reply. The controller retries after the move. Executing Toggle
  twice would switch the light off again. Instead the light returns
  the saved reply, and the command count and final Read agree that
  it changed state once.

The :download:`continuity notes </examples/matter/continuity.md>`
pair these cases with controls and a service lease that expires before
the controller can send its first command. These runs use one
controller and one light with a preconfigured session.

What does an empty poll cost?
-----------------------------

A poll can consume energy even when the parent has nothing to send.
To measure that cost for a sleepy Thread child, integrate its radio
power between two consecutive polls, subtract the energy it would have
used asleep for the same interval and divide by the 3 V supply voltage.
This gives charge above sleep. Averaging 60 one-second intervals in
each of ten runs gives **13.95 µC per empty poll**, with a sample
standard deviation of 0.57 µC across the ten run means.

`Nordic's nRF52840 DK study <https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/analyzing-power-consumption-in-thread-sleepy-end-devices>`__
reported 17.63 µC. The 3.68 µC difference is about 21% of the hardware
value. The simulation follows the radio states. The hardware meter
also sees the board and firmware activity. To assign that difference
to particular phases, we would need current samples aligned with the
packets. The :download:`poll study </examples/energy/calibration/thread-poll.md>`
includes the commands and integration code.

Thread polls a parent on a different radio from the LoRaWAN device
in the first experiment. Use this method to measure each device in its
own configuration. Transferring the charge per poll between them would
hide exactly the timing and current differences we want to measure.
