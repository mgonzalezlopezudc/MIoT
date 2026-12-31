# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check BLE radio, controller and host traces. Add --paired for 200 discovery runs.

Core 5.4 amended 2024-06-11. Updates 18552 27096 27195 28108 28936 29015 29774.
Model regressions for the fixed schedules and addresses in omnetpp.ini.
"""
import argparse
import csv
import re
import statistics
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from decimal import Decimal
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
A, S, B = "advertiser", "scanner[0]", "scanner[1]"
ADV = "aad6be898e20090190785634120201069d7ded"
REQ = "aad6be898e030c029078563412019078563412e8a4f8"
RSP = "aad6be898e040a01907856341203094d49367323"
EVENT = re.compile(r"time=(\S+) module=BleNetwork\.(\S+) BLE (.*)")
FULL = [4, 23, 21, 29, 30, 30, 17, 35, 27, 9, 11, 5]


def expect(observed, expected):
    if observed != expected:
        raise ValueError(f"Expected {expected!r}, got {observed!r}")


def run(folder, mode, config):
    dest = folder / config
    dest.mkdir()
    runs = "0..99" if config.endswith("Window") else "0"
    args = [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", "omnetpp.ini",
            "-c", config, "-r", runs, "--result-dir=" + str(dest),
            "--cmdenv-express-mode=false", "--cmdenv-event-banners=false",
            "--cmdenv-log-prefix=[%l] time=%t module=%M "]
    with (dest / "log").open("w") as stream:
        result = subprocess.run(args, cwd=HERE, stdout=stream, stderr=subprocess.STDOUT, timeout=600)
    if config == "Invalid":
        expect(result.returncode != 0, True)
        expect("Invalid LE connection parameters" in (dest / "log").read_text(), True)
    elif result.returncode:
        raise RuntimeError(f"Failed {dest}/log")


class Trace:
    def __init__(self, path, number, log, horizon):
        name = path.name
        expect(log.count("Simulation time limit reached"), 1)
        expect(f"time limit reached -- at t={horizon}s," in log, True)
        expect("undisposed object:" in log, False)
        data = (path / f"{name}-#{number}.sca").read_text()
        run_id = re.search(r"^run (.*)$", data, re.M)[1]
        expect(f"Assigned runID={run_id}\n" in log, True)
        for key, value in (("configname", name), ("runnumber", number), ("seedset", number)):
            expect(f"attr {key} {value}\n" in data, True)
        self.scalars = {}
        for module, key, value in re.findall(r"^scalar BleNetwork\.(\S+) (\w+) (\S+)$", data, re.M):
            self.scalars[module, key] = float(value)
        self.rows = [(Decimal(t) * 1000000, m, msg) for t, m, msg in EVENT.findall(log)]
        self.air = [(t, m.split(".")[0], int(ch), wire)
                    for t, m, msg in self.rows if m.endswith(".radio")
                    for ch, wire in re.findall(r"^air ch=(\d+) bytes=(\w+)$", msg)]
        if name != "InvalidUpdate":
            expect([msg for _, _, msg in self.rows if msg.startswith("rejected")], [])

    def select(self, node, pattern):
        return [(t, *match.groups()) for t, m, msg in self.rows
                if m.split(".")[0] == node and (match := re.fullmatch(pattern, msg))]

    def values(self, node, pattern):
        return [v for _, v in self.select(node, pattern)]

    def samples(self):
        return self.values(A, r"sample=(\w+)")

    def att(self, node):
        return self.values(node, r"att-rx handle=\d+ bytes=(\w+)")

    def channels(self, node, sequence):
        events = self.select(node, r"event=(\d+) ch=(\d+) .*")
        expect([(int(i), int(ch)) for _, i, ch in events[:len(sequence)]], list(enumerate(sequence)))
        tunes = self.values(node, r"tune ch=(\d+) MHz=\d+")
        expect(list(map(int, tunes[1:1 + len(sequence)])), sequence)


def trace(folder, name, horizon="0.7"):
    path = folder / name
    return Trace(path, 0, (path / "log").read_text(), horizon)


def advertising_schedule(run):
    offered = [(t, ch) for t, n, ch, p in run.air if n == A and p == ADV]
    starts = [t for t, ch in offered if ch == 37]
    expect(0 <= starts[0] < 100000, True)
    expect(all(100000 <= b - a <= 110000 for a, b in zip(starts, starts[1:])), True)
    return starts, offered


def discovery(folder):
    for name in ("Active", "Passive", "OtherChannel", "WrongAddress", "Vector",
                 "BadAccess", "BadCrc", "ShortAddress", "Late", "Filter"):
        r = trace(folder, name, "0.02")
        reports = {"Active": 2, "Passive": 1, "Vector": 1, "WrongAddress": 1}.get(name, 0)
        expect(r.scalars[S + ".host", "reports"], reports)
        expect(r.scalars[S + ".host", "names"], int(name == "Active"))
        expect(r.values(S, "tune ch=(.*)"), ["38 MHz=2426" if name == "OtherChannel" else "37 MHz=2402"])
        if reports:
            expect(r.scalars[S + ".host", "firstAddress"], 0.010152)
        if name == "Active":
            expect(r.air, [(10000, A, 37, ADV), (10302, S, 37, REQ), (10628, A, 37, RSP)])
            expect(r.select(A, "end ch=37"), [(10152,), (10788,)])
            expect(r.select(S, "end ch=37"), [(10478,)])
            expect(r.select(S, "name=MI"), [(10788,)])
        elif name == "WrongAddress":
            wrong = "aad6be898e030c029078563412049078563412ff0e5e"
            expect(r.air, [(10000, A, 37, ADV), (10302, S, 37, wrong)])
            expect(r.select(A, "rx event=0 result=valid bytes=" + wrong), [(10478,)])
            expect(r.select(A, "address-mismatch"), [(10478,)])
        else:
            expect(len(r.air), 1)
            expect(r.air[0][:3], (10000, A, 37))
            reason = {"ShortAddress": "address-length", "BadAccess": "access", "BadCrc": "crc"}.get(name)
            if reason:
                expect(r.values(S, "rx event=0 result=(.*) bytes=.*"), [reason])
            else:
                expect(r.air[0][3], ADV)
            if name == "Late":
                expect(r.select(S, "missed-preamble ch=37"), [(10000,)])
    for name in ("Three", "ThreeActive"):
        r = trace(folder, name, "0.35")
        starts, offered = advertising_schedule(r)
        expect(len(starts), 4)
        expect(offered, [(t + 2000 * i, 37 + i) for t in starts for i in range(3)])
        expect(sum(p == RSP for _, _, _, p in r.air), int(name == "ThreeActive"))
    r = trace(folder, "Collision", "0.27")
    req2 = "aad6be898e030c039078563412019078563412e83ab9"
    expected = []
    for t in (10000, 130000, 250000):
        expected.extend([(t, A, 37, ADV), (t + 302, S, 37, REQ)])
        expected.append((t + 302, B, 37, req2) if t < 250000 else (250628, A, 37, RSP))
    expect(sorted(r.air), sorted(expected))
    expect(r.select(A, "overlap .*"), [(10478,), (130478,)])
    for node, count in [(S, "1"), (B, "2")]:
        expect(r.values(node, "scan success=0 upper=2 count=(.)"), [count])
        expect(r.select(node, "rx event=0 result=valid bytes=" + ADV), [(10152,), (130152,), (250152,)])
        expect(r.scalars[node + ".host", "names"], int(node == S))


def connections(folder):
    for name, sequence in [
            ("Connect", FULL), ("Sparse", [2, 1, 2]), ("Sparse2", [1, 2] * 6),
            ("InitiatorCsa1", [5, 10, 15]), ("Map", [4, 35] * 4 + [27, 9, 9, 27]),
            ("MissingFirst", FULL), ("FirstData", FULL), ("CorruptFirst", FULL), ("Drift", FULL)]:
        r = trace(folder, name)
        expect(r.air[1][:3], (10302, S, 37))
        expect(len(r.air[1][3]), 88)
        expect(int(r.air[1][3][10:12], 16) & 15, 5)
        expect(int(r.air[0][3][10:12], 16) & 32, 0 if name == "Sparse" else 32)
        expect(int(r.air[1][3][10:12], 16) & 32, 0 if name in ("Sparse", "InitiatorCsa1") else 32)
        algo = "1" if name in ("Sparse", "InitiatorCsa1") else "2"
        for node in (A, S):
            r.channels(node, sequence)
            expect(r.values(node, r"created handle=\d+ csa=(.) access=2587001712 init=1193046"), [algo])
            expect(r.values(node, "established event=(.) .*"), ["1" if name == "MissingFirst" else "0"])
            expect(r.select(node, "closed .*"), [])
        central = [(t, ch) for t, n, ch, _ in r.air if n == S and ch < 37]
        if name != "Drift":
            expect(central[:len(sequence)], [(13154 + i * 30000, ch) for i, ch in enumerate(sequence)])
        else:
            expect(central[1][0] - central[0][0] < 30000, True)
            expect(len(r.select(A, "reset .*")), len(central))
        if name == "MissingFirst":
            expect(r.select(A, "drop event=0"), [(13234,)])
            # The earlier CONNECT_IND also logs event 0, before the first data anchor.
            expect([t for t, in r.select(A, "rx event=0 .*") if t >= 13154], [])
        if name == "Sparse":
            expect(r.select(A, "drop event=1"), [(43234,)])
        if name in ("CorruptFirst", "FirstData"):
            bad = int(name == "CorruptFirst")
            expect(r.select(A, f"established event=0 anchor=0.013154 badCrc={bad}"), [(13290,)])
            expect(len(r.select(A, "reset event=0 .*")), 1 - bad)
            if bad:
                expect(r.values(A, "event=0 .* nesn=(.)"), ["0"])
            expect(r.values(A, "event=1 .* nesn=(.)"), [str(1 - bad)])
            expect(r.select(A, "reset event=1 .*"), [(43290 if bad else 43234,)])
            expect(r.values(A, r"host event=(\d+) llid=2 bytes=030004000a0300"), [str(bad)])
            expect(r.att(A), ["0a0300"])
            expect(r.values(A, "event=2 .* nesn=(.)"), [str(bad)])
    r = trace(folder, "MissingConnect")
    expect(len(r.select(S, "event=.*")), 6)
    expect(len(r.select(S, "closed reason=establishment-failed event=5 .*")), 1)
    expect(r.select(A, "created .*"), [])
    for name in ("Valid", "Update", "InvalidUpdate"):
        r = trace(folder, name)
        expect(len(r.select(S, "rejected command=.*")), int(name == "InvalidUpdate"))
        for node in (A, S):
            expect(len(r.select(node, "applied event=8 .* interval=40 timeout=11")), int(name == "Update"))
            starts = [t for t, n, ch, _ in r.air if n == node and ch < 37]
            expect(starts[9] - starts[8], 30000 if name == "InvalidUpdate" else 50000)
    for name in ("Supervision", "Restore", "CorruptRestore", "InEvent", "Terminate"):
        r = trace(folder, name, "1.05" if name.endswith("Restore") else "0.7")
        for node in (A, S):
            reason = "terminated" if name == "Terminate" else "supervision"
            (end, last), = r.select(node, f"closed reason={reason} event=.* lastValid=(.*)")
            valid = r.select(node, "reset .*")
            expect(Decimal(last) * 1000000, valid[-1][0])
            if name == "InEvent":
                expect(end, 134446 if node == A else 134354)
            elif name == "Terminate":
                expect(end, 133480)
            else:
                expect(end - valid[-1][0], 500000)
                expect(len(valid), 2 if name == "Restore" and node == A else 1)
        if name in ("Restore", "CorruptRestore"):
            expect(r.values(A, "rx event=16 result=(.*) bytes=.*"), ["valid" if name == "Restore" else "crc"])


def attributes(folder):
    r = trace(folder, "Reassembly")
    expect(r.att(A), [])
    for reason in ("unexpected-continuation", "truncated size=5", "overflow",
                   "invalid-header cid=4 length=24 creditProfile=0 channels=0", "discard partial=5"):
        expect(len(r.select(A, reason)), 1)
    r = trace(folder, "Timeout", "31")
    expect(r.att(S), ["100100ffff0028"])
    expect(r.att(A), [])
    expect(r.select(A, "transaction-failed handle=2"), [(30013234,)])
    expect(r.select(A, "request-refused reason=timeout"), [(30044401,)])
    expect(r.values(A, "att-tx handle=2 bytes=(.*)"), ["100100ffff0028"])
    for node in (A, S):
        expect(r.select(node, "closed .*"), [])
        expect(r.select(node, "reset .*")[-1][0] > 30900000, True)

    for name in ("Twenty", "Mtu23", "Mtu64"):
        r = trace(folder, name, "1")
        value = bytes(range(1, 22 if name == "Mtu64" else 21)).hex()
        expect(r.samples(), [value])
        expect(r.att(A).count("034000"), int(name == "Mtu64"))
        expect(r.att(S), (["024000"] if name == "Mtu64" else []) + ["1204000100"])
        data = r.select(A, r"host event=(\d+) llid=(.) bytes=(.*)")
        if name == "Mtu64":
            expect([row[1:] for row in data[-2:]], [
                ("6", "2", "180004001b0300" + value[:-2]), ("7", "1", "15")])
        else:
            expect(data[-1][1:], ("4", "2", "170004001b0300" + value))
        expect(r.values(S, "updated=(.*) cccd=1"), [value + ("15" if name == "Mtu23" else "")])

    r = trace(folder, "Reconnect", "2.5")
    expect(r.samples(), ["01"])
    expect(r.values(S, "updated=(.*)"), ["01 cccd=1", "02 cccd=0", "03 cccd=0"])
    expect(r.values(A, "silent-window-ended event=(.*)"), ["32", "20"])
    expect(r.att(A)[8:13], ["13", "0b0000", "0b02", "13", "0b0100"])
    expect(r.att(A)[-2:], ["0b0000", "0b03"])
    expect(r.values(S, "att-rx handle=4 bytes=(.*)"),
           ["100100ffff0028", "08010004000328", "0404000400", "0a0400", "0a0300"])
    for node in (A, S):
        expect(len(r.select(node, "closed reason=terminated .*")), 1)
        expect(len(r.select(node, "created .*")), 2)
    r = trace(folder, "Indicate", "1")
    expect(r.samples(), ["01", "02"])
    expect(r.att(S)[6:], ["1204000200", "1e", "1e"])
    expect(len(r.select(S, "queued-indication")), 1)
    expect(r.select(S, "att-rx handle=3 bytes=1e")[0][0], 583504)
    expect(r.select(S, "att-tx handle=3 bytes=1d030002"), [(583504,)])
    expect(r.select(A, "sample=(.*)"), [(493298, "01"), (613298, "02")])


def delivery(folder):
    sample = "aa7083329a0208040004001b0300015b6cec"
    ack = "aa7083329a05009bda8a"
    refused = "aa7083329a010048dc8a"
    for name in ("Notify", "LostAck", "Full"):
        r = trace(folder, name, "1")
        expect(r.att(S), ["100100ffff0028", "08010004000328", "0404000400", "0affff",
                          "120300ff", "0a0300", "1204000100"])
        expect(r.att(A), ["111401000400d614c53a742046bf8c7ce510010074a1",
                          "09150200320300d614c53a742046bf8c7ce510020074a1",
                          "050104000229", "010affff01", "0112030003", "0b00", "13", "1b030001"])
        expect(r.samples(), ["01"])
        expect(r.values(A, r"host event=(\d+) llid=2 bytes=040004001b030001"),
               ["17" if name == "Full" else "16"])
        attempts = [16] if name == "Notify" else [16, 17]
        # Full accepts the first empty reply. Its next NESN changes although
        # the pending sample's SN, LLID and payload must be preserved.
        retry = "aa7083329a0608040004001b03000134ea6d" if name == "Full" else sample
        expected = [(493154, 21, sample)]
        if len(attempts) == 2:
            expected.append((523154, 10, retry))
        expect([(t, ch, p) for t, n, ch, p in r.air if n == S and "1b030001" in p], expected)
        for event, (start, _, wire) in zip(attempts, expected):
            expect(r.select(A, f"rx event={event} result=valid bytes={wire}"), [(start + 144,)])
        for event in attempts:
            start = 13154 + event * 30000
            reply = (refused if event == 16 else "aa7083329a0d003dd78a") if name == "Full" else ack
            expect([p for t, n, _, p in r.air if n == A and t == start + 294], [reply])
            if name == "LostAck" and event == 16:
                expect(r.select(S, "drop event=16"), [(start + 374,)])
                expect(r.select(S, "rx event=16 .*"), [])
            else:
                expect(r.select(S, f"rx event={event} result=valid bytes={reply}"), [(start + 374,)])
        expect(len(r.select(A, "duplicate event=17")), int(name == "LostAck"))
        expect(len(r.select(A, "full event=16")), int(name == "Full"))
        for event in range(18, 28):
            for node in (A, S):
                expect(len(r.select(node, f"rx event={event} result=valid bytes=aa7083329a..00......")), 1)


def paired(folder):
    inputs = {}
    with (folder / "paired.csv").open("w", newline="") as output:
        writer = csv.writer(output)
        writer.writerow(["config", "seed", "address_s", "name_s", "receiver_s"])
        for name, window in (("ShortWindow", 0.005), ("LongWindow", 0.020)):
            path = folder / name
            logs = (path / "log").read_text().split("Preparing for running configuration ")[1:]
            expect(len(logs), 100)
            expect(len(list(path.glob("*.sca"))), 100)
            times, receivers, only = [], [], 0
            for number, log in enumerate(logs):
                r = Trace(path, number, log, "5")
                starts, packets = advertising_schedule(r)
                expect(starts[-1] >= 4890000, True)
                expect(packets, [(t + 2000 * i, 37 + i) for t in starts
                                 for i in range(3) if t + 2000 * i < 5000000])
                expect(packets, inputs.setdefault(number, packets))
                address = r.scalars.get((S + ".host", "firstAddress"))
                first = r.scalars.get((S + ".host", "firstName"))
                on = r.scalars[S + ".radio", "receiverOnSeconds"]
                expect(r.scalars[S + ".host", "names"], int(first is not None))
                expect(r.scalars[S + ".host", "reports"], int(first is not None) + int(address is not None))
                expect(round(on, 9), round(125 * window - 0.000366 * (first is not None), 9))
                if first is not None:
                    expect(0 < address < first <= 5, True)
                    expect(r.values(S, "name=(.*)"), ["MI"])
                    times.append(first)
                elif address is not None:
                    expect(0 < address <= 5, True)
                    only += 1
                receivers.append(on)
                writer.writerow([name, number, address, first, on])
            print(name, "names", len(times), "address only", only, "mean s", statistics.mean(times),
                  "median s", statistics.median(times), "mean receiver s", statistics.mean(receivers))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="debug")
    parser.add_argument("--paired", action="store_true")
    parser.add_argument("--jobs", type=int, default=2)
    args = parser.parse_args()
    (ROOT / "out").mkdir(exist_ok=True)
    folder = Path(tempfile.mkdtemp(dir=ROOT / "out", prefix=f"ble-{args.mode}-"))
    print(folder, flush=True)
    configs = re.findall(r"^\[Config (\w+)\]", (HERE / "omnetpp.ini").read_text(), re.M)
    with ThreadPoolExecutor(args.jobs) as pool:
        list(pool.map(lambda name: run(folder, args.mode, name),
                      [name for name in configs if args.paired or not name.endswith("Window")]))
    for check in (discovery, connections, attributes, delivery):
        check(folder)
        print("PASS", check.__name__)
    if args.paired:
        paired(folder)


if __name__ == "__main__":
    main()
