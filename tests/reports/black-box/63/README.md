# Review 63 · MQTT, radio timing and adaptation

This follow-up addresses evidence gaps identified during [review
61](../61/README.md). The [register](requirements.csv) keeps all 620
topics, 593 with direct examples. Seven [targeted fixtures](checks.csv)
passed locally in both modes with the [isolated builds](libraries.sha256).
The two revisions change tests and evidence only.

## MQTT at 21d65cf5

[Two independent reviews](admission-reviews.csv) cover [16 claims](admission-claims.csv)
at `21d65cf595f214c64f68bdaba9ee208696a8aae9`. All 37 selected native
fixtures passed in both [hosted jobs](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52994497786).

The previous comparison could reject a matching PUBLISH before SUBACK.
MQTT 3.1.1 §3.8.4 permits that order. The new comparison consumes each
expected packet once in any order. It also permits further identical
copies of a retained QoS 1 publication delivered at QoS 0. The control
after a refused CONNECT has no such allowance. A retained replay, extra
acknowledgment or missing live value fails that comparison.

A separate check of the extracted matcher accepted all six orders of the
three expected packets. It rejected every proper prefix, every one-bit
change made by toggling the low bit of each byte in turn, and an appended
retained publication in each order. For the downgrade, zero through three
copies on either side of SUBACK gave 15 acceptable combinations. Missing
the value or adding another SUBACK failed. The results were 21 accepted
and 178 rejected with and without compiler optimization. This checks the
matcher only. A copy arriving after the 600 ms retained sample would
encounter the strict graceful close check.

## Radio and adaptation at eb90d901

[Seven independent reviews](link-reviews.csv) cover [25 claims](link-claims.csv)
at `eb90d9019afd2d81b32f42ab613d1fc6892b8ff3`. The [hosted run](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52996822227)
passed 42 selected fixtures per mode. Recomputing the evidence changed 37
digests across six catalogs and retained each direct ID.

| Earlier challenge | Control and remaining limit |
| --- | --- |
| radio-003 | Match each beacon confirmation and attribute read by ID. Require one transmission start before the confirmation and close the first request before the second. The selected symbol boundary is profile-specific. |
| radio-041 | Verify a pending scan one tick after the omitted slot, then a matching success and the next beacon on schedule. This bounds the service interval without measuring continuous channel dwell. |
| lowpan-filter | Pin unicast, changed PAN, changed address and broadcast frame check sequences independently with Scapy. Flip one bit for the negative case. Direct MAC inputs bypass the radio. |
| gk-J-restart | A final range can arrive before the missing middle. Exact completion and application delivery steps exclude stale data after the observed overlaps. Retaining the newest fragment is an allowed policy. |
| gk-J-udp-length | Compare the first UDP payload bytes immediately after the inline checksum and match subsequent offsets and bytes. This leaves checksum arithmetic outside the observation. |
| gk-J-aro-invalid | Check the peer destination on every outbound datagram during each malformed registration window. A unicast ICMP error now fails even without a Neighbor Advertisement. Acceptance at the adaptation boundary does not show remote reception. |

The [campaign assessment](../../../../doc/project/evidence/conformance/campaigns/assessment-61/README.md)
keeps the original counterexamples separate from these repairs.
