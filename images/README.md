# Showing a sensor and an actuator in Qtenv

A command crosses the greenhouse network. Which host should act on it?
If the thermometer and the water valve share a host symbol, you have to
read the labels to find out. Give each host its own device icon instead.

The `miot` launcher includes this directory in the OMNeT++ image path.
Set the `i` tag in the submodule's NED display string. The first example
keeps the normal size. The second uses `is=l` to enlarge the valve.

```ned
sensor: StandardHost {
    @display("p=120,100;i=miot/temperature");
}
actuator: StandardHost {
    @display("p=320,100;i=miot/valve;is=l");
}
```

The display string changes how the node looks. The applications you
configure on the host still determine what it measures or controls.

## Choose a device

| | Sensor | Icon name | | Actuator | Icon name |
| --- | --- | --- | --- | --- | --- |
| ![Temperature](miot/temperature.png) | Temperature | `miot/temperature` | ![Light bulb](miot/bulb.png) | Light bulb | `miot/bulb` |
| ![Humidity](miot/humidity.png) | Humidity | `miot/humidity` | ![Fan](miot/fan.png) | Fan | `miot/fan` |
| ![Ambient light](miot/ambientlight.png) | Ambient light | `miot/ambientlight` | ![Valve](miot/valve.png) | Valve | `miot/valve` |
| ![Pressure](miot/pressure.png) | Pressure | `miot/pressure` | ![Motor](miot/motor.png) | Motor | `miot/motor` |
| ![Motion](miot/motion.png) | Motion | `miot/motion` | ![Rocker switch](miot/rockerswitch.png) | Rocker switch | `miot/rockerswitch` |
| ![Smoke](miot/smoke.png) | Smoke | `miot/smoke` | ![Lock](miot/lock.png) | Lock | `miot/lock` |
| ![Soil moisture](miot/soilmoisture.png) | Soil moisture | `miot/soilmoisture` | ![Beacon](miot/beacon.png) | Beacon | `miot/beacon` |
| ![Camera](miot/camera.png) | Camera | `miot/camera` | ![Smart plug](miot/smartplug.png) | Smart plug | `miot/smartplug` |

The default icon is 40 × 40 pixels. Add `is=vs` for 16 pixels, `is=s` for 24,
`is=l` for 60 or `is=vl` for 100. OMNeT++ selects the corresponding transparent
PNG automatically.

## Network equipment

The showcase networks use the same artwork as the manual. These icons are
available in the five sizes above.

| ![Broker](miot/broker.png) | ![Display](miot/display.png) | ![Gateway](miot/gateway.png) | ![Radio](miot/radio.png) | ![Router](miot/router.png) | ![Switch](miot/switch.png) |
| --- | --- | --- | --- | --- | --- |
| `miot/broker` | `miot/display` | `miot/gateway` | `miot/radio` | `miot/router` | `miot/switch` |

Edit the original SVGs in [doc/src/icons](../doc/src/icons). To refresh an
icon, render it at each size from the repository root. For example, use
`rsvg-convert -w 60 -h 60 doc/src/icons/broker.svg -o images/miot/broker_l.png`
for the large broker.

## Rendering icons without a desktop

For an automated Qtenv capture on Linux with Qt 6, check whether Qt
provides its offscreen platform plugin.

```bash
test -r "$(qtpaths6 --plugin-dir)/platforms/libqoffscreen.so" && echo "Offscreen plugin found"
```

If `qtpaths6` belongs to the Qt installation used by Qtenv and the plugin
is available, prefix the capture command with `QT_QPA_PLATFORM=offscreen`.
Qt can then draw the network without an X server. Your capture script
still has to start the run, save the image and exit. Leave the variable
unset for an interactive session.
