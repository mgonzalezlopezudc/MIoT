"""Desktop browser for live CoAP servers."""

import argparse
import asyncio
from datetime import datetime
from html import escape
from pathlib import Path
import sys
import time
from urllib.parse import urlsplit

from PySide6.QtCore import Qt
from PySide6.QtGui import QColor, QKeySequence, QShortcut
from PySide6.QtWidgets import (
    QApplication, QCheckBox, QComboBox, QFrame, QHBoxLayout, QHeaderView,
    QLabel, QLineEdit, QMainWindow, QPlainTextEdit, QPushButton, QSplitter,
    QTreeWidget, QTreeWidgetItem, QVBoxLayout, QWidget,
)
from qasync import QEventLoop

from inspector import ResponseInspector
from resources import ResourceTree
from transport import BrowserClient, validate_uri


FORMATS = {"Text": 0, "JSON": 50, "Link format": 40, "XML": 41, "Bytes": 42, "CBOR": 60}


def row(*widgets):
    layout = QHBoxLayout()
    layout.setSpacing(8)
    for widget in widgets:
        if widget is None:
            layout.addStretch()
        else:
            layout.addWidget(widget)
    return layout


def label(text, name="heading"):
    widget = QLabel(text)
    widget.setTextFormat(Qt.TextFormat.PlainText)
    widget.setObjectName(name)
    return widget


def panel():
    widget = QFrame()
    widget.setObjectName("panel")
    layout = QVBoxLayout(widget)
    layout.setContentsMargins(16, 14, 16, 14)
    layout.setSpacing(10)
    return widget, layout


def formats(accept=False):
    combo = QComboBox()
    if accept:
        combo.addItem("Any", None)
    for name, number in FORMATS.items():
        combo.addItem(name, number)
    combo.setAccessibleName("Accept" if accept else "Content format")
    return combo


class Browser(QMainWindow):
    def __init__(self, uri):
        super().__init__()
        self.client = BrowserClient()
        self.task = None
        self.closed = asyncio.Event()
        self.setWindowTitle("CoAP Browser · MIoT")
        self.resize(1100, 800)
        container = QWidget()
        self.setCentralWidget(container)
        layout = QVBoxLayout(container)
        layout.setContentsMargins(14, 14, 14, 10)
        layout.setSpacing(12)

        self.target = QComboBox()
        self.target.setEditable(True)
        self.target.setInsertPolicy(QComboBox.InsertPolicy.NoInsert)
        self.target.setSizeAdjustPolicy(QComboBox.SizeAdjustPolicy.AdjustToMinimumContentsLengthWithIcon)
        self.target.setAccessibleName("Target URI")
        self.target.setEditText(uri)
        self.target.lineEdit().setPlaceholderText("coap://host/path or coaps://host/path")
        self.target.lineEdit().setClearButtonEnabled(True)
        self.target.setObjectName("target")
        self.discover = QPushButton("Discover")
        self.discover.setToolTip("GET /.well-known/core on the target server")
        self.discover.clicked.connect(lambda: self.start("DISCOVER"))
        address = row(label("CoAP Browser", "brand"), self.target, self.discover)
        address.setStretch(1, 1)
        layout.addLayout(address)

        self.security = QWidget()
        self.identity = QLineEdit()
        self.identity.setPlaceholderText("Client identity")
        self.key = QLineEdit()
        self.key.setPlaceholderText("Pre-shared key")
        self.key.setEchoMode(QLineEdit.EchoMode.Password)
        self.encoding = QComboBox()
        self.encoding.addItems(["Hex", "UTF-8"])
        self.encoding.setAccessibleName("Key encoding")
        security_row = row(label("DTLS · PSK"), self.identity, self.key, self.encoding)
        security_row.setContentsMargins(2, 0, 0, 0)
        self.security.setLayout(security_row)
        layout.addWidget(self.security)
        self.secure_target = None
        self.target.editTextChanged.connect(self.update_security)
        self.update_security(uri)

        sidebar, left = panel()
        self.count = label("0", "count")
        left.addLayout(row(label("Resources"), None, self.count))
        self.search = QLineEdit()
        self.search.setPlaceholderText("Filter resources")
        self.search.setClearButtonEnabled(True)
        left.addWidget(self.search)
        self.origin = label("Choose Discover to list resources on the target server.", "secondaryText")
        self.origin.setWordWrap(True)
        left.addWidget(self.origin)
        self.tree = ResourceTree()
        self.tree.selectedUri.connect(self.target.setEditText)
        self.search.textChanged.connect(self.tree.filter_resources)
        left.addWidget(self.tree, 1)

        request, box = panel()
        self.method = QComboBox()
        self.method.addItems(["GET", "POST", "PUT", "DELETE", "OBSERVE"])
        self.method.setAccessibleName("Request method")
        self.confirm = QCheckBox("Confirmable")
        self.confirm.setChecked(True)
        self.accept = formats(True)
        self.send = QPushButton("Send")
        self.send.setObjectName("primary")
        self.send.setToolTip("Send request (Ctrl+Enter)")
        self.send.clicked.connect(self.send_or_cancel)
        box.addLayout(row(label("Request"), self.method, self.confirm, None,
                          label("Accept", "secondaryText"), self.accept, self.send))
        self.payload = QPlainTextEdit()
        self.payload.setObjectName("payload")
        self.payload.setAccessibleName("Request payload")
        self.content = formats()
        self.hex_input = QCheckBox("Hex input")
        self.hex_input.setToolTip("Enter bytes as hexadecimal pairs, e.g. 01 af 20")
        box.addWidget(self.payload, 1)
        box.addLayout(row(label("Content format", "secondaryText"), self.content, self.hex_input, None))
        self.method.currentTextChanged.connect(self.update_payload)
        self.update_payload()

        response, box = panel()
        self.inspector = ResponseInspector()
        box.addWidget(label("Response"))
        box.addWidget(self.inspector, 1)

        log, box = panel()
        clear = QPushButton("Clear log")
        clear.clicked.connect(lambda: self.log.clear())
        box.addLayout(row(label("Exchange log"), None, clear))
        self.log = QTreeWidget()
        self.log.setRootIsDecorated(False)
        self.log.setUniformRowHeights(True)
        self.log.setHeaderLabels(["Time", "Method", "Target", "Result"])
        header = self.log.header()
        header.setStretchLastSection(False)
        for i, width in enumerate((120, 110)):
            self.log.setColumnWidth(i, width)
        for i in (2, 3):
            header.setSectionResizeMode(i, QHeaderView.ResizeMode.Stretch)
        box.addWidget(self.log, 1)

        right = QSplitter(Qt.Orientation.Vertical)
        right.addWidget(request)
        right.addWidget(response)
        right.setSizes([185, 325])
        top = QSplitter()
        top.addWidget(sidebar)
        top.addWidget(right)
        top.setSizes([260, 810])
        main = QSplitter(Qt.Orientation.Vertical)
        main.addWidget(top)
        main.addWidget(log)
        main.setSizes([510, 185])
        for splitter in (right, top, main):
            splitter.setChildrenCollapsible(False)
            splitter.setHandleWidth(10)
        layout.addWidget(main, 1)
        self.status = label("Ready", "secondaryText")
        self.status.setWordWrap(True)
        layout.addWidget(self.status)
        QShortcut(QKeySequence("Ctrl+Return"), self, activated=self.send_or_cancel)
        QShortcut(QKeySequence("Ctrl+L"), self, activated=self.focus_target)
        QShortcut(QKeySequence("Esc"), self, activated=self.cancel)

    def update_security(self, uri):
        try:
            target = urlsplit(uri.strip())
            origin = target.netloc if target.scheme == "coaps" else None
        except ValueError:
            origin = None
        if origin != self.secure_target:
            self.identity.clear()
            self.key.clear()
            self.secure_target = origin
        self.security.setVisible(origin is not None)

    def focus_target(self):
        self.target.setFocus()
        self.target.lineEdit().selectAll()

    def update_payload(self):
        enabled = self.method.currentText() in ("POST", "PUT")
        for widget in (self.payload, self.content, self.hex_input):
            widget.setEnabled(enabled)
        self.payload.setPlaceholderText("Enter the request body" if enabled else
                                        "Select POST or PUT to send a request body.")

    def record(self, method, uri, result, error=False):
        stamp = datetime.now().strftime("%H:%M:%S.%f")[:-3]
        item = QTreeWidgetItem([stamp, method, uri, result])
        item.setForeground(3, QColor("#ad352d" if error else "#08786d"))
        for index in (2, 3):
            item.setToolTip(index, escape(item.text(index)))
        self.log.insertTopLevelItem(0, item)
        if self.log.topLevelItemCount() > 500:
            self.log.takeTopLevelItem(500)
        self.log.scrollToTop()
        self.status.setText(result)
        self.status.setStyleSheet("color: #ad352d" if error else "")

    def send_or_cancel(self):
        if self.task:
            self.cancel()
        else:
            self.start(self.method.currentText())

    def cancel(self):
        if self.task:
            self.task.cancel()

    def start(self, method):
        if self.task:
            return
        uri = self.target.currentText().strip()
        body, content, accept = b"", None, self.accept.currentData()
        try:
            uri = validate_uri(uri)
            target = urlsplit(uri)
            credentials = None
            if target.scheme == "coaps":
                key = self.key.text()
                if self.encoding.currentText() == "Hex":
                    try:
                        secret = bytes.fromhex(key)
                    except ValueError:
                        raise ValueError("Enter hexadecimal byte pairs for the DTLS key") from None
                else:
                    secret = key.encode()
                credentials = (self.identity.text().encode(), secret)
            if method == "DISCOVER":
                uri = f"{target.scheme}://{target.netloc}/.well-known/core"
                accept = 40
            elif method in ("POST", "PUT"):
                text = self.payload.toPlainText()
                body = bytes.fromhex(text) if self.hex_input.isChecked() else text.encode()
                content = self.content.currentData()
        except ValueError as exc:
            self.record(method, "(invalid URI)" if "@" in uri else uri, str(exc), True)
            return
        if method != "DISCOVER":
            if self.target.findText(uri) < 0:
                self.target.insertItem(0, uri)
                if self.target.count() > 30:
                    self.target.removeItem(30)
            self.target.setEditText(uri)
        self.inspector.clear()
        self.status.setStyleSheet("")
        self.status.setText(f"Waiting for {method} {uri}…")
        self.discover.setEnabled(False)
        self.method.setEnabled(False)
        self.send.setText("Cancel")
        self.send.setToolTip("Stop waiting for this exchange (Esc)")
        self.task = asyncio.create_task(self.exchange(method, uri, body, content, accept,
                                                      self.confirm.isChecked(), credentials))
        self.task.add_done_callback(lambda task: self.finished(task, method, uri))

    def finished(self, task, method, uri):
        self.task = None
        self.discover.setEnabled(True)
        self.method.setEnabled(True)
        self.send.setText("Send")
        self.send.setToolTip("Send request (Ctrl+Enter)")
        if task.cancelled():
            self.record(method, uri, "Stopped" if method == "OBSERVE" else "Cancelled")
        elif isinstance(task.exception(), TimeoutError):
            message = "Timed out waiting for the first response"
            if uri.startswith("coaps://"):
                message += ". Check the DTLS identity, key and server address."
            self.record(method, uri, message, True)
        elif exc := task.exception():
            self.record(method, uri, str(exc) or type(exc).__name__, True)

    async def exchange(self, method, uri, body, content, accept, confirm, credentials):
        request = None
        start = time.monotonic()

        def sent(message):
            nonlocal request
            request = message

        def received(response):
            elapsed = (time.monotonic() - start) * 1000
            self.inspector.show_response(request, response, elapsed)
            success = response.code.is_successful()
            result = str(response.code)
            if method == "DISCOVER" and success:
                count = self.tree.load(uri, response.payload)
                self.count.setText(str(count))
                self.origin.setText(uri.removesuffix("/.well-known/core"))
                self.search.clear()
                result += f"  ·  {count} resources"
            elif method == "OBSERVE" and success:
                if response.opt.observe is None:
                    result += "  ·  No observation established"
                else:
                    self.send.setText("Stop")
                    result += f"  ·  Observe {response.opt.observe}"
            self.record(method, uri, result, not success)

        await self.client.exchange("GET" if method == "DISCOVER" else method, uri, body,
                                   content, accept, confirm, sent, received, credentials)

    def closeEvent(self, event):
        self.cancel()
        self.closed.set()
        super().closeEvent(event)

    async def run(self):
        self.show()
        await self.closed.wait()
        if self.task:
            await asyncio.gather(self.task, return_exceptions=True)
        await self.client.close()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("uri", nargs="?", default="coap://127.0.0.1:5683/")
    args = parser.parse_args()
    app = QApplication(sys.argv[:1])
    app.setQuitOnLastWindowClosed(False)
    app.setStyle("Fusion")
    app.setStyleSheet(Path(__file__).with_name("browser.qss").read_text())
    with QEventLoop(app) as loop:
        asyncio.set_event_loop(loop)
        window = Browser(args.uri)
        loop.run_until_complete(window.run())


if __name__ == "__main__":
    main()
