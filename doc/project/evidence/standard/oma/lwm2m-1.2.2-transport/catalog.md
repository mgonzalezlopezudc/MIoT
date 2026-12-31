# LwM2M 1.2.2 Transport · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="lwm2m122-register"></a>LWM2M122-REGISTER | Core §6.2.1 and Transport §6.4.3 | The UDP client registers by POST to /rd with version 1.2, lifetime, binding and object links. | [lwm2m122](../../../../../../tests/STANDARDS.md#lwm2m122) |
| <a name="lwm2m122-created"></a>LWM2M122-CREATED | Transport §§6.4.3 and 6.7 | The server acknowledges registration with Created and returns a location. | [lwm2m122](../../../../../../tests/STANDARDS.md#lwm2m122) |
| <a name="lwm2m122-update"></a>LWM2M122-UPDATE | Core §6.2.2 and Transport §6.4.3 | The client posts a registration update to the location assigned by the manager. | [lwm2m122](../../../../../../tests/STANDARDS.md#lwm2m122) |
| <a name="lwm2m122-read"></a>LWM2M122-READ | Core §6.3.1 and Transport §§6.4.4 and 6.8.1 | The server issues GET for two individually addressed Device resources. | [lwm2m122](../../../../../../tests/STANDARDS.md#lwm2m122) |
| <a name="lwm2m122-content"></a>LWM2M122-CONTENT | Transport §§6.4.4 and 6.7 and RFC 7252 §§4.2 and 5.3.1 | A Read of an available resource returns matching Content. | [lwm2m122](../../../../../../tests/STANDARDS.md#lwm2m122) |
| <a name="lwm2m122-absent"></a>LWM2M122-ABSENT | Transport §§6.4.4 and 6.7 and RFC 7252 §§4.2 and 5.3.1 | A Read of an absent resource returns matching Not Found. | [lwm2m122](../../../../../../tests/STANDARDS.md#lwm2m122) |
