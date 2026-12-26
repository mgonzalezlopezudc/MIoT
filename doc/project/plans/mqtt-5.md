# Implement MQTT 5.0 in MIoT

**Proposed scope.** Extend the existing TCP client and broker to run MQTT
5.0 alongside MQTT 3.1.1. First deliver a reproducible experiment in which
the subscriber keeps its session while a queued measurement expires. Then
add flow control, topic aliases, subscription policies and request/response.
Keep protocol level 4 (3.1.1) as the default for existing configurations and
the MQTT-SN gateway. Make level 5 explicit.

Use the [OASIS MQTT Version 5.0 standard of 7 March 2019][v5] for level 5
and [MQTT Version 3.1.1][v4] for level 4. Section numbers below refer to
level 5. Record the applicable statement identifiers, role, direction and
conditions with each implementation change. A selected feature set is a
simulation profile. Advertise only capabilities the broker can honor.

## Which readings survive the first outage?

Copy the workload from the [refrigerated container](../../../showcases/applications/port/omnetpp.ini)
into a separate example. The monitor goes offline at 2 s and returns at 7 s.
The existing [recorded trace](../../../showcases/applications/replay/traces.js)
places publication of the 12.0 °C spike near 3.11 s and the 4.1 °C recovery
near 5.11 s. Those are publisher events. Measure expiry from broker receipt.

| Proposed level 5 run | Session expiry | Message expiry | Expected observation after reconnect |
| --- | --- | --- | --- |
| History | 30 s | Absent | Session Present is 1. Both queued QoS 1 readings arrive. |
| Fresh only | 30 s | 3 s | Session Present is 1. The spike has expired and the recovery is still eligible. |
| Lost session | 2 s | Absent | Session Present is 0. Resubscription retrieves the retained recovery. |

Use protocol level 5 at both clients. Set the subscriber's Session Expiry
Interval on CONNECT and keep it through the orderly disconnect. Use Clean
Start on initial connection and clear it on reconnect. Keep the same client
ID and application subscription intent. Verify a QoS 1 grant and completion
of the initial 4.0 °C delivery before shutdown. Resume a present subscription
without repeating SUBSCRIBE. Issue a new SUBSCRIBE only for a new session.
Use default subscription options. Hold publication offsets, retain flags,
topic and quality of service (QoS) constant.

Measure the outage from broker disconnect to acceptance of the next
CONNECT. It must exceed 2 s and remain below 30 s for this comparison.
For each offline publication compare broker receipt time plus 3 s with
the first opportunity to forward on reconnect. Check that only the spike
has expired in Fresh only. The spike should have no outbound PUBLISH
timestamp on the broker-to-monitor connection in that run. Distinguish a
retained response to SUBSCRIBE from a queued delivery using the control trace, flags
and session outcome. Identical temperatures can result from different paths.
Verify these predictions against new level 5 traces.

## Design around the scope of each state variable

[MqttConnection::extract](../../../src/miot/applications/mqtt/MqttConnection.cc)
currently finds a complete frame in a TCP byte queue, then calls a decoder
without connection context. [MqttBroker](../../../src/miot/applications/mqtt/MqttBroker.cc)
accepts level 4 and uses Clean Session to decide whether to discard state.
[MqttSession::flush](../../../src/miot/applications/mqtt/MqttSession.cc)
assigns packet identifiers until its queue empties or identifiers run out.
Each of those decisions changes in level 5.

| Lifetime | Owner and proposed state |
| --- | --- |
| Control packet | Extend [MqttPacket.msg](../../../src/miot/applications/mqtt/MqttPacket.msg) with the selected encoding level, reason codes, ordered typed properties, separate Will properties and subscription options. Preserve absence versus explicit zero and repeated User Properties. |
| TCP connection | `MqttConnection` owns the level, phase, negotiated limits in each direction, send quota, topic alias tables, authentication exchange and keepalive. Reset them for every new connection. |
| Session | `MqttSession` owns subscriptions, queued messages, outstanding QoS exchanges, packet identifiers and the negotiated expiry interval. Preserve eligible state across reconnects. Track pending Will and disconnect deadlines independently of the closed socket. |
| Publication | Store resolved topic, payload, forwarding properties, source identity and optional absolute expiry. Encode a new outbound packet for each recipient. Recalculate remaining lifetime and choose aliases for that connection. |
| Broker | Own active connections, session lookup by client ID, retained publications by topic and shared subscription groups. Use generation numbers on scheduled work so old disconnects cannot erase a replacement session. |

Keep retained and queued copies independent. An absent Session Expiry
Interval on CONNECT defaults to zero. The session value `0xffffffff`
means no expiry. An absent Message Expiry Interval means no expiry,
whereas the same all-ones value is a finite message lifetime. For finite
intervals use checked conversion from unsigned wire seconds into simulation
time. Handle long intervals beyond the representable
run horizon without integer overflow. Define a consistent ordering for
events with the same timestamp and document any local tie-breaking rule.

## Implementation and verification sequence

### M1. Version-aware framing and packet representation

Keep a common Remaining Length reader in the [serializer](../../../src/miot/applications/mqtt/MqttPacketSerializer.cc).
For an incoming CONNECT read the protocol name and level before interpreting
the rest. For other packets supply the already selected level from the
connection. Set it on the client before receiving CONNACK. A standalone
packet capture may lack this context. Expose ambiguous bodies as raw bytes
unless the capture or caller supplies the version. Preserve existing
level 4 decoding entry points for their current callers.

Preserve the encoded length until the level is known. The current reader
accepts redundant length bytes. Level 5 requires the shortest Variable
Byte Integer (§1.5.5), including Remaining Length and Property Length.
For example, accept `00` for an empty CONNECT property list and reject
`80 00` for that same length. Repeat with the Remaining Length of PINGREQ.

Build a property table by identifier, wire type, packet, direction,
multiplicity and value constraints (§§1.5, 2 and 3). Cover all control
packet layouts, including AUTH, shortened acknowledgements, reason lists,
property lengths and binary fields. Separate incomplete TCP input from
malformed frames and protocol errors (§4.13). Enforce size limits as soon
as the prefix permits. Use independent octet vectors and split packets at
each byte. Exercise coalesced CONNECT and PUBLISH, variable-length integer
boundaries, forbidden duplicates, invalid UTF-8, illegal flags and truncated
properties. Round trips alone could preserve the same codec mistake twice.

Check CONNECT flags against the selected level. The serializer currently
rejects a Password without a User Name, and the client sets both presence
flags together. Retain the [level 4 rule][v4] (MQTT-3.1.2-22). At level 5
allow independent presence flags (§§3.1.2.8–3.1.2.9). Exercise all four
combinations, including an empty field and binary password data containing
a zero byte. Keep parsing separate from broker authentication policy.

### M2. Establish two protocol levels on one broker

Add client level selection, broker accepted levels and level-specific
workload validation to the existing NED modules. Read `cleanSession`
only for level 4. Its [current default](../../../src/miot/applications/mqtt/MqttClient.ned)
is true and must not override level 5 Clean Start or Session Expiry.
Implement CONNECT, CONNACK, DISCONNECT, assigned client IDs, server keepalive,
capability defaults and reason-specific failures (§§3.1, 3.2, 3.14 and 4.13).
Set Shared Subscription Available and Subscription Identifiers Available
to zero until M7. Omitting either property announces support (§3.2.2.3).
Check that one invalid connection leaves another operational.

For this profile, accept an empty level 5 Client ID and return a unique
Assigned Client Identifier (§§3.1.3.1 and 3.2.2.3.7). Connect two such
clients concurrently. In M3, set nonzero expiry and reconnect with the
assigned IDs and Clean Start clear. Check that the broker reserves each
ID while its disconnected session still exists.

Apply Server Keep Alive to both endpoints (§§3.1.2.10 and 3.2.2.3.14).
Request 60 s and return 10 s. On an idle connection verify a client
PINGREQ within 10 s of its last transmission. In a separate run silence
the client and check broker closure 15 s after its last received control
packet. Compare an omitted override with an explicit zero, which disables
the keep-alive mechanism. Reset the negotiated value on every reconnect.

Implement ordinary SUBSCRIBE and UNSUBSCRIBE with per-filter reason codes
in level 5 SUBACK and UNSUBACK (§§3.8–3.11). Preserve the level 4 layouts.
The [client](../../../src/miot/applications/mqtt/MqttClient.cc) currently
updates its subscription map when it sends a request. Separate application
intent, pending requests and confirmed grants. Request two new filters,
grant one at a lower QoS and refuse the other. Match the results in request
order. Verify delivery at the granted limit and no grant for the refusal.
Check mixed UNSUBACK results and malformed result counts.

Exercise retained delivery and QoS 0, 1 and 2 for connected clients.
A PUBACK or PUBREC reason code of 0x80 or greater ends the corresponding
PUBLISH exchange (§4.4). Check that a failed PUBREC releases its identifier
without producing PUBREL. Track publisher-to-broker and broker-to-subscriber
acknowledgements independently.

Use full topic names, default subscription options, a fresh session and
no message expiry for this step. Route a publication in both directions
between clients of different levels. Omit properties without a level 4
representation from the outgoing encoding. Keep one active connection per
client ID.

### M3. Separate Clean Start, Session Expiry and Will Delay

Implement the four combinations of new or resumed session and zero or
nonzero expiry (§§3.1.2, 3.1.3, 3.2 and 4.1). Handle a permitted expiry
override at disconnect, the no-expiry sentinel and a forbidden change from
zero to nonzero. Use the broker's close time as the start of the disconnected
session lifetime. Verify Session Present, stored subscriptions and unfinished
QoS state before and after the deadline. With Clean Start clear, exercise
both a surviving session and an absent one. Document and exercise the
broker policy for attempts to resume the same ID at a different level.
If Session Present is 1 and the client lacks the corresponding state, close
the connection. If it is 0 and the client continues, discard old session
state before issuing any fresh work (§3.2.2.1.1). Do not carry outstanding
identifiers, duplicate markers or queued retries across this boundary.

On a close that calls for Will publication, publish when the delay elapses
or the session ends, whichever comes first. Reconnecting to the same
session before that outcome suppresses the delayed Will. Check a fresh
session, takeover, normal disconnect and Disconnect with Will Message
separately. On session end, handle any due Will before deleting the state.
Keep a pending Will alive across loss of its socket and cancel obsolete
events when their owning state ends. Preserve the existing in-memory broker
crash model and distinguish it from a client outage.

### M4. Enforce Message Expiry and delivery recovery

Implement §3.3.2.3.3 for queued and retained values. Discard expired copies
whose onward delivery has not started. Reduce the interval forwarded to each
level 5 recipient by time spent waiting. Apply expiry before encoding for
a level 4 recipient even though its packet carries no expiry property.
Start a Will's message lifetime when the broker publishes it. Exercise
missing and zero intervals, waits one tick before, at and after expiry,
retained replacement and two recipients with different wait times. Check
that a forwarded interval never increases. Record the rounding policy as
a model choice and compare the emitted seconds with the computed time left.

Keep delivery already in progress separate from the pending queue. Apply
§4.4 on **both** endpoints. Gate `retry()` on Clean Start 0 and Session
Present 1. Resend unacknowledged QoS 1 or 2 PUBLISH and pending PUBREL
packets with their original identifiers in the required order. Set DUP
on retransmitted PUBLISH packets and preserve PUBREL's fixed flags.
Compare interrupted exchanges with a continuous connection, where no
timer-driven MQTT retransmission is allowed. Run the three outage
configurations. **M1–M4 form the first experimental milestone.**
Use default receive limits and small packets in these runs. Until M5,
restrict the scenarios to peers that need no smaller limits. Do not silently
ignore a peer's advertised limit.

### M5–M8. Extend the profile

| Step | Implementation | Observable boundary |
| --- | --- | --- |
| M5. Flow control and packet size | Apply Receive Maximum in each direction to fresh sends and replay (§4.9). Check Maximum Packet Size on the full encoding. | With quota one, a successful PUBREC alone leaves the next QoS 1 PUBLISH blocked. PUBCOMP, PUBACK or a failed PUBREC restores credit up to the cap. Continue control traffic at zero credit. Test a smaller limit on reconnect and exact size versus one byte over. |
| M6. Topic aliases | Implement directional alias limits, registration, reassignment, omitted topic and reconnect reset (§§3.1–3.3). | Compare actual encoded bytes. Reject alias zero, an unknown alias without a topic and out-of-range values. A queued publication must survive replacement of the original connection's alias map. |
| M7. Subscriptions | Add No Local, Retain As Published, Retain Handling, Subscription Identifiers and shared subscriptions (§§3.8–3.11 and 4.8). Key each shared subscription by both share name and filter. | Exercise two matching filters with the same share name. Select one session per matching shared subscription and handle ordinary matches independently. Check no retained replay on joining a share, forbidden No Local, unsubscribe and worker loss. Label round-robin selection as broker policy. |
| M8. Application exchanges | Add Response Topic, Correlation Data, Response Information and User Properties to workloads (§4.10). Model redirection and optional AUTH exchanges as separate extensions (§§4.11–4.12). | Run two overlapping requests and reverse their reply order. Verify binary correlation and a missing responder. For optional extensions check redirect limits, authentication method continuity and refusal when unsupported. |

For M5, apply the connection's send quota to both `retry()` and `flush()`.
Keep publications blocked by quota pending and recheck expiry before
starting delivery. Interrupt a connection with two unacknowledged QoS 1
publications. Resume with a new quota of one. Verify only one is replayed
before credit returns. Separately check that a pending PUBREL can progress
at zero quota.

Check size after property encoding. If a broker's outbound PUBLISH cannot
fit the recipient's Maximum Packet Size, discard that delivery and treat
the send as complete (§3.1.2.11.4, MQTT-3.1.2-25). Verify that it consumes
no credit, does not block the next message and leaves other recipients'
copies intact. Separately inject an oversized incoming packet and check
the protocol error in each direction (§4.13).

At M6 repeat the size and replay checks with aliases. Reset
each alias table on reconnect and re-encode from the full topic using
the new limits before measuring the packet.

For M7, pass the publishing Client ID into `MqttBroker::route()` and retain
it for deferred publication. Test No Local across a reconnect with the same
ID. For a shared subscription, interrupt delivery after PUBLISH and before
acknowledgement (§4.8.2). Resume QoS 2 with the chosen worker or discard
that delivery if its session ends. For QoS 1, use the permitted policy of
waiting for reconnect and reassigning on session expiry. A negative PUBACK
or PUBREC must not cause reassignment in either case.

## Delivery and compatibility

Ship `examples/mqtt5/` with the outage, slow consumer and shared-worker
scenarios. Report broker receipt, expiry cause, queue residence, session
resumption, quota stalls, bytes on each TCP stream and distinct application
deliveries. Use application sequence numbers for identity. The [current
gallery analyzer](../../../showcases/applications/port/scenario.py) uses
level 4 packet lengths that change when properties are added. Keep its
inputs unchanged.

Run level 4 byte vectors and client/broker recovery fixtures before and
after each shared-code change. Exercise the [MQTT-SN gateway](../../../src/miot/applications/mqttsn/MqttSnGateway.cc),
which uses the same session and serializer, and its broker-loss scenarios.
Compare level 5 packets with a scripted independent TCP peer in both roles.
Follow the [review workflow](../../../tests/quality/README.md#review-a-change)
and run affected fixtures in debug on OMNeT++ 6.5.0 with stock INET 4.8.0.
Compare example deliveries and wire traces in both debug and release.
Keep raw runs under `out/`. Publish the supported property and
reason-code matrix, unsupported operations and measured traces. TLS,
WebSockets, clustering and durable broker storage are separate projects.

[v5]: https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html
[v4]: https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html
