# Review 70 · SCHC device interface identifiers

**Rule 30 produced the device interface identifier (IID) in RFC 9011
Figure 6 in both directions.** The [fixture](../../../unit/SchcSessionIid.test)
passed in debug and release. This adds one [direct example](requirements.csv)
to the register. At this review, 608 of 632 topics had direct examples.

## What the example establishes

[RFC 9011 §5.3](../../../../doc/project/evidence/standard/rfc/rfc9011/catalog.md#rfc9011-support)
requires support for computing the IID and recommends using that
computation. Figure 6 supplies an eight-byte device identifier (DevEUI)
and a 16-byte application session key (AppSKey). The expected IID is
the first eight bytes of the AES-128 CMAC, `4e822d9775b26499`.
The fixture checks exactly one matching device field per direction.
The device is the source on the uplink and the destination on the return
path, so the field changes position.

The [other three checks](claims.csv) for this fixture cover local behavior.
Changing the last bit of each input separately gives two more reference
values. The default rule retains IID 1. Two fixed IPv6/UDP datagrams
encode on port 30 and decode byte for byte. With a different key the
encoder returns the original packet on port 22, while the decoder rejects
the port 30 residue. The API also rejects lengths one byte above and
below each input width.

## Live echo

The [example](../../../../examples/schc/README.md#derive-the-device-address-for-one-session)
uses the same device address at both ends of a Class A exchange. In
[each build](echo.csv), seed 0 produced one delivery of the 12-byte
reading to each UDP socket by 8 s. The uplink carried the two-byte
checksum `4e64` and the reading on port 30. Changing only the server
sink's AppSKey to end in `ba` instead of `bb` preserved that uplink.
The sink reported an invalid SCHC packet and both delivery counts
were zero through 8 s.

The run uses one provisioned pair. It does not exercise a join, key
renewal or context distribution. Static addresses remain available
when both peers provision matching rules. Device multicast No-ACK
reception is a separate open requirement under §5.6.3.

## Reproduction and build checks

The [checks](checks.csv) used OMNeT++ 6.5.0 and INET 4.8.0 with a source
export of `212e6413` plus the SCHC changes, the OpenSSL 3 link option
and the IEEE 802.15.4 queue constructor change. The [input hashes](inputs.sha256)
identify the model, test and review files. The Makefile hash identifies
the workflow review snapshot. Its extra MQTT and RPL test targets were
outside these runs.

The [hosted build](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/53031479098)
at that revision stopped in both modes while constructing the optional
pending-transaction index. Clang 18 with libstdc++ 14 reproduced the
error locally and accepted the explicit constructor. Both pending-queue
fixtures passed in both local builds.

The [independent reviews](reviews.csv) cover the fixture, the register
and the [workflow](../../../../.github/workflows/verification.yml).
Both framework cache paths request `libssl-dev` before the MIoT build.
The workflow review covers the configured commands. Hosted execution
of these changes remains unverified.
