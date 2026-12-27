# MQTT-SN discovery and failover · 27 December 2026

**The sensor switched gateways after three unanswered pings.** With
the original path intact it stayed on gateway 1. Both runs delivered
A and B once each. The subscription checks distinguish a fresh
subscription on gateway 2 from delivery through an earlier binding.

All eight cases passed in debug and release. The [four fixtures](affected.csv)
received [independent reviews](reviews.csv). Four weak claims now have
[five standards examples and five local regression checks](evidence.csv).
The [MQTT-SN matrix](requirements.csv) carries forward [review 17](../17/requirements.csv).
Discovery, discovery message fields and subscription correlation now
have direct examples, bringing the total to 16 of 21 catalog entries.
Each example covers the indicated behavior for these inputs.

## How did the sensor learn the gateway address?

In [Discovery](../../../protocol/mqttsn/MqttSnDiscovery.test) the
sensor starts with an empty gateway address. It uses two discovery paths.

| Run | Observed broadcast | Address check |
| --- | --- | --- |
| 0 | After broker acceptance the gateway announces ID 17 and a 1200 s interval. The sensor sends no SEARCHGW. | CONNECT goes to the ADVERTISE source. |
| 1 | With advertising disabled the sensor sends SEARCHGW with radius 1. The gateway answers with GWINFO carrying ID 17 and no address field. | CONNECT goes to the GWINFO source. |

[MQTT-SN v1.2 (2013)](https://www.oasis-open.org/committees/download.php/66091/MQTT-SN_spec_v1.2.pdf)
§§5.4.1–5.4.3 and 6.1 describe these messages. In the search run
both senders request a hop limit of one. Both receivers must observe
the broadcast destination and hop limit one. The choice of one hop
belongs to this deployment. The test observes the first advertisement
and leaves periodicity and competition among gateways open.

The sensor must receive acceptance from the discovered address and
activate before one second. A QoS 0 publication from the sensor contains
`00 ff 41` in hexadecimal. The observer delivers exactly those bytes.
The return publication and sensor delivery both contain `42 00 ff`.
Each upper interface has a separate count of one delivery over 2.5 seconds,
so another delivery with any content fails.

## Did every search occur on schedule?

[Discovery backoff](../../../protocol/mqttsn/MqttSnDiscoveryBackoff.test)
checks each send in order. A count of five sends at permitted times could
otherwise accept two sends at 300 ms and none at 600 ms.

| Wait cap | Required send times (ms) | Guard ends |
| --- | --- | --- |
| 200 ms | 100, 300, 600, 900, 1200 | 1.29 s |
| 800 ms | 100, 300, 600, 1100, 2000, 2900 | 2.99 s |

Every send must carry SEARCHGW radius 1 and request hop limit 1. There
must be no incoming application packets. Section 6.1 recommends
exponentially increasing search intervals. The MIoT profile uses zero
jitter and a fixed 100 ms response window. Subtracting that window
from the second run's gaps gives waits of 100, 200, 400, 800 and 800 ms.
The last gap distinguishes the cap from continued doubling. The exact
schedule is a local check. The fixture observes sends and leaves the
internal timers unobserved.

## What happens when CONNECT arrives twice?

[Duplicate CONNECT](../../../protocol/mqttsn/MqttSnDuplicateConnect.test)
uses a scripted client. Run 0 sends two identical requests together.
The gateway receives both before sending the sensor's MQTT CONNECT.
In run 1 the client waits 7 ms before repeating the request. The broker
has received the upstream CONNECT and the gateway is still waiting for
the reply. The ordered observations enforce both timing conditions.

In each run the client repeats CONNECT once more after receiving
acceptance. The peer must receive two successful CONNACKs in total.
Through 2.5 seconds the broker sees one CONNECT for the shared gateway
and one for the client. The setup count and handling of overlapping
requests describe MIoT policy. The peer exercises no client retry timer.

## Did the subscription move with the sensor?

[Gateway failover](../../../protocol/mqttsn/MqttSnGatewayFailover.test)
starts with a persistent session request and a QoS 1 subscription to
`data` through gateway 1. At one second the run 0 tap starts dropping
traffic with UDP destination port 1884 on gateway 1's link. Run 1
leaves the link intact.

| Observation | Run 0, partition | Run 1, uninterrupted |
| --- | --- | --- |
| Liveness | Three UDP PINGREQs target gateway 1 at 100 ms intervals. No PINGRESP arrives from 1 to 2 s. | Gateway 1 answers the ping. |
| Connection | The sensor requests clean setup through gateway 2 after at least three retry intervals. Both protocol legs show Clean Session set. | Only gateway 1 establishes the sensor connection. |
| Subscription | Gateway 2 receives a fresh request and completes the broker exchange. The sensor receives SUBACK before 2 s. | The original subscription remains in use. |
| Delivery | Gateway 2 sends A then B. | Gateway 1 sends A then B. |

Sections 6.11 and 6.13 recommend trying another gateway first after
unanswered retries. The retry settings and clean setup on a gateway
change are local decisions. The new broker reply reports Session Present
clear. This does not demonstrate deletion of old broker state.

On each path the test matches the subscription message identifiers
independently for MQTT and MQTT-SN. Sections 5.4.15–5.4.16 and 6.9–6.10
describe the MQTT-SN request, matching acknowledgment and use of the
assigned topic identifier. The sensor must receive both QoS 1 publications
from the selected address under the latest assigned topic ID. Separate
upper deliveries must contain `41` and `42` in order. Through 5.5 seconds
the test allows exactly two deliveries and one sensor MQTT CONNECT from
gateway 1. It leaves TCP continuity and the full QoS 1 acknowledgment
exchange open.

## Reproduce the checks

The [snapshot](affected.csv) was tested on
`7562ede0a51724bd848aed217584ea9e4d145a71` with the workspace MIoT
libraries, OMNeT++ 6.5.0 and INET 4.8.0. All four fixtures select General
runs 0 and 1 with seed set 0. After [building both modes](../../../../README.md#build-on-linux),
run from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/18/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 23 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Discovery (6) | Change the advertised interval, require an address in gateway GWINFO, expect unicast, invert the learned address check, add an uplink delivery or alter the downlink payload. |
| Backoff (4) | Repeat a timestamp, raise the long cap, expect an earlier search or change the expected radius. |
| Duplicate CONNECT (5) | Move the duplicate across each timing boundary, expect refusal for either response or reduce the permitted broker count. |
| Failover (8) | Cut the wrong port, shorten retries, expect persistent setup on either leg, change the restored acknowledgment ID, expect another topic or source, or repeat A. |

Initially seven failover controls failed in just one run. The aggregate
output still contained a passing marker from the other run. The
[per-run checker](../../../runner/check_runs.py) rejected all seven.
The final fixtures also forbid a failure marker in aggregate output.
The aggregate check rejected all 23 controls on the final sources.
