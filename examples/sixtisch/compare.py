#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later
"""Summarize comparison.ini runs. Each input directory holds one log, .sca and .vec."""

import csv
from bisect import bisect_left
from collections import defaultdict
from itertools import accumulate
import io
from heapq import merge
import re
import statistics
import subprocess
import sys
from pathlib import Path

FILTER = ('(type =~ vector AND (name =~ "queueingTime:vector" OR name =~ "radioMode:vector" OR '
          'name =~ "packetReceived:vector(packetBytes)" OR name =~ "packetSent:vector(packetBytes)")) '
          'OR (type =~ scalar AND (name =~ "TSCH *" OR name =~ "6P *" OR name =~ "packetDropped:count"))')
SOURCE = "JoinNetwork.node[0]"
SINK = "JoinNetwork.node[1]"
RADIO = ".wlan[0].radio"


def read_results(directory):
    scalar, = directory.glob("*.sca")
    vector, = directory.glob("*.vec")
    data = subprocess.check_output(["opp_scavetool", "export", "-F", "CSV-R", "-f", FILTER,
                                    "-o", "-", scalar, vector], text=True)
    records = {}
    # CSV-R puts entire vectors in fields that can exceed the default limit.
    previous_limit = csv.field_size_limit()
    try:
        csv.field_size_limit(sys.maxsize)
        for row in csv.DictReader(io.StringIO(data)):
            key = row["module"], row["name"]
            if row["type"] == "scalar":
                records[key] = int(row["value"])
            elif row["type"] == "vector":
                records[key] = (list(map(float, row["vectime"].split())),
                                list(map(float, row["vecvalue"].split())))
            elif row["type"] == "runattr":
                records[row["attrname"]] = row["attrvalue"]
    finally:
        csv.field_size_limit(previous_limit)
    return records


def relevant_lines(log):
    # Preserve splitlines() semantics for logs with other line separators.
    if any(char in log for char in "\r\v\f\x1c\x1d\x1e\x85\u2028\u2029"):
        yield from log.splitlines()
        return
    # Find candidate lines without allocating every unrelated line in a long log.
    def positions(marker):
        start = 0
        while (match := log.find(marker, start)) >= 0:
            yield match
            start = match + len(marker)

    previous_end = -1
    for match in merge(positions(SINK + RADIO + " Reception started:"), positions(SINK + ".at ")):
        if match <= previous_end:
            continue
        end = log.find("\n", match)
        if end < 0:
            end = len(log)
        yield log[log.rfind("\n", 0, match) + 1:end]
        previous_end = end


def observations(log):
    # Use the actual signal intervals and center frequencies at the middle radio.
    # These two lengths distinguish the reading and multicast frames in this workload.
    readings, interference, sequences = [], [], []
    for line in relevant_lines(log):
        if SINK + RADIO + " Reception started:" in line and "IEEE802154-DATA" in line:
            match = re.search(r"IEEE802154-DATA (54|83) B: .*startTime = ([\d.]+), "
                              r"endTime = ([\d.]+), .*centerFrequency = ([\d.]+) GHz", line)
            if match:
                target = readings if match[1] == "54" else interference
                target.append(tuple(map(float, match.groups()[1:])))
        elif SINK + ".at " in line and "app[0].socketIn" in line and "(16 B) BytesChunk" in line:
            # ApplicationPacketSerializer writes the length, then a big-endian sequence.
            payload = bytes(map(int, line.split("bytes = {")[1].split("}")[0].split(",")))
            sequences.append(int.from_bytes(payload[4:8], "big"))
    by_frequency = defaultdict(list)
    for begin, end, frequency in interference:
        by_frequency[frequency].append((begin, end))
    # For each start, retain the furthest end among all earlier interferers.
    indices = {}
    for frequency, intervals in by_frequency.items():
        starts, ends = zip(*sorted(intervals))
        indices[frequency] = starts, list(accumulate(ends, max))
    overlaps = 0
    for start, end, frequency in readings:
        if frequency in indices:
            starts, latest_ends = indices[frequency]
            count = bisect_left(starts, end)
            overlaps += count > 0 and latest_ends[count - 1] > start
    return sequences, len(readings), len(interference), overlaps


def summarize(directory):
    records = read_results(directory)
    log = (directory / "log").read_text()
    stop = float(re.search(r"Simulation time limit reached -- at t=([\d.]+)s", log)[1])
    seq, signals, interfering, overlaps = observations(log)
    sent, _ = records[SOURCE + ".app[0]", "packetSent:vector(packetBytes)"]
    received, _ = records[SINK + ".app[0]", "packetReceived:vector(packetBytes)"]
    if len(received) != len(seq):
        raise ValueError(f"{directory}: cannot match UDP dispatches to sink timestamps")
    delays = [arrival - sent[i] for i, arrival in zip(seq, received)]
    _, queue = records[SOURCE + ".wlan[0].queue", "queueingTime:vector"]
    mac = SOURCE + ".wlan[0].mac"
    result = dict(config=records["configname"], seed=records["seedset"],
                  offered=len(sent), received=len(received), within250ms=sum(d <= .250 for d in delays),
                  mean_queue_ms=round(1000 * statistics.mean(queue), 3),
                  attempts=records[mac, "TSCH DATA attempts"], signals=signals,
                  interfering=interfering, overlaps=overlaps, timeouts=records[mac, "TSCH ACK timeouts"],
                  drops=records[SOURCE + ".wlan[0].bridge", "packetDropped:count"],
                  sixp_bytes=sum(records[node + ".wlan[0].mac", "6P frame bytes"] for node in (SOURCE, SINK)))
    for role, node in (("source", SOURCE), ("sink", SINK)):
        times, modes = records[node + RADIO, "radioMode:vector"]
        # Radio mode is held until the next sample, including the final interval.
        for mode, name in ((0, "off"), (2, "rx"), (3, "tx")):
            seconds = sum(end - start for start, end, m in zip(times, times[1:] + [stop], modes) if m == mode)
            result[f"{role}_{name}_ms"] = round(1000 * seconds, 3)
    return result


if __name__ == "__main__":
    writer = None
    for path in sys.argv[1:]:
        row = summarize(Path(path))
        if writer is None:
            writer = csv.DictWriter(sys.stdout, fieldnames=row)
            writer.writeheader()
        writer.writerow(row)
