"""Response inspection for the CoAP browser."""

import json
from pathlib import Path

import aiocoap

from PySide6.QtCore import QMimeData, Qt
from PySide6.QtWidgets import (
    QApplication,
    QFileDialog,
    QFrame,
    QHBoxLayout,
    QLabel,
    QMessageBox,
    QPlainTextEdit,
    QPushButton,
    QStackedWidget,
    QTabWidget,
    QVBoxLayout,
    QWidget,
)


def _body_text(payload: bytes) -> str:
    if not payload:
        return "This response has no payload."
    try:
        text = payload.decode("utf-8")
    except UnicodeDecodeError:
        return "Binary payload. Open the Hex tab to inspect its bytes."
    if any(ord(char) < 32 and char not in "\n\r\t" for char in text):
        return "Binary payload. Open the Hex tab to inspect its bytes."
    try:
        return json.dumps(json.loads(text), ensure_ascii=False, indent=2)
    except (ValueError, RecursionError):
        return text


def _hex_text(payload: bytes) -> str:
    if not payload:
        return "This response has no payload."
    lines = []
    for offset in range(0, len(payload), 16):
        chunk = payload[offset:offset + 16]
        encoded = " ".join(f"{byte:02x}" for byte in chunk)
        printable = "".join(chr(byte) if 32 <= byte < 127 else "." for byte in chunk)
        lines.append(f"{offset:08x}  {encoded:<47}  |{printable}|")
    return "\n".join(lines)


def _message_details(label, message):
    """Describe the message without requiring a particular aiocoap transport."""
    lines = [label, "─" * len(label)]
    for title, attribute in (("Code", "code"), ("Type", "mtype"), ("Message ID", "mid")):
        value = getattr(message, attribute, None)
        if value is not None:
            lines.append(f"{title}: {value}")
    token = getattr(message, "token", None)
    if token:
        lines.append(f"Token: {token.hex()}")
    try:
        uri = message.get_request_uri()
    except (AttributeError, ValueError, RuntimeError):
        uri = None
    if uri:
        lines.append(f"URI: {uri}")
    remote = getattr(message, "remote", None)
    if remote is not None:
        if remote.scheme == "coaps":
            lines.append("Transport: DTLS with pre-shared key")
        else:
            lines.append(f"Peer: {remote}")
        for title, attribute in (("Host", "hostinfo"), ("Local host", "hostinfo_local"),
                                 ("Scheme", "scheme")):
            try:
                value = getattr(remote, attribute, None)
            except (AttributeError, ValueError, RuntimeError, NotImplementedError):
                value = None
            if value is not None:
                lines.append(f"{title}: {value}")
    else:
        lines.append("Peer: unavailable")
    lines.append("Options:")
    try:
        options = message.opt.option_list()
    except (AttributeError, TypeError):
        options = []
    if not options:
        lines.append("  None")
    for option in options:
        number = getattr(option, "number", "?")
        value = getattr(option, "value", option)
        if isinstance(value, bytes):
            value = value.hex() or "(empty)"
        lines.append(f"  {number}: {value}")
    return "\n".join(lines)


class ResponseInspector(QWidget):
    """Display one completed exchange and offer its raw response payload."""

    def __init__(self, parent=None):
        super().__init__(parent)
        self.setObjectName("responseInspector")
        self._payload = b""
        layout = QVBoxLayout(self)
        layout.setContentsMargins(0, 0, 0, 0)
        self._stack = QStackedWidget()
        layout.addWidget(self._stack)

        empty = QFrame()
        empty.setObjectName("inspectorEmpty")
        empty_layout = QVBoxLayout(empty)
        empty_layout.addStretch()
        title = QLabel("Your response will appear here")
        title.setObjectName("emptyTitle")
        title.setAlignment(Qt.AlignmentFlag.AlignCenter)
        subtitle = QLabel("Send a request to inspect its payload and options.")
        subtitle.setObjectName("secondaryText")
        subtitle.setAlignment(Qt.AlignmentFlag.AlignCenter)
        empty_layout.addWidget(title)
        empty_layout.addWidget(subtitle)
        empty_layout.addStretch()
        self._stack.addWidget(empty)

        content = QWidget()
        content_layout = QVBoxLayout(content)
        content_layout.setContentsMargins(0, 0, 0, 0)
        header = QHBoxLayout()
        self._code = QLabel()
        self._code.setObjectName("responseCode")
        self._summary = QLabel()
        self._summary.setObjectName("secondaryText")
        header.addWidget(self._code)
        header.addWidget(self._summary)
        header.addStretch()
        self._copy = QPushButton("Copy payload")
        self._copy.clicked.connect(self._copy_payload)
        self._save = QPushButton("Save payload")
        self._save.clicked.connect(self._save_payload)
        header.addWidget(self._copy)
        header.addWidget(self._save)
        content_layout.addLayout(header)
        self._tabs = QTabWidget()
        self._body = self._text_view()
        self._hex = self._text_view()
        self._details = self._text_view()
        self._tabs.addTab(self._body, "Body")
        self._tabs.addTab(self._hex, "Hex")
        self._tabs.addTab(self._details, "Details")
        self._tabs.currentChanged.connect(self._update_hex)
        content_layout.addWidget(self._tabs)
        self._stack.addWidget(content)
        self.clear()

    @staticmethod
    def _text_view():
        view = QPlainTextEdit()
        view.setReadOnly(True)
        view.setObjectName("inspectorText")
        return view

    def show_response(self, request: aiocoap.Message, response: aiocoap.Message, elapsed_ms: float):
        self._payload = bytes(response.payload or b"")
        self._code.setText(str(response.code))
        self._code.setStyleSheet("" if response.code.is_successful() else
                                 "background: #fce7e5; color: #a53128;")
        self._summary.setText(f"{elapsed_ms:.1f} ms  ·  {len(self._payload):,} bytes")
        self._body.setPlainText(_body_text(self._payload))
        self._hex.clear()
        self._hex_current = False
        self._update_hex(self._tabs.currentIndex())
        self._details.setPlainText(
            _message_details("Request", request) + "\n\n" + _message_details("Response", response)
        )
        self._copy.setEnabled(bool(self._payload))
        self._save.setEnabled(bool(self._payload))
        self._stack.setCurrentIndex(1)

    def clear(self):
        self._payload = b""
        self._hex_current = False
        self._body.clear()
        self._hex.clear()
        self._details.clear()
        self._stack.setCurrentIndex(0)

    def _update_hex(self, index):
        if index == 1 and not self._hex_current:
            self._hex.setPlainText(_hex_text(self._payload))
            self._hex_current = True

    def _copy_payload(self):
        # Text is copied verbatim; binary is represented as hex for a text clipboard.
        try:
            text = self._payload.decode("utf-8")
            if any(ord(char) < 32 and char not in "\n\r\t" for char in text):
                text = self._payload.hex(" ")
        except UnicodeDecodeError:
            text = self._payload.hex(" ")
        data = QMimeData()
        data.setText(text)
        data.setData("application/octet-stream", self._payload)
        QApplication.clipboard().setMimeData(data)

    def _save_payload(self):
        filename, _ = QFileDialog.getSaveFileName(self, "Save response payload", "payload.bin")
        if filename:
            try:
                Path(filename).write_bytes(self._payload)
            except OSError as error:
                QMessageBox.warning(self, "Could not save payload", str(error))
