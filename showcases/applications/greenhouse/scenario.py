"""Apply the vent controller to temperatures received by the simulated client."""
from configparser import ConfigParser
from pathlib import Path
from xml.etree import ElementTree

CONFIGS = ("Poll", "Observe")
CLOSE_CELSIUS = 25
OPEN_CELSIUS = 28


def vent_transitions(readings):
    transitions = [(0.0, 0)]
    for time, temperature in readings:
        open_ = transitions[-1][1]
        if temperature >= OPEN_CELSIUS and not open_:
            transitions.append((time, 1))
        elif temperature <= CLOSE_CELSIUS and open_:
            transitions.append((time, 0))
    return transitions


def analyze(runs):
    config = ConfigParser(interpolation=None)
    config.read(Path(__file__).with_name("omnetpp.ini"))
    settings = config["General"]
    resource = ElementTree.fromstring(settings["*.server.app[0].resources"][5:-2])
    initial = float(resource.find("resource").text)
    updates = int(settings["*.updater.numApps"])
    traces = []
    counts = []
    for run in runs:
        temperatures = [(0.0, initial)]
        handled = [time for time, _ in run.vector("server.app[0]", "requestHandled")]
        for index in range(updates):
            app = f"updater.app[{index}]"
            temperature = float(settings[f"*.{app}.requestBody"].strip('"'))
            (sent, _), = run.vector(app, "packetSent")
            (completed, _), = run.vector(app, "requestLatency")
            applied, = [time for time in handled if sent < time < completed]
            temperatures.append((sent, temperature))
            assert sent < applied < completed

        client = "client.app[0]"
        observe = run.config == "Observe"
        signal = "notificationReceived" if observe else "requestLatency"
        readings = [(time, float(data.decode("ascii"))) for time, data in run.payloads(client)]
        assert [time for time, _ in readings] == [time for time, _ in run.vector(client, signal)]
        assert all(value in {temperature for _, temperature in temperatures} for _, value in readings)
        if observe:
            assert [value for _, value in readings] == [value for _, value in temperatures]
        assert len(readings) == run.scalar(client, "packetReceived:count")
        vent = vent_transitions(readings)
        ideal_vent = vent_transitions(temperatures)
        hot_periods = zip(ideal_vent[1::2], ideal_vent[2::2], strict=True)
        missed = sum(not any(start <= time < end and temperature >= OPEN_CELSIUS
                             for time, temperature in readings)
                     for (start, _), (end, _) in hot_periods)
        outgoing = run.vector(client, "packetSent")
        assert len(outgoing) == run.scalar(client, "packetSent:count")
        packets = len(outgoing) + len(readings)
        counts.append((packets, missed))
        reading_label = "Observe reading" if observe else "GET response"
        events = [(time, f"Probe PUT → {temperature:g} °C")
                  for time, temperature in temperatures[1:]]
        events.extend((time, f"Controller sends CoAP · {int(size)} B") for time, size in outgoing)
        events.extend((time, f"{reading_label} → {temperature:g} °C") for time, temperature in readings)
        events.extend((time, "Controller opens vent" if state else "Controller closes vent")
                      for time, state in vent[1:])

        traces.append({
            "label": "CoAP Observe" if observe else "Periodic CoAP GET",
            "duration": 43.0,
            "metrics": [["Controller messages", str(packets)], ["Unseen hot periods", str(missed)]],
            "events": sorted(events, key=lambda event: event[0]),
            "outgoing": [time for time, _ in outgoing],
            "temperature": temperatures,
            "readings": readings,
            "vent": vent,
            "ideal_vent": ideal_vent,
            "thresholds": [CLOSE_CELSIUS, OPEN_CELSIUS],
        })

    assert counts[0][0] > counts[1][0] and counts[0][1] == 1 and counts[1][1] == 0, counts
    return traces
