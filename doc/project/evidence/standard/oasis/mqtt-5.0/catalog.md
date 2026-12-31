# MQTT 5.0 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

The [statement inventory](../../../conformance/mqtt5.csv) lists individual OASIS rules separately from the topics below.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="mqtt5-credentials"></a>MQTT5-CREDENTIALS | 3.1.2.8–9 | User Name and Password fields follow the CONNECT flags | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-receive-max"></a>MQTT5-RECEIVE-MAX | 3.2.2.3.3 | Receive Maximum in CONNACK cannot be zero or duplicated | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-topic-alias"></a>MQTT5-TOPIC-ALIAS | 3.3.2.3.4 | Topic Alias validity in PUBLISH | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-vbi"></a>MQTT5-VBI | 1.5.5, 2.1.4 | Minimum encoding length of Remaining Length | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connection-properties"></a>MQTT5-CONNECTION-PROPERTIES | 3.1.2.11.3–7 | CONNECT connection limit and information property wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connect-expiry"></a>MQTT5-CONNECT-EXPIRY | 3.1.2.11.2 | CONNECT Session Expiry Interval wire field | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connect-user-property"></a>MQTT5-CONNECT-USER-PROPERTY | 3.1.2.11.8 | Repeated CONNECT User Property | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connect-auth-fields"></a>MQTT5-CONNECT-AUTH-FIELDS | 3.1.2.11.9–10 | CONNECT Authentication Method and Authentication Data wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-will-properties"></a>MQTT5-WILL-PROPERTIES | 3.1.3.2.1–8 | CONNECT Will Properties wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connack-session-expiry"></a>MQTT5-CONNACK-SESSION-EXPIRY | 3.2.2.3.2 | CONNACK Session Expiry Interval wire field | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connack-max-qos"></a>MQTT5-CONNACK-MAX-QOS | 3.2.2.3.4 | CONNACK Maximum QoS range and multiplicity | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connack-retain"></a>MQTT5-CONNACK-RETAIN | 3.2.2.3.5 | CONNACK Retain Available wire field and multiplicity | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connack-max-packet"></a>MQTT5-CONNACK-MAX-PACKET | 3.2.2.3.6 | CONNACK Maximum Packet Size wire field and zero exclusion | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-connack-server-fields"></a>MQTT5-CONNACK-SERVER-FIELDS | 3.2.2.3.7–9, 3.2.2.3.11–15 | CONNACK server-assigned identifiers and capabilities | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-property-scope"></a>MQTT5-PROPERTY-SCOPE | 2.2.2.2 | Property identifier validity by packet type | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-property-length"></a>MQTT5-PROPERTY-LENGTH | 1.5.5, 2.2.2.1 | Property Length encoding and bounds | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-publish-payload-format"></a>MQTT5-PUBLISH-PAYLOAD-FORMAT | 3.3.2.3.2 | PUBLISH Payload Format Indicator wire field | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-publish-metadata"></a>MQTT5-PUBLISH-METADATA | 3.3.2.3.3, 3.3.2.3.7, 3.3.2.3.9 | PUBLISH expiry, User Property and Content Type wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-response-topic"></a>MQTT5-RESPONSE-TOPIC | 3.3.2.3.5 | PUBLISH Response Topic wire field and wildcard prohibition | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-correlation-data"></a>MQTT5-CORRELATION-DATA | 3.3.2.3.6 | PUBLISH Correlation Data wire field and multiplicity | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-alias-only"></a>MQTT5-ALIAS-ONLY | 3.3.2.1 | Topic Name omission with Topic Alias | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-publish-sub-id"></a>MQTT5-PUBLISH-SUB-ID | 1.5.5, 3.3.2.3.8 | PUBLISH Subscription Identifier range and repetition | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-subscribe-sub-id"></a>MQTT5-SUBSCRIBE-SUB-ID | 3.8.2.1.2 | SUBSCRIBE Subscription Identifier range and multiplicity | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-subscribe-options"></a>MQTT5-SUBSCRIBE-OPTIONS | 3.8.3.1 | SUBSCRIBE option octets and invalid combinations | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-unsubscribe"></a>MQTT5-UNSUBSCRIBE | 3.10.2.1.2, 3.10.3 | UNSUBSCRIBE filter list and User Property wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-suback-reasons"></a>MQTT5-SUBACK-REASONS | 2.4, 3.9.3 | SUBACK reason list wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-unsuback-reasons"></a>MQTT5-UNSUBACK-REASONS | 2.4, 3.11.3 | UNSUBACK reason list wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-ack-defaults"></a>MQTT5-ACK-DEFAULTS | 3.4.2.1, 3.5.2.1, 3.6.2.1, 3.7.2.1 | Implicit Success in compact acknowledgment packets | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-pubrec-reason"></a>MQTT5-PUBREC-REASON | 2.4, 3.5.2.1, 3.5.2.2.1 | PUBREC nondefault reason with no property block | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-pubrel-reason"></a>MQTT5-PUBREL-REASON | 2.4, 3.6.2.1, 3.6.2.2.2 | PUBREL nondefault reason and Reason String | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-disconnect-expiry"></a>MQTT5-DISCONNECT-EXPIRY | 3.14.2.1, 3.14.2.2.2, 3.14.2.2.4 | DISCONNECT reason and session properties wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-auth"></a>MQTT5-AUTH | 3.15.2.1, 3.15.2.2.2–3 | AUTH reason, method and binary data wire fields | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-disconnect-flags"></a>MQTT5-DISCONNECT-FLAGS | 3.14.1, 3.14.2.1, 3.14.2.2.1, 3.14.4 and 4.13.1 | Reserved DISCONNECT flags on an active connection | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-1.5.4-1"></a>MQTT5-1.5.4-1 | 1.5.4 | UTF-8 structure and surrogate exclusions | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-1.5.4-2"></a>MQTT5-1.5.4-2 | 1.5.4 | U+0000 exclusion | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-1.5.4-3"></a>MQTT5-1.5.4-3 | 1.5.4 | Preservation of U+FEFF | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-1.5.7-1"></a>MQTT5-1.5.7-1 | 1.5.7 | Validity of both strings in a UTF-8 String Pair | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-2.1.3-1"></a>MQTT5-2.1.3-1 | 2.1.3 | Reserved bits of fixed headers | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-send-quota"></a>MQTT5-SEND-QUOTA | §§3.3.4 and 4.9 | Limit outstanding QoS 1 and 2 publications in each direction | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-control-progress"></a>MQTT5-CONTROL-PROGRESS | §§3.3.4 and 4.9 | Process other control traffic at zero publication quota | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-resume-quota"></a>MQTT5-RESUME-QUOTA | §§3.3.1.1, 4.4 and 4.9 | Resend outstanding QoS 1 publications under the new connection limit | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-max-packet-send"></a>MQTT5-MAX-PACKET-SEND | §§3.1.2.11.4 and 3.2.2.3.6 | Respect the negotiated maximum when sending PUBLISH | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-alias-lifetime"></a>MQTT5-ALIAS-LIFETIME | §§3.1.2.11.5, 3.2.2.3.8, 3.3.2.3.4 and 3.3.4 | Bound aliases, resolve mappings and discard them on reconnect | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
| <a name="mqtt5-queued-expiry"></a>MQTT5-QUEUED-EXPIRY | §3.3.2.3.3 | Omit expired queued messages and reduce the remaining lifetime of a live message | [mqtt5](../../../../../../tests/STANDARDS.md#mqtt5) |
