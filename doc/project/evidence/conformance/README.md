# Finding a requirement in the standards

Use the [register](../../../../tests/quality/requirements.csv) for the behaviors with
reviewed decisions. Use this index to find obligations the register may miss.
The two have different units. A packet format can occupy a table without a
single modal verb. One sentence can impose several duties on different peers.

## Start with the edition

[Source fingerprints](sources.csv) identify 74 reference inputs. Keep edition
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

For 3.1.1, filter the register on `mqtt311`. Its 139 identifiers match the
edition after normalizing the extra dot in MQTT-3.3.1.-1. The body also gives
the canonical form of the appendix misprint MQTT-3-8.3-4. The owner is the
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

## Rebuild the index

Use the named local files in the manifest, including layout-preserving UTF-8
text extracts of the PDFs and the named HTML editions. Keep licensed inputs
local. Changing a text extraction can change line numbers and hashes. The
MQTT 5.0 assessments are hand-curated input. The script checks the identifier
sets and evidence references, then writes the source manifest and locations.

```sh
dir=doc/project/evidence/conformance
uv run --no-project --with beautifulsoup4 --with lxml python "$dir/locate.py" /path/to/corpus /tmp/miot-index
diff "$dir/sources.csv" /tmp/miot-index/sources.csv
diff "$dir/locations.csv" /tmp/miot-index/locations.csv
```
