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
*.domain.config = xml("<domain><peer interface='node[0].wlan[0]' native='0223456789abcdef'/><peer interface='node[1].wlan[0]' native='a223456789abcdef'/><neighbor interface='node[0].wlan[0]' ipv6='fe80::a023:4567:89ab:cdef' native='a223456789abcdef'/><neighbor interface='node[1].wlan[0]' ipv6='fe80::23:4567:89ab:cdef' native='0223456789abcdef'/></domain>")
**.radio.antenna.mobilityModule = "^.^.^.mobility"
**.mobility.initialX = 0m
**.mobility.initialY = 0m
**.mobility.initialZ = 0m
**.mobility.initFromDisplayString = false
**.mobility.updateFromDisplayString = false
**.mobility.updateDisplayString = false

[Config Managed]
description = "Use the IEEE 802.15.4 MAC service on a configured PAN"
*.node[*].wlan[0].typename = "Ieee802154StandardInterface"
*.node[*].wlan[0].enableLowpan = true
*.node[*].wlan[0].enableManagement = true
*.node[*].wlan[0].panId = 4660
*.node[0].wlan[0].extendedAddress = "extended:02-23-45-67-89-AB-CD-EF"
*.node[1].wlan[0].extendedAddress = "extended:A2-23-45-67-89-AB-CD-EF"
*.node[*].wlan[0].radio.sendRawBytes = ${raw=false,true}
*.node[1].mobility.initialX = 1m

[Config Associated]
extends = Managed
description = "Scan and associate before exchanging IPv6 traffic"
*.joinPan = true
*.node[*].wlan[0].panId = 65535
*.node[0].wlan[0].rxOnWhenIdle = false
*.node[1].wlan[0].shortAddress = 1
*.node[1].wlan[0].mac.isPanCoordinator = true
*.node[0].wlan[0].mac.clientModule = "^.^.^.management[0]"
*.node[1].wlan[0].mac.clientModule = "^.^.^.management[1]"
*.node[0].wlan[0].mac.managementClientModule = "^.^.^.management[0]"
*.node[1].wlan[0].mac.managementClientModule = "^.^.^.management[1]"
