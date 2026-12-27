# How does a sleeping device collect a reply?

The coordinator has a reply ready, but the device that sent the
two bytes is asleep. In [ManagedPan](ManagedPan.ned) the device
can wake up and poll for the reply or reserve a guaranteed time
slot (GTS) for reception. Both runs begin by joining a personal
area network (PAN). Watch what happens after the first DATA frame.

![The device polls on the left. On the right each direction has a reserved allocation.](../../../showcases/ieee802154/doc/slots.svg)

After [building and activating MIoT](../../../README.md#build-on-linux),
run each [configuration](omnetpp.ini) from this directory. Run 0 uses
typed radio frames and run 1 serializes them.

```sh
out=$(mktemp -d)
for c in General Beacon Gts Enhanced EnhancedDiscovery EnhancedGts; do
    for r in 0 1; do
        miot --release -u Cmdenv -c "$c" -r "$r" --result-dir="$out"
    done
done
opp_scavetool query -l -T s \
    -f 'name =~ "completedCycles" OR name =~ "receivedMsdus" OR name =~ "confirmedMsdus"' \
    "$out"/*.sca
```

## Follow the first cycle

Both nodes use `Ieee802154StandardInterface` with full 64-bit addresses.
The application calls MAC services directly. There is no IP, ARP or
6LoWPAN exchange. The radio uses a scalar O-QPSK signal model. These
unsecured packet exchanges omit waveform details.

1. The coordinator starts PAN `0x1234` on channel 20. The device resets,
   actively scans channels 11 and 20 and asks to join. The coordinator
   assigns a short address.
2. The device sends acknowledged DATA. The coordinator queues the
   indirect reply. The device schedules a poll 5 ms after its outgoing
   DATA confirmation.
3. After the poll the device leaves. Count the cycle only when the MAC
   confirms disassociation. The coordinator assigns a new short address
   on the next join.

Each MAC service data unit (MSDU) represents one payload. After 300 ms
in `General`, expect two completed cycles at `device.app`. Both applications
report two received and two confirmed MSDUs. A poll command and its
acknowledgement occupy the channel without adding an MSDU.

## Try a beacon schedule

In `Beacon` the device listens for a periodic beacon, synchronizes and
joins before the same two cycles. Beacon order 3 and superframe order 1
give an active period of 30.72 ms every 122.88 ms. The example runs for
four seconds. See the [calculation](../../../doc/src/users-guide/ch-ieee802154.rst).

In `Gts` the device waits for a transmit allocation and a receive allocation.
It then exchanges acknowledged DATA in reserved slots and leaves after
one cycle. Each application confirms and receives one MSDU. The coordinator
tries to reopen allocation permission after each configured batch of grants.
If refused it waits for another batch. The [protocol fixtures](../../../tests/protocol/ieee802154/)
also compare transmission times with advertised slots.

## Which frames change in the enhanced examples?

* `Enhanced` uses version-2 DATA without an ACK request. The device
  uses a short source address. Keep `enhancedPanIdSuppressed` off because
  this profile needs two extended addresses and an established peer
  context to omit the PAN. Sequence suppression is a separate choice.
* `EnhancedDiscovery` changes the active scan. The request names the
  device by its extended address. The response addresses that device
  and carries the coordinator PAN as the destination PAN. The application
  supplies `enhancedCoordinatorIsPanCoordinator` because this beacon
  lacks the legacy coordinator flag. Periodic enhanced beacons stay off.
* `EnhancedGts` uses legacy beacons to join and collect the pending
  response. The coordinator then switches to enhanced periodic beacons.
  The device waits for a matching schedule before requesting reservations.
  The enhanced beacon lacks the legacy pending-address list. This
  one-cycle example keeps legacy DATA. The fixtures separately exercise
  scheduled version-2 DATA and acknowledgements.
