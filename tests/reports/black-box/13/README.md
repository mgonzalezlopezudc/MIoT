# DTLS post-handshake authentication, connection IDs and ACKs · 26 December 2026

**All 13 cases passed in debug and release.** Twelve fixtures and two
helpers received [independent reviews](reviews.csv). Each reviewer traced
one file before seeing its claims and checked the final source and claims
together. The [evidence](evidence.csv) replaces 12 weak claims with eight
standards examples and 14 local regression checks.

## When can the client request more connection IDs?

An acknowledgment (ACK) confirms receipt of the request. The client
still needs the replacement connection IDs (CIDs). [RFC 9147 §9](https://www.rfc-editor.org/rfc/rfc9147#section-9)
forbids another request while the first remains unfulfilled.

The [paired test](../../../protocol/dtls/Rfc9147ConnectionIdUpdateLateFulfillment.test)
uses the [same initial exchange](../../../protocol/dtls/DtlsCidRequest.h)
in both runs. The client requests two IDs and receives an ACK naming the
request's epoch and record number. Two seconds after the request, the
client reports a timeout. It tries again 300 ms later. Both clients
refuse that attempt and deliver marker 7 on the original server association.

| What the tap allows | What the client sees before the third attempt | Result 1.5 s after marker delivery |
| --- | --- | --- |
| Updates from simulation time 2.5 s onward | Two late eight-byte spare IDs | The client sends another request. |
| No updates | No replacements | The client still refuses the request. |

The timeout and refusal status are local choices. A separate
[unanswered request](../../../protocol/dtls/Rfc9147ConnectionIdUpdateUnfulfilled.test)
checks both original handles through the final checkpoint.

For an immediate replacement, §9 requires the sender to use a new ID
on all future records. The [conflict test](../../../protocol/dtls/Rfc9147ConnectionIdUpdateConflict.test)
samples one application record. The server sees all eight bytes of the
new ID and delivers marker 61. The client then receives the same update
message number and ID in a record numbered 20 higher, with usage changed
to spare. The client reports a conflicting duplicate and sends fatal
alert 47. That reaction is a local regression check.

## What did the client send during authentication?

[RFC 8446 §4.4.2](https://www.rfc-editor.org/rfc/rfc8446#section-4.4.2)
and [§4.6.2](https://www.rfc-editor.org/rfc/rfc8446#section-4.6.2)
describe the context echo and the response when a client declines
post-handshake authentication. The [response helper](../../../protocol/dtls/DtlsAuthResponse.h)
compares the request context and certificate list at the modeled message
boundary. For the two edited messages it first verifies the client's echo,
then checks the full expected response at server input.

| Response reaching the server | Expected fatal alert in this configuration |
| --- | --- |
| One flipped bit in the first context byte | illegal_parameter (47) |
| One flipped bit in the first modeled identity byte | bad_certificate (42) |
| Original context and an empty certificate list | certificate_required (116) |

Within 100 ms of arrival the server must send the alert, report a negative
result and diagnose an invalid post-handshake client certificate. The
configured timeout is two seconds. [Section 4.4.2.4](https://www.rfc-editor.org/rfc/rfc8446#section-4.4.2.4)
allows a server to continue without client authentication. The fixture
requires a certificate. The empty-list example stops at Certificate and
does not check the subsequent Finished.

Three other observations distinguish authentication from connection state.

- **Loss.** The client receives the request and application marker 45.
  The tap drops Certificate responses. No Certificate reaches the server
  for 2.2 s from establishment. The negative result and timeout error both
  occur exactly two seconds after the request action.
- **Resumption.** Before fresh authentication, the resumed server handle
  already reports the original authenticated identity `sensor-42`. The
  next successful result names the new handle and that identity. The
  test cannot identify how the server recovered the value.
- **Key updates.** Epochs 2 and 6 both end in the two bits `10` carried by
  the protected header. The [epoch test](../../../protocol/dtls/Rfc9147PostHandshakeAuthEpochSix.test)
  starts at the first update request, after the initial handshake. In
  each direction it matches an incoming ACK to the full epoch and record
  number of each update in epochs 3, 4 and 5 before accepting the next
  epoch bits. This checks the ordering in [RFC 9147 §8](https://www.rfc-editor.org/rfc/rfc9147#section-8).
  Authentication uses the bits for epoch 6 and marker 77 reaches the
  server. The trace infers epochs without inspecting key material.

## Which fragments get retransmitted?

The [selective ACK test](../../../protocol/dtls/Rfc9147SelectiveAck.test)
drops the first Certificate fragment and correlates an ACK arriving at
the server with a surviving fragment. The missing range must reappear
with its original handshake message number and a fresh record number.
A three-second guard rejects an ACK for the lost record or a subsequent
Certificate send that overlaps any known acknowledged byte range.

[RFC 9147 §5.2](https://www.rfc-editor.org/rfc/rfc9147#section-5.2)
describes the sequence numbers and [§7.2](https://www.rfc-editor.org/rfc/rfc9147#section-7.2)
recommends selective retransmission. The retry occurs within 100 ms of
the first correlated ACK and less than one second after the original
send. These local bounds cannot establish what scheduled the retry.
The test compares typed headers and ranges, without comparing contents.

Two local checks use nonempty ACKs. One names epoch 2, record 0 before
the server sends EncryptedExtensions with that header pair. The other
names sequence 65535, which the server never sends during the guard.
The server retries its first Certificate fragment under a new number in
the latter case. Both servers establish. Neither test observes internal
ACK processing.

The [matrix](requirements.csv) carries forward [review 12](../12/README.md)
and adds topics for the Certificate response, outstanding CID requests
and immediate CID use. Each example covers the conditions in its
[evidence row](evidence.csv). Full RFC conformance remains untested.

## Reproduce the checks

The [file hashes and results](affected.csv) identify the changes on
`57af07291d503b8e44aef17af57906560acdb0e4`. Runs used the workspace
MIoT libraries with OMNeT++ 6.5.0 and INET 4.8.0, General configuration
and seed set 0. Late fulfillment selects runs 0 and 1. The other eleven
fixtures select run 0.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/13/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 13 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Certificate responses | Flip a different context or identity bit, or enable the missing certificate. |
| Deadline, resumption and epoch | Shorten the timeout, alter the saved identity or require an ACK for the next record number. |
| CID requests and conflict | Expect replacements when none arrived in each request fixture, or change the duplicate record increment from 20 to 19. |
| Premature and unsent ACKs | Substitute sequence 1 for 0 or 65534 for 65535. |
| Selective ACK | Discard the acknowledged ranges, or extend the observed retry interval one byte into an acknowledged range. |
