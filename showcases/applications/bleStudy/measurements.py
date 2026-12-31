"""Summarize paired run results from run.sh, without changing the gallery."""
import argparse
import csv
import re
import shlex
from collections import defaultdict
from functools import lru_cache
from itertools import product
from pathlib import Path
from statistics import mean
import subprocess


NAMES = ("names", "identified", "advertisements", "samples", "duplicatePDUs",
         "sentCount", "receivedCount", "rpm", "weighed", "displayed", "valveClosed", "finalGrams")
FILTER = "(type =~ scalar OR type =~ vector) AND (" + " OR ".join(f"name =~ {n}" for n in NAMES) + ")"


def read_batch(directory):
    files = sorted(directory.glob("*.sca")) + sorted(directory.glob("*.vec"))
    export = directory / "results.csv"
    subprocess.run(["opp_scavetool", "export", "-F", "CSV-R", "-f", FILTER, "-o", export, *files],
                   check=True, stdout=subprocess.DEVNULL)
    runs = defaultdict(dict)
    with export.open() as stream:
        for row in csv.DictReader(stream):
            run = runs[row["run"]]
            name = row["name"]
            if row["type"] == "runattr":
                run[row["attrname"]] = row["attrvalue"]
            elif row["type"] == "scalar":
                key = row["module"].partition(".")[2], name
                run[key] = float(row["value"])
            elif row["type"] == "vector":
                run[name] = list(zip(map(float, row["vectime"].split()),
                                     map(float, row["vecvalue"].split()), strict=True))
    return sorted(runs.values(), key=lambda run: int(run["seedset"]))


class UnsupportedResults(ValueError):
    """The native reader cannot safely interpret this batch."""


@lru_cache(maxsize=16384)
def csv_number(raw):
    # CSV-R rounds values to 14 significant digits, but retains vector times.
    return float(format(float(raw), ".14g"))


def native_identity(data):
    if not data.startswith(b"version 3\nrun "):
        raise UnsupportedResults("expected version 3 single-run text results")
    end = data.find(b"\n", 14)
    identifier = data[14:end]
    seed = re.compile(rb"\nattr seedset (\d+)\r?\n").search(data, end)
    if (end < 0 or not re.fullmatch(rb'[^\s"\\]+', identifier) or
            data.find(b"\nrun ", end) >= 0 or seed is None or
            data.find(b"\nattr seedset ", seed.end() - 1) >= 0):
        raise UnsupportedResults("ambiguous run identity or seed")
    return identifier, seed[1].decode()


def read_vectors(path, run, names):
    # Scavetool indexes contiguous vector blocks by byte range. Only the
    # selected application vectors are needed, even for long mobility traces.
    vector = path.read_bytes()
    try:
        index = path.with_suffix(".vci").read_bytes()
    except FileNotFoundError:
        raise UnsupportedResults("missing vector index") from None
    stamp, _, index = index.partition(b"\n")
    expected = f"file {len(vector)} {int(path.stat().st_mtime)}".encode()
    first = re.search(rb"\n\d", index)
    if stamp.rstrip() != expected or not first:
        raise UnsupportedResults("missing or stale vector blocks")
    offset = first.start() + 1
    header = index[:offset]
    if not vector.startswith(header):
        raise UnsupportedResults("mismatched vector header")

    ids = {}
    for line in re.findall(rb"\nvector ([^\r\n]+)", header):
        if b"\\" in line:
            raise UnsupportedResults("escaped vector declaration")
        parts = ([part.encode() for part in shlex.split(line.decode())]
                 if b'"' in line else line.split())
        number, _, name, columns = parts
        if not number.isdigit() or number in ids or columns != b"ETV":
            raise UnsupportedResults("unsupported or duplicate vector ID")
        if name in names and name in ids.values():
            raise UnsupportedResults("ambiguous vector name")
        ids[number] = name

    for block in index[offset:].strip().splitlines():
        # Version 3 records the byte offset and length in fields 2 and 3,
        # followed by event and time bounds, then the sample count.
        fields = block.split()
        if len(fields) != 12 or fields[0] not in ids or int(fields[1]) != offset:
            raise UnsupportedResults("unsupported vector block")
        number = fields[0]
        end = offset + int(fields[2])
        if (end <= offset or end > len(vector) or not vector.endswith(b"\n", offset, end) or
                not vector.startswith(number + b"\t", offset)):
            raise UnsupportedResults("inconsistent vector offsets")
        if ids[number] in names:
            values = run.setdefault(ids[number].decode(), [])
            samples = vector[offset:end].splitlines()
            if len(samples) != int(fields[7]):
                raise UnsupportedResults("wrong vector sample count")
            for sample in samples:
                key, event, timestamp, value = sample.split(b"\t")
                if key != number or not event.isdigit():
                    raise UnsupportedResults("inconsistent vector sample")
                values.append((float(timestamp), csv_number(value)))
        offset = end
    if vector[offset:].strip():
        raise UnsupportedResults("incomplete vector index")
    return native_identity(header)


def read_native_batch(directory):
    scalars = {path.stem: path for path in directory.glob("*.sca")}
    vectors = {path.stem: path for path in directory.glob("*.vec")}
    if not scalars or scalars.keys() != vectors.keys():
        raise UnsupportedResults("scalar/vector files are not paired")
    names = {name.encode() for name in NAMES}
    runs, identifiers = [], set()
    for stem, path in scalars.items():
        sca = path.read_bytes()
        identifier, seed = native_identity(sca)
        run = {"seedset": seed}
        if (identifier, seed) != read_vectors(vectors[stem], run, names) or identifier in identifiers:
            raise UnsupportedResults("mismatched or duplicate run")
        identifiers.add(identifier)
        # Parse one canonical scalar per line, including quoted names with spaces.
        scalars_found = re.findall(rb'\nscalar ([^\s"\\]+) ("[^"\\\r\n]*"|[^\s"\\]+) (\S+)(?=\r?\n|$)', sca)
        if len(scalars_found) != sca.count(b"\nscalar"):
            raise UnsupportedResults("unsupported scalar record")
        for module, name, value in scalars_found:
            name = name.strip(b'"')
            if name in names:
                key = module.decode().partition(".")[2], name.decode()
                if key in run:
                    raise UnsupportedResults("duplicate scalar")
                run[key] = csv_number(value)
        runs.append(run)
    return sorted(runs, key=lambda run: int(run["seedset"]))


def read_fast_batch(directory):
    try:
        return read_native_batch(directory)
    except (ValueError, OverflowError):
        # Scavetool handles other legal layouts and remains the source of errors.
        return read_batch(directory)


def measure(scene, run):
    if scene == "baggage":
        reads = run.get("identified", [])
        if len(reads) != run["reader.host", "names"]:
            raise ValueError("Incomplete tag recording")
        return dict(bags=len({bag for _, bag in reads}),
                    advertisements=int(sum(run[f"tag[{i}].controller", "advertisements"] for i in range(6))))

    # In these small FIFO workloads no sample overtakes another. A reading
    # awaiting its next connection event at the time limit is right-censored.
    bike = scene == "cadence"
    sensor, client = ("crank", "computer") if bike else ("scale", "machine")
    sent = run["sentCount" if bike else "weighed"]
    received = run.get("receivedCount" if bike else "displayed", [])
    if len(received) != run[client + ".host", "samples"]:
        raise ValueError("Incomplete subscriber recording")
    if [v for _, v in received] != [v for _, v in sent[:len(received)]]:
        raise ValueError("Cannot pair readings in order")
    delays = [(t - sent[i][0]) * 1000 for i, (t, _) in enumerate(received)]
    row = dict(first_sample_s=sent[0][0], sent=len(sent), delivered=len(received),
               mean_delay_ms=mean(delays) if delays else None,
               duplicates=int(sum(run[peer + ".controller", "duplicatePDUs"] for peer in (sensor, client))))
    if bike:
        rpm = run.get("rpm", [])
        row.update(peak_rpm=max((v for _, v in rpm), default=None),
                   sprint_seen=int(any(5.25 <= t < 7.25 and v == 120 for t, v in rpm)))
    else:
        closed = run.get(("cup", "valveClosed"))
        row.update(closed_s=closed, excess_g=run["cup", "finalGrams"] - 36 if closed and closed <= 28 else None)
    return row


def main(root, fast=False):
    rows = []
    for scene, radio, air, rate in product(("cadence", "espresso", "baggage"),
                                           ("standard", "limited"), ("clear", "busy"), ("Slow", "Fast")):
        directory = root / scene / radio / air / rate
        runs = read_fast_batch(directory) if fast else read_batch(directory)
        if [int(run["seedset"]) for run in runs] != list(range(50)):
            raise ValueError(f"{directory}: expected one result for each seed 0–49")
        for run in runs:
            rows.append(dict(scene=scene, radio=radio, air=air, rate=rate, seed=run["seedset"],
                             **measure(scene, run)))
    with (root / "measurements.csv").open("w") as stream:
        writer = csv.DictWriter(stream, lineterminator="\n", fieldnames=list(dict.fromkeys(k for row in rows for k in row)))
        writer.writeheader()
        writer.writerows(rows)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("--fast", action="store_true", help="read indexed text results with Scavetool as a fallback")
    args = parser.parse_args()
    main(args.root, fast=args.fast)
