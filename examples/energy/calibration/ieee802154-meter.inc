*.node[0..1].energyStorage.typename = "IdealEpEnergyStorage"
*.node[0..1].wlan[0].radio.energySourceModule = "^.^.energyStorage"
*.node[0..1].wlan[0].radio.energyConsumer.typename = "StateBasedEpEnergyConsumer"
*.node[0..1].at.cmdenv-log-level = info
