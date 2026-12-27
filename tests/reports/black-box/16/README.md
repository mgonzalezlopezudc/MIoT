# MQTT-SN gateway admission · 27 December 2026

**All 13 cases passed in debug and release.** Each refusal test now
requires the gateway to receive two broker replies before answering the
sensor. A gateway that always rejects locally would miss those exchanges
and fail the acceptance run.

The [seven fixtures and one helper](affected.csv) received [independent
reviews](reviews.csv). Seven weak claims now have [six standards examples
and ten regression checks](evidence.csv). The [MQTT-SN matrix](requirements.csv)
carries forward the 21 entries from [review 03](../03/requirements.csv).
CONNECT now has a direct example, bringing the total to 12 entries with
examples. These cases cover one part of connection setup.

## Which response does the standard require?

The sensor sends CONNECT without asking the gateway to collect a Will,
a message for the broker to publish if the client loses its connection.
[MQTT-SN v1.2 (2013)](https://www.oasis-open.org/committees/download.php/66091/MQTT-SN_spec_v1.2.pdf)
§6.2 requires the gateway to answer directly with CONNACK and give the
reason if it rejects the connection. Sections 5.2.2, 5.3.4, 5.3.8, 5.3.10
and 5.4.4–5.4.5 define the message types, Will bit, protocol identifier,
return codes and message fields.

MIoT chooses how to translate the upstream MQTT reply. For example, when
the broker returns 3 for the sensor, the gateway sends 1 to indicate
congestion. The codes belong to different protocols.

| MQTT reply for the sensor | MQTT-SN response | Cases |
| --- | --- | --- |
| 1, 2, 4 or 5 | 3, rejected as unsupported | Run 0 of four fixtures |
| 3 | 1, rejected for congestion | Run 0 of [the congestion fixture](../../../protocol/mqttsn/MqttSnBrokerRefusal3.test) |
| 0 | 0, accepted | Run 1 of all five fixtures |

The [scripted peer](../../../protocol/mqttsn/MqttSnAdmission.h) checks
two MQTT level-4 CONNECTs on distinct TCP sockets. The gateway must
receive acceptance for `gateway` before receiving the sensor request.
After the broker answers `sensor`, the gateway must receive that code
before sending the only MQTT-SN reply. Both send and receipt must occur
before one second. The sensor emits state value 2 once on acceptance
and never on refusal during that window. The count leaves the state
transition's ordering relative to receipt open.

The script injects a refusal without explicitly closing the connection.
The tests leave TCP teardown, continued shared service and raw frame
encoding unchecked. A two-second retry interval isolates the first
exchange. With the original 100 ms setting, the congestion case produced
a fourth packet at gateway input within one second.

## What happens with the real broker?

The [production connection test](../../../protocol/mqttsn/MqttSnConnect.test)
compares two runs on a switched network. In run 1 a tap delays outbound
broker traffic by 50 ms starting when the broker receives the sensor's
MQTT CONNECT. The interval from the broker sending its CONNACK to the
gateway receiving it must be below 50 ms in run 0 and at least 50 ms
in run 1. The gateway must wait for that receipt before sending its own
CONNACK. The sensor must receive it before emitting state value 2. Counts
at all three applications exclude an additional early reply. This timing
threshold tests the delay injection. MQTT-SN does not prescribe it.

The [authentication fixture](../../../protocol/mqttsn/MqttSnAuthentication.test)
runs two gateways concurrently. It checks each outgoing client identifier,
the username `alice`, both credential flags and every password byte.
For the present empty password the gateway receives two successes.
The observer must deliver exactly the bytes `00 ff 41` in the first
upper delivery checked after sensor activation. The check leaves
topic and subsequent duplicates open.

With password `wrong`, the alternative gateway receives code 4 first
for `rejectedgateway` and again after sending CONNECT for `rejected`.
The second sensor receives a single refusal with code 3 and emits no
state value 2 over 2.5 seconds. These application signals associate
replies by order. The client identifiers also differ between the paths,
so this comparison alone cannot isolate the effect of the password.

## Reproduce the checks

The [snapshot](affected.csv) was tested on
`7562ede0a51724bd848aed217584ea9e4d145a71` with the workspace MIoT
libraries, OMNeT++ 6.5.0 and INET 4.8.0. All cases use General and seed
set 0. Authentication uses run 0. All other fixtures select both runs.
After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/16/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 26 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Production connection (4) | Shorten the injected delay, also delay the baseline, require activation before the sensor starts or require the gateway reply before the broker response arrives. |
| Authentication (7) | Change either accepted identifier, change either gateway password, expect different per-sensor password bytes or a different broker refusal, or alter the publication's final byte. |
| Admission (5) | Refuse the shared connection, invert the socket identity check, start the sensor late, refuse the acceptance run or restore the short congestion retry interval. |
| Broker replies (5) | Substitute another broker code in each fixture. The gateway input check fails. |
| Gateway replies (5) | Swap expected reasons 1 and 3 in each fixture. The gateway output check fails. |
