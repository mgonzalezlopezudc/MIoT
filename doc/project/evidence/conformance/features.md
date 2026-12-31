# From a protocol feature to its implementation

Start with the peer that makes the decision. For example, an MQTT receiver
advertises its limit, but the sender determines which publications leave
the queue. An encoded property demonstrates the first step. To assess the
second, vary the limit and withhold the acknowledgements that return
credit. Check the sender before transport delays can conceal an early send.

The tables below connect the [live profiles](depth.md) to their registered
topics and to the next questions for the model. The implementation links
are starting points for inspection. Use the [profile assessment](campaigns/assessment-61/README.md)
and [subsequent review](../../../../tests/reports/black-box/66/README.md)
for observations at specific revisions.

## Application protocols

| Profile | Features and references | Where to inspect and what to distinguish |
| --- | --- | --- |
| [CoAP](../protocol/coap/features.md) | [Messaging and resources](../standard/rfc/rfc7252/catalog.md), [Observe](../standard/rfc/rfc7641/catalog.md), [block transfer](../standard/rfc/rfc7959/catalog.md) and [Request-Tag](../standard/rfc/rfc9175/catalog.md) | In the [endpoints and proxy](../../../../src/miot/applications/coap/), separate duplicate detection by Message ID from response correlation by token. Repeat association-sensitive checks over DTLS. |
| [MQTT 3.1.1](../protocol/mqtt/features.md) | [Admission, routing, QoS, delivery retry and session state](../standard/oasis/mqtt-3.1.1/catalog.md) | The [broker controls](../model/mqtt/conformance.md#simulating-a-refusal-or-processing-failure) distinguish connection refusal, topic denial after admission and a one-shot failure on an incoming PUBLISH. Compare the publisher and subscriber streams. |
| MQTT 5.0 | [CONNECT and CONNACK properties, subscriptions, alias lifetime, expiry, send quota and recovery](../standard/oasis/mqtt-5.0/catalog.md) | Trace [connection limits](../../../../src/miot/applications/mqtt/MqttConnection.h) and [session state](../../../../src/miot/applications/mqtt/MqttSession.h) across reconnect. Use the [statement inventory](mqtt5.csv) to separate the two sending roles and distinguish authentication at admission from later re-authentication. |
| [MQTT-SN](../protocol/mqttsn/features.md) | [Gateway discovery, topic registration, delivery, sleep and retry](../standard/ibm/mqtt-sn-v1.2/catalog.md) | At the [sensor and gateway](../../../../src/miot/applications/mqttsn/), trace which gateway issued a late acknowledgement while the sensor changes sleep state. |
| LwM2M | [Core operations](../standard/oma/lwm2m-1.2.2-core/catalog.md), [UDP transport](../standard/oma/lwm2m-1.2.2-transport/catalog.md) and [SenML](../standard/rfc/rfc8428/catalog.md) | Follow the registration location from the [server](../../../../src/miot/applications/lwm2m/LwM2mServer.cc) into the [client](../../../../src/miot/applications/lwm2m/LwM2mClient.cc) update. Check that the [encoded values](../../../../src/miot/applications/lwm2m/Senml.cc) reach a management peer intact. |

## Transport and routing

| Profile | Features and references | Where to inspect and what to distinguish |
| --- | --- | --- |
| [DTLS](../protocol/dtls/features.md) | [1.2 flights](../standard/rfc/rfc6347/catalog.md), [1.3 records and handshake](../standard/rfc/rfc9147/catalog.md) and [extensions](../standard/rfc/rfc9147/extensions.md) | The [legacy handshake](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) preserves the complete initial suite list after HelloVerifyRequest, including a dual client’s DTLS 1.3 suites. In the [association](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc), distinguish late fragments from a previous exchange. |
| [IPv6 and 6LoWPAN](../protocol/6lowpan/features.md) | [Compression](../standard/rfc/rfc6282/catalog.md), [registration](../standard/rfc/rfc8505/catalog.md), [forwarding](../standard/rfc/rfc8930/catalog.md) and [recovery](../standard/rfc/rfc8931/catalog.md) | Compare [reported authority keys](../../../../tests/protocol/6lowpan/Rfc8505RegistrationIndex.test) with the requested addresses and [radio tags](../../../../tests/protocol/6lowpan/Rfc8930ForwardTags.test) with a reference stream. Separate [IPv6 and adaptation decisions](#ipv6-and-adaptation-decisions). |
| RPL | [Graph advertisements, solicitation, route installation and counters](../standard/rfc/rfc6550/catalog.md), [route removal](../standard/rfc/rfc9009/catalog.md) and [compressed headers](../standard/rfc/rfc8138/catalog.md) | Compare [parent eligibility and selection](../../../../src/miot/routing/rpl/Rpl.cc) with the actual [forwarding path](../../../../src/miot/routing/rpl/RplData.cc). A valid advertisement alone establishes neither. |

## Radio and scheduling

| Profile | Features and references | Where to inspect and what to distinguish |
| --- | --- | --- |
| [IEEE 802.15.4](../protocol/ieee802154/features.md) | [Service primitives, frames, channel access, acknowledgements and retries](../standard/ieee/802.15.4-2024/catalog.md) | For MLME-SET on `macEbHeaderIeList`, the [request](../../../../src/miot/linklayer/ieee802154/Ieee802154MacGetRequest.h) can select an existing entry’s content with the zero-based `headerIeContentIndex`. Omitting the index replaces the entire list. An out-of-range index yields INVALID_INDEX. |
| TSCH and 6TiSCH | [Slotframe and channel selection](../standard/ieee/802.15.4-2024/catalog.md#tsch-hopping-formula), [6P transactions](../standard/rfc/rfc8480/catalog.md), [scheduling](../standard/rfc/rfc9033/catalog.md) and [join information](../standard/rfc/rfc9032/catalog.md) | Compare [MAC cell selection](../../../../src/miot/linklayer/ieee802154/Ieee802154Tsch.cc) with [negotiation](../../../../src/miot/linklayer/sixtisch/SixTop.cc). Follow both schedules through loss of the final confirmation, timeout and late arrival. |
| Bluetooth LE | [Advertising, channel selection, supervision and L2CAP signaling](../standard/bluetooth/core-5.4/catalog.md) | Correlate pending responses with [credit channel state](../../../../src/miot/applications/ble/BleCredit.cc). Distinguish an explicit disconnect from loss of supervision during reconfiguration. |
| LoRaWAN | [Frame direction, counters, commands, acknowledgement and receive timing](../standard/lora-alliance/ts001-1.0.4/catalog.md) | Compare the [server's choice](../../../../src/miot/applications/lorawan/NetworkServer.cc) with the [device's listening window](../../../../src/miot/linklayer/lorawan/ClassAMac.cc). Include an adjacent time beyond the window. |
| HaLow | [Restricted access group membership](../standard/ieee/802.11-2024/catalog.md#s1g-raw-group) | The [window scheduler](../../../../src/miot/linklayer/halow/HalowRaw.cc) distinguishes page and range membership. Schedule encoding, capability exchange and slot timing require separate observations. |

## Additional editions and the TLS update

The [edition decisions](campaigns/assessment-61/editions.csv) select eleven
additions and one update. Follow each edition to its selected statements, then compare the
[implementation review](inspection.md) with the proposed observations below.
The [reading guide](README.md#static-inspection) explains which gaps need
a profile decision before a test can establish a verdict.

| Edition and feature | Decision to isolate |
| --- | --- |
| [RFC 8724 §§7–8](../standard/rfc/rfc8724/catalog.md) · SCHC | Hold the compression rule fixed while losing a fragment. Compare sender and receiver state for repair, sender abort and receiver abort. Inspect [rule matching](../../../../src/miot/linklayer/schc/Rule30.cc) separately from [reassembly](../../../../src/miot/linklayer/schc/SchcLive.cc). |
| [RFC 9011 §§5.1–5.6](../standard/rfc/rfc9011/catalog.md) · SCHC over LoRaWAN | Check port and rule selection, padding and the [uplink](../../../../src/miot/linklayer/schc/UplinkFragment.cc) and [downlink](../../../../src/miot/linklayer/schc/DownlinkFragment.h) modes independently. Compare the [Figure 6 identifier](../../../../tests/unit/SchcSessionIid.test) with the [live echo](../../../../examples/schc/README.md#derive-the-device-address-for-one-session). Trace [session renewal](../../../../tests/check-schc-renewal.py) separately from [multicast reception](../../../../tests/module/SchcMulticast.test) at the device input. |
| [RFC 9146 §§3–6](../standard/rfc/rfc9146/catalog.md) · DTLS 1.2 | Offer different connection identifier lengths in the two directions, including zero. Compare [negotiation](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) with the [record header](../../../../src/miot/transportlayer/dtls/Dtls12Record.cc) and check a subsequent address change separately. |
| [RFC 9846 §1.2](../standard/rfc/rfc9846/catalog.md) · TLS 1.3 update | Preserve the [RFC 8446 assessment](../standard/rfc/rfc8446/catalog.md). For §4.7.3, distinguish a new update request before the peer responds from retransmission of an existing DTLS flight. Review certificate requests, tickets, usage limits and alerts separately. |
| [RFC 9176 §§5–6](../standard/rfc/rfc9176/catalog.md) · resource directory | The [reviewed example](../../../../tests/reports/black-box/67/README.md) covers rebasing and attribute replacement. At the [directory](../../../../src/miot/applications/coap/CoapResourceDirectory.cc), compare lookup after renewal with lookup after expiry or deletion. Keep a second endpoint with a similar resource as a control. |
| [RFC 6206 §4.2](../standard/rfc/rfc6206/catalog.md) · Trickle | Vary the number of consistent advertisements around the redundancy threshold. Compare interval growth and reset on an inconsistency at the minimum interval and above it. |
| [RFC 6552 §§4.1–4.2](../standard/rfc/rfc6552/catalog.md) · Objective Function Zero | The [rank example](../../../../tests/reports/black-box/68/README.md) varies the relay factor. Add a feasible backup and withdraw the preferred parent. Measure rank, eligibility and the next hop separately and identify local tie breaking. |
| [RFC 6554 §§3–4](../standard/rfc/rfc6554/catalog.md) · source routing | Extend the [relay checks](../../../../tests/reports/black-box/68/README.md) to unequal suffix widths and observe Segments Left at every hop. A final receipt can conceal an incorrect path. |
| [RFC 6719 §3.2.2](../standard/rfc/rfc6719/catalog.md) · hysteresis | Keep the current parent eligible. Compare the cost improvement immediately below, at and above the configured switching threshold. Repeat with the current parent ineligible. |
| [RFC 9031 §§8.1 and 8.4](../standard/rfc/rfc9031/catalog.md) · 6TiSCH enrollment | Trace the request, response and installed context at the [joining device and registrar](../../../../src/miot/applications/cojp/CojpEndpoint.cc). Separate successful admission from receipt of join information in a beacon. |
| [RFC 7668 §§3.1–3.2.4](../standard/rfc/rfc7668/catalog.md) · IPv6 over Bluetooth LE | Establish the channel first. Then compare address formation, neighbor discovery and the [adapter's header compression](../../../../src/miot/linklayer/ble/BleNetworkAdapter.cc) using distinct peer addresses. |
| [RP002-1.0.4](../standard/lora-alliance/rp002-1.0.4/catalog.md) · EU863–870 | Use §§2.4.2–3 and 2.4.7, Table 14. Vary uplink rate and RX1 offset independently and record frequency and data rate at both peers. Check RX2 defaults separately from negotiated settings. |

## Dependencies

The [scope table](../standard/scope.md) identifies which parts of each
dependency matter to MIoT. Each catalog links to the corresponding code
inspection and a proposed observation. When another component provides
a service, check what MIoT passes to it and what MIoT assumes on return.

| Boundary | What to distinguish |
| --- | --- |
| LwM2M payload | [CBOR](../standard/rfc/rfc8949/catalog.md) defines how to read an item. [CDDL](../standard/rfc/rfc8610/catalog.md) describes the shape of the data. A well-formed empty array still falls outside the informative SenML pack schema in [RFC 8428](../standard/rfc/rfc8428/sources.csv) §11. |
| Application transport | Compare [UDP datagram boundaries](../standard/rfc/rfc768/catalog.md) with [sizing and congestion guidance](../standard/rfc/rfc8085/catalog.md). For MQTT, vary [TCP stream segmentation](../standard/rfc/rfc9293/catalog.md) while keeping the application bytes identical. |
| IPv6 adaptation | Separate [ICMPv6 error handling](../standard/rfc/rfc4443/catalog.md), [neighbor discovery](../standard/rfc/rfc4861/catalog.md) and [address configuration](../standard/rfc/rfc4862/catalog.md). Apply the 6LoWPAN registration rules where they change the base procedure. |
| DTLS | Compare the modeled [suite identifiers](../standard/rfc/rfc5288/catalog.md) and [group signaling](../standard/rfc/rfc8422/catalog.md) with the [constrained device profile](../standard/rfc/rfc7925/catalog.md). The [deployment guidance](../standard/rfc/rfc9325/catalog.md) gives context for version policy. Simulated exchanges cannot establish deployment security. |
| IEEE 802.15.4 | Use the [IEEE 802 group bit](../standard/ieee/802-2024/catalog.md) to classify a destination before checking the MAC receive policy. An all-ones destination alone cannot distinguish group reception from broadcast reception. |

## Conditional editions

Of the 22 [conditional RFCs](../standard/scope.md), 12 have an applicable
path in an example or a test. The other ten remain inactive for the
profiles inspected. For instance, the SCHC rules in Rule30 end at the
UDP checksum. Carrying a CoAP payload in that datagram does not require
the CoAP header compression rules of RFC 8824.

| Configuration or input | Applicable behavior and limits |
| --- | --- |
| [GroupGet](../../../../examples/coap/omnetpp.ini) | [Group CoAP](inspection.md#rfc7390) uses Non-confirmable requests. Observe suppression and randomized response delay at each server. |
| [BorderMdns](../../../../examples/thread/border.ini) | [Multicast DNS](inspection.md#rfc6762) carries [service discovery](inspection.md#rfc6763). A PTR answer identifies an instance. Its SRV record gives the target and port. The selected browser expects one bundled answer. |
| [NonStoring and MulticastFlood](../../../../examples/rpl/omnetpp.ini) | Inspect the [RPL option](inspection.md#rfc6553) on the unicast path. The [multicast path](inspection.md#rfc7731) identifies the seed by source address and remembers sequence numbers for a limited time. |
| [Bootstrap](../../../../examples/sixtisch/omnetpp.ini) and [Join](../../../../examples/sixtisch/join.ini) | The [single shared cell](inspection.md#rfc8180) precedes adaptive scheduling. Inspect the [OSCORE option](inspection.md#rfc8613) in the join request separately from admission. |
| [Legacy and LegacyReconnect](../../../../examples/dtls/omnetpp.ini) | Separate the [PSK identity](inspection.md#rfc4279), [suite identifier](inspection.md#rfc5487), [ticket exchange](inspection.md#rfc5077) and [initial renegotiation signal](inspection.md#rfc5746). |
| [Padded ClientHello](../../../../tests/protocol/dtls/Rfc9147HalfOpenLimit.test) | A test tap supplies [padding](inspection.md#rfc7685). This selects the server's handling of the extension without demonstrating that the client generates it. |

The nine RFC exclusions remain in effect. The [IEEE family survey](../protocol/ieee802154/standards.md#family)
selects the 2024 base, leaving the two 2026 amendments outside the profile.
Five earlier base editions and the 2007 amendment supply historical context.

## IPv6 and adaptation decisions

The [IPv6 UDP sender](../../../../src/miot/applications/udp/AssuredIpv6UdpApp.ned)
applies a conservative reassembly bound to every send to its one
configured destination. Set `assuredReassemblySize` to the largest
original IPv6 packet the destination can reassemble. It defaults to
1500 bytes. The application adds 48 bytes for ordinary IPv6 and UDP
headers. A larger packet triggers `packetSuppressed` with its proposed
size, even on a path that could have carried it intact. The policy
assumes no extension headers and performs no path MTU discovery.
Existing applications keep their own sending policies.

The [adaptation layer](../../../../src/miot/linklayer/lowpan/LowpanLayer.ned)
can retry an already admitted datagram with smaller fragments. With
native selective recovery enabled, set `recoveryRetryFragmentSize`
between the minimum fragment size and the optimum, excluding the
optimum. Zero disables this option. A nonzero value makes the source
request an acknowledgement for the first fragment before continuing
with its configured window. If that first fragment exhausts its attempts
without credit, the source can reset the original transfer and restart
once with a new tag. The new partition must fit at most 32 sequences.
The source retains the original deadline and needs room for the reset
and the additional record. [Review 73](../../../../tests/reports/black-box/73/README.md)
compares both successful retries and the low-memory case.

### Legacy HC1 simulations

The default compression mode remains IPHC. [RFC 6282 §2](https://www.rfc-editor.org/rfc/rfc6282.html#section-2)
allows legacy decompression and recommends against sending HC1 in new
implementations. To reproduce a legacy exchange, configure both peers
with `headerCompression = "hc1"`. The [codec](../../../../src/miot/linklayer/lowpan/LowpanLayer.cc)
compresses a UDP datagram that fits one frame with zero Traffic Class
and Flow Label. It carries Hop Limit after the encoding byte, as
specified by [RFC 4944 §10.3.1](../standard/rfc/rfc4944/catalog.md).
The source and destination may each carry an inline prefix or interface
identifier. Derivation of the identifier requires an extended link
address. Other outbound packets use uncompressed IPv6. This profile
does not decode HC2. [Review 74](../../../../tests/reports/black-box/74/README.md)
shows which address encodings and fallback were exercised.

### Conditions for the remaining features

* [RFC 6282 §4.3.2](../standard/rfc/rfc6282/catalog.md) requires
  upper-layer authorization for checksum elision and an additional
  integrity check. The current [codec](../../../../src/miot/linklayer/lowpan/LowpanUdpNhcCodec.cc)
  carries the checksum inline. The [receiver check](../../../../tests/module/LowpanHeaderInput.test)
  exercises rejection when that protection is absent. A future elision
  path must verify the original checksum and drop failures before
  compression.
* [RFC 8066 §3.2](../standard/rfc/rfc8066/catalog.md) orders ESC before
  IPHC when both occur. MIoT has no extension payload protocol to
  generate this chain. [Unknown extension handling](../../../../tests/protocol/6lowpan/LowpanPagingDispatch.test)
  exercises a different receiver decision.
* [RFC 8505 §5.3](../standard/rfc/rfc8505/catalog.md) distinguishes
  identical verifier bytes from different recognized namespaces.
  The current [registration metadata](../../../../src/miot/linklayer/lowpan/LowpanRegistrationInfo.h)
  has a single verifier representation. A second scheme needs a
  signalled type before the comparison can distinguish namespaces.
