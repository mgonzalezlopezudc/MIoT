# SPDX-License-Identifier: LGPL-3.0-or-later
"""Build edition views of source statements and reviewed MIoT topics."""

import argparse
import csv
import io
import re
import sys
from collections import defaultdict
from pathlib import Path

from scope import scope_view
from statements import statement_views

HERE = Path(__file__).resolve().parent
REGISTER = HERE.parents[3] / "tests/quality/requirements.csv"
CONFORMANCE = HERE.parent / "conformance"
sys.path.insert(0, str(CONFORMANCE))
from leads import check_leads
from decisions import decision_view

CATALOGS = {
    "ble54": "bluetooth/core-5.4",
    "ieee80211-2024": "ieee/802.11-2024",
    "ieee802154": "ieee/802.15.4-2024",
    "tsch": "ieee/802.15.4-2024",
    "lorawan104": "lora-alliance/ts001-1.0.4",
    "mqtt311": "oasis/mqtt-3.1.1",
    "mqtt5": "oasis/mqtt-5.0",
    "mqtt-sn-v1.2": "ibm/mqtt-sn-v1.2",
}


def editions(catalog, locator):
    if catalog in CATALOGS:
        return {CATALOGS[catalog]}
    # Even a single-RFC catalog can cite another edition, for example
    # the observable link attribute in RFC 6690 discovery uses RFC 7641.
    paths = {f"rfc/rfc{n}" for n in re.findall(r"\bRFC (\d+)\b", locator)}
    if re.fullmatch(r"rfc[0-9]+", catalog):
        return paths | {f"rfc/{catalog}"}
    if catalog not in {"rpl", "sixtisch", "lwm2m122"}:
        raise ValueError(f"Unknown catalog {catalog}")
    if catalog == "lwm2m122":
        for part in re.findall(r"\b(Core|Transport)\b", locator):
            paths.add(f"oma/lwm2m-1.2.2-{part.lower()}")
    if not paths:
        raise ValueError(f"Missing edition in {catalog} locator {locator}")
    return paths


def catalog(folder, rows):
    """Keep identifier links stable even when a topic moves within the register."""
    title = {
        "core-5.4": "Bluetooth Core 5.4",
        "mqtt-sn-v1.2": "MQTT-SN 1.2",
        "mqtt-3.1.1": "MQTT 3.1.1",
        "mqtt-5.0": "MQTT 5.0",
        "ts001-1.0.4": "LoRaWAN TS001-1.0.4",
        "lwm2m-1.2.2-core": "LwM2M 1.2.2 Core",
        "lwm2m-1.2.2-transport": "LwM2M 1.2.2 Transport",
    }.get(folder.name, folder.name)
    if folder.parent.name == "rfc":
        title = "RFC " + title.removeprefix("rfc")
    if folder.parent.name == "ieee":
        title = "IEEE Std " + title
    lines = [f"# {title} · selected topics", "",
             "Use the [source manifest](sources.csv) to identify the edition. "
             "The [edition table](requirements.csv) lists the same entries. "
             "Follow a register group to see the reviewed examples and exclusions.", "",
             "These topics may cover several rules or cite another edition. "
             "Check the original clause for conditions, roles and exceptions.", ""]
    if folder.name == "mqtt-5.0":
        lines += ["The [statement inventory](../../../conformance/mqtt5.csv) lists individual "
                  "OASIS rules separately from the topics below.", ""]
    if (folder / "interpretations.md").exists():
        lines += ["See the [edition notes](interpretations.md) for additional references.", ""]
    if (folder / "extensions.md").exists():
        lines += ["See the [extension references](extensions.md) for the earlier profile.", ""]
    lines += ["| Identifier | Locator | Topic | Register group |", "| --- | --- | --- | --- |"]
    for group, identifier, locator, topic in rows:
        anchor = identifier.lower()
        section = group.replace(".", "")
        link = f"../../../../../../tests/STANDARDS.md#{section}"
        lines.append(f'| <a name="{anchor}"></a>{identifier} | {locator} | {topic} | [{group}]({link}) |')
    return "\n".join(lines) + "\n"


def check_links():
    """Check links into edition records, including IDs used in the imported reports."""
    anchors = {}
    for tree in (HERE.parent / "protocol", HERE.parent / "model", HERE.parent / "conformance",
                 REGISTER.parents[1] / "protocol"):
        for page in tree.rglob("*.md"):
            for link in re.findall(r"\]\(([^ )]*?/standard/[^ )]+)\)", page.read_text(encoding="utf-8")):
                if "://" in link:
                    continue
                path, _, fragment = link.partition("#")
                target = (page.parent / path).resolve()
                if not target.is_relative_to(HERE) or not target.exists():
                    raise ValueError(f"{page}: missing edition reference {link}")
                if fragment:
                    if target not in anchors:
                        text = target.read_text(encoding="utf-8")
                        anchors[target] = set(re.findall(r'<a name="([^"]+)"', text))
                        anchors[target].update(heading.lower().replace(" ", "-")
                                               for heading in re.findall(r"^#+ (.+)$", text, re.M))
                    if fragment not in anchors[target]:
                        raise ValueError(f"{page}: missing edition anchor {link}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="refresh edition tables and topic catalogs")
    args = parser.parse_args()
    groups = defaultdict(list)
    fields = ["catalog", "requirement", "catalog_locator", "topic"]
    with REGISTER.open(encoding="utf-8", newline="") as stream:
        register = list(csv.DictReader(stream))
    for row in register:
        for edition in sorted(editions(row["catalog"], row["catalog_locator"])):
            folder = HERE / edition
            if not (folder / "sources.csv").is_file():
                parser.error(f"Missing source for {edition}")
            groups[folder / "requirements.csv"].append([row[field] for field in fields])
    try:
        outputs = statement_views()
        outputs[CONFORMANCE / "decisions.md"] = decision_view(register)
    except ValueError as error:
        parser.error(str(error))
    obsolete = set(HERE.glob("*/*/requirements.csv")) - groups.keys()
    for path in HERE.glob("*/*/catalog.md"):
        if path not in outputs and path.with_name("requirements.csv") not in groups:
            with path.open(encoding="utf-8") as catalog_file:
                if catalog_file.readline().rstrip().endswith(("· selected topics", "· selected statements")):
                    obsolete.add(path)
    if obsolete:
        parser.error(f"Review obsolete edition files: {sorted(obsolete)}")
    for path, rows in groups.items():
        output = io.StringIO()
        writer = csv.writer(output, lineterminator="\n")
        writer.writerow(fields)
        writer.writerows(rows)
        outputs[path] = output.getvalue()
        target = path.with_name("catalog.md")
        topics = catalog(path.parent, rows)
        if target in outputs:
            # An edition may gain reviewed topics after its source selection.
            topics = outputs[target] + "\n## Reviewed topics\n" + topics.split("\n", 1)[1]
        outputs[target] = topics
    try:
        outputs[HERE / "scope.md"] = scope_view(groups, outputs)
    except ValueError as error:
        parser.error(str(error))
    for path, content in outputs.items():
        if args.write:
            path.write_text(content, encoding="utf-8")
        elif not path.exists() or path.read_text(encoding="utf-8") != content:
            parser.error(f"Stale {path}. Regenerate with --write.")
    try:
        check_links()
        check_leads(register, CONFORMANCE / "locations.csv")
    except ValueError as error:
        parser.error(str(error))


if __name__ == "__main__":
    main()
