# MQTT-SN routing and Will recovery · 27 December 2026

**Each publication crossed three hops at the configured QoS in both
directions.** An unchanged payload alone could hide a QoS downgrade.
The routing fixtures now check the publication and the acknowledgment
exchange independently on each hop. A separate outage test identifies
the TCP connection that carried a delayed Will.

All six cases passed in debug and release. [Five fixtures and one helper](affected.csv)
received [independent reviews](reviews.csv). Five weak claims now have
[seven standards examples and six local checks](evidence.csv).
The [MQTT-SN matrix](requirements.csv) carries forward [review 19](../19/requirements.csv).
Connectionless publication and the clean-session Will prompt bring
the total to 19 of 21 entries with direct examples. The prompt shows
how a fresh session starts. It leaves deletion of a previous Will open.

## Which hops did each message cross?

| Payload in hex | Topic | Route |
| --- | --- | --- |
| `00 ff 41` | `to/broker` | Sensor → gateway → broker → observer |
| `42 00 ff` | `from/broker` | Observer → broker → gateway → sensor |

Each sensor link uses MQTT-SN. Each broker link uses MQTT. The
[routing checks](../../../protocol/mqttsn/MqttSnRoutingChecks.h)
compare whole MQTT-SN datagrams and decoded MQTT fields at both ends.
Each destination must deliver its exact payload once after three
PUBLISH receipts. The 2.5 s window separates the two MQTT directions
at 1 s. The subscriptions and loss-free workload were selected to
preserve the same quality of service (QoS) throughout these routes.

The sensor registers `to/broker` and obtains topic 1. Its downlink
subscription uses the wildcard `from/+`. The gateway acknowledges the
subscription with topic ID zero. It then registers the concrete name
`from/broker` and waits for REGACK before publishing on topic 2.
[MQTT-SN v1.2 (2013)](https://www.oasis-open.org/committees/download.php/66091/MQTT-SN_spec_v1.2.pdf)
§§5.4.10–5.4.14, 6.5–6.6 and 6.9–6.10 describe the bindings and
publication exchanges. The particular allocation of 1 and 2 is local.

| Case | What must happen on each hop |
| --- | --- |
| [QoS 0](../../../protocol/mqttsn/MqttSnRouting.test) | Receivers send no publication acknowledgment on this successful path. The MQTT-SN message ID bytes are zero. The decoded MQTT identifier value cannot establish wire-field omission. |
| [QoS 1](../../../protocol/mqttsn/MqttSnRoutingQos1.test) | PUBACK echoes the publication identifier. Each MQTT-SN PUBACK also matches the topic ID and reports acceptance. |
| [QoS 2](../../../protocol/mqttsn/MqttSnRoutingQos2.test) | PUBLISH, PUBREC, PUBREL and PUBCOMP use the same identifier in that order. Each hop can complete independently. |

For example, the uplink QoS 2 publication uses MQTT-SN message ID 3.
The gateway can choose another identifier for its MQTT publication.
The broker's PUBREC must echo that MQTT identifier.
[MQTT 3.1.1 §§2.3.1 and 4.3](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html)
allow independent identifiers and onward delivery before PUBREL.
These cases leave packet loss, duplicate suppression and reconnects open.

## What can a connectionless sensor send?

[QoS −1](../../../protocol/mqttsn/MqttSnQosMinusOne.test) exercises both
topic forms permitted by MQTT-SN §6.8. Flags `61` in hexadecimal select
predefined ID 5, mapped to `to/broker`. Flags `62` select the two-byte
name `tt`. Both datagrams carry message ID zero and reach the configured
gateway. They are the only sensor sends during 2.5 s. The sensor receives
nothing. This is an uplink-only case.

The gateway sends one MQTT CONNECT and forwards both messages at QoS 0.
The observer delivers the two payloads in order. Section 7.1 discusses
gateway connection use. The QoS mapping is an MIoT check. One sensor
cannot establish how multiple sensors share a connection.

## Which connection carried the Will?

[Queued Will](../../../protocol/mqttsn/MqttSnQueuedWill.test) uses a real
broker and gateway. The sensor requests a clean session and a Will,
the message to publish if the sensor disappears. The gateway asks
for the topic and message in sequence. The sensor supplies `status` at
QoS 1 and payload `A`, receives acceptance and stays silent.

| Event | Evidence |
| --- | --- |
| Shared connection closes | A second MQTT client starts at 500 ms with the same identifier, `gateway`. The broker sees that CONNECT before the original gateway port sends TCP FIN. |
| Sensor expires | Gateway state 7 follows active state 4 by exactly 1.5 s. The separate sensor port carries MQTT DISCONNECT and FIN. |
| Gateway recovers | A third port carries CONNECT as `gateway` within 50 ms of the configured 2 s or 2.5 s wait after the original FIN. |
| Will arrives | After acceptance, that third port carries the QoS 1 publication. The broker and observer receive it, the observer delivers A once and the gateway receives PUBACK 1 before 3.4 s. |

MQTT-SN §§6.2–6.3 and 6.14 cover the Will prompt and loss of an active
client. MQTT 3.1.1 §3.1.4 describes duplicate client identifiers. The
exact supervision interval, reconnect schedule and delayed forwarding
are MIoT behavior. The test assumes one MQTT packet per data segment
in this wired scenario. It does not inspect the internal queue.

## Reproduce the checks

The [snapshot](affected.csv) used base
`7562ede0a51724bd848aed217584ea9e4d145a71`, the unchanged
[packet helper from review 19](../19/affected.csv), workspace MIoT libraries,
OMNeT++ 6.5.0 and INET 4.8.0. All cases use General and seed set 0.
Queued Will runs twice with a 4 s cap. The other fixtures each run once
with a 3 s cap. After [building both modes](../../../../README.md#build-on-linux),
run from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/20/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 31 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Connectionless (5) | Change topic kind, short name, message ID or expected MQTT QoS, or add a third publication. |
| Will (8) | Remove takeover, move the expected loss time one picosecond either way, check the wrong FIN or publication port, change Will data, shorten the second wait or expect a different PUBACK ID. |
| Routing (18) | Change QoS in either direction at each level, alter IDs, reverse PUBREL, change a binding or payload, repeat a publication, require premature delivery or expect an extra delivery. |
