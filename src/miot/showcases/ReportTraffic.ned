// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases;

simple ReportSource
{
    parameters:
        int payloadBytes @unit(B) = default(40B);
        int reports = default(3);
        double startTime @unit(s) = default(1ms);
        double interval @unit(s) = default(500ms);
    gates:
        output out;
}

simple ReportCollector
{
    parameters:
        @signal[reportDelay](type=simtime_t);
        @statistic[reportDelay](record=vector,stats; unit=s);
    gates:
        input in;
}
