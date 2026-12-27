#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Validate the reviewed requirement links and generate tests/STANDARDS.md."""
import argparse
import csv
import hashlib
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
HISTORY = HERE.parent / "reports/black-box"
OUTPUT = HERE.parent / "STANDARDS.md"
FIELDS = ["catalog", "requirement", "catalog_locator", "topic", "examples", "related",
          "scope", "basis", "evidence_sha256"]
SCOPES = ("example", "implemented", "partial", "unsupported", "outside", "unverified")


def rows(path):
    with path.open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream))


def history():
    latest = {}
    counts = []
    for path in sorted(HISTORY.glob("[0-9][0-9]/requirements.csv")):
        for row in rows(path):
            latest[row["requirement"]] = row
        counts.append((path.parent.name, len(latest), sum(bool(r["examples"].split()) for r in latest.values())))
    return latest, counts


def evidence(ids, claims, fingerprints):
    """Bind each direct claim to its reviewed file and complete claim set."""
    if not ids:
        return ""
    records = []
    for key in sorted(ids):
        row = claims[key]
        if row["verdict"] != "supported":
            raise ValueError(f"{key} is not a supported standards example")
        records.append(f"{key} {row['file']} {fingerprints[row['file']]}\n")
    return hashlib.sha256("".join(records).encode()).hexdigest()


def validate(register, claims, fingerprints, previous):
    seen = set()
    for row in register:
        if list(row) != FIELDS or None in row.values() or any(not row[k].strip() for k in FIELDS[:4] + ["basis"]):
            raise ValueError(f"Incomplete requirement row {row}")
        key = row["requirement"]
        if key in seen:
            raise ValueError(f"Duplicate requirement {key}")
        seen.add(key)
        if key in previous and previous[key]["catalog"] != row["catalog"]:
            raise ValueError(f"Changed catalog for {key}")
        direct = row["examples"].split()
        linked = direct + row["related"].split()
        if len(set(linked)) != len(linked) or set(linked) - claims.keys():
            raise ValueError(f"Duplicate or unknown claim in {key}: {linked}")
        if row["scope"] not in SCOPES or bool(direct) != (row["scope"] == "example"):
            raise ValueError(f"Inconsistent scope for {key}")
        # A reviewed explanation must travel with the mapping. A valid
        # digest for the remaining examples cannot explain a disappearing one.
        if key in previous:
            removed = set(previous[key]["examples"].split()) - set(direct)
            for claim in sorted(removed):
                marker = f"Retired {claim} because "
                if not any(sentence.startswith(marker) and sentence[len(marker):].strip()
                           for sentence in row["basis"].split(". ")):
                    raise ValueError(f"{key} lost direct example {claim}. Explain with '{marker}...' in basis")
        digest = evidence(direct, claims, fingerprints)
        if row["evidence_sha256"] != digest:
            raise ValueError(f"Stale evidence for {key}. Review the links before recording {digest!r}")
    if previous.keys() - seen:
        raise ValueError(f"Missing historical requirements: {sorted(previous.keys() - seen)}")


def table_counts(register):
    counts = Counter(row["scope"] for row in register)
    return " | ".join(str(counts[k]) for k in SCOPES) + f" | {len(register)}"


def render(register, claims, previous, counts):
    direct = {row["requirement"] for row in register if row["examples"].split()}
    old = {key for key, row in previous.items() if row["examples"].split()}
    catalogs = sorted({row["catalog"] for row in register})
    lines = [
        "# Standards examples and outstanding work",
        "",
        f"**{len(direct)} of {len(register)} catalog entries have a directly reviewed example.** "
        "One entry can cover several behaviors. An example checks a specific input or decision. "
        "It does not establish implementation completeness or a passing simulation.",
        "",
        "The [requirement register](quality/requirements.csv) gives every locator, related claim and "
        "scope decision. The [claim register](quality/claims.csv) records observations and limits. "
        "See [qualification reports](reports/README.md) for run results.",
        "",
        "## Where to add tests",
        "",
        "- **Implemented** identifies an owner or check in the linked model records without a direct "
        "black-box example in this catalog. Inspect that candidate first.",
        "- **Partial** means the available profile or evidence covers only part of the topic. "
        "Confirm the relevant branch before designing a fixture.",
        "- **Unsupported** identifies a missing capability in the selected binding.",
        "- **Outside** applies when the profile excludes the required role or transport.",
        "- **Unverified** means the available records do not establish which part of this condition applies.",
        "",
        "Related claims are leads only. The MQTT 5, Bluetooth LE and LoRaWAN lists are selected "
        "topics from [review 29](reports/black-box/29/README.md), not whole specifications.",
        "",
        "| Catalog | Example | Implemented | Partial | Unsupported | Outside | Unverified | Total |",
        "| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |",
    ]
    for catalog in catalogs:
        group = [r for r in register if r["catalog"] == catalog]
        lines.append(f"| [{catalog}](#{catalog.replace('.', '')}) | {table_counts(group)} |")
    lines.extend([f"| All | {table_counts(register)} |", "", "## Change since each review", "",
                  "The running total uses the last available row for each requirement through that review. "
                  "New catalogs change the denominator.", "",
                  "| Through review | Direct | Entries |", "| --- | ---: | ---: |"])
    for number, total, covered in counts:
        lines.append(f"| [{number}](reports/black-box/{number}/requirements.csv) | {covered} | {total} |")
    lines.extend([f"| Current | {len(direct)} | {len(register)} |", ""])
    for label, keys in (("Gained", direct - old), ("Lost", old - direct)):
        items = ", ".join(sorted(keys)) or "none"
        lines.extend([f"**{label} since the last snapshot** — {items}.", ""])
    lines += ["## Evidence by requirement", "",
              "Each link opens the test. Search its claim ID in the register for the exact check. "
              "A gap names the source for its classification.", ""]
    for catalog in catalogs:
        lines += [f"### {catalog}", "", "| ID | Clause | Topic | Direct examples or gap |",
                  "| --- | --- | --- | --- |"]
        for row in register:
            if row["catalog"] != catalog:
                continue
            links = ", ".join(f"[{key}](../{claims[key]['file']})" for key in row["examples"].split())
            cell = links or f"**{row['scope']}** — {row['basis']}"
            values = [row["requirement"], row["catalog_locator"], row["topic"], cell]
            lines.append("| " + " | ".join(v.replace("|", "\\|") for v in values) + " |")
        lines.append("")
    return "\n".join(lines)


def inputs():
    claims = {r["id"]: r for r in rows(HERE / "claims.csv")}
    fingerprints = {}
    for line in (HERE / "baseline.sha256").read_text().splitlines():
        digest, path = line.split("  ", 1)
        fingerprints[path] = digest
    fingerprints.update({r["file"]: r["sha256"] for r in rows(HERE / "reviews.csv")})
    return claims, fingerprints


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="regenerate the Markdown summary only")
    args = parser.parse_args()
    claims, fingerprints = inputs()
    previous, counts = history()
    register = rows(HERE / "requirements.csv")
    validate(register, claims, fingerprints, previous)
    text = render(register, claims, previous, counts)
    if args.write:
        OUTPUT.write_text(text, encoding="utf-8")
    elif OUTPUT.read_text(encoding="utf-8") != text:
        raise SystemExit("Stale tests/STANDARDS.md. Run python3 tests/quality/check_standards.py --write")
    print(f"Checked {len(register)} requirement mappings.")


if __name__ == "__main__":
    main()
