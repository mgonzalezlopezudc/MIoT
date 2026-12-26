# SenML CBOR sensor records

Include `miot/applications/lwm2m/Senml.h`. The two functions exchange a
map from complete sensor names to typed values. For example, an integer
reading can be encoded as follows.

```cpp
using namespace inet::lwm2m;
Bytes body = encodeSenml({{"s1/32769/0/1", {Resource::INTEGER, "14"}}});
Records readings;
if (!decodeSenml(body, readings))
    throw omnetpp::cRuntimeError("Invalid sensor pack");
```

This bounded [RFC 8428](https://www.rfc-editor.org/rfc/rfc8428.html)
profile uses the name alphabet in §4.5.1 and CBOR labels in Table 1 and
§6. The complete name must start with an ASCII letter or digit.
`SENML` is the CoAP Content-Format 112 from Table 8.
A pack has a nonempty definite array of two-entry maps, each with a
unique full name and one value. Supported values are canonical decimal
integers from zero through 2147483647, printable ASCII text, booleans
represented as "0" and "1", and arbitrary binary strings.
Invalid encoder inputs throw. On decode failure the destination is unchanged.

Base fields, extensions, repeated names, floating point, general UTF-8,
streaming and endpoint registration are outside this subset. The
[direct test](../../../../tests/unit/SenmlCbor_1.test) compares literal
wire bytes and checks rejection paths in both build modes.
