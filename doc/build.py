"""Build the MIoT guides, runnable showcases and API references."""
import argparse
import base64
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from sphinx.cmd.build import main as sphinx_main

if __package__:
    from . import conformance, ned_layout
else:
    import conformance
    import ned_layout

DOC = Path(__file__).resolve().parent
ROOT = DOC.parent
REPO = "https://github.com/mgonzalezlopezudc/MIoT"
SITE = "https://mgonzalezlopezudc.github.io/MIoT/"
INET_API = "https://inet.omnetpp.org/docs/4.8/api/types"


def embed_icons(figure):
    # Browsers block external images in an SVG loaded through an img element.
    # Resolve relative paths in the checkout, before Sphinx flattens _images.
    def inline(match):
        icon = (figure.parent / match[1]).resolve()
        if icon.parent not in (ROOT / "images/miot", DOC / "src/icons"):
            raise ValueError(f"Unknown icon directory in {figure}: {icon}")
        mime = "image/png" if icon.suffix == ".png" else "image/svg+xml"
        data = base64.b64encode(icon.read_bytes()).decode()
        return f'href="data:{mime};base64,{data}"'

    return re.sub(r'href="((?:\.\./)+[\w/.-]+\.(?:png|svg))"', inline, figure.read_text())


def stage_manual(source):
    source.mkdir()
    shutil.copy(DOC / "index.rst", source)
    shutil.copy(DOC / "src/miot-telemetry.svg", source)
    shutil.copytree(DOC / "src/migration-guide", source / "migration-guide")
    for guide in ("users-guide", "developers-guide"):
        shutil.copytree(DOC / "src" / guide, source / guide)
        for figure in (DOC / "src" / guide / "figures").rglob("*.svg"):
            (source / figure.relative_to(DOC / "src")).write_text(embed_icons(figure))
    conformance.render(source / "developers-guide/qualification.html")
    # Keep downloads in sync with the inputs the launcher actually reads.
    # Standalone example notes are appendix downloads, excluded from the toctree in conf.py.
    for folder in ("examples", "showcases"):
        ignored = ["out", "results", "__pycache__"]
        if folder == "showcases":
            ignored.append("*.md")
        shutil.copytree(ROOT / folder, source / folder, ignore=shutil.ignore_patterns(*ignored))
    for figure in (source / "showcases").rglob("*.svg"):
        figure.write_text(embed_icons(ROOT / figure.relative_to(source)))
    # MyST treats relative file links as downloads. The browser needs to open
    # the replay in place so that the neighbouring scripts and styles load.
    def replay_links(markdown):
        return re.sub(r"\[([^\]]+)\]\(((?:showcases/applications/|\.\./)replay/index\.html(?:#\w+)?)\)",
                      r'<a href="\2">\1</a>', markdown)

    applications = Path("showcases/applications")
    for guide in (ROOT / applications).glob("*/README.md"):
        title, body = replay_links(guide.read_text()).split("\n", 1)
        preview = (f'<iframe class="replay-preview" title="{title.lstrip("# ")} comparison" '
                   f'src="../replay/index.html?preview#{guide.parent.name}"></iframe>')
        (source / guide.relative_to(ROOT)).write_text(f"{title}\n\n{preview}\n{body}")
    (source / "src").symlink_to(ROOT / "src", target_is_directory=True)

    def repository_link(match):
        path = match[1]
        view = "tree" if (ROOT / path).is_dir() else "blob"
        return f"]({REPO}/{view}/main/{path})"

    for name in ("README.md", "INTEGRATION.md"):
        # Navigate within the current manual, including offline previews.
        text = (ROOT / name).read_text().replace(f"]({SITE})", "](index.rst)")
        replay = "showcases/applications/replay/index.html"
        text = replay_links(text.replace(f"]({SITE}{replay})", f"]({replay})"))
        text = text.replace("[the offline gallery](showcases/field/index.html)",
                            '<a href="_static/field/index.html">the offline gallery</a>')
        text = text.replace("](showcases/field/)", f"]({REPO}/tree/main/showcases/field/)")
        text = text.replace("](showcases/applications)", "](showcases/applications/index.rst)")
        text = re.sub(rf"\]\({re.escape(SITE)}([\w/-]+)\.html\)", r"](\1.rst)", text)
        text = re.sub(r"\]\(((?:examples/|tests/|src/|doc/|showcases/field/campaign/|tools/coap-browser/|LICENSE.md|COPYING)[^)]*)\)", repository_link, text)
        (source / name).write_text(text)


def stage_types(project, target, folders):
    target.mkdir()
    shutil.copy(project / ".project", target)
    if (project / "images").is_dir():
        (target / "images").symlink_to(project / "images", target_is_directory=True)
    (target / ".nedfolders").write_text("\n".join(folders) + "\n")
    for folder in folders:
        for path in (project / folder).rglob("*"):
            if path.suffix in (".ned", ".msg") and path.is_file():
                dest = target / path.relative_to(project)
                dest.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(path, dest)


def build_api(work, output, inet):
    if not (inet / "src/inet").is_dir() or not (inet / ".project").is_file():
        raise SystemExit(f"Set INET_ROOT to an INET 4.8.0 checkout: {inet}")
    neddoc = os.environ.get("OPP_NEDDOC", "opp_neddoc")
    for command in (neddoc, "doxygen", "dot"):
        if not shutil.which(command):
            raise SystemExit(f"Missing documentation tool: {command}")

    # Include every referenced type, independently of local INET feature switches.
    reference = work / "inet"
    stage_types(inet, reference, ["src"])
    project = work / "MIoT"
    stage_types(ROOT, project, (ROOT / ".nedfolders").read_text().splitlines())

    def render(directory):
        directory.mkdir()
        subprocess.run([
            neddoc, "--raster-images", "--no-automatic-hyperlinks", "-r", str(reference),
            "-l", f"inet={INET_API}", "-o", str(directory), str(project),
        ], cwd=ROOT, check=True)
        pages = directory / "MIoT/doc/neddoc"
        if not (pages / "index.html").is_file():
            raise SystemExit("NED reference missing. Check the OMNeT++ IDE and display.")
        return pages

    generated = render(work / "original")
    ned_layout.arrange(reference / "src/inet", project)
    layout = render(work / "layout")
    for page in generated.glob("*.html"):
        ned_layout.use_diagram(page, layout)
        # INET 4.8 uses Sphinx filenames for external MSG types.
        text = re.sub(rf"{re.escape(INET_API)}/(inet-[\w-]+)\.html",
                      lambda m: INET_API + "/msg-" + m[1].replace("-", "--") + ".html", page.read_text())
        # The IDE nests the header under main. Material Design Lite only creates
        # the drawer button for a fixed header when it is a direct layout child.
        if '<main class="mdl-layout__content">\n    <header' in text:
            text = text.replace("mdl-layout--fixed-drawer mdl-layout--fixed-header", "mdl-layout--fixed-drawer", 1)
        page.write_text(text.replace('<nav id="side-nav"',
                                     '<a href="../index.html">MIoT documentation</a><nav id="side-nav"', 1))
    with (generated / "style.css").open("a") as style:
        style.write("\n" + (DOC / "ned.css").read_text())
    shutil.move(generated, output / "ned")

    warnings = DOC / "_build/cpp-warnings.log"
    env = dict(os.environ, MIOT_DOC_CPP_DIR=str(output / "cpp"), MIOT_DOC_WARNINGS=str(warnings))
    subprocess.run(["doxygen", "doc/Doxyfile"], cwd=ROOT, env=env, check=True)
    if not (output / "cpp/index.html").is_file():
        raise SystemExit("Doxygen did not generate the C++ reference")
    if warnings.exists() and warnings.stat().st_size:
        print(f"Doxygen warnings: {warnings}", flush=True)


def build_manual(work, source, api):
    result = work / "html"
    flags = ["-t", "api"] if api else []
    status = sphinx_main(["-W", *flags, "-d", str(work / "doctrees"), "-c", str(DOC),
                          str(source), str(result)])
    if status:
        return status
    # Inline lab diagrams can load shared icons directly from the HTML page.
    shutil.copytree(DOC / "src/icons", result / "_static/icons", dirs_exist_ok=True)
    studies = result / "_static/field"
    for asset in ("index.html", "results.js", "clips", "campaign/data"):
        path = source / "showcases/field" / asset
        studies.mkdir(exist_ok=True)
        if path.is_dir():
            shutil.copytree(path, studies / asset, dirs_exist_ok=True)
        else:
            shutil.copy2(path, studies / asset)
    for icon in (ROOT / "images/miot").glob("*_vl.png"):
        shutil.copy2(icon, studies)
    page = studies / "index.html"
    page.write_text(page.read_text().replace("../../images/miot/", ""))
    field = Path("showcases/lorawan/replay")
    assets = result / "_static/lorawan"
    shutil.copytree(source / field, assets, dirs_exist_ok=True, ignore=shutil.ignore_patterns("index.html"))
    prefix = "../../../_static/lorawan/"
    html = (source / field / "index.html").read_text().replace('data-guide="rst"', 'data-guide="html"')
    for asset in ("field.css", "traces.js", "field.js"):
        html = html.replace(f'"{asset}"', f'"{prefix}{asset}"')
    (result / field).mkdir(parents=True, exist_ok=True)
    (result / field / "index.html").write_text(html)
    script = assets / "field.js"
    script.write_text(script.read_text().replace('"packets/', f'"{prefix}packets/'))
    replay = Path("showcases/applications/replay")
    if (result / replay).exists():
        shutil.rmtree(result / replay)
    shutil.copytree(source / replay, result / replay)
    # The gallery also runs from a checkout, where the guides are Markdown.
    gallery = result / replay / "index.html"
    gallery.write_text(gallery.read_text().replace('data-page="README.md"', 'data-page="README.html"'))
    return 0


def preview(output):
    references = ("ned", "cpp")
    if not all((output / name / "index.html").is_file() for name in references):
        raise SystemExit("Run make docs once to supply both API references, or use --manual-only.")
    work = output.parent / "preview"
    source = work / "source"
    result = work / "html"
    work.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=work) as tmp:
        staged = Path(tmp) / "source"
        stage_manual(staged)
        if source.exists():
            # Sphinx tracks source mtimes. Staging rewrites even unchanged
            # chapters, so preserve timestamps only for identical bytes.
            for path in staged.rglob("*"):
                old = source / path.relative_to(staged)
                if path.is_file():
                    if old.is_file() and path.read_bytes() == old.read_bytes():
                        shutil.copystat(old, path)
                    else:
                        # A restored chapter can predate the cached doctree.
                        path.touch()
            shutil.rmtree(source)
        staged.rename(source)
    status = build_manual(work, source, api=True)
    if status:
        # A cached doctree could otherwise hide a warning on the next run.
        shutil.rmtree(work / "doctrees", ignore_errors=True)
        return status
    for name in references:
        link = result / name
        if not link.is_symlink():
            link.symlink_to(output / name, target_is_directory=True)
    print(f"Preview {result / 'index.html'} (API pages from the last full build)")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--manual-only", action="store_true", help="omit API references and links")
    mode.add_argument("--preview", action="store_true",
                      help="incrementally preview manual edits with the last full build's API pages")
    args = parser.parse_args()
    output = DOC / "_build/html"
    if args.preview:
        return preview(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="miot-doc-") as tmp:
        work = Path(tmp)
        source = work / "source"
        stage_manual(source)
        result = work / "html"
        status = build_manual(work, source, api=not args.manual_only)
        if status:
            return status
        if not args.manual_only:
            inet = Path(os.environ.get("INET_ROOT", ROOT.parent / "inet-4.8.0")).resolve()
            build_api(work, result, inet)
        if output.exists():
            shutil.rmtree(output)
        shutil.move(result, output)
    print(f"Open {output / 'index.html'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
