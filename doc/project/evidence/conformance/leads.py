# SPDX-License-Identifier: LGPL-3.0-or-later
"""Map current register identifiers to the exact locators in the public index."""

import csv
import re
from collections import defaultdict


# Only exact printed clause numbers are leads. A common prefix or a table
# number does not demonstrate that a test exercises a particular obligation.
def locators(row):
    catalog, locator = row["catalog"], row["catalog_locator"]
    edition = {
        "lorawan104": "TS001-1.0.4",
        "ieee802154": "IEEE 802.15.4-2024",
        "tsch": "IEEE 802.15.4-2024",
        "mqtt-sn-v1.2": "MQTT-SN 1.2",
    }.get(catalog)
    if catalog.startswith("rfc"):
        edition = "RFC " + catalog[3:]
    if catalog in ("mqtt311", "mqtt5"):
        return
    if catalog == "ble54":
        part = re.search(r"Vol\s+(\d+)\s+Part\s+([A-Z])", locator)
        if not part:
            return
        edition = f"Core 5.4 Vol {part[1]} {part[2]}"
        locator = locator[:part.start()] + locator[part.end():]
    locator = re.sub(
        r"IEEE (?:Std )?802\.15\.4-2024|\(\w+ 20\d\d\)", "", locator
    )
    locator = re.sub(r"(?i)\b(?:figure|table)s?\s+[\d.–-]+", "", locator)
    for token in re.findall(r"RFC \d+|Core|Transport|\d+(?:\.\d+)*", locator):
        if token.startswith("RFC"):
            edition = token
        elif token in ("Core", "Transport"):
            edition = "OMA " + token + " 1.2.2"
        elif edition:
            yield edition, token


def clause_leads(register):
    leads = defaultdict(set)
    for row in register:
        for key in locators(row):
            leads[key].add(row["requirement"])
    return leads


def link_fields(identifiers, scope):
    if scope == "outside":
        work = "verify exclusion"
    elif identifiers:
        work = "check exact trigger against leads"
    else:
        work = "check applicability and find or add evidence"
    return " ".join(sorted(identifiers)), work


def check_leads(register, locations):
    """Check only the register-derived fields. Source verification needs the archive."""
    leads = clause_leads(register)
    with locations.open(encoding="utf-8", newline="") as stream:
        for line, row in enumerate(csv.DictReader(stream), 2):
            key = row["edition"], row["clause"]
            if (row["clause_leads"], row["work"]) != link_fields(leads[key], row["scope"]):
                raise ValueError(f"{locations}:{line}: stale links for {key}. Rebuild with locate.py.")
