# Review 57 · Follow-up on the remaining 68 findings

The [resolution table](resolution.csv) accounts for the remaining 68
[findings from qualification 55](../55/findings.csv) across 64 files.
[Review 56](../56/README.md) covered the other nine. Each entry describes
what the revised fixture can establish and where the evidence ends. Some
changes strengthen the observation, while others narrow the conclusion
to the behavior a fixture already observes.

## What changed

The revised 6LoWPAN check exposed a defect in the encoder. An IPv6
fragment with a nonzero offset starts partway through a payload. Its
first bytes can resemble a UDP header. When the fixture supplied such
bytes, the encoder consumed them and failed the expected 48-byte
header-length check. The encoder now stops after the IPv6 and Fragment
headers, preserving the payload. The same fixture checks compression of
UDP after an atomic fragment. Both builds passed after the correction.
This change affects encoding only.

For IEEE 802.15.4, the guaranteed time slot check derives the allocation
from the received beacon before checking transmission timing. The
MQTT-SN checks observe the gateway's reply at the client before looking
for the client's next packet. For the river warning example, the
analysis matches delivered readings to the offered payloads and times
before comparing warning lead times. A counter alone could miss a
substitution in any of these exchanges.

Some boundaries remain important. An empty subscriber history at a
checkpoint establishes what the subscriber had received by that time.
It cannot date a broker transmission. Similarly, a comparison beginning
at the capture reader leaves the bytes upstream of that reader outside
the observation.

## Review and coverage

The [inventory](inventory.csv) identifies 952 files at `c7ba0149ebad7d04b38be31abcdfee06ecb74371`.
It includes a source SHA-256 and a fingerprint that also incorporates the
file's claims. Relative to [qualification 55](../55/audit.csv), 866
fingerprints match, 77 changed and nine files were added. The matching
files retain their previous assessments. The [86 individual reviews](reviews.csv)
cover the changed and added files, including earlier follow-ups. Their
[213 claims](claims.csv) are a subset of the 1,454 registered claims.
Across the inventory, 626 are supported and 828 are regression checks.
These counts describe the scope of the evidence. A passing run cannot
by itself establish standards conformance.

Of the [610 selected requirements](requirements.csv), 581 have direct
examples. The 841 links refer to 567 distinct supported claims in 315
files. The [29 remaining entries](gaps.csv) distinguish twelve outside
the selected profiles, ten unsupported behaviors, five partial
implementations and two implementation properties. For example, a trace
can show a changed forwarding tag, but a single change cannot establish
the method used to generate tags. The table identifies the next useful
observation or source inspection for each entry.

## Execution

The [native results](native.csv) cover 805 fixtures in debug and release.
The runs used OMNeT++ 6.5.0 and INET 4.8.0. Verification combined a full
release pass with targeted reruns after changes, including 123 6LoWPAN
fixtures and all 63 changed or added native fixtures. Debug execution
began in the working checkout and continued in an isolated copy to keep
parallel network layout edits separate. A subset of the DTLS probes
used a precompiled copy of the same test helper with debug assertions.
The results describe a sequence of checks during integration. They do
not represent a clean rebuild and rerun of every scenario at one commit.

The [additional checks](checks.csv) list commands or cases at their
actual granularity. A script may cover several configurations and some
checks use the same packets. The fault controls count as successful only
when the expected diagnostic appeared. The peer generators check
reproducibility of external inputs. The separate loopback exchanges and
native fixtures exercise the simulation.

Of the 324 entries, 199 cover release, 113 cover debug and twelve check
external data. Both modes ran all 22 top-level scenario scripts, the
default BLE suite, 55 LoRaWAN cases and the local peer exchanges.
The BLE checker now matches the complete malformed-header diagnostic,
including channel 4 and length 24. The optional 200-run discovery study
was outside this execution. The release controls detected seven injected
probe faults, seven model faults and seven corrupted measurements.
All 38 application traces matched the stored replays.

The [five field studies](../../../../showcases/field/README.md) contribute
47 release entries. For these entries, success means that the simulation
completed and the analysis could extract its measurements. A run can
meet both conditions even when some application packets never arrive.
