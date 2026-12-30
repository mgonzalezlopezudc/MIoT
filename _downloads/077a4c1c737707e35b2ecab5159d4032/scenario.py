"""Match each simulated camera datagram to its delivery by application sequence."""
import re

CONFIGS = ("Hopping", "Adaptive")
DEADLINE = 0.250
DISPATCH = re.compile(
    r"event=\d+ time=([\d.]+) module=MantaNetwork\.node\[1\]\.at "
    r"Dispatching packet to socket, .*app\[0\]\.socketIn, .*\(16 B\) BytesChunk, bytes = \{([^}]+)\}"
)


def analyze(runs):
    traces = []
    for run, label in zip(runs, ("Shared hopping cell", "Hopping with negotiated cells"), strict=True):
        sent = run.vector("node[0].app[0]", "packetSent")
        received = run.vector("node[1].app[0]", "packetReceived")
        matches = DISPATCH.findall((run.directory / "simulation.log").read_text())
        assert len(sent) == 40 and len(matches) == len(received)
        deliveries = {}
        for (time, octets), (vector_time, _) in zip(matches, received, strict=True):
            payload = bytes(int(value) for value in octets.split(", "))
            sequence = int.from_bytes(payload[4:8], "big")
            assert len(payload) == 16 and int.from_bytes(payload[:4], "big") == 16
            assert float(time) == vector_time and 0 <= sequence < len(sent) and sequence not in deliveries
            deliveries[sequence] = vector_time
        readings = [dict(id=i, sent=time, received=deliveries.get(i))
                    for i, (time, _) in enumerate(sent)]
        assert all(abs(item["sent"] - (1 + item["id"] * .2)) < 1e-9 for item in readings)
        assert all(item["received"] is None or item["received"] >= item["sent"] for item in readings)
        timely = sum(item["received"] is not None and item["received"] - item["sent"] <= DEADLINE
                     for item in readings)
        assert len(deliveries) == len(sent)
        assert timely == (1 if run.config == "Hopping" else 40)
        events = [(item["sent"], f"Camera records reading {item['id'] + 1}") for item in readings]
        events += [(item["received"], f"Display receives reading {item['id'] + 1}")
                   for item in readings if item["received"] is not None]
        traces.append(dict(duration=18, label=label, deadline=DEADLINE, readings=readings,
                           events=sorted(events), metrics=[["On time", f"{timely} / {len(sent)}"],
                           ["Delivered", f"{len(deliveries)} / {len(sent)}"]]))
    assert [r["sent"] for r in traces[0]["readings"]] == [r["sent"] for r in traces[1]["readings"]]
    return traces
