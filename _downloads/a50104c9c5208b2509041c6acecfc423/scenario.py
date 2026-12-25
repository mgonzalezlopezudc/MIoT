"""Compare driver decisions with actual and delivered space states."""

CONFIGS = ("Periodic", "EventDriven")


def analyze(runs):
    event_run = next(run for run in runs if run.config == "EventDriven")
    # The event policy sends on the four scripted physical changes. MQTT handoff
    # times give the common ground truth used to compare both policies.
    actual = []
    for index in range(3):
        sizes = {0: (24, 25), 1: (26, 27), 2: (28, 29)}[index]
        sent = [(time, int(size) == sizes[0]) for time, size in
                event_run.vector(f"publisher[{index}].app[0]", "sentBytes") if int(size) in sizes]
        expected = [True, False, True] if index == 1 else [True, False]
        if [state for _, state in sent] != expected:
            raise ValueError(f"Space {index + 1}: unexpected physical changes {sent}")
        actual.append(sent)
    results = []
    for run in runs:
        for index in range(3):
            size = 24 + 2 * index
            first = [time for time, value in run.vector(f"publisher[{index}].app[0]", "sentBytes")
                     if int(value) == size]
            if not first or abs(first[0] - actual[index][0][0]) > 1e-6:
                raise ValueError(f"{run.config}: initial sensor phase changed for space {index + 1}")
        readings = run.vector("subscriber.app[0]", "deliveredBytes")
        displayed = [[] for _ in range(3)]
        events = [[0.0, "Simulation starts"]]
        for time, value in readings:
            size = int(value)
            if size not in range(2, 8):
                raise ValueError(f"Unexpected parking update size {size}")
            index = (size - 2) // 2
            free = size % 2 == 0
            displayed[index].append((time, free))
            events.append([time, f"Space {index + 1} update reaches drivers"])
        expected_counts = [3, 3, 3] if run.config == "Periodic" else [2, 3, 2]
        if [len(samples) for samples in displayed] != expected_counts:
            raise ValueError(f"{run.config}: unexpected deliveries {readings}")
        devices = []
        for index in range(3):
            changes = [[time, "free" if state else "occupied"] for time, state in actual[index]]
            devices.append({"id": f"Space {index + 1}", "kind": "parking space", "events": changes,
                            "displayed": [[time, "free" if state else "occupied"]
                                          for time, state in displayed[index]]})
            events += [[time, f"Space {index + 1} becomes {'free' if state else 'occupied'}"]
                       for time, state in actual[index][1:]]
        decisions = []
        for time in (4.0, 6.5, 8.0, 10.0):
            real = [i + 1 for i, samples in enumerate(actual) if [v for t, v in samples if t <= time][-1]]
            shown = [i + 1 for i, samples in enumerate(displayed) if [v for t, v in samples if t <= time][-1]]
            selected = shown[0] if shown else None
            success = selected in real if selected is not None else None
            decisions.append({"time": time, "actual_free": real, "displayed_free": shown,
                              "selected": selected, "success": success})
            outcome = "no advertised space" if selected is None else f"space {selected} {'available' if success else 'occupied'}"
            events.append([time, f"Driver checks. {outcome}"])
        misses = sum(decision["success"] is False for decision in decisions)
        if misses != (3 if run.config == "Periodic" else 0):
            raise ValueError(f"{run.config}: unexpected driver outcomes {decisions}")
        results.append({"label": "Periodic updates" if run.config == "Periodic" else "Event updates",
                        "duration": 16.0, "events": sorted(events, key=lambda event: event[0]),
                        "devices": devices, "decisions": decisions,
                        "metrics": [["Wrong space choices", f"{misses} of 4 checks"],
                                    ["Updates received", str(len(readings))],
                                    ["Spaces", "3"]]})
    return results
