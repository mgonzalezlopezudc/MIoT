"""Tie each flight contact to MQTT-SN traffic and onboard subscriber deliveries."""
from math import sqrt

CONFIGS = ("Discovery", "Connectionless")
DURATION = 18.0
SPEED_MPS = 20.0
RADIO_RANGE_METRES = 12.0
SAMPLES_PER_SENSOR = 4


def map_x(metres):
    return 0.07 + 0.86 * metres / (DURATION * SPEED_MPS)


def analyze(runs):
    traces = []
    counts = []
    for run in runs:
        positions = run.vector("drone.mobility", "positionX")
        assert positions[0][0] == 0.0 and positions[-1][0] == DURATION
        flight = []
        for (time, x), (y_time, y) in zip(positions, run.vector("drone.mobility", "positionY"), strict=True):
            assert y_time == time and abs(x - SPEED_MPS * time) < 1e-6 and y == 20.0
            flight.append((time, map_x(x), 0.52))
        sensors = []
        contacts = []
        events = []
        for index in range(5):
            x = 60.0 * (index + 1)
            offset_y = (-1) ** index * (4 + index)
            center = x / SPEED_MPS
            half_contact = sqrt(RADIO_RANGE_METRES ** 2 - offset_y ** 2) / SPEED_MPS
            start, end = center - half_contact, center + half_contact
            contacts.append([index, start, end])
            app = f"sensor[{index}].app[0]"
            subscriber = f"drone.app[{index + 2}]"
            received = [time for time, _ in run.vector(subscriber, "deliveredMessages")]
            assert len(received) == run.scalar(subscriber, "deliveredMessages:count")
            assert len(received) <= SAMPLES_PER_SENSOR
            assert all(start <= time <= end for time in received)
            samples = run.payloads(subscriber)
            assert [time for time, _ in samples] == received
            expected = [bytes([i, i]) for i in range(1, SAMPLES_PER_SENSOR + 1)]
            values = [value for _, value in samples]
            assert values == sorted(set(values)) and set(values) <= set(expected)
            if run.config == "Connectionless":
                assert values == expected, (subscriber, values)
            upstream = run.vector(app, "transmitted")
            downstream = run.vector(app, "received")
            sensors.append({"x": map_x(x), "y": 0.52 + offset_y * 0.019, "received": received,
                            "uplink": [time for time, _ in upstream],
                            "downlink": [time for time, _ in downstream]})
            name = f"Sensor {index + 1}"
            events.extend((time, f"{name} sends MQTT-SN · {int(size)} B")
                          for time, size in upstream)
            events.extend((time, f"{name} receives MQTT-SN · {int(size)} B")
                          for time, size in downstream)
            events.extend((time, f"Drone stores sample from {name.lower()}") for time in received)
            if run.config == "Discovery":
                events.extend((time, f"{name} opens MQTT-SN session")
                              for time, state in run.vector(app, "sessionState") if state == 2)

        count = sum(len(sensor["received"]) for sensor in sensors)
        full = sum(len(sensor["received"]) == SAMPLES_PER_SENSOR for sensor in sensors)
        counts.append(count)
        traces.append({
            "label": "Discover and connect" if run.config == "Discovery" else "Connectionless QoS −1",
            "duration": DURATION,
            "metrics": [["Samples collected", f"{count}/20"], ["Complete sensors", f"{full}/5"]],
            "events": sorted(events, key=lambda event: event[0]),
            "sensors": sensors,
            "flight": [flight[0], flight[-1]],
            "contacts": contacts,
            "radio_range": [map_x(RADIO_RANGE_METRES) - map_x(0.0), RADIO_RANGE_METRES * 0.019],
        })

    assert 0 < counts[0] < counts[1] == 20, counts
    return traces
