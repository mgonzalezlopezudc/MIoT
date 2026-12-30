"""Space out optional components that opp_neddoc draws simultaneously."""
import re
import shutil


def position(path, **coordinates):
    """Change display coordinates only in the temporary NED projects."""
    text = path.read_text()
    # Display strings may contain ${...} expressions inside a submodule body.
    body_pattern = r'\{(?:[^{}]|\$\{[^{}]*\})*\}'
    for name, (x, y) in coordinates.items():
        display = f'@display("p={x},{y}");'
        pattern = rf'(^ +{name}(?:\[.*?\])?: [^;{{\n]+)(;|{body_pattern})'

        def place(match):
            body = match[2]
            if body == ";":
                body = "{ " + display + " }"
            elif '@display("p=' in body:
                body = re.sub(r'@display\("p=[^;"]+', f'@display("p={x},{y}', body)
            else:
                body = body[:-1] + display + " }"
            return match[1] + body

        text, count = re.subn(pattern, place, text, flags=re.MULTILINE)
        if count != 1:
            raise ValueError(f"Expected one submodule named {name} in {path}")
    path.write_text(text)


def showcase(path, *, vector_icon=None, **coordinates):
    """Use a compact schematic for NED types with a separate live Qtenv canvas."""
    text = path.read_text()
    # The IDE shows one icon per vector, plus every optional setup module.
    # A pitch or a river sized for the running model would be out of place.
    if coordinates:
        text = re.sub(r'^ +@(?:figure\[.*|display\("bgb=.*)\n', '', text, flags=re.MULTILINE)
    if vector_icon:
        text = re.sub(r'i=\$\{index [^}]*\}', f'i={vector_icon}', text)
    # The IDE cannot resolve display parameters. Render their default icons.
    for name, icon in re.findall(r'string (\w+Icon) = default\("([^"]+)"\);', text):
        text = text.replace(f'i=${name}', f'i={icon}')
        text = re.sub(r'i=\$\{[^}]*parent\.' + name + r'\}', f'i={icon}', text)
    path.write_text(text)
    if coordinates:
        position(path, **coordinates)


def arrange(inet, miot):
    # The IDE renders the full vector expression even when the vector is empty.
    position(inet / "networks/base/NetworkBase.ned", pcapRecorder=(145, 55),
             visualizer=(145, 130), configurator=(145, 205), moduleDump=(145, 280))
    position(inet / "networks/base/WiredNetworkBase.ned", macForwardingTableConfigurator=(145, 355))
    position(inet / "networklayer/common/NetworkInterface.ned", pcapRecorder=(145, 75), clock=(145, 180))
    position(inet / "linklayer/ieee802154/Ieee802154NarrowbandInterface.ned",
             queue=(330, 75), mac=(475, 75), radio=(475, 180))

    examples = miot / "examples"
    showcase(examples / "dtls/DtlsNetwork.ned", client=(340, 200), server=(575, 200))
    position(examples / "dtls/DtlsScenarioNetwork.ned", scenarioManager=(455, 80))
    showcase(examples / "coap/CoapNetwork.ned")
    showcase(examples / "dtls/DtlsRoutedNetwork.ned", client=(325, 200), router=(465, 200), server=(605, 200))
    showcase(examples / "mqtt/MqttNetwork.ned", publisher=(345, 95), subscriber=(345, 270),
             switch=(490, 180), broker=(620, 180), scenarioManager=(490, 350))
    showcase(examples / "mqttsn/MqttSnNetwork.ned", sensor=(340, 95), gateway=(340, 270),
             switch=(480, 180), broker=(620, 95), observer=(620, 270), scenarioManager=(480, 350))
    showcase(examples / "mqttsn/MqttSnWirelessNetwork.ned", sensor=(335, 65), gateway=(335, 245),
             radioMedium=(465, 155), broker=(600, 65), observer=(600, 245))
    showcase(examples / "lowpan/LowpanRouteNetwork.ned", vector_icon="miot/radio",
             mediumLeft=(100, 65), mediumRight=(415, 65),
             domainLeft=(100, 180), domainRight=(415, 180), node=(260, 180), configurator=(260, 65))
    showcase(examples / "lowpan/LowpanNetwork.ned", radioMedium=(90, 60), domain=(325, 60),
             node=(90, 170), management=(325, 170))
    showcase(examples / "wireless/ieee802154managed/ManagedPan.ned")

    applications = miot / "showcases/applications"
    showcase(applications / "CityNetwork.ned", publisher=(415, 105), switch=(620, 105),
             scenarioManager=(400, 310), broker=(810, 105), subscriber=(810, 295))
    showcase(applications / "stadium/Stadium.ned", control=(350, 110), switch=(575, 110),
             broker=(795, 110), wristband=(390, 255))
    showcase(applications / "river/RiverNetwork.ned", gauge=(350, 105), switch=(535, 105),
             broker=(705, 105), dashboard=(705, 295))
    showcase(applications / "fire/FireNetwork.ned", radioMedium=(85, 65), domain=(290, 65),
             sensor=(85, 200), gateway=(290, 200))
    showcase(applications / "drone/DroneNetwork.ned", radioMedium=(370, 75),
             drone=(550, 170), sensor=(370, 285), scene=(550, 285))

    tests = miot / "tests/networks"
    position(tests / "mqtt/MqttTestNetwork.ned", publisher=(345, 85), subscriber=(345, 205),
             observer=(345, 325), switch=(490, 205), broker=(620, 205))
    showcase(tests / "mqttsn/MqttSnTestNetwork.ned", sensor=(350, 85), secondSensor=(350, 205),
             observer=(350, 325), switch=(490, 205), gateway=(630, 85), alternative=(630, 205), broker=(630, 325))

    link = miot / "src/miot/linklayer"
    position(link / "lowpan/Ieee802154LowpanInterface.ned", lowpan=(355, 65), boundary=(355, 205),
             queue=(460, 110), mac=(565, 205), radio=(565, 325))
    showcase(link / "ieee802154/Ieee802154StandardInterface.ned", lowpan=(340, 65), boundary=(340, 210),
             queue=(440, 140), bridge=(540, 210), adapter=(675, 210), mac=(675, 340),
             access=(110, 340), slottedAccess=(255, 340), superframeController=(470, 340),
             phy=(520, 460), radio=(675, 460))


def use_diagram(page, layout):
    """Transfer the image and hit boxes, preserving the original NED in tooltips and listings."""
    image = page.stem + "-type.png"
    if not (layout / image).is_file():
        return
    diagram = re.compile(r'<img [^>]+usemap="#type-diagram".*?</map>', re.DOTALL)
    sizes = re.compile(r'(?:width|height|coords)="[\d,-]+"')
    text = page.read_text()
    original = diagram.search(text)
    if not original:
        return
    # A simple type has just an icon and a label. The IDE adds a self-link
    # below the image, at the offset used for the first child of a compound.
    if original[0].count("<area ") == 1 and f'href="{page.name}" title=""' in original[0]:
        label = page.stem.split(".")[-1]
        icon = original[0].split(' ismap=')[0] + f' alt="{label}"/>'
        page.write_text(text[:original.start()] + icon + text[original.end():])
        return
    updated = diagram.search((layout / page.name).read_text())
    # Each tooltip starts with the submodule name and type, followed by its source.
    titles = re.compile(r'<area [^>]*?title="([^"\n]+)')
    if not updated or titles.findall(original[0]) != titles.findall(updated[0]):
        raise ValueError(f"Unexpected diagram map in {page.name}")
    values = iter(sizes.findall(updated[0]))
    replacement = sizes.sub(lambda _: next(values), original[0])
    page.write_text(text[:original.start()] + replacement + text[original.end():])
    shutil.copyfile(layout / image, page.parent / image)
