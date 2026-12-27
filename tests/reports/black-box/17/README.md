# MQTT-SN recovery and congestion · 27 December 2026

**All six cases passed in debug and release.** The client waited exactly
500 ms and 301 s after a congestion reply. When a publication identifier
was reused, the sensor delivered A then B. Counting two deliveries alone
would also have accepted A twice.

The [four fixtures](affected.csv) received [independent reviews](reviews.csv).
Four weak claims now have [three standards examples and five regression
checks](evidence.csv). The [MQTT-SN matrix](requirements.csv) carries
forward [review 16](../16/requirements.csv). The registration example
brings the number of entries with direct examples to 13 of 21. Each
example covers only the specified inputs and observations.

## How long must the client wait?

[MQTT-SN v1.2 (2013)](https://www.oasis-open.org/committees/download.php/66091/MQTT-SN_spec_v1.2.pdf)
§6.6 requires the client to pause publication to the gateway for at least
TWAIT after the gateway rejects a publication for congestion. Section 7.2,
Table 30 recommends a value greater than five minutes.

| [Congestion](../../../protocol/mqttsn/MqttSnCongestion.test) | TWAIT | Next send after receipt | Observation ends |
| --- | --- | --- | --- |
| Run 0, accelerated | 500 ms | 500 ms | 1 s |
| Run 1, within the recommendation | 301 s | 301 s | 302 s |

The clock starts when the sensor receives the congestion PUBACK for
message 1. Its next send must carry the same single byte and short topic
`tt` at quality of service (QoS) 1. The sensor then receives a successful
PUBACK for message 2. MIoT starts a new transaction with the duplicate
flag clear at exactly the boundary. A later retry would satisfy the
minimum pause but fail this local timing check. The workload has one
publication, so the test leaves other queued traffic open.

## When does an identifier become available again?

Two cases reuse an identifier under different conditions. Each requires
exactly two sensor deliveries in 2.5 seconds, first byte `41` (A) and
then byte `42` (B) in hexadecimal.

- [Completed exchange](../../../protocol/mqttsn/MqttSnClientQosTwoDuplicate.test).
  The scripted gateway repeats PUBLISH A before releasing identifier 42.
  The sensor replies with PUBREC twice. It replies to each of two PUBREL
  messages with PUBCOMP. Only then does the gateway send B under 42.
  The sensor must acknowledge B and deliver it once. MQTT-SN §§5.4.14,
  6.6 and 6.10 describe the QoS 2 flow. The receiver comparison uses
  [MQTT 3.1.1 §4.3.3](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html),
  rule MQTT-4.3.3-2. Delivery before PUBREL is MIoT's timing choice.
  The script injects duplicate arrivals without inducing packet loss.
- [Lost broker session](../../../protocol/mqttsn/MqttSnBrokerSessionLoss.test).
  The broker closes the first sensor socket on PUBREC 7, leaving that
  exchange incomplete. It reports no saved session on the replacement
  connection. The first QoS 2 subscription to `tt` on each connection
  triggers one publication. The gateway must receive A and then B under
  identifier 7. Only PUBCOMP 7 on the replacement socket completes the
  script. Repeated matching subscriptions are allowed. The test leaves
  the order between that completion and delivery of B open. Recovery
  from this injected loss is a local regression check.

## Can the old endpoint consume a topic identifier?

[Changed port](../../../protocol/mqttsn/MqttSnChangedPort.test) moves
client `same` from UDP port 1884 to 1885. The gateway observes different
source addresses in run 0 and the same address in run 1. The new owner
stays connected throughout the stale request.

| Sender | Request | Observed reply |
| --- | --- | --- |
| New owner | Register `current`, message 1 | Accepted, topic 1 |
| Old endpoint | Register `obsolete`, message 2 | DISCONNECT |
| New owner | Register `current`, message 3 | Accepted, topic 1 |
| New owner | Register `next`, message 4 | Accepted, topic 2 |

MQTT-SN §§5.4.10–5.4.11 and 6.5 specify the REGISTER and REGACK
exchange. The reply must echo the message identifier. The observed topic
numbers and stale-port behavior are MIoT choices. The two lookups check
the original binding and next allocation. They cannot detect changes to
unrelated entries.

## Reproduce the checks

The [snapshot](affected.csv) was tested on
`7562ede0a51724bd848aed217584ea9e4d145a71` with the workspace MIoT
libraries, OMNeT++ 6.5.0 and INET 4.8.0. All cases use General and seed
set 0. The QoS 2 fixtures select run 0. Port and congestion select runs
0 and 1. After [building both modes](../../../../README.md#build-on-linux),
run from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/17/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 19 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Congestion (5) | Move each configured wait one picosecond earlier or later, or accept the first publication. |
| Duplicate handling (4) | Repeat A in place of B, clear the duplicate flag, change the repeated release identifier, or expect A at the second delivery. |
| Session loss (6) | Request a clean session, repeat A, expect a second delivery of A, change the filter, invert the replacement socket check, or require the wrong completion identifier. |
| Port change (4) | Require a different address in both runs, send the stale request before takeover, or change either expected topic ID after takeover. |
