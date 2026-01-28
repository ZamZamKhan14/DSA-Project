# Smart Parking Allocation & Zone Management System

A complete C++ DSA project implementing a smart parking system with zone management, vehicle allocation, state machines, and rollback capabilities.

## Project Structure

```
ParkingSystem/
├── CMakeLists.txt          # CMake build configuration
├── README.md               # This file
├── include/                # Header files
│   ├── ParkingSlot.h
│   ├── ParkingArea.h
│   ├── Zone.h
│   ├── Vehicle.h
│   ├── ParkingRequest.h
│   ├── AllocationEngine.h
│   ├── RollbackManager.h
│   └── ParkingSystem.h
└── src/                    # Implementation files
    ├── ParkingSlot.cpp
    ├── ParkingArea.cpp
    ├── Zone.cpp
    ├── Vehicle.cpp
    ├── ParkingRequest.cpp
    ├── AllocationEngine.cpp
    ├── RollbackManager.cpp
    ├── ParkingSystem.cpp
    └── main.cpp            # Test cases and demonstrations
```

## Data Structures Used

- **Arrays**: Parking slots, adjacency matrix for zones
- **Linked Lists**: ParkingArea nodes for zone organization
- **Stacks**: RollbackManager for undo operations
- **Queues**: Request processing queues

## Building the Project

### Option 1: CMake (Recommended for Visual Studio)

1. **Using Visual Studio (2019 or later):**
   - Open Visual Studio
   - File → Open → Folder
   - Select the ParkingSystem folder
   - CMake will auto-detect and load the project
   - Build using Build → Build All
   - Run using Debug → Start Debugging

2. **Using CMake Command Line:**
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   ./parking_system (on Unix/Mac)
   or
   parking_system.exe (on Windows)
   ```

### Option 2: Direct Compilation

```bash
cd src
g++ -std=c++17 -I../include *.cpp -o parking_system
./parking_system
```

## Features

✓ **Zone Management**: Multiple parking zones with adjacency tracking
✓ **Vehicle Registration**: Register vehicles with preferred zones
✓ **Smart Allocation**: First-zone preference with adjacent-zone fallback
✓ **State Machine**: Strict state transitions (REQUESTED → ALLOCATED → OCCUPIED → RELEASED)
✓ **Rollback System**: Undo last K operations via stack-based history
✓ **Analytics**: Zone utilization, request statistics, peak usage detection
✓ **No STL Containers**: Pure DSA implementation with arrays/linked lists/stacks/queues

## Test Cases (in main.cpp)

The program includes 10 comprehensive test cases demonstrating:
1. Zone setup and vehicle registration
2. Basic parking allocation
3. State machine validation
4. Cross-zone allocation with penalties
5. Request completion workflows
6. Cancellation and rollback operations
7. Utilization analytics
8. Statistics computation
9. Peak usage detection

## Usage Example

```cpp
ParkingSystem system(3, 10);  // 3 zones, 10 slots per zone
system.registerVehicle("CAR001", 0);  // Register vehicle for Zone 0
system.requestParking("CAR001");       // Request a parking slot
system.displaySystemStatus();          // Show current state
```

## Compilation Requirements

- C++ 17 or later
- CMake 3.10+ (for CMake builds)
- GCC, Clang, or MSVC compiler

## Author

Created as a Data Structures and Algorithms project demonstrating advanced DSA concepts.
