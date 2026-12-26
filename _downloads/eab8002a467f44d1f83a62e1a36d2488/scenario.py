"""Replay show cues from the MQTT delivery times of individual wristbands."""
from pathlib import Path
from xml.etree import ElementTree

CONFIGS = ("Immediate", "Timed")
WRISTBANDS = 24
WRISTBANDS_PER_SECTION = 4


def cue_trace(run, payloads):
    cues = []
    for band in range(WRISTBANDS):
        module = f"wristband[{band}].app[0]"
        # Read the same resolved timer settings that drive the Qtenv bulbs.
        timed = run.parameters[module, "timed"] == "true"
        timer_error = float(run.parameters[module, "timerError"].removesuffix("s"))
        arrivals = run.vector(module, "deliveredBytes")
        if [size for _, size in arrivals] != [len(payload) for payload in payloads]:
            raise ValueError(f"{run.config}: {module} missed an expected cue")
        for cue, (payload, (received, _)) in enumerate(zip(payloads, arrivals, strict=True), 1):
            milliseconds, color = payload.decode("ascii").split("#")
            target = int(milliseconds) / 1000
            lit = max(received, target + timer_error) if timed else received
            cues.append(dict(index=band, section=band // WRISTBANDS_PER_SECTION,
                             cue=cue, color=f"#{color}", received=received, lit=lit, target=target))

    events = []
    spreads = []
    for cue in range(1, len(payloads) + 1):
        beat = [row for row in cues if row["cue"] == cue]
        spreads.append(max(row["lit"] for row in beat) - min(row["lit"] for row in beat))
        for section in range(WRISTBANDS // WRISTBANDS_PER_SECTION):
            wristbands = [row for row in beat if row["section"] == section]
            events.append((min(row["received"] for row in wristbands),
                           f"Cue {cue} reaches sector {section + 1}"))
            events.append((max(row["lit"] for row in wristbands),
                           f"Cue {cue} is lit in sector {section + 1}"))
    worst_spread = max(spreads)
    within_tolerance = sum(spread <= 0.005 for spread in spreads)
    return dict(label="Light on receipt" if run.config == "Immediate" else "Light on the beat",
                duration=5, events=sorted(events), cues=cues, spreads=spreads,
                metrics=[["Worst flash spread", f"{worst_spread * 1000:.2f} ms"],
                         ["Beats within 5 ms", f"{within_tolerance}/{len(payloads)}"],
                         ["Cue deliveries", str(len(cues))]])


def analyze(runs):
    workload = ElementTree.parse(Path(__file__).with_name("cues.xml"))
    payloads = [bytes.fromhex(cue.attrib["payload"]) for cue in workload.findall("publish")]
    immediate, timed = (cue_trace(run, payloads) for run in runs)
    if [row["received"] for row in immediate["cues"]] != [row["received"] for row in timed["cues"]]:
        raise ValueError("The actuation comparison requires identical MQTT delivery times")
    if min(immediate["spreads"]) < 0.060 or max(timed["spreads"]) > 0.005:
        raise ValueError("Expected receipt-driven spreading and a synchronized timed cue")
    return [immediate, timed]
