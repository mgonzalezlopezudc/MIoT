# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check scoped judgments against the reviewed register and paired fixture runs."""

import csv
import hashlib
import re
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
REPORTS = ROOT / "tests/reports/black-box"
FIELDS = ["requirement", "review", "verdict", "role", "condition", "finding", "limit"]


def read(path):
    with path.open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    if any(None in r or None in r.values() for r in rows):
        raise ValueError(f"{path}: malformed row")
    return rows


def claim_index(path):
    rows = read(path)
    claims = {r["id"]: r for r in rows}
    if len(claims) != len(rows):
        raise ValueError(f"{path}: duplicate claim")
    return claims


def check_snapshot(topic, snapshot, claims):
    key = topic["requirement"]
    if not (snapshot / "README.md").is_file():
        raise ValueError(f"{key}: missing review {snapshot.name}")
    prior = [r for r in read(snapshot / "requirements.csv") if r["requirement"] == key]
    # Changes to related examples alone leave the direct evidence intact.
    fields = ("catalog", "catalog_locator", "topic", "scope", "examples", "evidence_sha256")
    if len(prior) != 1 or any(prior[0][f] != topic[f] for f in fields):
        raise ValueError(f"{key}: direct evidence differs from review {snapshot.name}")
    checks = read(snapshot / "checks.csv")
    archived = claim_index(snapshot / "claims.csv")
    files = set()
    for claim in topic["examples"].split():
        if claim not in claims or claims[claim] != archived.get(claim) or claims[claim]["verdict"] != "supported":
            raise ValueError(f"{key}: missing or changed direct claim {claim}")
        files.add(claims[claim]["file"])
    if not files:
        raise ValueError(f"{key}: no direct observation")
    for file in files:
        digest = hashlib.sha256((ROOT / file).read_bytes()).hexdigest()
        runs = [r for r in checks if r["file"] == file]
        # Only the single-snapshot, whole-fixture checks table is supported.
        if (sorted(r["mode"] for r in runs) != ["debug", "release"] or
                any(r["sha256"] != digest or r["result"] != "PASS" or r.get("revision") or r.get("case") or
                    not re.fullmatch("[0-9a-f]{64}", r["log_sha256"]) for r in runs)):
            raise ValueError(f"{key}: expected one passing run per mode in {snapshot.name} for {file}")


def decision_view(register):
    topics = {r["requirement"]: r for r in register}
    claims = claim_index(ROOT / "tests/quality/claims.csv")
    verdicts = {k: {"unsupported": "missing", "outside": "outside"}.get(t["scope"], "unassessed")
                for k, t in topics.items()}
    table = []
    for row in read(HERE / "decisions.csv"):
        key = row["requirement"]
        if (list(row) != FIELDS or not all(v and v.strip() for v in row.values()) or
                not re.fullmatch(r"[0-9]{2}", row["review"]) or row["verdict"] not in ("verified", "partial") or
                verdicts.get(key) != "unassessed" or topics[key]["scope"] != "example"):
            raise ValueError(f"{key}: invalid or duplicate assessment")
        review = row["review"]
        check_snapshot(topics[key], REPORTS / review, claims)
        verdicts[key] = row["verdict"]
        link = f"[{key}](../../../../tests/reports/black-box/{review}/README.md)"
        table.append(f'| {link} | {row["role"]} | {row["condition"]} | {row["verdict"]} | '
                     f'{row["finding"]} | {row["limit"]} |')
    counts = Counter(verdicts.values())
    return "\n".join([
        "# Decisions for individual requirements", "",
        f'Of {len(topics)} registered topics, **{counts["verified"]} are verified within the stated conditions** '
        f'and **{counts["partial"]} have partial evidence**. The register identifies {counts["missing"]} missing '
        f'capabilities and {counts["outside"]} exclusions. The remaining {counts["unassessed"]} await a decision here.', "",
        "A verified decision covers the named role and condition in the linked review. A partial decision leaves "
        "part of the question open even when the example passed. Missing means that the profile lacks a capability. "
        "Some duties arise only if the feature is present. See the [register](../../../../tests/STANDARDS.md) for "
        "those conditions and the [depth plan](depth.md) for broader profile coverage.", "",
        "The [shared summary](status.md) reports links to executions across projects and leaves positive MIoT "
        "judgments to this table. The [decisions](decisions.csv) are explicit. Each cites one review with "
        "matching direct claims and passing debug and release runs of the same fixture. The review identifies "
        "the model snapshot. Later changes to model code require a fresh assessment before applying these results "
        "to a new build.", "",
        "| Requirement and review | Role | Condition | Verdict | Observation | Limit |",
        "| --- | --- | --- | --- | --- | --- |", *table, "",
    ])
