[Config Gateway]
description = "Read the resource while forwarding an MQTT-SN publication to a local MQTT broker and observer"
*.node[*].hasTcp = true
*.node[*].tcp.checksumMode = "computed"
*.node[0].numApps = 2
*.node[0].app[1].typename = "MqttSnClient"
*.node[0].app[1].gatewayAddress = "fe80::a023:4567:89ab:cdef"
*.node[0].app[1].startTime = 500ms
*.node[0].app[1].workload = xml("<mqttsn><publish at='1s' topic='sensor/temperature' qos='1' payload='32332e35'/></mqttsn>")
*.node[1].numApps = 4
*.node[1].app[1].typename = "MqttBroker"
*.node[1].app[2].typename = "MqttSnGateway"
*.node[1].app[2].brokerAddress = "::1"
*.node[1].app[2].advertise = false
*.node[1].app[3].typename = "MqttClient"
*.node[1].app[3].clientIdentifier = "observer"
*.node[1].app[3].connectAddress = "::1"
*.node[1].app[3].startTime = 100ms
*.node[1].app[3].workload = xml("<mqtt><subscribe at='0s' filter='sensor/#' qos='1'/></mqtt>")

[Config ManagedGateway]
extends = Managed, Gateway

[Config AssociatedGateway]
extends = Associated, Gateway
