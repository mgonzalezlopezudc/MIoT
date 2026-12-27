Join an IEEE 802.15.4 network
=============================

:doc:`IEEE 802.15.4 <ch-ieee802154>`  ·  :doc:`Lab setup </README>`

The device joins, exchanges one payload each way and leaves. Run two
cycles with typed frames, then two more with the same frames serialized
to bytes. Which application counters should depend on that choice?

In :download:`ManagedPan.ned </examples/wireless/ieee802154managed/ManagedPan.ned>`
each node combines an :ned:`Ieee802154ManagementApp` with an
:ned:`Ieee802154StandardInterface`. The application selects the PAN,
requests management operations and counts delivered payloads. The
interface performs the MAC and radio work. This small network has no IP
layer, so the resulting counters let us follow the exchange directly.
The scalar radio model represents signals for frame reception and timing.
It does not generate a sampled waveform.

Follow a device through two cycles
----------------------------------

From the MIoT root, run the two representations of the same exchange.

.. code-block:: bash

   cd examples/wireless/ieee802154managed
   miot --release -u Cmdenv -c General -r 0
   miot --release -u Cmdenv -c General -r 1

The nodes are one metre apart and use PAN 4660 on channel 20. Run 0
passes typed frames to the radio. Run 1 sets ``sendRawBytes``, so the
radio carries serialized bytes. The representation changes while the
application performs the same exchange.

The coordinator first starts the PAN. The device actively scans
channels 11 and 20, discovers the coordinator and asks to join. Once
the coordinator assigns a short address, the device sends two bytes.
The coordinator prepares an indirect reply and holds it for collection.
Five milliseconds after its data confirmation, the device polls for
that reply. This five-millisecond delay is a choice made by the example
application. Finally, the device leaves and records a completed cycle
when the MAC confirms disassociation. It then repeats the procedure.

Each cycle delivers one payload in each direction. Two successful
cycles therefore predict two received MSDUs at each application. In
each 300 ms run, ``device.app`` reports two ``completedCycles`` and
both applications report two ``receivedMsdus``. The beacons, poll
commands and link acknowledgements explain the radio activity between
those deliveries, but they do not add application payloads to the
received-MSDU count.

Run the same exchange on a schedule
-----------------------------------

The ``Beacon`` configuration changes how the device finds the PAN
and when it can access the channel. The coordinator sends periodic
beacons with BO = 3 and SO = 1. The device listens passively,
synchronizes to a beacon and still polls for the reply. Its four-second
run accommodates the scheduled operation. ``Gts`` builds on this setup
and uses reservations for the exchange. It requests one cycle.

.. code-block:: ini

   [Config Beacon]
   sim-time-limit = 4s
   **.nic.enableSuperframe = true
   **.app.beaconOperation = true

   [Config Gts]
   extends = Beacon
   **.app.gtsOperation = true
   **.app.cycles = 1

The two configurations request different cycle counts, so their total
activity counts alone cannot compare the policies fairly. The
:doc:`slot experiment </showcases/ieee802154/doc/index>` uses the same
number of cycles. Its allocation and activity counters show how the
exchange used the schedule, while application delivery shows whether
the requested payloads arrived.

Choose a frame format
---------------------

:download:`omnetpp.ini </examples/wireless/ieee802154managed/omnetpp.ini>`
also offers three configurations with :par:`enableEnhancedFrames`.

* ``Enhanced`` sends version 2 DATA without requesting an acknowledgement.
* ``EnhancedDiscovery`` uses an enhanced beacon request in the scan.
* ``EnhancedGts`` switches to enhanced periodic beacons after association.
  The reserved exchange still uses legacy DATA.

For the callbacks that implement each step, see
:doc:`/developers-guide/ch-ieee802154`.
