# How long does a report wait for the channel?

Sixteen sensors each create three 40-byte reports, starting at 1 ms and
then every 500 ms. Each input of the access module is one device. The
collector receives the original packet when access and transmission
complete, so its delay includes queueing and retries. The examples share
a workload but use different resource budgets. They cannot establish
which technology would perform best in a deployment.

After building MIoT and sourcing `setenv` in the repository root, run

```bash
cd examples/access
out=$(mktemp -d)
for config in NbIot LteM Coverage Contention Halow Robust ShortSlots; do
    miot --release -u Cmdenv -c "$config" -r 0 --result-dir="$out/$config" || exit 1
done
```

Compare the collector's `delivered` and `reportDelay` with the access
module's `queued`, `queueDrops` and retry or access drops. A packet
still waiting at the four-second cutoff has no delay sample. The queue
count includes packets in service until the exchange completes.

For long gaps between reports, the cellular access timer pauses when
no device is waiting for random access. HaLow pauses slot openings when
all station queues are empty. Both resume on the original schedule,
including an opening exactly at the arrival time. This saves simulation
work but changes event numbers. Without a time limit, a run can finish
once there are no events left. Set `*.access.skipIdlePeriods = false` in
these seven configurations to reproduce the original periodic events.

## NB-IoT and LTE-M

An idle device waits for the next random access opportunity. Devices that
choose the same signature in the same opportunity receive a shared grant,
collide on the third message and retry after a random backoff. Successful
devices share a serial uplink scheduler. Each turn serves one grant, and
the device retains its connection while the queue drains and for a short
inactivity interval afterwards. A new report arriving during this interval
can skip random access.

The sequence follows the random access stages in
[3GPP TS 36.321 V14.5.0 §5.1](https://www.etsi.org/deliver/etsi_ts/136300_136399/136321/14.05.00_60/ts_136321v140500p.pdf).
The NB-IoT preamble occupies four 1.4 ms symbol groups per format 0
repetition, as described in
[TS 36.211 V14.5.0 §10.1.6](https://www.etsi.org/deliver/etsi_ts/136200_136299/136211/14.05.00_60/ts_136211v140500p.pdf).
The LTE-M profile budgets one subframe per preamble. The following
defaults are experiment choices.

| Parameter | NbIot | LteM |
| --- | ---: | ---: |
| Opportunity period | 40 ms | 10 ms |
| Available signatures | 12 | 54 |
| Preamble repetitions | 2 | 1 |
| Data per scheduler turn | 24 bytes | 100 bytes |
| Duration of one turn | 8 ms | 1 ms |

In run 0, the 48 reports required 96 grants in NbIot and 48 in LteM.
Coverage repeats each NB-IoT grant four times and reserves a longer
preamble interval. Its backlog kept connections alive, so only 16
connections served the same 48 reports. Contention forces two devices
to collide on all three attempts. Both reports were dropped.

These are event-level access models with ideal detection and fixed
response delays. Control exchanges can overlap data grants. There is
no radio propagation, capture, channel coding, HARQ, RRC signaling,
power saving, handover, core network or Simu5G dependency. Repetitions
consume time without predicting a coverage gain.

## Wi-Fi HaLow

The access point divides one restricted access window (RAW) into slots.
Each associated station maps its association ID to one slot. Contenders
draw a backoff and freeze it while another station transmits. Equal
minimum counters collide, increasing the contention window for the
retry. The station must fit data, the short interframe space and the ACK
before the slot ends. This makes slot duration as important as bitrate.

The implementation uses IEEE Std 802.11-2024 §§9.4.2.190 and 10.23.5
for the slot duration and non-TIM assignment, and Clause 23 for the
1 MHz S1G timing. The configured offset stands in for the low beacon
FCS word. With a duration count of 200 each slot lasts 24.5 ms.
Halow uses MCS 0 and Robust uses MCS 10 with repetition. Both delivered
48 reports in run 0. Robust deferred transmission at 12 slot boundaries.
ShortSlots allows only 1.1 ms, leaving all 48 reports queued.

This model assumes a single collision domain, fixed 30-byte MAC
overhead, long guard interval, one spatial stream, and an ACK at the
data rate. A collision consumes the same budget as an acknowledged
exchange. Stations enter contention at slot opening. Beacon reception,
association, TIM paging, hidden terminals, channel errors and INET
802.11 frame exchange are outside the profile.

## Follow a UDP report through an INET radio

The separate `PacketAccess` network places a queue, a scheduled MAC and an
INET scalar radio in each wireless interface. Interference, propagation
and receiver state now affect packet delivery. Control frames use private
model fields in an AckingMac header. The radio uses APSK with a threshold
receiver. These experiments cannot provide interoperable S1G or LTE traces,
coding gains or calibrated coverage estimates.

Run the following configurations with the same loop as above. The UDP
source generates six 40-byte reports. Compare the receiver application's
`packetReceived:count` with the station MAC's `acknowledged` and `retries`.
An ACK can be lost even after delivery.

| Configuration | What happens in release run 0 |
| --- | --- |
| `S1g` | The station associates and sends six reports at MCS 0. |
| `S1gRetry` | MCS 10 and deliberate first ACK loss produce one retry and one suppressed duplicate. Six reports reach UDP. |
| `S1gWake` | The station wakes every third beacon. Six echoes reach UDP, four before the sending application closes its socket. |
| `NbRadio`, `LteRadio` | Six grants produce six receptions. Each device enters power saving once. |
| `NbHarq` | Four repetitions and first ACK loss require seven grants for six receptions. |
| `MovingLte` | A device moving at 10 m/s delivers four reports via the first cell and two via the second to one Ethernet sink. |
| `MovingNoTransfer` | At 3 m/s the original cell carries all six reports. |

For HaLow, the station requests a configured 13-bit association ID. The
access point rejects a duplicate ID. The upper seven bits select a block
of 64 stations, mapped modulo the TIM segment count. A beacon signals
one pending destination. The slot offset rotates with the receiver's
beacon count. Contention uses a random delay followed by a carrier check.
A frame whose acknowledgment would cross the slot boundary is deferred.
The station proposes a wake period at association. The AP chooses the largest
period no greater than the request that is coprime to the segment count.
This local rule ensures the station eventually hears every segment.
In `S1gRenegotiate`, a request for four beacon intervals becomes three
with two segments. Six traffic indications reach the station. The profile
omits full TIM bitmaps, standardized target wake time frames, beacon FCS
assignment and the native INET 802.11 MAC.

`S1gRawAll` and `S1gRawGroup` illustrate a RAW group with two stations,
whose configured AIDs are 65 and 66. Both associate in each configuration.
In the second configuration only AID 65 may transmit during the RAW.
AID 66's uplink stays queued. Compare the stations’ `acknowledged` and `rawGroupExclusions` scalars with the
all-station configuration. The inclusive AID interval follows the RAW
Group interpretation in IEEE Std 802.11-2024 §§9.4.2.190 and 10.23.5.1.
The endpoints must be in the same 2048-AID page. Setting both to zero
admits all stations, as does the all-zero RAW Group in the standard.

These configurations also enable `sharedRawOffset`. The AP includes the
same rotating offset proxy in its private beacon control field for every
receiver, so a station that misses beacons still calculates its slot from
the offset in the beacon it receives. The mapping `(AID + offset) modulo
number of slots` follows §10.23.5.3 for a RAW not restricted by TIM bits.
The standard derives the offset from the low two octets of the beacon frame
check sequence (FCS). The private beacon uses a rotating value instead.

Only the AP configures the group. The station decodes the final three octets
of the 40-byte beacon as a two-bit page followed by two 11-bit AID suffixes
(Figure 9-775). For example, the single-station interval 65–65 on page zero
produces `04 21 08` in transmission order. This models one RAW Group
subfield within a private frame. The beacon omits the surrounding Restricted
Access Window Parameter Set (RPS) element and FCS. Existing configurations
retain the original per-station offset and unrestricted group by default.

Before sending, the station allows time for the data, the spacing between
frames, the ACK and propagation in both directions. The AP creates each
beacon as it transmits it. Subtracting its creation time from the start
of reception gives the one-way propagation delay in this fixed, reciprocal
link model. The station uses twice that delay for the exchange.

The [packet checks](../../tests/check-packet-profiles.py) isolate one
40-byte UDP report and one station. At 12 m the station defers with a
5180 µs slot and receives the ACK about 11.92 µs before a 5300 µs slot
closes. A diagnostic 5288 µs slot leaves exactly enough time for
backoff, data, spacing and the ACK on colocated radios. At 12 m the
extra 80.056 ns of round-trip propagation would put the end of the ACK
outside the slot, so the station defers. The exact-fit value tests a
simulator boundary. It is not a proposed RPS encoding.

The cellular model exchanges a preamble, response, connection request,
setup, scheduling request and uplink grant. Each resource block carries
an assumed 120 bits per millisecond. Repetition lengthens occupancy.
In `NbShortGrant`, each of six scheduled transmissions needs more than
the 10 ms grant. The sender drops each frame before transmission, recording
a deferral and a failed packet for each. The receiver acknowledges one
outstanding frame when the grant is sufficient. This represents a
stop-and-wait retry cost, with no HARQ soft combining, redundancy versions,
control-channel coding or resource grid. After inactivity the device
opens periodic receive windows until active time expires, then sleeps.
A new report can wake it.

The base station sends the subframe count, number of resource blocks and
repetition count in four bytes of the private grant. The device checks the
radio settings and uses the received duration for its uplink deadline.
This lets the experiment change only the base station’s allocation. The
40-byte application report occupies 99 bytes with the modeled headers,
or 792 bits. NB-IoT needs seven one-block subframes repeated twice.
LTE-M needs two six-block subframes without repetition.

| Configuration | Grant per report | Assigned RB·ms over six grants | Used RB·ms | UDP receipts |
| --- | ---: | ---: | ---: | ---: |
| `NbExactUplink` | 14 ms | 84 | 84 | 6 |
| `NbOneShort` | 13 ms | 78 | 0 | 0 |
| `LteExactUplink` | 2 ms | 72 | 72 | 6 |
| `LteOneShort` | 1 ms | 36 | 0 | 0 |

A resource-block millisecond (RB·ms) counts one resource block allocated
for one millisecond. Compare `assignedResourceBlockMs` with
`resourceBlockMs` to distinguish resources granted from data airtime used.
The [grant check](../../tests/check-uplink-grants.py) compares aggregate
counts. It does not measure each transmission’s start and end times.

In `NbPaging` and `LtePaging` a downlink arrives at 760 ms. The base
derives the next four-millisecond receive window from the release frame,
pages the device once, and forwards one datagram after reconnection.
`NbPsmBuffer` delays the downlink until 1.2 s, when the device is already
in power saving. No page is sent. The base buffers the datagram until
the next uplink at 2.35 s reopens the connection. In `NbPsmSilent` the
second uplink never occurs and no downlink reaches the device by 4 s.
These examples share the paging cycle and active timer configuration
between the device and base. The model omits core-network bearers and
standard paging occasion calculation.

In `MovingLte` the second cell must remain at least 2 m closer for 200 ms
before the device changes cells. The model samples distance every 50 ms
under equal transmitter powers. The same application keeps its destination
and the two base stations forward over Ethernet. These distances are
scenario choices. The procedure omits measurement reports, network-directed
handover commands, bearer transfer and packet forwarding between cells.
