# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check admission and recovery observations in the protocol examples."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def require(condition, detail):
    if not condition:
        raise ValueError(detail)


def run(mode, directory, config, number=0):
    ini = "routing.ini" if directory == "thread" else "omnetpp.ini"
    with tempfile.TemporaryDirectory() as output:
        result = subprocess.run(
            [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-f", ini, "-c", config,
             "-r", str(number), "--result-dir=" + output, "--cmdenv-express-mode=false",
             "--cmdenv-event-banners=false", "--cmdenv-log-prefix=%M: "],
            cwd=ROOT / "examples" / directory, text=True, stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT)
        log = result.stdout
        require(result.returncode == 0 and "Simulation time limit reached" in log,
                f"{config} #{number} failed\n{log[-1800:]}")
        scalar, = Path(output).glob("*.sca")
        rows = scalar.read_text().splitlines()
        identity = {f"attr configname {config}", f"attr runnumber {number}"}
        if directory in ("thread", "matter"):
            identity.add("attr iterationvars $raw=" + ("true" if number else "false"))
        require(identity.issubset(rows), f"{config} #{number} run mismatch")

    def expect(module, **metrics):
        for metric, value in metrics.items():
            prefix = f"scalar {module} {metric} "
            values = [float(line[len(prefix):]) for line in rows if line.startswith(prefix)]
            require(values == [value], f"{config} #{number} {prefix}expected {value}, found {values}")

    print(config, number, flush=True)
    return expect, log


def check(mode):
    for number in (0, 1):
        for config, changes in (("DynamicRouterId", 2), ("DynamicRouterIdExhausted", 0)):
            expect, log = run(mode, "thread", config, number)
            node = "ThreadLine.node[0].app[0]"
            expect(node, roleChanges=changes)
            events = re.findall(re.escape(node) + r": (Allocated|Released) Thread router ID=(\d+)", log)
            require(events == ([("Allocated", "3"), ("Released", "3")] if changes else []), events)

    for number in (0, 1):
        for config, reuse in (("DynamicRouterIdRace", False), ("DynamicRouterIdReuse", True)):
            expect, log = run(mode, "thread", config, number)
            expect("ThreadLine.node[0].app[0]", roleChanges=2)
            expect("ThreadLine.node[3].app[0]", roleChanges=int(reuse))
            ownership = re.findall(r"^ThreadLine\.node\[(\d+)\]\.app\[0\]: (Allocated|Released) Thread router ID=(\d+)$",
                                   log, re.MULTILINE)
            expected = [("0", "Allocated", "3"), ("0", "Released", "3")]
            if reuse:
                expected.append(("3", "Allocated", "3"))
            else:
                start = log.index("ThreadLine.node[3].app[0]: Child attached ")
                log.index("ThreadLine.node[3].app[0]: Promotion skipped", start)
            require(ownership == expected, ownership)

        expect, log = run(mode, "matter", "TwoControllers", number)
        expect("ThreadLine.node[0].app[2]", commands=2, duplicates=1, finalOn=0, rejected=0)
        for node in (2, 3):
            expect(f"ThreadLine.node[{node}].app[2]", completed=2, retries=int(node == 3), timeouts=0, rejected=0)
            report = f"ThreadLine.node[{node}].app[2]: Matter report on=0 version=2"
            require(log.splitlines().count(report) == 1, report)
        events = [line.split(": Matter ", 1)[1] for line in log.splitlines()
                  if line.startswith("ThreadLine.node[0].app[2]: Matter ")]
        require(events == ["command=2 on=1 version=1 peer=fd12:3456:789a:1:0:ff:fe00:c00",
                           "command=2 on=0 version=2 peer=fd12:3456:789a:1:0:ff:fe00:800",
                           "duplicate from fd12:3456:789a:1:0:ff:fe00:c00"], events)

    for config, late in (("EnhancedPending", False), ("EnhancedPendingExpiry", True)):
        expect, log = run(mode, "ble", config)
        expect("BleNetwork.scanner[0].host", pendingResponses=1, enhancedTimeouts=int(late),
               enhancedOpened=0 if late else 5, reconfigured=0 if late else 1)
        expect("BleNetwork.advertiser.host", enhancedOpened=5, creditSduReceived=0 if late else 5)
        expiry = "BleNetwork.scanner[0].host: Enhanced L2CAP ERTX expired for identifier 1"
        require(log.splitlines().count(expiry) == int(late), config)

    for config, bits in (("MeshFriendPoll", "0"), ("MeshFriendRepeatedPoll", "011"),
                         ("MeshFriendResponseLoss", "001")):
        expect, log = run(mode, "ble", config)
        expect("BleMeshRadioNetwork.node[2].mesh", friendPolls=len(bits), delivered=1)
        expect("BleMeshRadioNetwork.node[1].mesh", friendResponses=1, friendAcknowledged=int(len(bits) > 1),
               friendQueued=int(len(bits) == 1), friendRetransmissions=int(bits == "001"))
        polls = re.findall(r"^BleMeshRadioNetwork\.node\[1\]\.mesh: Mesh modeled-friend-poll bit=([01]) queued=(\d+)$",
                           log, re.MULTILINE)
        require(polls == [(bit, "1" if bit == "0" else "0") for bit in bits], polls)

    for config, second in (("S1gRawAll", 6), ("S1gRawGroup", 0)):
        expect, _ = run(mode, "access", config)
        for index, count in enumerate((6, second)):
            expect(f"PacketAccess.device[{index}].wlan[0].mac", associations=1,
                   acknowledged=count, rawGroupExclusions=0 if count else 18)

    expect, log = run(mode, "rpl", "RankedRootFailover")
    expect("RplRankedNetwork.node[4].app[0]", **{"packetReceived:count": 35})
    expect("RplRankedNetwork.node[3].app[0]", **{"packetReceived:count": 0})
    choices = [line for line in log.splitlines()
               if line.startswith("RplRankedNetwork.node[1].ipv6.rpl: RPL selecting alternative ")]
    require(len(choices) == 1 and "DODAG=2001:db8:1:0:211:2233:4455:6605 " in choices[0]
            and choices[0].endswith("advertised rank=256"), choices)

    prefix = "RplRankedNetwork.node[1].ipv6.rpl: RPL "
    sequence = [
        "parent <unspec> -> fe80::211:2233:4455:6601 ",
        "alternative DODAG=2001:db8:1:0:211:2233:4455:6604 via=fe80::211:2233:4455:6603 advertised rank=512",
        "alternative DODAG=2001:db8:1:0:211:2233:4455:6605 via=fe80::211:2233:4455:6605 advertised rank=256",
        "selecting alternative ",
        "parent <unspec> -> fe80::211:2233:4455:6605 ",
    ]
    offset = 0
    for event in sequence:
        offset = log.index(prefix + event, offset) + len(prefix + event)

    expect, log = run(mode, "ble", "EnhancedTimeout")
    expect("BleNetwork.scanner[0].host", enhancedTimeouts=1, enhancedOpened=0, transactionFailures=0)
    expect("BleNetwork.advertiser.host", creditSduReceived=0)
    require(log.splitlines().count("BleNetwork.scanner[0].host: Enhanced L2CAP RTX expired for identifier 1") == 1, "Missing setup expiry")

    for config, second in (("ConcurrentProxyUploads", [95, 95, 68]), ("ConcurrentProxyLimit", [163])):
        _, log = run(mode, "coap", config)
        for index, expected in enumerate(([95, 95, 68], second)):
            codes = [int(code) for code in re.findall(
                rf"^CoapNetwork\.client\.at: Dispatching packet to socket, .* --> app\[{index}\]\.socketIn,"
                r" packet = \(Packet\)CoapProxyResponse .*?code = (\d+),", log, re.MULTILINE)]
            require(codes == expected, f"{config} client {index}: {codes}, expected {expected}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], default="release")
    check(parser.parse_args().mode)
