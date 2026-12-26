# Implement Lightweight M2M device management in MIoT

**Proposed scope.** Model a device that registers with a management server,
reports resource changes, sleeps between contacts and accepts a firmware
update. Start with one factory-configured client, one server and CoAP over
UDP. Add modeled DTLS, Queue Mode, firmware transfer and client-initiated
bootstrap in stages. Use the existing IPv6 and radio models. No new routing
protocol or MAC is required.

Target the approved OMA Lightweight Machine to Machine (LwM2M) 1.2.2
[Core][core] and [Transport Bindings][transport] specifications of 13 June
2024. The protocol version sent at registration is `1.2`. Object versions
are independent. Pin each object definition and record its supported
resources and operations. This is a bounded simulation profile.

## Queue Mode experiment at L5

Send a command while a device is asleep. Can the server deliver the command
at the next contact before the registration expires?

```mermaid
sequenceDiagram
    participant D as Device
    participant M as Management server
    D->>M: POST /rd?ep=node7&lt=300&lwm2m=1.2&b=U&Q
    M-->>D: 2.01 Created, Location-Path segments "rd", "a7"
    M->>D: GET /3/0/0
    D-->>M: 2.05 Content, manufacturer name
    Note over D: Device goes offline
    Note over M: Queue a second Read
    Note over D: Device wakes
    D->>M: Confirmable POST /rd/a7
    M-->>D: 2.04 Changed
    M->>D: GET /3/0/0
    D-->>M: 2.05 Content, manufacturer name
```

The example omits the registration link payload and transport setup.
The server chooses the location. The client must retain its path segments.
Enable the optional Manufacturer resource at `/3/0/0` (Device object 3,
instance 0, resource 0) in the factory configuration for all three runs.
The LwM2M client sends the registration as a CoAP requester and then
answers the server's Read as a CoAP resource server.

Compare three runs with the same 300 s registration lifetime. Use a
stationary device with no address change and no unrelated reporting.
Use server acceptance of registration as time zero for the comparison.
Queue the second Read at the same offset in all runs. Schedule the local
wake alarm relative to the client's receipt of Created and measure the
actual Update arrival at the server.

| Run | Stimulus | Expected result |
| --- | --- | --- |
| Always reachable | Omit `Q`. Request the second Read at 120 s. | Send immediately and complete it while registered. |
| Timely wake | Include `Q`. Request at 120 s, wake at 180 s. | Wait for the Update, then send the Read to the current endpoint. |
| Expired | Include `Q`. Request at 120 s and deliberately miss every refresh. At 330 s inject an Update from a peer unaware of expiry. | Return 4.04 Not Found. Require a new Register and report the old queued command as expired under the chosen queue policy. |

In the two Queue Mode runs, use the [CoAP defaults](../../../src/miot/applications/coap/CoapEndpointBase.ned)
and verify that the initial Read finishes promptly. The default maximum
transmit wait is 2 s × (2⁵ − 1) × 1.5 = 93 s. For this experiment the
client waits that long after its last transmission and the server infers
offline status after 93 s without client traffic. Check that the last
initial exchange ends before 27 s. Otherwise the 120 s request might fall
inside the awake window. Use independent local timers and packet arrivals.
The server cannot inspect the client's sleep state directly. Measure
registration acceptance at the server, the last actual contact, command
enqueue time, first downlink transmission and final response. A scheduled
wakeup alone provides no evidence that the server learned of it.

## Architecture and reuse

Add `src/miot/applications/lwm2m/` in MIoT, built against stock INET 4.8.0
and OMNeT++ 6.5.0. Keep management state in the new application and
exchange reliability in CoAP.

| Proposed component | Responsibility |
| --- | --- |
| LwM2mEndpoint | Derive from [CoapEndpointBase](../../../src/miot/applications/coap/CoapEndpointBase.h). Submit outbound operations, match responses and handle inbound requests on the same local endpoint. Preserve token, message ID, peer and DTLS association semantics. |
| LwM2mClient | Own object instances, server accounts, registration locations, per-server attributes, observations, wake schedule and firmware state. |
| LwM2mServer | Own registration records, per-client downlink queues and pending operations. Resolve a current registration before sending a management command. |
| LwM2mBootstrapServer | Provision accounts through bootstrap operations and finish the sequence independently of the management server. |
| Object registry and codecs | Map numeric paths to typed values, multiplicity, access rules, operations and object versions. Validate an entire write before exposing its effects. |

[CoapClient](../../../src/miot/applications/coap/CoapClient.h) and
[CoapServer](../../../src/miot/applications/coap/CoapServer.h) currently
own separate Observe and block-transfer state. Extract only the reusable
request, observation and transfer handlers needed by both roles. Preserve
the existing workload applications and their socket bindings. Demonstrate
a request in each direction on one endpoint before adding LwM2M timers.
A second application listening on a different port would hide errors in
peer matching and command delivery.

Use the [CoAP over DTLS composition](../../../src/miot/applications/coapdtls/CoapDtlsClient.ned)
as a pattern for both roles. Have the management server listen for DTLS
and keep the accepted peer's session ID with the registration. Pass that
peer explicitly on reverse requests. Address-only lookup in
[`resolveDtlsPeerSession()`](../../../src/miot/applications/coap/CoapEndpointBase.cc)
can open an outgoing association because its lookup covers client-initiated
sessions. Verify that a reverse Read uses the original association.

Keep the account, registration and transport lifetimes separate. In NoSec
mode an IP address change requires a new Register (Transport §6.4.3).
In the DTLS profile without connection IDs, re-establish lost associations
and verify the account before accepting an Update for a live registration.
Reject operations on the retired association. MIoT's [DTLS
format](../../../INTEGRATION.md) models protocol overhead with visible
bytes. No real credentials, authentication or firmware execution are needed.

## Implementation sequence

### L1. Endpoint, object model and factory settings

Implement the bidirectional endpoint and typed object registry. Configure
Security (0), Server (1) and Device (3) from local data. Match Security and
Server instances by Short Server ID. Keep bootstrap credentials separate.
Use Core §§6.1, 7, 8 and Appendix E. Validate paths, type ranges, instance
multiplicity, mandatory resources and access rights. Deny management access
to Security object contents and omit them from registration.

Add plain text, opaque bytes, CoRE Link Format and SenML CBOR for the
selected operations (Core §7.5, [RFC 8428][senml] and [RFC 8949][cbor]).
Verify content negotiation, numeric identifiers, binary zero bytes and
malformed records with independent byte examples. Core §7.5 requires a
full server to support the remaining formats too. This profile omits
TLV, legacy LwM2M JSON, plain CBOR, LwM2M CBOR and SenML JSON.
Defer composite methods until the [CoAP method set](../../../src/miot/applications/coap/CoapHeader.msg)
and payload codecs support them.

### L2. Register, refresh and deregister

Implement Core §6.2 and Transport §§6.4.3 and 6.7. Parse endpoint name,
lifetime in seconds, version, binding and the advertised object links.
Use always-reachable clients until L5 adds the `Q` flag and its behavior.
Queue Mode support is mandatory for servers and recommended for clients
(Transport §6.5). L2 alone therefore covers only part of the server binding.
Keep the transmitted lifetime consistent with Server resource `/1/x/1`,
where `x` identifies the account's instance. Return a Location-Path under
`/rd`. Send POST updates and DELETE requests to that location.
Schedule refresh before expiry with a configurable local margin. Send
an empty Update for a pure refresh. When registration parameters change,
send only the changed parameters (Core §6.2.2). A changed object list
requires the complete current list. After Create and Delete in L3, check
that unchanged instances remain registered and removed ones disappear.

Keep a registration generation per server and endpoint. Remove the record
on expiry or successful De-register. Reject a subsequent Update to the
expired location and require a fresh registration. Verify that delayed
callbacks from the former registration cannot remove its replacement.
Check duplicate requests, a lost Created response, renewal just before and
after expiry and restart with a stale location. Reject an incompatible
protocol version with 4.12 Precondition Failed. Accept a valid registration
containing an unfamiliar external object (Core §6.2.1). Check 2.04 for
Update and 2.02 for De-register. Exercise retry handling after a lost
response separately from rejection of an unknown location.

### L3. Manage resources and establish a modeled secure binding

Map Read, Discover, Write, Write-Attributes, Execute, Create and Delete to
their permitted targets (Core §6.3, Transport §§6.4.4 and 6.7). Distinguish
replacement from partial update. Use a local test object with multiple
instances, a writable value and an executable operation. Document its
schema separately from the OMA objects. Add Access Control (2) when
introducing a second server. Test denied requests, a duplicate Execute,
mixed valid and invalid writes, instance deletion and an operation on the
wrong path depth. Use separate CoAP message IDs for two deliberate
executions. Replay the first confirmable request byte for byte from the
same peer within its duplicate lifetime. Verify that only two executions
reach the object.

Check dispatch with the same method at different path depths. POST to an
object creates an instance, POST to an instance partially updates it and
POST to an executable resource invokes it. Verify the assigned instance
ID in the Created response when the server omits it from the request.
Use PUT for replacement.
For Write-Attributes, send PUT with `pmin=10` in Uri-Query and no payload,
then unset it with a bare `pmin`. Use GET with Accept set to
`application/link-format` to discover the change. Check 4.06 for an
unsupported Read format and 4.15 for an unsupported Write format.

Repeat registration and a reverse Read over modeled pre-shared-key DTLS
(Transport §5.2). Verify handshake completion, peer identity, association
reuse, loss and re-establishment. An empty ACK terminates retransmission of
a confirmable message. Only a matching operation response completes a Read.
Use [the existing delayed-response walkthrough](../../src/developers-guide/ch-coap.rst)
to check the distinction. **L1–L3 deliver the first managed device.**

### L4–L7. Model the device lifecycle

| Step | Implementation | Evidence required |
| --- | --- | --- |
| L4. Reporting | Apply Core §§6.4 and 7.3 and Transport §6.4.5. Implement Observe, Notify, cancellation and Send. Resolve inherited per-server minimum and maximum periods, thresholds and step changes. Keep application triggers separate from [CoAP Observe][observe] ordering. | Replay a numeric trace with a crossing inside the minimum period, a stable maximum-period interval and a return across the threshold. Compare sample times, notification transmissions and accepted values. Cancel one of two observers. |
| L5. Queue Mode | Implement the registration flag, offline behavior, confirmable Update on wake and per-client pending operations (Transport §6.5). Keep the registration timer running during sleep. | Run the three contact scenarios. Show that the server waits during known offline time. Exercise a lost wakeup, an operation already in flight, a full queue, expired registration and a replacement endpoint. Never send obsolete commands to a different device. |
| L6. Firmware Update | Implement Object 5 from Core Appendix E.6. Start with Package URI and [Block2][blocks] pull from a separate CoAP resource. Add Block1 push through Package, then Update execution, modeled installation, reboot and Update Result. | Track Idle, Downloading, Downloaded and Updating independently of block acknowledgements. Interrupt transfer, change the representation, exhaust storage, cancel where supported and inject installation failure. Verify result and reported version after restart. |
| L7. Bootstrap | Implement client-initiated Bootstrap-Request, permitted Delete, Write, Read and Discover operations and Bootstrap-Finish (Core §6.1, Transport §§5.2 and 6.4.2). Validate account consistency before normal registration. | Start with only bootstrap information, provision the management account and capture the first registration. Repeat with mismatched IDs, missing credentials, interrupted writes, unauthorized operations and invalid Finish. Check that incomplete accounts cannot enter normal service. |

#### Check reporting across registrations

Declare an internal battery in Available Power Sources (value 1)
and enable the optional Battery Level resource at `/3/0/9`. Set the
minimum reporting period to 10 s and the maximum to 60 s. After the initial
notification at time zero, change the battery level at 3 s and hold it
steady. With no threshold or evaluation delay, expect the deferred
notification at 10 s and the next at 70 s. Record client send time
separately from server arrival. Repeat with a zero maximum period and
with a maximum below the minimum. Neither should force a periodic report.

Observe the battery from two authorized server accounts. Cancel one
observation while the other continues. Separately, delete an observed
test object instance and verify termination of its observation.
Preserve observations through a normal registration Update.
Remove them on registration expiry or De-register. If the client loses
observation state, it must register again. On a new Register, have the
server reissue the observations it still wants (Core §6.4.1).

Test Send independently with no observation. POST SenML CBOR to `/dp`
with its Content-Format. Include only readable resources in registered
instances for which that server has Read access. Check that the client
omits unauthorized values and honors Mute Send (Core §6.4.6).

#### Separate the awake interval from request timeout

Queue two commands. Delay the first response after an empty ACK
and check that the server waits for the response before sending the second
command. Drop all ACKs and responses in a separate run to exhaust retries.
After an empty ACK, withhold only the separate response and check for a
request timeout without further request retransmissions. Report each
failure to the application. The current CoAP endpoint uses the exchange
lifetime for pending requests. With the defaults this is 45 s of maximum
transmit span plus twice 100 s of maximum latency plus 2 s of processing
delay, or 247 s. In these timeout runs, keep the registration valid and
the simulation running past the request deadline.

Derive the default awake interval from CoAP's `MAX_TRANSMIT_WAIT`
and document the reference event. Transport §6.5 recommends waiting at
least that long after the last client transmission absent an application
profile. Label shorter windows, queue limits, replacement and discard
policies as experiment choices. Application unreachability alone does not
establish radio sleep or energy savings.

#### Verify state after a failed change

For L6, reuse the [firmware workload](../../../showcases/applications/firmware/README.md)
as the transfer baseline. Advertise pull only in `/5/0/9` until push is also
available. Reset Update Result to 0 at the start of download and update.
Accept Execute on `/5/0/2` only in Downloaded. For immediate installation,
check Updating followed by Idle and result 1 on success. Contrast an
integrity failure (Idle, result 5) with an installation failure (result 8).
Write an empty Package URI to reset to Idle and result 0. Declare which
simulated data survive reboot and verify the next registration and version.

For L7, withhold Bootstrap-Finish until the exchange lifetime expires.
In a separate run, send it with the accounts still inconsistent.
Verify that the client retains the
previous bootstrap account values after failure and can use that account
to try again. On success, deleting a management account during bootstrap
must also end its registration at the client (Core §6.1).

## Completion criteria

Ship `examples/lwm2m/` with factory, reporting, sleepy, firmware and
bootstrap configurations. Include a resource and content-format matrix,
message traces and an explanation of simulated time costs. Keep raw runs
under `out/`. Report queue wait, on-wire delay, retries, unique operation
outcomes and radio frames separately. Correlate by account, endpoint,
registration generation and operation ID.

Use independent scripted CoAP peers for both roles, then paired applications
over UDP, modeled DTLS and 6LoWPAN. Follow the [test review workflow](../../../tests/quality/README.md#review-a-change)
for each affected fixture and claim. Run CoAP and DTLS fixtures in debug,
compare new example outcomes in both builds and check the existing
firmware gallery in release. Defer HTTP,
SMS, MQTT bindings, OSCORE, smartcard provisioning and full format
coverage. The [MQTT 5.0 plan](mqtt-5.md) can proceed independently.

[core]: https://www.openmobilealliance.org/release/LightweightM2M/V1_2_2-20240613-A/HTML-Version/OMA-TS-LightweightM2M_Core-V1_2_2-20240613-A.html
[transport]: https://www.openmobilealliance.org/release/LightweightM2M/V1_2_2-20240613-A/HTML-Version/OMA-TS-LightweightM2M_Transport-V1_2_2-20240613-A.html
[senml]: https://www.rfc-editor.org/rfc/rfc8428.html
[cbor]: https://www.rfc-editor.org/rfc/rfc8949.html
[observe]: https://www.rfc-editor.org/rfc/rfc7641.html
[blocks]: https://www.rfc-editor.org/rfc/rfc7959.html
