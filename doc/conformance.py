# SPDX-License-Identifier: LGPL-3.0-or-later
"""Stage a self-contained snapshot of the published qualification evidence."""

import csv
import json
import re
from pathlib import Path

DOC = Path(__file__).resolve().parent
REPORTS = DOC.parent / "tests/reports/black-box"
INDEX = DOC / "project/evidence/conformance"


def rows(path):
    with path.open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream))


def indexed(path, field):
    records = rows(path)
    result = {row[field]: row for row in records}
    if len(result) != len(records):
        raise ValueError(f"Duplicate {field} in {path}")
    return result


def render(target):
    # A revision file identifies a full qualification. A partial follow-up
    # can update claims or rerun a few fixtures without replacing that audit.
    audit = max(REPORTS.glob("[0-9][0-9]/revision.txt")).parent
    revision = (audit / "revision.txt").read_text().strip()
    if not re.fullmatch(r"[0-9a-f]{40}", revision):
        raise ValueError(f"Invalid qualification revision in {audit}")

    # Early reports were deltas. Count each stable identifier once, keeping
    # the most recent assessment available at the time of each review.
    catalog = {}
    history = []
    registers = sorted(REPORTS.glob("[0-9][0-9]/requirements.csv"))
    for path in registers:
        if path.parent.name > audit.name:
            break
        for row in rows(path):
            catalog[row["requirement"]] = row
        history.append([path.parent.name, len(catalog), sum(bool(r["examples"]) for r in catalog.values())])

    peers = max(p for p in REPORTS.glob("[0-9][0-9]/peers.csv") if p.parent.name <= audit.name)
    claims = indexed(audit / "claims.csv", "id")
    reviewed = indexed(audit / "audit.csv", "file")
    findings = indexed(audit / "findings.csv", "id")
    for row in findings.values():
        if claims[row["id"]]["file"] != row["file"]:
            raise ValueError(f"Finding attributed to the wrong file for {row['id']}")
        claims[row["id"]]["finding"] = row["finding"]
        claims[row["id"]]["priority"] = row["priority"]
    native = indexed(audit / "native.csv", "file")
    results = {name: [row["debug"], row["release"]] for name, row in native.items()}
    by_file = {}
    for key, row in claims.items():
        by_file.setdefault(row["file"], set()).add(key)
    if by_file.keys() != reviewed.keys():
        raise ValueError("Audit and claim inventories differ")
    for name, ids in by_file.items():
        record = reviewed[name]
        if ids != set(record["claims"].split()) or ids.intersection(findings) != set(record["flagged"].split()):
            raise ValueError(f"Audit claims or findings disagree for {name}")
        if name in native and native[name]["sha256"] != record["sha256"]:
            raise ValueError(f"Native and reviewed source hashes differ for {name}")
    # Refuse to publish a mixture of results from different snapshots.
    if set(results) != {r["file"] for r in claims.values() if r["file"].endswith(".test")}:
        raise ValueError("Native results do not match the qualification inventory")
    coverage = indexed(audit / "coverage.csv", "requirement")
    if catalog.keys() != coverage.keys():
        raise ValueError("Catalog and qualification cover different requirements")
    for key, row in catalog.items():
        links = row["examples"].split()
        flagged = [name for name in links if "finding" in claims[name]]
        clear = [name for name in links if "finding" not in claims[name]]
        if flagged != coverage[key]["flagged"].split() or clear != coverage[key]["unflagged"].split():
            raise ValueError(f"Review flags disagree for {key}")
    # Group modal occurrences for browsing. Do not turn a shared locator into
    # a direct evidence link or combine clauses from different editions.
    locations = {}
    fields = ("edition", "clause", "profile", "scope", "boundary", "owner", "clause_leads")
    for row in rows(INDEX / "locations.csv"):
        key = tuple(row[name] for name in fields)
        if key not in locations:
            locations[key] = {name: row[name] for name in fields}
            locations[key]["count"] = 0
        locations[key]["count"] += 1
    questions = indexed(INDEX / "questions.csv", "edition")
    if questions.keys() != indexed(INDEX / "sources.csv", "edition").keys():
        raise ValueError("Review questions and source editions differ")
    data = {
        "revision": revision,
        "qualification": audit.name,
        "latestRegister": registers[-1].parent.name,
        "catalog": list(catalog.values()),
        "history": history,
        "claims": claims,
        "results": results,
        "locations": list(locations.values()),
        "mqtt": rows(INDEX / "mqtt5.csv"),
        "peers": rows(peers),
        "questions": list(questions.values()),
    }
    # No fetch requests. Offline copies must work directly via file://.
    payload = json.dumps(data, ensure_ascii=False, separators=(",", ":")).replace("<", r"\u003c")
    target.write_text(
        '<script type="application/json" id="qualification-data">' + payload + "</script>\n",
        encoding="utf-8",
    )
