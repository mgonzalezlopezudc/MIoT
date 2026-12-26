"""Reconstruct the bike computer reading from physical crank events."""
from math import isclose

CONFIGS = ("EveryThreeSeconds", "EverySecond")


def analyze(runs):
    traces = []
    turns = [0.75 * n for n in range(1, 8)] + [5.25 + 0.5 * n for n in range(1, 5)]
    turns += [7.25 + n * 0.75 for n in range(1, 11)]
    for run, period in zip(runs, (3, 1), strict=True):
        assert run.vector("crank.host", "crank") == list(zip(turns, range(1, 22), strict=True))
        # A reading taken exactly at the time limit cannot arrive in this run.
        sent = [(t, n) for t, n in run.vector("crank.host", "sentCount") if t < 15]
        counts = run.vector("computer.host", "receivedCount")
        ticks = run.vector("computer.host", "crankTicks")
        rpm = run.vector("computer.host", "rpm")
        assert run.scalar("computer.host", "connections") == 1
        assert run.scalar("computer.host", "samples") == len(counts)
        assert [t for t, _ in sent] == list(range(1, 15, period))
        events = [(5.25, "Sprint begins at 120 rpm"), (7.25, "Back to 80 rpm")]
        for (t, n), (at, count), (stamp, tick) in zip(sent, counts, ticks, strict=True):
            # The report timer precedes a coincident crank event in these runs.
            assert n == count == sum(turn < t for turn in turns)
            assert t < at == stamp < t + 0.03
            assert tick == round((58 + turns[int(n) - 1]) * 1024) % 65536
        assert any(b < a for (_, a), (_, b) in zip(ticks, ticks[1:]))
        events.append((counts[0][0], "First count sets the computer’s baseline"))
        for (_, a), (at, b), (shown, value) in zip(counts[:-1], counts[1:], rpm, strict=True):
            elapsed = turns[int(b) - 1] - turns[int(a) - 1]
            assert at == shown and isclose(value, 60 * (b - a) / elapsed)
            events.append((at, f"{int(b - a)} turns in {elapsed:g} s → {value:.0f} rpm"))
        traces.append(dict(duration=15, label=f"Report every {period} s", turns=turns,
                           sent=sent, counts=counts, ticks=ticks, rpm=rpm, events=sorted(events),
                           metrics=[["Peak display", f"{max(v for _, v in rpm):.0f} rpm"],
                                    ["Notifications", str(len(counts))]]))
    return traces
