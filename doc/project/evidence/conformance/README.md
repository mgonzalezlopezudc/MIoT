# Finding a requirement in the standards

Use the [register](../../../../tests/quality/requirements.csv) for the behaviors with
reviewed decisions. Use this index to find obligations the register may miss.
The two have different units. A packet format can occupy a table without a
single modal verb. One sentence can impose several duties on different peers.

See the [conformance summary](status.md) for a breakdown of the live
register by profile, evidence and run links. The [depth plan](depth.md)
sets priorities for the live port. The [CoAP and MQTT campaign](campaigns/2026-12-31/README.md)
records its first assessments and the files executed in both modes.
The [profile assessment](campaigns/assessment-61/README.md) follows all
620 topics through the independent qualification and subsequent repairs.

[Review 66](../../../../tests/reports/black-box/66/README.md) records the
subsequent rechecks and the first direct examples for three more topics.
See the [remaining work](../../../../tests/reports/black-box/66/topics.csv)
for the current scope and next check for each of the 27 former gaps.

## Start with the edition

[Source fingerprints](sources.csv) identify 74 reference inputs in the local archive. The [standards inventory](../standard/README.md) provides edition navigation. Keep edition
boundaries intact. For example, a test of the TLS 1.3 structures cited by DTLS
1.3 against RFC 8446 does not automatically cover RFC 9846. RFC numbers refer
to the [RFC Editor text editions](https://www.rfc-editor.org/).
The other inputs are the [MQTT-SN 1.2 specification](https://mqtt.org/mqtt-specification/),
[OASIS MQTT 3.1.1](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html)
and [5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html),
IEEE Std 802.15.4-2024, [Bluetooth Core 5.4](https://www.bluetooth.com/specifications/specs/core-specification-5-4/),
[LoRaWAN TS001-1.0.4](https://resources.lora-alliance.org/technical-specifications/ts001-1-0-4-lorawan-l2-1-0-4-specification)
and [OMA LwM2M 1.2.2](https://www.openmobilealliance.org/release/LightweightM2M/)
Core and Transport dated 13 June 2024.

### MQTT

For 3.1.1, filter the register on `mqtt311`. The HTML body and the summary appendix independently yield the same 141 identifiers after normalizing the extra dot in `MQTT-3.3.1.-1`. Two identifiers break the usual pattern.
Both texts print `MQTT-3.1.2.7` for the retained-message rule in §3.1.2.4
and `MQTT-3-8.3-4` for the SUBSCRIBE rule in §3.8.3. Read the latter
across the line break in the body. The printed ID alone cannot reliably
supply the clause number.

The owner is the
MQTT implementation under `src/miot/applications/mqtt`. Each example names
claims with an observation and limits. For rows without an example the basis
records the reason and the behavior to investigate.

[MQTT 5.0](mqtt5.csv) lists 252 printed identifiers for 251 rules. The
ordered stream requirement appears as MQTT-4.2-1 and MQTT-4.2.0-1. The
CONNACK table uses the appendix spelling MQTT-3.2.2-8 for the truncated
body marker. The owner and applicability columns record static implementation
leads. Read the exception and follow-up even for an implemented operation.
Evidence IDs lead to selected examples in the register. A codec check of
an advertised limit leaves peer enforcement open. Empty evidence means
there is no assigned example for this statement.

### Other profiles

[Clause locations](locations.csv) record explicit modal occurrences in
72 inputs. For instance, find RFC 8200, clause 4.5. The first and later
fragments can carry different header chains. Compare the conditions on the
particular occurrence with the linked reassembly examples. A test of overlap
does not provide evidence about the timeout. The links are deliberately
clause-level leads. An empty field means no matching locator was found.

* Use edition, clause and ordinal together. The ordinal counts matched
  expressions, starting at one in a clause. The hash identifies the
  whitespace-normalized source line or HTML block. Text inputs also give
  the physical line number in the pinned extraction.
* The owner is a first place to investigate under `src/miot`. Scope is a
  screening decision. Check role, negotiated options, exclusions and the
  actual trigger before deciding applicability. Partial includes abstractions
  such as simulated security. Verify a proposed exclusion against the
  profile before dropping it.
* For each lead, inspect the [claims](../../../../tests/quality/claims.csv)
  and the latest [independent findings](../../../../tests/reports/README.md).
  Record the actual rule, exception, observable counterexample and remaining
  work through the [review workflow](../../../../tests/quality/README.md).
  No locator alone confers coverage.

The scan includes the numbered bodies of the listed RFCs, MQTT-SN clauses
4–7, IEEE clauses 4–32 including TSCH, LoRaWAN device and network rules,
the two OMA specifications, and Bluetooth Vol 6 Part B and Vol 3 Parts A,
C, F and G. It searches uppercase normative vocabulary where the edition
uses it and case-insensitive language for IEEE, Bluetooth, MQTT-SN and
RFCs 8200 and 8201. It can include examples, references, informative
recommendations and repeated text. Line breaks can separate a negation.
Heading extraction, table cells and ranges can lose context. Non-modal
rules, figures, unscanned annexes and referenced documents need separate
review. The work queue remains open until those semantics and each candidate
have been checked against the original. It cannot supply a whole-standard
coverage percentage.

## Design a discriminating check

The [review questions](questions.csv) give one worked starting point for each
of the 74 inputs. Filter by edition. The focus names the relevant section
for that question, the role identifies who acts, and the trigger defines a
situation to construct. The counterexample describes a result worth trying
to provoke. Read the qualification before treating it as a violation.
These are test design prompts. Some illustrate excluded operations.

For example, consider the two four-bit UDP port suffixes in RFC 6282
§4.3. If both suffixes are 3, a decoder that swaps the two ports gives
the expected answer. Use 3 and 9 instead. Pass the decoder bytes formed
independently of the encoder, since an encoder with the same swap could
hide the defect. This distinguishes the order of the nibbles in that
encoding. It leaves the choice of compression mode and checksum handling
open.

To work from the original text, generate a **private worksheet** using the
command below. The 72 documents without OASIS statement IDs yield 4,976
numbered sections in these extractions. Of these, 2,108 have no matched
modal expression. Include them when checking field definitions, enumerated
values, diagrams and tables. Look back at the original when text
extraction loses the layout.

~~~sh
dir=doc/project/evidence/conformance
uv run --no-project --with beautifulsoup4 --with lxml python "$dir/locate.py" out/standards --worksheet
jq 'select(.clause == "4.3")' out/standards/rfc-6282.jsonl
~~~

For these 72 inputs each JSON line groups the extracted blocks in one numbered section.
The occurrence's zero-based block index and character offset point at
the exact spelling in the local text. Ordinals in the public index start
at one. Read surrounding blocks for conditions, negation and exceptions.
The example question applies only to its stated focus. A section with
no matched words has an empty occurrences list. For MQTT, each line instead pairs an inventory entry with the occurrences
of its printed identifier. Both MQTT worksheets use the enclosing HTML paragraph or list item. Check
the original section for conditions outside that excerpt. The two
identifiers for the ordered stream rule share one paragraph.

~~~sh
jq 'select(.entry.statement == "MQTT-3.1.2-20")' out/standards/mqtt5.html.jsonl
jq 'select(.entry.requirement == "MQTT-3-8.3-4")' out/standards/mqtt311.html.jsonl
~~~

Keep the worksheet under ignored `out/` or outside the repository. It
includes original text and must stay local. The generator checks the
source fingerprints before using the extracts. To review a different
edition, keep its decisions and fingerprints separate.

## Rebuild the index

The locator uses `../MIoT-standards` beside the main checkout, including when
run in a linked worktree. Use `--archive PATH` or set `MIOT_STANDARDS_ROOT` to use another archive.
[Sources](sources.csv) identifies the archive paths and pins each input. For
PDF extracts, the script also checks `corpus.json` against both the original
PDF and processed text. It refuses mismatched fingerprints on every run.
Keep licensed inputs and worksheets local.

The archive replaces the older MQTT 3.1.1 PDF text with the OASIS HTML and
uses new MQTT-SN and LoRaWAN PDF extractions. Their previous fingerprints are
retained in [sources-historical.csv](sources-historical.csv). Physical line
numbers in the current index refer to the current extracts. The modal counts
remain unchanged. The MQTT 5.0 assessments are hand-curated input. The script
checks the identifier sets and evidence references against the register.

```sh
dir=doc/project/evidence/conformance
uv run --no-project --with beautifulsoup4 --with lxml python "$dir/locate.py" out/miot-index
diff "$dir/sources.csv" out/miot-index/sources.csv
diff "$dir/locations.csv" out/miot-index/locations.csv
```
