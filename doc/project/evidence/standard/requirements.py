# SPDX-License-Identifier: LGPL-3.0-or-later
"""Build edition views of the reviewed MIoT requirement register."""

import argparse
import csv
import io
import re
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
REGISTER = HERE.parents[3] / "tests/quality/requirements.csv"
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="refresh requirements.csv files")
    args = parser.parse_args()
    groups = defaultdict(list)
    fields = ["catalog", "requirement", "catalog_locator", "topic"]
    with REGISTER.open(encoding="utf-8", newline="") as stream:
        for row in csv.DictReader(stream):
            for edition in sorted(editions(row["catalog"], row["catalog_locator"])):
                folder = HERE / edition
                if not (folder / "sources.csv").is_file():
                    parser.error(f"Missing source for {edition}")
                groups[folder / "requirements.csv"].append([row[field] for field in fields])
    obsolete = set(HERE.glob("*/*/requirements.csv")) - groups.keys()
    if obsolete:
        parser.error(f"Review obsolete edition files: {sorted(obsolete)}")
    for path, rows in groups.items():
        output = io.StringIO()
        writer = csv.writer(output, lineterminator="\n")
        writer.writerow(fields)
        writer.writerows(rows)
        if args.write:
            path.write_text(output.getvalue(), encoding="utf-8")
        elif not path.exists() or path.read_text(encoding="utf-8") != output.getvalue():
            parser.error(f"Stale {path}. Regenerate with --write.")


if __name__ == "__main__":
    main()
