# Review 50 · Protocol checks and Thread recovery

This follow-up addresses the remaining **22 priority-one findings** from
[qualification 47](../47/findings.csv). All [19 native fixtures](native.csv)
passed locally in debug and release. [Review 49](../49/README.md) covered
the other 11 findings. The two reviews preserve the original audit at
`eed9b6b`. Neither reran the entire suite.

The [standards register](../../../STANDARDS.md) now has **direct examples
for 581 of 606 decisions**, down from 582. The Observe test proves
that the next serial number is fresh. It also shows a server skipping
reading 22 and sending 23 after the acknowledgment of 21. That sequence
alone cannot show that the acknowledgment caused the transition. The
optional transmission policy therefore has partial coverage.

## What the fixtures can distinguish

| Finding IDs in review 47 | Revised evidence |
| --- | --- |
| `gk-G-secure`, `gk-G-multicast` | Server DTLS ingress carries the submitted GET bytes with inner type 23 and destination port 5684 in the simulated record. The second client's transmission hook rejects multicast through completion of the unicast POST. This checks neither real cryptography nor silence at the radio. |
| `gk-G-supersede` | Compare the forward difference modulo 2²⁴ with half the serial space. The fixture checks one observer both before and after the repeat registration. This run does not force wrap. |
| `radio-061`, `radio-062`, `radio-064` | Allow a matching Reset for the non-confirmable messages, including silence for unmatched replies. Confirmable controls and the matched application result remain mandatory. |
| `radio-075`, `radio-076`, `radio-077` | Block options fit three bytes. Both Block2 transfers match each reply to a pending GET by message ID and token, with a stable one-to-eight-byte ETag per transfer. The firmware reads sample two states and cannot rule out a partial update between reads. |
| `lr-lwm-created` | The assigned identifier after `rd` cannot be a dot segment. The two-segment shape and nonempty identifier are fixture constraints. |
| `gk-H-disconnect`, `mqtt-037` | DISCONNECT cannot precede the 3.9 s shutdown. Between socket closure and reconnection the broker receives the three publications in order. Omitting the intervening QoS 0 message during replay is a local policy. |
| `gk-J-options`, `gk-J-expired-hop` | The outgoing first fragment precedes injection of the matching tail. With an exhausted Hop Limit, neither PAN may relay data during the invalid pair. A reverse ICMPv6 Time Exceeded can quote the packet. Its first fragment must match the sampled error layout and subsequent fragments must carry its tag. |
| `gk-J-withdraw`, `lr-ipv6-rfc8200-reasm-5` | Withdrawal checks the context table. Overlap checks the sink and the receiver's LoWPAN submission point. Decoder use of a withdrawn context and earlier ICMP discards remain unobserved. |
| `lowpan-016`, `lowpan-023` | Find the Address Registration Option by type, allowing a target link-layer address before it. The delayed case orders confirmation ingress before advertisement by address. |
| `lowpan-044`, `lowpan-088` | Exact padding is a local codec choice. Both radios must send contiguous matching-tag link fragments covering 1280 uncompressed bytes before the short IPv6 tail. |
| `lr-mesh-msf-first-add`, `lr-radio-lora-rxtiming-command` | The first ADD offers at least five distinct free nonzero slot offsets. Each timing command starts with an empty answer buffer so a previous answer cannot satisfy the next check. |

The initial Hop Limit check rejected an actual reverse error at 0.1 s.
Its 128-byte datagram began with compressed IPv6, Next Header 58 and
ICMPv6 type 3, code 0. The relay input was 160 bytes. This distinction
lets the fixture accept the local error layout without ignoring every
transmission on the incoming network.

## Thread polling

The [40 scenario results](scenarios.csv) cover ten configurations in
each radio representation and build at seed zero. Event lists use
simulation order and echo times are absolute seconds. Poll results 25,
5 and 0 mean NO_DATA, NO_ACK and SUCCESS in the local MAC. The two new
cases distinguish a missed poll from an empty queue.

* In `SleepyPollExhaustion`, four radio arrivals alternated with four
  child ACK timeouts. The parent recorded no poll during the outage.
  The next scheduled poll found the original transaction and the child
  received its echo at 3.869232 s.
* In `SleepyReuse`, the parent aborted transaction 4 at 4.776064 s.
  A different endpoint attached with locator 1025 at 5.661360 s and
  found an empty queue. Its probe triggered transaction 8 and it received
  the new echo at 6.768272 s, before the original 9.642768 s deadline.

Removing one timeout or changing the replacement locator in separate
copies of a release log made replay fail. The checker correlates events
by name, module and time. It does not decode retry commands or inject
late callbacks. Runs end at 7.5 s.

## Reproduce the checks

The [claims](claims.csv), [independent reviews](reviews.csv) and
[configuration hash](inputs.csv) identify the reviewed inputs on the
working tree based on `141b9f8`. Native results record raw file hashes.
Review fingerprints include the claims. Several native fixtures rely
on debug assertions for their detailed comparisons, so release completion
alone cannot establish those observations.

With the two MIoT builds, OMNeT++ 6.5.0 and INET 4.8.0 available, run
from the repository root. Generated results stay under `out/`.

```bash
source setenv
make check-python || exit 1
for mode in debug release; do
    python3 tests/check-thread-sleepy.py --mode "$mode" || exit 1
    tail -n +2 tests/reports/black-box/50/native.csv | cut -d, -f1 |
        MODE="$mode" xargs -n1 tests/run-test || exit 1
done
```
