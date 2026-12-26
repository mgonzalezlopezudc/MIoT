# Coincident starts are expected for clocked links. Keep physical interference enabled.
*.radioMedium.sameTransmissionStartTimeCheck = "ignore"
*.node[*].wlan[*].typename = "Ieee802154StandardInterface"
*.node[*].wlan[*].enableLowpan = true
*.node[*].wlan[*].enableEnhancedFrames = true
*.node[*].wlan[*].enableTsch = true
*.node[*].wlan[*].panId = 4660
*.node[0].wlan[*].extendedAddress = "extended:00-11-22-33-44-55-66-01"
*.node[1].wlan[*].extendedAddress = "extended:00-11-22-33-44-55-66-02"
*.node[2].wlan[*].extendedAddress = "extended:00-11-22-33-44-55-66-03"
*.node[*].wlan[*].mac.modelTschSecurity = true
*.node[*].wlan[*].mac.tschSlotframes = [{handle: 0, length: 17}]
*.node[*].wlan[*].mac.tschLinks = [{handle: 0, offset: 0, "channel": 0, options: "shared", peer: "*"}]
*.node[*].wlan[*].bridge.maxLowerDeliveryLifetime = 6s
