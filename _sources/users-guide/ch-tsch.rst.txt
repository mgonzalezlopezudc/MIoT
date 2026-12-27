How TSCH radios meet on a changing channel
==========================================

.. figure:: figures/landscapes/tsch.webp
   :figclass: chapter-scene
   :alt: A grower checks a watch beside a footbridge with a radio at each end.
   :align: center
   :width: 100%

   **Across the stream.** Both radios wake on time. What else must
   they agree on to hear each other?

Two sensors cannot exchange a reading if one is asleep when the other
transmits. Keeping both radios on solves that rendezvous but wastes listening
time. **Time-Slotted Channel Hopping (TSCH)** gives them recurring
appointments. A sender and receiver agree when to meet and which radio
channel to use. It is an IEEE 802.15.4 MAC operation, below the IPv6 and
6LoWPAN layers in :doc:`ch-6lowpan`.

.. figure:: figures/tsch-cells.svg
   :alt: A five-slot schedule repeats. Slot 1 is a transmit and receive appointment. Its channel changes on the next repetition.
   :align: center
   :width: 100%

   The same cell recurs, but hopping can move the next appointment to a
   different frequency. Both peers must make the same calculation.

When does a reading leave?
--------------------------

Time is divided into slots, grouped into a repeating **slotframe**. A
**cell** specifies a slot offset, channel offset and role, such as transmit
or receive. A packet arriving just after its cell waits for the next
opportunity. A shared cell can serve several senders, which then compete
for access. A dedicated cell assigns an opportunity to a peer. More cells
can reduce waiting, but consume more radio time and schedule space.

The **absolute slot number (ASN)** counts slots since the schedule's
origin. A hopping sequence maps the ASN plus the cell's channel offset to
a physical channel. In :doc:`lab-tsch`, the sequence is 11, 15, 20, 25,
the offset is 2, and the slotframe has five slots. At ASN 1 the index is
``(1 + 2) % 4 = 3``, so the peers meet on channel 25. At ASN 6 the
index is zero and they meet on channel 11. Hopping can move a retry away
from a persistent interferer. It cannot guarantee a clear channel.

How do clocks and acknowledgements help?
----------------------------------------

An enhanced beacon can convey timing and schedule information to a
scanning station. Once synchronized, peers keep their slot boundaries
aligned. Acknowledgements can carry corrections. The sender needs an
acknowledgement to know the receiver accepted a unicast frame. If that
acknowledgement is lost, the sender retries even though the receiver may
already have accepted the data. Duplicate suppression prevents a second
application delivery in the example.

Follow one transmission
-----------------------

Imagine that a reading is queued at 5 ms, before the first appointment.
In the pair experiment, slot 1 begins at 10 ms and DATA starts 2.120 ms
into that slot. The receiver listens during its matching receive cell.
The DATA is followed by an acknowledgement in the same slot. A successful
exchange frees the sender to use its next opportunity for another packet.

If the acknowledgement disappears, the sender cannot distinguish a lost
ACK from a lost DATA frame. It keeps the original frame and tries again
at the next eligible cell. The receiver recognizes the repeated frame
and acknowledges it, but hands the reading up only once. This is a
hop-by-hop observation. A successful radio acknowledgement does not prove
that the final application has received a multihop packet.

.. list-table:: The pair's first four appointments
   :header-rows: 1

   * - ASN
     - Index ``(ASN + 2) % 4``
     - Channel
     - Slot begins
   * - 1
     - 3
     - 25
     - 10 ms
   * - 6
     - 0
     - 11
     - 60 ms
   * - 11
     - 1
     - 15
     - 110 ms
   * - 16
     - 2
     - 20
     - 160 ms

The table assumes aligned clocks and the example's four-channel sequence.
Changing either the sequence or offset changes the result. A station that
uses a different sequence may listen on a different frequency at every
appointment, even if its clock is perfectly aligned.

Which channel will carry the fifth appointment? Check your arithmetic
by advancing the absolute slot number by five once more. In :doc:`lab-tsch`
you can watch what a lost acknowledgement does to the next reading.
To follow a packet beyond one neighbor, continue to :doc:`ch-rpl`.
