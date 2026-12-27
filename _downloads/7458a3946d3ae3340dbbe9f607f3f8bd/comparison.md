# Does a reading arrive before the next decision?

In this experiment, hopping delivered every reading, yet only one in 40
arrived within 250 ms. Negotiating dedicated cells let all 40 arrive in
time. That improvement cost more receiver time and six 6P control frames.
The periodic interferer deliberately targets the shared cell. Changing
its phase or period could change these results.

## Reproduce the comparison

Build MIoT and INET in debug mode first. From the MIoT root, run

```sh
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/tsch-comparison-XXXXXXXX")
cd examples/sixtisch
for cfg in Fixed Hopping Adaptive; do
    for run in 0 1 2 3 4; do
        dir="$out/$cfg-$run"
        mkdir "$dir"
        miot --debug -u Cmdenv -f comparison.ini -c "$cfg" -r "$run" \
            --result-dir="$dir" > "$dir/log" 2>&1 || exit 1
    done
done
python3 compare.py "$out"/*/ > "$out/summary.csv"
cat "$out/summary.csv"
```

For a release build, use `--release` in a fresh directory. Keep the
[configuration's](comparison.ini) logging settings. The
[summary script](compare.py) reads the radio events and application
sequence numbers from the log and exports measurements from the scalar
and vector files with `opp_scavetool`.

## Keep both traffic streams fixed

The three radios belong to one [native domain](join-domain.xml). This
experiment reuses the [three-node network](JoinNetwork.ned) with static
IPv6 bindings. All nodes already have the modeled key indices.

```mermaid
flowchart LR
    A["Node 0 at 0 m<br/>16-byte readings"] -->|"UDP port 9999<br/>every 200 ms"| B["Node 1 at 1 m<br/>reading sink"]
    C["Node 2 at 2 m<br/>32-byte multicast"] -->|"Channel 11<br/>every 340 ms"| B
```

Node 0 offers 40 readings from 1.0 to 8.8 s. The experiment continues
until 18 s, allowing the queue to drain. The bridge's 6 s delivery
lifetime limits retries and queued work. The separate 250 ms application
deadline is an observation criterion. A late reading still counts as a
delivery.

Node 2 sends to the IPv6 all-nodes multicast address on UDP port 9998.
The resulting broadcasts require no ACK. Consequently neither reception
nor retransmission on the measured link controls the interferer's next
transmission. In every run the radio trace showed 50 starts at absolute
slot numbers (ASNs) 102, 136, …, 1768. The first transmission began at
1.022120 s and the last at 17.682120 s. Each arrived at the middle radio
3,336 ps later on channel 11.

Node 0 first receives node 1's enhanced beacon at ASN 0. Its slot clock
moves by 3,336 ps. Subsequent ACK corrections were zero at microsecond
resolution. The radios have no configured clock drift. The 17-slot
schedule repeats every 170 ms. Clear channel assessment is disabled.
In the first two configurations both nodes use the same shared cell.
The third enables the Minimal Scheduling Function (MSF) and shortens
its utilization window to four opportunities.

## Observations

The table shows means per 18 s run across seed sets 0 through 4.
Each debug run agreed with its release counterpart on the reported
measurements, slot decisions, physical transmission starts and 6P commits.

| Schedule | Delivered of 40 (range) | Within 250 ms | Mean queue wait | DATA attempts | Co-channel overlaps | ACK timeouts |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Fixed channel 11 | 23.8 (20–27) | 1 | 4,898.80 ms | 59.6 | 35.8 | 35.8 |
| Hopping over 11, 15, 20, 25 | 40 (40–40) | 1 | 1,580.40 ms | 56 | 16 | 16 |
| Hopping with MSF | 40 (40–40) | 40 | 62.25 ms | 40 | 0 | 0 |

At ASN 102 the fixed-channel receiver saw an 83-byte interfering frame
from 1.022120003336 to 1.024968003336 s. The 54-byte reading arrived
at 1.022120006672 s and ended at 1.024040006672 s. Both occupied
2.405 GHz. The receiver had already started listening to the interferer.
With hopping the reading occupied 2.450 GHz at that instant, allowing
the first delivery. Both signals occupied 2.405 GHz again at ASN 136.
Retries and shared-cell backoff delayed subsequent readings.

MSF installed a dedicated transmit cell at slot offset 8 before traffic
began, added offset 5 at about 3.126 s and removed offset 8 at about
9.586 s. Both slots avoid the interferer's multiples of 34. This
alignment explains why the five MSF runs were identical. The comparison
changes both capacity and exposure to interference. It cannot isolate
the benefit of adding the second cell.

| Schedule | Sender RX / TX time | Sink RX / TX time | 6P frame bytes across both peers |
| --- | ---: | ---: | ---: |
| Fixed | 334.6 / 229.3 ms | 589.5 / 52.7 ms | 0 |
| Hopping | 275.3 / 215.5 ms | 433.3 / 86.0 ms | 0 |
| MSF | 701.1 / 171.9 ms | 986.0 / 102.6 ms | 296 |

The summary integrates each radio mode from one change to the next,
including idle listening and the final interval to 18 s. It also reports
time off. No power model is attached, so these durations do not quantify
energy. The 6P counter includes MAC framing and modeled protection.
It excludes PHY overhead, ACKs and the startup beacon.

## Reading the evidence

- Search `TSCH ASN` for slotframe, channel, role and backoff. Pair each
  `TSCH PHY` event with its node and ASN. Peer addresses appear in the
  link bindings and `6P committed` events. `TSCH synchronized` records
  clock adjustments.
- The script counts a reading as overlapping when its reception interval
  intersects an interfering interval at the same center frequency at
  node 1. The two frame lengths identify the streams only in this
  configuration. Both attempted and ignored receptions matter.
- Queue delay uses the sender's `queueingTime:vector` for all 40 pulls,
  including frames later dropped. The fixed-channel bridge dropped
  13–20 packets per run. A queue wait excludes subsequent MAC retries.
- The sink receives serialized payloads. The script reads the big-endian
  sequence number from bytes 4–7 of the 16-byte application payload at
  socket dispatch and matches it with the original send timestamp and
  the sink's receive vector. This distinguishes a missing reading from
  a late one even when an earlier sequence number is absent.
