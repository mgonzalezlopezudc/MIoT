# Review 74 · DTLS retries, indexed MAC attributes and legacy HC1

**A DTLS client lost offered cipher suites when a DTLS 1.2 server
requested a cookie.** A new two-run check exposed the loss and verified
the correction. Two previously unsupported topics also gained direct
examples. The [register](../../../STANDARDS.md) now links 624 of 639
topics to direct examples. Three capabilities remain unsupported and
twelve topics fall outside the selected profiles.

## Two different DTLS failures

The [hosted runs at 87f6b8e4](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/53049480188)
failed the large ClientHello case in both builds. A five-byte
renegotiation indication had increased the initial offer to 571 bytes.
The model reserves 25 bytes per datagram for record and handshake
headers. With a UDP payload limit of 82 bytes, ten records can carry
570 bytes. The DTLS 1.2 server can request a cookie from that prefix
even when the configuration allows a direct reply.

The [large offer fixture](../../../protocol/dtls/Rfc9147VersionNegotiationLargeHello.test)
now uses 83 bytes for the direct case. The client can finish the initial
offer in ten records, and the server receives the same ordered bytes.
The 57-byte case still requires a challenge and a complete retry.
The cap and the choice to challenge early are model behavior. The
initial fragment checks cover a lossless transmission.

A complete retry can still carry different parameters. Under
[RFC 6347 §4.2.1](https://www.rfc-editor.org/rfc/rfc6347.html#section-4.2.1),
the client must echo the cookie and preserve its version, random,
session ID, cipher suites and compression methods. The
[retry fixture](../../../protocol/dtls/Rfc6347RetryParameters.test)
observes the initial ClientHello, HelloVerifyRequest and retry at peer
ingress. Before the correction, the client offering three suites kept
only the DTLS 1.2 suite. The single-suite control passed. Both profiles
now preserve the ordered list, echo every cookie byte and reach
establishment. These fresh PSK exchanges check typed message fields.
They leave server rejection of an invalid cookie, independent wire
encoding and resumption outside this result.

## Indexed access to a MAC attribute

The [management fixture](../../../protocol/ieee802154/Ieee802154PibIndexedSet.test)
stores two Header Information Elements in the enhanced beacon list.
An MLME-SET request writes four bytes to the Global Time element at
index 1. The same bytes at position 2 elicit INVALID_INDEX, as specified
by IEEE 802.15.4-2024 §8.2.5.5 and Table 8-11. The other element uses
the [IANA organizational identifier](https://www.rfc-editor.org/rfc/rfc9542.html#section-1.3)
with synthetic content to exercise the 127-octet limit in Figure 7-21.
A whole-list GET follows each of ten writes.

MIoT selects the content of an existing entry by zero-based position.
The addressing convention, synchronous confirmations and precedence of
simultaneous errors are local choices. This checks the management
interface. No beacon transmission or other indexed table is covered.

## Legacy header compression

[RFC 6282 §2](https://www.rfc-editor.org/rfc/rfc6282.html#section-2)
allows legacy decompression and recommends against sending legacy
compressed packets in new implementations. IPHC remains the default.
Set `headerCompression = "hc1"` explicitly to simulate a legacy peer.

The [HC1 fixture](../../../protocol/6lowpan/Rfc4944LegacyHc1.test)
checks the Hop Limit immediately after the HC1 encoding byte. One
literal frame elides both addresses. Another carries a source that
differs from the address the link would imply. Native transmission
checks the entire LoWPAN payload and the recovered IPv6 datagram.
A nonzero Traffic Class selects the local uncompressed fallback.

This mode compresses unfragmented UDP with zero Traffic Class and
Flow Label, without HC2. Deriving an interface identifier requires
an extended link address. Three drop signals coincide with the
selected malformed or unsupported inputs. Their precise causes and
UDP checksum validation are outside the observations.

## Reproduction

The [input hashes](inputs.sha256), [independent reviews](reviews.csv),
[claims](claims.csv), [five changed register entries](requirements.csv)
and [paired results](checks.csv) identify this snapshot. Run from the
repository root in a configured OMNeT++ environment.

```bash
for mode in debug release; do
    make MODE="$mode"
    MODE="$mode" tests/run-test tests/protocol/dtls/Rfc6347RetryParameters.test \
        tests/protocol/dtls/Rfc9147VersionNegotiationLargeHello.test \
        tests/protocol/ieee802154/Ieee802154PibIndexedSet.test \
        tests/protocol/6lowpan/Rfc4944LegacyHc1.test
done
```
