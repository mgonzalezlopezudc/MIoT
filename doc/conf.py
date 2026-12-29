from docutils import nodes
from furo.navigation import get_navigation_tree
from pygments.lexers.special import TextLexer
from docutils.parsers.rst.roles import GenericRole

project = "MIoT"
extensions = ["myst_parser", "sphinx.ext.githubpages"]
# The two migration chapters include these notes in dependency order.
exclude_patterns = ["migration-guide/development/*.rst", "examples/*.md", "examples/**/*.md"]
myst_heading_anchors = 3
html_theme = "furo"
html_title = "MIoT documentation"
html_logo = "src/miot-emblem.svg"
html_static_path = ["_static"]
html_css_files = ["miot-layout.css"]
html_js_files = ["miot-layout.js"]
templates_path = ["_templates"]


def add_section_navigation(app, pagename, templatename, context, doctree):
    """Include page headings in Furo's expandable navigation tree."""
    context["show_api"] = app.tags.has("api")
    if "toctree" in context:
        tree = context["toctree"](collapse=False, titles_only=False, maxdepth=-1, includehidden=True)
        context["furo_navigation_tree"] = get_navigation_tree(tree)


def setup(app):
    app.connect("html-page-context", add_section_navigation, priority=600)
    app.add_lexer("ned", TextLexer)
    for role in ("ned", "cpp", "par", "msg", "fun", "gate"):
        app.add_role(role, GenericRole(role, nodes.literal))
