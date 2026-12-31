# MQTT model profile

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [protocol features](../../protocol/mqtt/features.md), [standards](../../protocol/mqtt/standards.md)

The model provides MQTT 3.1.1 clients and broker over TCP, with actual packet bytes, QoS 0–2, topic routing, persistent sessions, retained publications, keepalive and Wills. Broker storage is in memory; crash loses its stored state. There is no CPU, disk, authentication-service, TLS, WebSocket, clustering or broker capacity model. The identifier policy accepts 1–23 ASCII alphanumeric bytes. Offline QoS 0 storage is disabled; live overlapping subscriptions produce one copy at the highest matching granted QoS capped by publication QoS. QoS 2 uses Method B.

`MqttClient` occupies an ordinary host application slot and executes an ordered XML workload. The broker optionally compares an exact username/password pair; this is a simulation admission policy over unencrypted TCP. Persistent client/broker state survives ordinary application stop/start; client crash resets local state and broker crash clears all broker state. The first accepted connection after client crash requests Clean Session true before configured persistent operation resumes.

## Simulating a refusal or processing failure

Three optional [broker settings](../../../../../src/miot/applications/mqtt/MqttBroker.ned)
select MQTT 3.1.1 behavior. Empty strings disable them. The
[broker fixture](../../../../../tests/protocol/mqtt/Mqtt311BrokerFailures.test)
uses separate topics so the reasons for closure can be exercised independently.

| Setting | Trigger and outcome |
| --- | --- |
| `silentRefusalClient311` | Select an otherwise valid CONNECT by ClientId to simulate a refusal with no applicable return code. The broker closes without CONNACK. Coded refusals retain priority. |
| `deniedPublishTopic311` | Close a connected publisher on a PUBLISH to this exact topic before routing or acknowledging the message. This policy applies to all publishers. |
| `transientFailureTopic311` | Fail the first matching inbound PUBLISH once per broker instance. Close that connection. A later connection can publish to the same topic if permitted. |

The selectors simulate an admission decision, a topic policy and a
processing fault. They do not model broker capacity. Using the same
topic for both publication settings consumes the transient fault on
the first match and leaves the denial in effect for later matches.

## Connection timing

Client keepalive measures handing a complete control packet to TCP. Broker deadlines renew only when the framer supplies a complete control packet. Keepalive zero disables this mechanism. Connection, ping-response and graceful-stop timeouts are positive configuration bounds, with five-second defaults. New accepted sockets and delayed transport indications are owned and cleaned by their application; stop timeout preserves eligible in-memory session state.

These are the implemented choices. The [coverage ledger](coverage.md) owns the executed verdicts and infrastructure limitations; this profile is not a claim of exhaustive external interoperability. No existing fingerprint/statistical baseline change is authorized or required.
