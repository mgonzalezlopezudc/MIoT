# CoAP Browser

Use this standalone Qt 6 client to discover resources and exchange messages
with a live CoAP server over UDP. The layout follows the
[Californium browser](https://github.com/eclipse-californium/californium.tools/blob/main/cf-browser/README.md).
The client uses PySide6 and aiocoap, independently of OMNeT++ and INET.
MIoT simulation addresses are internal to the simulation.

## Launch

Use Python 3.11–3.14 and a desktop session. The DTLS extension builds
from source on Linux. On Ubuntu, install its prerequisites with
`sudo apt install build-essential python3-dev autoconf automake pkg-config`.

From the repository root, this `uv` command installs the dependencies in an isolated environment
and opens the browser.

```bash
uv run --with-requirements tools/coap-browser/requirements.txt tools/coap-browser/browser.py
```

With standard Python tooling, create a virtual environment once.

```bash
cd tools/coap-browser
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python browser.py coap://127.0.0.1:5683/
```

The optional URI sets the address field. Opening the window sends no
requests. The default assumes a server is already listening on localhost.
Plain `coap://` uses unencrypted UDP on port 5683 by default.

## Connect with DTLS

Enter a URI such as `coaps://sensor.example/temperature`. The browser
shows the DTLS fields and uses port 5684 unless you specify another port.
Enter the client identity and pre-shared key (PSK) provisioned on the
server. Choose **Hex** for hexadecimal byte pairs or **UTF-8** for literal
text. For example, the hex pair `41` represents the same byte as the
text `A`. The identity accepts 1–32 UTF-8 bytes and the key accepts
1–16 bytes with this TinyDTLS backend.

**Discover** keeps the secure scheme for the discovery request and relative
links. An explicit link to a different server or scheme appears under
its own origin. Changing the server or switching to plain CoAP clears
the credential fields. The browser keeps credentials in memory and
starts a fresh session when the key or identity changes. A failed
handshake can appear as a timeout. Check the key encoding, identity
and port before retrying.

This client supports DTLS with PSKs only. Certificate and raw public key
authentication are unavailable. The [aiocoap TinyDTLS documentation](https://aiocoap.readthedocs.io/en/latest/module/aiocoap.transports.tinydtls.html)
describes the backend as experimental.

## Browse a server

Enter a server URI, then choose **Discover** to request
`/.well-known/core`. Select a resource to put its URI in the address bar,
or enter a path directly if the server does not advertise its resources.
The tree stays labeled with the last successfully discovered server.
Filter by path or advertised attributes, and hover over a resource to
read its metadata.

Choose **GET** and **Send** to read the resource. **Accept** requests a
response format. For **POST** and **PUT**, choose the content format of
the bytes you supply. The editor sends UTF-8 by default. **Hex input**
converts pairs such as `01 ff` to bytes. Selecting CBOR only labels the
payload, so supply already encoded bytes. **DELETE** sends a deletion
request immediately when you press **Send**.

**OBSERVE** keeps the exchange open and displays each notification until
you press **Stop** or the server ends the observation. The time shown
is elapsed time since the original request started. One exchange can run
at a time, with a 30-second limit for the first response. Cancelling
stops waiting locally and cannot undo a write already received by the server.

**Details** includes request and response options, message IDs, tokens
and peer addresses when available. **Hex** shows the bytes behind the
formatted body, and **Save payload** writes the original bytes. The
window keeps the last 500 log entries and up to 30 recent target URIs
in memory. Use **Ctrl+L** to edit the URI, **Ctrl+Enter** to send and
**Esc** to cancel.
