"""Extract the Queue Mode comparison from two run-0 simulations."""

CONFIGS = ("Expired", "Timely")
METEOR_START = 320.0  # Illustrative window, independent of the protocol model.
METEOR_END = 340.0


def analyze(runs):
    traces = []
    for run in runs:
        timely = run.config == "Timely"
        server = "server.app[0]"
        client = "client.app[0]"
        received = run.vector(server, "packetReceived")
        sent = run.vector(client, "packetSent")
        client_received = run.vector(client, "packetReceived")
        wait = run.vector(server, "queueWait")
        latency = run.vector(server, "requestLatency")
        # Register and Update, then either a Write response or a new Register.
        sizes = [107, 18, 12] if timely else [107, 18, 107]
        if any([v for _, v in packets] != sizes for packets in (received, sent)):
            raise ValueError(f"{run.config}: unexpected upstream packets {sent}, {received}")
        if run.parameters[client, "lifetime"] != "300s" or run.parameters[client, "queueMode"] != "true":
            raise ValueError(f"{run.config}: unexpected registration settings")
        expected = (0, 0, 1, 0) if timely else (1, 1, 0, 0)
        names = ("registrationsExpired", "commandsDiscarded", "commandsSucceeded", "commandsFailed")
        counts = tuple(run.scalar(server, name) for name in names)
        if counts != expected or len(wait) != int(timely) or len(latency) != int(timely):
            raise ValueError(f"{run.config}: unexpected command results {counts}, {wait}, {latency}")
        registration = received[0][0]
        queued = registration + 120.0
        expiry = registration + 300.0  # Original registration; Update can extend it.
        wake = sent[1][0]
        if abs(wake - client_received[0][0] - (290 if timely else 310)) > 1e-8:
            raise ValueError(f"{run.config}: unexpected wake time {wake}")
        action = client_received[2][0] if timely else None
        result = latency[0][0] if timely else None
        if timely and (abs(wait[0][0] - queued - wait[0][1]) > 1e-8 or
                       not queued < wake < received[1][0] <= wait[0][0] < action <= sent[2][0] < result < expiry < METEOR_START):
            raise ValueError(f"{run.config}: unexpected Write timing")
        if not timely and not queued < expiry < wake < received[1][0] < sent[2][0] < received[2][0] < METEOR_START:
            raise ValueError(f"{run.config}: unexpected expiry timing")
        events = [[0.0, "Simulation starts"],
                  [registration, "Registration accepted"],
                  [queued, "Open request queued"],
                  [wake, "Client wakes and sends Update"],
                  [expiry, "Original registration deadline" if timely else "Registration expires and drops queued Write"],
                  [METEOR_START, "Meteor shower begins (illustration)"],
                  [METEOR_END, "Meteor shower ends (illustration)"]]
        if timely:
            events += [[wait[0][0], "Server sends Write"], [action, "Write reaches client"],
                       [result, "Server receives successful response"]]
        else:
            events.append([received[2][0], "Client registers again"])
        traces.append({
            "label": "Wake before expiry" if timely else "Wake after expiry",
            "duration": 350.0,
            "events": sorted(events, key=lambda e: e[0]),
            "registration": registration, "queued": queued, "expiry": expiry,
            "wake": wake, "action": action, "result": result,
            "meteor_start": METEOR_START, "meteor_end": METEOR_END,
            "outcome": "opened" if timely else "expired",
            "metrics": [["Wake vs original expiry", f"{abs(wake - expiry):.1f} s {'before' if timely else 'after'}"],
                        ["Write result", "Succeeded" if timely else "Discarded"],
                        ["Successful Writes", str(int(counts[2]))]],
        })
    if len(traces) != 2 or abs(traces[0]["registration"] - traces[1]["registration"]) > 1e-9:
        raise ValueError("Runs do not share the same initial registration time")
    return traces
