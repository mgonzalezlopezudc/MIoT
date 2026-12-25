# INET integration and source history

## Choosing a radio interface

Use `LowpanIpv6NetworkLayer` and `LowpanNativeLinkDomain` with either of
the following interfaces. Configure individual 64-bit addresses for peers.
The MAC uses the short broadcast address for multicast. Both paths use the same
6LoWPAN fragment budgets, queue and completion callbacks.

* `Ieee802154NativeLowpanInterface` uses the compact data and ACK model
  on a configured PAN.
* `Ieee802154StandardInterface` with `enableLowpan = true` sends each
  fragment through the IEEE 802.15.4 MAC DATA service. The bridge keeps
  the original until the MAC confirms the request. Unicast requests use
  acknowledgments. The bridge retries busy requests within the fragment's
  lifetime. Each transmission attempt must fit the remaining time, including
  propagation. On reception the bridge checks the PAN and the decoded
  addresses against the domain.

The [managed configurations](examples/lowpan/link.inc) enable management.
`Managed` starts with matching PAN IDs. `Associated` starts unassociated,
scans and joins the configured PAN. Its management applications use
`dataAdapterModule` to share request IDs with the DATA service and pass DATA
callbacks to 6LoWPAN. The network keeps static IPv6 neighbor bindings to
extended addresses even after the coordinator assigns a short address.
The examples use direct, unsecured, legacy DATA frames on a stationary link.
Beacon scheduling, indirect polling and guaranteed time slots have separate
[MAC examples](examples/wireless/ieee802154managed).

With `enableLowpan = false` the standard interface retains its direct MAC
service. `Ieee802154LowpanInterface` provides compatibility with 48-bit
aliases. INET's `Ieee802154NarrowbandInterface` keeps its default behavior.

The two branches used the same C++ address name for different contracts.
The managed MAC retains `Ieee802154Address`. The adaptation layer uses
`LowpanAddress`, `LowpanAddressReq` and `LowpanAddressInd` for its wire
addresses and tags. Include MIoT headers under `miot/` and use the `miot.*`
NED packages. The original C++ namespaces under `inet` are retained.

## Behavior with INET 4.8.0

MIoT builds as a shared library. It does not patch the installed framework.
Loading the library affects the entire simulation in three ways.

* Network interface configuration precedes link layer initialization so both
  native stacks can look up their interfaces.
* The IEEE 802.15.4 dissector handles native typed frames and raw frames. It
  delegates typed legacy headers to INET's dissector.
* The ICMPv6 and Neighbor Discovery serializers also handle native addresses,
  unknown option codes and duplicate address registration messages. The
  adapter calls two standard option functions exported by the Linux INET
  library. These functions are absent from INET's public headers. A different
  version or symbol visibility may require changes.

Both registry adapters check the original implementation before replacement.
Avoid combining MIoT with another extension that replaces the same entries.

Selecting `LowpanIpv6NetworkLayer` also keeps decoded IPv6 fragment headers
alive during local delivery, checks address lifetimes, budgets space for the
IPv6 header in ICMPv6 errors and honors a local request to prohibit source
fragmentation. Select it on every endpoint that can receive duplicate
address registration messages, including wired peers. It drops unhandled
requests and confirmations that would raise an error in the stock Neighbor
Discovery module. Router advertisement timers convert between the millisecond
wire fields and INET simulation time. Stock IPv6 nodes retain their own
fragmentation and ICMPv6 behavior. The DTLS path MTU demonstration uses IPv4.
The original branch's changes to INET's generic PCAP reader are outside
this library.

The CoAP binding uses established DTLS associations. It discards incoming
early data and keeps the association identity when the path changes. It
does not add CoAP policies for deferred authentication or changing datagram
budgets. The [DTLS scenarios](examples/dtls) exercise those transport
features directly.

## DTLS on byte-oriented links

The default DTLS model retains the original chunks inside INET's
`EncryptedChunk`. For computed checksums and frame check sequences, set
`dtls.serializeRecords = true` at **both** endpoints. The
[CoAP example](examples/lowpan/secure.ini) does this for DTLS 1.2 and 1.3.
The payload must itself be serializable.

The simulation format keeps the modeled record length. It carries visible
content, including the inner type when present. The 16-byte tag contains
`MIoT-DTLS-1` followed by a zero byte and a big-endian CRC-32/ISO-HDLC over
the content. The explicit DTLS 1.2 nonce precedes the content and is checked
separately. A receiver can recover the record from reassembled bytes and
reject damaged content or a mismatched marker. The CRC provides no
authentication. Captures contain plaintext and cannot be used with a real
DTLS peer.

## Imported revisions

The source is [mgonzalezlopezudc/inet](https://github.com/mgonzalezlopezudc/inet).
These are the remote branch tips used for extraction. The runtime dependency
is separately pinned to [stock INET v4.8.0](https://github.com/inet-framework/inet/commit/d32fbda99f64004f9797f40da6626b1b390cf033).

| Branch | INET commit | Selection |
| --- | --- | --- |
| `feat/mqtt` | [b7283eea6a](https://github.com/mgonzalezlopezudc/inet/commit/b7283eea6a807646198d23df9a8a0fcbcbf18096) | Ancestor of MQTT-SN |
| `feat/mqtt-sn` | [72f4aa21cf](https://github.com/mgonzalezlopezudc/inet/commit/72f4aa21cf2fb80e88aca92f6875b5575ed194f8) | MQTT and MQTT-SN |
| `review/dtls-18-examples-and-acceptance` | [708ffad7a9](https://github.com/mgonzalezlopezudc/inet/commit/708ffad7a9da963f59573756835d37c6623890dd) | DTLS core and extensions |
| `feat/coap` | [28b28191be](https://github.com/mgonzalezlopezudc/inet/commit/28b28191beae489de939368e8a9fd3395b5592be) | CoAP |
| `feat/coap-dtls` | [63e7167fa5](https://github.com/mgonzalezlopezudc/inet/commit/63e7167fa527663cb57ac5a43f334d3473dda2f0) | Binding after `f6cf8efd45` |
| `review/ieee802154-01-foundation` | [1c999e8609](https://github.com/mgonzalezlopezudc/inet/commit/1c999e8609b85db704cc701fa42bd0d48f4b31e8) | Updated foundation |
| `review/ieee802154-12-enhanced-superframe` | [28aa65083a](https://github.com/mgonzalezlopezudc/inet/commit/28aa65083a01a7b2ebee8fe82077166333dc2f75) | Remaining series after `f8f8559c68` |
| `review/6lowpan-01-ipv6-prerequisites` | [389c04f4ea](https://github.com/mgonzalezlopezudc/inet/commit/389c04f4eae3c3bbbfa0943457be833155a870db) | Updated prerequisites |
| `review/6lowpan-17-selective-recovery` | [b8dbce5fbc](https://github.com/mgonzalezlopezudc/inet/commit/b8dbce5fbcb9fe1b14cc8cc5c7c66e6a7b97855a) | Remaining series after `b6f7199521` |

The first 160 commits replay protocol-specific files, examples, tests and
documentation in series order. The common starting point was `3139b4b2de`.
Shared dependencies appear once. For the two series whose first branches
were updated after their final branches, the updated first branch precedes
the remaining changes. INET's framework history, unrelated edits and
project infrastructure are excluded.

The filter moved `src/inet` to `src/miot` and separated the 6LoWPAN wire
types. It retained authors, dates and commit messages with an added
`INET-Commit` trailer. To find the MIoT change corresponding to a source
commit, run `git log --oneline --grep='^INET-Commit: 63e7167fa5'`.
Subsequent MIoT commits adapt the models and fixtures to the released API.
Historical reports under `doc/` may refer to plans, feature switches and
commands from the original checkout.
