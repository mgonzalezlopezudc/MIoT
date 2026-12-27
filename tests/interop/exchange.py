# SPDX-License-Identifier: LGPL-3.0-or-later
"""Exchange MIoT codec outputs with local MQTT, CoAP and DTLS implementations."""

import argparse
import asyncio
import os
from pathlib import Path
import socket
import subprocess
import tempfile
from threading import Event
import time

import aiocoap
from aiocoap import resource
from paho.mqtt import client as mqtt


def local_port(kind):
    with socket.socket(socket.AF_INET, kind) as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


def receive(stream):
    # These peers return short control packets. Read a complete frame even
    # when TCP splits the header or body across multiple reads.
    header = stream.read(2)
    if len(header) != 2 or header[1] >= 128:
        raise ValueError("Missing or oversized response header")
    body = stream.read(header[1])
    if len(body) != header[1]:
        raise ValueError("Truncated response")
    return header + body


def publication(path, port, level):
    ready = Event()
    delivered = Event()
    messages = []
    monitor = mqtt.Client(
        mqtt.CallbackAPIVersion.VERSION2, "monitor", protocol=mqtt.MQTTv5 if level == 5 else mqtt.MQTTv311
    )

    def subscribed(client, userdata, mid, reasons, properties):
        if len(reasons) == 1 and reasons[0].value == 1:
            ready.set()

    def observed(client, userdata, message):
        messages.append((message.topic, message.qos, message.payload))
        delivered.set()

    monitor.on_subscribe = subscribed
    monitor.on_message = observed
    monitor.connect("127.0.0.1", port)
    monitor.loop_start()
    try:
        monitor.subscribe("lab", qos=1)
        if not ready.wait(5):
            raise RuntimeError("Paho subscriber did not receive a QoS 1 grant")
        with socket.create_connection(("127.0.0.1", port), timeout=5) as conn, conn.makefile("rb") as stream:
            for name in ("connect", "publish"):
                base = path / f"{name}{level}"
                conn.sendall(base.with_suffix(".out").read_bytes())
                base.with_suffix(".in").write_bytes(receive(stream))
            if not delivered.wait(5) or messages[0] != ("lab", 1, bytes([0, 255, level])):
                raise RuntimeError(f"Incorrect MQTT delivery at protocol level {level}: {messages}")
    finally:
        monitor.disconnect()
        monitor.loop_stop()


def broker_exchange(path):
    port = local_port(socket.SOCK_STREAM)
    # Without a configuration file Mosquitto 2 uses loopback-only listeners.
    with subprocess.Popen(["mosquitto", "-p", str(port)]) as broker:
        try:
            for _ in range(100):
                if broker.poll() is not None:
                    raise RuntimeError("Mosquitto failed to start")
                try:
                    with socket.create_connection(("127.0.0.1", port), timeout=0.1):
                        break
                except ConnectionRefusedError:
                    time.sleep(0.02)
            else:
                raise TimeoutError("Mosquitto startup timed out")
            for level in (4, 5):
                publication(path, port, level)
        finally:
            if broker.poll() is None:
                broker.terminate()
                try:
                    broker.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    broker.kill()


class Reading(resource.Resource):
    async def render_get(self, request):
        return aiocoap.Message(code=aiocoap.CONTENT, payload=bytes([0, 255, 42]))


async def reading(path):
    port = local_port(socket.SOCK_DGRAM)
    site = resource.Site()
    site.add_resource(("lab",), Reading())
    server = await aiocoap.Context.create_server_context(site, bind=("127.0.0.1", port), transports=["udp6"])
    try:
        loop = asyncio.get_running_loop()
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client:
            client.connect(("127.0.0.1", port))
            client.setblocking(False)
            await loop.sock_sendall(client, (path / "get.out").read_bytes())
            data = await asyncio.wait_for(loop.sock_recv(client, 65535), 5)
            (path / "get.in").write_bytes(data)
    finally:
        await server.shutdown()


def challenge(path):
    endpoint = ("127.0.0.1", local_port(socket.SOCK_DGRAM))
    # A disposable test credential enables the advertised suite. No keys
    # are established and only the initial cookie request crosses the socket.
    command = [
        "openssl",
        "s_server",
        "-dtls1_2",
        "-nocert",
        "-quiet",
        "-accept",
        f"{endpoint[0]}:{endpoint[1]}",
        "-psk",
        os.urandom(16).hex(),
        "-cipher",
        "PSK-AES128-GCM-SHA256",
    ]
    with subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.DEVNULL) as server:
        try:
            with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as client:
                client.settimeout(0.25)
                client.connect(endpoint)
                request = (path / "hello.out").read_bytes()
                # UDP has no connect-time readiness indication. The first
                # send can race the peer binding its local port.
                for _ in range(20):
                    if server.poll() is not None:
                        raise RuntimeError("OpenSSL listener exited")
                    try:
                        client.send(request)
                        reply = client.recv(65535)
                    except (ConnectionRefusedError, TimeoutError):
                        time.sleep(0.05)
                        continue
                    (path / "hello.in").write_bytes(reply)
                    return
                raise TimeoutError("Missing OpenSSL HelloVerifyRequest")
        finally:
            if server.poll() is None:
                server.terminate()
                try:
                    server.wait(timeout=3)
                except subprocess.TimeoutExpired:
                    server.kill()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", required=True, choices=["debug", "release"])
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    command = ["tests/run-test", "tests/unit/PeerExchange.test"]
    with tempfile.TemporaryDirectory(dir=root / "out") as tmp:
        path = Path(tmp)
        env = dict(os.environ, MODE=args.mode, MIOT_PEER_EXCHANGE=tmp)
        env.pop("MIOT_PEER_REPLAY", None)
        subprocess.run(command, cwd=root, env=env, check=True, timeout=180)
        broker_exchange(path)
        asyncio.run(reading(path))
        challenge(path)
        env["MIOT_PEER_REPLAY"] = "1"
        subprocess.run(command, cwd=root, env=env, check=True, timeout=180)
    print(f"PASS {args.mode} Mosquitto, Paho, aiocoap and OpenSSL exchanges")


if __name__ == "__main__":
    main()
