# DTLS delivery, timers and association isolation · 26 December 2026

**All 16 fixtures passed in debug and release.** The
[17 independent reviews](reviews.csv) cover the fixtures and their
[new shared delivery helper](../../../protocol/dtls/Dtls12Delivery.h).
The earlier versions had 16 weak claims. The [revised evidence](evidence.csv)
includes nine standards examples and ten local regression checks.
Each reviewer derived the behavior from the test and its helpers before
examining the proposed claims.

## What the tests distinguish

- **Truncation after the first byte.** Four DTLS 1.2 profiles check all
  1100 forward bytes and 700 reverse bytes at the application callbacks.
  The two connection ID (CID) profiles also check outer type 25 and the
  actual inner type, as defined in
  [RFC 9146 §4](https://www.rfc-editor.org/rfc/rfc9146#section-4).
  Eight-byte IDs and the application budgets are local choices. The
  handshake counts are aggregate observations of modeled record headers.
- **An omitted length.** In the [single-record case](../../../protocol/dtls/Rfc9147ImplicitLength.test)
  the tap removes the length field and zeros the stored model value.
  The datagram remainder must still match the original positive length.
  The server must deliver all 32 bytes. A separate [wrap test](../../../protocol/dtls/Rfc9147ShortSequenceWrap.test)
  observes 260 one-byte sequence fields at server input and checks every
  delivered marker. It exercises ordered traffic across 255 to 0.
  [RFC 9147 §§4–4.3](https://www.rfc-editor.org/rfc/rfc9147#section-4)
  permits these forms and leaves the reconstruction algorithm open.
- **An extra retry.** The [backoff test](../../../protocol/dtls/Rfc9147HandshakeBackoff.test)
  counts nine ClientHello sends and eight retry signals through 251.2 s.
  It checks every interval and the 190.2 s error, so an extra send
  between two expected retries fails. [RFC 9147 §5.8.2](https://www.rfc-editor.org/rfc/rfc9147#section-5.8.2)
  recommends starting at one second and doubling to a cap of at least
  60 seconds absent deployment or round-trip information. This run uses
  exactly 60 seconds. Both deadline fixtures monitor output before open.
- **Delivery order and isolation.** The [PSK test](../../../protocol/dtls/Rfc9147PskHandshake.test)
  records the server's receipt of Finished, establishment and delivery in
  order. The association-limit tests exchange markers on the original
  handles after the second client reports an error. A client can report
  establishment locally before learning that the server rejected it.
  The [heartbeat case](../../../protocol/dtls/Rfc9147HeartbeatIsolation.test)
  repeats the marker exchange on the second association after the first
  reports a probe timeout.
- **Two different CID errors.** An [invalid usage](../../../protocol/dtls/Rfc9147ConnectionIdUpdateInvalidUsage.test)
  requires `illegal_parameter` in this test. A [length beyond the vector](../../../protocol/dtls/Rfc9147ConnectionIdUpdateMalformedVector.test)
  requires `decode_error`. Each check starts at the edited input and
  requires fatal level 2 and the expected description in the first
  outgoing alert. An ACK may precede the alert. See
  [RFC 9147 §9](https://www.rfc-editor.org/rfc/rfc9147#section-9)
  and [RFC 8446 §6](https://www.rfc-editor.org/rfc/rfc8446#section-6).

## Standards and limits

The [matrix](requirements.csv) carries forward the RFC 9147 entries from
[review 08](../08/requirements.csv) and RFC 8446 entries from
[review 03](../03/requirements.csv). The new checks add examples to
existing topics. The number of topics with examples stays at 13 of 13
and five of six, respectively. RFC 9146 has no separate entry in that
catalog. Its two cases appear in [the evidence](evidence.csv).
For unchanged claim IDs see [review 08](../08/evidence.csv) or
[review 03](../03/evidence.csv).

These checks observe typed simulation packets and driver callbacks.
They do not certify cryptographic processing or serialized interoperability.
Counts at action checkpoints cannot exclude subsequent traffic. The
[review records](reviews.csv) give the observation boundary for each file.

## Run results

The [source hashes and results](affected.csv) identify the fixture overlay
on `659717e150615a6e980c368c36b0a66a09a824d9`. Runs used the workspace
MIoT libraries, OMNeT++ 6.5.0 and INET 4.8.0. Each fixture ran General
run 0 with seed set 0 in each mode. Four fixtures compiled the shared
helper. This was a focused run.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/09/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

## Negative controls

All 16 temporary release copies compiled and failed on the intended
comparison or guard. The four delivery copies included a private copy
of the helper so a mutation could affect only the selected case.

| Fixture | Change rejected |
| --- | --- |
| Rfc6347HandshakeCertificate | Shorten the forward packet by one byte. |
| Rfc6347HandshakeMutual | Shorten the reply by one byte. |
| Rfc9146ConnectionId | Expect CID outer type 24. |
| Rfc9146ConnectionIdCertificate | Shorten the reply by one byte. |
| Rfc6347AssociationLimit | Send marker 70 on the original client handle. |
| Rfc9147AssociationLimit | Reply with marker 73 on the original server handle. |
| Rfc6347DeadlineBeforeHandoff | Reduce the output delay to 0.1 s, causing a send at 0.3 s. |
| Rfc9147DeadlineBeforeHandoff | Reduce the output delay to 0.1 s, causing a send at 0.3 s. |
| Rfc9147HandshakeBackoff | Record the third retry twice. |
| Rfc9147HeartbeatIsolation | Send marker 78 in the post-timeout reply. |
| Rfc9147PskHandshake | Reverse the recorded establishment and delivery events. |
| Rfc9147ImplicitLength | Leave a stored length of 1 in the edited header. |
| Rfc9147ShortSequence | Keep the two-byte sequence field. |
| Rfc9147ShortSequenceWrap | Expect 1 when the low byte first wraps to 0. |
| Rfc9147ConnectionIdUpdateInvalidUsage | Expect warning level 1 on the alert. |
| Rfc9147ConnectionIdUpdateMalformedVector | Expect warning level 1 on the alert. |
