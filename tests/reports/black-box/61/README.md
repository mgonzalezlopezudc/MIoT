# Review 61 · Independent suite qualification

This review freezes MIoT at `cee7e65d1980589d205b2e766435c3f8de80c2b5`.
It assesses what the checks could establish at that revision. The
[follow-up](../62/README.md) records the first corrections. A passing
execution can coexist with a challenge to what the assertion proves.

## Evidence and findings

All 808 native fixtures passed in each build. Independent review
challenged 53 of 1,484 claims. Of 610 topics, 562 have only
unchallenged examples, 7 retain both kinds, 14 rely entirely on
challenged examples and 27 have no direct example. Treat the 14 as
the first follow-up priority. The count measures weaknesses in the evidence.

The [audit](audit.csv) records a source hash, claim fingerprint, reviewer
context, observation and limit for each of 963 files. Each of 33 disjoint
batches had a fresh independent reviewer. Reviewers first examined the
fixture and its test-side dependencies, then compared their observations
with the [1,484 claims](claims.csv). They had the original standards for
checking the role, trigger and force of a rule. The review did not use
implementation behavior as the expected outcome.
The workflow had a fresh separate review because a preview exposed one
claim before the first reviewer successfully saved the batch notes. Only
the independent replacement is counted for that file.

The [findings](findings.csv) give counterexamples or qualifications for
the challenged claims. Priority 1 means that at least one topic depends
entirely on challenged examples. Priority 2 retains another example.
Priority 3 flags a supported claim without a direct register link.
Priority 4 covers other claims. [Coverage](coverage.csv) partitions the
examples of each [registered topic](requirements.csv) without counting
indirect leads. An unflagged sample does not settle a whole clause.
[Comparison](comparison.csv) follows the IDs challenged in review 55.
An empty current finding means this review raised no challenge to that
ID. It does not certify resolution of every earlier concern.

The register reviewer checked the current structure and links. A separate
comparison with review 59 confirmed all 610 IDs and exactly three changed
rows. BLE54-ENHANCED-RTX and RPL-DODAG-CHOICE gained related observations.
RFC9175-PROXY-TAG retained its direct claim with a changed fingerprint.
The register matches review 60.

## Execution

Both jobs in the [hosted run](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52984373624)
passed all [808 native fixtures](native.csv). The jobs ran at
`9d4a6c92968a0c085ba698dee097cb296c2b7367`. The only differences through
the reviewed revision were eight files under
`doc/project/evidence/conformance/`. The jobs used identical native
inputs. The debug and release logs each contain 808 named successes and
808 aggregate successes. Their basename multisets match the tracked
inventory. Two names, LowpanStatefulContexts and LowpanUdpNhc, occur
twice each. The selector uses full paths, while the named log markers
alone cannot distinguish their directories. The runner checks ordered
run numbers and one success per run for fixtures with explicit selections.
A partial local repeat is excluded from these totals.

Local supplemental runs used OMNeT++ 6.5.0 (build ccd51e11a4), INET
4.8.0 (`d32fbda99f64004f9797f40da6626b1b390cf033`) and the [pinned
libraries](libraries.sha256). In each mode [27 scripts](scripts.csv)
passed. The [case list](scenarios.csv) counts 25 at script granularity,
20 examples, four LoRaWAN cases and 16 additional serialized DTLS cases.
The [DTLS endpoint measurements](dtls.csv) agree across modes. Twelve
configurations used 1.3, three used 1.2 and one offered both to a 1.2
server. These are simulated protocol exchanges.

All 38 application traces matched the saved replay. The release controls
detected [seven changed measurements, seven fixture mutations and seven
model mutations](controls.csv). They establish sensitivity to those
specific faults only.

## Independent observations

The [peer checks](peers.csv) distinguish a UDP exchange from offline
decoding. Both builds reproduced the [six CoAP packet pairs](replay.csv)
in the earlier campaign. The server received both bodies. This revision
checked the replies at the decoder. Review 62 also follows them into
the running simulation.

The four SenML values came from the fixed vector in
`Lwm2mSenmlValues.test` with SHA-256
`e842d690067d4ef7a5c27772177fc3a236e6e54dcf833b8fbc8aabd6b41d13f3`.
The one-record ACK capture had SHA-256
`223f9759a5854a41dd4f565720072a1ea9cc7438839418abab986457a698df11`.

For the [sender captures](sender.csv), the original run IDs and revision
remain attached to each row. The captures came from `cd9a96d3`. We
verified the hashes of the captures, checker, fixture and MIoT libraries
against the archived record before rerunning Scapy 2.8.0. The decoder
found one, two or three DATA attempts with sequence number 117. The first
two cases each have two ACK records. The last has none. The records
establish ACK presence and correlation, leaving the number of distinct
ACK transmissions open.
