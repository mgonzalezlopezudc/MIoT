# One environmental reading over LoRaWAN

How much does carrying an IPv6/UDP header cost for a small sensor reading?
This experiment offers the same three bytes (`00 01 02`) once in each case.

| Configuration | Representation given to LoRaWAN | FPort | Application bytes |
| --- | --- | ---: | ---: |
| `EnvironmentalNative` | Reading directly | 10 | 3 |
| `EnvironmentalUdp` | Complete serialized IPv6/UDP datagram | 22 | 51 |
| `EnvironmentalSchc` | SCHC-compressed version of the same datagram | 30 | 5 |

The bytes represent a synthetic reading. The IPv6 datagram uses `2001:db8:1::1` and `2001:db8:1::2`, UDP
ports 61616 and 61617, and a transmitted checksum. In the compressed case a
preconfigured rule elides matching header fields, reconstructs the lengths, and
sends the two checksum bytes and the three reading bytes. In the uncompressed
case, the [fallback rule](fallback.rules) expects source port 61618. Because
the source uses 61616, the device sends the identical packet intact on port 22. The receiver verifies all 51
reconstructed bytes. The rules are shared context in the model. Provisioning
and the cost of distributing them are outside the experiment. See
[`Rule30.cc`](../../../src/miot/linklayer/schc/Rule30.cc) and
[`SchcExample.cc`](../../../src/miot/linklayer/schc/SchcExample.cc).

All cases use one device, the same two gateways at 100 m, seed 0, unconfirmed
uplink at 1 s, DR0, no server reply, and the same eight-second observation
period. The full datagram is exactly the model's 51-byte DR0 application
budget when no MAC options occupy it. Each case sends one frame. A larger packet or a smaller budget could
require fragmentation, which this example omits. The network server waits for gateway
reports before delivery, so latency includes this modeled backhaul and
selection delay as well as airtime. The two gateway copies count as one
server delivery. At a fixed data rate, LoRa airtime advances in whole symbol
groups. A small increase in bytes need not increase airtime.

This experiment uses serialized IPv6/UDP datagrams. The [live UDP
example](../../../examples/schc/README.md#live-ipv6-endpoints) exercises
the IP stacks separately. CoAP compression remains future work.

## Run and interpret

Start in the repository root with a debug build.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/lorawan-reading-XXXXXXXX")
for cfg in EnvironmentalNative EnvironmentalUdp EnvironmentalSchc; do
    dir="$out/$cfg"
    mkdir -p "$dir"
    miot --debug -u Cmdenv -f "$MIOT_ROOT/showcases/lorawan/environment/omnetpp.ini" \
        -c "$cfg" -r 0 --result-dir="$dir" >"$dir/log" 2>&1 || exit 1
done
python3 "$MIOT_ROOT/showcases/lorawan/environment/results.py" \
    "$out/EnvironmentalNative" "$out/EnvironmentalUdp" "$out/EnvironmentalSchc"
```

A debug run with seed 0 produced the following results. Each value covers one
reading. Repeated trials under different link conditions would be needed
to estimate reliability.

| Configuration | Delivered / offered | PHY bytes | Airtime (s) | Delivery latency (s) | Device radio mJ / delivery |
| --- | ---: | ---: | ---: | ---: | ---: |
| Native | 1 / 1 | 16 | 1.318912 | 1.35391128 | 409.688 |
| IPv6/UDP | 1 / 1 | 64 | 2.793472 | 2.82847512 | 847.631 |
| SCHC | 1 / 1 | 18 | 1.318912 | 1.35391144 | 409.688 |

The extra two compressed payload bytes do not add a symbol group at this data
rate, so the native and compressed frames have equal modeled airtime and
radio energy here. The slightly different delivery times include the modeled
backhaul serialization of different frame sizes.

Use a fresh output directory for each run. The CSV reports offered and
verified deliveries, radio frame bytes and modeled on-air duration, latency
from the sensor event to the sink event, and device radio energy through 8 s.
A zero-delivery run reports latency and energy per delivery as undefined.
The script checks the encoded port and bytes, the receiver's verification,
normal termination, and the radio energy integration. It requires
`opp_scavetool` on `PATH` and the checked-in energy analysis helpers.

The energy figure integrates the state-based radio consumer, including idle,
sleep, transmission, switching and both receive windows, then divides by the
number of delivered readings. The profile draws 297 mW transmitting and 33.99 mW receiving at 3.3 V. Applying the +17 dBm
transmit-current figure to the modeled +16 dBm radio and using one receive
current for both data rates are approximations. CPU, sensor, board, battery,
gateway and server energy are excluded. The profile, provenance, and additional
state assumptions are documented in the [energy example](../../../examples/energy/README.md#sourced-radio-profiles-e2).
