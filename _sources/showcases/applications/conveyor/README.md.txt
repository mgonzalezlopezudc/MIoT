# Conveyor sorting

<iframe class="replay-preview" title="Conveyor sorting comparison" src="../replay/index.html?preview#conveyor"></iframe>

<a href="../replay/index.html#conveyor">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

The scanner has a reserved slot, the coordinator has a reserved slot,
and a package is heading for the diverter. By the time the scanner sends
its report, the slot for the reply has already passed.

On this two-node IEEE 802.15.4 link, reserved slots get **four of twelve**
packages sorted on time. Polling gets **eight**. Check the order of the
slots to see why the coordinator waits for the next beacon.

## How the scanner gets a decision

Each coordinator beacon begins a superframe, a repeating channel access
schedule for the personal area network (PAN). In `Poll`, the scanner sends
its report during the contention access period, when devices check whether
the channel is free before sending. The coordinator buffers the decision and
the scanner polls for it with a Data Request command at the medium access
control (MAC) layer. Keeping the reply at the coordinator lets the device
turn its receiver off between exchanges. On the first package, the scanner
transmits at 499.75 ms, polls at 506.79 ms, and the reply goes on air at
508.39 ms.
[MIoT management application](../../../src/miot/applications/ieee802154/Ieee802154ManagementApp.cc)

In `ReservedSlots`, Guaranteed Time Slots (GTS) give each direction a
transmission window free of competition for shared access. The scanner asks
for the scan slot first. MIoT allocates slots from the end of the superframe,
so the reply slot lands before the scan slot. The first report goes on air at
765.54 ms. The coordinator receives it too late to use the reply slot and
sends the reply at 884.39 ms, after the next beacon. The trace shows that
intervening beacon on all twelve exchanges.
[MIoT slot allocation](../../../src/miot/linklayer/ieee802154/Ieee802154StandardMac.cc)

## Find the missed slot in Qtenv

![Qtenv shows the coordinator transmitting a data frame to the scanner during its reserved slot.](qtenv-conveyor.png)

The scanner is `device` and the decision comes from `coordinator`.
In the packet views below, a data sequence number (`DSN`) pairs each
transmission with its link acknowledgement (`ACK`).

<a href="../replay/packets/polling.png">
  <img src="../replay/packets/polling.png" alt="Poll shows a scan, a Data Request command and a reply, each acknowledged.">
</a>

**Poll.** After the scan (DSN 69), look at the **Info** column for event
#135. Its frame name ends in `DATA`, but its type is `COMMAND`. This is
the poll for the buffered reply. The decision follows at #147.

<a href="../replay/packets/reserved.png">
  <img src="../replay/packets/reserved.png" alt="ReservedSlots shows a beacon between the acknowledged scan and the reply in the following superframe.">
</a>

**ReservedSlots.** The acknowledgement at #194 tells the scanner that
the report arrived. The decision itself waits until #218. The beacon
at #208 between those events puts the reply in the next superframe.

## Which packages make the deadline?

The replay assigns four packages to each of three travel times at a fixed
belt speed. The deadlines are 10, 50 and 180 ms. The clock starts when
the scanner hands its report to the MAC. It stops when the MAC delivers
the decision back to the scanner.

| Access policy | Sorted on time | Median scan-to-decision latency |
|---|---:|---:|
| Poll during open access | 8/12 | 11.26 ms |
| Bidirectional GTS | 4/12 | 146.24 ms |

Poll meets the 50 and 180 ms deadlines. ReservedSlots meets the 180 ms
deadline. The comparison uses a quiet link with no other devices sending
reports. Extra traffic could increase contention during polling. Slot order
would still matter with reserved access. Scan-to-decision measurements
exclude association and teardown between exchanges. Package motion and
diverter actions are replayed from the measured events.
