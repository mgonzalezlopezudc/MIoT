# Showing a sensor and an actuator in Qtenv

In a greenhouse network, a thermometer reads the temperature and a valve
controls the water supply. A pair of identical host symbols makes it hard
to follow a command. Give each host the icon of the device it represents.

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
