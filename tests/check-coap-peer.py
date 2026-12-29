# SPDX-License-Identifier: LGPL-3.0-or-later
"""Replay MIoT proxy PUTs on loopback and read both bodies back from libcoap."""
import argparse
from pathlib import Path
import socket
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
BODIES = [b"FW-UPDATE-PAYLOAD-" + b"0123456789ABCDEF" * 10,
          b"SECOND-IMAGE-" + b"abcdefghij" * 16]


def capture(mode, directory):
    result = subprocess.run(
        [ROOT / "bin/miot", "--" + mode, "-u", "Cmdenv", "-c", "ConcurrentProxyUploads",
         "-r", "0", "--*.server.numPcapRecorders=1", '--**.checksumMode="computed"',
         '--**.fcsMode="computed"', f"--result-dir={directory}"],
        cwd=ROOT / "examples/coap", check=True, stdout=subprocess.PIPE, text=True)
    if "Simulation time limit reached" not in result.stdout:
        raise ValueError("Unexpected simulation termination")
    scalar, = directory.glob("*.sca")
    if not {"attr configname ConcurrentProxyUploads", "attr runnumber 0"} <= set(scalar.read_text().splitlines()):
        raise ValueError("Unexpected simulation identity")
    capture_file, = directory.glob("*CoapNetwork.server.pcap")
    with capture_file.open("rb") as stream:
        lines = subprocess.check_output(
            ["tshark", "-r", "-", "-Y", "coap.code==3 && udp.srcport==5683 && udp.dstport==5683",
             "-T", "fields", "-e", "coap.opt.block_number", "-e", "udp.payload"],
            stdin=stream, text=True).splitlines()
    blocks = [line.split("\t") for line in lines]
    if [block[0] for block in blocks] != ["0", "0", "1", "1", "2", "2"]:
        raise ValueError(f"Unexpected Block1 sequence: {lines}")
    return [bytes.fromhex(data) for _, data in blocks]


def replay(requests, directory):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as probe:
        probe.bind(("127.0.0.1", 0))
        host, port = probe.getsockname()
    server = subprocess.Popen(["coap-server-notls", "-A", host, "-p", str(port), "-d", "1"])
    try:
        # Wait for the loopback server without injecting any upload blocks.
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client:
            client.settimeout(0.1)
            for _ in range(50):
                if server.poll() is not None:
                    raise RuntimeError("libcoap exited during startup")
                client.sendto(bytes.fromhex("40010001"), (host, port))
                try:
                    data, sender = client.recvfrom(2048)
                    if sender == (host, port) and data[2:4] == b"\x00\x01":
                        break
                except TimeoutError:
                    continue
            else:
                raise TimeoutError("No loopback response from libcoap")

        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client:
            client.connect((host, port))
            client.settimeout(5)
            for index, request in enumerate(requests):
                client.send(request)
                response = client.recv(2048)
                # The fresh dynamic resource is created on the first final PUT.
                code = (95, 95, 95, 95, 65, 68)[index]
                length = 4 + (request[0] & 15)
                if (server.poll() is not None or len(response) < length or
                        response[:2] != bytes([0x60 | (length - 4), code]) or
                        response[2:length] != request[2:length]):
                    raise ValueError(f"Unexpected libcoap response {index}: {response.hex()}")
                if index >= 4:
                    output = directory / f"body-{index}"
                    subprocess.run(["coap-client-notls", "-m", "get", "-o", output,
                                    f"coap://{host}:{port}/firmware/image"], timeout=10, check=True)
                    expected = BODIES[index - 4]
                    if output.read_bytes() != expected:
                        raise ValueError(f"Wrong body after PUT {index}")
                    print(f"Read back {len(expected)} bytes after response {code}")
    finally:
        server.terminate()
        try:
            server.wait(timeout=3)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["release", "debug"], default="release")
    with tempfile.TemporaryDirectory() as output:
        directory = Path(output)
        replay(capture(parser.parse_args().mode, directory), directory)
