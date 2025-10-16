# Lunar Helium-3 Mining Simulation

## Overview

Includes:
- **Mining trucks** that extract He-3 from lunar sites
- **Unload stations** that process extracted material
- **Smart queue management** based on wait times
- **72-hour continuous operation** (4,320 minutes)

## Quick Start

### Build and Run
```bash
./build.sh
./build/lunar-mining 10 3
```

### Build and Test
```bash
./build.sh test
```

## Usage

```bash
./build/lunar-mining <num_trucks> <num_stations> [seed]
```

**Examples:**
```bash
./build/lunar-mining 10 3        # 10 trucks, 3 stations (default seed)
./build/lunar-mining 20 5 42     # 20 trucks, 5 stations, seed 42
```

## How It Works

### Truck Lifecycle
1. **Mining** (60-300 min random) - Extract He-3 at 1 unit/min
2. **Travel to Station** (30 min) - Transport to unload
3. **Queue** (variable) - Wait at station with shortest wait time
4. **Unload** (5 min) - Transfer He-3 to station
5. **Travel to Site** (30 min) - Return to mining
6. Repeat for 72 hours

### Station Selection
Trucks  choose the station with the **shortest wait time**, not just the shortest queue.

## Output

The simulation provides:
- **Per-truck statistics**: He-3 mined, trips completed, time breakdown, productivity
- **Per-station statistics**: Trucks processed, utilization, queue metrics
- **Overall summary**: Total production, efficiency metrics

## Project Structure

```
lunar-mining/
├── include/          # Header files
│   ├── simulation.h
│   ├── truck.h
│   ├── station.h
│   ├── event.h
│   ├── stats.h
│   └── constants.h
├── src/              # Implementation files
│   ├── main.cpp
│   ├── simulation.cpp
│   ├── truck.cpp
│   ├── station.cpp
│   └── event.cpp
└── tests/            # Unit tests
    └── test_simulation.cpp
```

## Requirements

- C++17 compiler
- CMake 3.12+

## Configuration

Edit `include/constants.h` to modify:
- Simulation duration
- Mining time range
- Travel time
- Unload time
- He-3 production rate
