# Independent test reviews

A fixture may have changed since a review. For current claims, check
[test status](../STATUS.md). For changes, follow the [review
workflow](../quality/README.md). Each report records the sources the
reviewers saw, what they checked and where the evidence stopped.

| Review | Scope | Findings |
| --- | --- | --- |
| [06 · PCAP reader, 26 December 2026](black-box/06/README.md) | Stock complete records and opt-in MIoT capture boundaries | Both fixtures passed in debug and release. The original truncated-record failure remains reproducible with INET 4.8.0. |
| [04 · DTLS and CoAP reruns, 26 December 2026](black-box/04/README.md) | Model changes with unchanged tests | All three protocol failures from review 03 passed in debug and release. The stock INET capture failure persists. |
| [03 · Individual standards reviews, 26 December 2026](black-box/03/README.md) | 231 fresh file reviews and a [matrix of 481 catalog entries](black-box/03/requirements.csv) | [749 of 753 debug fixtures passed](black-box/03/native.csv). Three fixtures expose DTLS and CoAP discrepancies. One INET failure persists. |
| [02 · Standards audit, 26 December 2026](black-box/02/README.md) | 828 claims across 789 files in eight independent batches | [233 direct checks, 255 partial checks, 193 model or tool checks and 147 gaps](black-box/02/assessments.csv). All 254 focused debug reruns passed. |
| [01 · 26 December 2026](black-box/01/README.md) | 785 existing files, then individual reviews of 17 changed and four new files | [751 of 752 debug fixtures passed](black-box/01/native.csv). One stock INET capture issue and 156 weak claims remained. |

For a new suite review, add the next numbered directory under `black-box/`.
Include the input revision, evidence, reference editions where relevant,
execution environment and limitations. Keep follow-ups with that review.
Link the new report here and in the introduction to [STATUS.md](../STATUS.md).
