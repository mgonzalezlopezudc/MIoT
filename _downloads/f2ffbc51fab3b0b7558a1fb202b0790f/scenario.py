"""Trace CoAP Block2 download, 6LoWPAN fragmentation and radio transmissions."""
from pathlib import Path
from xml.etree import ElementTree

CONFIGS = ("SmallBlocks", "LargeBlocks")
BLOCK_SIZES = (32, 256)
CLIENT = "node[0].app[0]"
SERVER_RADIO = "node[1].wlan[0]"


def radio_frames(run):
    frames = []
    for node in range(2):
        start = None
        for time, state in run.vector(f"node[{node}].wlan[0].radio", "transmissionState"):
            # INET's radio states 2 and 1 mark the start of transmission and return to idle.
            if state == 2:
                start = time
            elif state == 1 and start is not None:
                frames.append(dict(time=start, end=time, node=node))
                start = None
        if start is not None:
            raise ValueError(f"{run.config}: a radio transmission has no end")
    return sorted(frames, key=lambda frame: frame["time"])


def download_trace(run, block_size, image):
    image_bytes = len(image)
    coap = f"{CLIENT}.coap"
    started = run.scalar(coap, "requestStarted:count")
    completed = run.scalar(coap, "requestCompleted:count")
    if started != 1 or completed != 1 or run.scalar(coap, "requestFailed:count") != 0:
        raise ValueError(f"{run.config}: the CoAP GET did not complete successfully")
    if run.scalar(f"{CLIENT}.dtls", "associationEstablished:count") != 1:
        raise ValueError(f"{run.config}: the client did not establish its DTLS association")

    (finished, elapsed), = run.vector(coap, "requestLatency")
    if run.payloads(coap) != [(finished, image)]:
        raise ValueError(f"{run.config}: completed image differs from the firmware resource")
    started_at = finished - elapsed
    (established, _), = run.vector(f"{CLIENT}.dtls", "establishmentTime")
    responses = run.vector(coap, "packetReceived")
    offsets = range(0, image_bytes, block_size)
    if len(responses) != len(offsets) or responses[-1][0] != finished:
        raise ValueError(f"{run.config}: unexpected Block2 response sequence")

    blocks = []
    for (time, packet_bytes), offset in zip(responses, offsets, strict=True):
        payload_bytes = min(block_size, image_bytes - offset)
        if packet_bytes <= payload_bytes:
            raise ValueError(f"{run.config}: CoAP response is too short to hold its block")
        blocks.append(dict(time=time, bytes=payload_bytes, packet_bytes=int(packet_bytes)))

    frames = radio_frames(run)
    fragments = [dict(time=time, bytes=int(size), node=1)
                 for time, size in run.vector(f"{SERVER_RADIO}.lowpan", "fragmentSent")
                 if established < time < finished]
    events = [(started_at, "Firmware request starts DTLS handshake"),
              (established, "DTLS association established")]
    events.extend((fragment["time"], f"Server generates 6LoWPAN fragment {index}")
                  for index, fragment in enumerate(fragments, 1))
    events.extend((block["time"], f"CoAP block {index} arrives ({block['bytes']} B payload)")
                  for index, block in enumerate(blocks, 1))
    events.append((finished, "Complete image available to the client"))
    return dict(label=f"{block_size}-byte blocks", duration=0.55, events=sorted(events, key=lambda event: event[0]),
                start=started_at, handshake=established, finish=finished, blocks=blocks, frames=frames,
                fragments=fragments, image_bytes=image_bytes, elapsed=elapsed,
                metrics=[["Image complete", f"{elapsed * 1000:.2f} ms"],
                         ["CoAP responses", str(len(blocks))],
                         ["Firmware fragments", str(len(fragments))]])


def analyze(runs):
    resource = ElementTree.parse(Path(__file__).with_name("resources.xml")).find("resource")
    image = resource.text.encode("utf-8")
    small, large = (download_trace(run, block_size, image)
                    for run, block_size in zip(runs, BLOCK_SIZES, strict=True))
    if small["fragments"] or len(large["fragments"]) != 8:
        raise ValueError("Expected only the larger firmware blocks to require fragmentation")
    if not (large["elapsed"] < small["elapsed"] and len(large["frames"]) < len(small["frames"])):
        raise ValueError("Expected the larger blocks to reduce the frame count and transfer time")
    return [small, large]
