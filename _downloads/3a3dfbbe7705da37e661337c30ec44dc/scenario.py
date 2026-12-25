"""Measure Will deliveries and MQTT reconnections for eight streetlights."""

CONFIGS = ("ShortKeepAlive", "LongKeepAlive")


def analyze(runs):
    results = []
    delays = []
    for run in runs:
        readings = run.vector("subscriber.app[0]", "deliveredBytes")
        wills = {int(size) - 1: time for time, size in readings}
        if len(readings) != 8 or set(wills) != set(range(8)) or not all(1.5 < t < 20 for t in wills.values()):
            raise ValueError(f"{run.config}: expected eight distinct offline Wills, got {readings}")
        devices = []
        events = [[0.0, "Simulation starts"], [1.5, "Eight streetlight uplinks fail"],
                  [20.0, "Streetlight uplinks restored"]]
        for index in range(8):
            transitions = run.vector(f"publisher[{index}].app[0]", "connections")
            starts = [time for time, value in transitions if value == 1 and time < 1.5]
            returns = [time for time, value in transitions if value == 1 and time > 20]
            if len(starts) != 1 or len(returns) != 1:
                raise ValueError(f"{run.config}: light {index + 1} connection transitions {transitions}")
            name = f"Light {index + 1}"
            devices.append({"id": name, "kind": "streetlight", "events": [[starts[0], "connected"],
                            [1.5, "link lost"], [wills[index], "Will delivered"], [20.0, "link restored"],
                            [returns[0], "reconnected"]]})
            events += [[wills[index], f"{name} offline Will reaches control"],
                       [returns[0], f"{name} reconnects"]]
        max_delay = max(wills.values()) - 1.5
        delays.append(max_delay)
        results.append({"label": "2 s keepalive" if run.config == "ShortKeepAlive" else "8 s keepalive",
                        "duration": 28.0, "events": sorted(events, key=lambda event: event[0]),
                        "devices": devices,
                        "metrics": [["Wills received", "8 of 8"],
                                    ["Last detection delay", f"{max_delay:.2f} s"],
                                    ["Clients reconnected", "8 of 8"]]})
    if delays[0] >= delays[1]:
        raise ValueError("Short keepalive did not detect all outages faster")
    return results
