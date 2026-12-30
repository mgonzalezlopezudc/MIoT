"""Follow each numbered cue from publication to expiry or display."""
import math
import re

CONFIGS = ("History", "FreshOnly")
NAMES = ("Azure opening", "Coral fan", "Golden crown", "Violet comet",
         "Emerald fountain", "Rose finale", "Cyan encore", "Amber ripple", "Pearl closing")
OFFLINE = 2
RESTART = 8


def analyze(runs):
    traces = []
    for run in runs:
        sessions = run.vector("subscriber.app[0]", "sessionPresent")
        assert [present for _, present in sessions] == [0, 1]
        resumed = sessions[1][0]
        log = (run.directory / "simulation.log").read_text()

        def times(message):
            pattern = r"time=([\d.]+) module=\S+ MQTT " + re.escape(message)
            return [float(t) for t in re.findall(pattern, log)]

        sent = times("transmit type=3 ")
        ingress = times("ingress publisher=choreographer topic=harbour/lights/cue ")
        expired = times("expired client=harbourlights ")
        forwarded = times("send client=harbourlights type=3 ")
        payloads = run.payloads("subscriber.app[0]")
        received = {int.from_bytes(data, "big"): time for time, data in payloads}
        expected = [1, 6, 7, 8, 9] if run.config == "FreshOnly" else list(range(1, 10))
        assert [data for _, data in payloads] == [bytes([i]) for i in expected]
        assert len(received) == len(forwarded) == run.scalar("subscriber.app[0]", "deliveredMessages:count")
        assert len(sent) == len(ingress) == len(NAMES) == len(received) + len(expired)

        # One publisher, one ordered subscription. Match each missing cue to a
        # broker expiry exactly one second after that cue entered the broker.
        dropped = dict(zip((i for i in range(1, 10) if i not in received), expired, strict=True))
        releases = dict(zip(received, forwarded, strict=True))
        events = [(OFFLINE, "Display goes offline"), (RESTART, "Display restarts"),
                  (resumed, "Display resumes its saved session")]
        cues = []
        displayed = {}
        for i, (name, start, entered) in enumerate(zip(NAMES, sent, ingress, strict=True), 1):
            assert start < entered
            events.append((start, f"Cue {i} sent · {name}"))
            if i in dropped:
                assert math.isclose(dropped[i] - entered, 1) and OFFLINE < start < dropped[i] < RESTART
                events.append((dropped[i], f"Cue {i} expires in the broker queue"))
            else:
                assert entered <= releases[i] < received[i]
                displayed.setdefault(received[i], []).append(i)
            cues.append(dict(id=i, sent=start, received=received.get(i), expired=dropped.get(i)))

        # A player step covers every delivery at that instant.
        for time, ids in displayed.items():
            caption = (f"Cue {ids[0]} displayed · {NAMES[ids[0]-1]}" if len(ids) == 1
                       else "Cues " + ", ".join(map(str, ids)) + " displayed together")
            events.append((time, caption))
        queued = [i for i in received if OFFLINE < sent[i-1] < RESTART]
        assert queued == ([6] if run.config == "FreshOnly" else [2, 3, 4, 5, 6])
        assert all(received[i] == received[6] for i in queued)
        release, = {releases[i] for i in queued}
        assert RESTART < release < resumed < received[6] < sent[6]
        if run.config == "FreshOnly":
            assert release < ingress[5] + 1 < received[6]
        events.append((release, "Broker forwards " + ("cue 6" if len(queued) == 1 else "cues 2–6")))
        traces.append(dict(duration=15, label="1 s message expiry" if run.config == "FreshOnly" else "No message expiry",
                           offline=OFFLINE, restart=RESTART, resumed=resumed, release=release, cues=cues,
                           events=sorted(events), metrics=[
                               ["Cues delivered", f"{len(received)} / {len(cues)}"],
                               ["Queued cues on return", str(len(queued))],
                               ["Expired before return", str(len(expired))]]))
    assert [c["sent"] for c in traces[0]["cues"]] == [c["sent"] for c in traces[1]["cues"]]
    return traces
