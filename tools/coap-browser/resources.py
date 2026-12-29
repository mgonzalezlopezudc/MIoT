"""Resource discovery tree for CoRE link-format responses."""

from html import escape
import re
from urllib.parse import urljoin, urlsplit, urlunsplit

from aiocoap.util import linkformat

from transport import validate_uri
from PySide6.QtCore import Qt, Signal, QSize
from PySide6.QtGui import QColor, QIcon, QPainter, QPen, QPixmap
from PySide6.QtWidgets import QAbstractItemView, QTreeWidget, QTreeWidgetItem


# aiocoap's parser is deliberately tolerant of missing separators and empty
# attributes. Check the framing first so malformed responses are reported.
_TOKEN = r'[^()<>@,;:"\[\]?={}\s]+'
_LINK = re.compile(r'<[^<>\x00-\x20]*>(?:\s*;\s*' + _TOKEN +
                   r'(?:\s*=\s*(?:' + _TOKEN + r'|"(?:[^"\\\r\n]|\\[^\r\n])*"))?)*')
_URI_ROLE = Qt.ItemDataRole.UserRole
_SEARCH_ROLE = Qt.ItemDataRole.UserRole + 1


def _parse(payload: bytes):
    try:
        text = payload.decode("utf-8")
        remaining = text.strip()
        while remaining:
            match = _LINK.match(remaining)
            if not match:
                raise ValueError("Invalid link-format entry")
            remaining = remaining[match.end():].lstrip()
            if remaining:
                if not remaining.startswith(","):
                    raise ValueError("Missing link separator")
                remaining = remaining[1:].lstrip()
                if not remaining:
                    raise ValueError("Trailing link separator")
        return linkformat.parse(text.strip()).links
    except (UnicodeDecodeError, linkformat.link_header.ParseException) as exc:
        raise ValueError("Invalid link-format payload") from exc


def _resolve(base: str, reference: str) -> str:
    if urlsplit(reference).scheme:
        return validate_uri(reference)
    # urllib only resolves relative paths for schemes it recognizes.
    parts = urlsplit(base)
    surrogate = urlunsplit(("http", parts.netloc, parts.path, parts.query, ""))
    joined = urlsplit(urljoin(surrogate, reference))
    return validate_uri(joined._replace(scheme=parts.scheme).geturl())


def _icon(folder: bool) -> QIcon:
    pixmap = QPixmap(20, 20)
    pixmap.fill(Qt.GlobalColor.transparent)
    painter = QPainter(pixmap)
    painter.setRenderHint(QPainter.RenderHint.Antialiasing)
    painter.setPen(QPen(QColor("#4aa69f"), 1.3))
    painter.setBrush(QColor("#1b6666") if folder else QColor("#164e52"))
    if folder:
        from PySide6.QtGui import QPainterPath
        path = QPainterPath()
        path.moveTo(2.5, 6)
        path.lineTo(2.5, 4.5)
        path.quadTo(2.5, 3.5, 3.5, 3.5)
        path.lineTo(8, 3.5)
        path.lineTo(9.5, 5)
        path.lineTo(16.5, 5)
        path.quadTo(17.5, 5, 17.5, 6)
        path.lineTo(17.5, 15.5)
        path.quadTo(17.5, 16.5, 16.5, 16.5)
        path.lineTo(3.5, 16.5)
        path.quadTo(2.5, 16.5, 2.5, 15.5)
        path.closeSubpath()
        painter.drawPath(path)
    else:
        painter.drawRoundedRect(4, 2, 12, 16, 2, 2)
        painter.setPen(QPen(QColor("#83d7ca"), 1.4))
        painter.drawLine(7, 7, 13, 7)
        painter.drawLine(7, 10, 13, 10)
        painter.drawLine(7, 13, 11, 13)
    painter.end()
    return QIcon(pixmap)


class ResourceTree(QTreeWidget):
    """Display discovered links by path; only advertised resources select URIs."""

    selectedUri = Signal(str)

    def __init__(self, parent=None):
        super().__init__(parent)
        self.setColumnCount(1)
        self.setHeaderHidden(True)
        self.setIndentation(18)
        self.setIconSize(QSize(20, 20))
        self.setUniformRowHeights(True)
        self.setSelectionMode(QAbstractItemView.SelectionMode.SingleSelection)
        self._folder_icon = _icon(True)
        self._resource_icon = _icon(False)
        self.currentItemChanged.connect(self._selection_changed)

    def _selection_changed(self, current, previous):
        if current is not None:
            uri = current.data(0, _URI_ROLE)
            if uri:
                self.selectedUri.emit(uri)

    def load(self, discovery_uri: str, payload: bytes) -> int:
        links = _parse(payload)
        # Resolve all links before replacing the current tree, so an invalid
        # response leaves the previously displayed discovery result intact.
        resolved = []
        for link in links:
            scheme = urlsplit(link.href).scheme.lower()
            if scheme and scheme not in ("coap", "coaps"):
                continue
            resolved.append((_resolve(discovery_uri, link.href), link))
        self.clear()
        nodes = {}
        base = urlsplit(discovery_uri)
        origin = (base.scheme.lower(), base.netloc.lower())
        for uri, link in resolved:
            parts = urlsplit(uri)
            resource_origin = (parts.scheme.lower(), parts.netloc.lower())
            segments = [segment for segment in parts.path.split("/") if segment]
            parent = None
            prefix = ()
            if resource_origin != origin:
                prefix = (f"{parts.scheme}://{parts.netloc}",)
                parent = nodes.get(prefix)
                if parent is None:
                    parent = QTreeWidgetItem(self, [prefix[0]])
                    parent.setIcon(0, self._folder_icon)
                    nodes[prefix] = parent
            for segment in segments:
                prefix += (segment,)
                item = nodes.get(prefix)
                if item is None:
                    item = QTreeWidgetItem(parent or self, [segment])
                    item.setIcon(0, self._folder_icon)
                    nodes[prefix] = item
                parent = item
            if parent is None:
                prefix += ("/",)
                parent = nodes.get(prefix)
                if parent is None:
                    parent = QTreeWidgetItem(self, ["/"])
                    nodes[prefix] = parent
            # Distinct links may share a path (for example, different queries).
            if parent.data(0, _URI_ROLE):
                parent = QTreeWidgetItem(parent, [parts.query or parts.path or "/"])
            parent.setIcon(0, self._resource_icon)
            parent.setData(0, _URI_ROLE, uri)
            attrs = [name if value is None else f"{name}={value}" for name, value in link.attr_pairs]
            parent.setData(0, _SEARCH_ROLE, " ".join([uri, *attrs]).casefold())
            details = "<br>".join(escape(attr) for attr in attrs)
            parent.setToolTip(0, f"<b>{escape(uri)}</b>" + (f"<br>{details}" if details else ""))
        self.expandToDepth(1)
        return len(resolved)

    def filter_resources(self, text: str) -> None:
        needle = text.strip().casefold()

        def visit(item):
            visible_child = any([visit(item.child(i)) for i in range(item.childCount())])
            matches = not needle or needle in item.text(0).casefold() or needle in (item.data(0, _SEARCH_ROLE) or "")
            visible = matches or visible_child
            item.setHidden(not visible)
            if needle and visible_child:
                item.setExpanded(True)
            return visible

        for index in range(self.topLevelItemCount()):
            visit(self.topLevelItem(index))
