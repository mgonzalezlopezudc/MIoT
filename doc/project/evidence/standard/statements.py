# SPDX-License-Identifier: LGPL-3.0-or-later
"""Join edition statements to static inspections, independently of reviewed tests."""

import csv
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
CONFORMANCE = HERE.parent / "conformance"
ROOT = HERE.parents[3]


def records(path, fields):
    with path.open(encoding="utf-8", newline="") as stream:
        reader = csv.reader(stream)
        if next(reader, None) != fields.split():
            raise ValueError(f"{path}: expected {fields}")
        for row in reader:
            if len(row) != len(fields.split()) or not all(v.strip() and "|" not in v for v in row):
                raise ValueError(f"{path}:{reader.line_num}: invalid fields")
            yield row


def inspections():
    result = {}
    path = CONFORMANCE / "inspection.csv"
    for key, source, marker, state, observation, check in records(
            path, "statement source marker assessment observation next_check"):
        if key in result or state not in {"Located", "Choice", "Scoped", "Gap", "Outside"}:
            raise ValueError(f"{path}: duplicate identifier or invalid assessment for {key}")
        target = (ROOT / source).resolve()
        if (not target.is_relative_to(ROOT / "src/miot") or not target.is_file()
                or marker not in target.read_text(encoding="utf-8")):
            raise ValueError(f"{path}: stale source reference for {key} in {source}")
        result[key] = (state, f"[{target.name}](../../../../{source}) · `{marker}`", observation, check)
    return result


def statement_views():
    """Emit the two views together so missing or unpaired rows fail before writing."""
    pending = inspections()
    matrix = ["# Implementation by statement", "",
              "Each row links a [source decision](../standard/README.md) to a code location "
              "and a proposed observation. Read the [assessment terms and limits](README.md#static-inspection) "
              "before using these rows. The [reviewed register](status.md) has separate verdicts.", ""]
    views = {}
    for path in sorted(HERE.glob("*/*/statements.csv")):
        folder = path.parent
        name = folder.name
        title = "RFC " + name[3:] if name.startswith("rfc") else name.upper()
        if folder.parent.name == "ieee":
            title = "IEEE Std " + name
        if not (folder / "sources.csv").is_file():
            raise ValueError(f"{path}: missing source manifest")
        lines = [f"# {title} · selected statements", "",
                 "Read these summaries with the [pinned edition](sources.csv). "
                 "The [statement table](statements.csv) lists the selected conditions and rules. "
                 f"See the [implementation review](../../../conformance/inspection.md#{name}) for model scope.", "",
                 "| Statement | Clause | Force | Condition | Rule |", "| --- | --- | --- | --- | --- |"]
        matrix += [f'<a name="{name}"></a>', f"## {title}", "",
                   "| Statement | Assessment | Source | Observation | Next check |", "| --- | --- | --- | --- | --- |"]
        rows = list(records(path, "statement clause force condition rule"))
        if not rows:
            raise ValueError(f"{path}: empty statement selection")
        for key, clause, force, condition, rule in rows:
            if not re.fullmatch(re.escape(name) + r"-[a-z0-9-]+", key) or key not in pending:
                raise ValueError(f"{path}: invalid, duplicate or unpaired statement {key}")
            if force not in {"Required", "Recommended", "Permitted", "Default", "Format", "Algorithm"}:
                raise ValueError(f"{path}: unknown force for {key}")
            lines.append(f'| <a name="{key}"></a>{key} | {clause} | {force} | {condition} | {rule} |')
            state, source, observation, check = pending.pop(key)
            link = f"../standard/{folder.relative_to(HERE)}/catalog.md#{key}"
            matrix.append(f"| [{key}]({link}) | {state} | {source} | {observation} | {check} |")
        views[folder / "catalog.md"] = "\n".join(lines) + "\n"
        matrix.append("")
    if pending:
        raise ValueError(f"Inspections without statements: {sorted(pending)}")
    views[CONFORMANCE / "inspection.md"] = "\n".join(matrix)
    return views
