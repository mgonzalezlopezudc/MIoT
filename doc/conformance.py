# SPDX-License-Identifier: LGPL-3.0-or-later
"""Stage a self-contained snapshot of the published qualification evidence."""

import csv
import json
from pathlib import Path

DOC = Path(__file__).resolve().parent
REPORTS = DOC.parent / "tests/reports/black-box"
INDEX = DOC / "project/evidence/conformance"


def rows(path):
    with path.open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream))


def render(target):
    # Early reports were deltas. Count each stable identifier once, keeping
    # the most recent assessment available at the time of each review.
    catalog = {}
    history = []
    for path in sorted(REPORTS.glob("[0-9][0-9]/requirements.csv")):
        if int(path.parent.name) > 35:
            break
        for row in rows(path):
            catalog[row["requirement"]] = row
        history.append([path.parent.name, len(catalog), sum(bool(r["examples"]) for r in catalog.values())])

    audit = REPORTS / "36"
    review = REPORTS / "34"
    claims = {r["id"]: r for r in rows(audit / "claims.csv")}
    for row in rows(audit / "findings.csv"):
        claims[row["id"]]["finding"] = row["finding"]
        claims[row["id"]]["priority"] = row["priority"]
    results = {r["file"]: [r["debug"], r["release"]] for r in rows(audit / "native.csv")}
    # Refuse to publish a mixture of results from different snapshots.
    if set(results) != {r["file"] for r in claims.values() if r["file"].endswith(".test")}:
        raise ValueError("Native results do not match the qualification inventory")
    coverage = {r["requirement"]: r for r in rows(audit / "coverage.csv")}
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
    data = {
        "revision": (audit / "revision.txt").read_text().strip(),
        "catalog": list(catalog.values()),
        "history": history,
        "claims": claims,
        "results": results,
        "locations": list(locations.values()),
        "mqtt": rows(INDEX / "mqtt5.csv"),
        "peers": rows(review / "peers.csv"),
    }
    # No fetch requests. Offline copies must work directly via file://.
    payload = json.dumps(data, ensure_ascii=False, separators=(",", ":")).replace("<", r"\u003c")
    target.write_text(
        '<script type="application/json" id="qualification-data">' + payload + "</script>\n",
        encoding="utf-8",
    )
