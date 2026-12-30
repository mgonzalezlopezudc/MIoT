"""Extract the single stored-photo exchange from each simulated run."""

RECOVERY = 3.5  # Link setting in outage.xml
CONFIGS = ("NonConfirmable", "Confirmable")


def analyze(runs):
    traces = []
    for run in runs:
        client, server = "client.app[0]", "server.app[0]"
        attempts = [time for time, _ in run.vector(client, "packetSent")]
        deliveries = run.payloads(client)
        camera_requests = [time for time, _ in run.vector(server, "packetReceived")]
        replies = [time for time, _ in run.vector(server, "packetSent")]
        assert attempts and attempts[0] == 3.0
        assert run.scalar(client, "requestStarted:count") == 1
        assert len(attempts) == run.scalar(client, "packetSent:count")
        assert len(deliveries) == run.scalar(client, "requestCompleted:count")
        assert run.scalar(client, "retransmission:count") == len(attempts) - 1
        assert all(data == b"FINISH-FRAME" for _, data in deliveries)
        assert [time for time, _ in deliveries] == [time for time, _ in run.vector(client, "requestLatency")]
        received = deliveries[0][0] if deliveries else None
        if run.config == "NonConfirmable":
            assert len(attempts) == 1 and not camera_requests and not replies and received is None
        else:
            assert len(attempts) == 2 and len(camera_requests) == len(replies) == len(deliveries) == 1
            assert attempts[0] < RECOVERY < attempts[1] < camera_requests[0] == replies[0] < received
            assert run.scalar(server, "requestHandled:count") == 1
        events = [(0.0, "Timing desk link is interrupted"),
                  (attempts[0], "Timing desk requests the stored finish frame"),
                  (RECOVERY, "Timing desk link recovers")]
        if camera_requests:
            events.append((camera_requests[0], "Camera receives the GET and replies with the frame"))
        if len(attempts) > 1:
            events.append((attempts[1], "No reply, timing desk retries"))
        if received is not None:
            events.append((received, "Timing desk receives the finish frame"))
        traces.append({
            "label": "Confirmable GET" if run.config == "Confirmable" else "Non-confirmable GET",
            "duration": 8.0,
            "recovery": RECOVERY,
            "metrics": [["Photo received", "Yes" if received is not None else "No"],
                        ["Requests sent", str(len(attempts))]],
            "events": sorted(events),
            "shot": {"sent": attempts[0], "received": received, "attempts": attempts,
                     "camera": camera_requests[0] if camera_requests else None},
        })
    return traces
