"""Read MQTT handoffs and deliveries for the container's three readings."""

CONFIGS = ("Latest", "Persistent")


def analyze(runs):
    results = []
    for run in runs:
        sent = [(time, {35: 4.0, 41: 12.0, 36: 4.1}[int(size)])
                for time, size in run.vector("publisher.app[0]", "sentBytes")
                if int(size) in (35, 41, 36)]
        readings = run.vector("subscriber.app[0]", "deliveredBytes")
        sizes = [int(value) for _, value in readings]
        expected = [3, 4] if run.config == "Latest" else [3, 9, 4]
        if [value for _, value in sent] != [4.0, 12.0, 4.1] or sizes != expected:
            raise ValueError(f"{run.config}: unexpected publications {sent} or deliveries {readings}")
        transitions = run.vector("subscriber.app[0]", "connections")
        if [value for _, value in transitions] != [1, 0, 1]:
            raise ValueError(f"{run.config}: unexpected connection transitions {transitions}")
        connected, down, up = (time for time, _ in transitions)
        if not (connected < sent[0][0] <= readings[0][0] < down < sent[1][0] < sent[2][0] < up
                and all(time >= up for time, _ in readings[1:])):
            raise ValueError(f"{run.config}: readings do not span the observed outage")
        received = [(time, {3: 4.0, 9: 12.0, 4: 4.1}[int(size)]) for time, size in readings]
        events = [[0.0, "Simulation starts"], [2.0, "Monitor goes offline"], [7.0, "Monitor returns"]]
        events += [[time, f"Container publishes {value:.1f} °C"] for time, value in sent]
        events += [[time, f"Monitor receives {value:.1f} °C"] for time, value in received]
        results.append({"label": "Retained latest" if run.config == "Latest" else "Persistent session",
                        "duration": 12.0, "events": sorted(events, key=lambda event: event[0]),
                        "temperatures": sorted([{"time": time, "value": value, "source": source}
                                                for source, samples in (("published", sent), ("received", received))
                                                for time, value in samples], key=lambda sample: sample["time"]),
                        "metrics": [["Readings received", str(len(readings))],
                                    ["Spike recovered", "Yes" if 9 in sizes else "No"],
                                    ["Offline interval", "2–7 s"]]})
    return results
