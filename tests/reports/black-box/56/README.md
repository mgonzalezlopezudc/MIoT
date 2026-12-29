# Review 56 · Follow-up on nine qualification findings

This review revisits nine of the [77 findings in qualification 55](../55/findings.csv).
The five native fixtures passed in [both builds](native.csv). The updated
Thread checker passed [44 saved runs](checks.csv), and all 14 temporary
faults produced the required diagnostics. These results belong to the
revised [sources and claims](claims.csv) identified by the [review
fingerprints](reviews.csv). The full-suite results and challenge counts
for revision `997ad463` remain unchanged.

## Five findings that also appeared in qualification 52

| Claim | What the revised fixture observes |
| --- | --- |
| `gk-J-distributor` | A lower-priority event at the time of the first router advertisement checks that the receiver has neither context. The unversioned advertisement offers CID 6. Only the later versioned offer installs CID 5. |
| `dtls-160` | The 100-byte reassembly observation arms the guard in its own callback. This closes the gap in which a synchronous release could occur before the next scheduled action. |
| `dtls-274` | The tap must select an epoch-three ACK for dropping. Six 30 ms processing samples are counted across two successful requests without assigning individual samples to operations. |
| `mqtt-016` | A dedicated 200 ms window counts overlap deliveries. Distinct payload markers separate this window from two later QoS 1 inputs. Each later input requires both a PUBACK and a matching publication. |
| `radio-028` | Both same-PAN and foreign-PAN cases require a decoded response offering address 0x66 at the device MAC. The retained short address must still be 0x43. |

## Other findings

For `thread-flight-reuse`, both children poll with short address 0x0401.
The revised checker pairs each parent observation with the appropriate
child's local submission and callback. Reassigning the replacement
child's callbacks to the retired child made the saved-trace check fail.
This is a replay of the original traffic, with no change to the model.

For `lr-mutations`, the relocation fault now targets the slot selected
by ADD. For `model-faults`, the wrong conflict response must name
sequence zero, matching the concurrent test's two requests. All seven
probe faults and seven model faults were detected in release mode.
The latter checks use isolated source copies.

For `standards-index`, five [6P explanations](requirements.csv) now
describe the candidate selection, LIST result, relocation to (262,6),
deletion and concurrent requests in the fixtures. The router advertisement
entry distinguishes its two context identifiers. Eleven evidence digests
changed with the neighbor discovery fixture. All 606 requirements retain
their previous links. Independent review verified 842 direct assignments
to 568 supported claims across 316 files.

The remaining 68 findings are recorded in the original qualification.
This follow-up does not replace a full rerun.
