# The devices share a scalar medium and a common time base for the 150 us IFS.
[General]
seed-set = 0
num-rngs = 10
*.radioMedium.propagation.typename = "ConstantTimePropagation"
*.radioMedium.backgroundNoise.power = -110dBm
**.mobility.initFromDisplayString = false
**.mobility.initialZ = 0m
**.radio.**.vector-recording = false
**.radio.vector-recording = false
**.radioMedium.**.vector-recording = false
