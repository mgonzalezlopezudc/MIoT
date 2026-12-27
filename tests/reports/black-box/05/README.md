# MQTT 3.1.1 recovery and delivery · 26 December 2026

**The twelve MQTT fixtures with weak claims now check the missing
observations.** The [MQTT matrix](requirements.csv) links reviewed
examples to 26 of 139 catalog entries, up from seven in [review 03](../03/README.md).
A link covers the tested case within a requirement. It does not certify
the entire clause or the protocol.

Each [independent reviewer](reviews.csv) first examined one fixture,
its test helpers and the applicable sections of the
[OASIS MQTT 3.1.1 standard of 29 October 2014](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html).
The reviewer then checked the final source and its [claims](evidence.csv).
The twelve files have twelve supported claims and three local regression
checks. Application signals and scripted peers expose MQTT fields and
deliveries. A shared decoder cannot independently verify wire encoding.

## What distinguishes a correct exchange

- **Retry before acknowledgement.** On a persistent reconnect before
  PUBREC, a client or broker sending at QoS 2 must resend PUBLISH
  with DUP set and the old identifier. After PUBREC and a first PUBREL,
  the outstanding packet is PUBREL. The [sender test](../../../protocol/mqtt/MqttQos2PublishRetry.test)
  requires a retry before accepting PUBREL from each role. The
  [broker test](../../../protocol/mqtt/MqttBrokerRecovery.test) interrupts
  the later phase as well as a separate QoS 1 exchange before PUBACK.
- **Duplicate suppression and reuse.** The [receiver test](../../../protocol/mqtt/MqttQos2Reconnect.test)
  repeats byte `41` with identifier 17 before release. After PUBCOMP,
  the same identifier carries byte `42`. The two broker sends and two
  subscriber deliveries must include one of each byte in the appropriate
  phase. Two copies of `41` would have satisfied the old delivery count.
  An identical replay cannot establish which internal state survived.
- **A full identifier space.** The [client](../../../protocol/mqtt/MqttIdentifierExhaustion.test)
  sends 65,535 outstanding QoS 1 publications. Two-byte payloads identify
  their positions. The peer checks every retry against its original
  identifier and position before releasing identifier 2. Capacity and
  the order of local subscription restoration are specific to this scenario.
- **Independent legs.** The [QoS 1](../../../protocol/mqtt/MqttQos1.test)
  and [QoS 2](../../../protocol/mqtt/MqttQos2.test) checks correlate each
  acknowledgement with the preceding packet on its own leg. The publisher
  and subscriber may use the same numeric identifier. Separate guards
  count all packets of each type because an assertion selects the first hit.
- **Evidence for silence.** The [unsubscribe test](../../../protocol/mqtt/MqttRouting.test)
  requires the broker to receive the second matching publication after
  UNSUBACK. The [retained-message test](../../../protocol/mqtt/MqttRetained.test)
  requires the late subscriber to receive SUBACK and a fresh live message.
  A disconnected observer or absent input can no longer explain the silence.
- **Session state.** The [clean connection](../../../protocol/mqtt/MqttConnect.test)
  checks the requested flag and identifier. The [restart](../../../protocol/mqtt/MqttLifecycle.test)
  and [shutdown](../../../protocol/mqtt/MqttBrokerPersistence.test) checks
  inspect Session Present alongside distinct deliveries. Crash behavior,
  the shutdown Will deadline and the [client's early handoff](../../../protocol/mqtt/MqttClientRecovery.test)
  before its peer receives PUBREC are local expectations.

## Reading the matrix

The matrix retains the 139 MQTT 3.1.1 topics from review 03. There are
26 entries with an example, 16 with related checks only, 93 without a
link and four WebSocket entries outside this TCP profile. Earlier
unchanged examples retain their original [evidence](../03/evidence.csv).
The MQTT-SN gateway exchange `mqtt-061` is a related lead for the QoS 2
receiver rule. Direct MQTT client and broker checks now illustrate that
rule. An unlinked entry may still have tests outside this mapping.

## Negative controls

Each temporary debug copy changed one stimulus, observation or expectation.
All twelve failed. The two explicit peer errors identified the missing
QoS 1 retry and changed identifier. The ten other simulations emitted
the protocol tester's failure verdict. No model file changed.

| Fixture | Change that the test rejected |
| --- | --- |
| MqttBrokerPersistence | Send Will byte `fe` instead of `ff`. |
| MqttBrokerRecovery | Ignore the retried QoS 1 PUBLISH at the scripted receiver. |
| MqttClientRecovery | Send another `43` in place of `44`. |
| MqttConnect | Ask for a persistent connection while expecting a clean one. |
| MqttIdentifierExhaustion | Expect the original identifier plus one on retry. The peer rejected index 0. |
| MqttLifecycle | Repeat `42` in place of `43`. |
| MqttQos1 | Compare PUBACK against the captured identifier plus one. |
| MqttQos2 | Expect PUBACK in the publisher's PUBCOMP step. |
| MqttQos2PublishRetry | Ignore the client's retry at its scripted receiver. |
| MqttQos2Reconnect | Reuse the identifier with the original byte `41` in place of `42`. |
| MqttRetained | Omit the live publication after the late subscription. |
| MqttRouting | Omit the second publication after unsubscribe. |

## Run results

The [full debug baseline](native.csv) at
`eaecb5860b6ad87f30d95caeff58571a5a9a7c90` passed **756 of 757 native
fixtures** before the MQTT revisions. All original MQTT fixtures passed.
Five launches collided while building shared test support. All five passed
on rerun with the library ready. Each row counts one fixture and includes
all requested runs.

Only the original stock INET truncated capture comparison failed.
The [separate PCAP change](../06/README.md) at `f6f5d5f` revised that
fixture and added a second one. Both passed focused debug and release
reruns. The baseline predates that change and the twelve MQTT revisions.

The [revised fixtures](affected.csv) passed all 12 debug and 12 release
runs against the baseline model with OMNeT++ 6.5.0 and INET 4.8.0. Each uses General, run 0, seed 0.
The fixture SHA-256 values identify the sources. The review fingerprints
also include each file's claims. All twelve fixtures use runtime checks
that remain active in release.

To repeat the focused checks, build each mode as described in the
[project guide](../../../../README.md#build-on-linux). Run from the repository root.

```bash
for mode in debug release; do
    tail -n +2 tests/reports/black-box/05/affected.csv | cut -d, -f1 | MODE="$mode" xargs -n1 tests/run-test
done
```
