# SPDX-License-Identifier: LGPL-3.0-or-later
"""Generate a locator index from local reference texts. No normative text is redistributed."""

import argparse
import collections
import csv
import hashlib
import json
import os
import re
import subprocess
from itertools import islice
from pathlib import Path

from bs4 import BeautifulSoup

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument(
    "--register", type=Path, default=Path("tests/quality/requirements.csv")
)
parser.add_argument("--archive", type=Path, default=os.environ.get("MIOT_STANDARDS_ROOT"))
parser.add_argument("output", type=Path, help="Directory for regenerated CSVs")
parser.add_argument(
    "--worksheet",
    action="store_true",
    help="Write local source context, including blocks without modal verbs. Keep this output private.",
)
args = parser.parse_args()
root = args.output
root.mkdir(parents=True, exist_ok=True)
srcs = []
here = Path(__file__).parent
with (here / "questions.csv").open() as stream:
    questions = list(csv.DictReader(stream))
with (here / "sources.csv").open() as stream:
    manifest = {row["edition"]: row for row in csv.DictReader(stream)}
if [row["edition"] for row in questions] != list(manifest):
    parser.error("Expected one review question per source in manifest order")
project = here.resolve().parents[3]
corpus = args.archive
if corpus is None:
    common = Path(
        subprocess.check_output(
            ["git", "-C", str(project), "rev-parse", "--path-format=absolute", "--git-common-dir"],
            text=True,
        ).strip()
    )
    corpus = common.parent.parent / "MIoT-standards"
if (
    args.worksheet
    and root.resolve().is_relative_to(project)
    and not root.resolve().is_relative_to(project / "out")
):
    parser.error("Use a private output directory for the worksheet")


def load(edition):
    relative = Path(manifest[edition]["input"])
    if relative.parts[:1] not in {("processed",), ("source",)} or ".." in relative.parts:
        parser.error(f"Invalid archive path for {edition}")
    path = corpus / relative
    data = path.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if relative.parts[0] == "processed":
        if len(relative.parts) != 5 or relative.parts[2] != "documents" or relative.name != "text.txt":
            parser.error(f"Invalid processed text path for {edition}")
        organization, doc_id = relative.parts[1], relative.parts[3]
        metadata = json.loads((corpus / "processed" / organization / "corpus.json").read_text())
        document = next((d for d in metadata["documents"] if d["document_id"] == doc_id), None)
        if document is None:
            parser.error(f"Missing document {doc_id} in {organization} corpus")
        source = corpus / "source" / organization / Path(document["source_path"]).name
        if hashlib.sha256(source.read_bytes()).hexdigest() != document["source_sha256"]:
            parser.error(f"Source differs from corpus metadata: {source}")
        artifact = str(Path(*relative.parts[2:]))
        if digest != metadata["artifact_sha256"][artifact]:
            parser.error(f"Extraction differs from corpus metadata: {path}")
    if manifest[edition]["sha256"] != digest:
        parser.error(f"{path} differs from the published extraction for {edition}")
    srcs.append((edition, str(path.relative_to(corpus)), digest))
    return data.decode("cp1252" if edition in ("OASIS MQTT 3.1.1", "OASIS MQTT 5.0") else "utf-8-sig")


def normalize(text):
    return re.sub(r"\s+", " ", text).strip()


def rfc(text):
    n = ""
    for i, line in enumerate(text.split("\n"), 1):
        if re.match(r"^([0-9]+(?:\.[0-9]+)*)\.\s+\S+", line) and "...." not in line:
            n = line.split()[0].rstrip(".")
        if line.startswith("Appendix "):
            break
        if not n or not line.startswith(" ") or "...." in line or "[Page " in line:
            continue
        yield n, i, line


def ieee(text):
    n = ""
    for i, line in enumerate(text.split("\n"), 1):
        if i < 2100:
            continue
        if line.startswith("          Annex "):
            break
        m = re.match(r"^ {10}([1-9]\d?(?:\.\d+)*)\.? [A-Z0-9a-z]", line)
        if m and int(m[1].split(".")[0]) <= 32:
            n = m[1]
        if n and int(n.split(".")[0]) >= 4:
            yield n, i, line


def lora(text):
    n = "1.1"
    for i, line in enumerate(text.split("\n"), 1):
        m = re.match(r"^(\d+)\s+(.*)", line)
        if not m or int(m[1]) < 322:
            continue
        h = re.match(r"((?:1\.1|[2-9]|1\d)(?:\.\d+)*) [A-Z]", m[2])
        if h:
            n = h[1]
        if n and int(n.split(".")[0]) < 16:
            yield n, i, m[2]


def sn(text):
    n = ""
    for i, line in enumerate(text.split("\n"), 1):
        if i < 270:
            continue
        m = re.match(r"^\s*([4-7](?:\.\d+)*)\s{2,}[A-Za-z]", line)
        if m:
            n = m[1]
        if n:
            yield n, i, line


def html(text):
    soup = BeautifulSoup(text, "lxml")
    n = ""
    for element in soup.find_all(["h1", "h2", "h3", "h4", "h5", "h6", "p", "li", "tr"]):
        if element.name.startswith("h"):
            m = re.match(r"^(\d+(?:\.\d+)*)\.\s+", normalize(element.get_text()))
            n = m[1] if m else ""
        elif (
            n
            and int(n.split(".")[0]) >= 4
            and not element.find_parent(["p", "li", "tr"])
        ):
            yield n, element.sourceline or 0, normalize(element.get_text(" "))


def bluetooth(text):
    soup = BeautifulSoup(text, "lxml")
    for item in soup.select("p, tr, li"):
        if item.find_parent(["p", "li", "tr"]):
            continue
        section = item.find_parent("section")
        if section is None:
            continue
        n = re.match(
            r"(\d+(?:\.\d+)*)\s*\.",
            normalize(" ".join(islice(section.stripped_strings, 5))[:60]),
        )
        if n:
            yield n[1], 0, normalize(item.get_text(" "))


def owner(profile, ed, n):
    """Choose a starting point for inspection, including unsupported operations."""
    path = {
        "CoAP": "applications/coap",
        "MQTT-SN": "applications/mqttsn",
        "DTLS": "transportlayer/dtls",
        "TLS": "transportlayer/tls",
        "6LoWPAN": "linklayer/lowpan",
        "IPv6": "linklayer/lowpan/LowpanIpv6",
        "RPL": "routing/rpl",
        "TSCH": "linklayer/ieee802154/Ieee802154Tsch",
        "6TiSCH": "linklayer/sixtisch",
        "CoJP": "applications/cojp",
        "IEEE 802.15.4": "linklayer/ieee802154",
        "LoRaWAN": "linklayer/lorawan",
        "BLE LL": "linklayer/ble",
        "BLE host": "applications/ble",
        "LwM2M": "applications/lwm2m",
    }[profile]
    if profile == "IEEE 802.15.4" and int(n.split(".")[0]) >= 11:
        path = "physicallayer/wireless/ieee802154"
    section = n.split(".")[0]
    by_edition = {
        "RFC 7641": "CoapObservation",
        "RFC 7959": "CoapBlockwiseTransfer",
        "RFC 7252": "CoapHeaderSerializer" if section == "3" else "CoapEndpointBase",
        "RFC 6520": "DtlsHeartbeat",
        "RFC 8899": "DtlsPathMtu",
        "RFC 9146": "DtlsConnectionIds",
        "RFC 6347": "Dtls12Record"
        if section == "4" and n.startswith("4.1")
        else "Dtls12Handshake",
        "RFC 6282": "LowpanUdpNhcCodec" if n.startswith("4.3") else "LowpanIphcCodec",
        "RFC 8025": "LowpanDispatchPrefix",
        "RFC 8505": "LowpanRegistrationAuthority",
        "RFC 8931": "LowpanSelectiveRecovery",
        "RFC 6550": "RplMessage" if section == "6" else "Rpl",
        "RFC 6553": "RplData",
        "RFC 6554": "RplData",
        "RFC 9008": "RplData",
        "RFC 8428": "Senml",
        "RFC 8949": "Senml",
        "Core 5.4 Vol 3 A": "BleHost",
        "Core 5.4 Vol 3 C": "BleHost",
        "Core 5.4 Vol 3 F": "BleAtt",
        "Core 5.4 Vol 3 G": "BleGatt",
        "Core 5.4 Vol 6 B": "BlePacket"
        if section in ("2", "3")
        else "BleConnection"
        if n.startswith("4.5")
        else "BleController",
        "TS001-1.0.4": "LoRaWan" if section in ("1", "4", "5", "6") else "ClassAMac",
        "MQTT-SN 1.2": "MqttSnPacketSerializer" if section == "5" else "MqttSnGateway",
        "OMA Core 1.2.2": "LwM2mObjects"
        if section in ("7", "8")
        else "LwM2mLifecycle"
        if n.startswith("6.2")
        else "LwM2mEndpoint",
        "OMA Transport 1.2.2": "LwM2mEndpoint",
    }
    if ed in by_edition:
        return f"{path}/{by_edition[ed]}.cc"
    if profile == "6TiSCH":
        return path + "/SixTop.cc"
    if profile in ("TSCH", "IPv6"):
        return path + ".cc"
    return path


def classify(profile, ed, n, line):
    major = int(n.split(".")[0])

    def starts(*prefixes):
        return any(n == a or n.startswith(a + ".") for a in prefixes)

    if profile == "IEEE 802.15.4":
        if major >= 14:
            return "outside", "PHY other than the selected O-QPSK PHY"
        if major == 10 and not starts(
            "10.1",
            "10.2",
            "10.3",
            "10.11",
            "10.16",
            "10.17",
            "10.18",
            "10.19",
            "10.20",
            "10.21",
            "10.22",
            "10.23",
            "10.25",
        ):
            return (
                "conditional",
                "Check optional MAC mechanism against selected capabilities",
            )
        if major == 9:
            return (
                "partial",
                "Security service abstraction. No production cryptographic claim",
            )
    if profile == "LoRaWAN":
        if major >= 8 or starts("4.3.1.7"):
            return "outside", "Class A device only"
        if starts("4.3.3", "4.4"):
            return "partial", "Simulated payload and integrity processing"
    if profile == "BLE LL":
        if starts(
            "2.3.4", "2.3.2.3", "2.3.3.2", "4.4.5", "4.4.6", "4.4.2.12", "5.1.13"
        ) or re.match(r"^2\.3\.1\.(?:[5-9]|10)(?:$|\.)", n):
            return (
                "outside",
                "Extended or periodic advertising and synchronization excluded",
            )
        if starts("5.1.3", "5.1.10", "5.1.15", "5.1.16", "5.4"):
            return (
                "outside",
                "Encryption, PHY updates and isochronous procedures excluded",
            )
        if starts("2.2", "2.5", "2.6", "3.3", "4.7", "5.6", "6", "7"):
            return (
                "outside",
                "Legacy LE 1M advertising and ACL without address resolution",
            )
        if starts("5"):
            return "conditional", "Selected link control procedures only"
    if profile == "BLE host":
        if (
            ed.endswith("3 C")
            and major in range(4, 9)
            or ed.endswith("3 G")
            and major == 9
        ):
            return "outside", "BR/EDR and SDP procedures excluded from the LE profile"
        if ed.endswith("3 A") and (major >= 4 or starts("3.2", "3.3", "3.4")):
            return "outside", "Only the fixed ATT channel over Basic L2CAP is selected"
        if (
            ed.endswith("3 C")
            and major == 10
            or ed.endswith("3 F")
            and major == 4
            or ed.endswith("3 G")
            and major == 8
        ):
            return (
                "partial",
                "Check access restrictions without inferring pairing or encryption support",
            )
        return (
            "conditional",
            "Fixed ATT bearer and selected GATT client and server procedures",
        )
    if ed == "OMA Core 1.2.2":
        if starts("7.5.3", "7.5.4", "7.5.5", "7.5.6"):
            return (
                "outside",
                "Plain text, opaque, link format and SenML CBOR subset only",
            )
        if starts("6.3.8", "6.3.9", "6.4.4", "6.4.5"):
            return (
                "outside",
                "Composite operations excluded from selected object methods",
            )
        if starts("6.1", "8"):
            return (
                "conditional",
                "Check bootstrap or access rights for the configured server identity",
            )
    if ed == "OMA Transport 1.2.2" and (
        major in (7, 8)
        or starts("5.3", "5.4", "6.6", "6.8.2", "6.8.3", "6.8.4", "6.8.5", "6.8.6")
    ):
        return "outside", "LwM2M uses CoAP over UDP with optional simulated DTLS"
    if profile == "MQTT-SN" and starts("7.4"):
        return "outside", "No ZigBee binding"

    if profile in ("TLS", "DTLS", "CoJP") and re.search(
        r"key derivation|cipher|encrypt|signature|secret|certificate|AEAD|integrity|decrypt|HMAC|OSCORE",
        line,
        re.IGNORECASE,
    ):
        return (
            "partial",
            "Simulated security state and sizes. No real cryptographic interoperability",
        )
    if profile == "IPv6":
        return "conditional", "Native MIoT IPv6 binding and inherited INET behavior"
    if profile == "TLS":
        return (
            "conditional",
            "Only TLS structures and handshake behavior reused by DTLS",
        )
    if profile == "RPL" and ed == "RFC 6550" and starts("10"):
        return "outside", "Unsecured RPL profile"
    if profile == "CoAP" and ed == "RFC 7252" and starts("5.7"):
        return (
            "conditional",
            "Forwarding proxies excluded. Check endpoint rejection separately",
        )
    if profile == "6TiSCH":
        return "conditional", "Selected 6P and MSF scheduling functions"
    if profile == "CoJP":
        return "partial", "Enrollment messages with simulated security"
    conditions = {
        "6LoWPAN": "Check compression context, forwarding and registration roles",
        "RPL": "Single-root unsecured unicast. Check the selected downward mode and objective function",
        "BLE LL": "Check advertising or ACL role and the negotiated LE 1M feature set",
        "TSCH": "Check slotframe, link options, synchronization and time source",
        "IEEE 802.15.4": "Check device capability, coordinator role and selected frame version",
        "CoAP": "Check the UDP endpoint role, message type and enabled options",
        "LwM2M": "Check client or server role, exposed object and content format",
        "DTLS": "Check protocol version, endpoint role and negotiated extensions",
        "LoRaWAN": "Class A, EU868. Check direction, activation method and command",
        "MQTT-SN": "Check gateway role, session state, QoS and topic form",
    }
    return "candidate", conditions[profile]


groups = {
    "CoAP": "6690 7252 7641 7959 9175",
    "DTLS": "6347 6520 8899 9146 9147 9853",
    "TLS": "4279 5077 5246 5288 5487 5705 5746 6066 7250 7301 7366 7627 7685 7925 8422 8446 8449 9846",
    "IPv6": "4443 4861 4862 8200 8201",
    "6LoWPAN": "4944 6282 6775 8025 8066 8505 8930 8931",
    "RPL": "6206 6550 6551 6552 6553 6554 6719 8138 9008 9009 9010 9035",
    "6TiSCH": "8137 8180 8480 9033",
    "CoJP": "9031 9032",
    "LwM2M": "8428 8949",
}
refs = [(prof, "RFC " + number, rfc) for prof, ids in groups.items() for number in ids.split()]
refs += [
    ("MQTT-SN", "MQTT-SN 1.2", sn),
    ("IEEE 802.15.4", "IEEE 802.15.4-2024", ieee),
    ("LoRaWAN", "TS001-1.0.4", lora),
    ("LwM2M", "OMA Core 1.2.2", html),
    ("LwM2M", "OMA Transport 1.2.2", html),
    ("BLE LL", "Core 5.4 Vol 6 B", bluetooth),
]
for part in "ACFG":
    refs.append(("BLE host", "Core 5.4 Vol 3 " + part, bluetooth))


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


with args.register.open() as stream:
    register = list(csv.DictReader(stream))
leads = collections.defaultdict(set)
for row in register:
    for key in locators(row):
        leads[key].add(row["requirement"])


def mqtt311_markers(document):
    found = collections.defaultdict(list)
    for block in document.find_all(["p", "li"]):
        if not block.select('span[style*="red"]'):
            continue
        text = normalize(block.get_text())
        for marker in re.findall(r"MQTT-\d[\d.-]+", text):
            key = marker.replace("3.3.1.-1", "3.3.1-1")
            found[key].append({"context": text})
    return found


def mqtt_contexts(document):
    yield "mqtt311.html", "requirement", mqtt311, markers

    # In 5.0 the red markers belong to the body, while Appendix B repeats
    # the identifiers in black. One body marker has a truncated prefix.
    found = collections.defaultdict(list)
    for span in document.select("span[style]"):
        if "color:red" not in re.sub(r"\s+", "", span["style"]):
            continue
        marker = span.get_text()
        if "T-3.2.2-8]" in marker:
            marker = "[MQTT-3.2.2-8]"
        for key in re.findall(r"MQTT-\d+(?:\.\d+)+-\d+", marker):
            block = span.find_parent(["p", "li"])
            found[key].append({"context": normalize(block.get_text(" "))})
    found["MQTT-4.2.0-1"] = found["MQTT-4.2-1"]
    yield "mqtt5.html", "statement", statements, found


# OASIS publishes its own statement identifiers. Keep those stable keys
# instead of numbering modal verbs, which can occur in compound rules.
mqtt = BeautifulSoup(load("OASIS MQTT 3.1.1"), "lxml")
markers = mqtt311_markers(mqtt)
mqtt311 = [r for r in register if r["catalog"] == "mqtt311"]
appendix = mqtt.find("a", attrs={"name": "_Toc385349409"})
if appendix is None:
    parser.error("MQTT 3.1.1 appendix anchor is missing")
appendix_ids = {
    marker.replace("3.3.1.-1", "3.3.1-1")
    for block in appendix.find_all_next("p")
    for marker in re.findall(r"MQTT-\d[\d.-]+", block.get_text())
}
for origin, inventory in (("appendix", appendix_ids), ("register", {r["requirement"] for r in mqtt311})):
    difference = markers.keys() ^ inventory
    if difference:
        parser.error(f"MQTT 3.1.1 {origin} differs from body: {sorted(difference)}")
mqtt5 = BeautifulSoup(load("OASIS MQTT 5.0"), "lxml")
ids = set(re.findall(r"MQTT-\d+(?:\.\d+)+-\d+", mqtt5.get_text()))
with Path(__file__).with_name("mqtt5.csv").open() as stream:
    statements = list(csv.DictReader(stream))
assert ids == {r["statement"] for r in statements}, ids ^ {
    r["statement"] for r in statements
}
assert {k for r in statements for k in r["evidence"].split()} <= {
    r["requirement"] for r in register
}
if args.worksheet:
    for name, field, inventory, contexts in mqtt_contexts(mqtt5):
        missing = {row[field] for row in inventory} ^ contexts.keys()
        if missing:
            parser.error(f"Missing or unexpected body markers in {name}: {sorted(missing)}")
        with (root / (name + ".jsonl")).open("w", encoding="utf-8") as stream:
            for row in inventory:
                item = {"entry": row, "occurrences": contexts[row[field]]}
                print(json.dumps(item, ensure_ascii=False), file=stream)


# A clause is a unit of navigation. Keep the original text together so a
# split negation, table header or adjacent exception can be inspected.
def worksheet(edition, sections, prompts):
    question = next(row for row in questions if row["edition"] == edition)
    name = re.sub(r"[^a-z0-9]+", "-", edition.lower()).strip("-") + ".jsonl"
    with (root / name).open("w", encoding="utf-8") as stream:
        for section, blocks in sections.items():
            entry = {
                "edition": edition,
                "clause": section,
                "edition_example": question,
                "leads": sorted(leads[edition, section]),
                "occurrences": prompts[section],
                "blocks": blocks,
            }
            print(json.dumps(entry, ensure_ascii=False), file=stream)


dest = root / "locations.csv"
with dest.open("w") as stream:
    w = csv.writer(stream, lineterminator="\n")
    w.writerow(
        [
            "profile",
            "edition",
            "clause",
            "ordinal",
            "force",
            "owner",
            "scope",
            "boundary",
            "line",
            "block_sha256",
            "clause_leads",
            "work",
        ]
    )
    for prof, ed, reader in refs:
        doc = load(ed)
        counter = collections.Counter()
        sections = collections.defaultdict(list)
        prompts = collections.defaultdict(list)
        words = r"MUST NOT|MUST|SHALL NOT|SHALL|SHOULD NOT|SHOULD|NOT RECOMMENDED|RECOMMENDED|REQUIRED|OPTIONAL|MAY"
        if reader in [ieee, bluetooth]:
            words = "SHALL NOT|SHALL|SHOULD NOT|SHOULD|MAY"
        sensitive = (
            reader in [html, lora]
            or reader == rfc
            and ed not in ("RFC 8200", "RFC 8201")
        )
        pattern = re.compile(r"\b(" + words + r")\b", 0 if sensitive else re.IGNORECASE)
        for n, line, text in reader(doc):
            if args.worksheet:
                sections[n].append({"line": line or None, "text": text})
            if reader == rfc and (
                "key words" in text.lower()
                or re.search(
                    r'[“"](?:MUST|SHOULD|REQUIRED|OPTIONAL|MAY|SHALL|NOT RECOMMENDED|RECOMMENDED)(?: NOT)?[”"]',
                    text,
                )
            ):
                continue
            for match in pattern.finditer(text):
                profile = (
                    "TSCH"
                    if reader == ieee and (n == "10.3" or n.startswith("10.3."))
                    else prof
                )
                scope, boundary = classify(profile, ed, n, text)
                counter[n] += 1
                if args.worksheet:
                    prompts[n].append({
                        "ordinal": counter[n],
                        "block": len(sections[n]) - 1,
                        "offset": match.start(),
                        "force": match[0],
                        "owner": owner(profile, ed, n),
                        "scope": scope,
                        "boundary": boundary,
                    })
                w.writerow(
                    (
                        profile,
                        ed,
                        n,
                        counter[n],
                        match[0].upper(),
                        owner(profile, ed, n),
                        scope,
                        boundary,
                        line or "",
                        hashlib.sha256(normalize(text).encode()).hexdigest(),
                        " ".join(sorted(leads[ed, n])),
                        "verify exclusion"
                        if scope == "outside"
                        else "check exact trigger against leads"
                        if leads[ed, n]
                        else "check applicability and find or add evidence",
                    )
                )
        if args.worksheet:
            worksheet(ed, sections, prompts)
        print(ed, sum(counter.values()), len(counter))
if [row[0] for row in srcs] != list(manifest):
    parser.error("Source list or order differs from sources.csv")
with (root / "sources.csv").open("w") as f:
    w = csv.writer(f, lineterminator="\n")
    w.writerow(["edition", "input", "sha256"])
    w.writerows(srcs)
