# Compare measured-current profiles on a common uplink workload

At 2 s, a sensor offers one 16-byte reading that must reach its application peer within 250 ms. Each seed-0 run starts at 0 s and ends at 6 s, leaving time for link-layer activity after the delivery. Compare each reading run against a control that keeps the link behavior and removes the reading. The common energy boundary is the transmitting sensor. The parent, subscriber or receiving 6TiSCH node has a separate meter. The LoRaWAN meter covers the RF module at the end device and excludes both gateways and the network server.

| Configuration | Reading path | Activity in the empty control |
| --- | --- | --- |
| [Thread](thread.ini) | Attached child sends a UDP datagram to its parent over a single 802.15.4 hop. The child polls at 1 s intervals. A listening child runs the same workload in a separate pair of cases. | Attach and maintain the child. In the sleepy-child case, send periodic empty polls. |
| [BLE](ble.ini) | The initiating sensor sends a GATT notification to the advertising subscriber over LE 1M. Its first advertisement aligns production at the end of connection event 66 with the common offer time. | Connect and subscribe, then maintain the 30 ms connection without a notification. |
| [LoRaWAN](lorawan.ini) | An already provisioned Class A device sends an unconfirmed DR5 uplink at +16 dBm to the application behind the two gateways. The server sends no downlink, so the end device opens both receive windows. | Leave the provisioned end device asleep. |
| [6TiSCH](sixtisch.ini) | A two-node 2.4 GHz link uses the shared hopping schedule. The synchronized source sends one UDP datagram to its sink. | Synchronize and listen at the shared cells. The third node's traffic starts after the observation interval. |

The 6 s totals include setup costs that differ between the fixtures. The 2–6 s totals show the same interval starting at the offer, after Thread attachment, BLE subscription and initial synchronization. The paired difference subtracts the matching empty run from the 6 s total. It measures the change from adding work to that specific scenario, including any resulting changes in radio activity. Payloads have the same size, while protocol headers, control traffic, physical range and device boundaries differ. The measurements therefore support comparisons between these configurations and an exploration of which costs dominate each one.

For a longer comparison, the [empty Thread poll study](thread-poll.md)
integrates 60 complete cycles per seed and compares the radio charge
above sleep with Nordic's published measurement on the nRF52840 DK.

## Current sources and state mapping

The model holds the input voltage fixed. It converts a measured current to input power by multiplying the two quantities. For example, 69 mA at 3.3 V gives 227.7 mW, so a 66.816 ms LoRaWAN transmission costs 15.214 mJ. The configured +16 dBm is the radiated power setting and plays a different role.

All currents in this table are in mA. The headings refer to simulator states. `RX idle` also covers channel busy. Values marked **D** are typical datasheet currents. Other values come from the cited measurements. The mapping from a measured operating condition to a simulator state is an assumption even when the underlying current was measured.

| Profile | V | Radio off or asleep | Switching | RX idle / receiving | TX idle / transmitting |
| --- | ---: | ---: | ---: | ---: | ---: |
| Thread nRF52840 DK | 3.0 | 0.00265 | 6.53 **D** | 6.53 / 6.53 **D** | 6.40 / 6.40 **D** |
| BLE CC2541 Keyfob | 3.0 nominal | 0.001 | 7.4 | 17.5 / 17.5 | 11.0 / 17.5 |
| LoRaWAN RF-LORA-868-SO (SX1272) | 3.3 | 0.001 | 5.0 | 10.0 / 10.0 | 5.7 / 69.0 |
| 6TiSCH OpenMote-CC2538 | 3.0 | 0.00156 | 13.97 | 31.14 / 26.94 | 13.97 / 31.47 |

- **Thread.** Nordic measured a v2.0.2 nRF52840 DK on channel 11 at 3.0 V and 0 dBm using its Power Profiler Kit II. Ten runs of the sleepy child with 1 s polling and no data from the parent averaged 2.65 µA asleep and 17.63 µC per poll. The latter includes preparation and processing. The simulation uses channel 15 and the specification's typical 250 kb/s HFXO/DC/DC active currents. It maps switching to receive draw and transmitter idle to transmit draw. The same profile serves the parent for a link-level estimate. [Nordic SED measurements, setup and results](https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/analyzing-power-consumption-in-thread-sleepy-end-devices), [nRF52840 product specification v1.9, §5.2.1.5](https://docs-be.nordicsemi.com/bundle/nRF52840_PS_v1.9/raw/resource/enus/nRF52840_PS_v1.9.pdf#page=77).
- **BLE.** TI recorded connected CC2541 peripheral waveforms with a 10 Ω shunt, a regulated supply and BLE stack 1.2. The example uses the measured TX/RX plateaus, the RX-to-TX and pre-RX values for simulated switching and TX idle, and the measured PM2 current whenever the simulated radio is off. The bench supply voltage and RF power setting of that capture are unspecified. The simulation uses a nominal 3 V, LE 1M and 0 dBm. It applies the peripheral profile to both roles. The controller represents turnaround and retune gaps as off, so the estimate charges the PM2 draw during these gaps. It omits the measured preprocessing and wakeup/sleep transitions when the radio trace has no corresponding state. [TI AN092 rev. A, §4 and §5.3–5.4](https://www.ti.com/lit/an/swra347a/swra347a.pdf).
- **LoRaWAN.** Finnegan, Brown and Farrell measured the RF module alone, using a Keithley 2000, a spectrum analyzer and a modified LMIC stack. Their defaults were 3.3 V, 22 °C, the 868 MHz band, DR0, 4/5 coding and an eight-symbol preamble. The profile uses PA_BOOST at the measured +16 dBm for TX, the 125 kHz LNA-boost-off measurement for both receive windows, the RX synthesizer for switching and the TX synthesizer for TX idle. Applying DR0 current to DR5 at the same bandwidth is an approximation. The source reports 69 ± 0.526 mA for TX and 10 ± 0.015 mA for RX. These figures describe the bench measurements and give no interval for the complete MIoT transaction. [Finnegan et al. (2018), §III, Tables I and III–V](https://mural.maynoothuniversity.ie/id/eprint/13333/1/RF_electronic%20engineering_modeling.pdf#page=3).
- **6TiSCH.** Daneels et al. used a Keysight N6705B to power the 2.4 GHz OpenMote-CC2538 running OpenWSN. The TX row uses the measured 0 dBm setting. The state mapping uses the active-CPU column for TX, RX and listening, and its radio-off row for switching and TX idle. It uses separately measured PM2 draw with the radio off between activities. Listen and RX were distinct measurements and retain their distinct draws. The source's per-slot verification covers OpenWSN's timings and CPU activity, while the simulator here uses its own timings and a single CPU-state assumption per radio state. [Daneels et al. (2018), §4.1 and §4.3.1, Table 15](https://www.mdpi.com/1424-8220/18/2/437#sec4dot3dot1).

These profiles account for different rails. The OpenMote data include the CPU according to the state mapping, the BLE plateaus include the connected test board's activity, the Thread profile mixes a measured sleep floor with typical active radio-mode current, and LoRaWAN covers the transceiver module only. Calculation uncertainty also comes from mapping hardware activity to simulator states and from protocol, channel and firmware differences. The reported ± values characterize uncertainty under the source’s own conditions. A whole-device budget needs additional measurements of the target device over its own workload.

## Reproduce the comparison

From the repository root with a release build, run the checker.

```bash
source setenv
python3 tests/check-energy-calibration.py --mode release
```

The checker prints the output directory and retains the logs, scalar and vector files. `runs.csv` reports energy for each metered role, full and post-offer energy, application outcomes and sensor joules per delivered and per timely reading. Blank ratios denote a zero denominator. `states.csv` gives time in each radio state and its power, and `sensitivity.csv` applies half and double RX or TX power independently to the same recorded activity. The Thread and 6TiSCH runs also exchange their electrical profiles without altering the schedules. These are sensitivity cases, with no change to physical RF settings or service outcomes.

The analysis requires a normal 6 s finish and matching result identifiers. Every positive-length interval must agree across the radio-mode/substate trace, the consumer power and ideal storage load. It keeps the final state until the explicit end time and uses exact timestamps for the deadline. The checker repeats each reading case without its energy consumer and storage and compares recorded radio states and packet observations. The stock energy consumer and ideal storage account for the same electrical load, so the budget counts that energy once.

## Results for seed 0

Every reading reached its destination before the 250 ms deadline, so each loaded sensor's six-second total is also its modeled energy per timely reading. None of the empty controls produced or delivered a reading.

| Reading configuration | Delivery latency (ms) | Sensor 0–6 s (mJ) | Sensor 2–6 s (mJ) | Sensor above empty (mJ) | Local peer 0–6 s (mJ) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Thread, sleepy child | 5.024 | 35.221 | 0.244 | 0.055 | 117.448 |
| Thread, listening child | 3.552 | 117.478 | 78.352 | −0.008 | 117.487 |
| BLE notification | 29.064 | 13.045 | 8.111 | 0.000 | 11.772 |
| LoRaWAN DR5 | 101.816 | 24.319 | 24.312 | 24.299 | Unmetered |
| 6TiSCH, shared hopping | 46.288 | 7.727 | 5.127 | 0.176 | 7.681 |

Thread attachment accounts for most of the sleepy sender's six-second energy. After the offer, the listening parent still draws about 78 mJ while the sleepy child draws 0.244 mJ. In the empty sleepy run, the profile gives **11.69 µC per poll above the sleep baseline**, averaged over complete one-second intervals from the second poll onward. Nordic measured 17.63 µC per empty poll in its separate hardware experiment. The model's estimate is about 34% lower. Firmware preparation, startup and processing costs are only represented where a modeled radio state carries them, and the two studies use different protocol implementations and channel settings. Using state currents with MIoT’s timing therefore gives a device-informed estimate, with an observable gap against this particular hardware reference. [Nordic SED measurements, device setup and results](https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/analyzing-power-consumption-in-thread-sleepy-end-devices).

The small negative difference for the listening Thread sensor reflects time that would have been spent in the receiver being replaced by TX or gaps, which have lower draw in this mapping. BLE illustrates a similar effect. The notification extends sensor TX by 184 µs and shortens idle RX by 184 µs, and both states draw 52.5 mW. Doubling BLE TX draw on the same recorded activity raises the difference from zero to 9.66 µJ. This sensitivity calculation leaves the delivery outcome unchanged.

The LoRaWAN device transmits for 66.816 ms and listens for 10.192 ms in RX1 and 264.144 ms in RX2. The TX interval uses 15.214 mJ and the two empty windows use 9.053 mJ. Halving or doubling only RX power gives 19.792 or 33.372 mJ for the six-second run. The two empty windows matter even though the application had already received the uplink.

The 6TiSCH sensor uses 7.727 mJ with the OpenMote profile and 1.689 mJ with the nRF52840 profile applied to the identical state timings. Applying the OpenMote profile to the sleepy Thread trace gives 167.695 mJ over the full interval and 1.021 mJ after the offer, compared with 35.221 and 0.244 mJ under the nRF52840 profile. The profile exchange illustrates the effect of electrical assumptions separately from the times spent listening, receiving and transmitting.
