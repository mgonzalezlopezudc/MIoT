# RP002-1.0.4 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rp002-1.0.4) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rp002-1.0.4-downlink"></a>rp002-1.0.4-downlink | 2.4.7, Table 14 | Format | Network schedules RX1 on the default channel plan | Use the preceding uplink frequency and the downstream rate corresponding to that uplink and the configured offset. |
| <a name="rp002-1.0.4-channels"></a>rp002-1.0.4-channels | 2.4.2, Table 6 | Required | EU863–870 end device initializes its channel plan | Support the first three channels at 868.1, 868.3 and 868.5 MHz for DR0–DR5. |
| <a name="rp002-1.0.4-capacity"></a>rp002-1.0.4-capacity | 2.4.2 | Required | End device maintains its channel plan | Store frequency and usable rate information for at least 24 channels. |
| <a name="rp002-1.0.4-gateway"></a>rp002-1.0.4-gateway | 2.4.2 | Required | Network gateway listens in EU863–870 | Listen on at least one of the three default channels. |
| <a name="rp002-1.0.4-rates"></a>rp002-1.0.4-rates | 2.4.3, Table 8 | Required | Device selects a regional rate option | Support DR0–5, DR0–7 or DR0–11. The minimum set maps SF12 through SF7 to 125 kHz. |
| <a name="rp002-1.0.4-offset"></a>rp002-1.0.4-offset | 2.4.7 | Format | Device interprets RX1DROffset | Use offsets 0 through 5. Values 6 and 7 are reserved. |
| <a name="rp002-1.0.4-mapping"></a>rp002-1.0.4-mapping | 2.4.7, Table 14 | Format | Peers determine RX1 rate after a DR0–DR5 uplink | For this subset subtract the offset with a floor at DR0. Higher regional modes require their own table rows. |
| <a name="rp002-1.0.4-rx1"></a>rp002-1.0.4-rx1 | 2.4.7 | Default | Device opens RX1 without a channel override | Listen on the frequency used for the preceding uplink. |
| <a name="rp002-1.0.4-rx2"></a>rp002-1.0.4-rx2 | 2.4.7 | Default | Device opens RX2 before any override | Use 869.525 MHz and DR0 at 125 kHz. |
