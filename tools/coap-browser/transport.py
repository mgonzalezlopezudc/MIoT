"""Asynchronous CoAP client used by the browser's Qt event loop."""

import asyncio
import re
from urllib.parse import urlsplit, urlunsplit

import aiocoap


REQUEST_TIMEOUT = 30.0  # Seconds to wait for the first response.


def validate_uri(uri: str) -> str:
    """Return a normalized UDP CoAP URI, or raise ValueError if invalid."""
    uri = uri.strip()
    if not uri or any(ord(char) <= 32 or ord(char) == 127 for char in uri):
        raise ValueError("Enter a CoAP URI without spaces or control characters")
    if re.search(r"%(?![0-9a-fA-F]{2})", uri):
        raise ValueError("Invalid percent escape in URI")
    try:
        parts = urlsplit(uri)
        host = parts.hostname
        port = parts.port  # Accessing this validates the numeric port and range.
    except ValueError as exc:
        raise ValueError(f"Invalid CoAP URI: {exc}") from exc
    if parts.scheme not in ("coap", "coaps") or not host:
        raise ValueError("Enter a coap:// or coaps:// URI with a host")
    if parts.username is not None or parts.password is not None:
        raise ValueError("CoAP URIs cannot contain user information")
    if parts.fragment or "#" in uri:
        raise ValueError("CoAP URIs cannot contain a fragment")
    if port == 0:
        raise ValueError("The CoAP port must be between 1 and 65535")
    return urlunsplit((parts.scheme, parts.netloc, parts.path or "/", parts.query, ""))


class BrowserClient:
    """One reusable client context; callers own and cancel exchange tasks."""

    def __init__(self):
        self._context = None
        self._context_lock = asyncio.Lock()
        self._security = None

    async def _get_context(self, message, credentials):
        target = urlsplit(message.get_request_uri())
        security = None
        if target.scheme == "coaps":
            if not credentials:
                raise ValueError("Enter the DTLS identity and pre-shared key")
            identity, key = credentials
            # Limits of the TinyDTLS PSK implementation bundled by DTLSSocket.
            if not 1 <= len(identity) <= 32 or b"\0" in identity:
                raise ValueError("Enter a DTLS identity of 1–32 UTF-8 bytes without NUL")
            if not 1 <= len(key) <= 16:
                raise ValueError("Enter a pre-shared key of 1–16 bytes")
            security = (target.netloc, identity, key)

        async with self._context_lock:
            # TinyDTLS pools connections by host, port and identity, excluding
            # the key. Retire the entire context on any credential change.
            if self._context is not None and security != self._security:
                await self._context.shutdown()
                self._context = None
                self._security = None
            if self._context is None:
                if security:
                    # aiocoap otherwise imports the extension in a background
                    # handshake task, leaving the UI waiting until timeout.
                    try:
                        from DTLSSocket import dtls  # noqa: F401
                    except ImportError as exc:
                        raise RuntimeError(
                            "DTLS is unavailable. Reinstall the browser requirements."
                        ) from exc
                    context = await aiocoap.Context.create_client_context(transports=["tinydtls"])
                    context.client_credentials.load_from_dict({
                        f"coaps://{target.netloc}/*": {
                            "dtls": {"client-identity": identity, "psk": key}
                        }
                    })
                else:
                    context = await aiocoap.Context.create_client_context()
                self._context = context
                self._security = security
            return self._context

    async def exchange(self, method: str, uri: str, payload: bytes,
                       content_format: int | None, accept: int | None,
                       confirmable: bool, on_request, on_response, credentials=None) -> None:
        uri = validate_uri(uri)
        method = method.upper()
        codes = {"GET": aiocoap.GET, "POST": aiocoap.POST,
                 "PUT": aiocoap.PUT, "DELETE": aiocoap.DELETE,
                 "OBSERVE": aiocoap.GET}
        if method not in codes:
            raise ValueError(f"Unsupported CoAP method: {method}")
        message = aiocoap.Message(code=codes[method], uri=uri, payload=payload,
                                  transport_tuning=aiocoap.Reliable() if confirmable else aiocoap.Unreliable())
        if content_format is not None:
            message.opt.content_format = content_format
        if accept is not None:
            message.opt.accept = accept
        if method == "OBSERVE":
            message.opt.observe = 0

        context = await self._get_context(message, credentials)
        on_request(message)
        request = context.request(message)
        try:
            response = await asyncio.wait_for(request.response, REQUEST_TIMEOUT)
            on_response(response)
            if request.observation is not None and response.opt.observe is not None:
                async for notification in request.observation:
                    on_response(notification)
        finally:
            if credentials and (request.response.cancelled() or not request.response.done()):
                await self.close()
            if not request.response.done():
                request.response.cancel()
            if request.observation is not None and not request.observation.cancelled:
                request.observation.cancel()

    async def close(self):
        """Release sockets and other resources held by the client context."""
        async with self._context_lock:
            self._security = None
            context, self._context = self._context, None
            if context is not None:
                await context.shutdown()
