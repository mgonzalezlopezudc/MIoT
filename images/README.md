# MIoT device icons

Set the `i` tag in a NED submodule's display string to one of the names below.
The `miot` launcher includes this `images` directory in the OMNeT++ image path.

```ned
sensor: StandardHost {
    @display("p=120,100;i=miot/temperature");
}
actuator: StandardHost {
    @display("p=320,100;i=miot/valve;is=l");
}
```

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
