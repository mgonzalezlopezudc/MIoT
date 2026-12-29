# Qualification 55

**558 of 606 selected requirements have at least one unchallenged
example.** The [coverage table](coverage.csv) distinguishes 537
requirements with no challenged example from 21 with both challenged
and unchallenged examples. For 23 requirements reviewers challenged
every direct example. Another 25 have no direct example.

The [independent audit](audit.csv) covered 943 files and [1,422
claims](claims.csv) at [revision `997ad463`](revision.txt), based on
`f5e4975`. It includes the Thread service, SCHC downlink and energy
experiments from [review 54](../54/README.md). Concurrent work in the
shared checkout was excluded. The [77 findings](findings.csv) concern
73 files. A finding identifies a limit of the evidence. It does not by
itself show that the simulated protocol is defective.

## Where the evidence is weakest

The 16 priority-one findings affect all direct examples for the 23
requirements above. The first three examples show why an execution
that ends successfully can leave the question open.

* **MQTT Will delivery.** The watcher in [the session
  fixture](../../../protocol/mqtt/Mqtt311SessionState.test) can buffer
  a message before the publisher disconnects. A broker that publishes
  the Will on connection and does nothing at connection loss could
  still supply the message read later. Check the watcher's queue before
  disconnecting, then tie the new arrival to the loss.
* **6LoWPAN fragmentation.** One [header-chain
  vector](../../../unit/LowpanNhcChains.test) uses a nonzero IPv6
  fragment offset. The bytes after the fragment header at that offset
  are fragment payload. Treating them as a UDP header can reject a
  decoder that correctly leaves those bytes opaque.
* **LoRaWAN data rate adaptation.** In [the uplink
  trace](../../../validation/lorawan/check_uplinks.py), a downlink
  follows the first threshold crossing. Withhold it for another uplink
  to distinguish a persistent request from a flag set only at the
  threshold.

Another 15 priority-two findings affect requirements that retain at
least one other example. Two priority-three findings concern standards
claims without direct links. The 44 priority-four findings concern
local regression checks and their descriptions.

## Comparison with qualification 52

[Reviews 53](../53/README.md) and [54](../54/README.md) revisited 60
earlier findings. The [comparison](comparison.csv) pairs each prior
finding with the claim and assessment at this revision. Fifty-five
IDs drew no new challenge. Five appeared again, concerning the timing
of a router context check, reassembly release, ACK loss, overlapping
subscriptions and a same-PAN association response. Seventy-two new
findings involve other IDs. The reviewers and scenarios changed, so
differences in counts alone cannot measure a change in model quality.

## Reproducibility

Each of 39 independent reviewers derived observations and limits from
a disjoint batch of pinned test inputs before examining claims. The
audit reconciles all paths, hashes and claim identifiers with the
[register](requirements.csv). The [runner](../../../run-test) uses
OMNeT++ 6.5.0, INET 4.8.0 at `d32fbda99f64004f9797f40da6626b1b390cf033`,
Clang 21.1.8 and Python 3.14.4. It builds native fixtures separately
and checks the run selection and completion markers in both modes.

## Execution results

All [805 native fixtures](native.csv) passed in both builds. The 1,610
results match the audited source hashes and include the runner's checks
for the selected runs. These execution results coexist with the
independent findings about which behaviors each test can distinguish.

Of [510 additional checks](scenarios.csv), 508 passed. The table
contains 247 debug, 252 release and 11 external entries. Some entries
cover several runs. Others examine different aspects of the same
exchange. The new cases include 22 Thread service variants, 14 energy
runs and six fragmented SCHC downlinks per build.

**Two release mutation jobs failed.** The probe job detected six faults
but could not inject the seventh because its search string assumed that
the selected slot was 258. The model job detected six faults. The
altered 6P conflict response did fail its fixture with return code 8,
but the diagnostic reported sequence zero while the checker expected
two. Neither result shows a surviving model fault. The
[follow-up](../56/README.md) records the corrections and separate
reruns. This table retains both failures at the audited revision.

The [peer inventory](peers.csv) separates offline reference comparisons
from loopback exchanges. The packet generators reproduced the
[nine reference digests](../34/packets.sha256). All four regenerated
captures matched byte for byte, and Scapy verified both MAC vectors.
The Mosquitto, Paho, aiocoap and OpenSSL exchanges passed in both
builds. The release gallery matched 38 traces.
