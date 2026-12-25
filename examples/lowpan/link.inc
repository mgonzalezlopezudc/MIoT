[General]
network = miot.examples.lowpan.LowpanNetwork
cmdenv-express-mode = true
*.node[*].hasIpv4 = false
*.node[*].hasIpv6 = true
*.node[*].ipv6.typename = "LowpanIpv6NetworkLayer"
*.node[*].numWlanInterfaces = 1
*.node[*].wlan[0].typename = "Ieee802154NativeLowpanInterface"
*.node[*].wlan[0].linkDomainModule = "^.^.domain"
*.node[*].ipv6.icmpv6.checksumMode = "computed"
*.domain.panId = 4660
*.domain.config = xml("<domain><peer interface='node[0].wlan[0]' native='0123456789abcdef'/><peer interface='node[1].wlan[0]' native='a123456789abcdef'/><neighbor interface='node[0].wlan[0]' ipv6='fe80::a323:4567:89ab:cdef' native='a123456789abcdef'/><neighbor interface='node[1].wlan[0]' ipv6='fe80::323:4567:89ab:cdef' native='0123456789abcdef'/></domain>")
**.radio.antenna.mobilityModule = "^.^.^.mobility"
**.mobility.initialX = 0m
**.mobility.initialY = 0m
**.mobility.initialZ = 0m
**.mobility.initFromDisplayString = false
**.mobility.updateFromDisplayString = false
