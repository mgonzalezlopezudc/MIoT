# DTLS path MTU discovery · 26 December 2026

**All 12 revised fixtures passed in debug and release.** The
[14 independent reviews](reviews.csv) cover 12 fixtures and two shared
helpers. The earlier versions had 12 weak claims. The
[revised evidence](evidence.csv) records five standards examples and
12 local regression checks. Each reviewer first traced the test and
its helpers, then checked the proposed claims against the final source.

## What changes a sender's limit?

A path's maximum transmission unit (MTU) limits the size of IP packets
that can pass without fragmentation. In the [routed DTLS 1.3 example](../../../protocol/dtls/Rfc9147PathMtuIpv4Hint.test),
a probe with 896 bytes of UDP payload is too large for a router with
an 828-byte outgoing MTU. The router sends an ICMP Packet Too Big (PTB)
message quoting the original packet. The client can calculate a candidate
of 800 bytes after subtracting the 20-byte IPv4 and eight-byte UDP headers.

| Client observation | UDP payload | Maximum application payload |
| --- | ---: | ---: |
| Last confirmed probe before the drop | 768 bytes | 738 bytes |
| Router reports the 828-byte MTU | 800-byte candidate | 738 bytes |
| Probe response arrives with the matching eight-byte token | 800 bytes | 738 bytes at receiver input |
| Client confirms the new size | 800 bytes | 770 bytes |

The 30-byte difference between the UDP and application limits belongs
to this DTLS profile. In the [DTLS 1.2 example](../../../protocol/dtls/Rfc6347PathMtuIpv4Hint.test)
the difference is 46 bytes. The client limit moves from 722 to 754 bytes.
[RFC 8899 §4.6.2](https://www.rfc-editor.org/rfc/rfc8899#section-4.6.2)
permits using this hint as the next search point. The message alone
cannot set the confirmed limit. Both tests compare the probe sequence,
the reply token and the history of size updates.

The [matrix](requirements.csv) gives local identifiers to two selected
RFC 8899 rules outside the earlier cross-protocol catalog. Its second
topic is the hint rule above. The first is the
[IPv4 probe requirement in §3 item 2](https://www.rfc-editor.org/rfc/rfc8899#section-3).
The [frame observer](../../../protocol/dtls/DtlsPathMtuChecks.h) checks
the Don't Fragment bit, More Fragments bit and offset before looking for
a UDP header. A later fragment can lack that header. The ordered UDP
payload sizes at each sending MAC must match the corresponding DTLS
sends through the application reply. Applying that check to non-probe
traffic is a local expectation. Equal sizes alone cannot identify packets.

## Feedback and route changes

- **Short quotes.** The [client input check](../../../protocol/dtls/DtlsProbeQuote.h)
  matches three 56-byte IPv4 packets to outgoing probe attempts by IPv4
  identification. After the outer IPv4 and ICMP headers, each contains
  the original IP header and only the eight-byte UDP header. No DTLS
  bytes remain.
- **Delayed quotes.** The first quote arrives at least 1.4 seconds after
  its probe and after a retry with a different record number. Its IP
  identification and DTLS record number must match the original attempt.
  Both quote scenarios prohibit a PTB result for the initial six seconds,
  then require a timeout within three seconds. The check 0.1 seconds
  later verifies receipt and the unchanged budget history. It does not
  assign a particular timeout to an individual quote.
- **Migration.** Both peers must reach their old maximum before the
  route changes. Each then needs a new budget history on its saved
  handle, beginning at base and ending at its new maximum. The tests
  check a send error, delivery of the fitting marker and a byte-exact
  reply. They do not identify the failed packet by ID.

| Routed case | Previous maximum | First update | New maximum |
| --- | ---: | ---: | ---: |
| [DTLS 1.2 IPv4](../../../protocol/dtls/Rfc6347PathMtuMigration.test) | 1154 | 466 | 546 |
| [DTLS 1.2 IPv6](../../../protocol/dtls/Rfc6347PathMtuMigrationIpv6.test) | 1406 | 466 | 1106 |
| [DTLS 1.3 IPv4](../../../protocol/dtls/Rfc9147PathMtuMigration.test) | 1170 | 482 | 562 |

All table values are application bytes per datagram for these configurations.

## Run results

The [source hashes and results](affected.csv) identify the changes on
`659717e150615a6e980c368c36b0a66a09a824d9`. The focused runs used
the workspace MIoT libraries with OMNeT++ 6.5.0 and INET 4.8.0. Each
fixture ran General run 0, seed set 0 in each build. Each helper was
compiled into six fixtures.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/10/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

## Negative controls

All 14 temporary release copies compiled and failed as expected.

| Cases | Change rejected |
| --- | --- |
| Three direct paths | Append an invalid MAC observation on the reverse side for each CID case and the forward side without CID. |
| Three migrations | Increase the expected server base by one byte. |
| Two IPv4 hints | Expect 801 bytes in DTLS 1.2 or flip a saved token bit in DTLS 1.3. |
| Two short quotes | Expect nine quoted bytes after the original IP header. |
| Two delayed quotes | Drop the first quote as well. The timeout alone cannot satisfy the receipt check. |
| Same two delayed quotes | Reduce the delay to 0.5 seconds. The PTB result now violates the six-second guard. |
