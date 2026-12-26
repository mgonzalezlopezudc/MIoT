Who decides when to send the reply?
===================================

The device sends two bytes and gets one reply. Run the experiment
again with reserved time slots and the application reports exactly
the same result. How can you tell whether either radio used its slot?

The coordinator sends a periodic **beacon** that tells devices
when to listen and which times it has reserved. In one run the
device asks for the reply with a **poll**. In the other it listens
at the reserved time. Check the medium access control (MAC) counters
to see which opportunities the radios used.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: One device and one coordinator exchange two-byte payloads one metre apart on channel 20.

   The drawing shows the application payloads. The scan, association,
   beacons and link acknowledgements also occupy the channel.

The device joins personal area network (PAN) 4660, exchanges data
once and leaves. The coordinator sends periodic beacons on channel 20.
Both runs use the same four-second observation window.

* In ``Poll`` the coordinator holds the reply for indirect delivery.
  The device schedules a Data Request command 5 ms after the MAC
  confirms its outgoing data. That interval comes from the example
  application.
* In ``ReservedSlots`` the device requests one guaranteed time slot
  (GTS) allocation for transmission and another for reception. Each
  covers two slots. The coordinator advertises the grants in its
  beacons before the exchange can use them.

.. figure:: slots.svg
   :alt: With polling the coordinator stores the reply until a request arrives. With two allocations the device and coordinator each transmit in their reserved interval.
   :align: center
   :width: 100%

   The two ways of collecting the same reply. Only the data exchange
   and the poll are shown. The time axis is schematic.

Results
-------

Did the device use both reservations?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Read the allocation count first. A grant tells us the coordinator
made time available. The activity count gives separate evidence of
traffic in those reservations. Neither number counts the application
replies. For that measurement look at ``receivedMsdus`` on the device.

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

Compare the 5 ms polling delay with the 3.84 ms duration of a
two-slot grant in the :doc:`superframe calculation </users-guide/ch-ieee802154>`.
The device waits 5 ms before requesting the reply. The 3.84 ms
tells you how long the slot pair lasts. You still need to measure
the wait for those slots. To compare response times, time the same
interval from outgoing request to incoming reply in both runs.
