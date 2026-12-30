"""Build the alpine replay from UDP and collection-monitor observations."""
import re

CONFIGS = ("Fixed", "Adaptive")
FAULT = 9.0
GUST = 10.0
DURATION = 18.0

DELIVERY = re.compile(
    r"time=([0-9.]+).*Delivered reading=(\d+) generated=([0-9.]+) "
    r"relayA=([01]) relayB=([01]) delay=([0-9.]+)"
)
RELAY_RECEPTION = re.compile(
    r"time=([0-9.]+) module=AlpineNetwork\.node\[([12])\]\.wlan\[0\]\.radio: "
    r"Reception ended: successfully for .*?UdpBasicAppData-(\d+)\b"
)
SWITCH = re.compile(
    r"time=([0-9.]+) module=AlpineNetwork\.node\[3\]\.ipv6\.rpl: "
    r"RPL parent fe80::211:2233:4455:6602 -> fe80::211:2233:4455:6603 "
)


def analyze(runs):
    results = []
    for run in runs:
        log = (run.directory / "simulation.log").read_text()
        if "Simulation time limit reached -- at t=18s" not in log:
            raise ValueError(f"{run.config}: run did not reach the time limit")
        if run.parameters["radioMedium.pathLoss", "breakAt"] != "9s" or run.parameters["monitor", "deadline"] != "0.5s":
            raise ValueError(f"{run.config}: unexpected fault time or deadline")
        sent = run.vector("node[3].app[0]", "packetSent")
        if len(sent) != 24 or any(abs(t - (4 + i * .5)) > 1e-9 or b != 24
                                  for i, (t, b) in enumerate(sent)):
            raise ValueError(f"{run.config}: unexpected offered readings: {sent}")
        arrivals = {}
        for match in DELIVERY.finditer(log):
            at, seq, generated, a, b, delay = match.groups()
            seq, at, generated = int(seq), float(at), float(generated)
            if seq in arrivals or seq >= len(sent) or abs(generated - sent[seq][0]) > 1e-9:
                raise ValueError(f"{run.config}: inconsistent delivery {match.group()}")
            if (int(a), int(b)) not in ((1, 0), (0, 1)) or abs(at - generated - float(delay)) > 1e-9:
                raise ValueError(f"{run.config}: ambiguous relay or delivery time")
            arrivals[seq] = (at, "A" if a == "1" else "B")
        # Sequence 10 coincides with the break. Only the adaptive route can
        # deliver the remaining thirteen after switching to B.
        adaptive = run.config == "Adaptive"
        expected = {seq: "A" for seq in range(10)}
        if adaptive:
            expected.update({seq: "B" for seq in range(11, 24)})
        if {seq: relay for seq, (_, relay) in arrivals.items()} != expected:
            raise ValueError(f"{run.config}: unexpected paths or missing readings {arrivals}")
        for relay in ("A", "B"):
            count = sum(v == relay for v in expected.values())
            if run.scalar("monitor", f"through relay {relay}") != count:
                raise ValueError(f"{run.config}: relay {relay} counter and delivery log disagree")
        if run.scalar("monitor", "duplicate deliveries") != 0 or run.scalar("monitor", "readings pending at stop") != 0:
            raise ValueError(f"{run.config}: unexpected duplicates or pending readings")
        if len(sent) - len(arrivals) != run.scalar("monitor", "readings lost"):
            raise ValueError(f"{run.config}: missing deliveries and loss count disagree")
        relay_receipts = {}
        for match in RELAY_RECEPTION.finditer(log):
            at, node, seq = match.groups()
            key = (int(seq), "A" if node == "1" else "B")
            relay_receipts.setdefault(key, []).append(float(at))
        switches = [float(m.group(1)) for m in SWITCH.finditer(log)]
        if len(switches) != int(adaptive) or (adaptive and not FAULT <= switches[0] < sent[11][0]):
            raise ValueError(f"{run.config}: unexpected parent switches {switches}")
        switch = switches[0] if switches else None
        samples = []
        events = [[0.0, "Simulation starts"], [FAULT, "Sensor–relay A link fails"],
                  [GUST, "Illustrated gust begins"]]
        if switch is not None:
            events.append([switch, "Sensor changes parent to relay B"])
        for seq, (time, _) in enumerate(sent):
            received, relay = arrivals.get(seq, (None, None))
            relay_received = None
            if received is not None:
                candidates = [t for t in relay_receipts.get((seq, relay), [])
                              if time < t < received]
                if len(candidates) != 1:
                    raise ValueError(f"{run.config}: ambiguous relay reception for {seq}: {candidates}")
                relay_received = candidates[0]
            # The physical wind is a replay annotation, not a UDP payload.
            wind = 24 if time >= GUST else 8
            samples.append({"seq": seq, "sent": time, "received": received,
                            "relay": relay, "relay_received": relay_received, "wind": wind})
            events.append([time, f"Reading {seq} sent"])
            if received is not None:
                events.append([relay_received, f"Reading {seq} reaches relay {relay}"])
                events.append([received, f"Reading {seq} received via relay {relay}"])
        through_b = int(run.scalar("monitor", "through relay B"))
        recovered = [at - FAULT for seq, (at, _) in arrivals.items() if sent[seq][0] >= FAULT]
        delay = f"{min(recovered):.3f} s" if recovered else "Not observed"
        results.append({"label": "RPL adaptive route" if switch is not None else "Fixed route",
                        "duration": DURATION, "fault": FAULT, "gust": GUST,
                        "switch_time": switch, "samples": samples,
                        "events": sorted(events, key=lambda event: event[0]),
                        "metrics": [["Readings received", f"{len(arrivals)} of {len(sent)}"],
                                    ["Via relay B", str(through_b)],
                                    ["First delivery after fault", delay]]})
    return results
