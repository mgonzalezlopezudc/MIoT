#!/usr/bin/env bash
# SPDX-License-Identifier: LGPL-3.0-or-later
# Decode the client-facing leg with Wireshark's CoAP dissector.
set -eu
root=$(cd "$(dirname "$0")/../.." && pwd)
out=$(mktemp -d "$root/out/dissect.XXXXXX")
echo "$out"
cd "$root/examples/coap"
for config in ProxyDownload ProxyUpload ProxyObserve ForwardDownload ForwardUpload ForwardObserve \
    Revalidate GroupPut GroupPost GroupDelete DirectoryPage DirectoryEndpoints DirectorySector \
    DirectoryOtherSector DirectoryBadLink; do
    "$root/bin/miot" --release -u Cmdenv -c "$config" -r 0 \
        '--*.client.numPcapRecorders=1' '--**.checksumMode="computed"' \
        '--**.fcsMode="computed"' --result-dir="$out/$config" >"$out/$config.log" 2>&1
    tshark -r - -Y coap -T fields -E header=y -e frame.time_relative -e ip.src -e ip.dst \
        -e coap.code -e coap.opt.block_number -e coap.opt.block_mflag \
        -e coap.opt.observe -e coap.payload <"$out/$config/"*.pcap >"$out/$config.tsv"
done
