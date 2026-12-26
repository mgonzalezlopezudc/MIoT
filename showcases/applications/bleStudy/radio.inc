[Config RadioStudy]
repeat = 50
seed-set = ${repetition}
*.noise.rng-0 = 2
*.noise.mobility.initialX = 1m
*.noise.mobility.initialY = 1m
*.noise.sleepInterval = uniform(6ms, 12ms)
*.noise.transmitter.duration = 3ms
*.noise.transmitter.power = 1mW
*.noise.transmitter.bandwidth = 1MHz
*.noise.transmitter.centerFrequency = 2406MHz
