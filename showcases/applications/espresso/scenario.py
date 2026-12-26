"""Follow a scale reading through delivery, stop command and valve closure."""
from math import isclose

CONFIGS = ("OneHertz", "TenHertz")


def analyze(runs):
    traces = []
    for run, hz in zip(runs, (1, 10), strict=True):
        samples = [(t, n) for t, n in run.vector("scale.host", "weighed") if t < 28]
        display = run.vector("machine.host", "displayed")
        (command, at_command), = run.vector("cup", "stopCommand")
        closed = run.scalar("cup", "valveClosed")
        final = run.scalar("cup", "finalGrams")
        assert run.scalar("machine.host", "connections") == 1
        assert run.scalar("machine.host", "samples") == len(display) == 27 * hz
        assert command == next(t for t, n in display if n >= 360)
        assert isclose(closed - command, 0.120)
        assert isclose(at_command, 1.84 * (command - 5.5))
        assert isclose(final, 1.84 * (closed - 5.5))
        events = [(5, "First drops reach the tared cup"),
                  (command, "First reading at or above 36 g → stop"),
                  (closed, f"Valve closes at {final:.2f} g")]
        for i, ((t, tenths), (at, received)) in enumerate(zip(samples, display, strict=True)):
            assert t == 1 + i / hz and t < at < t + 0.03
            seconds = max(0, min(t, closed) - 5)
            grams = 1.84 * (seconds ** 2 / 2 if seconds < 1 else seconds - 0.5)
            assert tenths == received == int(grams * 10 + 0.5)
            if i % hz == 0 or 24.9 <= t <= closed:
                events.append((at, f"Machine reads {received / 10:.1f} g"))
        traces.append(dict(duration=28, label=f"{hz} Hz scale", samples=samples, display=display,
                           command=command, closed=closed, final=final, events=sorted(events),
                           metrics=[["Final mass", f"{final:.2f} g"], ["Over target", f"+{final - 36:.2f} g"]]))
    return traces
