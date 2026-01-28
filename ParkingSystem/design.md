# Smart Parking Allocation & Zone Management System - Design Document

## 1. Project Overview

This is a **Data Structures & Algorithms (DSA) project** implementing a smart parking allocation system using fundamental data structures without STL abstractions. The system manages multiple parking zones with intelligent allocation strategies, state machines, and rollback capabilities.

### Core Objectives
- Demonstrate understanding of fundamental DSA concepts
- Implement a real-world parking management scenario
- Show proper separation of concerns between UI and logic
- Maintain full testability without GUI dependencies

---

## 2. Architecture & Components

### 2.1 Data Structures Used

#### **Arrays**
- **ParkingSlot array**: Fixed array of slots within each parking area
- **Zone array**: Master array of all zones in the system
- **Vehicle registry**: Array-based storage of registered vehicles
- **Request queue**: Array maintaining all parking requests
- **Zone adjacency matrix**: 2D array for cross-zone allocation

#### **Linked Lists**
- **ParkingArea nodes**: Linked list of areas within each zone
- **Request nodes**: Linked list for request chain management
- **Allocation history**: Linked list for rollback stack operations

#### **Stacks**
- **RollbackStack**: LIFO structure storing the last K allocation operations
- Enables undo/revert functionality for recent allocations

#### **Queues**
- **AllocationQueue**: FIFO queue for pending allocation requests
- Processes requests in order of arrival

### 2.2 Core Classes

```
Vehicle
├─ licensePlate
├─ preferredZone
└─ registrationTime

ParkingSlot
├─ slotNumber
├─ isOccupied
├─ licensePlate
└─ occupiedTime

ParkingArea (Linked List Node)
├─ areaID
├─ slots[MAX_SLOTS_PER_AREA]
├─ nextArea (pointer)
└─ utilization

Zone
├─ zoneID
├─ firstArea (linked list head)
├─ neighbors[] (adjacency array)
└─ totalSlots

ParkingRequest (State Machine)
├─ requestID
├─ vehicleLicensePlate
├─ state (REQUESTED → ALLOCATED → OCCUPIED → RELEASED)
├─ allocatedZone
├─ allocatedSlot
└─ timestamps

AllocationEngine
├─ Greedy first-available strategy
├─ Cross-zone fallback with penalty
└─ Utilization-based optimization

RollbackManager (Stack-based)
├─ Stack of last K allocations
├─ LIFO undo operations
└─ State restoration

ParkingSystem (Orchestrator)
├─ Zones management
├─ Vehicle registry
├─ Request processing
├─ Analytics computation
└─ Rollback coordination
```

---

## 3. Algorithm Details

### 3.1 Parking Allocation Algorithm

**Greedy First-Available Strategy:**

1. Try requested zone first (O(n) search)
2. Iterate through linked list of areas
3. Find first available slot in first area
4. If zone full, try adjacent zones (penalty flag set)
5. Return allocation or FAILED

**Time Complexity:** O(n) where n = total slots in zone
**Space Complexity:** O(1) for allocation operation

### 3.2 State Machine

Valid state transitions:
```
REQUESTED → ALLOCATED → OCCUPIED → RELEASED
    ↓
 CANCELLED (terminal)
```

- **Strict validation**: Invalid transitions are rejected
- **Terminal states**: RELEASED and CANCELLED cannot be changed
- **No return path**: Once released, a request cannot be reused

### 3.3 Rollback Mechanism (Stack-Based)

1. Maintain stack of last K allocation operations
2. Each stack entry stores: vehicle plate, old zone, new zone, timestamp
3. Pop operations in LIFO order for rollback
4. Restore slot availability and request states
5. Limited by stack size to prevent excessive memory usage

**Time Complexity:** O(k) where k ≤ K (rollback depth)
**Space Complexity:** O(k) for stack storage

### 3.4 Analytics Computation

All metrics computed by **full traversal** without maintaining counters:

- **System Utilization**: Traverse all zones → sum occupied slots / total slots
- **Peak Zone**: Iterate all zones → compute utilization per zone
- **Request Statistics**: Traverse request array → count states
- **Completed Requests**: Filter requests in RELEASED state
- **Cancelled Requests**: Filter requests in CANCELLED state

**Time Complexity:** O(n) where n = number of entities
**Space Complexity:** O(1)

---

## 4. UI Design

### 4.1 Console-Based Menu System

The UI is **text-only, menu-driven** using standard `cin`/`cout`:

```
========================================
   SMART PARKING ALLOCATION SYSTEM
========================================

--- Main Menu ---
1. Setup System (Initialize Zones)
2. Register Vehicle
3. Request Parking
4. Allocate Parking Slot
5. Occupy Slot (Mark as Occupied)
6. Cancel Request
7. Rollback Last K Allocations
8. View System Status
9. View All Zones
10. View All Requests
11. View Analytics Report
12. Exit
```

### 4.2 UI Layers

```
main.cpp (UI Layer)
    ├─ Menu display
    ├─ Input validation
    ├─ User prompts
    └─ Output formatting
         ↓ (no duplicated logic)
    ↓
ParkingSystem (Core Logic Layer)
    ├─ Vehicle management
    ├─ Request processing
    ├─ Allocation engine
    └─ Rollback management
         ↓
    ↓
Supporting Classes (Data Structures)
    ├─ Zone, ParkingArea, ParkingSlot
    ├─ Vehicle, ParkingRequest
    ├─ AllocationEngine, RollbackManager
    └─ All DSA implementations
```

### 4.3 User Interaction Flow

1. **Initialize System**: Set zones and slots
2. **Register Vehicles**: Add vehicles with preferred zones
3. **Request Parking**: Create parking requests
4. **Occupy Slots**: Mark vehicles as occupying slots
5. **View Status**: Monitor system and zones
6. **Rollback**: Undo recent allocations if needed
7. **View Analytics**: See system statistics and reports
8. **Release/Cancel**: Complete or cancel requests

---

## 5. File Structure

```
ParkingSystem/
├── CMakeLists.txt                    # Build configuration
├── README.md                         # Comprehensive documentation
├── QUICKSTART.txt                    # Setup instructions
├── design.md                         # This file
│
├── include/                          # Header files (.h)
│   ├── ParkingSlot.h                # Parking slot definition
│   ├── ParkingArea.h                # Area (linked list node)
│   ├── Zone.h                       # Zone with areas
│   ├── Vehicle.h                    # Vehicle entity
│   ├── ParkingRequest.h             # Request with state machine
│   ├── AllocationEngine.h           # Allocation strategy
│   ├── RollbackManager.h            # Stack-based undo
│   └── ParkingSystem.h              # Orchestrator class
│
└── src/                             # Implementation files (.cpp)
    ├── ParkingSlot.cpp              # Slot implementation
    ├── ParkingArea.cpp              # Area implementation
    ├── Zone.cpp                     # Zone implementation
    ├── Vehicle.cpp                  # Vehicle implementation
    ├── ParkingRequest.cpp           # Request implementation
    ├── AllocationEngine.cpp         # Engine implementation
    ├── RollbackManager.cpp          # Rollback implementation
    ├── ParkingSystem.cpp            # System implementation
    └── main.cpp                     # Menu-driven UI
```

**Total Files: 17** (8 headers + 8 implementations + 1 main + 3 docs + CMakeLists)

---

## 6. Key Features

### 6.1 DSA Features
✓ **Arrays**: Vehicle registry, zone matrix, slot arrays
✓ **Linked Lists**: Zone areas, request chains
✓ **Stacks**: Rollback operations (LIFO)
✓ **Queues**: Request processing (FIFO)
✓ **State Machines**: Strict validation for request states
✓ **Graph Concepts**: Zone adjacency for cross-zone allocation

### 6.2 Algorithmic Features
✓ **Greedy Algorithm**: First-available slot selection
✓ **Traversal Algorithms**: Analytics computation via full traversal
✓ **Optimization**: Zone balancing with penalty flags
✓ **Undo/Rollback**: LIFO stack for reverting operations

### 6.3 Software Design
✓ **Separation of Concerns**: UI ≠ Logic ≠ Data Structures
✓ **Encapsulation**: Private methods, public interfaces
✓ **No STL Abstractions**: Pure array, pointer-based implementations
✓ **No External Libraries**: Standard C++ only
✓ **Full Testability**: All logic accessible without UI

---

## 7. Compilation & Execution

### 7.1 Visual Studio (CMake)
```bash
# Open ParkingSystem folder in Visual Studio
# CMake will auto-detect project
# Build → Build All
# Debug → Start (or F5)
```

### 7.2 Command Line (Linux/Mac/Windows)
```bash
cd ParkingSystem
g++ -std=c++17 src/*.cpp -o parking_system
./parking_system
```

### 7.3 Sample Interactive Session
```
Setup System
└─ Enter 3 zones, 10 slots per zone

Register Vehicles
├─ CAR001 (preferred zone 0)
├─ CAR002 (preferred zone 1)
└─ CAR003 (preferred zone 2)

Request Parking
├─ CAR001 → Allocated to Zone 0, Area 0, Slot 0
├─ CAR002 → Allocated to Zone 1, Area 0, Slot 0
└─ CAR003 → Allocated to Zone 2, Area 0, Slot 0

Occupy Slots
├─ CAR001 → State: OCCUPIED
├─ CAR002 → State: OCCUPIED
└─ CAR003 → State: OCCUPIED

View Analytics
├─ System Utilization: 33%
├─ Most Used Zone: Zone 0
└─ Total Requests: 3
```

---

## 8. Testing Strategy

### 8.1 Manual Testing (UI)
1. Zone initialization
2. Vehicle registration
3. Multi-vehicle parking
4. Cross-zone allocation
5. Rollback operations
6. Analytics accuracy
7. State machine validation
8. Boundary conditions

### 8.2 Logic Validation
- All DSA structures verified in isolation
- Allocation algorithm tested with full zones
- Rollback tested with various stack depths
- State transitions tested for invalid paths
- Analytics computed correctly without counters

---

## 9. Complexity Analysis

| Operation | Time | Space | Notes |
|-----------|------|-------|-------|
| Register Vehicle | O(1) | O(1) | Direct array insert |
| Request Parking | O(z*a*s) | O(1) | z=zones, a=areas, s=slots |
| Allocate Slot | O(n) | O(1) | Linear zone search |
| Release Slot | O(1) | O(1) | Direct slot access |
| Undo K Allocations | O(k) | O(k) | Stack pop operations |
| Compute Analytics | O(n) | O(1) | Full traversal |
| Display System | O(n) | O(1) | Traverse all zones |

---

## 10. Design Decisions

### 10.1 Why No STL?
- **Educational**: Demonstrates fundamental DSA understanding
- **Control**: Full visibility into memory and operations
- **Constraint Compliance**: Project requirement

### 10.2 Why Arrays + Linked Lists?
- **Arrays**: O(1) random access for vehicles, slots
- **Linked Lists**: Dynamic zone areas without pre-allocation
- **Hybrid**: Optimal for parking domain

### 10.3 Why LIFO Rollback?
- Intuitive undo semantics (last in, first out)
- Efficient stack operations O(1) push/pop
- Natural for reverting recent decisions

### 10.4 Why Greedy Allocation?
- Simple and efficient
- Works well for parking (no complex optimization needed)
- Easy to understand for DSA project

---

## 11. Future Enhancements

- **Persistence**: File I/O for system state
- **Multi-threading**: Concurrent request handling
- **Advanced Analytics**: Time-series utilization tracking
- **Reservation System**: Pre-booking parking slots
- **Cost Tracking**: Dynamic pricing based on zone/time
- **GUI Interface**: Graphical dashboard (while keeping logic intact)

---

## 12. Conclusion

This project demonstrates comprehensive understanding of:
- ✓ Array-based and linked list implementations
- ✓ Stack and queue operations
- ✓ State machine design patterns
- ✓ Algorithm design and optimization
- ✓ System architecture and separation of concerns
- ✓ Interactive UI design without complex frameworks
- ✓ Professional C++ code organization

The system is **fully functional, testable, and educational** - a complete DSA project suitable for academic submission or portfolio demonstration.

---

**Author:** Smart Parking Team  
**Date:** 2025  
**Language:** C++17  
**Framework:** None (Pure C++)  
**License:** Educational Use
