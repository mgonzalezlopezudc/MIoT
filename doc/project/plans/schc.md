# Carry IPv6 and CoAP over LoRaWAN with SCHC

A sensor sends 49 bytes of readings. Add one byte and its next report
may need a second transmission minutes later. The reason is the space
left in a LoRaWAN frame after compression and the time the device must
wait before it may transmit again.

Static Context Header Compression and fragmentation (SCHC) lets the
sensor and a gateway agree on header fields in advance. The sender
transmits a rule identifier and the bits that still vary, called the
**residue**. The receiver reconstructs the packet from its own copy of
the rules. This plan targets a single Class A device and unicast
traffic first. The [S1 and S2 examples](../../../examples/schc/README.md)
now use a configurable subset of the descriptor operations with
serialized packets and [live INET sockets](../../../examples/schc/README.md#live-ipv6-endpoints).
The [environmental sensor](../../../showcases/lorawan/environment/README.md)
compares the same reading with native and uncompressed baselines.
The [S3 example](../../../examples/schc/README.md#return-a-udp-sample-through-class-a)
returns a UDP echo in RX1 or RX2. The [S4 example](../../../examples/schc/README.md#recover-a-fragmented-uplink)
recovers fragmented uplinks, and [S5](../../../examples/schc/README.md#recover-a-fragmented-downlink)
returns a fragmented echo. CoAP compression remains proposed.

## Work through the first uplink

Use the [two-gateway network](../../../examples/lorawan/LoRaNetwork.ned)
with preconfigured sessions, EU data rate DR0, no MAC options, one
unconfirmed transmission per frame and no automatic server reply.
Choose these local values for rule 30.

| IPv6 or UDP field | Uplink value | Action |
| --- | --- | --- |
| Version, traffic class, flow label, next header, Hop Limit | 6, 0, 0, 17, 64 | Require an exact match and omit. |
| Device and application addresses | `2001:db8:1::1` and `2001:db8:1::2` | Match both 64-bit prefixes and interface identifiers. Omit them. |
| Device and application UDP ports | 61616 and 61617 | Match and omit. |
| IPv6 payload length and UDP length | 8 plus the reading length | Validate consistency before compression and recompute on receipt. |
| UDP checksum | Two bytes in network order | Transmit unchanged and verify at the destination. |

For a 12-byte reading containing consecutive bytes from `00` to `0b`,
the IPv6 packet occupies 60 bytes. The two-byte checksum is `a4 c8`.
The frame carries port 30 (`1e` in hex) and 14 application bytes
`a4 c8 00 01 02 03 04 05 06 07 08 09 0a 0b`. The port **is** the
one-byte RuleID. Duplicating it inside the payload loses a byte of
capacity and changes the decoded packet.

| Reading (B) | IPv6 packet (B) | Residue plus reading (B) | Expected SCHC decision |
| ---: | ---: | ---: | --- |
| 12 | 60 | 14 | Send on port 30. |
| 49 | 97 | 51 | Fits exactly with no options. |
| 50 | 98 | 52 | Fragment the 53-byte SCHC packet, including its RuleID. |

The frame budget is observable today. On MIoT `b0a5cf0`, a native
`PortData` probe supplied the three candidate payloads directly to the
MAC. Use [the existing configuration](../../../examples/lorawan/omnetpp.ini)
with `device[0].mac.dataRate = 0`, sensor port 30, server
`replyCount = 0` and the default 1 s start. Prefix the consecutive
reading bytes starting at zero with `a4c8`, `6860` or `682d` respectively.
Through 6 s, the first two cases each gave two gateway reports and
one sink delivery, with 1.646592 s and 2.793472 s of device airtime.
The third gave one oversize rejection, zero attempts and an unchanged
uplink counter. This probe checked the radio and MAC. The subsequent
[example](../../../examples/schc/README.md) adds compression and verifies
the reconstructed packet at the application boundary.

## Where the packet goes

```mermaid
flowchart TD
    App[UDP or CoAP sensor] --> IP[Device IPv6]
    IP --> D[Device SCHC interface]
    D --> MAC[Class A MAC]
    MAC --> A[Radio gateway A]
    MAC --> B[Radio gateway B]
    A --> NS[LoRaWAN network server]
    B --> NS
    NS --> G[SCHC gateway]
    G --> Peer[Server IPv6 and UDP or CoAP]
    Peer -. reply .-> G
    G -. queued downlink .-> NS
```

The two radio gateways forward copies. Put one logical SCHC gateway
beside the network server, after LoRaWAN duplicate handling. It owns
one reassembly context per device, direction and fragmentation rule.
Use the reverse radio path only when an uplink opens a receive window.

| Boundary | Implemented behavior and remaining work |
| --- | --- |
| [Device and server](../../../examples/schc/LiveSchcNetwork.ned) | The live example connects IPv6 hosts to SCHC over point-to-point links with configured routes. It retains the UDP/IPv4 gateway backhaul. Each device uses a distinct IPv6 source address. |
| [PortData](../../../src/miot/linklayer/lorawan/PortData.h) | Requests support an optional ID and MAC result. A server-side message carries the device address and session generation so devices can share UDP ports and starting counters. |
| [ClassAMac](../../../src/miot/linklayer/lorawan/ClassAMac.cc) | The MAC now checks the current budget after rate selection and options and reports size rejection or completion on request. Add tile deferral when no tile fits. Preserve the native oversize and queue behavior. |
| [NetworkServer](../../../src/miot/applications/lorawan/NetworkServer.cc) | An optional bounded queue accepts asynchronous application replies. The server tries each available receive window, expires stale data and discards queued replies and opportunities when the session changes. Native replies take priority. |

## Implementation sequence

### S1. Encode and decode independently

Put the rule parser, bit reader and writer, compressor and decompressor
under `src/miot/linklayer/schc/`. Follow [RFC 8724 §§5–7](https://www.rfc-editor.org/rfc/rfc8724.html#section-5)
and [§10](https://www.rfc-editor.org/rfc/rfc8724.html#section-10).
Use field identity, length, occurrence, direction, target, matching
operator and action in descriptor order. Begin with exact match or
ignore, omit or send the value, and computed lengths. Reject unsupported
actions when loading a context. Define a stable local precedence when
several rules match.

Use the recommended ports 20 for uplink fragmentation, 21 for downlink
fragmentation and 22 for uncompressed packets. The values are
recommendations. The distinct fragmentation ports and eight-bit RuleID
come from [RFC 9011 §§5.1–5.2](https://www.rfc-editor.org/rfc/rfc9011.html#section-5.1).
Reserve native port 10 for the comparison. Reject conflicting assignments.
A valid packet with no matching rule uses port 22 and its full original
bytes before any fragmentation. An unknown received SCHC rule cannot
be decoded. Keep native port delivery separate.

Use externally constructed bytes in both directions. Check the worked
example, a changed source port, inconsistent lengths, truncation,
direction reversal and a damaged checksum. Retain the UDP checksum
under [RFC 8724 §10.11](https://www.rfc-editor.org/rfc/rfc8724.html#section-10.11).
The simulated LoRaWAN integrity marker supplies no real protection.
For downlinks keep the device and application roles fixed, exchange
source and destination positions and send the Hop Limit explicitly.
Include non-byte-aligned residues and zero padding, then verify every
reconstructed field.

### S2. Deliver a UDP datagram in one uplink

Use `LiveUdp` and `LiveNoMatch` in the [example configurations](../../../examples/schc/omnetpp.ini)
for the socket versions of `Udp` and `NoMatch` below. Set `udp.checksumMode = "computed"` at both IP endpoints.
[INET's UDP serializer](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/transportlayer/udp/UdpHeaderSerializer.cc)
rejects the default declared mode and decodes zero as a disabled
checksum. Reject zero in this IPv6 profile and exercise a nonzero
incorrect checksum separately.

For `Native`, send the reading alone on port 10. For `Udp`, bind the
specified ports and addresses and send the 12-byte example at 1 s.
Require both gateway reports and one verified UDP delivery by 6 s. Record the
serialized IPv6 datagram on each side and compare addresses, ports,
lengths, checksum and bytes. A counter at the network server cannot
establish application delivery.

For `NoMatch`, change one port and use a three-byte reading so the
uncompressed 51-byte IPv6 packet fits. For `SchcTooLarge`, observe a clear
local size failure until S4 enables fragmentation. Exercise a 49-byte
reading again with two bytes of MAC options. Only 49 payload bytes
remain, so the former exact fit must be reconsidered. Derive the
current budget from the MAC. Never reuse a previous frame's limit.

### S3. Return data through a Class A opportunity

The [ten return-path checks](../../../tests/check-schc-downlinks.py)
exercise the unfragmented UDP profile below. They include two devices
and a session change. S4 adds SCHC feedback through the same Class A queue.

Retain a bounded response opportunity after validating an uplink.
Associate it with the device, session and uplink counter. Accept an
asynchronous application reply until a feasible reservation is made
or both windows close. For each candidate, include the actual frame
length, rate, gateway availability, preparation delay and return-link
serialization in the existing reservation calculation. Preserve one
reservation per opportunity and charge the downlink counter once.
Make priority between MAC commands, SCHC control and application
traffic an explicit simulation policy. Disable canned replies here.

Echo the UDP sample, vary application processing delay, and observe
RX1, RX2 and a miss at both windows. Derive each deadline from the
actual reply length. Exercise equality and one simulation tick later
with the alternate gateway disabled. A late reply may wait for a later
uplink within a declared queue lifetime. Expire it in a separate run.
Check the received sample and device identity, including two devices
using the same ports and counters. Invalidate old opportunities on
session replacement.

### S4. Recover a fragmented uplink

Use [RFC 9011 §5.6.2](https://www.rfc-editor.org/rfc/rfc9011.html#section-5.6.2)
and [RFC 8724 §8.4.3](https://www.rfc-editor.org/rfc/rfc8724.html#section-8.4.3).
In ACK-on-Error mode a **tile** is a unit of recovery. Several tiles
can travel in one frame. Use four windows of 63 ten-byte tiles, a
two-bit window number and a six-bit Fragment Compressed Number (FCN).
No datagram tag is present. Serialize fragmented transfers in each
direction for this device and gateway.

For the 50-byte reading, transmit on port 20. The first regular frame
uses one byte for window 0 and FCN 62, then five tiles starting with
the inner rule byte `1e`. Put the last three bytes only in the final
All-1 fragment with FCN 63 and the four-byte reassembly check sequence
(RCS). This is one permitted last-tile placement. Calculate the RCS
over the complete SCHC packet with the applicable padding per
[RFC 8724 §8.2.3](https://www.rfc-editor.org/rfc/rfc8724.html#section-8.2.3).
The first frame occupies 2.793472 s at DR0. At the example's 1% band
duty setting the next transmission can start no earlier than
280.3472 s for a 1 s first start. Allow 300 s for the no-loss case.
Keep the six-second single-frame observations separate.

Exercise both acknowledgment policies in the rule context, after each
window and at the end of the datagram. Use the recommended 12 h uplink
timer defaults. Label any shorter timer used to force a failure.
Budget for duty-cycle waits. For a single window with no feedback,
the initial All-1 counts as attempt one. Each timeout can send All-1
again or request an ACK until the attempt count reaches eight. The
next timeout triggers Sender-Abort
([RFC 8724 §8.4.3.1](https://www.rfc-editor.org/rfc/rfc8724.html#section-8.4.3.1)).

With a longer packet, lose all gateway copies of a middle fragment,
inspect the missing-tile bitmap and retransmit the missing tiles.
Choose an ACK request where either that request or repeating All-1
is permitted. Separately lose the final positive acknowledgment.
The receiver may already have delivered once even if the sender
eventually aborts. Check that retries cannot cause a second delivery.
Require no delivery from an incomplete packet or one that never
passes the RCS check. Exercise inactivity expiry, abort and subsequent
reuse. Distinguish an empty ACK request from a data-bearing All-0.

### S5. Recover a fragmented unicast downlink

The [six live scenarios](../../../tests/check-schc-fragmented-downlinks.py)
exercise the unicast exchange in [RFC 9011 §5.6.3](https://www.rfc-editor.org/rfc/rfc9011.html#section-5.6.3)
with ACK-Always, a one-bit window number and one-bit FCN. Each window
carries one variable-size tile. Pack at bit granularity, put at least
eight payload bits in each All-0 and include the last tile in All-1
([§5.7.1](https://www.rfc-editor.org/rfc/rfc9011.html#section-5.7.1)).
Send downlink fragments and their return control
messages on port 21. A Class A device's ACK uplink opens an opportunity
for the next fragment. Use the recommended empty frame for a dedicated
opportunity uplink. The MAC still rejects empty application requests.
A distinct opportunity request uses [a frame without a port](../../../src/miot/linklayer/lorawan/LoRaWan.cc)
and the network server exposes its opportunity even though it
emits no application payload.

After a regular fragment, withhold the next downlink through both
receive windows and observe repeated ACK uplinks up to the specified
limit. After All-1, lose the final ACK. Retain it until a downlink
fragmentation message other than an ACK request arrives on port 21.
Schedule the required opportunity uplinks using
[§5.6.3.5.1](https://www.rfc-editor.org/rfc/rfc9011.html#section-5.6.3.5.1).
With the recommended 36 h gateway inactivity timer, eight requests
and opportunity factor two, the retransmission interval is 4 h and
opportunities are 15 minutes apart. Check the gateway's request
and the repeated ACK without redelivering the datagram. Keep
LoRaWAN confirmations and SCHC acknowledgments separate in the trace.

### S6. Compare native, UDP and CoAP readings

Add [RFC 8824 §§3–5](https://www.rfc-editor.org/rfc/rfc8824.html#section-3)
rules for one CoAP POST and its response. Omit the matched version,
use the token length function `tkl` without a second length prefix and
identify repeated URI path elements by position. Set the field length
of each Uri-Path and Uri-Query element to variable even when its value
is known in advance. Preserve message ID,
token, ordered options and payload boundary. Exercise a changed path
and an unexpected option. Run the same POST with an IPv6/UDP-only
context that treats CoAP as payload, a matching combined rule and a
combined context with no match. The last sends the whole original
packet under rule 22 before fragmentation. Check the [RFC 8824 errata](https://www.rfc-editor.org/errata/rfc8824)
before adopting example bytes.

Compare native bytes, UDP, CoAP with only IPv6/UDP compression and
CoAP with full header compression. Hold application bytes, sample times,
channel conditions, rate and seeds fixed. Compare one-way delivery
first. Then enable responses and compare completion separately. Record
[CoAP retransmissions](../../../src/miot/applications/coap/CoapEndpointBase.ned),
SCHC repairs, MAC attempts, airtime, queue delay and unique deliveries.
A CoAP retry can occur before a slow Class A reply arrives. Match by
application identity across all layers. Add [energy](energy.md) only
when each radio's power accounting has been verified.

## Scope and release checks

[RFC 9011 §5.3](https://www.rfc-editor.org/rfc/rfc9011.html#section-5.3)
requires support for computing the device interface identifier and
recommends using that computation. [LiveEchoSessionIid](../../../examples/schc/README.md#derive-the-device-address-for-one-session)
uses the Figure 6 inputs for one session. Earlier examples keep their
preconfigured identifiers so their datagrams remain reproducible.
[LiveEchoRenewal](../../../examples/schc/README.md#change-the-address-after-activation)
updates the device on JoinAccept and the server on the first authenticated
uplink. It uses one provisioned replacement key. General key distribution,
multiple gateways for SCHC, roaming and device provisioning remain outside
this profile.

Section 5.6.3 requires the device to receive multicast in No-ACK mode.
The [device check](../../../tests/module/SchcMulticast.test) starts
with accepted LoRaWAN payloads, observes IPv6 bytes and watches for
feedback. The next integration step is a link service that schedules
group reception. Gateway multicast transmission is optional.

The [large-packet study](../../../examples/schc/README.md#return-a-1280-byte-ipv6-packet)
now exercises 1280-byte IPv6 in both directions, including overlapping
transfers, loss, repair and adjacent size limits. The per-packet budget
is 2520 SCHC bytes. Before extending the service, measure aggregate
storage under many concurrent sessions and compete for downlink slots. Keep the [existing LoRaWAN checks](../../../examples/lorawan/README.md)
as controls. Follow the [shared verification procedure](README.md#how-to-verify-each-implementation-change)
and retain wire bytes, per-session traces and actual application
outcomes under `out/`.
