"""Locate a flood warning in the dashboard's ordered per-gauge telemetry."""
from pathlib import Path
from xml.etree import ElementTree

CONFIGS = ("Periodic", "Adaptive")
THRESHOLD_METRES = 3.0
DURATION = 30.0


def stage_metres(elapsed, station):
    return min(5.0, max(1.0, 1 + (elapsed - 3.0 - 4.0 * station) / 2.0))


def station_geometry(origin, index):
    rise = origin + 3.0 + 4.0 * index
    return {"x": (0.15, 0.38, 0.61, 0.84)[index],
            "y": (0.60, 0.34, 0.48, 0.68)[index],
            "arrival": rise + 4.0,
            "stage": [[0.0, 1.0], [rise, 1.0], [rise + 8.0, 5.0], [DURATION, 5.0]]}


def analyze(runs):
    workloads = ElementTree.parse(Path(__file__).with_name("sampling.xml"))
    traces = []
    outcomes = []
    for run in runs:
        adaptive = run.config == "Adaptive"
        gauges = []
        events = []
        warnings = []
        origins = []
        for index, workload in enumerate(workloads.findall(f"./{run.config.lower()}/mqtt")):
            # One MQTT CONNECT precedes the PUBLISH records on each clean connection.
            _, *sent = run.vector(f"gauge[{index}].app[0]", "transmitted")
            dashboard = f"dashboard.app[{index}]"
            delivered = run.vector(dashboard, "deliveredMessages")
            assert len(delivered) == run.scalar(dashboard, "deliveredMessages:count")

            payloads = run.payloads(dashboard)
            origin = sent[0][0]
            origins.append(origin)
            samples = []
            next_offset = 0.0
            for publish, (tx, _), (rx, size), (arrival, payload) in zip(workload, sent, delivered, payloads, strict=True):
                offset = float(publish.attrib["at"].removesuffix("s"))
                if arrival != rx or payload != bytes.fromhex(publish.attrib["payload"]):
                    raise ValueError(f"{run.config}: mismatched reading at {dashboard} at {rx} s")
                stage = float(payload)
                assert abs(tx - origin - offset) < 1e-6 and tx < rx and len(payload) == size
                assert offset == next_offset and stage == stage_metres(offset, index)
                next_offset += 1.0 if adaptive and 2.0 <= stage < 5.0 else 6.0
                samples.append((tx, rx, stage))
                events.append((rx, f"Gauge {index + 1} → dashboard: {stage:.1f} m"))
                if stage >= THRESHOLD_METRES:
                    warnings.append(rx)
            assert origin + next_offset > DURATION, (run.config, index, next_offset)
            gauges.append(station_geometry(origin, index) | {"samples": samples})

        assert max(origins) - min(origins) < 0.001
        town = station_geometry(origins[0], 3)
        warning = min(warnings)
        lead = town["arrival"] - warning
        count = sum(len(gauge["samples"]) for gauge in gauges)
        assert lead > 0
        events.append((warning, "Dashboard issues flood warning"))
        events.append((town["arrival"], "Flood threshold reaches town"))
        outcomes.append((lead, count))
        traces.append({
            "label": "Adaptive sampling" if adaptive else "Six-second sampling",
            "duration": DURATION,
            "metrics": [["Town warning lead", f"{lead:.1f} s"], ["Reports delivered", str(count)]],
            "events": sorted(events),
            "gauges": gauges,
            "town": town,
            "warning": warning,
            "threshold": THRESHOLD_METRES,
        })

    assert outcomes[1][0] > outcomes[0][0] and outcomes[1][1] > outcomes[0][1], outcomes
    return traces
