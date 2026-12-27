# DTLS 1.3 ticket resumption · 26 December 2026

**All four fixtures passed in debug and release.** Four previously weak
claims now have [receiver observations](evidence.csv). The [five independent
reviews](reviews.csv) cover the four tests and their shared
[helper](../../../protocol/dtls/DtlsTicketChecks.h). Each reviewer traced the
test source before seeing its claims and checked the final fingerprint.

## What did the server select?

A client can offer a ticket from a previous connection as a pre-shared
key (PSK) identity. With the `psk_dhe_ke` mode, client and server must also
supply key shares for a fresh key exchange. The client lists one identity
in these examples, so the server must select index zero to resume with it.
[DTLS 1.3](https://www.rfc-editor.org/rfc/rfc9147#section-5.3) uses the
TLS 1.3 extensions for [key shares](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.8),
[PSK modes](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.9) and
[identity selection](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.11).

| Resumed profile | Suite at client input | Share group and size at both inputs | Binder size at server input |
| --- | --- | --- | --- |
| [AES-128-GCM](../../../protocol/dtls/Rfc9147Resumption.test) | 0x1301 | X25519, 32 bytes | 32 bytes |
| [AES-256-GCM](../../../protocol/dtls/Rfc9147Sha384Resumption.test) | 0x1302 | secp256r1, 65 bytes | 48 bytes |

Each client offers only that PSK mode. The server sees the issued identity
in both ClientHellos. The first server response carries a cookie extension
and no PSK selection. The second ClientHello includes a cookie extension.
The next server response must contain the selection and share in the table.
Checking the first response as if it were the final ServerHello would
incorrectly reject the cookie retry. The tests inspect typed extension
fields and lengths. They do not compare cookie bytes, validate key or
binder values, or independently decode serialized packets.

The [matrix](requirements.csv) carries forward the RFC 9147 and RFC 8446
topics from [review 09](../09/README.md). These two examples add evidence
for the TLS handshake extension topic. The following five checks are local
regressions, including the shared helper.

## What did the tap change?

- In each resumed profile, the drop rule must match an acknowledgment
  covering the initial ticket before the server repeats its 16-byte identity
  with a different record sequence field. Both records have epoch bits 3.
  The server driver also requests a key update. The tests do not establish
  what triggered the repeat. Both peers report resumption, the server sends
  no Certificate during the two-second guard and its marker list contains
  just 42 at the delivery checkpoint.
- The [changed ticket](../../../protocol/dtls/Rfc9147ResumptionUnknown.test)
  test flips the high bit of the first identity byte. The
  [two-issuer test](../../../protocol/dtls/Rfc9147ResumptionIssuerIsolation.test)
  substitutes the distinct identity issued by the other server. The helper
  checks the original offer at the tap and the replacement at server input.
  A Certificate reaches the client, both peers report a second full setup
  and the server sees marker 43 or 44 respectively. The binder stays
  unchanged when the identity changes, so the trace cannot isolate ticket
  lookup from other reasons for fallback.

## Reproduce the checks

The [source hashes and results](affected.csv) identify the changes on
`659717e150615a6e980c368c36b0a66a09a824d9`. The focused runs used the
workspace MIoT libraries with OMNeT++ 6.5.0 and INET 4.8.0. Each fixture
ran General run 0, seed set 0 in each build. After
[building both modes](../../../../README.md#build-on-linux), run from
the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/11/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All four temporary release controls compiled and failed as expected.
Removing the server key share in the AES-128 case or the selected identity
in the AES-256 case failed the client input check. Flipping one extra bit
of the final identity byte in either fallback case failed the server input
check before establishment.
