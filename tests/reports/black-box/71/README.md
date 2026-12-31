# Review 71 · DTLS initial signaling and multicast DNS response IDs

The [register additions](requirements.csv) cover the initial DTLS 1.2
signal, the fatal alert for a nonempty field and the multicast DNS
response identifier. The original review snapshot had direct examples for 611 of
635 topics, including a separate SCHC change from Review 70.

The publication snapshot applies the same three additions directly to
Review 69, leaving the SCHC change for separate publication. An independent
review confirmed that all 631 earlier entries were unchanged and that
610 of 634 topics had direct examples. The two snapshots use identical
fixtures and evidence links for the three additions.

## DTLS 1.2

The [certificate fixture](../../../protocol/dtls/Rfc5746Initial.test)
checks the client's first offer before the tap can edit it. The
`renegotiation_info` extension carries one zero byte, the length of an
empty field. A peer can also offer the signaling cipher suite value
(SCSV) `0x00ff`. [RFC 5746](../../../../doc/project/evidence/standard/rfc/rfc5746/catalog.md)
requires a server to answer either signal even if it refuses subsequent
renegotiation. The fixture checks the edited input at the receiving
endpoint before examining its next output.

| General run | Input at the receiver | Required observation in this fixture |
| --- | --- | --- |
| 0 | Ordinary offer with the empty field | Server returns the empty field and both drivers report establishment. |
| 1 | SCSV replaces the extension | Server returns the empty field without selecting SCSV. |
| 2 | Neither signal | Server continues without the extension. This is the model's compatibility policy. |
| 3 and 5 | ClientHello or ServerHello with field length one and one byte of data | Receiver emits fatal `handshake_failure` (40). |
| 4 and 6 | ClientHello or ServerHello with field length one and no data | Receiver emits fatal `decode_error` (50). |

The cookie exchange and client authentication are disabled. The alert
checks sample driver callbacks at the same simulation time. They leave
subsequent teardown and peer receipt unobserved. The tap inspects typed
messages, so these checks cannot independently validate serialization.

## Multicast DNS

The [socket peer](../../../protocol/thread/Rfc6762MulticastResponseId.test)
registers a provider and browses for `_matter._tcp.local` after the
registrar acknowledges the update. The registrar must send a response
to `ff02::fb` on port 5353 with ID zero. Since the query also has ID zero,
echoing the query ID could pass this check.

[RFC 6762 §18.1](../../../../doc/project/evidence/standard/rfc/rfc6762/catalog.md)
requires a receiver to ignore that ID. Run 0 delivers the response unchanged.
Run 1 replaces only the two ID bytes with `0x1234`. Each fresh browser
must report `2001:db8::3` exactly once at 2 s. The peer supplies the
receive indications at the application socket gates. The timing is a
fixture condition and the exchange bypasses UDP and IP delivery.

## Reproduction

The earlier release library failed the first ClientHello check in all
seven runs. It passed the zero-ID browser case and rejected the modified
response as an unexpected DNS header. The [checks](checks.csv) identify
the rebuilt fixture runs. See the [input hashes](inputs.sha256),
[claims](claims.csv) and [independent reviews](reviews.csv) for the
reviewed snapshot. Its register is the Review 70 register followed by
the three rows in this report.

Use OMNeT++ 6.5.0 and INET 4.8.0 at `d32fbda99f`. Both fixtures use
General and seed set 0. The limits are 6 s for DTLS and 4 s for DNS.

```bash
source setenv
for mode in debug release; do
    make -C src MODE="$mode" -j2
    MODE="$mode" tests/run-test tests/protocol/dtls/Rfc5746Initial.test \
        tests/protocol/thread/Rfc6762MulticastResponseId.test
done
```
