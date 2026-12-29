# SPDX-License-Identifier: LGPL-3.0-or-later
"""Run the LoRaWAN examples and check radio, gateway and application evidence."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from decimal import Decimal
from pathlib import Path
import re
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
MAC = "device[0].mac"
RADIO = "device[0].radio"
SERVER = "server.networkServer"
SENSOR = "device[0].sensor"
SINK = "server.sink"
READING = "000102030405060708090a0b"
UP = "40ad1b01268000000a" + READING + "cedbe282"
DOWN = "60ad1b01260000000ba509ea9c49"
WINDOWS = {
    "FirstWindow": 1, "SecondWindow": 2, "TooLate": 0, "AtFirst": 1,
    "PastFirst": 2, "AtSecond": 2, "PastSecond": 0, "Reordered": 1,
    "Refused": 0, "Busy": 1, "Straggler": 1, "NoBudget": 0,
}
HORIZONS = {
    3: ["Blocking", "Duplex"],
    6: [*WINDOWS, "TooLarge", "PoolThree", "PoolTwo", "SameRate", "CrossRate",
        "Independent", "BeforeLock", "AfterLock", "BadThenGood",
        "ForeignThenGood", "BothLocations", "Options", "PortZero", "Backoff", "Queued", "Reuse"],
    8: ["JoinLost", "JoinBad"],
    14: ["Confirmed", "Retry", "NoAck", "Unconfirmed", "Timeout"],
    15: ["Identical", "Restart", "Exhaustion", "DownAck", "Replay", "Fresh", "Fixed", "Adaptive"],
    18: ["Join", "JoinSecond", "NonceLimit"],
    21: ["Excess"],
    23: ["OldSession"],
    29: ["JoinRestart"],
    33: ["Sticky"],
    34: ["Settings", "Negative"],
    0: ["InvalidRate"],
}
CASES = {name: limit for limit, names in HORIZONS.items() for name in names}


def verify(case, directory, status):
    log = (directory / "log").read_text()

    def require(ok, detail):
        if not ok:
            raise RuntimeError(f"{case}: {detail} (see {directory})")

    if case == "InvalidRate":
        require(status != 0 and "Unsupported LoRa data rate DR6" in log and "LoRa TX start=" not in log,
                "DR6 must fail before transmission")
        return
    require(status == 0 and "undisposed object:" not in log and "<!> Error:" not in log, "simulation failed")
    require(f"Simulation time limit reached -- at t={CASES[case]}s," in log, "wrong horizon")
    files = list(directory.glob("*.sca"))
    require(len(files) == 1, "missing or ambiguous scalar file")
    lines = files[0].read_text().splitlines()
    for attr in [f"configname {case}", "runnumber 0", "seedset 0", "repetition 0"]:
        require("attr " + attr in lines, f"missing run attribute {attr}")
    values = {}
    for line in lines:
        if line.startswith("scalar LoRaNetwork."):
            _, path, rest = line.split(maxsplit=2)
            key, value = rest.rsplit(maxsplit=1)
            values[path.removeprefix("LoRaNetwork."), key] = float(value)

    def check(module, **expected):
        for key, value in expected.items():
            actual = values.get((module, key))
            require(actual == value, f"{module} {key} expected {value}, got {actual}")

    def contains(*parts):
        for part in parts:
            require(part in log, f"missing {part}")

    def matches(pattern, expected):
        actual = re.findall(pattern, log)
        require(actual == expected, f"{pattern} expected {expected}, got {actual}")

    def deliveries(port, payload, counters):
        check(SINK if port == 10 else SENSOR, deliveries=len(counters))
        matches(rf"Delivery port={port} bytes=(\w+) counter=(\d+) ", [(payload, str(n)) for n in counters])

    if case in WINDOWS:
        window = WINDOWS[case]
        success = int(window != 0)
        reserved = int(success or case == "Refused")
        gateway = int(case == "Busy")
        check(MAC, attempts=1, nextUp=1, nextDown=success, accepted=success,
              rx1=1, rx2=int(window != 1), emptyWindows={0: 2, 1: 0, 2: 1}[window])
        check(RADIO, transmissions=1, airtime=0.061696, receptions=success)
        expected_on = {0: 0.274336, 1: 0.042216, 2: 1.166264}[window]
        require(abs(values[MAC, "receiverOn"] - expected_on) < 1e-12, "receiver-on time")
        check(SERVER, reports=2, decisions=1, uniqueReadings=1, nextUp=1, nextDown=reserved,
              queued=1-reserved, scheduled=reserved, lateCopies=int(case == "Straggler"))
        for i, gateway_name in enumerate(["gatewayA", "gatewayB"]):
            sent = int(success and gateway == i)
            check(gateway_name + ".radio[0]", receptions=1, transmissions=sent)
            check(gateway_name + ".forwarder", reports=1, downlinks=sent,
                  refusals=int(i == 0 and case == "Refused"))
        matches(r"Report id=(\d) end=1\.061696 arrival=[\d.]+ wire=(\w+)",
                [(i, UP) for i in ("10" if case == "Reordered" else "01")])
        deliveries(10, READING, [0])
        deliveries(11, "a5", [0] if success else [])
        contains("LoRa TX start=1 end=1.061696 hz=868100000 dr=5 bytes=25 ",
                 "counter=0 time=1.096696")
        if success:
            start, end, hz, dr = (("2.061696", "2.102912", 868100000, 5) if window == 1
                                  else ("3.061696", "4.216768", 869525000, 0))
            local = "2.068696" if case == "Reordered" else start
            contains(f"Reserved RX{window} id={gateway} ", f"Gateway TX id={gateway} localStart={local} wire={DOWN}",
                     f"LoRa TX start={start} end={end} hz={hz} dr={dr} bytes=14 ",
                     f"Delivery port=11 bytes=a5 counter=0 time={end}")
        if case == "Refused":
            contains("Command id=0 received=2.106696 requested=2.061696")
    elif case in ("Identical", "Restart", "Exhaustion"):
        counters = {"Identical": [0, 1], "Restart": [65535, 65536], "Exhaustion": [4294967295]}[case]
        after = counters[-1] + 1
        check(MAC, attempts=len(counters), nextUp=after, nextDown=after,
              exhausted=int(case == "Exhaustion"), restarts=int(case == "Restart"))
        check(SERVER, reports=2*len(counters), nextUp=after, nextDown=after)
        deliveries(10, READING, counters)
        deliveries(11, "a5", counters)
        if case == "Exhaustion":
            check(RADIO, transmissions=1)
            matches(r"Uplink counter=(\d+) attempt=(\d+) ", [("4294967295", "1")])
            matches(r"LoRa TX start=([\d.]+) end=([\d.]+) hz=(\d+) dr=5 bytes=25 ", [("1", "1.061696", "868100000")])
            # Only the low 16 counter bits appear on the wire. Match both gateway copies.
            reports = re.findall(r"Report id=(\d) end=1\.061696 arrival=[\d.]+ wire=(\w+)", log)
            require(sorted(gateway for gateway, _ in reports) == ["0", "1"] and
                    reports[0][1] == reports[1][1] and reports[0][1][12:16] == "ffff",
                    "expected two matching reports of the final uplink")
        if case == "Restart":
            contains("Restart nextUp=65536 nextDown=65536")
    elif case == "TooLarge":
        check(MAC, oversized=1, nextUp=0)
        check(RADIO, transmissions=0)
        check(SERVER, reports=0)
    elif case in ("PoolThree", "PoolTwo", "SameRate", "CrossRate", "Reuse"):
        n = {"PoolTwo": 2, "SameRate": 1}.get(case, 3)
        check(SERVER, reports=2*n, uniqueReadings=n)
        check(SINK, deliveries=n)
        for g in ("gatewayA", "gatewayB"):
            check(g + ".forwarder", reports=n)
            check(g + ".radio[0]", overlap=2 if case == "SameRate" else 0,
                  receptions={"SameRate": 0, "CrossRate": 2, "Reuse": 2}.get(case, 1))
            check(g + ".radio[2]", capacityLoss=int(case in ("PoolTwo", "Reuse")))
        if case in ("CrossRate", "Reuse"):
            # Compare the on-air intervals with the end times and little-endian
            # DevAddr and FCnt fields reported independently by both gateways.
            transmissions = re.findall(r"LoRa TX start=([\d.]+) end=([\d.]+) hz=(\d+) dr=(\d+)", log)
            reports = re.findall(r"Report id=(\d+) end=([\d.]+) arrival=[\d.]+ wire=40(\w{8})\w\w(\w{4})", log)
            require(len(transmissions) == (3 if case == "CrossRate" else 4), "unexpected TX count")
            first, second, third = transmissions[:3]
            expected = [(first[1], "ad1b0126", "0000"), (second[1], "ae1b0126", "0000")]
            if case == "CrossRate":
                require(first[2:] == ("868100000", "5") and second[2:] == ("868100000", "4")
                        and float(first[0]) < float(second[0]) < float(first[1]) < float(second[1]),
                        "expected overlapping DR5 and DR4 transmissions on channel zero")
                expected.append((third[1], "af1b0126", "0000"))
            else:
                later = transmissions[3]
                require(third[2] == "868500000" and float(third[0]) < min(float(first[1]), float(second[1]))
                        and float(later[0]) > float(third[1]), "expected contention and later reuse")
                expected.append((later[1], "af1b0126", "0100"))
                deliveries(10, "000102030405060708090a0b", [0, 0, 1])
            require(sorted(reports) == sorted((g, *reading) for g in ("0", "1") for reading in expected),
                    "unexpected gateway report identities, counters or end times")
    elif case in ("Blocking", "Duplex"):
        check("gatewayA.forwarder", downlinks=1, reports=1 if case == "Blocking" else 4)
        contains("Gateway TX id=0 localStart=2.061696")
        for i in range(3):
            check(f"gatewayA.radio[{i}]", txBlocked=int(case == "Blocking"))
    elif case in ("Independent", "BeforeLock", "AfterLock", "BadThenGood", "ForeignThenGood"):
        miss = case == "AfterLock"
        bad = case in ("BadThenGood", "ForeignThenGood")
        check(MAC, accepted=int(not miss), rejected=int(bad), rx2=int(bad or miss), nextDown=int(not miss))
        check(RADIO, latePreamble=int(miss), receptions=int(not miss)+int(bad))
        deliveries(11, "a5", [] if miss else [0])
        contains("RX1 ready=2.060696 latest=2.065768 deadline=2.070888", "Radio mode changed from SLEEP to RECEIVER")
        if case == "AfterLock":
            check(MAC, emptyWindows=2)
        if case == "BeforeLock":
            contains("LoRa reception start=2.065767999999", "LoRa reception end=2.106983999999 success=1",
                     "Delivery port=11 bytes=a5 counter=0 time=2.106983999999")
        if bad:
            contains("LoRa reception end=2.102912 success=1", "LoRa reception start=3.061696",
                     "Downlink counter=0 RX2 ack=0 end=4.216768")
    elif case in ("BothLocations", "Options", "PortZero"):
        valid = int(case != "BothLocations")
        check(RADIO, receptions=1)
        check(MAC, accepted=valid, rejected=1-valid, delay=1+valid, nextDown=valid)
        check(SENSOR, deliveries=0)
        check(SERVER, reports=2, scheduled=0)
    elif case in ("Confirmed", "Retry", "NoAck", "Unconfirmed", "Excess", "Timeout"):
        n = 1 if case in ("Confirmed", "Unconfirmed") else 2
        extra = int(case == "Excess")
        check(MAC, attempts=n, nextUp=1, acknowledged=int(case not in ("NoAck", "Unconfirmed")), rx2=n-1)
        check(SERVER, reports=2*(n+extra), decisions=n+extra, excess=extra,
              nextDown=1 if case == "NoAck" else n, scheduled=1 if case == "NoAck" else n)
        deliveries(10, "01" if case == "Timeout" else READING, [0])
        matches(r"Uplink counter=(\d+) attempt=(\d+)", [("0", str(i+1)) for i in range(n)])
        check(RADIO, transmissions=n)
        check("gatewayA.forwarder", downlinks=1 if case == "NoAck" else n)
        check("gatewayB.forwarder", downlinks=0)
        if case == "Unconfirmed":
            check(MAC, accepted=1)
            deliveries(11, "a5", [0])
        if n == 2:
            wire = "80ad1b01268000000a0109be8792" if case == "Timeout" else "80ad1b01268000000a"+READING+"613af447"
            matches(r"Report id=\d end=[\d.]+ arrival=[\d.]+ wire=(\w+)", [wire]*(2*(n+extra)))
            size = 14 if case == "Timeout" else 25
            tx = re.findall(rf"LoRa TX start=([\d.]+) end=([\d.]+) hz=(\d+) dr=5 bytes={size} dBm=16", log)
            if case == "NoAck":
                contains("Downlink counter=0 RX1 ack=0")
            require(len(tx) == 2 and tx[0][2] != tx[1][2], "expected two transmissions on different channels")
            gap = Decimal(tx[1][0]) - Decimal(tx[0][1])
            require(gap >= 3 and (case != "Timeout" or gap <= 5), "retry outside timing bounds")
            if case != "Timeout":
                require(Decimal(tx[1][0]) >= Decimal("7.1696"), "band duty violated")
            if case != "NoAck":
                check(RADIO, weak=1)
                matches(r"Gateway TX id=\d localStart=[\d.]+ wire=60ad1b012620(\w{4})\w{8}\b", ["0000", "0100"])
                contains("Downlink counter=1 RX1 ack=1")
            if extra:
                matches(r"Report id=(\d) end=16\.061696 arrival=[\d.]+ wire=(\w+)",
                        [(i, "80ad1b01268000000a"+READING+"613af447") for i in "01"])
    elif case == "DownAck":
        contains("Gateway TX id=0 localStart=2.061696 wire=a0ad1b01260000000ba53e38c50c",
                 "Validated up=1 attempt=1 copies=2 options= ack=1")
        deliveries(11, "a5", [0])
        check(SERVER, downlinkAcks=1, uniqueReadings=2)
    elif case in ("Replay", "Fresh"):
        check(RADIO, receptions=2)
        check(MAC, rejected=int(case == "Replay"))
        deliveries(11, "a5", [0] if case == "Replay" else [0, 1])
    elif case == "Queued":
        check(MAC, attempts=2, emptyWindows=4)
        contains("RX2 ready=3.060696 latest=3.161 deadline=3.32484 ")
        matches(r"LoRa TX start=([\d.]+) ", ["1", "3.32484"])
        deliveries(10, READING, [0, 1])
    elif case == "Settings":
        check(MAC, attempts=3, rate=4, delay=2, offset=1, rx2Rate=2)
        contains("Validated up=1 attempt=1 copies=2 options=050708030704 ",
                 "LoRa TX start=9 end=9.133632 hz=868300000 dr=4 bytes=31 dBm=14",
                 "bandFree=22.3632 aggregateFree=26.104896", "LoRa TX start=26.104896 ")
    elif case == "Negative":
        check(MAC, rate=5, delay=1, offset=0, rx2Rate=0)
        contains("Validated up=1 attempt=1 copies=2 options=05000300 ")
    elif case == "Sticky":
        matches(r"Uplink counter=(\d+) attempt=1 ack=0 options=(\w*)|Downlink counter=(\d+) ",
                [("0", "", ""), ("", "", "0"), ("1", "050708", ""), ("2", "050708", ""),
                 ("", "", "1"), ("3", "", "")])
        matches(r"Validated up=(\d+) ", ["0", "2", "3"])
        check(SERVER, reports=6, scheduled=2)
        check(MAC, accepted=2)
    elif case in ("Fixed", "Adaptive"):
        check(SERVER, reports=2, uniqueReadings=1)
        check(MAC, rate=4 if case == "Fixed" else 5, attempts=2)
        contains("LoRa TX start=1 end=1.113152 hz=868100000 dr=4",
                 "LoRa TX start=12.3152 end=" + ("12.428352 hz=868300000 dr=4" if case == "Fixed"
                                                   else "12.382016 hz=868300000 dr=5"))
    elif case == "Backoff":
        check(MAC, rate=4)
        contains("wire=40ad1b0126c00000", "LoRa TX start=1 end=1.113152 hz=868100000 dr=4 bytes=25 ")
    elif case in ("JoinLost", "JoinBad", "NonceLimit"):
        check(MAC, attempts=0, joined=0, joins=1, exhausted=int(case == "NonceLimit"),
              nextDevNonce=65536 if case == "NonceLimit" else 1, rejected=int(case == "JoinBad"))
        check(RADIO, weak=int(case != "JoinBad"), receptions=int(case == "JoinBad"))
        check(SERVER, confirmedSessions=0, pendingSession=1, uniqueReadings=0)
    elif case in ("Join", "JoinSecond", "JoinRestart", "OldSession"):
        restart = int(case == "JoinRestart")
        check(MAC, joined=1, joins=1+restart, restarts=restart, nextUp=1, nextDevNonce=1+restart)
        check(SERVER, confirmedSessions=1, pendingSession=0, nextUp=1, rejected=int(case == "OldSession"))
        check("server.joinService", lastDevNonce=restart, nextJoinNonce=1+restart, ignored=int(case == "OldSession"))
        deliveries(10, READING, [0, 0] if case == "OldSession" else [0])
        contains("LoRa TX start=1 end=1.061696", "Reserved RX2 id=0 localStart=7.061696" if case == "JoinSecond"
                 else "Reserved RX1 id=0 localStart=6.061696")
        if case == "JoinSecond":
            contains("LoRa TX start=7.061696 end=8.216768 hz=869525000 dr=0 bytes=17")
        if restart:
            matches(r"Join request devNonce=(\d+)|Restart nextUp=0 nextDown=0 devNonce=(\d+)|"
                    r"Session installed joinNonce=(\d+)",
                    [("0", "", ""), ("", "1", ""), ("1", "", ""), ("", "", "1")])
            check(MAC, channels=4, delay=2, offset=1, rx2Rate=2, accepted=1)
            contains("Restart nextUp=0 nextDown=0 devNonce=1", "hz=867100000 dr=5 bytes=25")
        if case == "OldSession":
            check(SERVER, reports=10, decisions=5)
            contains("end=14.061696 arrival=14.071696 wire=40ad1b0126800500")
    else:
        raise ValueError(f"No expectations for {case}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="debug")
    parser.add_argument("--jobs", type=int, default=2)
    args = parser.parse_args()
    base = ROOT / "out" / "lorawan"
    base.mkdir(parents=True, exist_ok=True)
    results = Path(tempfile.mkdtemp(prefix=args.mode+"-", dir=base))
    print(results, flush=True)

    def run(case):
        directory = results / case
        directory.mkdir()
        with (directory / "log").open("w") as log:
            process = subprocess.run(
                [ROOT / "bin/miot", "--"+args.mode, "-u", "Cmdenv", "-f", "omnetpp.ini",
                 "-c", case, "-r", "0", "--result-dir="+str(directory)],
                cwd=HERE, stdout=log, stderr=subprocess.STDOUT, timeout=180)
        verify(case, directory, process.returncode)
        print("PASS", case, flush=True)

    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        list(pool.map(run, CASES))


if __name__ == "__main__":
    main()
