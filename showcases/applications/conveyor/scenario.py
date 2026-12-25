"""Match package scans and diverter decisions to actual MAC service events."""
import re
from statistics import median

CONFIGS = ("Poll", "ReservedSlots")
PACKAGE_COUNT = 12
TRAVEL_TIMES_S = (0.010, 0.050, 0.180)


def exchange_times(path):
    modules = {}
    created = {}
    scans = []
    received = {"coordinator.app": [], "device.app": []}
    transmitted = {"coordinator.nic.radio": [], "device.nic.radio": []}
    beacons = []
    with path.open() as stream:
        for line in stream:
            if line.startswith("E "):
                time = float(line.split()[4])
            elif line.startswith("MC "):
                fields = line.split()
                record = dict(zip(fields[1::2], fields[2::2], strict=True))
                parent = record.get("pid")
                if parent is not None:
                    modules[record["id"]] = f"{modules.get(parent, '')}.{record['n']}".lstrip(".")
            elif line.startswith("CM ") and '"associated device DATA"' in line:
                # The sender retains this original MSDU until confirming the request.
                created[line.split()[2]] = time
            elif line.startswith("DM "):
                message = re.search(r' n ("associated device DATA"|MCPS-DATA\.indication) m (\d+)', line)
                if message is None:
                    continue
                name, module = message.groups()
                module = modules[module]
                if name == '"associated device DATA"' and module == "device.nic.mac":
                    scans.append(created[line.split()[2]])
                elif name == "MCPS-DATA.indication" and module in received:
                    # The stock app consumes the indication in the receiving callback.
                    received[module].append(time)
            elif line.startswith("ES ") and "WirelessSignal n IEEE802154-" in line:
                # The over-the-air send records carry the transmitter and signal start time.
                frame = re.search(r' n IEEE802154-(DATA|periodic-beacon) l \d+ sm (\d+) st (\S+)', line)
                if frame is None:
                    continue
                name, sender, start = frame.groups()
                if name == "DATA":
                    transmitted[modules[sender]].append(float(start))
                else:
                    beacons.append(float(start))
    return scans, received, transmitted, beacons


def package_trace(run):
    scans, received, transmitted, beacons = exchange_times(run.elog)
    reports = received["coordinator.app"]
    replies = received["device.app"]
    if not (len(scans) == len(reports) == len(replies) == PACKAGE_COUNT ==
            run.scalar("device.app", "receivedMsdus")):
        raise ValueError(f"{run.config}: missing a complete package exchange")

    packages = []
    events = []
    for index, (scanned, coordinator, decision) in enumerate(zip(scans, reports, replies, strict=True)):
        # With one outstanding scan, only the matching frame can precede each delivery.
        uplink, = [time for time in transmitted["device.nic.radio"] if scanned < time < coordinator]
        downlink, = [time for time in transmitted["coordinator.nic.radio"] if coordinator < time < decision]
        replies_after_beacon = [time for time in beacons if coordinator < time < downlink]
        if len(replies_after_beacon) != (run.config == "ReservedSlots"):
            raise ValueError(f"{run.config}: unexpected beacon between the scan and reply")
        beacon, = replies_after_beacon or [None]
        if beacon is not None:
            events.append((beacon, f"Package {index + 1} waits across a new beacon"))
        travel_time = TRAVEL_TIMES_S[index % len(TRAVEL_TIMES_S)]
        deadline = scanned + travel_time
        sorted_on_time = decision <= deadline
        packages.append(dict(index=index, scanned=scanned, uplink=uplink, coordinator=coordinator,
                             next_beacon=beacon, downlink=downlink, decision=decision,
                             deadline=deadline, sorted=sorted_on_time))
        events.extend(((scanned, f"Package {index + 1}: scanner issues report"),
                       (uplink, f"Package {index + 1}: report goes on air"),
                       (downlink, f"Package {index + 1}: decision goes on air"),
                       (decision, f"Package {index + 1}: controller decision arrives"),
                       (deadline, f"Package {index + 1}: " +
                        ("diverter sorts" if sorted_on_time else "diverter misses deadline"))))

    sorted_count = sum(package["sorted"] for package in packages)
    allocations = int(run.scalar("coordinator.nic.mac", "gtsAllocations:count"))
    latency = median(decision - scanned for scanned, decision in zip(scans, replies, strict=True))
    return dict(label="Poll in open access" if run.config == "Poll" else "Reserved GTS",
                duration=27, events=sorted(events), packages=packages, sorted_count=sorted_count,
                allocations=allocations, median_latency=latency,
                metrics=[["Sorted on time", f"{sorted_count}/{PACKAGE_COUNT}"],
                         ["Median decision", f"{latency * 1000:.2f} ms"],
                         ["Slot allocations", str(allocations)]])


def analyze(runs):
    poll, reserved = (package_trace(run) for run in runs)
    if (poll["allocations"], reserved["allocations"]) != (0, 2 * PACKAGE_COUNT):
        raise ValueError("Expected one pair of GTS allocations for each reserved exchange")
    if (poll["sorted_count"], reserved["sorted_count"]) != (8, 4):
        raise ValueError("Expected the two access policies to meet different travel deadlines")
    return [poll, reserved]
