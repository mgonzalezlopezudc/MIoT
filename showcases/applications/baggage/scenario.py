"""Match the reader's identifications to the moving bag trajectories."""
from math import isclose

CONFIGS = ("SlowTags", "FastTags")


def analyze(runs):
    traces = []
    for run, interval, expected in zip(runs, ("2 s", "250 ms"), (5, 6), strict=True):
        reads = run.vector("reader.host", "identified")
        assert len(reads) == run.scalar("reader.host", "names") == expected
        assert [n for _, n in reads] == list(range(expected, 0, -1))
        assert run.scalar("reader.host", "firstAddress") < run.scalar("reader.host", "firstName") == reads[0][0]
        events = [(t, f"Scan response identifies BAG-{int(n)}") for t, n in reads]
        bags = []
        packets = 0
        for i in range(6):
            positions = run.vector(f"tag[{i}].mobility", "positionX")
            start = 2 + i * 4
            assert positions[0] == (0, start) and positions[-1][0] == 11
            assert all(isclose(x, start + t * 2.5) for t, x in positions)
            crossing = (26 - start) / 2.5
            read = next((t for t, n in reads if n == i + 1), None)
            if read is not None:
                assert abs(read - crossing) < 0.7
            bags.append(dict(id=i + 1, start=start, crossing=crossing, read=read))
            events.append((crossing, f"BAG-{i + 1} passes the reader"))
            packets += run.scalar(f"tag[{i}].controller", "advertisements")
        traces.append(dict(duration=11, label=f"Advertise every {interval}", bags=bags,
                           reads=reads, packets=packets, events=sorted(events),
                           metrics=[["Identified", f"{len(reads)} / 6"], ["Ad packets", str(int(packets))]]))
    assert traces[1]["packets"] > traces[0]["packets"] > 0
    return traces
