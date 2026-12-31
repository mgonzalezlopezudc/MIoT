# Review 66 · Standards evidence follow-up

**The live register has 596 topics with a direct example out of 620.**
Three previously partial topics gained their first examples. The
[27 topic decisions](topics.csv) identify each former gap, its current
status and the next observation needed. None of the 13 live profiles
has enough evidence for a verification-depth declaration.

## Rechecking 35 findings

[Review 61](../61/README.md) challenged 53 claims.
[Review 64](../64/disposition.csv) recorded 18 rechecks and left 35
open. The [follow-up table](disposition.csv) gives a revised check for
26 of those findings and a narrower or corrected description for nine.
All 35 were rechecked independently. The earlier recommendations remain
useful wherever the revised claim explicitly leaves a behavior unobserved.

* DTLS checks now distinguish a fatal alert from the decision to send
  one, observe premature heartbeat results before the probe call returns,
  and correlate association handles, rebind traffic, delay samples and
  reassembly reservations. Two claims describe only aggregate reassembly
  accounting and local authentication settings. They cannot establish
  buffer ownership or the contents of the ClientHello.
* The 6LoWPAN checks separate verifier length from byte changes, compare
  known and unknown transaction history with otherwise identical fields,
  and sample ownership before expiry and after a rejected removal.
* The MQTT-SN gateway must receive all three malformed datagrams at its
  UDP boundary. An accepted connection and a successful registration alone
  could also occur if the malformed datagrams never arrived.
* Bluetooth now checks the missed first data event. The earlier connection
  request also carries event number zero, so the reception check begins
  at the first data anchor. The slotted radio cases require a beacon
  anchor and compare retransmitted DATA bytes. CoAP over DTLS requires
  a new close notification after the pre-stop count.
* The Thread cases compare the application bytes for the exchange 2
  Toggle at the initial send and each retry with the controller timer and
  UDP event. The stale attempt uses the old route and its retry uses the
  replacement. These are engineering checks for the modeled packet format.

## What the register supports

| Topic | Direct observation | Limit |
| --- | --- | --- |
| Enhanced Bluetooth signaling | After two Pending responses and explicit link termination, the scanner reports no ERTX expiry through 63 s. The late-response control expires. | This case does not cover loss of supervision, RTX cancellation or reconfiguration. |
| RPL parent selection | With an alternate parent available, the child stays in the original DODAG and 24 reports reach its root. | Staying is recommended. Following the departing parent is allowed. Only one OF0 arrangement was sampled. |
| HaLow group membership | Page zero admitted all four stations for AIDs 64–67 and only the two endpoints for 65–66. Page one admitted none of them. The sink received 24, 12 and zero messages respectively. | The private beacon exercises the page and inclusive range calculation. The standard RPS format, capability exchange and slot timing remain outside the check. |

The other 24 topics comprise 12 exclusions, ten unavailable triggers
and two implementation inspections. The first implementation questions
concern broker refusals without a matching return code, denial of a
publication after successful connection and transient inbound failures.
Testing those paths requires an explicit policy or fault input. Neither
a malformed connection nor an exhausted outbound packet identifier
establishes the broker behavior. The [register](requirements.csv)
preserves every existing direct link. It updates the evidence digests
for the three new examples and two previously linked topics.

## Reproduction and limits

The [checks](checks.csv) use the candidate files on top of
`d3550f365634e3f30bcfcee970c08e48e8df4b8d`. The table records the source
and log hashes for 31 native fixtures and four scenario scripts in debug
and release. The [22 negative controls](controls.csv) changed only copies
of the observations. Substituting a recorded Read for each Toggle in
turn triggered the expected failure in both packet representations and
both builds. Removing the first Bluetooth drop also failed both checks.
These controls measure the checkers' sensitivity to those changes.

The [review records](reviews.csv) and [claims](claims.csv) include
the register and the scenario script shared by the three new examples.
Each review context is qualified by review number because short agent
names can recur across sessions. A fresh reviewer repeated the Thread
review after an initial reader encountered previous claims. Only the
independent replacement contributed a verdict. The [earlier assessment](../../../../doc/project/evidence/conformance/campaigns/assessment-61/README.md)
retains its own counts and input revisions.
