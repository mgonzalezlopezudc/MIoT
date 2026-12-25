Who decides when to send the reply?
===================================

A device sends two bytes and expects two bytes back. Can the coordinator
send its reply as soon as it has the data? In one network it waits
for a poll. In the other it waits for an allocated time slot.

How the nodes interact
----------------------

A coordinator sends periodic beacons on channel 20. A device one metre
away joins its personal area network, exchanges data once and leaves.
Both runs use the same beacon schedule and a four-second observation
window.

In ``Poll`` the coordinator holds the reply. The device schedules a
poll 5 ms after its outgoing data confirmation. In ``ReservedSlots``
the device first requests a guaranteed time slot (GTS) allocation for
transmission and another for reception. Each allocation covers two
slots. The coordinator can now send in the reserved interval.

.. figure:: slots.svg
   :alt: With polling the coordinator stores the reply until a request arrives. With two allocations the device and coordinator each transmit in their reserved interval.
   :width: 100%

   The two ways of collecting the same reply. Only the data exchange
   and the poll are shown. The time axis is schematic.

Results
-------

.. list-table:: One cycle per configuration, run 0 with typed radio frames
   :header-rows: 1

   * - Configuration
     - Coordinator allocations
     - Coordinator GTS activities
     - Replies at device
     - Cycles at device
   * - Poll
     - 0
     - 0
     - 1
     - 1
   * - ReservedSlots
     - 2
     - 2
     - 1
     - 1

At ``coordinator.nic.mac``, ``gtsAllocations:count`` counts grants.
``gtsActivities:count`` counts qualifying events in those allocations.
The coordinator sees the device's DATA in one direction and the
acknowledgement of its own DATA in the other. The device counts
the reply at ``device.app`` and completes the cycle when it leaves.

Run 1 carries serialized frames and gives the same four counts in
each case. These counts establish that both policies deliver the
reply. To compare energy use, record how long the radio spends in
each state and supply a power model.

Run the experiment
------------------

Start at the MIoT root with the environment active.

.. code-block:: bash

   cd showcases/ieee802154
   out=$(mktemp -d)
   for c in Poll ReservedSlots; do
       for r in 0 1; do
           miot --release -u Cmdenv -c "$c" -r "$r" --result-dir="$out"
       done
   done
   opp_scavetool query -l -T s \
       -f 'name =~ "gtsAllocations:count" OR name =~ "gtsActivities:count"
           OR name =~ "receivedMsdus" OR name =~ "completedCycles"' \
       "$out"/*.sca

The :download:`showcase configuration <../omnetpp.ini>` sets one cycle
for both variants of the :download:`managed PAN example
</examples/wireless/ieee802154managed/omnetpp.ini>`. See
:doc:`/users-guide/ch-ieee802154` for the scan and association.
