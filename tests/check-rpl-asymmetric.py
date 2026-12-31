# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check RPL recovery across one-way links and a relay changing roots."""

import argparse
from decimal import Decimal
import importlib.util
from pathlib import Path
import re
import tempfile

spec = importlib.util.spec_from_file_location("profiles", Path(__file__).with_name("check-profile-boundaries.py"))
profiles = importlib.util.module_from_spec(spec)
spec.loader.exec_module(profiles)


def check(mode, directory, objective):
    log, expect = profiles.run(
        mode, "rpl", "RankedRootFailover", directory / objective,
        f'--*.node[*].ipv6.rpl.objective="{objective}"',
        "--*.node[4].wlan[0].radio.receiver.sensitivity=-30dBm",
        '--*.node[1].app[0].destAddresses="2001:db8:1:0:211:2233:4455:6604"')
    prefix = rf"(?m)^{profiles.TIME} RplRankedNetwork\."
    router = r"node\[1\]\.ipv6\.rpl: RPL "
    addr = "fe80::211:2233:4455:660"

    def times(pattern):
        return [Decimal(t) for t in re.findall(prefix + pattern, log)]

    crash, = times(r"scenario: processing <crash> command")
    first, second = times(router + r"selecting alternative DODAG=")
    for root, hop, when in ((5, 5, first), (4, 3, second)):
        chosen, = times(router + f"selecting alternative DODAG=2001:db8:1:0:211:2233:4455:660{root} via={addr}{hop} ")
        profiles.require(chosen == when, (root, chosen, when))
    mac = r"node\[1\]\.wlan\[0\]\.mac: RPL attempt peer=" + addr
    misses = times(mac + "5 ack=0 ")
    profiles.require(len(misses) >= 4 and not times(mac + "5 ack=1 "), misses)
    profiles.require(crash < first <= misses[0] and second >= misses[3] + 4, (crash, first, misses, second))

    # Match the radio transmission identity across sender and receiver.
    sent = set(re.findall(
        r"(?m)^[0-9.]+ RplRankedNetwork\.node\[4\]\.wlan\[0\]\.radio: "
        r"Transmission started: .*Signal\)DIO .*Transmission, id = (\d+),", log))
    heard = [Decimal(t) for t, packet in re.findall(
        prefix + r"node\[1\]\.wlan\[0\]\.radio: Reception ended: successfully for .*Signal\)DIO "
        r".*transmissionId = (\d+),", log) if packet in sent and misses[3] < Decimal(t) < second]
    profiles.require(heard, "No advertisement received from the unacknowledging root during the hold")

    installed, = times(router + f"parent <unspec> -> {addr}3 ")
    if objective == "MRHOF":
        profiles.require(not times(router + f"parent <unspec> -> {addr}5 "), "Parent installed without ACK")
        profiles.require(any(second <= t <= installed for t in times(mac + "3 ack=1 ")), installed)
    arrivals = times(r"node\[3\]\.app\[0\]: Received packet: \(inet::Packet\)UdpBasicAppData-\d+ "
                     r".*2001:db8:1:0:211:2233:4455:6602:\d+ --> 2001:db8:1:0:211:2233:4455:6604:61631 ")
    profiles.require(arrivals and second <= installed < arrivals[0], (second, installed, arrivals))
    expect("RplRankedNetwork.node[3].app[0]", **{"packetReceived:count": len(arrivals)})
    expect("RplRankedNetwork.node[4].app[0]", **{"packetReceived:count": 0})
    print(f"{objective}: fourth miss {misses[3]} s, alternate root {second} s, "
          f"first delivery {arrivals[0]} s, {len(arrivals)} packets")


def check_migration(mode, directory, pinned):
    # The child misses the relay's withdrawal. After reconnection the
    # same relay advertises a different root.
    root = "2001:db8:1:0:211:2233:4455:660"
    relay = "fe80::211:2233:4455:6602"
    selected = root + "1" if pinned else ""
    log, expect = profiles.run(
        mode, "rpl", "RootCrash", directory / ("pinned" if pinned else "follow"),
        f'--*.node[2].ipv6.rpl.dodagId="{selected}"',
        "--*.node[2].ipv6.rpl.parentLifetime=16s", "--*.node[2].ipv6.rpl.probeInterval=6s",
        "--*.radioMedium.pathLoss.primary=2", "--*.radioMedium.pathLoss.breakAt=6.9s",
        "--*.radioMedium.pathLoss.restoreAt=11.15s",
        "--*.node[3].mobility.initialX=10m", "--*.node[3].mobility.initialY=10m",
        "--*.node[1].numApps=0", "--*.node[2].numApps=1",
        "--*.node[2].app[0].startTime=13s", "--*.node[2].app[0].stopTime=19s")
    prefix = rf"(?m)^{profiles.TIME} RplCrashNetwork\."
    child = r"node\[2\]\.ipv6\.rpl: RPL "

    def times(pattern):
        return [Decimal(t) for t in re.findall(prefix + pattern, log)]

    crash, = times(r"scenario: processing <crash> command")
    switch, = times(r"node\[1\]\.ipv6\.rpl: RPL selecting alternative DODAG=" + root + "4 ")
    installed = times(child + f"parent <unspec> -> {relay} rank=768 ")
    loss, = times(child + f"parent {relay} -> <unspec> rank=65535 cause=DODAG change$")
    profiles.require(installed[0] < crash == 7 and crash < switch < loss < 13, (installed, crash, switch, loss))
    sent = set(re.findall(
        r"(?m)^[0-9.]+ RplCrashNetwork\.node\[1\]\.wlan\[0\]\.radio: "
        r"Transmission started: .*Signal\)DIO .*Transmission, id = (\d+),", log))
    heard = [Decimal(t) for t, packet in re.findall(
        prefix + r"node\[2\]\.wlan\[0\]\.radio: Reception ended: successfully for .*Signal\)DIO "
        r".*transmissionId = (\d+),", log) if packet in sent and Decimal(t) >= crash]
    profiles.require(heard and heard[0] == loss, (heard, loss))
    arrivals = re.findall(prefix + r"node\[3\]\.app\[0\]: Received packet: \(inet::Packet\)UdpBasicAppData-(\d+) "
                          + rf".*{root}3:\d+ --> {root}4:61631 ", log)
    count = 0 if pinned else 24
    expect("RplCrashNetwork.node[2].app[0]", **{"packetSent:count": 24})
    expect("RplCrashNetwork.node[3].app[0]", **{"packetReceived:count": count})
    profiles.require([int(i) for _, i in arrivals] == list(range(count)), arrivals)
    if pinned:
        profiles.require(len(installed) == 1 and not times(child + "selecting alternative DODAG="), installed)
    else:
        chosen, = times(child + f"selecting alternative DODAG={root}4 via={relay} ")
        profiles.require(len(installed) == 2 and loss < chosen == installed[1] < Decimal(arrivals[0][0]),
                         (installed, chosen, arrivals))
    print(f"RootCrash pinned={pinned}: relay switched {switch} s, child detached {loss} s, {count} deliveries")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["debug", "release"], required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="rpl-asymmetric-") as directory:
        for objective in ("OF0", "MRHOF"):
            check(args.mode, Path(directory), objective)
        for pinned in (False, True):
            check_migration(args.mode, Path(directory), pinned)
