// SPDX-License-Identifier: LGPL-3.0-or-later

//
// @titlepage
//
// <h1>MIoT modules and messages</h1>
//
// A client reads a temperature twice. Why does the first read take
// longer? Start in the network, find the application on the client
// host and compare its request timer with the transport's setup time.
//
// <h2>Follow a read</h2>
//
// In <a href="miot.examples.lowpan.LowpanNetwork.html">LowpanNetwork</a>,
// the AssociatedGateway configuration in secure.ini selects a
// <a href="miot.applications.coapdtls.CoapDtlsClient.html">CoapDtlsClient</a>.
// Expand the compound application. Its coap child records requestLatency.
// Its dtls child records establishmentTime. The first read includes
// establishment. The second can reuse the association.
//
// <h2>Find the receiving application</h2>
//
// In the same network a sensor publishes four bytes. Follow the
// <a href="miot.applications.mqttsn.MqttSnGateway.html">MqttSnGateway</a>
// to the broker on node 1. Find deliveredMessages and deliveredBytes
// on the subscribing <a href="miot.applications.mqtt.MqttClient.html">MqttClient</a>.
// Both statistics use the same packet delivery signal.
//
// <h2>Inspect the radio link</h2>
//
// Open <a href="miot.linklayer.ieee802154.Ieee802154StandardInterface.html">Ieee802154StandardInterface</a>
// to see where the MAC, radio and optional adaptation layer connect.
// The diagram includes optional submodules. Check the conditions and
// parameter values before counting instances in a run.
//
// See the <a href="../users-guide/ch-reading-results.html">results walkthrough</a>
// for the commands and the <a href="../cpp/index.html">C++ reference</a>
// for the methods that emit the signals.

package miot;
