"""Match each alarm transmission to the receiving application in the event log."""
import re

CONFIGS = ("Simultaneous", "Staggered")


def alarm_deliveries(run):
    gateway = re.compile(r'^MC id (\d+) .* n gateway(?: |$)')
    sink = re.compile(r'^MC id (\d+) c inet::UdpSink .* pid (\d+) n app\[0\]$')
    send = re.compile(r'^ES .* n alarm-(\d+)-0(?:-\S+)? .* am (\d+) .* at (\S+)')
    gateway_id = sink_id = None
    deliveries = {}
    with run.elog.open() as stream:
        for line in stream:
            if match := gateway.match(line):
                gateway_id = match[1]
            elif (match := sink.match(line)) and match[2] == gateway_id:
                sink_id = match[1]
            elif (match := send.match(line)) and match[2] == sink_id:
                sensor = int(match[1])
                assert sensor not in deliveries, (run.config, sensor)
                deliveries[sensor] = float(match[3])

    assert sink_id is not None, f"{run.config}: gateway sink missing from event log"
    return deliveries


def analyze(runs):
    traces = []
    counts = []
    for run in runs:
        deliveries = alarm_deliveries(run)
        assert set(deliveries) <= set(range(12)), (run.config, deliveries)
        if run.config == "Staggered":
            assert set(deliveries) == set(range(12)), deliveries
        arrivals = [time for time, _ in run.vector("gateway.app[0]", "packetReceived")]
        assert sorted(deliveries.values()) == arrivals
        assert len(deliveries) == run.scalar("gateway.app[0]", "packetReceived:count")
        sensors = []
        events = []
        for index in range(12):
            row, column = divmod(index, 4)
            (sent, _), = run.vector(f"sensor[{index}].app[0]", "packetSent")
            detected = 2.0 + 2.0 * row
            reported = deliveries.get(index)
            assert sent >= detected and (reported is None or reported >= sent)
            sensors.append({"x": 0.20 + 0.20 * column, "y": 0.28 + 0.17 * row,
                            "detected": detected, "sent": sent, "reported": reported})
            events.append((sent, f"Sensor {index + 1} sends an alarm"))
            if reported is not None:
                events.append((reported, f"Gateway receives alarm {index + 1}"))

        counts.append(len(deliveries))
        traces.append({
            "label": "Same-tick alarms" if run.config == "Simultaneous" else "Staggered alarms",
            "duration": 10.0,
            "metrics": [["Alarms mapped", f"{len(deliveries)}/12"],
                        ["Missing from map", str(12 - len(deliveries))]],
            "events": sorted(events),
            "sensors": sensors,
            "front": [[0.0, 0.11], [10.0, 0.96]],
            "gateway": {"x": 0.50, "y": 0.79},
        })

    assert 0 < counts[0] < counts[1] == 12, counts
    return traces
