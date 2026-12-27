# SPDX-License-Identifier: LGPL-3.0-or-later
"""Generate offline client vectors with Eclipse Paho MQTT Python 2.1.0."""

from importlib.metadata import version

from paho.mqtt import client as mqtt
from paho.mqtt.packettypes import PacketTypes
from paho.mqtt.properties import Properties
from paho.mqtt.reasoncodes import ReasonCode
from paho.mqtt.subscribeoptions import SubscribeOptions


def properties(packet_type, **fields):
    result = Properties(packet_type)
    for name, value in fields.items():
        setattr(result, name, value)
    return result


class OfflineClient(mqtt.Client):
    """Stop at Paho's transmit queue, after packet formation."""

    def __init__(self, protocol):
        super().__init__(mqtt.CallbackAPIVersion.VERSION2, "peer", protocol=protocol)
        self.wire = []

    def _packet_queue(self, command, packet, mid, qos, info=None):
        self.wire.append(bytes(packet))
        return mqtt.MQTT_ERR_SUCCESS

    def close_offline(self):
        self._sock = None


def vectors(level):
    peer = OfflineClient(mqtt.MQTTv5 if level == 5 else mqtt.MQTTv311)
    pairs = [("site", "west"), ("site", "east")]
    try:
        peer.username_pw_set("field", b"\x00\xff")
        if level == 5:
            peer.connect_async(
                "unused",
                clean_start=False,
                properties=properties(
                    PacketTypes.CONNECT,
                    SessionExpiryInterval=0x01020304,
                    ReceiveMaximum=65535,
                    MaximumPacketSize=0x0100FFFF,
                    TopicAliasMaximum=0,
                    RequestResponseInformation=1,
                    RequestProblemInformation=0,
                    UserProperty=pairs,
                    AuthenticationMethod="token",
                    AuthenticationData=b"\x00\xe7",
                ),
            )
            peer.will_set(
                "last/é",
                b"\x00\xff",
                qos=2,
                retain=True,
                properties=properties(
                    PacketTypes.WILLMESSAGE,
                    WillDelayInterval=0x0102,
                    PayloadFormatIndicator=0,
                    MessageExpiryInterval=0x00010203,
                    ContentType="application/data",
                    ResponseTopic="reply",
                    CorrelationData=b"\x01\x00\xff",
                    UserProperty=pairs[::-1],
                ),
            )
        else:
            peer.connect_async("unused")
            peer.will_set("last/é", b"\x00\xff", qos=2, retain=True)
        peer._sock = object()  # Select the code paths used once transport is present.
        if not (peer._send_connect(0x0203) == mqtt.MQTT_ERR_SUCCESS):
            raise RuntimeError("Paho packet generation failed")
        if level == 5:
            publish_properties = properties(
                PacketTypes.PUBLISH,
                PayloadFormatIndicator=0,
                MessageExpiryInterval=0,
                TopicAlias=65535,
                ResponseTopic="resp/é",
                CorrelationData=b"\x00\xfe",
                UserProperty=pairs,
                ContentType="binary",
            )
            if not (
                peer.publish("a/é", b"\x00\xff", qos=1, retain=True, properties=publish_properties).rc
                == mqtt.MQTT_ERR_SUCCESS
            ):
                raise RuntimeError("Paho packet generation failed")
            if not (
                peer.publish("", b"\xaa", properties=properties(PacketTypes.PUBLISH, TopicAlias=65535)).rc == 0
            ):
                raise RuntimeError("Paho packet generation failed")
            if not (
                peer.publish(
                    "v",
                    b"\x7e",
                    properties=properties(PacketTypes.PUBLISH, UserProperty=[("n", "z" * 122)]),
                ).rc
                == mqtt.MQTT_ERR_SUCCESS
            ):
                raise RuntimeError("Paho packet generation failed")
            sub = peer.subscribe(
                [
                    ("a/+", SubscribeOptions(qos=1, noLocal=True, retainAsPublished=True, retainHandling=2)),
                    ("b/#", SubscribeOptions(qos=2, retainHandling=1)),
                ],
                properties=properties(
                    PacketTypes.SUBSCRIBE, SubscriptionIdentifier=268435455, UserProperty=pairs
                ),
            )
            unsub = peer.unsubscribe(
                ["b/#", "a/+"], properties=properties(PacketTypes.UNSUBSCRIBE, UserProperty=pairs)
            )
        else:
            if not (peer.publish("a/é", b"\x00\xff", qos=1, retain=True).rc == mqtt.MQTT_ERR_SUCCESS):
                raise RuntimeError("Paho packet generation failed")
            sub = peer.subscribe([("a/+", 1), ("b/#", 2)])
            unsub = peer.unsubscribe(["b/#", "a/+"])
        if not (sub[0] == unsub[0] == mqtt.MQTT_ERR_SUCCESS):
            raise RuntimeError("Paho packet generation failed")
        for send_ack in (peer._send_puback, peer._send_pubrec, peer._send_pubrel, peer._send_pubcomp):
            if not (send_ack(0xABCD) == mqtt.MQTT_ERR_SUCCESS):
                raise RuntimeError("Paho packet generation failed")
        if not (peer._send_pingreq() == mqtt.MQTT_ERR_SUCCESS):
            raise RuntimeError("Paho packet generation failed")
        if level == 5:
            if not (
                peer.disconnect(
                    ReasonCode(PacketTypes.DISCONNECT, "Disconnect with will message"),
                    properties(PacketTypes.DISCONNECT, SessionExpiryInterval=0, UserProperty=pairs),
                )
                == mqtt.MQTT_ERR_SUCCESS
            ):
                raise RuntimeError("Paho packet generation failed")
        else:
            if not (peer.disconnect() == mqtt.MQTT_ERR_SUCCESS):
                raise RuntimeError("Paho packet generation failed")
        names = ["connect", "publish"] + (["alias", "large_properties"] if level == 5 else [])
        names += ["subscribe", "unsubscribe", "puback", "pubrec", "pubrel", "pubcomp", "ping", "disconnect"]
        return dict(zip(names, peer.wire, strict=True))
    finally:
        peer.close_offline()


if __name__ == "__main__":
    if not (version("paho-mqtt") == "2.1.0"):
        raise RuntimeError("Expected paho-mqtt 2.1.0")
    for level in (5, 4):
        for name, value in vectors(level).items():
            print(f'{name}{level:1} "{value.hex(" ")}"')
