"""Read order payloads and illustrate a FIFO cooking station per subscriber."""

CONFIGS = ("Ordinary", "Shared")
COOK_SECONDS = 2.2


def analyze(runs):
    results = []
    common_sends = None
    for run in runs:
        # The terminal emits exactly one application publication of this packet
        # size per order. The order number itself comes from delivered bytes.
        sent = [time for time, size in run.vector("terminal.app[0]", "sentBytes")
                if size == 18]
        if len(sent) != 6 or any(abs(t - sent[0] - 1.5 * i) > 1e-9 for i, t in enumerate(sent)):
            raise ValueError(f"{run.config}: expected six order handoffs, got {sent}")
        if common_sends is None:
            common_sends = sent
        elif sent != common_sends:
            raise ValueError(f"{run.config}: offered order times differ")
        orders = [{"id": i + 1, "sent": time, "deliveries": []}
                  for i, time in enumerate(sent)]
        events = [[0.0, "The kitchen opens"]]
        events.extend([time, f"Order {i + 1} sent"] for i, time in enumerate(sent))
        station_counts = []
        for station in (1, 2):
            available = 0.0
            payloads = run.payloads(f"station[{station - 1}].app[0]")
            expected = range(1, 7) if run.config == "Ordinary" else range(station, 7, 2)
            if [p for _, p in payloads] != [str(i).encode("ascii") for i in expected]:
                raise ValueError(f"{run.config}: unexpected order stream at station {station}: {payloads}")
            station_counts.append(len(payloads))
            for received, payload in payloads:
                number = int(payload)
                if received < sent[number - 1]:
                    raise ValueError(f"{run.config}: invalid delivery {number} at {received}")
                start = max(received, available)
                end = start + COOK_SECONDS
                available = end
                orders[number - 1]["deliveries"].append({"station": station, "received": received,
                                                        "cook_start": start, "cook_end": end})
                events.extend([[received, f"Order {number} reaches station {station}"],
                               [start, f"Station {station} starts order {number}"],
                               [end, f"Station {station} finishes order {number}"]])
        if max(item["cook_end"] for order in orders for item in order["deliveries"]) > 18:
            raise ValueError("Illustrated cooking exceeds the playback window")
        total = sum(station_counts)
        results.append({"label": "Independent subscriptions" if run.config == "Ordinary" else "One shared group",
                        "duration": 18.0, "events": sorted(events, key=lambda event: event[0]),
                        "orders": orders, "metrics": [["Orders sent", "6"],
                                                       ["Station deliveries", str(total)],
                                                       ["Illustrated bowls", str(total)]]})
    return results
