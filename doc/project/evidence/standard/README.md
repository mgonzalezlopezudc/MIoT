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

After a register change, review the affected citations and run
`python3 doc/project/evidence/standard/requirements.py --write`.
Refresh the index with `../standards-tools/bin/standards-inventory . --write`.
Keep originals, processed documents and worksheets private.

## Find a passage without a clause match

Search all pages with
`../standards-tools/bin/standards-pages ../MIoT-standards --search retransmission --document rfc7252`.
Use the returned page and document ID to check the original. A page can
contain references to a clause as well as its defining text.
