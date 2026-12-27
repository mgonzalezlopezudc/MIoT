Who decides when to send the reply?
===================================

A sleeping sensor needs an opportunity to collect a coordinator's
reply. It can wake and ask for the reply, or the two radios can meet
in reserved time. Each method can deliver the same two bytes while
using the channel differently. What evidence would distinguish them?

The coordinator sends a periodic **beacon** describing its timing and
reservations. A **poll** is a request to collect stored data. A
**guaranteed time slot** (GTS) is an allocation in the schedule. The
medium access control (MAC) counters record grants and activity,
while the application counts delivered payloads.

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
Both runs use a four-second observation window. The common workload
gives the two delivery policies the same application task.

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

Predict the counters before inspecting them. ``Poll`` needs no GTS
allocations. ``ReservedSlots`` requests two, one in each direction.
If both are used, the coordinator should record activity in each.
Both runs aim to deliver one reply, which the device records in
``receivedMsdus``.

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
each case. Together, the counts show delivery under both policies and
activity in both reservations in the scheduled run. They leave energy
use open. A comparison needs the time spent in each radio state and a
power model for those states.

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

The :doc:`superframe calculation </users-guide/ch-ieee802154>` gives
3.84 ms for a two-slot grant. That value is the duration of a grant.
The 5 ms in ``Poll`` is the application delay before its request.
For a response-time comparison, measure the same interval from the
outgoing request to the incoming reply in each run, including any wait
for a reservation.
