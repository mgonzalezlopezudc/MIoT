# MIoT standards evidence

Use the [edition index](index.md) or [CSV inventory](inventory.csv) to find a
source and the requirements that cite it. Each edition's `requirements.csv`
retains the catalog, identifier, locator and topic from the
[requirement register](../../../../tests/quality/requirements.csv).
Follow the catalog and identifier back to that register for scope, reasoning
and evidence. A row citing multiple editions appears in each of them.
Count each register entry once when reporting coverage.

The [conformance summary](../conformance/status.md) separates applicability,
source availability, evidence, execution and verdicts. It also distinguishes
target depth from the level reported for a specific profile.

The [source locator](../conformance/README.md) provides a second way to
explore selected editions. It identifies language that warrants review.
A sentence with a modal verb may contain several obligations, while a
table may specify a packet layout without any such verb. The number of
locations therefore cannot measure conformance.

## Check edition scope

The [scope table](scope.md) pairs every pinned edition with its register
groups or an explicit decision. For example, RFC 8824 applies only when
CoAP compression rules are provisioned. The archive alone cannot tell
you whether a scenario uses those rules.

When adding a source without registered topics, record its disposition,
profile and rationale in [scope.csv](scope.csv) unless the [original
assessment](../conformance/campaigns/assessment-61/editions.csv) already
covers it. Keep that assessment unchanged. The generator rejects missing,
duplicate and unknown decisions. Additions and updates need a catalog,
and dependencies need statements paired with inspections. Run the
archive check below to detect documents missing from the public source
records.

For conditional and excluded RFCs, [profiles.csv](profiles.csv) records
the current assessment alongside the original decision. Each row points
to an implementation file and a text fragment in it. For example, the
Thread border scenario sends multicast DNS queries, while provisioning a
service name alone would leave that question open. An active profile
needs a statement catalog and a matching inspection for each statement.
When changing the selected scenarios, revisit the reasons even if the
text fragments still match.

## Read a source statement

A catalog can contain selected statements before an edition has any
reviewed test topics. In that case the [index](index.md) links to the
catalog and leaves the requirement count blank with a dash. The
`statements.csv` in each such edition is maintained from the original
source. Each identifier covers one decision under stated conditions.
A decision can combine related fields or conditions from several clauses.
The selection is incomplete and its row count cannot measure compliance.

**Required** includes prohibitions. **Recommended** permits justified
departures and **Permitted** identifies an option. **Algorithm** and
**Format** describe specified behavior or structure without attributing
a particular modal verb to the source. **Default** applies until a valid
override. Refer to the cited clauses for exceptions and related duties.

For example, the [MRHOF rule](rfc/rfc6719/catalog.md#rfc6719-retain)
permits retaining the current parent for a small improvement. The
[implementation review](../conformance/inspection.md#rfc6719) records
the policy MIoT selects. Requiring every implementation to retain the
parent would reject another permitted choice.

## Follow an identifier

The generated Markdown catalogs give each registered topic a stable
anchor. For example, the [Observe cancellation entry](rfc/rfc7641/catalog.md#rfc7641-cancel-1)
gives the clauses to read. Its register group links to the examples and
limits in [the standards report](../../../../tests/STANDARDS.md#rfc7641).
The catalogs mirror the reviewed selection. An exhaustive list of
obligations would also need to cover other roles, options and exceptions.

The [enhanced frames](ieee/802.15.4-2024/interpretations.md),
[address definitions](ieee/802.15.4-2024/addresses.md) and
[DTLS extension references](rfc/rfc9147/extensions.md) keep identifiers
from earlier INET reports separate from the live register.

## Reproduce the inventory

Each `sources.csv` records a document ID, archive-relative original and
processed manifest paths, the SHA-256 digest of the original and a page
selection. The [Bluetooth Core 5.4 source list](bluetooth/core-5.4/sources.csv)
groups the volumes and parts used here. The locator separately pins the
specific input text it consumes, which may be an extraction of a PDF.

Run the following from the checkout root. The first two commands work
offline without private sources. The third checks the project archive and
exports section and object locations to a new directory.

```sh
python3 doc/project/evidence/standard/requirements.py
../standards-tools/bin/standards-inventory .
../standards-tools/bin/standards-inventory . --archive ../MIoT-standards --locations out/standard-locations
```

The first command checks the generated CSV and Markdown files as well as
edition links and anchors in the model, protocol and fixture documentation.
It also checks that each selected source statement has one
[inspection](../conformance/inspection.csv) with an existing source file
and marker. Edit the input CSV files to change a selection or inspection.
After any such edit or a register change, review the affected citations and run
`python3 doc/project/evidence/standard/requirements.py --write`.
Refresh the index with `../standards-tools/bin/standards-inventory . --write`.
Keep originals, processed documents and worksheets private.

## Find a passage without a clause match

Search all pages with
`../standards-tools/bin/standards-pages ../MIoT-standards --search retransmission --document rfc7252`.
Use the returned page and document ID to check the original. A page can
contain references to a clause as well as its defining text.
