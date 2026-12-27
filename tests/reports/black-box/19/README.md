# MQTT-SN congestion and recovery · 27 December 2026

**The gateway received B from the broker during the congestion pause.**
It sent B to the sensor exactly when the pause ended. Measuring arrival
and departure at the gateway rules out late broker delivery as an
explanation for the delay.

All 11 cases passed in debug and release. [Six fixtures and one helper](affected.csv)
received [independent reviews](reviews.csv). Six weak claims now have
[nine standards examples and seven local checks](evidence.csv).
The [MQTT-SN matrix](requirements.csv) carries forward [review 18](../18/requirements.csv).
Ping formats bring the number of entries with direct examples to 17 of 21.
Each example applies to the inputs and observations listed here.

## When can publishing resume?

The sender receives a PUBACK with return code 1, indicating congestion.
Each run measures the time from receipt of that packet to the next send.
The [packet checks](../../../protocol/mqttsn/MqttSnPacketChecks.h) compare
complete MQTT-SN datagrams at the application interface. The fixtures add
ordered steps and packet counts to detect early sends and duplicates.

| Sender | Configured pauses | What the next PUBLISH must contain |
| --- | --- | --- |
| [QoS 0 client](../../../protocol/mqttsn/MqttSnQosZeroCongestion.test) | 500 ms and 301 s | B on short topic `tt`. Both A and B have message ID zero. |
| [QoS 2 client](../../../protocol/mqttsn/MqttSnQosTwoCongestion.test) | 500 ms and 301 s | A again with ID 2 in place of 1 and DUP clear. PUBREC, PUBREL and PUBCOMP must all carry ID 2. |
| [QoS 0 gateway](../../../protocol/mqttsn/MqttSnGatewayQosZeroCongestion.test) | 500 ms and 750 ms | B on `tt` with ID zero. The sensor must receive both A and B. |

[MQTT-SN v1.2 (2013)](https://www.oasis-open.org/committees/download.php/66091/MQTT-SN_spec_v1.2.pdf)
§6.6 requires the client to pause publishing toward the gateway for at
least TWAIT. Only the 301 s setting meets the recommendation in §7.2
to exceed five minutes. MIoT resumes exactly at expiry. Which message
it sends next, the fresh QoS 2 identifier and the exact gateway downlink
schedule are local policy. The tests leave the internal queues unobserved.

## What releases the next QoS 2 publication?

In [QoS 2 error recovery](../../../protocol/mqttsn/MqttSnQosTwoErrors.test)
A and B are due together. The peer rejects topic 5 for A. The client
registers the name again and obtains topic 6 before publishing A again.
Sections 6.5 and 6.6 cover registration and the limit of one outstanding
QoS 1 or 2 publication. Section 5.4.14 and
[MQTT 3.1.1 §4.3.3](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html)
describe the QoS 2 acknowledgment sequence.

The peer inserts two extra replies. First it sends an accepted PUBACK
and delays PUBREC by 20 ms. The client must wait for PUBREC before
sending PUBREL. Then the peer sends an invalid-topic PUBACK and delays
PUBCOMP by 20 ms. The client must receive PUBCOMP for A before sending B.
The test requires the final PUBCOMP for B too. Ignoring the late error
is a local recovery check. This script ends at the sensor and its peer.

## What starts the keepalive clock?

[Keepalive](../../../protocol/mqttsn/MqttSnKeepAlive.test) delays the
successful CONNACK by 50 ms in the second run. In both runs the client
sends PINGREQ at 1000, 1100 and 2100 ms relative to acceptance. The peer
withholds the first reply. Its second and third replies must reach the
sensor. The full second between the last two requests distinguishes
regular keepalive from a continuing 100 ms retry.

Requests contain `02 16` and replies contain `02 17` in hexadecimal.
MQTT-SN §§5.4.19–5.4.20, 6.11 and 6.13 cover the formats and retry
behavior. The exact timing and clock origin belong to this MIoT profile.
Neither run exhausts the retry budget.

## What happens after a partial broker reply?

In [Partial CONNACK](../../../protocol/mqttsn/MqttSnPartialConnack.test)
the broker sends `20 02 00` and closes the sensor connection. The
remaining length announces two bytes, but the return code is missing
under MQTT 3.1.1 §3.2. The gateway reports congestion to the sensor.

With a 100 ms retry interval the gateway must receive another sensor
CONNECT before sending a replacement MQTT CONNECT. The broker replies
on a distinct socket with `20 02 00 00`. The sensor receives acceptance
and signals state 2. With a 5 s retry interval, the two-second observation
window ends with one attempt and no acceptance. Both the error mapping
and the recovery sequence are MIoT policy. The test observes the broker
sending the prefix. It cannot establish raw prefix arrival or TCP cleanup.

## Reproduce the checks

The [snapshot](affected.csv) used base
`7562ede0a51724bd848aed217584ea9e4d145a71`, the workspace MIoT
libraries, OMNeT++ 6.5.0 and INET 4.8.0. All cases use General and seed
set 0. QoS 2 error recovery has one run and each other fixture has two.
After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/19/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 27 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Congestion (13) | Move each of six waits one picosecond early or late, or delay B until after the pause. |
| Keepalive and helper (5) | Expect the first ping one millisecond early or late, shorten retries, expect the wrong third ping time or invert byte equality. |
| QoS 2 errors (5) | Change the rejection code, repaired topic, completion ID or second payload, or omit the last PUBCOMP. |
| Partial reply (4) | Complete the truncated response, refuse the replacement, suppress the expected retry or trigger one inside the quiet window. |
