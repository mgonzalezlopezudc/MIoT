# Review 64 · Protocol order and peer roles

[Seven independent reviews](reviews.csv) cover [13 claims](claims.csv)
at `4448b2469dd1ad87fecfd63cb5ec6e0af4113a3c`. All [six fixtures](checks.csv) passed
in debug and release using the [isolated builds](libraries.sha256).
The [hosted run](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52998580695) also selects the fixture with the revised MQTT 5.0 claim.
The [register](requirements.csv) retains all 620 topics. Nine evidence
digests changed. They cover 28 distinct directly linked claims in 24 files.

| Earlier challenge | Follow-up and limit |
| --- | --- |
| lr-mesh-6p-concurrent-reset | The original two Requests had the same type and sequence number. That also matches the duplicate rule in RFC 8480 §3.4.6.1. Both concurrency fixtures now use distinct sequence numbers. They require RC_RESET for the second transaction, and compare the schedules around send reports. The responder check does not exercise initiator rollback. |
| mqtt-058 | Wait 200 ms after CONNACK before sending the gateway PINGREQ. Observe the request at the client before its compact PINGRESP. The compact Length encoding and deadlines are local choices. |
| mqttsn-ping-retry | Reply to the first retry in one cycle. In the next, withhold that reply and observe the second retry before answering. This separates reply-driven cancellation from a client that always stops at one retry. |
| dtls-107 | After CertificateRequest, select the first outgoing CertificateVerify and assert that Certificate was seen first. A filter alone could skip an early attempt. The observation covers sender-side order, with adjacency and peer validation outside the check. |
| lr-disconnect-client | Remove the server-only closure citation from the client claim. Flag validation is mandatory for both roles. MQTT 5.0 §4.13.1 recommends client closure and an error notice. The existing compact response and TCP deadlines describe the selected profile. |

A local negative control disabled recognition of Certificate in the
observer while leaving the simulated exchange unchanged. Both modes
failed the required completion marker. This challenges the check without
testing cryptographic behavior.

[Review 61](../61/README.md) retains the original findings. The
[assessment](../../../../doc/project/evidence/conformance/campaigns/assessment-61/README.md)
connects each current direct example with its evidence and limitations.
