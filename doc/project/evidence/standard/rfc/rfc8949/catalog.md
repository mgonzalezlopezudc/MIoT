# RFC 8949 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc8949) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc8949-argument"></a>rfc8949-argument | 3, 3.1 | Format | Encoding an unsigned integer or a definite string length | Additional information below 24 gives the argument directly. Values 24 through 27 select 1, 2, 4 or 8 following bytes in network order. |
| <a name="rfc8949-strings"></a>rfc8949-strings | 3.1 | Format | Encoding a definite byte string or text string | Major type 2 carries bytes and type 3 carries UTF-8 text. Both lengths count bytes. |
| <a name="rfc8949-containers"></a>rfc8949-containers | 3.1 | Format | Encoding definite arrays and maps | Major type 4 counts array items. Major type 5 counts key and value pairs with each key immediately followed by its value. |
| <a name="rfc8949-incomplete"></a>rfc8949-incomplete | 3, 3.1 | Required | Decoding a final input with fewer bytes or items than a definite length declares | Do not return a decoded item for malformed input. |
